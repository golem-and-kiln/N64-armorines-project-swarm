#include "port/controls.h"
#include "port/menu_mouse.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARMORINES_CHECK(cond)                                                          \
    do {                                                                         \
        if (!(cond)) {                                                           \
            fprintf(stderr, "CHECK FAILED (%s:%d): %s\n", __FILE__, __LINE__, #cond); \
            exit(1);                                                             \
        }                                                                        \
    } while (0)

static void test_profile_parsing(void) {
    ARMORINES_CHECK(ArmControls_ParseProfile(NULL) == ARMORINES_PROFILE_MODERN);
    ARMORINES_CHECK(ArmControls_ParseProfile("") == ARMORINES_PROFILE_MODERN);
    ARMORINES_CHECK(ArmControls_ParseProfile("Auto") == ARMORINES_PROFILE_MODERN);
    ARMORINES_CHECK(ArmControls_ParseProfile("Retro N64") == ARMORINES_PROFILE_CLASSIC);
    ARMORINES_CHECK(ArmControls_ParseProfile("Classic") == ARMORINES_PROFILE_CLASSIC);
    ARMORINES_CHECK(ArmControls_ParseProfile("Modern Twin Stick") == ARMORINES_PROFILE_MODERN);
    ARMORINES_CHECK(ArmControls_ParseProfile("modern_twin_stick") == ARMORINES_PROFILE_MODERN);
    ARMORINES_CHECK(ArmControls_ParseProfile("Modern") == ARMORINES_PROFILE_MODERN);
    ARMORINES_CHECK(ArmControls_ParseProfile("Mouse & Keyboard") == ARMORINES_PROFILE_MKB);
    ARMORINES_CHECK(ArmControls_ParseProfile("mkb") == ARMORINES_PROFILE_MKB);
    ARMORINES_CHECK(ArmControls_ParseProfile("Custom") == ARMORINES_PROFILE_CUSTOM);
    ARMORINES_CHECK(strcmp(ArmControls_ProfileDisplayName(ARMORINES_PROFILE_MKB), "MKB") == 0);
}

static void test_retro_mapping_and_swaps(void) {
    ArmControlConfig cfg;
    ArmControls_InitDefaultConfig(&cfg);
    cfg.classic_controls = true;

    ArmXboxInput in;
    memset(&in, 0, sizeof(in));
    in.a = true;
    in.x = true;
    in.start = true;
    in.lt = 1.0f;         /* Default Z */
    in.back_select = true;/* Default L */
    in.rt = 1.0f;         /* R */
    in.rx = 1.0f;         /* C-Right */
    in.lx = 1.0f;
    in.dpad_up = true;

    ArmN64Pad pad;
    ArmControls_MapXboxToN64(&in, &cfg, &pad);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_A) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_B) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_START) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_Z) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_L) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_R) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_C_RIGHT) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_DPAD_UP) != 0);
    ARMORINES_CHECK(pad.stick_x == ARMORINES_N64_STICK_MAX);
    ARMORINES_CHECK(pad.stick_y == 0);

    /* swap_z_and_l flips LT->L and Select->Z */
    memset(&in, 0, sizeof(in));
    in.lt = 1.0f;
    cfg.swap_z_and_l = true;
    ArmControls_MapXboxToN64(&in, &cfg, &pad);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_L) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_Z) == 0);

    memset(&in, 0, sizeof(in));
    in.back_select = true;
    ArmControls_MapXboxToN64(&in, &cfg, &pad);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_Z) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_L) == 0);

    /* swap_left_stick_and_dpad swaps Left Stick <-> N64 D-Pad and D-Pad <-> N64 Analog Stick */
    cfg.swap_z_and_l = false;
    cfg.swap_left_stick_and_dpad = true;
    memset(&in, 0, sizeof(in));
    in.dpad_right = true;
    in.dpad_up = true;
    in.ly = -1.0f;
    ArmControls_MapXboxToN64(&in, &cfg, &pad);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_DPAD_DOWN) != 0);
    ARMORINES_CHECK(pad.stick_x > 50 && pad.stick_y > 50);
}

static void test_deadzone_and_sensitivity(void) {
    ArmControlConfig cfg;
    ArmControls_InitDefaultConfig(&cfg);
    cfg.stick_deadzone = 0.20f;

    ArmXboxInput in;
    memset(&in, 0, sizeof(in));
    in.lx = 0.10f;
    in.ly = -0.19f;
    ArmN64Pad pad;
    ArmControls_MapXboxToN64(&in, &cfg, &pad);
    ARMORINES_CHECK(pad.stick_x == 0 && pad.stick_y == 0);

    in.lx = 0.60f;
    ArmControls_MapXboxToN64(&in, &cfg, &pad);
    ARMORINES_CHECK(pad.stick_x > 35 && pad.stick_x < 50);

    float hip = ArmControls_ComputeEffectiveMouseSens(2.0f, false);
    float ads = ArmControls_ComputeEffectiveMouseSens(2.0f, true);
    ARMORINES_CHECK(fabsf(hip - 2.0f) < 1e-4f);
    ARMORINES_CHECK(fabsf(ads - 1.6f) < 1e-4f);
}

static void test_custom_bindings(void) {
    ArmControlConfig cfg;
    ArmControls_InitDefaultConfig(&cfg);
    snprintf(cfg.profile_name, sizeof(cfg.profile_name), "%s", "Custom");
    cfg.custom_bindings[ARMORINES_KB_A] = (ArmCustomBinding){ ARMORINES_BIND_KEY, 44, 0 }; /* Space */
    cfg.custom_bindings[ARMORINES_KB_Z] = (ArmCustomBinding){ ARMORINES_BIND_JOY_BUTTON, 7, 0 };

    ArmRawControllerSnapshot raw;
    memset(&raw, 0, sizeof(raw));
    raw.key_down[44] = 1;
    raw.joy_buttons[7] = 1;
    raw.gc_axes[1] = -1.0f; /* Up */

    ArmN64Pad pad;
    ArmControls_MapCustomToN64(&raw, &cfg, &pad);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_A) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_Z) != 0);
    ARMORINES_CHECK(pad.stick_y == ARMORINES_N64_STICK_MAX);
}

static void test_menu_mouse_projection_and_suppression(void) {
    float nx = 0.0f, ny = 0.0f;

    /* 4:3 (1280x960) full-frame mapping */
    ArmMenuMouse_WindowToN64(640.0f, 480.0f, 1280, 960, true, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 160.0f) < 1e-3f && fabsf(ny - 120.0f) < 1e-3f);

    /* 16:9 (1920x1080) centered 4:3 box spans x=[240..1680] */
    ArmMenuMouse_WindowToN64(960.0f, 540.0f, 1920, 1080, true, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 160.0f) < 1e-3f && fabsf(ny - 120.0f) < 1e-3f);
    ArmMenuMouse_WindowToN64(240.0f, 0.0f, 1920, 1080, true, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 0.0f) < 1e-3f && fabsf(ny - 0.0f) < 1e-3f);
    ArmMenuMouse_WindowToN64(1680.0f, 1080.0f, 1920, 1080, true, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 320.0f) < 1e-3f && fabsf(ny - 240.0f) < 1e-3f);

    /* Virtual 4:3 UI point (232, 172) in 1280x720 (box x=[160..1120]) */
    const float opts_mx = 160.0f + (232.0f / 320.0f) * 960.0f;
    const float opts_my = (172.0f / 240.0f) * 720.0f;
    ArmMenuMouse_WindowToN64(opts_mx, opts_my, 1280, 720, true, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 232.0f) < 1e-3f && fabsf(ny - 172.0f) < 1e-3f);

    /* 21:9 (2560x1080) centered 4:3 box spans x=[560..2000] */
    ArmMenuMouse_WindowToN64(560.0f, 540.0f, 2560, 1080, true, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 0.0f) < 1e-3f && fabsf(ny - 120.0f) < 1e-3f);
    ArmMenuMouse_WindowToN64(2000.0f, 540.0f, 2560, 1080, true, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 320.0f) < 1e-3f && fabsf(ny - 120.0f) < 1e-3f);

    /* Non-widescreen (Original 4:3 pillarboxed inside 16:9 / 21:9) uses the same centered 4:3 box */
    ArmMenuMouse_WindowToN64(240.0f, 0.0f, 1920, 1080, false, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 0.0f) < 1e-3f && fabsf(ny - 0.0f) < 1e-3f);
    ArmMenuMouse_WindowToN64(1680.0f, 1080.0f, 1920, 1080, false, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 320.0f) < 1e-3f && fabsf(ny - 240.0f) < 1e-3f);
    ArmMenuMouse_WindowToN64(560.0f, 540.0f, 2560, 1080, false, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 0.0f) < 1e-3f && fabsf(ny - 120.0f) < 1e-3f);
    ArmMenuMouse_WindowToN64(2000.0f, 540.0f, 2560, 1080, false, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 320.0f) < 1e-3f && fabsf(ny - 120.0f) < 1e-3f);

    /* Tall / portrait window (1080x1920, aspect < 4/3) letterboxes 4:3 box into y=[555..1365] */
    ArmMenuMouse_WindowToN64(540.0f, 555.0f, 1080, 1920, true, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 160.0f) < 1e-3f && fabsf(ny - 0.0f) < 1e-3f);
    ArmMenuMouse_WindowToN64(540.0f, 1365.0f, 1080, 1920, true, &nx, &ny);
    ARMORINES_CHECK(fabsf(nx - 160.0f) < 1e-3f && fabsf(ny - 240.0f) < 1e-3f);

    /* Menu mode suppresses both gameplay (Z/L) and naive fallback A/B on LMB/RMB */
    ArmControlConfig cfg;
    ArmControls_InitDefaultConfig(&cfg);
    snprintf(cfg.profile_name, sizeof(cfg.profile_name), "%s", "Mouse & Keyboard");
    ArmControls_Init();
    ArmControls_FeedMouseButton(1, true);
    ArmControls_FeedMouseButton(3, true);

    ArmControls_SetMenuMode(true);
    ARMORINES_CHECK(ArmControls_IsMenuMode() == true);
    ArmControls_Poll(&cfg);
    ArmN64Pad pad;
    ArmControls_GetN64Pad(0, &pad);
    ARMORINES_CHECK((pad.buttons & (ARMORINES_N64_Z | ARMORINES_N64_L | ARMORINES_N64_A | ARMORINES_N64_B)) == 0);

    /* Click-through transition latch: LMB/RMB held across menu->gameplay stay suppressed until released */
    ArmControls_SetMenuMode(false);
    ARMORINES_CHECK(ArmControls_IsMenuMode() == false);
    ArmControls_Poll(&cfg);
    ArmControls_GetN64Pad(0, &pad);
    ARMORINES_CHECK((pad.buttons & (ARMORINES_N64_Z | ARMORINES_N64_L)) == 0);

    /* Release and re-press LMB/RMB in gameplay -> maps LMB->Z, RMB->L and leaves stick neutral */
    ArmControls_FeedMouseButton(1, false);
    ArmControls_FeedMouseButton(3, false);
    ArmControls_FeedMouseButton(1, true);
    ArmControls_FeedMouseButton(3, true);
    ArmControls_SetKeyScancode(26, true); /* W */
    ArmControls_SetKeyScancode(4, true);  /* A */
    ArmControls_SetKeyScancode(44, true); /* Space */
    ArmControls_Poll(&cfg);
    ArmControls_GetN64Pad(0, &pad);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_Z) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_L) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_R) != 0);
    ARMORINES_CHECK((pad.buttons & ARMORINES_N64_A) == 0);
    ARMORINES_CHECK(pad.stick_x == 0 && pad.stick_y == 0);
    ArmModernInputState mod;
    ArmControls_ConsumeModernInput(&mod);
    ARMORINES_CHECK(mod.move_x < -0.5f && mod.move_y > 0.5f);

    /* ArmControls_WindowToVirtualUI returns false for pillarbox/letterbox margins with unclamped coords */
    float vx = 0.0f, vy = 0.0f;
    ARMORINES_CHECK(ArmControls_WindowToVirtualUI(100.0f, 540.0f, 1920, 1080, &vx, &vy) == false && vx < 0.0f);
    ARMORINES_CHECK(ArmControls_WindowToVirtualUI(1800.0f, 540.0f, 1920, 1080, &vx, &vy) == false && vx > 320.0f);
    ARMORINES_CHECK(ArmControls_WindowToVirtualUI(960.0f, 540.0f, 1920, 1080, &vx, &vy) == true &&
                    fabsf(vx - 160.0f) < 1e-3f && fabsf(vy - 120.0f) < 1e-3f);
    ARMORINES_CHECK(ArmControls_WindowToVirtualUI(540.0f, 100.0f, 1080, 1920, &vx, &vy) == false && vy < 0.0f);

    /* 5-layer relative capture gate across all 4 control profiles */
    ARMORINES_CHECK(ArmControls_ShouldCaptureRelativeMouse(ARMORINES_PROFILE_MOUSE_KEYBOARD, false, true, true, false) == true);
    ARMORINES_CHECK(ArmControls_ShouldCaptureRelativeMouse(ARMORINES_PROFILE_MOUSE_KEYBOARD, true,  true, true, false) == false);
    ARMORINES_CHECK(ArmControls_ShouldCaptureRelativeMouse(ARMORINES_PROFILE_MOUSE_KEYBOARD, false, false, true, false) == false);
    ARMORINES_CHECK(ArmControls_ShouldCaptureRelativeMouse(ARMORINES_PROFILE_MOUSE_KEYBOARD, false, true, false, false) == false);
    ARMORINES_CHECK(ArmControls_ShouldCaptureRelativeMouse(ARMORINES_PROFILE_MOUSE_KEYBOARD, false, true, true, true) == false);
    ARMORINES_CHECK(ArmControls_ShouldCaptureRelativeMouse(ARMORINES_PROFILE_RETRO_N64,         false, true, true, false) == false);
    ARMORINES_CHECK(ArmControls_ShouldCaptureRelativeMouse(ARMORINES_PROFILE_MODERN_TWIN_STICK, false, true, true, false) == false);
    ARMORINES_CHECK(ArmControls_ShouldCaptureRelativeMouse(ARMORINES_PROFILE_CUSTOM,            false, true, true, false) == false);

    /* Intro skip key filtering: ignore repeat, modifiers (224..231), F-keys (58..69, 104..115) */
    (void)ArmControls_ConsumeIntroSkipEdge();
    ArmControls_FeedIntroKey(224, false); /* LCtrl */
    ARMORINES_CHECK(ArmControls_ConsumeIntroSkipEdge() == false);
    ArmControls_FeedIntroKey(230, false); /* RAlt */
    ARMORINES_CHECK(ArmControls_ConsumeIntroSkipEdge() == false);
    ArmControls_FeedIntroKey(58, false);  /* F1 */
    ARMORINES_CHECK(ArmControls_ConsumeIntroSkipEdge() == false);
    ArmControls_FeedIntroKey(104, false); /* F13 */
    ARMORINES_CHECK(ArmControls_ConsumeIntroSkipEdge() == false);
    ArmControls_FeedIntroKey(44, true);   /* Space repeat */
    ARMORINES_CHECK(ArmControls_ConsumeIntroSkipEdge() == false);
    ArmControls_FeedIntroKey(44, false);  /* Space rising */
    ARMORINES_CHECK(ArmControls_ConsumeIntroSkipEdge() == true);
    ARMORINES_CHECK(ArmControls_ConsumeIntroSkipEdge() == false);

    ArmControls_Shutdown();

    /* Scancode-to-keyboard-key table mapping ('1'..'9','0','A'..'Z','-',' ','.',BS,Enter,Esc) */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(30) == 0);   /* '1' */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(38) == 8);   /* '9' */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(39) == 9);   /* '0' */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(4) == 10);   /* 'A' */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(29) == 35);  /* 'Z' */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(45) == 36);  /* '-' */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(44) == 37);  /* ' ' */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(55) == 38);  /* '.' */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(42) == 39);  /* Backspace */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(40) == 40);  /* Return -> END */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(88) == 40);  /* KP_Enter -> END */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(41) == -2);  /* Escape -> Back */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(89) == 0);   /* KP_1 */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(97) == 8);   /* KP_9 */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(98) == 9);   /* KP_0 */
    ARMORINES_CHECK(ArmMenuMouse_ScancodeToKbKey(58) == -1);  /* F1 -> unmapped */
}

static void rdram_w32(uint8_t *rdram, uint32_t addr, uint32_t v) {
    uint32_t phys = addr & 0x1FFFFFFFu;
    rdram[phys ^ 3u]        = (uint8_t)((v >> 24) & 0xFFu);
    rdram[(phys + 1u) ^ 3u] = (uint8_t)((v >> 16) & 0xFFu);
    rdram[(phys + 2u) ^ 3u] = (uint8_t)((v >> 8) & 0xFFu);
    rdram[(phys + 3u) ^ 3u] = (uint8_t)(v & 0xFFu);
}

static uint32_t rdram_r32(const uint8_t *rdram, uint32_t addr) {
    uint32_t phys = addr & 0x1FFFFFFFu;
    return ((uint32_t)rdram[phys ^ 3u] << 24) |
           ((uint32_t)rdram[(phys + 1u) ^ 3u] << 16) |
           ((uint32_t)rdram[(phys + 2u) ^ 3u] << 8) |
           (uint32_t)rdram[(phys + 3u) ^ 3u];
}

static void rdram_w16(uint8_t *rdram, uint32_t addr, int16_t v) {
    uint32_t phys = addr & 0x1FFFFFFFu;
    uint16_t uv = (uint16_t)v;
    rdram[phys ^ 3u]        = (uint8_t)(uv >> 8);
    rdram[(phys + 1u) ^ 3u] = (uint8_t)(uv & 0xFFu);
}

static int16_t rdram_r16(const uint8_t *rdram, uint32_t addr) {
    uint32_t phys = addr & 0x1FFFFFFFu;
    return (int16_t)(((uint16_t)rdram[phys ^ 3u] << 8) | rdram[(phys + 1u) ^ 3u]);
}

static void rdram_w8(uint8_t *rdram, uint32_t addr, uint8_t v) {
    uint32_t phys = addr & 0x1FFFFFFFu;
    rdram[phys ^ 3u] = v;
}

static void rdram_wf32(uint8_t *rdram, uint32_t addr, float v) {
    uint32_t bits = 0u;
    memcpy(&bits, &v, sizeof(bits));
    rdram_w32(rdram, addr, bits);
}

static void rdram_w_mtx_elem(uint8_t *rdram, uint32_t mtx_addr, int row, int col, float v) {
    uint32_t idx = (uint32_t)(row * 4 + col);
    int32_t fx = (int32_t)lroundf(v * 65536.0f);
    int16_t ip = (int16_t)(fx >> 16);
    int16_t fp = (int16_t)(uint16_t)(fx & 0xFFFF);
    rdram_w16(rdram, mtx_addr + idx * 2u, ip);
    rdram_w16(rdram, mtx_addr + 0x20u + idx * 2u, fp);
}

static void test_menu_mouse_live_pipeline(void) {
    uint8_t *rdram = (uint8_t *)calloc(1, 0x00800000u);
    ARMORINES_CHECK(rdram != NULL);
    ArmControls_Init();
    ArmMenuMouse_SetOverlayOpen(false);

    /* 1. Mode detection: Legal screen -> Menu; Gameplay without pause/UI -> FPS Gameplay; Pause -> Menu. */
    rdram_w32(rdram, 0x80115AECu, 1u);
    rdram_w32(rdram, 0x80115AF0u, 1u);
    ARMORINES_CHECK(ArmMenuMouse_DetectMenuMode(rdram) == true);
    ARMORINES_CHECK(ArmMenuMouse_IsFpsGameplay(rdram) == false);

    rdram_w32(rdram, 0x80115AECu, 0x0Cu);
    rdram_w32(rdram, 0x80115AF0u, 0x0Cu);
    ARMORINES_CHECK(ArmMenuMouse_DetectMenuMode(rdram) == false);
    ARMORINES_CHECK(ArmMenuMouse_IsFpsGameplay(rdram) == true);

    rdram_w32(rdram, 0x80115B08u, 1u); /* Direct s32 pause flag */
    ARMORINES_CHECK(ArmMenuMouse_DetectMenuMode(rdram) == true);
    ARMORINES_CHECK(ArmMenuMouse_IsFpsGameplay(rdram) == false);
    rdram_w32(rdram, 0x80115B08u, 0u);

    /* 2. Intro skip in Legal screen (state 1, fade_mode != 2): unlocks skip lock and sets 0x1000. */
    rdram_w32(rdram, 0x80115AECu, 1u);
    rdram_w32(rdram, 0x80115AF0u, 2u);
    rdram_w8(rdram, 0x80115AF5u, 1u); /* fade in */
    rdram_w32(rdram, 0x800B82F4u, 1u); /* skip lock */
    rdram_w32(rdram, 0x800F7618u, 0u);
    ArmControls_FeedIntroKey(44, false); /* Space */
    ArmMenuMouse_OnFrontendTick(rdram);
    ARMORINES_CHECK(rdram_r32(rdram, 0x800B82F4u) == 0u);
    ARMORINES_CHECK(rdram_r32(rdram, 0x800F7618u) == 0x1000u);

    /* 3. Dynamic menu hitboxes (480x360 hi-res) -> Point-to-Select hover, LMB confirm, toggle, slider, wheel, blank guard, RMB back. */
    const uint32_t stack_addr = 0x80114C3Cu;
    const uint32_t menu_addr  = 0x80755000u;
    const uint32_t items_addr = 0x80755200u;
    const uint32_t ctrl_addr  = 0x80755400u;
    const uint32_t metr_addr  = 0x80755600u;

    rdram_w32(rdram, stack_addr, menu_addr);
    rdram_w16(rdram, menu_addr + 0x00u, 0);          /* selected_index = 0 */
    rdram_w32(rdram, menu_addr + 0x0Cu, items_addr); /* items */
    rdram_w32(rdram, menu_addr + 0x10u, 3u);         /* item_count */
    rdram_w32(rdram, menu_addr + 0x20u, ctrl_addr);  /* ctrl */
    rdram_w16(rdram, menu_addr + 0x28u, 2);          /* state = ACTIVE */

    /* 480x360 screen size */
    rdram_w32(rdram, 0x800C3860u, 480u);
    rdram_w32(rdram, 0x800C3864u, 360u);

    /* Item 0: standard focusable button at raw (150..330, 90..111) -> virt (100..220, 60..74) */
    rdram_w16(rdram, items_addr + 0x04u, 0);
    rdram_w32(rdram, items_addr + 0x08u, 0x01800000u);
    /* Item 1: HORIZ_ACTION inline toggle at raw (150..330, 135..156) -> virt (100..220, 90..104) */
    rdram_w16(rdram, items_addr + 0x28u + 0x04u, 0);
    rdram_w32(rdram, items_addr + 0x28u + 0x08u, 0x01C00000u);
    /* Item 2: SLIDER at raw (150..330, 180..201) -> virt (100..220, 120..134) */
    rdram_w16(rdram, items_addr + 0x50u + 0x04u, 2);
    rdram_w32(rdram, items_addr + 0x50u + 0x08u, 0x01800000u);
    rdram_w32(rdram, items_addr + 0x50u + 0x1Cu, 128u);

    ArmMenuMouse_OnMenuBeginDraw(rdram, menu_addr);
    rdram_w32(rdram, metr_addr + 0x14u, 150u); rdram_w32(rdram, metr_addr + 0x18u, 330u);
    rdram_w32(rdram, metr_addr + 0x1Cu, 90u);  rdram_w32(rdram, metr_addr + 0x20u, 111u);
    ArmMenuMouse_OnMenuRecordItem(rdram, menu_addr, 0, items_addr, metr_addr, 0u, true);
    rdram_w32(rdram, metr_addr + 0x1Cu, 135u); rdram_w32(rdram, metr_addr + 0x20u, 156u);
    ArmMenuMouse_OnMenuRecordItem(rdram, menu_addr, 1, items_addr + 0x28u, metr_addr, 0u, true);
    rdram_w32(rdram, metr_addr + 0x1Cu, 180u); rdram_w32(rdram, metr_addr + 0x20u, 201u);
    ArmMenuMouse_OnMenuRecordItem(rdram, menu_addr, 2, items_addr + 0x50u, metr_addr, 0u, true);

    /* Hover in 16:9 2560x1440 window onto Item 1 center (vx=160 -> wx=1280, vy=97 -> wy=582) */
    ArmControls_FeedMousePosition(1280.0f, 582.0f, 2560, 1440);
    ArmMenuMouse_OnMenuUpdateInput(rdram, menu_addr, stack_addr);
    ARMORINES_CHECK(rdram_r16(rdram, menu_addr + 0x00u) == 1);

    /* Blank pillarbox click (wx=50, wy=582 -> vx < 0) injects NOTHING */
    rdram_w32(rdram, ctrl_addr + 0xB0u, 0u);
    rdram_w32(rdram, ctrl_addr + 0xBCu, 0u);
    ArmControls_FeedMousePosition(50.0f, 582.0f, 2560, 1440);
    ArmControls_FeedMouseButton(1, true);
    ArmControls_FeedMouseButton(1, false);
    ArmMenuMouse_OnMenuUpdateInput(rdram, menu_addr, stack_addr);
    ARMORINES_CHECK(rdram_r32(rdram, ctrl_addr + 0xB0u) == 0u);
    ARMORINES_CHECK(rdram_r32(rdram, ctrl_addr + 0xBCu) == 0u);

    /* LMB click on Item 1 (HORIZ_ACTION toggle) -> injects RIGHT repeat (0x00040101) */
    ArmControls_FeedMousePosition(1280.0f, 582.0f, 2560, 1440);
    ArmControls_FeedMouseButton(1, true);
    ArmControls_FeedMouseButton(1, false);
    ArmMenuMouse_OnMenuUpdateInput(rdram, menu_addr, stack_addr);
    ARMORINES_CHECK((rdram_r32(rdram, ctrl_addr + 0xBCu) & 0x00040101u) == 0x00040101u);

    /* LMB click on Item 0 -> selects 0 and injects CONFIRM (0x8000) */
    rdram_w32(rdram, ctrl_addr + 0xB0u, 0u);
    ArmControls_FeedMousePosition(1280.0f, 402.0f, 2560, 1440); /* vy=67 */
    ArmControls_FeedMouseButton(1, true);
    ArmControls_FeedMouseButton(1, false);
    ArmMenuMouse_OnMenuUpdateInput(rdram, menu_addr, stack_addr);
    ARMORINES_CHECK(rdram_r16(rdram, menu_addr + 0x00u) == 0);
    ARMORINES_CHECK((rdram_r32(rdram, ctrl_addr + 0xB0u) & 0x8000u) == 0x8000u);

    /* Slider click/drag at 75% across Item 2 width (vx=190 -> wx=1280 + 30/320*1920 = 1460, vy=127 -> wy=762) */
    ArmControls_FeedMousePosition(1460.0f, 762.0f, 2560, 1440);
    ArmControls_FeedMouseButton(1, true);
    ArmMenuMouse_OnMenuUpdateInput(rdram, menu_addr, stack_addr);
    ARMORINES_CHECK(rdram_r16(rdram, menu_addr + 0x00u) == 2);
    uint32_t slider_v = rdram_r32(rdram, items_addr + 0x50u + 0x1Cu);
    ARMORINES_CHECK(slider_v >= 188u && slider_v <= 194u); /* ~0.75 * 255 = 191 */
    ArmControls_FeedMouseButton(1, false);

    /* Scroll wheel +1 on Slider -> +16 */
    ArmControls_FeedMouseWheel(1);
    ArmMenuMouse_OnMenuUpdateInput(rdram, menu_addr, stack_addr);
    ARMORINES_CHECK(rdram_r32(rdram, items_addr + 0x50u + 0x1Cu) == slider_v + 16u);

    /* RMB Back -> injects BACK (0x4000) */
    rdram_w32(rdram, ctrl_addr + 0xB0u, 0u);
    ArmControls_FeedMouseButton(3, true);
    ArmControls_FeedMouseButton(3, false);
    ArmMenuMouse_OnMenuUpdateInput(rdram, menu_addr, stack_addr);
    ARMORINES_CHECK((rdram_r32(rdram, ctrl_addr + 0xB0u) & 0x4000u) == 0x4000u);

    /* 4. Aggregate controller (0x800F7568) mirrors CONFIRM into Port 0 (0x800F77A0) */
    const uint32_t agg_ctrl = 0x800F7568u;
    const uint32_t port0_ctrl = 0x800F77A0u;
    rdram_w32(rdram, menu_addr + 0x20u, agg_ctrl);
    rdram_w32(rdram, agg_ctrl + 0xB0u, 0u);
    rdram_w32(rdram, port0_ctrl + 0xB0u, 0u);
    ArmControls_FeedMousePosition(1280.0f, 402.0f, 2560, 1440); /* Item 0 */
    ArmControls_FeedMouseButton(1, true);
    ArmControls_FeedMouseButton(1, false);
    ArmMenuMouse_OnMenuUpdateInput(rdram, menu_addr, stack_addr);
    ARMORINES_CHECK((rdram_r32(rdram, agg_ctrl + 0xB0u) & 0x8000u) == 0x8000u);
    ARMORINES_CHECK((rdram_r32(rdram, port0_ctrl + 0xB0u) & 0x8000u) == 0x8000u);

    /* 5. Choose Character: 3D model preview items (type=3) + transition click discard */
    const uint32_t char_menu = 0x806FD740u;
    const uint32_t char_items = 0x806FD940u;
    const uint32_t char_vp = 0x801146E8u;
    const uint32_t tony_data = 0x800C3520u;
    const uint32_t myra_data = 0x800C3550u;

    rdram_w32(rdram, stack_addr, char_menu);
    rdram_w16(rdram, char_menu + 0x00u, 3);
    rdram_w32(rdram, char_menu + 0x0Cu, char_items);
    rdram_w32(rdram, char_menu + 0x10u, 6u);
    rdram_w32(rdram, char_menu + 0x20u, port0_ctrl);
    rdram_w16(rdram, char_menu + 0x28u, 2); /* ACTIVE */
    rdram_w32(rdram, char_menu + 0x40u, char_vp);

    rdram_wf32(rdram, char_vp + 0x28Cu, 480.0f);
    rdram_wf32(rdram, char_vp + 0x290u, 360.0f);
    rdram_wf32(rdram, char_vp + 0x294u, 0.0f);
    rdram_wf32(rdram, char_vp + 0x298u, 0.0f);
    rdram_w_mtx_elem(rdram, char_vp + 0x380u, 0, 0, 1.81f);
    rdram_w_mtx_elem(rdram, char_vp + 0x380u, 1, 1, 2.41f);

    /* Tony preview config (+240, -35, -950, w=50, h=80) */
    rdram_wf32(rdram, tony_data + 0x0Cu, 240.0f);
    rdram_wf32(rdram, tony_data + 0x10u, -35.0f);
    rdram_wf32(rdram, tony_data + 0x14u, -950.0f);
    rdram_w32(rdram, tony_data + 0x24u, 50u);
    rdram_w32(rdram, tony_data + 0x28u, 80u);

    /* Myra preview config (-240, -35, -950, w=50, h=80) */
    rdram_wf32(rdram, myra_data + 0x0Cu, -240.0f);
    rdram_wf32(rdram, myra_data + 0x10u, -35.0f);
    rdram_wf32(rdram, myra_data + 0x14u, -950.0f);
    rdram_w32(rdram, myra_data + 0x24u, 50u);
    rdram_w32(rdram, myra_data + 0x28u, 80u);

    /* [3] Tony (type=3), [4] Myra (type=3), [5] GO BACK (type=0) */
    rdram_w16(rdram, char_items + 3u * 0x28u + 0x04u, 3);
    rdram_w32(rdram, char_items + 3u * 0x28u + 0x08u, 0x23800800u);
    rdram_w32(rdram, char_items + 3u * 0x28u + 0x14u, tony_data);

    rdram_w16(rdram, char_items + 4u * 0x28u + 0x04u, 3);
    rdram_w32(rdram, char_items + 4u * 0x28u + 0x08u, 0x23800000u);
    rdram_w32(rdram, char_items + 4u * 0x28u + 0x14u, myra_data);

    rdram_w16(rdram, char_items + 5u * 0x28u + 0x04u, 0);
    rdram_w32(rdram, char_items + 5u * 0x28u + 0x08u, 0x21801042u);

    ArmMenuMouse_OnMenuBeginDraw(rdram, char_menu);
    /* Engine passes dummy top-left (0..50, 0..80) draw_metrics for type=3 models */
    rdram_w32(rdram, metr_addr + 0x14u, 0u);  rdram_w32(rdram, metr_addr + 0x18u, 50u);
    rdram_w32(rdram, metr_addr + 0x1Cu, 0u);  rdram_w32(rdram, metr_addr + 0x20u, 80u);
    ArmMenuMouse_OnMenuRecordItem(rdram, char_menu, 3, char_items + 3u * 0x28u, metr_addr, 0u, true);
    ArmMenuMouse_OnMenuRecordItem(rdram, char_menu, 4, char_items + 4u * 0x28u, metr_addr, 0u, true);
    rdram_w32(rdram, metr_addr + 0x14u, 170u); rdram_w32(rdram, metr_addr + 0x18u, 310u);
    rdram_w32(rdram, metr_addr + 0x1Cu, 306u); rdram_w32(rdram, metr_addr + 0x20u, 330u);
    ArmMenuMouse_OnMenuRecordItem(rdram, char_menu, 5, char_items + 5u * 0x28u, metr_addr, 0u, true);

    /* Switching to char_menu must discard any stale LMB click from the previous menu */
    rdram_w32(rdram, port0_ctrl + 0xB0u, 0u);
    ArmControls_FeedMousePosition(1718.0f, 750.0f, 2560, 1440); /* Right model (Myra: vx=233, vy=125) */
    ArmControls_FeedMouseButton(1, true);
    ArmControls_FeedMouseButton(1, false);
    ArmMenuMouse_OnMenuUpdateInput(rdram, char_menu, stack_addr);
    ARMORINES_CHECK((rdram_r32(rdram, port0_ctrl + 0xB0u) & 0x8000u) == 0u);

    /* Fresh LMB click on Myra selects [4] and confirms */
    ArmControls_FeedMouseButton(1, true);
    ArmControls_FeedMouseButton(1, false);
    ArmMenuMouse_OnMenuUpdateInput(rdram, char_menu, stack_addr);
    ARMORINES_CHECK(rdram_r16(rdram, char_menu + 0x00u) == 4);
    ARMORINES_CHECK((rdram_r32(rdram, port0_ctrl + 0xB0u) & 0x8000u) == 0x8000u);

    /* Fresh LMB click on Tony (vx=87, vy=125 -> wx=842, wy=750) selects [3] and confirms */
    rdram_w32(rdram, port0_ctrl + 0xB0u, 0u);
    ArmControls_FeedMousePosition(842.0f, 750.0f, 2560, 1440);
    ArmControls_FeedMouseButton(1, true);
    ArmControls_FeedMouseButton(1, false);
    ArmMenuMouse_OnMenuUpdateInput(rdram, char_menu, stack_addr);
    ARMORINES_CHECK(rdram_r16(rdram, char_menu + 0x00u) == 3);
    ARMORINES_CHECK((rdram_r32(rdram, port0_ctrl + 0xB0u) & 0x8000u) == 0x8000u);

    /* Fresh LMB click on GO BACK (vx=160, vy=212 -> wx=1280, wy=1272) selects [5] and confirms */
    rdram_w32(rdram, port0_ctrl + 0xB0u, 0u);
    ArmControls_FeedMousePosition(1280.0f, 1272.0f, 2560, 1440);
    ArmControls_FeedMouseButton(1, true);
    ArmControls_FeedMouseButton(1, false);
    ArmMenuMouse_OnMenuUpdateInput(rdram, char_menu, stack_addr);
    ARMORINES_CHECK(rdram_r16(rdram, char_menu + 0x00u) == 5);
    ARMORINES_CHECK((rdram_r32(rdram, port0_ctrl + 0xB0u) & 0x8000u) == 0x8000u);

    /* 6. Rumble Pak modal: FADE_IN click deferral + minimum 36x16 button target for small "OK" */
    const uint32_t rumble_menu = 0x80756000u;
    const uint32_t rumble_items = 0x80756200u;
    rdram_w32(rdram, stack_addr, rumble_menu);
    rdram_w16(rdram, rumble_menu + 0x00u, 0);
    rdram_w32(rdram, rumble_menu + 0x0Cu, rumble_items);
    rdram_w32(rdram, rumble_menu + 0x10u, 9u);
    rdram_w32(rdram, rumble_menu + 0x20u, port0_ctrl);
    rdram_w16(rdram, rumble_menu + 0x28u, 1); /* FADE_IN */

    rdram_w16(rdram, rumble_items + 8u * 0x28u + 0x04u, 0);
    rdram_w32(rdram, rumble_items + 8u * 0x28u + 0x08u, 0x01811841u);
    ArmMenuMouse_OnMenuBeginDraw(rdram, rumble_menu);
    /* Raw 228..252, 263..277 at 480x360 -> virt 152..168, 175.3..184.7 (16x9.3px) */
    rdram_w32(rdram, metr_addr + 0x14u, 228u); rdram_w32(rdram, metr_addr + 0x18u, 252u);
    rdram_w32(rdram, metr_addr + 0x1Cu, 263u); rdram_w32(rdram, metr_addr + 0x20u, 277u);
    ArmMenuMouse_OnMenuRecordItem(rdram, rumble_menu, 8, rumble_items + 8u * 0x28u, metr_addr, 0u, true);

    /* First tick triggers menu-switch click discard */
    ArmControls_FeedMousePosition(1364.0f, 1080.0f, 2560, 1440); /* vx=174, vy=180 (inside expanded 36x16 OK box) */
    ArmMenuMouse_OnMenuUpdateInput(rdram, rumble_menu, stack_addr);
    ARMORINES_CHECK(rdram_r16(rdram, rumble_menu + 0x00u) == 8);

    /* Click during FADE_IN (state=1) must remain queued until state becomes ACTIVE (2) */
    rdram_w32(rdram, port0_ctrl + 0xB0u, 0u);
    ArmControls_FeedMouseButton(1, true);
    ArmControls_FeedMouseButton(1, false);
    ArmMenuMouse_OnMenuUpdateInput(rdram, rumble_menu, stack_addr);
    ARMORINES_CHECK((rdram_r32(rdram, port0_ctrl + 0xB0u) & 0x8000u) == 0u);

    rdram_w16(rdram, rumble_menu + 0x28u, 2); /* Transition to ACTIVE */
    ArmMenuMouse_OnMenuUpdateInput(rdram, rumble_menu, stack_addr);
    ARMORINES_CHECK((rdram_r32(rdram, port0_ctrl + 0xB0u) & 0x8000u) == 0x8000u);

    ArmControls_Shutdown();
    free(rdram);
}

static void test_smart_control_filter(void) {
    ArmControlConfig cfg;
    ArmControls_InitDefaultConfig(&cfg);
    ArmControls_Init();
    ArmControls_SetOverlayOpen(false);
    ArmControls_SetActiveInputDevice(ARMORINES_INPUT_DEVICE_CONTROLLER);

    ARMORINES_CHECK(ArmControls_GetEffectiveProfile(&cfg) == ARMORINES_PROFILE_MODERN);
    cfg.classic_controls = true;
    ARMORINES_CHECK(ArmControls_GetEffectiveProfile(&cfg) == ARMORINES_PROFILE_CLASSIC);
    cfg.classic_controls = false;

    ArmControls_SetKeyScancode(58, true); /* F1 */
    ArmControls_SetKeyScancode(65, true); /* F8 */
    ArmControls_SetKeyScancode(226, true); /* LAlt */
    ARMORINES_CHECK(ArmControls_GetActiveInputDevice() == ARMORINES_INPUT_DEVICE_CONTROLLER);

    ArmControls_SetOverlayOpen(true);
    ArmControls_SetKeyScancode(26, true);
    ArmControls_FeedMouseButton(1, true);
    ArmControls_SetOverlayOpen(false);
    ARMORINES_CHECK(ArmControls_GetActiveInputDevice() == ARMORINES_INPUT_DEVICE_CONTROLLER);
    ArmControls_SetKeyScancode(26, false);
    ArmControls_FeedMouseButton(1, false);

    ArmControls_SetKeyScancode(26, true); /* W */
    ARMORINES_CHECK(ArmControls_GetEffectiveProfile(&cfg) == ARMORINES_PROFILE_MKB);
    ArmControls_SetKeyScancode(26, false);
    ArmControls_NoteControllerActivity();
    ARMORINES_CHECK(ArmControls_GetEffectiveProfile(&cfg) == ARMORINES_PROFILE_MODERN);

    cfg.custom_controls = true;
    ARMORINES_CHECK(ArmControls_GetEffectiveProfile(&cfg) == ARMORINES_PROFILE_CUSTOM);
    ArmControls_Shutdown();
}

int main(void) {
    test_profile_parsing();
    test_retro_mapping_and_swaps();
    test_deadzone_and_sensitivity();
    test_custom_bindings();
    test_menu_mouse_projection_and_suppression();
    test_menu_mouse_live_pipeline();
    test_smart_control_filter();
    printf("[test_controls] All Armorines control mapping unit tests passed.\n");
    return 0;
}
