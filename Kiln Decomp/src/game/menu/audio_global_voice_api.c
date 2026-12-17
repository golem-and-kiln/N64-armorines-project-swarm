/* Global audio driver wrapper entry points for voice playback, control, and state updates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"

#define HUD_AUDIO_INVALID_HANDLE (-1)

void Hud_Update_0110(void) {
    Hud_Update_0013(&gMenuState_0072);
}

s32 Hud_Update_0111(
    s16 sound_id,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 owner_param,
    s32 flags,
    s32 extra_param
) {
    if (gMenuState_0076 == 0) {
        return Hud_Update_0018(
            &gMenuState_0072,
            sound_id,
            pos_x_bits,
            pos_y_bits,
            pos_z_bits,
            owner_param,
            flags,
            extra_param
        );
    }
    return HUD_AUDIO_INVALID_HANDLE;
}

s32 Hud_Update_0112(
    s16 sound_id,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 owner_param,
    s32 flags
) {
    if (gMenuState_0076 == 0) {
        return Hud_Update_0018(
            &gMenuState_0072,
            sound_id,
            pos_x_bits,
            pos_y_bits,
            pos_z_bits,
            owner_param,
            flags,
            0
        );
    }
    return HUD_AUDIO_INVALID_HANDLE;
}

s32 Hud_Update_0113(
    s16 sound_id,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 owner_param,
    s32 flags,
    f32 pitch_scale
) {
    if (gMenuState_0076 == 0) {
        return Hud_Update_0027(
            &gMenuState_0072,
            sound_id,
            pos_x_bits,
            pos_y_bits,
            pos_z_bits,
            owner_param,
            flags,
            pitch_scale
        );
    }
    return HUD_AUDIO_INVALID_HANDLE;
}

s32 Hud_Update_0114(s16 sound_id) {
    if (gMenuState_0076 == 0) {
        void *saved_tag = Hud_Stub_0037(&gMenuState_0072);
        s32 voice_handle;

        Hud_Stub_0036(&gMenuState_0072, 1);
        voice_handle = Hud_Update_0026(
            &gMenuState_0072,
            sound_id,
            0,
            0,
            0,
            0,
            HUD_AUDIO_INVALID_HANDLE
        );
        Hud_Stub_0036(&gMenuState_0072, (s32)(uintptr_t)saved_tag);
        return voice_handle;
    }
    return HUD_AUDIO_INVALID_HANDLE;
}

s32 Hud_Update_0115(
    s32 sound_id,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 owner_param
) {
    if (gMenuState_0076 == 0) {
        return Hud_Update_0019(
            &gMenuState_0072,
            sound_id,
            pos_x_bits,
            pos_y_bits,
            pos_z_bits,
            owner_param
        );
    }
    return HUD_AUDIO_INVALID_HANDLE;
}

s32 Hud_Update_0116(s32 sound_id) {
    if (gMenuState_0076 == 0) {
        void *saved_tag = Hud_Stub_0037(&gMenuState_0072);
        s32 voice_handle;

        Hud_Stub_0036(&gMenuState_0072, 1);
        voice_handle = Hud_Update_0019(&gMenuState_0072, sound_id, 0, 0, 0, 0);
        Hud_Stub_0036(&gMenuState_0072, (s32)(uintptr_t)saved_tag);
        return voice_handle;
    }
    return HUD_AUDIO_INVALID_HANDLE;
}

s32 Hud_Update_0117(s32 voice_handle) {
    return Hud_Update_0044(&gMenuState_0072, voice_handle);
}

void Hud_Update_0118(s32 voice_handle) {
    Hud_Update_0016(&gMenuState_0072, voice_handle);
}

void Hud_Update_0119(s32 category_id) {
    Hud_Update_0023((s32)(uintptr_t)&gMenuState_0072, category_id);
}

void Hud_Update_0120(s32 category_id) {
    Hud_Update_0024((s32)(uintptr_t)&gMenuState_0072, category_id);
}

void Hud_Update_0121(s32 category_id) {
    Hud_Update_0025((s32)(uintptr_t)&gMenuState_0072, category_id);
}

void Hud_Update_0122(s32 filter_arg) {
    Hud_Update_0034(&gMenuState_0072, filter_arg);
}

void Hud_Update_0123(void) {
    Hud_Update_0020(&gMenuState_0072);
}

void Hud_Update_0124(s32 enabled) {
    gMenuState_0073 = enabled;
    if (enabled != 0) {
        Hud_Update_0133();
    } else {
        Hud_Update_0132();
    }
}

void Hud_Update_0125(s32 user_tag) {
    Hud_Stub_0036(&gMenuState_0072, user_tag);
}
