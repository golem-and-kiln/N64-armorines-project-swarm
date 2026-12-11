#include "port/menu_mouse.h"
#include "port/controls.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <mutex>

namespace {
constexpr uint32_t kRdramSize = 0x00800000u;

/* Verified against Armorines semantic decomp & symbol_addrs.txt: */
constexpr uint32_t kAddrSkipLock        = 0x800B82F4u; /* kMenuTable_0025: Legal screen 4s lock (s32) */
constexpr uint32_t kAddrScreenWidth     = 0x800C3860u; /* kAnimTable_0016 (s32) */
constexpr uint32_t kAddrScreenHeight    = 0x800C3864u; /* kAnimTable_0017 (s32) */
constexpr uint32_t kAddrAggregateCtrl   = 0x800F7568u; /* gActorState_0073: aggregate frontend controller */
constexpr uint32_t kAddrFrontendSkipBtn = 0x800F7618u; /* gAiState_0036: checked by Menu_Calc_0007 (s32) */
constexpr uint32_t kAddrPort0Ctrl       = 0x800F77A0u; /* gActorState_0074[0]: Port 0 controller slot */
constexpr uint32_t kAddrUiFlag          = 0x8010AD08u; /* gRenderState_0106 (u32) */
constexpr uint32_t kAddrGlobalMenuStack = 0x80114C3Cu; /* gActorState_0083: list.head at +0x00 (u32) */
constexpr uint32_t kAddrWorldStateId    = 0x80115AECu; /* gWorldState_0097: current world->state_id (s32) */
constexpr uint32_t kAddrWorldNextState  = 0x80115AF0u; /* gAiState_0052: world->next_state_id (s32) */
constexpr uint32_t kAddrWorldFadeMode   = 0x80115AF5u; /* world->fade_mode (u8: 0=IDLE,1=IN,2=OUT) */
constexpr uint32_t kAddrPauseFlag       = 0x80115B08u; /* gWorldState_0098: direct s32 pause flag */

constexpr uint32_t kWorldStateGameplay  = 0x0Cu;
constexpr uint8_t  kFadeModeOut         = 2u;

/* SwarmMenuInstance / SwarmMenuItem / SwarmMenuController layout (swarm_ai_part10.h / part11.h) */
constexpr uint32_t kMenuOffSelectedIdx  = 0x00u; /* s16 */
constexpr uint32_t kMenuOffItems        = 0x0Cu; /* u32 */
constexpr uint32_t kMenuOffItemCount    = 0x10u; /* s32 */
constexpr uint32_t kMenuOffCtrl         = 0x20u; /* u32 */
constexpr uint32_t kMenuOffState        = 0x28u; /* s16 (0=OPENING,1=FADE_IN,2=ACTIVE,3=FADE_OUT,4=CLOSING) */
constexpr uint32_t kMenuOffViewport     = 0x40u; /* u32 (SwarmViewport *) */
constexpr uint32_t kMenuOffNext         = 0x1D0u;/* u32 (0 for top-most menu in stack) */

constexpr uint32_t kItemStride          = 0x28u;
constexpr uint32_t kItemOffType         = 0x04u; /* s16 (2 = SLIDER, 3 = 3D MODEL) */
constexpr uint32_t kItemOffFlags        = 0x08u; /* u32 */
constexpr uint32_t kItemOffData         = 0x14u; /* u32 */
constexpr uint32_t kItemOffDef          = 0x18u; /* u32 */
constexpr uint32_t kItemOffSliderVal    = 0x1Cu; /* s32 (0..255) */

constexpr uint32_t kPreviewOffPosX      = 0x0Cu; /* f32 camera-relative offset X */
constexpr uint32_t kPreviewOffPosY      = 0x10u; /* f32 camera-relative offset Y */
constexpr uint32_t kPreviewOffPosZ      = 0x14u; /* f32 camera-relative offset Z */
constexpr uint32_t kPreviewOffWidth     = 0x24u; /* s32 layout width */
constexpr uint32_t kPreviewOffHeight    = 0x28u; /* s32 layout height */

constexpr uint32_t kViewportOffWidth    = 0x28Cu; /* f32 */
constexpr uint32_t kViewportOffHeight   = 0x290u; /* f32 */
constexpr uint32_t kViewportOffOriginX  = 0x294u; /* f32 */
constexpr uint32_t kViewportOffOriginY  = 0x298u; /* f32 */
constexpr uint32_t kViewportOffProjMtx0 = 0x380u; /* N64 fixed-point Mtx */

constexpr uint32_t kDefOffFlags         = 0x04u; /* u32 */
constexpr uint32_t kDefOffOnAction      = 0x1Cu; /* u32 */

constexpr uint32_t kMetricsOffMinX      = 0x14u; /* s32 */
constexpr uint32_t kMetricsOffMaxX      = 0x18u; /* s32 */
constexpr uint32_t kMetricsOffMinY      = 0x1Cu; /* s32 */
constexpr uint32_t kMetricsOffMaxY      = 0x20u; /* s32 */

constexpr uint32_t kCtrlOffPressed      = 0xB0u; /* u32 */
constexpr uint32_t kCtrlOffRepeat       = 0xBCu; /* u32 */

constexpr uint32_t kFlagVisible         = 0x00800000u;
constexpr uint32_t kFlagFocusable       = 0x01800000u;
constexpr uint32_t kFlagHorizAction     = 0x00400000u;
constexpr uint32_t kFlagLocked          = 0x00000200u;
constexpr int16_t  kItemTypeSlider      = 2;
constexpr int16_t  kItemTypeModel       = 3;

constexpr uint32_t kMaskConfirm         = 0x00008000u; /* ARMORINES_N64_A */
constexpr uint32_t kMaskBack            = 0x00004000u; /* ARMORINES_N64_B */
constexpr uint32_t kMaskLeftRepeat      = 0x00020202u;
constexpr uint32_t kMaskRightRepeat     = 0x00040101u;
constexpr uint32_t kMaskUpRepeat        = 0x00010808u;
constexpr uint32_t kMaskDownRepeat      = 0x00080404u;

constexpr int kMaxTrackedMenus = 4;
constexpr int kMaxMenuItems    = 32;

inline bool is_valid_kseg0(uint32_t addr, uint32_t size) {
    if (addr < 0x80000000u || addr >= 0x80800000u) return false;
    const uint32_t phys = addr & 0x1FFFFFFFu;
    return phys <= kRdramSize && size <= (kRdramSize - phys);
}

inline uint8_t read_u8_be(const uint8_t *rdram, uint32_t addr) {
    if (!rdram || !is_valid_kseg0(addr, 1u)) return 0u;
    const uint32_t phys = addr & 0x1FFFFFFFu;
    return rdram[phys ^ 3u];
}

inline void write_u8_be(uint8_t *rdram, uint32_t addr, uint8_t v) {
    if (!rdram || !is_valid_kseg0(addr, 1u)) return;
    const uint32_t phys = addr & 0x1FFFFFFFu;
    rdram[phys ^ 3u] = v;
}

inline int16_t read_s16_be(const uint8_t *rdram, uint32_t addr) {
    if (!rdram || !is_valid_kseg0(addr, 2u)) return 0;
    const uint32_t phys = addr & 0x1FFFFFFFu;
    const uint16_t hi = rdram[phys ^ 3u];
    const uint16_t lo = rdram[(phys + 1u) ^ 3u];
    return static_cast<int16_t>((hi << 8) | lo);
}

inline void write_s16_be(uint8_t *rdram, uint32_t addr, int16_t v) {
    if (!rdram || !is_valid_kseg0(addr, 2u)) return;
    const uint32_t phys = addr & 0x1FFFFFFFu;
    const uint16_t uv = static_cast<uint16_t>(v);
    rdram[phys ^ 3u] = static_cast<uint8_t>(uv >> 8);
    rdram[(phys + 1u) ^ 3u] = static_cast<uint8_t>(uv & 0xFFu);
}

inline uint32_t read_u32_be(const uint8_t *rdram, uint32_t addr) {
    if (!rdram || !is_valid_kseg0(addr, 4u)) return 0u;
    const uint32_t phys = addr & 0x1FFFFFFFu;
    const uint32_t b0 = rdram[phys ^ 3u];
    const uint32_t b1 = rdram[(phys + 1u) ^ 3u];
    const uint32_t b2 = rdram[(phys + 2u) ^ 3u];
    const uint32_t b3 = rdram[(phys + 3u) ^ 3u];
    return (b0 << 24) | (b1 << 16) | (b2 << 8) | b3;
}

inline int32_t read_s32_be(const uint8_t *rdram, uint32_t addr) {
    return static_cast<int32_t>(read_u32_be(rdram, addr));
}

inline float read_f32_be(const uint8_t *rdram, uint32_t addr) {
    const uint32_t bits = read_u32_be(rdram, addr);
    float f = 0.0f;
    std::memcpy(&f, &bits, sizeof(f));
    return f;
}

inline float read_n64_mtx_elem(const uint8_t *rdram, uint32_t mtx_addr, int row, int col) {
    const uint32_t idx = static_cast<uint32_t>(row * 4 + col);
    const int16_t int_part = read_s16_be(rdram, mtx_addr + idx * 2u);
    const uint16_t frac_part = static_cast<uint16_t>(read_s16_be(rdram, mtx_addr + 0x20u + idx * 2u));
    return static_cast<float>(int_part) + (static_cast<float>(frac_part) / 65536.0f);
}

inline void write_u32_be(uint8_t *rdram, uint32_t addr, uint32_t v) {
    if (!rdram || !is_valid_kseg0(addr, 4u)) return;
    const uint32_t phys = addr & 0x1FFFFFFFu;
    rdram[phys ^ 3u] = static_cast<uint8_t>((v >> 24) & 0xFFu);
    rdram[(phys + 1u) ^ 3u] = static_cast<uint8_t>((v >> 16) & 0xFFu);
    rdram[(phys + 2u) ^ 3u] = static_cast<uint8_t>((v >> 8) & 0xFFu);
    rdram[(phys + 3u) ^ 3u] = static_cast<uint8_t>(v & 0xFFu);
}

/* Mirror aggregate frontend controller writes into Port 0 so per-port session init sees CONFIRM/BACK. */
inline void inject_ctrl_bits(uint8_t *rdram, uint32_t ctrl_addr, uint32_t off, uint32_t bits) {
    const uint32_t cur = read_u32_be(rdram, ctrl_addr + off);
    write_u32_be(rdram, ctrl_addr + off, cur | bits);
    if (ctrl_addr == kAddrAggregateCtrl && is_valid_kseg0(kAddrPort0Ctrl, 0xC0u)) {
        const uint32_t p0 = read_u32_be(rdram, kAddrPort0Ctrl + off);
        write_u32_be(rdram, kAddrPort0Ctrl + off, p0 | bits);
    }
}

inline int64_t steady_ms_now() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}

struct ArmMenuHitbox {
    int32_t  item_idx;
    int16_t  item_type;
    uint32_t item_flags;
    uint32_t def_flags;
    bool     has_action;
    float    vx0;
    float    vy0;
    float    vx1;
    float    vy1;
};

struct ArmTrackedMenu {
    uint32_t      menu_addr;
    int64_t       last_seen_ms;
    int           count;
    ArmMenuHitbox items[kMaxMenuItems];
};

std::mutex g_menu_mutex;
ArmTrackedMenu g_tracked_menus[kMaxTrackedMenus]{};
std::atomic<bool> g_overlay_open{false};
std::atomic<int64_t> g_last_menu_tick_ms{0};
int64_t g_last_intro_skip_ms = -10000;

bool g_has_prev_hover_pos = false;
float g_prev_hover_vx = -1000.0f;
float g_prev_hover_vy = -1000.0f;

uint32_t g_last_active_menu_addr = 0u;
uint32_t g_drag_menu_addr = 0u;
int32_t g_drag_item_idx = -1;

ArmTrackedMenu *find_or_alloc_menu_locked(uint32_t menu_addr) {
    int free_slot = -1;
    int oldest_slot = 0;
    int64_t oldest_ms = g_tracked_menus[0].last_seen_ms;

    for (int i = 0; i < kMaxTrackedMenus; ++i) {
        if (g_tracked_menus[i].menu_addr == menu_addr) {
            return &g_tracked_menus[i];
        }
        if (g_tracked_menus[i].menu_addr == 0u && free_slot < 0) {
            free_slot = i;
        }
        if (g_tracked_menus[i].last_seen_ms < oldest_ms) {
            oldest_ms = g_tracked_menus[i].last_seen_ms;
            oldest_slot = i;
        }
    }
    const int idx = (free_slot >= 0) ? free_slot : oldest_slot;
    g_tracked_menus[idx].menu_addr = menu_addr;
    g_tracked_menus[idx].count = 0;
    g_tracked_menus[idx].last_seen_ms = steady_ms_now();
    return &g_tracked_menus[idx];
}

const ArmTrackedMenu *find_menu_locked(uint32_t menu_addr) {
    for (int i = 0; i < kMaxTrackedMenus; ++i) {
        if (g_tracked_menus[i].menu_addr == menu_addr) {
            return &g_tracked_menus[i];
        }
    }
    return nullptr;
}

bool is_item_selectable(const ArmMenuHitbox &hb) {
    if ((hb.item_flags & kFlagFocusable) != kFlagFocusable) return false;
    if ((hb.item_flags & kFlagLocked) != 0u) return false;
    return hb.has_action || (hb.item_type == kItemTypeSlider);
}

bool is_skippable_intro_state(uint32_t state_id) {
    switch (state_id) {
    case 1u:  /* Legal screen */
    case 2u:  /* Expansion Pak screen */
    case 3u:  /* Acclaim logo */
    case 4u:  /* Intro / Attract cutscene */
    case 6u:  /* Title / Press Start prompt */
    case 8u:  /* Demo / Attract */
    case 9u:  /* Demo / Attract */
    case 10u: /* Demo / Attract */
    case 11u: /* Credits / Ending */
        return true;
    default:
        return false;
    }
}
} // namespace

void ArmMenuMouse_WindowToN64(float wx, float wy,
                              int win_w, int win_h,
                              bool widescreen,
                              float *out_x, float *out_y) {
    (void)widescreen;
    if (!out_x || !out_y) return;
    if (win_w <= 0 || win_h <= 0) {
        *out_x = 160.0f;
        *out_y = 120.0f;
        return;
    }

    float nx = 160.0f;
    float ny = 120.0f;
    ArmControls_WindowToVirtualUI(wx, wy, win_w, win_h, &nx, &ny);
    if (nx < 0.0f) nx = 0.0f;
    if (nx > 320.0f) nx = 320.0f;
    if (ny < 0.0f) ny = 0.0f;
    if (ny > 240.0f) ny = 240.0f;

    *out_x = nx;
    *out_y = ny;
}

bool ArmMenuMouse_DetectMenuMode(const uint8_t *rdram) {
    if (!rdram) return true;

    const uint32_t state_id = read_u32_be(rdram, kAddrWorldStateId);
    const uint32_t next_state = read_u32_be(rdram, kAddrWorldNextState);
    if (state_id != kWorldStateGameplay || next_state != kWorldStateGameplay) {
        return true;
    }

    /* gWorldState_0098 (0x80115B08) is a direct s32 pause flag (CoreCmd_Get_0114), NOT a pointer. */
    if (read_u32_be(rdram, kAddrPauseFlag) != 0u) {
        return true;
    }

    if (read_u32_be(rdram, kAddrUiFlag) != 0u) {
        return true;
    }

    if (read_u32_be(rdram, kAddrGlobalMenuStack) != 0u) {
        return true;
    }

    const int64_t last_menu = g_last_menu_tick_ms.load(std::memory_order_acquire);
    if (last_menu > 0 && (steady_ms_now() - last_menu) <= 100) {
        return true;
    }

    return false;
}

bool ArmMenuMouse_IsFpsGameplay(const uint8_t *rdram) {
    return !ArmMenuMouse_DetectMenuMode(rdram);
}

void ArmMenuMouse_SetOverlayOpen(bool open) {
    const bool prev = g_overlay_open.exchange(open, std::memory_order_acq_rel);
    if (open && !prev) {
        ArmControls_DiscardPendingMenuClicks();
        (void)ArmControls_ConsumeIntroSkipEdge();
        std::lock_guard<std::mutex> lock(g_menu_mutex);
        g_last_active_menu_addr = 0u;
        g_drag_menu_addr = 0u;
        g_drag_item_idx = -1;
    }
}

void ArmMenuMouse_OnFrontendTick(uint8_t *rdram) {
    if (!rdram) return;

    const bool in_menu = ArmMenuMouse_DetectMenuMode(rdram);
    ArmControls_SetMenuMode(in_menu);
    ArmControls_SetFpsGameplay(!in_menu);

    const uint32_t state_id = read_u32_be(rdram, kAddrWorldStateId);
    const uint8_t fade_mode = read_u8_be(rdram, kAddrWorldFadeMode);
    const bool overlay_open = g_overlay_open.load(std::memory_order_acquire);

    if (is_skippable_intro_state(state_id)) {
        const int64_t now_ms = steady_ms_now();
        if (!overlay_open && fade_mode != kFadeModeOut && (now_ms - g_last_intro_skip_ms) >= 200) {
            if (ArmControls_ConsumeIntroSkipEdge()) {
                /* Unlock the Legal screen 4s guard and latch START so Menu_Calc_0007 / Credits transition once. */
                write_u32_be(rdram, kAddrSkipLock, 0u);
                write_u32_be(rdram, kAddrFrontendSkipBtn, 0x1000u);
                ArmControls_DiscardPendingMenuClicks();
                g_last_intro_skip_ms = now_ms;
            }
        } else {
            if (ArmControls_ConsumeIntroSkipEdge()) {
                ArmControls_DiscardPendingMenuClicks();
            }
        }
    } else {
        (void)ArmControls_ConsumeIntroSkipEdge();
    }
}

void ArmMenuMouse_OnMenuBeginDraw(uint8_t *rdram, uint32_t menu_addr) {
    (void)rdram;
    if (!is_valid_kseg0(menu_addr, 0x1D8u)) return;

    const int64_t now_ms = steady_ms_now();
    g_last_menu_tick_ms.store(now_ms, std::memory_order_release);

    std::lock_guard<std::mutex> lock(g_menu_mutex);
    ArmTrackedMenu *tm = find_or_alloc_menu_locked(menu_addr);
    tm->count = 0;
    tm->last_seen_ms = now_ms;
}

void ArmMenuMouse_OnMenuRecordItem(uint8_t *rdram,
                                   uint32_t menu_addr,
                                   int32_t item_idx,
                                   uint32_t item_addr,
                                   uint32_t draw_metrics_addr,
                                   uint32_t def_flags,
                                   bool has_action) {
    if (!rdram || !is_valid_kseg0(menu_addr, 0x1D8u) ||
        !is_valid_kseg0(item_addr, kItemStride) ||
        !is_valid_kseg0(draw_metrics_addr, 0x24u)) {
        return;
    }

    int32_t scr_w = read_s32_be(rdram, kAddrScreenWidth);
    int32_t scr_h = read_s32_be(rdram, kAddrScreenHeight);
    if (scr_w < 160 || scr_w > 1024) scr_w = 320;
    if (scr_h < 120 || scr_h > 1024) scr_h = 240;

    const int32_t min_x = read_s32_be(rdram, draw_metrics_addr + kMetricsOffMinX);
    const int32_t max_x = read_s32_be(rdram, draw_metrics_addr + kMetricsOffMaxX);
    const int32_t min_y = read_s32_be(rdram, draw_metrics_addr + kMetricsOffMinY);
    const int32_t max_y = read_s32_be(rdram, draw_metrics_addr + kMetricsOffMaxY);

    const float scale_x = 320.0f / static_cast<float>(scr_w);
    const float scale_y = 240.0f / static_cast<float>(scr_h);

    ArmMenuHitbox hb{};
    hb.item_idx = item_idx;
    hb.item_type = read_s16_be(rdram, item_addr + kItemOffType);
    hb.item_flags = read_u32_be(rdram, item_addr + kItemOffFlags);
    hb.def_flags = def_flags;
    hb.has_action = has_action;
    hb.vx0 = static_cast<float>(min_x) * scale_x;
    hb.vx1 = static_cast<float>(max_x) * scale_x;
    hb.vy0 = static_cast<float>(min_y) * scale_y;
    hb.vy1 = static_cast<float>(max_y) * scale_y;
    if (hb.vx1 < hb.vx0) std::swap(hb.vx0, hb.vx1);
    if (hb.vy1 < hb.vy0) std::swap(hb.vy0, hb.vy1);

    /* 3D model preview items render at camera-relative PreviewConfig offsets with (0,0) 2D metrics. */
    if (hb.item_type == kItemTypeModel) {
        const uint32_t data_addr = read_u32_be(rdram, item_addr + kItemOffData);
        if (is_valid_kseg0(data_addr, 0x30u)) {
            const float ox = read_f32_be(rdram, data_addr + kPreviewOffPosX);
            const float oy = read_f32_be(rdram, data_addr + kPreviewOffPosY);
            const float oz = read_f32_be(rdram, data_addr + kPreviewOffPosZ);
            const int32_t w24 = read_s32_be(rdram, data_addr + kPreviewOffWidth);
            const int32_t h28 = read_s32_be(rdram, data_addr + kPreviewOffHeight);
            if (std::isfinite(ox) && std::isfinite(oy) && std::isfinite(oz) && oz < -1.0f) {
                float vp_vx0 = 0.0f;
                float vp_vy0 = 0.0f;
                float vp_vw = 320.0f;
                float vp_vh = 240.0f;
                float p00 = 1.81f;
                float p11 = 2.41f;
                const uint32_t vp_addr = read_u32_be(rdram, menu_addr + kMenuOffViewport);
                if (is_valid_kseg0(vp_addr, 0x3C0u)) {
                    const float raw_vw = read_f32_be(rdram, vp_addr + kViewportOffWidth);
                    const float raw_vh = read_f32_be(rdram, vp_addr + kViewportOffHeight);
                    const float raw_ox = read_f32_be(rdram, vp_addr + kViewportOffOriginX);
                    const float raw_oy = read_f32_be(rdram, vp_addr + kViewportOffOriginY);
                    if (std::isfinite(raw_vw) && std::isfinite(raw_vh) &&
                        std::isfinite(raw_ox) && std::isfinite(raw_oy) &&
                        raw_vw >= 64.0f && raw_vh >= 48.0f) {
                        vp_vx0 = raw_ox * scale_x;
                        vp_vy0 = raw_oy * scale_y;
                        vp_vw = raw_vw * scale_x;
                        vp_vh = raw_vh * scale_y;
                    }
                    const float m00 = fabsf(read_n64_mtx_elem(rdram, vp_addr + kViewportOffProjMtx0, 0, 0));
                    const float m11 = fabsf(read_n64_mtx_elem(rdram, vp_addr + kViewportOffProjMtx0, 1, 1));
                    if (std::isfinite(m00) && std::isfinite(m11) &&
                        m00 > 0.2f && m00 < 10.0f && m11 > 0.2f && m11 < 10.0f) {
                        p00 = m00;
                        p11 = m11;
                    }
                }
                const float ndc_x = (-ox * p00) / (-oz);
                const float ndc_y = (oy * p11) / (-oz);
                const float cx = vp_vx0 + vp_vw * 0.5f * (1.0f + ndc_x);
                const float cy = vp_vy0 + vp_vh * 0.5f * (1.0f - ndc_y);
                const float half_w = std::clamp(static_cast<float>(w24), 40.0f, 65.0f);
                const float half_h = std::clamp(static_cast<float>(h28), 55.0f, 72.0f);
                hb.vx0 = std::max(vp_vx0, cx - half_w);
                hb.vx1 = std::min(vp_vx0 + vp_vw, cx + half_w);
                hb.vy0 = std::max(vp_vy0, cy - half_h);
                hb.vy1 = std::min(vp_vy0 + vp_vh, cy + half_h);
            }
        }
    }

    const int64_t now_ms = steady_ms_now();
    g_last_menu_tick_ms.store(now_ms, std::memory_order_release);

    std::lock_guard<std::mutex> lock(g_menu_mutex);
    ArmTrackedMenu *tm = find_or_alloc_menu_locked(menu_addr);
    tm->last_seen_ms = now_ms;
    for (int i = 0; i < tm->count; ++i) {
        if (tm->items[i].item_idx == item_idx) {
            tm->items[i] = hb;
            return;
        }
    }
    if (tm->count < kMaxMenuItems) {
        tm->items[tm->count++] = hb;
    }
}

void ArmMenuMouse_OnMenuUpdateInput(uint8_t *rdram, uint32_t menu_addr, uint32_t menu_stack_addr) {
    if (!rdram || !is_valid_kseg0(menu_addr, 0x1D8u)) return;

    const int64_t now_ms = steady_ms_now();
    g_last_menu_tick_ms.store(now_ms, std::memory_order_release);

    if (g_overlay_open.load(std::memory_order_acquire)) {
        ArmControls_DiscardPendingMenuClicks();
        return;
    }

    /* Ignore background menus underneath a higher menu on the same or global stack. */
    if (is_valid_kseg0(menu_stack_addr, 8u)) {
        const uint32_t stack_head = read_u32_be(rdram, menu_stack_addr);
        if (stack_head != 0u && stack_head != menu_addr) {
            return;
        }
    }
    if (menu_stack_addr != kAddrGlobalMenuStack) {
        const uint32_t global_head = read_u32_be(rdram, kAddrGlobalMenuStack);
        if (global_head != 0u) {
            return;
        }
    }

    const int16_t menu_state = read_s16_be(rdram, menu_addr + kMenuOffState);
    if (menu_state < 0 || menu_state >= 3) {
        {
            std::lock_guard<std::mutex> lock(g_menu_mutex);
            if (g_drag_menu_addr == menu_addr) {
                g_drag_menu_addr = 0u;
                g_drag_item_idx = -1;
            }
        }
        ArmControls_DiscardPendingMenuClicks();
        return;
    }
    if (menu_state == 0) {
        return;
    }

    bool menu_changed = false;
    {
        std::lock_guard<std::mutex> lock(g_menu_mutex);
        if (g_last_active_menu_addr != menu_addr) {
            g_last_active_menu_addr = menu_addr;
            g_drag_menu_addr = 0u;
            g_drag_item_idx = -1;
            menu_changed = true;
        }
    }
    if (menu_changed) {
        ArmControls_DiscardPendingMenuClicks();
    }

    bool lmb_click = false;
    bool rmb_click = false;
    bool lmb_held = false;
    int wheel_y = 0;
    if (menu_state == 2) {
        ArmControls_ConsumeMenuMouseEvents(&lmb_click, &rmb_click, &lmb_held, &wheel_y);
    }

    float wx = 0.0f, wy = 0.0f;
    int ww = 0, wh = 0;
    bool has_pos = false;
    ArmControls_GetMousePosition(&wx, &wy, &ww, &wh, &has_pos);

    float vx = -1.0f, vy = -1.0f;
    const bool in_virtual = has_pos && ArmControls_WindowToVirtualUI(wx, wy, ww, wh, &vx, &vy);

    const uint32_t ctrl_addr = read_u32_be(rdram, menu_addr + kMenuOffCtrl);
    const uint32_t items_addr = read_u32_be(rdram, menu_addr + kMenuOffItems);
    const int32_t item_count = read_s32_be(rdram, menu_addr + kMenuOffItemCount);
    int16_t cur_sel = read_s16_be(rdram, menu_addr + kMenuOffSelectedIdx);

    std::lock_guard<std::mutex> lock(g_menu_mutex);
    const ArmTrackedMenu *tm = find_menu_locked(menu_addr);

    int selectable_count = 0;
    int hit_pos = -1;
    float best_dist_sq = 1e30f;
    if (tm != nullptr) {
        constexpr float kPad = 3.0f;
        constexpr float kMinBtnW = 36.0f;
        constexpr float kMinBtnH = 16.0f;
        for (int i = 0; i < tm->count; ++i) {
            const ArmMenuHitbox &hb = tm->items[i];
            if (!is_item_selectable(hb)) continue;
            selectable_count++;
            if (!in_virtual) continue;
            float hx0 = hb.vx0;
            float hx1 = hb.vx1;
            float hy0 = hb.vy0;
            float hy1 = hb.vy1;
            const float cx = 0.5f * (hx0 + hx1);
            const float cy = 0.5f * (hy0 + hy1);
            if (hb.item_type != kItemTypeSlider && hb.item_type != kItemTypeModel) {
                if ((hx1 - hx0) < kMinBtnW) {
                    hx0 = cx - (kMinBtnW * 0.5f);
                    hx1 = cx + (kMinBtnW * 0.5f);
                }
                if ((hy1 - hy0) < kMinBtnH) {
                    hy0 = cy - (kMinBtnH * 0.5f);
                    hy1 = cy + (kMinBtnH * 0.5f);
                }
            }
            if (vx >= (hx0 - kPad) && vx <= (hx1 + kPad) &&
                vy >= (hy0 - kPad) && vy <= (hy1 + kPad)) {
                const float dx = vx - cx;
                const float dy = vy - cy;
                const float d2 = dx * dx + dy * dy;
                if (d2 < best_dist_sq) {
                    best_dist_sq = d2;
                    hit_pos = i;
                }
            }
        }
    }

    const bool pointer_moved = in_virtual &&
        (!g_has_prev_hover_pos ||
         fabsf(vx - g_prev_hover_vx) >= 0.75f ||
         fabsf(vy - g_prev_hover_vy) >= 0.75f);
    if (in_virtual) {
        g_prev_hover_vx = vx;
        g_prev_hover_vy = vy;
        g_has_prev_hover_pos = true;
    }

    /* Point-to-Select hover: update selected_index when cursor moves onto a selectable item (or on click). */
    if (hit_pos >= 0 && (pointer_moved || lmb_click)) {
        const int32_t target_idx = tm->items[hit_pos].item_idx;
        if (target_idx != cur_sel && target_idx >= 0 && target_idx < item_count) {
            cur_sel = static_cast<int16_t>(target_idx);
            write_s16_be(rdram, menu_addr + kMenuOffSelectedIdx, cur_sel);
        }
    }

    if (menu_state != 2) {
        return;
    }

    /* Continuous slider drag while LMB held. */
    if (!lmb_held || g_drag_menu_addr != menu_addr) {
        g_drag_menu_addr = 0u;
        g_drag_item_idx = -1;
    }
    if (lmb_click && hit_pos >= 0 && tm->items[hit_pos].item_type == kItemTypeSlider) {
        g_drag_menu_addr = menu_addr;
        g_drag_item_idx = tm->items[hit_pos].item_idx;
    }
    if (lmb_held && g_drag_menu_addr == menu_addr && g_drag_item_idx >= 0 && tm != nullptr &&
        is_valid_kseg0(items_addr, static_cast<uint32_t>(item_count) * kItemStride)) {
        for (int i = 0; i < tm->count; ++i) {
            const ArmMenuHitbox &hb = tm->items[i];
            if (hb.item_idx == g_drag_item_idx) {
                const float span = std::max(1.0f, hb.vx1 - hb.vx0);
                const float t = std::clamp((vx - hb.vx0) / span, 0.0f, 1.0f);
                const int32_t val = static_cast<int32_t>(lroundf(t * 255.0f));
                write_u32_be(rdram,
                             items_addr + static_cast<uint32_t>(hb.item_idx) * kItemStride + kItemOffSliderVal,
                             static_cast<uint32_t>(val));
                break;
            }
        }
    }

    const bool can_write_ctrl = is_valid_kseg0(ctrl_addr, 0xC0u);

    /* Left-Click -> activate hovered item (inline toggle cycles right, slider already updated, blank space ignored). */
    if (lmb_click && can_write_ctrl) {
        if (hit_pos >= 0) {
            const ArmMenuHitbox &hb = tm->items[hit_pos];
            if (hb.item_type != kItemTypeSlider) {
                if ((hb.item_flags & kFlagHorizAction) != 0u) {
                    inject_ctrl_bits(rdram, ctrl_addr, kCtrlOffRepeat, kMaskRightRepeat);
                } else {
                    inject_ctrl_bits(rdram, ctrl_addr, kCtrlOffPressed, kMaskConfirm);
                }
            }
        } else if (selectable_count == 0 && in_virtual) {
            /* Non-selectable modal prompt inside game viewport: allow LMB to advance. */
            inject_ctrl_bits(rdram, ctrl_addr, kCtrlOffPressed, kMaskConfirm);
        }
        /* Blank-space click guard when selectable_count > 0: swallow click harmlessly. */
    }

    /* Right-Click -> standard Back (B). */
    if (rmb_click && can_write_ctrl) {
        inject_ctrl_bits(rdram, ctrl_addr, kCtrlOffPressed, kMaskBack);
    }

    /* Scroll Wheel -> adjust hovered slider or navigate menu list Up/Down. */
    if (wheel_y != 0 && can_write_ctrl) {
        bool handled_slider = false;
        if (cur_sel >= 0 && cur_sel < item_count &&
            is_valid_kseg0(items_addr, static_cast<uint32_t>(item_count) * kItemStride)) {
            const uint32_t sel_item_addr = items_addr + static_cast<uint32_t>(cur_sel) * kItemStride;
            const int16_t sel_type = read_s16_be(rdram, sel_item_addr + kItemOffType);
            if (sel_type == kItemTypeSlider) {
                const int32_t cur_val = read_s32_be(rdram, sel_item_addr + kItemOffSliderVal);
                const int32_t next_val = std::clamp(cur_val + wheel_y * 16, 0, 255);
                write_u32_be(rdram, sel_item_addr + kItemOffSliderVal, static_cast<uint32_t>(next_val));
                handled_slider = true;
            }
        }
        if (!handled_slider) {
            inject_ctrl_bits(rdram, ctrl_addr, kCtrlOffRepeat,
                             (wheel_y > 0) ? kMaskUpRepeat : kMaskDownRepeat);
        }
    }
}

void ArmMenuMouse_ApplyMenuInput(uint8_t *rdram,
                                 float n64_x, float n64_y,
                                 bool lmb_click, bool rmb_click,
                                 int wheel_y) {
    (void)rdram;
    (void)n64_x;
    (void)n64_y;
    (void)lmb_click;
    (void)rmb_click;
    (void)wheel_y;
}

int ArmMenuMouse_ScancodeToKbKey(int sdl_scancode) {
    /* SDL scancodes: '1'..'9' = 30..38, '0' = 39, 'A'..'Z' = 4..29 */
    if (sdl_scancode >= 30 && sdl_scancode <= 38) {
        return sdl_scancode - 30; /* 0..8 */
    }
    if (sdl_scancode == 39) return 9; /* '0' */
    if (sdl_scancode >= 89 && sdl_scancode <= 97) {
        return sdl_scancode - 89; /* KP_1..KP_9 -> 0..8 */
    }
    if (sdl_scancode == 98) return 9; /* KP_0 -> 9 */
    if (sdl_scancode >= 4 && sdl_scancode <= 29) {
        return 10 + (sdl_scancode - 4); /* 'A'..'Z' -> 10..35 */
    }
    if (sdl_scancode == 45) return 36; /* '-' */
    if (sdl_scancode == 44) return 37; /* ' ' */
    if (sdl_scancode == 55) return 38; /* '.' */
    if (sdl_scancode == 42) return 39; /* Backspace */
    if (sdl_scancode == 40 || sdl_scancode == 88) return 40; /* Return / KP_Enter -> END */
    if (sdl_scancode == 41) return -2; /* Escape -> Back */
    return -1;
}
