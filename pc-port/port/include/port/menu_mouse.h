#ifndef ARMORINES_PORT_MENU_MOUSE_H
#define ARMORINES_PORT_MENU_MOUSE_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convert desktop window coordinates (wx, wy) to virtual 4:3 N64 menu space ([0..320] x [0..240]). */
void ArmMenuMouse_WindowToN64(float wx, float wy,
                              int win_w, int win_h,
                              bool widescreen,
                              float *out_x, float *out_y);

/* Return true while Armorines appears to be in a title/frontend/pause/modal menu rather than active gameplay. */
bool ArmMenuMouse_DetectMenuMode(const uint8_t *rdram);

/* Return true only during live FPS gameplay (no pause/menu/intro/overlay active). */
bool ArmMenuMouse_IsFpsGameplay(const uint8_t *rdram);

/* Sync PC overlay visibility so background menu mouse & intro skip stay inactive while settings/bug report is open. */
void ArmMenuMouse_SetOverlayOpen(bool open);

/* Frontend tick hook (Menu_Update_0006): updates mode flags and services click/any-button/any-key intro skip. */
void ArmMenuMouse_OnFrontendTick(uint8_t *rdram);

/* Unified menu engine draw hooks (SwarmAi_Update_0120): capture pixel-exact aligned screen hitboxes. */
void ArmMenuMouse_OnMenuBeginDraw(uint8_t *rdram, uint32_t menu_addr);
void ArmMenuMouse_OnMenuRecordItem(uint8_t *rdram,
                                   uint32_t menu_addr,
                                   int32_t item_idx,
                                   uint32_t item_addr,
                                   uint32_t draw_metrics_addr,
                                   uint32_t def_flags,
                                   bool has_action);

/* Unified menu engine input hook (SwarmAi_Update_0119): apply hover, LMB/RMB, wheel, and slider input. */
void ArmMenuMouse_OnMenuUpdateInput(uint8_t *rdram, uint32_t menu_addr, uint32_t menu_stack_addr);

/* Legacy stub kept for backwards API compatibility. */
void ArmMenuMouse_ApplyMenuInput(uint8_t *rdram,
                                 float n64_x, float n64_y,
                                 bool lmb_click, bool rmb_click,
                                 int wheel_y);

/* Map an SDL scancode to a keyboard character index, or -1 if unmapped / -2 for Back/Esc. */
int ArmMenuMouse_ScancodeToKbKey(int sdl_scancode);

#ifdef __cplusplus
}
#endif

#endif /* ARMORINES_PORT_MENU_MOUSE_H */
