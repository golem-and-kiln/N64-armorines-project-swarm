/* Frontend boot sequence and attract/splash screen state callbacks. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/frontend_boot_attract.h"

static void *Frontend_AddrToPtr(u32 addr) {
    FrontendByteView *view = (FrontendByteView *)(uintptr_t)addr;

    return view;
}

void Menu_Update_0017(void *world_ptr) {
    void *clock_raw = gWorldState_0099;
    FrontendClockState *clock = clock_raw;
    void *session_raw = gWorldState_0093;
    FrontendSessionState *session = session_raw;

    clock->slot_54 = 0;
    gCoreState_0117 = 0;
    session->single_player_active_6a = 1U;
    session->mode_19 = 0U;
    session->player_count_1a = 1U;
    Menu_Update_0001((s32)(uintptr_t)world_ptr, 0, 0);
    LevelLoad_Update_0026(gSceneRegistry, 0, 0);
}

void Menu_Update_0018(void *world_ptr) {
    FrontendWorldState *world = world_ptr;
    void *expansion_flag_raw = kMenuTable_0024;
    const FrontendS32Slot *expansion_flag = expansion_flag_raw;
    void *skip_lock_raw = kMenuTable_0025;
    FrontendS32Slot *skip_lock = skip_lock_raw;
    s32 next_state = FRONTEND_STATE_TITLE_SEQ_3;
    s32 skip_state;

    if (((u32)AnimPose_Get_0094() > FRONTEND_EXPANSION_RAM_THRESHOLD) &&
        (expansion_flag->value != 0)) {
        next_state = FRONTEND_STATE_EXPANSION_LOGO;
    }

    if (world->state_timer_1d574 > 60.0f) {
        skip_lock->value = 0;
    }

    if (skip_lock->value != 0) {
        skip_state = FRONTEND_STATE_NONE;
    } else {
        skip_state = next_state;
    }

    if (Menu_Calc_0007(world_ptr, 12.0f, next_state, skip_state) != 0) {
        skip_lock->value = 0;
    }
}

void Menu_Update_0019(void *world_ptr) {
    void *screen_width_raw = kAnimTable_0016;
    const FrontendS32Slot *screen_width_slot = screen_width_raw;
    s32 screen_width = screen_width_slot->value;
    uintptr_t text_slot_addr = FRONTEND_OVERLAY_TEXT_PTR_ADDR;
    const FrontendOverlayPtrSlot *text_slot = (const FrontendOverlayPtrSlot *)text_slot_addr;
    f32 center_x;

    if (screen_width >= FRONTEND_HIRES_WIDTH_MIN) {
        center_x = (f32)((f64)(screen_width / 2) - 12.0);
    } else {
        center_x = (f32)(screen_width / 2);
    }

    CoreCmd_Update_0093(world_ptr,
                        1,
                        Frontend_AddrToPtr(text_slot->addr),
                        (s32)center_x,
                        FRONTEND_LEGAL_TEXT_START_Y,
                        FRONTEND_LEGAL_TEXT_LINE_STEP,
                        0.7f,
                        1.0f);
}

void Menu_Update_0020(void *world_ptr) {
    Menu_Update_0001((s32)(uintptr_t)world_ptr, 0, 0);
}

void Menu_Update_0021(void *world_ptr) {
    void *expansion_flag_raw = kMenuTable_0024;
    FrontendS32Slot *expansion_flag = expansion_flag_raw;

    if (Menu_Calc_0007(world_ptr, 4.0f, FRONTEND_STATE_TITLE_SEQ_3, FRONTEND_STATE_TITLE_SEQ_3) != 0) {
        expansion_flag->value = 0;
    }
}

void Menu_Update_0022(void) {
    Hud_Update_0127(1);
}

void Menu_Update_0023(void *world_ptr) {
    Menu_Calc_0007(world_ptr, 4.0f, FRONTEND_STATE_TITLE_SEQ_7, FRONTEND_STATE_TITLE_SEQ_7);
}

void Menu_Update_0024(void *world_ptr) {
    CoreCmd_Update_0086(world_ptr, FRONTEND_SPLASH_SCENE_ID);
}

void Menu_Stub_0025(void) {
}

void Menu_Update_0026(void *world_ptr) {
    Menu_Update_0009(world_ptr, FRONTEND_STATE_TITLE_SEQ_6);
}

void Menu_Update_0027(void *world_ptr) {
    Menu_Update_0010(world_ptr);
    Menu_Update_0013(world_ptr);
}

void Menu_Stub_0028(void) {
}

void Menu_Stub_0029(void) {
}

void Menu_Stub_0030(void) {
}

void Menu_Update_0031(void) {
    Hud_Update_0127(1);
}

void Menu_Update_0032(void *world_ptr) {
    Menu_Calc_0007(world_ptr, 30.0f, FRONTEND_STATE_TITLE_SEQ_7, FRONTEND_STATE_TITLE_SEQ_7);
}
