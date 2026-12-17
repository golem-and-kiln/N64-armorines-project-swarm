/* Global audio driver wrappers, mode toggle helpers, and channel handle initialization. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/audio_global_mode_handles.h"

typedef union HudFloatBits {
    f32 f;
    s32 i;
} HudFloatBits;

static s32 Hud_F32ToBits(f32 value) {
    HudFloatBits bits;

    bits.f = value;
    return bits.i;
}

s32 Hud_Get_0126(void) {
    return gMenuState_0074;
}

void Hud_Update_0127(s32 state_mode) {
    if ((gMenuState_0076 == 0) && (gMenuState_0074 != state_mode)) {
        gMenuState_0074 = state_mode;
        if (state_mode == 0) {
            Hud_Update_0128();
        }
    }
}

void Hud_Update_0128(void) {
    Hud_Update_0035((s32)(uintptr_t)&gMenuState_0072);
}

void Hud_Update_0129(void) {
    Hud_Update_0045((s32)(uintptr_t)&gMenuState_0072);
}

void Hud_Update_0130(void) {
    Hud_Update_0047((s32)(uintptr_t)&gMenuState_0072);
}

void Hud_Update_0131(void) {
    Hud_Update_0048((s32)(uintptr_t)&gMenuState_0072);
}

void Hud_Update_0132(void) {
    Hud_Stub_0038(&gMenuState_0072, 0);
}

void Hud_Update_0133(void) {
    Hud_Stub_0038(&gMenuState_0072, 1);
}

void Hud_Update_0134(s32 setting_value) {
    Hud_Stub_0039(&gMenuState_0072, setting_value);
}

void Hud_Update_0135(s32 option_value) {
    Hud_Stub_0043(&gMenuState_0072, option_value);
}

void Hud_Update_0136(f32 scale_value) {
    Hud_Calc_0046(&gMenuState_0072, Hud_F32ToBits(scale_value));
}

void Hud_Update_0137(void) {
    Hud_Update_0049((s32)(uintptr_t)&gMenuState_0072);
}

void Hud_Update_0138(void) {
    Hud_Update_0021((s32)(uintptr_t)&gMenuState_0072);
}

void Hud_Update_0139(void) {
    Hud_Update_0022((s32)(uintptr_t)&gMenuState_0072);
}

void Hud_Get_0140(void *entry_raw) {
    HudAudioChannelEntry *entry = entry_raw;

    entry->sound_id = HUD_AUDIO_HANDLE_NONE;
    entry->voice_handle = HUD_AUDIO_HANDLE_NONE;
}

void Hud_Stub_0141(void) {
}
