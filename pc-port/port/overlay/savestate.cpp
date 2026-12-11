#include "port/savestate.h"
#include "port/settings.h"
#include "recomp.h"

#include "miniz.h"
#include "ultramodern/ultramodern.hpp"

#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

struct ArmActiveOverlay {
    uint32_t rom_addr;
    int32_t ram_addr;
    uint32_t size;
};

size_t armorines_overlays_snapshot(ArmActiveOverlay *out, size_t max_count);
void armorines_overlays_restore(const ArmActiveOverlay *entries, size_t count);
void armorines_vm_snapshot(uint8_t *rdram, std::vector<uint8_t> &out);
bool armorines_vm_restore(uint8_t *rdram, const uint8_t *data, size_t size);

namespace {
constexpr uint32_t kSaveMagic = 0x41524D53u; /* "ARMS" */
constexpr uint32_t kSaveVersion = 2u;
constexpr uint32_t kRdramSaveSize = 0x00800000u; /* 8 MB physical RDRAM */
constexpr uint32_t kMaxOverlays = 64u;
constexpr uint32_t kLowMemPreserveEnd = 0x00000400u;

struct ArmSaveHeader {
    uint32_t magic;
    uint32_t version;
    uint32_t rdram_size;
    uint32_t overlay_count;
    uint32_t vm_blob_size;
    mz_ulong compressed_size;
    mz_ulong uncompressed_size;
};

std::mutex g_ss_mutex;
std::string g_save_dir = "userdata/savestates";
std::atomic<int> g_pending_op{0}; /* 0=none, 1=save, 2=load */
std::atomic<int> g_pending_slot{0};
std::atomic<bool> g_has_saved{false};
std::atomic<bool> g_has_loaded{false};

static std::string make_slot_path(int slot) {
    char name[64];
    snprintf(name, sizeof(name), "/slot_%d.armss", slot);
    return g_save_dir + name;
}

static bool write_slot_file(uint8_t *rdram, int slot) {
    if (!rdram) return false;
    port_ensure_dir(g_save_dir.c_str());

    std::vector<uint8_t> snapshot;
    if (!ultramodern::savestate_capture_rdram(rdram, snapshot) || snapshot.size() != kRdramSaveSize) {
        fprintf(stderr, "[SaveState] Failed to capture quiescent RDRAM snapshot\n");
        return false;
    }

    std::vector<ArmActiveOverlay> overlays(kMaxOverlays);
    const size_t ovl_count = armorines_overlays_snapshot(overlays.data(), kMaxOverlays);
    overlays.resize(ovl_count);

    std::vector<uint8_t> vm_blob;
    armorines_vm_snapshot(rdram, vm_blob);

    mz_ulong dst_bound = compressBound(kRdramSaveSize);
    std::vector<uint8_t> comp(dst_bound);
    mz_ulong comp_len = dst_bound;
    int zrc = compress2(comp.data(), &comp_len, snapshot.data(), kRdramSaveSize, MZ_BEST_SPEED);
    if (zrc != MZ_OK) {
        fprintf(stderr, "[SaveState] miniz compress2 failed (%d)\n", zrc);
        return false;
    }

    ArmSaveHeader hdr{};
    hdr.magic = kSaveMagic;
    hdr.version = kSaveVersion;
    hdr.rdram_size = kRdramSaveSize;
    hdr.overlay_count = static_cast<uint32_t>(ovl_count);
    hdr.vm_blob_size = static_cast<uint32_t>(vm_blob.size());
    hdr.compressed_size = comp_len;
    hdr.uncompressed_size = kRdramSaveSize;

    const std::string path = make_slot_path(slot);
    FILE *f = fopen(path.c_str(), "wb");
    if (!f) {
        fprintf(stderr, "[SaveState] Failed to open %s for write\n", path.c_str());
        return false;
    }

    bool ok = (fwrite(&hdr, sizeof(hdr), 1, f) == 1);
    if (ok && ovl_count > 0) {
        ok = (fwrite(overlays.data(), sizeof(ArmActiveOverlay), ovl_count, f) == ovl_count);
    }
    if (ok && !vm_blob.empty()) {
        ok = (fwrite(vm_blob.data(), 1, vm_blob.size(), f) == vm_blob.size());
    }
    if (ok) {
        ok = (fwrite(comp.data(), 1, comp_len, f) == comp_len);
    }
    if (fclose(f) != 0) {
        ok = false;
    }
    if (ok) {
        g_has_saved.store(true, std::memory_order_release);
    }
    return ok;
}

static bool read_slot_file(uint8_t *rdram, int slot, uint32_t current_sp) {
    if (!rdram) return false;
    const std::string path = make_slot_path(slot);
    FILE *f = fopen(path.c_str(), "rb");
    if (!f) {
        fprintf(stderr, "[SaveState] Slot file not found: %s\n", path.c_str());
        return false;
    }

    ArmSaveHeader hdr{};
    bool ok = (fread(&hdr, sizeof(hdr), 1, f) == 1) &&
              (hdr.magic == kSaveMagic) &&
              (hdr.version == kSaveVersion) &&
              (hdr.rdram_size == kRdramSaveSize) &&
              (hdr.uncompressed_size == kRdramSaveSize) &&
              (hdr.compressed_size > 0) &&
              (hdr.compressed_size <= kRdramSaveSize * 2u) &&
              (hdr.overlay_count <= kMaxOverlays) &&
              (hdr.vm_blob_size <= 32u * 1024u * 1024u);

    std::vector<ArmActiveOverlay> overlays(ok ? hdr.overlay_count : 0u);
    std::vector<uint8_t> vm_blob(ok ? hdr.vm_blob_size : 0u);
    std::vector<uint8_t> comp(ok ? hdr.compressed_size : 0u);

    if (ok && hdr.overlay_count > 0) {
        ok = (fread(overlays.data(), sizeof(ArmActiveOverlay), hdr.overlay_count, f) == hdr.overlay_count);
    }
    if (ok && hdr.vm_blob_size > 0) {
        ok = (fread(vm_blob.data(), 1, hdr.vm_blob_size, f) == hdr.vm_blob_size);
    }
    if (ok) {
        ok = (fread(comp.data(), 1, hdr.compressed_size, f) == hdr.compressed_size);
    }
    fclose(f);

    if (!ok) {
        fprintf(stderr, "[SaveState] Corrupt or incompatible savestate: %s\n", path.c_str());
        return false;
    }

    std::vector<uint8_t> raw(kRdramSaveSize);
    mz_ulong dst_len = kRdramSaveSize;
    int zrc = uncompress(raw.data(), &dst_len, comp.data(), hdr.compressed_size);
    if (zrc != MZ_OK || dst_len != kRdramSaveSize) {
        fprintf(stderr, "[SaveState] miniz uncompress failed (%d)\n", zrc);
        return false;
    }

    const ultramodern::SavestatePreservedRange lowmem_range{ 0x80000000u, kLowMemPreserveEnd };
    if (!ultramodern::savestate_restore_rdram(rdram, raw.data(), kRdramSaveSize, current_sp, &lowmem_range, 1)) {
        fprintf(stderr, "[SaveState] Failed to restore RDRAM savestate safely\n");
        return false;
    }
    armorines_overlays_restore(overlays.data(), overlays.size());
    if (!vm_blob.empty()) {
        armorines_vm_restore(rdram, vm_blob.data(), vm_blob.size());
    }
    g_has_loaded.store(true, std::memory_order_release);
    return true;
}
} // namespace

void ArmSaveState_Init(const char *save_dir) {
    std::lock_guard<std::mutex> lock(g_ss_mutex);
    if (save_dir && save_dir[0]) {
        g_save_dir = save_dir;
    }
    port_ensure_dir(g_save_dir.c_str());
}

void ArmSaveState_RequestSave(int slot) {
    g_pending_slot.store(slot, std::memory_order_release);
    g_pending_op.store(1, std::memory_order_release);
}

void ArmSaveState_RequestLoad(int slot) {
    g_pending_slot.store(slot, std::memory_order_release);
    g_pending_op.store(2, std::memory_order_release);
}

void ArmSaveState_PollPending(uint8_t *rdram, uint32_t current_sp) {
    const int op = g_pending_op.exchange(0, std::memory_order_acq_rel);
    if (op == 0 || !rdram) return;
    const int slot = g_pending_slot.load(std::memory_order_acquire);
    std::lock_guard<std::mutex> lock(g_ss_mutex);
    if (op == 1) {
        write_slot_file(rdram, slot);
    } else if (op == 2) {
        read_slot_file(rdram, slot, current_sp);
    }
}

void ArmSaveState_ServiceFromRuntime(uint8_t *rdram, uint32_t current_sp) {
    ArmSaveState_PollPending(rdram, current_sp);
}

bool ArmSaveState_QuickSaveNow(uint8_t *rdram, int slot) {
    g_pending_op.store(0, std::memory_order_release);
    std::lock_guard<std::mutex> lock(g_ss_mutex);
    return write_slot_file(rdram, slot);
}

bool ArmSaveState_QuickLoadNow(uint8_t *rdram, int slot, uint32_t current_sp) {
    g_pending_op.store(0, std::memory_order_release);
    std::lock_guard<std::mutex> lock(g_ss_mutex);
    return read_slot_file(rdram, slot, current_sp);
}

bool ArmSaveState_HasSaved(void) {
    return g_has_saved.load(std::memory_order_acquire);
}

bool ArmSaveState_HasLoaded(void) {
    return g_has_loaded.load(std::memory_order_acquire);
}

bool ArmSaveState_GetPath(int slot, char *out, size_t cap) {
    if (!out || cap == 0) return false;
    std::lock_guard<std::mutex> lock(g_ss_mutex);
    const std::string p = make_slot_path(slot);
    snprintf(out, cap, "%s", p.c_str());
    return true;
}
