#include "recomp.h"
#include "librecomp_funcs.h"
#undef osPiRawStartDma_recomp
#undef osEPiRawStartDma_recomp
#undef osVirtualToPhysical_recomp
#undef osUnmapTLBAll_recomp
#undef armorines_osPfsIsPlug_ext_recomp
#undef osSetEventMesg_recomp
#undef osViBlack_recomp
#undef osSpTaskStartGo_recomp
#undef osContInit_recomp
#undef osContStartReadData_recomp
#undef osAiSetNextBuffer_recomp
#undef osAiGetStatus_recomp
#undef osSetThreadPri_recomp
#undef osMotorInit_recomp

#include "librecomp/game.hpp"
#include "ultramodern/ultra64.h"
#include "ultramodern/ultramodern.hpp"
#include "port/savestate.h"
#include "port/controls.h"
#include "port/menu_mouse.h"
#include "rt64_context.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <span>
#include <vector>

uint32_t ArmAudio_GetSampleRate(void);

void armorines_ensure_kuseg_rw(uint8_t *rdram);
void armorines_copy_rom_to_n64_mem(uint8_t *dst_base, uint32_t rom_off, uint32_t size, uint32_t pad_to);

extern "C" {

void osSetEventMesg_recomp(uint8_t *rdram, recomp_context *ctx);
void osPfsIsPlug_recomp(uint8_t *rdram, recomp_context *ctx);
void osViBlack_recomp(uint8_t *rdram, recomp_context *ctx);
void osSpTaskStartGo_recomp(uint8_t *rdram, recomp_context *ctx);
void osContInit_recomp(uint8_t *rdram, recomp_context *ctx);
void osContStartReadData_recomp(uint8_t *rdram, recomp_context *ctx);
void osAiSetNextBuffer_recomp(uint8_t *rdram, recomp_context *ctx);
void osAiGetStatus_recomp(uint8_t *rdram, recomp_context *ctx);
void osMotorInit_recomp(uint8_t *rdram, recomp_context *ctx);
void osRecvMesg_recomp(uint8_t *rdram, recomp_context *ctx);
void CoreCmd_Update_0064(uint8_t *rdram, recomp_context *ctx);
void CoreCmd_Update_0065(uint8_t *rdram, recomp_context *ctx);

namespace {
struct ArmTlbEntry {
    bool valid = false;
    uint32_t vaddr = 0;
    int32_t even_paddr = -1;
    int32_t odd_paddr = -1;
    uint32_t page_size = 0x1000u;
};

constexpr size_t kNumTlbEntries = 32;
constexpr uint32_t kPhysRamLimit = 0x00800000u;
constexpr uint32_t kOsEventPi = 8u;

std::mutex g_shim_mutex;
ArmTlbEntry g_tlb[kNumTlbEntries]{};
uint32_t g_pi_event_mq = 0u;
uint32_t g_pi_event_msg = 0u;
std::chrono::steady_clock::time_point g_ai_drain_until{};
uint64_t g_ai_last_scaled_dur_us = 16667ULL;
uint32_t g_ai_polls_without_dma = 0u;
uint32_t g_ai_burst_iters = 0u;
std::atomic<int> g_control_profile{ARMORINES_PROFILE_RETRO_N64};
std::atomic<float> g_twin_stick_sens{1.0f};
std::atomic<float> g_mouse_sens{1.0f};
std::atomic<int> g_invert_look_x{0};
std::atomic<int> g_invert_look_y{0};
bool g_saved_look_spring_valid = false;
uint8_t g_saved_look_spring_val = 0u;

static inline bool is_valid_kseg0(uint32_t addr, uint32_t span = 4u) {
    return addr >= 0x80000000u && (addr - 0x80000000u) + span <= kPhysRamLimit;
}

static inline float read_rdram_f32(uint8_t *rdram, uint32_t kseg0_addr) {
    const uint32_t bits = static_cast<uint32_t>(
        MEM_W(0, static_cast<gpr>(static_cast<int32_t>(kseg0_addr))));
    float val = 0.0f;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline void write_rdram_f32(uint8_t *rdram, uint32_t kseg0_addr, float val) {
    uint32_t bits = 0u;
    memcpy(&bits, &val, sizeof(bits));
    MEM_W(0, static_cast<gpr>(static_cast<int32_t>(kseg0_addr))) = static_cast<int32_t>(bits);
}

static uint32_t pagemask_to_size(uint32_t pm) {
    switch (pm) {
    case 0x00000000u: return 0x1000u;
    case 0x00006000u: return 0x4000u;
    case 0x0001E000u: return 0x10000u;
    case 0x0007E000u: return 0x40000u;
    case 0x001FE000u: return 0x100000u;
    case 0x007FE000u: return 0x400000u;
    case 0x01FFE000u: return 0x1000000u;
    default:          return 0x1000u;
    }
}

static uint32_t translate_vaddr_locked(uint32_t addr) {
    if (addr >= 0x80000000u && addr < 0xC0000000u) {
        return addr & 0x1FFFFFFFu;
    }
    if (addr >= 0x00200000u && addr < 0x00400000u) {
        return addr - 0x00200000u;
    }
    if (addr >= 0x00400000u && addr < 0x00480000u) {
        return addr + 0x00380000u;
    }
    for (size_t i = 0; i < kNumTlbEntries; i++) {
        const ArmTlbEntry &e = g_tlb[i];
        if (!e.valid) continue;
        const uint32_t vbase = e.vaddr & ~(e.page_size * 2u - 1u);
        if (addr >= vbase && addr < vbase + e.page_size) {
            if (e.even_paddr >= 0) {
                return static_cast<uint32_t>(e.even_paddr) + (addr - vbase);
            }
        } else if (addr >= vbase + e.page_size && addr < vbase + e.page_size * 2u) {
            if (e.odd_paddr >= 0) {
                return static_cast<uint32_t>(e.odd_paddr) + (addr - (vbase + e.page_size));
            }
        }
    }
    return addr & 0x1FFFFFFFu;
}

static uint8_t *resolve_dma_host_ptr(uint8_t *rdram, uint32_t dram_addr, bool *is_kuseg_ext) {
    if (is_kuseg_ext) *is_kuseg_ext = false;
    if (!rdram) return nullptr;
    if (dram_addr >= 0x80000000u && dram_addr < 0xC0000000u) {
        const uint32_t phys = dram_addr & 0x1FFFFFFFu;
        if (phys >= 0x00780000u && phys < 0x00800000u && is_kuseg_ext) {
            *is_kuseg_ext = true;
        }
        return (phys < kPhysRamLimit) ? (rdram + phys) : nullptr;
    }
    if (dram_addr >= 0x00200000u && dram_addr < 0x00400000u) {
        return rdram + 0x80000000ull + dram_addr;
    }
    if (dram_addr >= 0x00400000u && dram_addr < 0x00480000u) {
        if (is_kuseg_ext) *is_kuseg_ext = true;
        return rdram + 0x80000000ull + dram_addr;
    }
    if (dram_addr >= 0x00480000u && dram_addr < 0x04000000u) {
        return rdram + 0x80000000ull + dram_addr;
    }
    return rdram + (dram_addr & 0x1FFFFFFFu);
}

static void perform_pi_rom_dma(uint8_t *rdram, int32_t dir, uint32_t dev_addr, uint32_t dram_addr, uint32_t size) {
    if (!rdram || dir != 0 || size == 0u) {
        return;
    }
    armorines_ensure_kuseg_rw(rdram);
    const uint32_t rom_off = dev_addr & 0x0FFFFFFFu;
    std::span<const uint8_t> rom = recomp::get_rom();
    if (rom_off >= rom.size()) {
        return;
    }

    bool ext_mirror = false;
    uint8_t *dst = resolve_dma_host_ptr(rdram, dram_addr, &ext_mirror);
    if (!dst) {
        return;
    }

    const uint32_t copy_len = std::min<uint32_t>(size, static_cast<uint32_t>(rom.size() - rom_off));
    const uint32_t base_off = (dram_addr >= 0x80000000u)
        ? (dram_addr & 0x1FFFFFFFu)
        : dram_addr;

    for (uint32_t i = 0; i < copy_len; i++) {
        const uint32_t byte_off = base_off + i;
        uint8_t *p = (dram_addr >= 0x80000000u)
            ? (rdram + (byte_off ^ 3u))
            : (rdram + 0x80000000ull + (byte_off ^ 3u));
        *p = rom[rom_off + i];
        if (ext_mirror) {
            if (dram_addr >= 0x00400000u && dram_addr < 0x00480000u) {
                const uint32_t phys_off = (dram_addr - 0x00400000u + 0x00780000u + i) ^ 3u;
                rdram[phys_off] = rom[rom_off + i];
            } else if (base_off >= 0x00780000u && base_off < 0x00800000u) {
                const uint32_t va_off = (base_off - 0x00780000u + 0x00400000u + i) ^ 3u;
                rdram[0x80000000ull + va_off] = rom[rom_off + i];
            }
        }
    }

    uint32_t mq = 0u;
    uint32_t msg = 0u;
    {
        std::lock_guard<std::mutex> lock(g_shim_mutex);
        mq = g_pi_event_mq;
        msg = g_pi_event_msg;
    }
    if (mq != 0u) {
        ultramodern::enqueue_external_message_src(
            static_cast<PTR(OSMesgQueue)>(mq),
            static_cast<OSMesg>(msg),
            false,
            ultramodern::EventMessageSource::Pi);
    }
}
} // namespace

void armorines_osSetEventMesg_bridge(uint8_t *rdram, recomp_context *ctx) {
    if (!ctx) return;
    const uint32_t event_id = static_cast<uint32_t>(ctx->r4);
    if (event_id == kOsEventPi) {
        std::lock_guard<std::mutex> lock(g_shim_mutex);
        g_pi_event_mq = static_cast<uint32_t>(ctx->r5);
        g_pi_event_msg = static_cast<uint32_t>(ctx->r6);
        return;
    }
    osSetEventMesg_recomp(rdram, ctx);
}

void armorines_osPiRawStartDma_bridge(uint8_t *rdram, recomp_context *ctx) {
    if (!ctx) return;
    perform_pi_rom_dma(
        rdram,
        static_cast<int32_t>(ctx->r4),
        static_cast<uint32_t>(ctx->r5),
        static_cast<uint32_t>(ctx->r6),
        static_cast<uint32_t>(ctx->r7));
    ctx->r2 = 0;
}

void armorines_osEPiRawStartDma_bridge(uint8_t *rdram, recomp_context *ctx) {
    if (!ctx) return;
    const uint32_t size = rdram ? static_cast<uint32_t>(MEM_W(0x10, ctx->r29)) : 0u;
    perform_pi_rom_dma(
        rdram,
        static_cast<int32_t>(ctx->r5),
        static_cast<uint32_t>(ctx->r6),
        static_cast<uint32_t>(ctx->r7),
        size);
    ctx->r2 = 0;
}

void armorines_osVirtualToPhysical_bridge(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (!ctx) return;
    const uint32_t vaddr = static_cast<uint32_t>(ctx->r4);
    std::lock_guard<std::mutex> lock(g_shim_mutex);
    ctx->r2 = static_cast<int32_t>(translate_vaddr_locked(vaddr));
}

void armorines_hook_osMapTLB(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    armorines_ensure_kuseg_rw(rdram);

    const uint32_t index = static_cast<uint32_t>(ctx->r4);
    const uint32_t pm    = static_cast<uint32_t>(ctx->r5);
    const uint32_t vaddr = static_cast<uint32_t>(ctx->r6);
    const int32_t even_p = static_cast<int32_t>(ctx->r7);
    const int32_t odd_p  = static_cast<int32_t>(MEM_W(0x10, ctx->r29));

    if (index >= kNumTlbEntries) {
        return;
    }

    std::lock_guard<std::mutex> lock(g_shim_mutex);
    ArmTlbEntry &e = g_tlb[index];
    e.valid = true;
    e.vaddr = vaddr;
    e.even_paddr = even_p;
    e.odd_paddr = odd_p;
    e.page_size = pagemask_to_size(pm);
}

void armorines_hook_osUnmapTLB(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (!ctx) return;
    const uint32_t index = static_cast<uint32_t>(ctx->r4);
    if (index < kNumTlbEntries) {
        std::lock_guard<std::mutex> lock(g_shim_mutex);
        g_tlb[index] = ArmTlbEntry{};
    }
}

void armorines_osUnmapTLBAll_bridge(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    (void)ctx;
    std::lock_guard<std::mutex> lock(g_shim_mutex);
    for (size_t i = 0; i < kNumTlbEntries; i++) {
        g_tlb[i] = ArmTlbEntry{};
    }
}

void armorines_osPfsIsPlug_ext_bridge(uint8_t *rdram, recomp_context *ctx) {
    osPfsIsPlug_recomp(rdram, ctx);
}

void armorines_osMotorInit_bridge(uint8_t *rdram, recomp_context *ctx) {
    if (!ctx) return;
    const uint32_t pfs_addr = static_cast<uint32_t>(ctx->r5);
    /* Save Manager (.ext1) probes 0x80125FC0..0x80126180 assuming mutually exclusive paks;
     * return PFS_ERR_DEVICE for those probe handles so it proceeds to osPfsInitPak. */
    if (pfs_addr >= 0x80125FC0u && pfs_addr < 0x80126180u) {
        if (rdram) {
            const gpr pfs_gpr = static_cast<gpr>(static_cast<int32_t>(pfs_addr));
            MEM_W(0x00, pfs_gpr) = 0;
            MEM_B(0x65, pfs_gpr) = static_cast<int8_t>(0xFFu);
        }
        ctx->r2 = 11;
        return;
    }
    osMotorInit_recomp(rdram, ctx);
}

void armorines_osAiSetNextBuffer_bridge(uint8_t *rdram, recomp_context *ctx) {
    if (!ctx) return;
    const int32_t byte_len = static_cast<int32_t>(ctx->r5);
    if (byte_len <= 0 || byte_len > 0x20000) {
        ctx->r2 = 0;
        return;
    }
    const uint32_t byte_count = static_cast<uint32_t>(byte_len);
    uint32_t rate = ArmAudio_GetSampleRate();
    if (rate < 4000u) {
        rate = 32000u;
    }
    const uint64_t raw_us = std::clamp<uint64_t>(
        (static_cast<uint64_t>(byte_count) * 1000000ULL) / (static_cast<uint64_t>(rate) * 4ULL),
        4000ULL, 60000ULL);
    const uint32_t speed_mult = std::max<uint32_t>(1u, ultramodern::get_speed_multiplier());
    const uint64_t scaled_us = std::max<uint64_t>(1000ULL, raw_us / speed_mult);
    {
        std::lock_guard<std::mutex> lock(g_shim_mutex);
        const auto now = std::chrono::steady_clock::now();
        g_ai_drain_until = std::max(now, g_ai_drain_until) + std::chrono::microseconds(scaled_us);
        g_ai_last_scaled_dur_us = scaled_us;
        g_ai_polls_without_dma = 0u;
    }
    osAiSetNextBuffer_recomp(rdram, ctx);
}

void armorines_osAiGetStatus_bridge(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (!ctx) return;
    std::lock_guard<std::mutex> lock(g_shim_mutex);
    const auto now = std::chrono::steady_clock::now();
    const uint64_t buffered_us = (g_ai_drain_until > now)
        ? static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(g_ai_drain_until - now).count())
        : 0ULL;
    const uint64_t full_thresh_us = (g_ai_last_scaled_dur_us * 3ULL) / 2ULL;
    if (buffered_us >= full_thresh_us || g_ai_polls_without_dma >= 1u || g_ai_burst_iters >= 3u) {
        g_ai_polls_without_dma = 0u;
        g_ai_burst_iters = 0u;
        ctx->r2 = (buffered_us > 0ULL) ? static_cast<int32_t>(0xC0000000u) : static_cast<int32_t>(0x80000000u);
        return;
    }
    g_ai_polls_without_dma++;
    g_ai_burst_iters++;
    ctx->r2 = (buffered_us > 0ULL) ? static_cast<int32_t>(0x40000000u) : 0;
}

void armorines_host_set_control_config(int profile, float twin_sens, float mouse_sens, int invert_x, int invert_y) {
    g_control_profile.store(profile, std::memory_order_relaxed);
    g_twin_stick_sens.store(twin_sens, std::memory_order_relaxed);
    g_mouse_sens.store(mouse_sens, std::memory_order_relaxed);
    g_invert_look_x.store(invert_x, std::memory_order_relaxed);
    g_invert_look_y.store(invert_y, std::memory_order_relaxed);
}

void armorines_hook_post_world_input(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    const uint32_t input_addr = static_cast<uint32_t>(ctx->r4);
    const uint32_t actor_addr = static_cast<uint32_t>(ctx->r5);
    if (!is_valid_kseg0(input_addr, 0x38u) || !is_valid_kseg0(actor_addr, 0x7B0u)) {
        return;
    }
    const int32_t port_idx = MEM_W(0x56C, static_cast<gpr>(static_cast<int32_t>(actor_addr)));
    if (port_idx != 0) {
        return;
    }
    const uint32_t profile_addr = static_cast<uint32_t>(
        MEM_W(0x570, static_cast<gpr>(static_cast<int32_t>(actor_addr))));
    const int prof = g_control_profile.load(std::memory_order_relaxed);
    if (prof != ARMORINES_PROFILE_MOUSE_KEYBOARD) {
        if (g_saved_look_spring_valid && is_valid_kseg0(profile_addr, 0x30u)) {
            MEM_B(0x2F, static_cast<gpr>(static_cast<int32_t>(profile_addr))) =
                static_cast<int8_t>(g_saved_look_spring_val);
            g_saved_look_spring_valid = false;
        }
        return;
    }

    if (is_valid_kseg0(profile_addr, 0x30u)) {
        const gpr profile_gpr = static_cast<gpr>(static_cast<int32_t>(profile_addr));
        if (!g_saved_look_spring_valid) {
            g_saved_look_spring_val = static_cast<uint8_t>(MEM_BU(0x2F, profile_gpr));
            g_saved_look_spring_valid = true;
        }
        MEM_B(0x2F, profile_gpr) = 0; /* Disable Look Spring (auto-level) in Mouse & Keyboard mode */
    }

    if (ArmMenuMouse_DetectMenuMode(rdram)) {
        return;
    }

    ArmModernInputState mod{};
    ArmControls_PeekModernInput(&mod);

    write_rdram_f32(rdram, input_addr + 0x00u, 0.0f);       /* look_yaw_00 */
    write_rdram_f32(rdram, input_addr + 0x14u, 0.0f);       /* curved_yaw_14 */
    write_rdram_f32(rdram, input_addr + 0x08u, mod.move_x); /* move_x_08 (A=-1, D=+1) */
    write_rdram_f32(rdram, input_addr + 0x1Cu, mod.move_x); /* curved_move_x_1c */
    write_rdram_f32(rdram, input_addr + 0x0Cu, mod.move_y); /* move_y_0c (W=+1, S=-1) */
    write_rdram_f32(rdram, input_addr + 0x20u, mod.move_y); /* curved_move_y_20 */

    const gpr btns_gpr = static_cast<gpr>(static_cast<int32_t>(input_addr + 0x24u));
    const uint32_t cur_btns = static_cast<uint32_t>(MEM_W(0, btns_gpr));
    MEM_W(0, btns_gpr) = static_cast<int32_t>(cur_btns & ~0x8000u); /* Suppress WORLD_EVT_BTN_RESET_LOOK */
}

void armorines_hook_post_actor_aim(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    if (g_control_profile.load(std::memory_order_relaxed) != ARMORINES_PROFILE_MOUSE_KEYBOARD) {
        return;
    }
    if (ArmMenuMouse_DetectMenuMode(rdram)) {
        return;
    }

    const uint32_t actor_addr = static_cast<uint32_t>(ctx->r16);
    const uint32_t pose_addr = static_cast<uint32_t>(ctx->r18);
    const uint32_t params_addr = static_cast<uint32_t>(ctx->r17);
    if (!is_valid_kseg0(actor_addr, 0xC84u) || !is_valid_kseg0(pose_addr, 0x60u)) {
        return;
    }
    const gpr actor_gpr = static_cast<gpr>(static_cast<int32_t>(actor_addr));
    if (MEM_W(0x56C, actor_gpr) != 0 || MEM_W(0xC80, actor_gpr) != 0) {
        return;
    }

    ArmModernInputState mod{};
    ArmControls_ConsumeModernInput(&mod);

    const bool aiming = mod.aim_held || (read_rdram_f32(rdram, actor_addr + 0x7A4u) > 0.05f);
    const float eff = ArmControls_ComputeEffectiveMouseSens(
        g_mouse_sens.load(std::memory_order_relaxed), aiming);

    constexpr float kMouseYawRadPerPx = (2.4f / 3.0f) / 651.89862f;       /* 0.00122718 rad/px (TWINE 1:1) */
    constexpr float kMousePitchRadPerPx = (0.0022f / 3.0f) * 1.57079632679f; /* 0.00115192 rad/px (TWINE 1:1) */
    const float x_sign = (g_invert_look_x.load(std::memory_order_relaxed) != 0) ? -1.0f : 1.0f;
    const float y_sign = (g_invert_look_y.load(std::memory_order_relaxed) != 0) ? -1.0f : 1.0f;

    const float yaw_delta = mod.mouse_dx * kMouseYawRadPerPx * eff * x_sign;
    const float pitch_delta = -mod.mouse_dy * kMousePitchRadPerPx * eff * y_sign;

    if (yaw_delta != 0.0f) {
        const float cur_yaw = read_rdram_f32(rdram, pose_addr + 0x5Cu);
        write_rdram_f32(rdram, pose_addr + 0x5Cu, cur_yaw + yaw_delta);
    }

    float min_p = -1.50f;
    float max_p = 1.50f;
    if (is_valid_kseg0(params_addr, 0x18u)) {
        const float tbl_min = read_rdram_f32(rdram, params_addr + 0x10u);
        const float tbl_max = read_rdram_f32(rdram, params_addr + 0x14u);
        if (tbl_min < -0.05f && tbl_min >= -1.58f) {
            min_p = std::max(-1.50f, tbl_min);
        }
        if (tbl_max > 0.05f && tbl_max <= 1.58f) {
            max_p = std::min(1.50f, tbl_max);
        }
    }

    float cur_pitch = read_rdram_f32(rdram, actor_addr + 0x6D0u);
    if (pitch_delta != 0.0f) {
        cur_pitch = std::clamp(cur_pitch + pitch_delta, min_p, max_p);
        write_rdram_f32(rdram, actor_addr + 0x6D0u, cur_pitch);
    }

    /* Keep WorldEvtInputState pitch normalized to current pitch_6d0 so Math_Calc_0063 has zero drift. */
    const float norm_pitch = (cur_pitch < 0.0f)
        ? ((min_p < -0.01f) ? (cur_pitch / min_p) : 0.0f)
        : ((max_p > 0.01f) ? (-cur_pitch / max_p) : 0.0f);
    const float clamped_norm = std::clamp(norm_pitch, -1.0f, 1.0f);
    write_rdram_f32(rdram, actor_addr + 0x64Cu, clamped_norm);
    write_rdram_f32(rdram, actor_addr + 0x660u, clamped_norm);
}

void armorines_hook_poll_savestate(uint8_t *rdram, recomp_context *ctx) {
    ArmSaveState_ServiceFromRuntime(rdram, ctx ? static_cast<uint32_t>(ctx->r29) : 0u);
}

void armorines_hook_frontend_tick(uint8_t *rdram, recomp_context *ctx) {
    (void)ctx;
    ArmMenuMouse_OnFrontendTick(rdram);
}

void armorines_hook_menu_begin_draw(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    ArmMenuMouse_OnMenuBeginDraw(rdram, static_cast<uint32_t>(ctx->r4));
}

void armorines_hook_menu_record_item(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    const uint32_t item_addr = static_cast<uint32_t>(ctx->r4);
    uint32_t def_flags = 0u;
    bool has_action = false;
    if (item_addr != 0u) {
        const uint32_t def_addr = static_cast<uint32_t>(MEM_W(0x18, ctx->r4));
        if (def_addr != 0u) {
            const gpr def_gpr = static_cast<gpr>(static_cast<int32_t>(def_addr));
            def_flags = static_cast<uint32_t>(MEM_W(0x04, def_gpr));
            has_action = (static_cast<uint32_t>(MEM_W(0x1C, def_gpr)) != 0u);
        }
    }
    ArmMenuMouse_OnMenuRecordItem(
        rdram,
        static_cast<uint32_t>(ctx->r19), /* $s3 = SwarmMenuInstance * */
        static_cast<int32_t>(ctx->r17),  /* $s1 = item_idx */
        item_addr,                       /* $a0 = SwarmMenuItem * */
        static_cast<uint32_t>(ctx->r5),  /* $a1 = &draw_metrics ($sp + 0x60) */
        def_flags,
        has_action);
}

void armorines_hook_menu_mouse_input(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    ArmMenuMouse_OnMenuUpdateInput(
        rdram,
        static_cast<uint32_t>(ctx->r17),  /* $s1 = SwarmMenuInstance * */
        static_cast<uint32_t>(ctx->r20)); /* $s4 = SwarmMenuStack * */
}

void armorines_hook_widen_frustum(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    const float aspect_scale = ArmRenderer_GetWidescreenAspectScale();
    if (aspect_scale <= 1.001f) {
        return;
    }

    const uint32_t cam = static_cast<uint32_t>(ctx->r19); /* $s3 = AiCameraState * */
    if (!is_valid_kseg0(cam, 0x300u)) {
        return;
    }

    const int32_t screen_w = MEM_W(0, static_cast<gpr>(static_cast<int32_t>(0x800C3860u))); /* kAnimTable_0016 */
    if (screen_w > 0) {
        const float vp_w = read_rdram_f32(rdram, cam + 0x28Cu);
        if (vp_w < static_cast<float>(screen_w) * 0.9f) {
            return; /* Keep 2P vertical / 4P splitscreen viewports at 4:3 culling */
        }
    }

    ctx->f2.fl *= aspect_scale * 1.08f;
}

void armorines_hook_menu_si_sync(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    const gpr timer_addr = static_cast<gpr>(static_cast<int32_t>(0x800C33E0u));
    const int32_t rem = MEM_W(0, timer_addr) - 1;
    MEM_W(0, timer_addr) = rem;
    if (rem < 0) {
        MEM_W(0, timer_addr) = 0x14;
        const gpr saved_ra = ctx->r31;
        ctx->r4 = 1;
        CoreCmd_Update_0064(rdram, ctx);
        const gpr si_state_addr = static_cast<gpr>(static_cast<int32_t>(0x800F8000u));
        const uint8_t prev_state = static_cast<uint8_t>(MEM_BU(0, si_state_addr));
        if (prev_state != 2u) {
            MEM_B(0, si_state_addr) = 1;
            ctx->r4 = static_cast<gpr>(static_cast<int32_t>(0x800F8048u)); /* &gCoreState_0103 */
            ctx->r5 = static_cast<gpr>(static_cast<int32_t>(0x800F8020u)); /* &gCoreState_0098 */
            ctx->r6 = 0; /* OS_MESG_NOBLOCK: dequeue any in-flight SI message without deadlocking */
            osRecvMesg_recomp(rdram, ctx);
        }
        MEM_B(0, si_state_addr) = 2;
        CoreCmd_Update_0065(rdram, ctx);
        ctx->r31 = saved_ra;
    }
    ctx->r2 = 0;
}

void armorines_hook_rnc1_decompress(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;

    struct Rnc1TableEntry {
        uint16_t mask;
        uint16_t code;
        uint16_t extra_mask;
        uint8_t code_len;
        uint8_t symbol;
    };
    struct Rnc1HuffTable {
        Rnc1TableEntry entries[32]{};
        uint32_t count = 0;
    };

    auto read_u8 = [&](uint32_t addr) -> uint8_t {
        return static_cast<uint8_t>(MEM_BU(0, static_cast<gpr>(static_cast<int32_t>(addr))));
    };
    auto write_u8 = [&](uint32_t addr, uint8_t val) {
        MEM_B(0, static_cast<gpr>(static_cast<int32_t>(addr))) = static_cast<int8_t>(val);
    };

    uint32_t src_cur = static_cast<uint32_t>(ctx->r4);
    uint32_t dst_cur = static_cast<uint32_t>(ctx->r5);
    const uint32_t src_end = src_cur + static_cast<uint32_t>(ctx->r6);
    const uint32_t dst_end = dst_cur + static_cast<uint32_t>(ctx->r7);

    uint32_t bit_buffer = (static_cast<uint32_t>(read_u8(src_cur + 1u)) << 8) |
                          static_cast<uint32_t>(read_u8(src_cur));
    int32_t bit_count = 0;

    auto refill_bits = [&](int32_t &req_bits) {
        const int32_t old_bits = bit_count + req_bits;
        const uint32_t next_low = static_cast<uint32_t>(read_u8(src_cur + 2u)) << 16;
        const uint32_t next_high = static_cast<uint32_t>(read_u8(src_cur + 3u)) << 24;
        bit_buffer >>= static_cast<uint32_t>(old_bits);
        src_cur += 2u;
        bit_buffer |= next_high | next_low;
        req_bits -= old_bits;
        bit_count = 16 - req_bits;
    };

    auto input_bits = [&](uint32_t mask, int32_t nbits) -> uint32_t {
        const uint32_t val = bit_buffer & mask;
        int32_t req = nbits;
        bit_count -= nbits;
        if (bit_count < 0) {
            refill_bits(req);
        }
        bit_buffer >>= static_cast<uint32_t>(req);
        return val;
    };

    auto make_huff_table = [&](Rnc1HuffTable &table) {
        uint8_t lengths[32]{};
        table.count = 0;
        const int32_t num_syms = static_cast<int32_t>(input_bits(0x1Fu, 5));
        if (num_syms <= 0) {
            return;
        }
        for (int32_t sym = 0; sym < num_syms; sym++) {
            lengths[sym] = static_cast<uint8_t>(input_bits(0xFu, 4));
        }

        uint32_t step = 0x80000000u;
        uint32_t huff_code = 0u;
        uint32_t entry_idx = 0u;
        for (int32_t bit_len = 1; bit_len <= 16; bit_len++) {
            for (int32_t sym = 0; sym < num_syms; sym++) {
                if (lengths[sym] == static_cast<uint8_t>(bit_len) && entry_idx < 32u) {
                    uint32_t swapped = (huff_code >> 16) | (huff_code << 16);
                    uint32_t rev = 0u;
                    for (int32_t b = 0; b < bit_len; b++) {
                        const uint32_t top_bit = (swapped & 0x8000u) ? 0x8000u : 0u;
                        swapped <<= 1;
                        rev = ((rev & 0xFFFFu) >> 1) | top_bit;
                    }
                    table.entries[entry_idx].mask = static_cast<uint16_t>((1u << static_cast<uint32_t>(bit_len)) - 1u);
                    table.entries[entry_idx].code = static_cast<uint16_t>(rev >> static_cast<uint32_t>(16 - bit_len));
                    table.entries[entry_idx].code_len = static_cast<uint8_t>(bit_len);
                    table.entries[entry_idx].symbol = static_cast<uint8_t>(sym);
                    table.entries[entry_idx].extra_mask =
                        (sym > 0) ? static_cast<uint16_t>((1u << static_cast<uint32_t>(sym - 1)) - 1u) : 0xFFFFu;
                    huff_code += step;
                    entry_idx++;
                }
            }
            step >>= 1;
        }
        table.count = entry_idx;
    };

    auto decode_huff_value = [&](const Rnc1HuffTable &table) -> uint32_t {
        uint32_t idx = 0u;
        while (idx < table.count &&
               (bit_buffer & table.entries[idx].mask) != table.entries[idx].code) {
            idx++;
        }
        if (idx >= table.count) {
            return 0u;
        }
        const Rnc1TableEntry &e = table.entries[idx];
        int32_t req = static_cast<int32_t>(e.code_len);
        bit_count -= req;
        if (bit_count < 0) {
            refill_bits(req);
        }
        bit_buffer >>= static_cast<uint32_t>(req);

        uint32_t decoded = e.symbol;
        if (e.symbol >= 2u) {
            const uint32_t extra_bits = static_cast<uint32_t>(e.symbol) - 1u;
            const uint32_t extra_val = bit_buffer & e.extra_mask;
            int32_t req_extra = static_cast<int32_t>(extra_bits);
            bit_count -= req_extra;
            if (bit_count < 0) {
                refill_bits(req_extra);
            }
            bit_buffer >>= static_cast<uint32_t>(req_extra);
            decoded = (1u << extra_bits) | extra_val;
        }
        return decoded;
    };

    (void)input_bits(2u, 2);

    Rnc1HuffTable raw_table{};
    Rnc1HuffTable dist_table{};
    Rnc1HuffTable len_table{};

    while (src_cur < src_end && dst_cur < dst_end) {
        make_huff_table(raw_table);
        make_huff_table(dist_table);
        make_huff_table(len_table);

        uint32_t chunk_rem = (input_bits(0xFFFFFFFFu, 16) - 1u) & 0xFFFFu;
        for (;;) {
            const uint32_t raw_count = decode_huff_value(raw_table);
            if (raw_count > 0u) {
                for (uint32_t i = 0u; i < raw_count && dst_cur < dst_end; i++) {
                    write_u8(dst_cur++, read_u8(src_cur++));
                }
                const uint32_t lookahead = (static_cast<uint32_t>(read_u8(src_cur + 1u)) << 8) |
                                           static_cast<uint32_t>(read_u8(src_cur));
                const uint32_t keep_mask = (1u << static_cast<uint32_t>(bit_count)) - 1u;
                bit_buffer = (bit_buffer & keep_mask) | (lookahead << static_cast<uint32_t>(bit_count));
            }
            if (chunk_rem == 0u || dst_cur >= dst_end) {
                break;
            }
            chunk_rem--;

            const uint32_t match_dist = decode_huff_value(dist_table);
            const uint32_t match_len = decode_huff_value(len_table) + 2u;
            uint32_t match_src = dst_cur - match_dist - 1u;
            for (uint32_t i = 0u; i < match_len && dst_cur < dst_end; i++) {
                write_u8(dst_cur++, read_u8(match_src++));
            }
        }
    }
}

void __osPiCreateAccessQueue_recomp(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (ctx) ctx->r2 = 0;
}

void osPiRawWriteIo_recomp(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (ctx) ctx->r2 = 0;
}

void osPiRawReadIo_recomp(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    const uint32_t dev_addr = static_cast<uint32_t>(ctx->r4) & 0x0FFFFFFFu;
    const gpr out_ptr = ctx->r5;
    uint32_t word = 0u;
    std::span<const uint8_t> rom = recomp::get_rom();
    if (dev_addr + 4u <= rom.size()) {
        word = (static_cast<uint32_t>(rom[dev_addr + 0]) << 24) |
               (static_cast<uint32_t>(rom[dev_addr + 1]) << 16) |
               (static_cast<uint32_t>(rom[dev_addr + 2]) << 8) |
               static_cast<uint32_t>(rom[dev_addr + 3]);
    }
    if (out_ptr != 0) {
        MEM_W(0, out_ptr) = static_cast<int32_t>(word);
    }
    ctx->r2 = 0;
}

void __osSiRawStartDma_recomp(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (ctx) ctx->r2 = 0;
}

void __osSpSetStatus_recomp(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    (void)ctx;
}

void __osDispatchThread_ignore(uint8_t *rdram, recomp_context *ctx) { (void)rdram; (void)ctx; }
void __osEnqueueThread_ignore(uint8_t *rdram, recomp_context *ctx) { (void)rdram; (void)ctx; }
void __osException_ignore(uint8_t *rdram, recomp_context *ctx) { (void)rdram; (void)ctx; }
void __osGetSR_boot_ignore(uint8_t *rdram, recomp_context *ctx) { (void)rdram; if (ctx) ctx->r2 = 0; }
void __osNmiHandler_ignore(uint8_t *rdram, recomp_context *ctx) { (void)rdram; (void)ctx; }
void __osPopThread2_ignore(uint8_t *rdram, recomp_context *ctx) { (void)rdram; if (ctx) ctx->r2 = 0; }
void __osPopThread_ignore(uint8_t *rdram, recomp_context *ctx) { (void)rdram; if (ctx) ctx->r2 = 0; }
void __osProbeTLB_ignore(uint8_t *rdram, recomp_context *ctx) { (void)rdram; if (ctx) ctx->r2 = -1; }
void __osSetSR_boot_ignore(uint8_t *rdram, recomp_context *ctx) { (void)rdram; (void)ctx; }
void armorines_osInitCommon_ignore(uint8_t *rdram, recomp_context *ctx) { (void)rdram; (void)ctx; }

void armorines_osSetThreadPri_bridge(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    PTR(OSThread) t_ = static_cast<PTR(OSThread)>(ctx->r4);
    const OSPri pri = static_cast<OSPri>(ctx->r5);
    if (t_ == NULLPTR) {
        t_ = ultramodern::this_thread();
        if (t_ == NULLPTR) return;
    }
    OSThread *t = TO_PTR(OSThread, t_);
    if (t->priority != pri) {
        t->priority = pri;
        const PTR(PTR(OSThread)) q = t->queue;
        if (t_ != ultramodern::this_thread() && t->state != OSThreadState::STOPPED && q != NULLPTR) {
            if (q == ultramodern::running_queue) {
                std::vector<PTR(OSThread)> held;
                bool found = false;
                while (!ultramodern::thread_queue_empty(PASS_RDRAM q)) {
                    PTR(OSThread) item = ultramodern::thread_queue_pop(PASS_RDRAM q);
                    if (item == t_) {
                        found = true;
                    } else {
                        held.push_back(item);
                    }
                }
                for (PTR(OSThread) item : held) {
                    ultramodern::thread_queue_insert(PASS_RDRAM q, item);
                }
                if (found) {
                    ultramodern::thread_queue_insert(PASS_RDRAM q, t_);
                }
            } else {
                PTR(OSThread) *cur = TO_PTR(PTR(OSThread), q);
                bool found = false;
                while (*cur != NULLPTR) {
                    if (*cur == t_) {
                        *cur = TO_PTR(OSThread, *cur)->next;
                        t->next = NULLPTR;
                        t->queue = NULLPTR;
                        found = true;
                        break;
                    }
                    cur = &TO_PTR(OSThread, *cur)->next;
                }
                if (found) {
                    ultramodern::thread_queue_insert(PASS_RDRAM q, t_);
                }
            }
        }
        ultramodern::check_running_queue(PASS_RDRAM1);
    }
}

} // extern "C"
