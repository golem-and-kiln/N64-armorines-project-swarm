#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

#include "librecomp/overlays.hpp"
#include "librecomp/addresses.hpp"
#include "librecomp/game.hpp"
#include "recomp.h"
#include "librecomp_funcs.h"
#undef osPiRawStartDma_recomp
#undef osEPiRawStartDma_recomp
#undef osVirtualToPhysical_recomp
#undef osUnmapTLBAll_recomp
#undef armorines_osPfsIsPlug_ext_recomp
#undef osSetEventMesg_recomp

#include "../recomp/generated/recomp_overlays.inl"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <span>
#include <vector>

extern "C" void CoreCmd_Update_0096(uint8_t *rdram, recomp_context *ctx);

struct ArmActiveOverlay {
    uint32_t rom_addr;
    int32_t ram_addr;
    uint32_t size;
};

struct ArmVmRegion {
    uint32_t vaddr;
    uint32_t rom_addr;
    uint32_t size;
    uint32_t aligned_size;
};

namespace {
constexpr uint32_t kVmRegionStart = 0x00480000u;
constexpr uint32_t kVmRegionLimit = 0x04000000u;
constexpr uint64_t kKusegRwOff    = 0x80200000ull; /* 0x00200000 - 0xFFFFFFFF80000000 */
constexpr uint64_t kKusegRwBytes  = 0x03E00000ull; /* 0x00200000..0x03FFFFFF (62 MB) */

std::mutex g_ovl_mutex;
bool g_kuseg_rw_committed = false;
std::vector<ArmActiveOverlay> g_active_overlays;
std::vector<ArmVmRegion> g_vm_regions;

static void track_active_overlay_locked(uint32_t rom_addr, int32_t ram_addr, uint32_t size) {
    const int32_t ram_end = ram_addr + static_cast<int32_t>(size);
    for (auto it = g_active_overlays.begin(); it != g_active_overlays.end();) {
        const int32_t it_end = it->ram_addr + static_cast<int32_t>(it->size);
        if ((ram_addr < it_end && ram_end > it->ram_addr) || (it->rom_addr == rom_addr)) {
            it = g_active_overlays.erase(it);
        } else {
            ++it;
        }
    }
    g_active_overlays.push_back(ArmActiveOverlay{rom_addr, ram_addr, size});
}

static uint32_t alloc_vm_vaddr_locked(uint32_t aligned_size) {
    uint32_t cand = kVmRegionStart;
    std::sort(g_vm_regions.begin(), g_vm_regions.end(),
              [](const ArmVmRegion &a, const ArmVmRegion &b) { return a.vaddr < b.vaddr; });
    for (const auto &r : g_vm_regions) {
        if (cand + aligned_size <= r.vaddr) {
            return cand;
        }
        uint32_t r_end = r.vaddr + r.aligned_size;
        if (r_end > cand) {
            cand = r_end;
        }
    }
    if (cand + aligned_size <= kVmRegionLimit) {
        return cand;
    }
    return 0u;
}
} // namespace

void armorines_ensure_kuseg_rw(uint8_t *rdram) {
    if (g_kuseg_rw_committed || !rdram) {
        return;
    }
#ifdef _WIN32
    DWORD old_prot = 0;
    if (!VirtualProtect(rdram + kKusegRwOff, kKusegRwBytes, PAGE_READWRITE, &old_prot)) {
        fprintf(stderr, "[VM] VirtualProtect KUSEG failed (err=%lu)\n",
                static_cast<unsigned long>(GetLastError()));
        return;
    }
#endif
    g_kuseg_rw_committed = true;
}

void armorines_copy_rom_to_n64_mem(uint8_t *dst_base, uint32_t rom_off, uint32_t size, uint32_t pad_to) {
    if (!dst_base) return;
    std::span<const uint8_t> rom = recomp::get_rom();
    const uint32_t copy_len = (rom_off < rom.size())
        ? std::min<uint32_t>(size, static_cast<uint32_t>(rom.size() - rom_off))
        : 0u;
    for (uint32_t i = 0; i < copy_len; i++) {
        dst_base[i ^ 3u] = rom[rom_off + i];
    }
    for (uint32_t i = copy_len; i < pad_to; i++) {
        dst_base[i ^ 3u] = 0u;
    }
}

void armorines_overlays_register(void) {
    recomp::overlays::overlay_section_table_data_t sections{};
    sections.code_sections = section_table;
    sections.num_code_sections = std::size(section_table);
    sections.total_num_sections = num_sections;

    recomp::overlays::overlays_by_index_t ovls{};
    ovls.table = overlay_sections_by_index;
    ovls.len = std::size(overlay_sections_by_index);

    recomp::overlays::register_overlays(sections, ovls);
}

void armorines_overlays_ensure_main_loaded(void) {
    static bool s_loaded = false;
    std::lock_guard<std::mutex> lock(g_ovl_mutex);
    if (s_loaded) return;
    s_loaded = true;
    for (size_t i = 0; i < std::size(section_table); i++) {
        const auto &sec = section_table[i];
        load_overlays(sec.rom_addr, sec.ram_addr, sec.size);
        track_active_overlay_locked(sec.rom_addr, sec.ram_addr, sec.size);
    }
}

size_t armorines_overlays_snapshot(ArmActiveOverlay *out, size_t max_count) {
    std::lock_guard<std::mutex> lock(g_ovl_mutex);
    const size_t n = std::min(g_active_overlays.size(), max_count);
    if (out && n > 0) {
        memcpy(out, g_active_overlays.data(), n * sizeof(ArmActiveOverlay));
    }
    return n;
}

void armorines_overlays_restore(const ArmActiveOverlay *entries, size_t count) {
    (void)entries;
    (void)count;
    /* All Armorines code sections (.boot, .main, .ext1, .ext2) are statically loaded.
     * Avoid calling unload_overlays on 0x80000400/0x80000500 which trigger partial-unload asserts. */
    armorines_overlays_ensure_main_loaded();
}

void armorines_vm_snapshot(uint8_t *rdram, std::vector<uint8_t> &out) {
    std::lock_guard<std::mutex> lock(g_ovl_mutex);
    out.clear();
    auto append_pod = [&](const void *p, size_t sz) {
        const uint8_t *b = static_cast<const uint8_t *>(p);
        out.insert(out.end(), b, b + sz);
    };
    /* Snapshot KUSEG .ext1/.ext2 region (0x00400000..0x0043D800) */
    const uint32_t ext_len = 0x0003D800u;
    append_pod(&ext_len, sizeof(ext_len));
    if (rdram && g_kuseg_rw_committed) {
        append_pod(rdram + 0x80400000ull, ext_len);
    } else {
        out.resize(out.size() + ext_len, 0);
    }
    const uint32_t reg_count = static_cast<uint32_t>(g_vm_regions.size());
    append_pod(&reg_count, sizeof(reg_count));
    for (const auto &r : g_vm_regions) {
        append_pod(&r, sizeof(r));
        if (rdram && g_kuseg_rw_committed && r.vaddr >= kVmRegionStart && r.vaddr + r.aligned_size <= kVmRegionLimit) {
            append_pod(rdram + 0x80000000ull + r.vaddr, r.aligned_size);
        } else {
            out.resize(out.size() + r.aligned_size, 0);
        }
    }
}

bool armorines_vm_restore(uint8_t *rdram, const uint8_t *data, size_t size) {
    if (!rdram || !data || size < 8) return false;
    armorines_ensure_kuseg_rw(rdram);
    std::lock_guard<std::mutex> lock(g_ovl_mutex);
    size_t off = 0;
    uint32_t ext_len = 0;
    if (off + sizeof(ext_len) > size) return false;
    memcpy(&ext_len, data + off, sizeof(ext_len));
    off += sizeof(ext_len);
    if (off + ext_len > size) return false;
    if (ext_len > 0 && ext_len <= 0x00080000u) {
        memcpy(rdram + 0x80400000ull, data + off, ext_len);
        memcpy(rdram + 0x00780000ull, data + off, ext_len);
    }
    off += ext_len;
    uint32_t reg_count = 0;
    if (off + sizeof(reg_count) > size) return false;
    memcpy(&reg_count, data + off, sizeof(reg_count));
    off += sizeof(reg_count);
    g_vm_regions.clear();
    for (uint32_t i = 0; i < reg_count; i++) {
        ArmVmRegion r{};
        if (off + sizeof(r) > size) return false;
        memcpy(&r, data + off, sizeof(r));
        off += sizeof(r);
        if (off + r.aligned_size > size) return false;
        if (r.vaddr >= kVmRegionStart && r.vaddr + r.aligned_size <= kVmRegionLimit) {
            memcpy(rdram + 0x80000000ull + r.vaddr, data + off, r.aligned_size);
            g_vm_regions.push_back(r);
        }
        off += r.aligned_size;
    }
    return true;
}

extern "C" {

static inline gpr n64_ptr(uint32_t addr) {
    return static_cast<gpr>(static_cast<int32_t>(addr));
}

void armorines_hook_entrypoint(uint8_t *rdram, recomp_context *ctx) {
    (void)ctx;
    if (!rdram) return;
    armorines_ensure_kuseg_rw(rdram);

    /* Copy .boot + .main + .main_data from ROM 0x1000 into physical RDRAM 0x80000400 */
    armorines_copy_rom_to_n64_mem(rdram + 0x00000400u, 0x00001000u, 0x000C3C00u, 0x000C3C00u);

    /* Mirror physical [0x00000000, 0x00200000) to TLB slot 31 KUSEG [0x00200000, 0x00400000) */
    memcpy(rdram + 0x80200000ull, rdram, 0x00200000u);

    /* Standard N64 boot globals (NTSC, 8 MB Expansion Pak) */
    MEM_W(0, n64_ptr(0x80000300u)) = 1;
    MEM_W(0, n64_ptr(0x80000318u)) = 0x00800000;

    armorines_overlays_ensure_main_loaded();
}

void armorines_hook_sysinit_boot(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    armorines_ensure_kuseg_rw(rdram);

    /* Reload clean .boot/.main/.main_data image before clearing .bss (0x800C4000..0x80140000) */
    armorines_copy_rom_to_n64_mem(rdram + 0x00000400u, 0x00001000u, 0x000C3C00u, 0x000C3C00u);
    memcpy(rdram + 0x80200000ull, rdram, 0x00200000u);
    memset(rdram + 0x000C4000u, 0, 0x0007C000u);

    /* Mark systembootdone at kCoreTable_0028 (0x800B8B80) & gCoreState_0146 (0x8011A2F0) */
    static const char kBootDone[] = "systembootdone";
    for (size_t i = 0; i < sizeof(kBootDone); i++) {
        MEM_B(static_cast<gpr>(i), n64_ptr(0x800B8B80u)) = static_cast<int8_t>(kBootDone[i]);
    }
    MEM_W(0, n64_ptr(0x8011A2F0u)) = 1;
    MEM_W(0, n64_ptr(0x800B8B90u)) = 0x00800000; /* kAnimTable_0014: 8 MB Expansion Pak */
    MEM_W(0, n64_ptr(0x80000318u)) = 0x00800000; /* osMemSize */

    CoreCmd_Update_0096(rdram, ctx);
    ctx->r2 = 0;
}

void armorines_hook_sysinit_vm(uint8_t *rdram, recomp_context *ctx) {
    (void)ctx;
    if (!rdram) return;
    armorines_ensure_kuseg_rw(rdram);

    /* Clear BootVmControlBlock at gBootState_0050 (0x8011A300, size 0xCF8) */
    memset(rdram + 0x0011A300u, 0, 0x0CF8u);

    /* Copy initial .ext1/.ext1_data/.ext2 bank (ROM 0x0C6000, len 0x3D800) to phys 0x80780000 & KUSEG 0x00400000 */
    armorines_copy_rom_to_n64_mem(rdram + 0x00780000u, 0x000C6000u, 0x0003D800u, 0x0003D800u);
    memcpy(rdram + 0x80400000ull, rdram + 0x00780000u, 0x0003D800u);

    {
        std::lock_guard<std::mutex> lock(g_ovl_mutex);
        g_vm_regions.clear();
    }
    armorines_overlays_ensure_main_loaded();
}

void armorines_hook_vm_map_region(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    armorines_ensure_kuseg_rw(rdram);

    const uint32_t size = static_cast<uint32_t>(ctx->r4);
    const uint32_t rom_off = static_cast<uint32_t>(ctx->r6) & 0x0FFFFFFFu;
    const uint32_t aligned = (size == 0u) ? 0x1000u : ((size + 0xFFFu) & ~0xFFFu);

    std::lock_guard<std::mutex> lock(g_ovl_mutex);
    const uint32_t vaddr = alloc_vm_vaddr_locked(aligned);
    if (vaddr == 0u) {
        fprintf(stderr, "[VM] Out of virtual region space for size=0x%X rom=0x%X\n", size, rom_off);
        ctx->r2 = 0;
        return;
    }

    armorines_copy_rom_to_n64_mem(rdram + 0x80000000ull + vaddr, rom_off, size, aligned);
    g_vm_regions.push_back(ArmVmRegion{vaddr, rom_off, size, aligned});
    ctx->r2 = static_cast<int32_t>(vaddr);
}

void armorines_hook_vm_unmap_region(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (!ctx) return;
    const uint32_t vaddr = static_cast<uint32_t>(ctx->r4);
    std::lock_guard<std::mutex> lock(g_ovl_mutex);
    for (auto it = g_vm_regions.begin(); it != g_vm_regions.end();) {
        if (it->vaddr == vaddr) {
            it = g_vm_regions.erase(it);
        } else {
            ++it;
        }
    }
    ctx->r2 = 0;
}

} // extern "C"
