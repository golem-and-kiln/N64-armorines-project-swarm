/* Frontend state-machine transitions, screen fade overlay, prompt drawing, and Controller Pak boot flow. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/frontend_state_fade_pak.h"

static void *FrontendPart01_AddrToPtr(u32 addr) {
    SwarmByteView *view = (SwarmByteView *)(uintptr_t)addr;

    return view;
}

static FrontendPart01StateFn FrontendPart01_AddrToStateFn(u32 addr) {
    FrontendPart01StateFn fn = NULL;
    uintptr_t raw_addr = (uintptr_t)addr;

    memcpy(&fn, &raw_addr, sizeof(fn));
    return fn;
}

void Menu_Update_0001(s32 world_addr, s32 camera_count, s32 load_param) {
    void *world_raw = FrontendPart01_AddrToPtr((u32)world_addr);
    FrontendStateFadePakWorldState *world = world_raw;

    CameraScript_Update_0023(world->camera_script_1c138, camera_count);
    LevelLoad_Update_0059(world->level_load_1c100, camera_count, load_param);
}

void Menu_Get_0002(void *world_ptr) {
    FrontendStateFadePakWorldState *world = world_ptr;

    world->fade_mode_1d585 = FRONTEND_PART01_FADE_IN;
    world->fade_alpha_1d588 = 0.0f;
    world->fade_flag_1d584 = 0U;
}

void Menu_Update_0003(void *world_ptr) {
    const FrontendStateFadePakWorldState *world = world_ptr;
    void *screen_width_raw = kAnimTable_0016;
    const SwarmS32Slot *screen_width = screen_width_raw;
    void *screen_height_raw = kAnimTable_0017;
    const SwarmS32Slot *screen_height = screen_height_raw;
    u8 fade_rgba[4];
    f32 fade_alpha = world->fade_alpha_1d588;
    u8 overlay_alpha;

    fade_rgba[0] = 0U;
    fade_rgba[1] = 0U;
    fade_rgba[2] = 0U;

    if (fade_alpha < 0.0f) {
        overlay_alpha = FRONTEND_PART01_ALPHA_OPAQUE;
    } else if (fade_alpha > 1.0f) {
        overlay_alpha = 0U;
    } else {
        overlay_alpha = (u8)(~(u32)(s32)(fade_alpha * 255.0f));
    }

    fade_rgba[3] = overlay_alpha;
    CoreCmd_Update_0109(world_ptr,
                        fade_rgba,
                        0,
                        0,
                        screen_width->value,
                        screen_height->value);
}

void Menu_Update_0004(void *world_ptr, s32 target_state) {
    FrontendStateFadePakWorldState *world = world_ptr;

    world->fade_mode_1d585 = FRONTEND_PART01_FADE_IN;
    world->fade_alpha_1d588 = 0.0f;
    world->state_id_1d57c = FRONTEND_PART01_STATE_TRANSITION;
    world->next_state_id_1d580 = target_state;

    if (SysInit_Get_0013() != 0) {
        world->fade_alpha_1d588 = 1.0f;
    }
}

void Menu_Get_0005(void *world_ptr, s32 target_state) {
    FrontendStateFadePakWorldState *world = world_ptr;

    world->fade_mode_1d585 = FRONTEND_PART01_FADE_OUT;
    world->next_state_id_1d580 = target_state;
}

void Menu_Update_0006(void *world_ptr) {
    const FrontendStateFadePakWorldState *world = world_ptr;
    void *reset_flag_raw = kMenuTable_0019;
    SwarmS32Slot *reset_flag = reset_flag_raw;
    void *state_table_raw = kMenuTable_0029;
    const FrontendStateFadePakStateEntry *state_table = state_table_raw;
    void *frame_counter_raw = kCameraTable_0008;
    SwarmU32Slot *frame_counter = frame_counter_raw;
    u32 callback_addr;

    if (reset_flag->value != 0) {
        reset_flag->value = 0;
    }

    SysInit_Get_0016();

    callback_addr = state_table[world->state_id_1d57c].callback_addr;
    if (callback_addr != 0U) {
        FrontendPart01StateFn state_fn = FrontendPart01_AddrToStateFn(callback_addr);

        state_fn(world_ptr);
    }

    if ((world->state_id_1d57c != FRONTEND_PART01_STATE_TRANSITION) && (gCoreState_0134 != 0)) {
        gCoreState_0134 -= 1;
        CoreCmd_Dispatch_0095(world_ptr);
    }

    frame_counter->value += 1U;
}

s32 Menu_Calc_0007(void *world_ptr, f32 duration_sec, s32 timeout_state, s32 skip_state) {
    FrontendStateFadePakWorldState *world = world_ptr;

    if ((gAiState_0036 != 0) && (skip_state != FRONTEND_PART01_STATE_NONE)) {
        world->fade_mode_1d585 = FRONTEND_PART01_FADE_OUT;
        world->next_state_id_1d580 = skip_state;
        gAiState_0036 = 0;
        return 1;
    }

    if ((duration_sec * FRONTEND_PART01_TIMER_TICKS_PER_SEC) < world->state_timer_1d574) {
        world->fade_mode_1d585 = FRONTEND_PART01_FADE_OUT;
        world->next_state_id_1d580 = timeout_state;
        return 1;
    }

    return 0;
}

void Menu_Update_0008(s32 world_addr, s32 scene_id) {
    void *world_raw = FrontendPart01_AddrToPtr((u32)world_addr);
    FrontendStateFadePakWorldState *world = world_raw;
    s32 scene_mask;

    CameraScript_Update_0023(world->camera_script_1c138, 1);
    LevelLoad_Update_0059(world->level_load_1c100, 1, 0);
    scene_mask = (s32)(uintptr_t)SwarmAi_Update_0080(scene_id);
    LevelLoad_Get_0038(gSceneRegistry, ~scene_mask, 0);
    LevelLoad_Update_0033(gSceneRegistry);
    LevelLoad_Update_0034(gSceneRegistry);
}

void Menu_Update_0009(void *world_ptr, s32 target_state) {
    FrontendStateFadePakWorldState *world = world_ptr;

    if (CoreCmd_Update_0021() != 0) {
        world->fade_mode_1d585 = FRONTEND_PART01_FADE_IN;
        world->fade_alpha_1d588 = 0.0f;
        world->state_id_1d57c = FRONTEND_PART01_STATE_TRANSITION;
        world->next_state_id_1d580 = target_state;

        if (SysInit_Get_0013() != 0) {
            world->fade_alpha_1d588 = 1.0f;
        }
    }
}

void Menu_Update_0010(void *world_ptr) {
    FrontendStateFadePakWorldState *world = world_ptr;

    WorldGrid_Update_0015(world->world_grid_03b0);
    Camera_Stub_0032();
    Ai_Stub_0022();
    Menu_Update_0003(world_ptr);
}

void Menu_Update_0011(void *world_ptr) {
    const FrontendStateFadePakWorldState *world = world_ptr;

    if (world->clock_pause_1d598 == 0) {
        CoreCmd_Calc_0117(gWorldState_0099);
    }
}

void Menu_Update_0012(void *world_ptr) {
    FrontendStateFadePakWorldState *world = world_ptr;

    WorldGrid_Update_0015(world->world_grid_03b0);
    Camera_Stub_0032();
    Ai_Stub_0022();
    Menu_Update_0003(world_ptr);
}

void Menu_Update_0013(void *world_ptr) {
    const FrontendStateFadePakWorldState *world = world_ptr;
    void *frame_counter_raw = kCameraTable_0008;
    const SwarmU32Slot *frame_counter = frame_counter_raw;

    if ((FRONTEND_PART01_TIMER_TICKS_PER_SEC <= world->state_timer_1d574) &&
        ((frame_counter->value & FRONTEND_PART01_BLINK_MASK) != 0U)) {
        void *screen_width_raw = kAnimTable_0016;
        const SwarmS32Slot *screen_width = screen_width_raw;
        uintptr_t text_slot_addr = FRONTEND_PART01_PROMPT_TEXT_PTR_ADDR;
        const SwarmOverlayPtrSlot *text_slot =
            (const SwarmOverlayPtrSlot *)text_slot_addr;

        CoreCmd_Update_0093(world_ptr,
                            0,
                            FrontendPart01_AddrToPtr(text_slot->addr),
                            screen_width->value / 2,
                            FRONTEND_PART01_PROMPT_TEXT_Y,
                            FRONTEND_PART01_TEXT_LINE_STEP,
                            1.0f,
                            1.0f);
    }
}

void Menu_Update_0014(void *world_ptr) {
    void *pak_init_raw = kMenuTable_0023;
    SwarmS32Slot *pak_init_flag = pak_init_raw;
    s32 pak_slot = 0;

    gMenuState_0080 = 0;
    Menu_Update_0001((s32)(uintptr_t)world_ptr, 0, 0);
    LevelLoad_Update_0026(gSceneRegistry, 0, 0);
    gCoreState_0143 = MissionText_Update_0142(&pak_slot);
    pak_init_flag->value = 1;
}

void Menu_Update_0015(void *world_ptr) {
    FrontendStateFadePakWorldState *world = world_ptr;
    void *pak_init_raw = kMenuTable_0023;
    const SwarmS32Slot *pak_init_flag = pak_init_raw;

    if (pak_init_flag->value == 0) {
        return;
    }

    if ((world->fade_mode_1d585 == FRONTEND_PART01_FADE_NONE) && (gCoreState_0125 > 0)) {
        gCoreState_0125 -= 1;
    }

    if ((gCoreState_0125 <= 0) && (gMenuState_0080 == 0)) {
        gCoreState_0125 = 0;
        gMenuState_0080 = 1;

        if (gCoreState_0146 != 0) {
            if (CoreCmd_Get_0070() == 0) {
                s32 script_handle = MissionScript_Update_0025(
                    world->menu_script_1c6cc,
                    &gActorState_0004,
                    0,
                    (s32)(uintptr_t)gActorState_0073,
                    0);
                MissionScript_Get_0057(script_handle, Menu_Get_0069, Menu_Stub_0068);
            } else {
                CoreCmd_Update_0084((s32)(uintptr_t)world->menu_script_1c6cc);
            }
        } else {
            gCoreState_0145 = 1;
        }

        gCoreState_0143 = 0;
    }

    if (gCoreState_0145 != 0) {
        MissionScript_Update_0033(world->menu_script_1c6cc);
        Menu_Get_0005(world_ptr, FRONTEND_PART01_STATE_BOOT_NEXT);
    }
}

void Menu_Update_0016(void *world_ptr) {
    void *pak_init_raw = kMenuTable_0023;
    const SwarmS32Slot *pak_init_flag = pak_init_raw;

    if (pak_init_flag->value == 0) {
        return;
    }

    if (gCoreState_0143 != 0) {
        void *screen_width_raw = kAnimTable_0016;
        const SwarmS32Slot *screen_width = screen_width_raw;
        uintptr_t text_slot_addr = FRONTEND_PART01_PAK_TEXT_PTR_ADDR;
        const SwarmOverlayPtrSlot *text_slot =
            (const SwarmOverlayPtrSlot *)text_slot_addr;

        CoreCmd_Update_0093(world_ptr,
                            1,
                            FrontendPart01_AddrToPtr(text_slot->addr),
                            screen_width->value / 2,
                            FRONTEND_PART01_PAK_TEXT_Y,
                            FRONTEND_PART01_TEXT_LINE_STEP,
                            1.0f,
                            1.0f);
        return;
    }

    Menu_Update_0012(world_ptr);
}
