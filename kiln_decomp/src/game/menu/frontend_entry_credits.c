/* Frontend gameplay-entry loaders, scrolling credits state callbacks, and state-entry dispatcher. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/frontend_entry_credits.h"

static void *FrontendPart04_AddrToPtr(u32 addr) {
    SwarmByteView *view = (SwarmByteView *)(uintptr_t)addr;

    return view;
}

static FrontendPart04StateFn FrontendPart04_AddrToStateFn(u32 addr) {
    FrontendPart04StateFn fn = NULL;
    uintptr_t raw_addr = (uintptr_t)addr;

    memcpy(&fn, &raw_addr, sizeof(fn));
    return fn;
}

static void FrontendPart04_StepCreditsScroll(void *world_ptr) {
    if (gMenuState_0077 != 0) {
        void *timing_raw = kCameraTable_0008;
        const FrontendEntryCreditsFrameTiming *frame_timing = timing_raw;
        f32 remaining_delay = gMenuFloat_0081 - frame_timing->frame_step;

        gMenuFloat_0081 = remaining_delay;
        if ((f64)remaining_delay <= 0.0) {
            CameraScript_Update_0032(world_ptr);
        }
    } else {
        void *height_raw = kAnimTable_0017;
        const SwarmS32Slot *height_slot = height_raw;
        s32 screen_height = height_slot->value;
        f64 scroll_step = (screen_height >= FRONTEND_PART04_HIRES_HEIGHT_MIN) ? 1.0 : 0.5;
        f64 line_step;
        f64 updated_y;

        gCoreFloat_0137 = (f32)((f64)gCoreFloat_0137 - scroll_step);
        line_step = (f64)height_slot->value * FRONTEND_PART04_CREDITS_LINE_SCALE;
        updated_y = (f64)gCoreFloat_0137;

        if (updated_y <= -line_step) {
            uintptr_t table_slot_addr = FRONTEND_PART04_CREDITS_LINES_PTR_ADDR;
            const SwarmOverlayPtrSlot *lines_ptr_slot =
                (const SwarmOverlayPtrSlot *)table_slot_addr;
            const FrontendEntryCreditsOverlayLineTable *line_table =
                (const FrontendEntryCreditsOverlayLineTable *)(uintptr_t)lines_ptr_slot->addr;
            s32 next_line = gCoreState_0109 + 1;

            gCoreState_0109 = next_line;
            gCoreFloat_0137 = (f32)(updated_y + line_step);

            if (line_table->lines[next_line] == 0U) {
                gMenuState_0077 = 1;
                gMenuFloat_0081 = FRONTEND_PART04_CREDITS_END_DELAY;
            }
        }
    }
}

static void FrontendPart04_UpdateCreditsSkip(void *world_ptr) {
    void *skip_flag_raw = kMenuTable_0026;
    const SwarmS32Slot *skip_flag = skip_flag_raw;

    if (skip_flag->value != 0) {
        Menu_Update_0009(world_ptr, FRONTEND_PART04_STATE_BOOT_NEXT);
        return;
    }

    if (((gAiState_0036 & FRONTEND_PART04_START_BUTTON_MASK) != 0) &&
        (gMenuState_0077 == 0)) {
        gMenuState_0077 = 1;
        gAiState_0036 = 0;
        gMenuFloat_0081 = FRONTEND_PART04_CREDITS_SKIP_DELAY;
    }
}

void Menu_Update_0049(void *world_ptr) {
    const FrontendEntryCreditsWorldState *world = world_ptr;
    void *boot_flag_raw = kBootTable_0028;
    SwarmS32Slot *boot_flag = boot_flag_raw;

    gCoreState_0119 = 0;
    gCoreState_0117 = 0;
    boot_flag->value = 0;
    CoreCmd_Update_0111();
    Menu_Update_0001((s32)(uintptr_t)world_ptr, (s32)world->menu_mode_1d3da, 1);
    WorldEvt_Update_0001();
    LevelLoad_Update_0026(gSceneRegistry, 0, 0);
    gRenderFloat_0019 = 1.0f;
    gAnimFloat_0013 = 1.0f;
    LevelLoad_Get_0038(gSceneRegistry, world->scene_id_1d5a0, 0);
}

void Menu_Update_0050(void *world_ptr) {
    FrontendEntryCreditsWorldState *world = world_ptr;
    void *clock_raw = gWorldState_0099;
    FrontendEntryCreditsClockState *clock = clock_raw;
    void *boot_flag_raw = kBootTable_0028;
    SwarmS32Slot *boot_flag = boot_flag_raw;
    s32 load_param = 1;

    clock->slot_54 = 0;
    gCoreState_0117 = 0;
    boot_flag->value = 0;
    CoreCmd_Update_0111();
    CameraScript_Update_0009();

    if (SysInit_Get_0013() != 0) {
        load_param = 0;
        world->scene_id_1d5a0 = SysInit_Get_0012();
    }

    Menu_Update_0001((s32)(uintptr_t)world_ptr, (s32)world->menu_mode_1d3da, load_param);
    clock->slot_8c = 0;

    if (SysInit_Get_0013() != 0) {
        SysInit_Update_0015();
    }

    WorldEvt_Update_0001();
    gRenderFloat_0019 = 1.0f;
    gAnimFloat_0013 = 1.0f;
    LevelLoad_Update_0032(gSceneRegistry);
    LevelLoad_Get_0038(gSceneRegistry, world->scene_id_1d5a0, 0);
}

void Menu_Stub_0051(void) {
}

void Menu_Stub_0052(void) {
}

void Menu_Stub_0053(void) {
}

void Menu_Stub_0054(void) {
}

void Menu_Update_0055(void *world_ptr, s32 scene_id) {
    FrontendEntryCreditsWorldState *world = world_ptr;
    FrontendEntryCreditsSceneLoadEntry load_entry;
    s32 target_scene_id = scene_id;

    if (LevelLoad_Update_0031(gSceneRegistry, -1, target_scene_id, &load_entry, 1) == 0) {
        target_scene_id = 0;
    }

    CoreCmd_Update_0104(gWorldState_0099);
    gCoreState_0117 = 0;
    world->fade_mode_1d585 = FRONTEND_PART04_FADE_OUT;
    world->scene_id_1d5a0 = target_scene_id;
    world->next_state_id_1d580 = FRONTEND_PART04_STATE_13;
}

void Menu_Update_0056(void *world_ptr) {
    FrontendPart04_StepCreditsScroll(world_ptr);
}

void Menu_Update_0057(void) {
    void *skip_flag_raw = kMenuTable_0026;
    SwarmS32Slot *skip_flag = skip_flag_raw;
    void *active_flag_raw = kMenuTable_0027;
    SwarmS32Slot *active_flag = active_flag_raw;
    void *height_raw = kAnimTable_0017;
    const SwarmS32Slot *height_slot = height_raw;
    void *entity_slot_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = entity_slot_raw;

    skip_flag->value = 0;
    gCoreState_0109 = 0;
    gCoreFloat_0137 = (f32)height_slot->value;
    gMenuState_0077 = 0;
    SwarmEntitySlot_GetFirstEntity(entity_slot);
    active_flag->value = 1;
    Hud_Update_0131();
    Hud_Update_0127(FRONTEND_PART04_CREDITS_HUD_MODE);
}

void Menu_Update_0058(void *world_ptr) {
    FrontendPart04_UpdateCreditsSkip(world_ptr);
}

void Menu_Update_0059(s32 world_addr) {
    void *world_ptr = FrontendPart04_AddrToPtr((u32)world_addr);

    Menu_Update_0010(world_ptr);
    CoreCmd_Update_0087();
    FrontendPart04_StepCreditsScroll(world_ptr);
}

void Menu_Update_0060(void) {
    void *session_raw = gWorldState_0093;
    FrontendEntryCreditsSessionState *session = session_raw;
    void *skip_flag_raw = kMenuTable_0026;
    SwarmS32Slot *skip_flag = skip_flag_raw;
    void *active_flag_raw = kMenuTable_0027;
    SwarmS32Slot *active_flag = active_flag_raw;
    void *height_raw = kAnimTable_0017;
    const SwarmS32Slot *height_slot = height_raw;
    void *entity_slot_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = entity_slot_raw;

    session->mode_19 = 0U;
    skip_flag->value = 0;
    gCoreState_0109 = 0;
    gCoreFloat_0137 = (f32)height_slot->value;
    gMenuState_0077 = 0;
    SwarmEntitySlot_GetFirstEntity(entity_slot);
    active_flag->value = 1;
    Hud_Update_0131();
    Hud_Update_0127(FRONTEND_PART04_CREDITS_HUD_MODE);
    skip_flag->value = 1;
    active_flag->value = 0;
}

void Menu_Update_0061(void *world_ptr) {
    FrontendPart04_UpdateCreditsSkip(world_ptr);
}

void Menu_Update_0062(s32 world_addr) {
    void *world_ptr = FrontendPart04_AddrToPtr((u32)world_addr);

    Menu_Update_0010(world_ptr);
    CoreCmd_Update_0087();
    FrontendPart04_StepCreditsScroll(world_ptr);
}

void Menu_Stub_0063(void) {
}

void Menu_Update_0064(void *world_ptr) {
    FrontendEntryCreditsWorldState *world = world_ptr;
    s32 next_state;
    s32 prev_state;

    if ((gCoreState_0134 != FRONTEND_PART04_TRANSITION_READY) || (world->transition_locked != 0)) {
        return;
    }

    world->state_timer_1d574 = 0.0f;
    world->state_id_1d57c = world->next_state_id_1d580;
    CoreCmd_Update_0015();
    Hud_Update_0122(-1);

    next_state = world->next_state_id_1d580;
    if ((next_state != FRONTEND_PART04_STATE_7) &&
        (next_state != FRONTEND_PART04_STATE_11) &&
        ((world->prev_state_id_1d578 != FRONTEND_PART04_STATE_7) ||
         (world->state_id_1d57c != FRONTEND_PART04_STATE_12))) {
        Hud_Update_0127(0);
        Hud_Update_0128();
    }

    if (world->state_id_1d57c != FRONTEND_PART04_STATE_12) {
        CameraScript_Get_0007();
    }

    CoreCmd_Update_0079(0);
    prev_state = world->prev_state_id_1d578;
    if ((prev_state != world->next_state_id_1d580) || (prev_state == 0)) {
        void *state_table_raw = kMenuTable_0028;
        const FrontendEntryCreditsStateEntry *state_table = state_table_raw;
        u32 enter_addr = state_table[world->state_id_1d57c].enter_addr;

        if (enter_addr != 0U) {
            FrontendPart04StateFn enter_fn = FrontendPart04_AddrToStateFn(enter_addr);

            enter_fn(world_ptr);
        }
    }
}
