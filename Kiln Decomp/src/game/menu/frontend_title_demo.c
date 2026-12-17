/* Frontend title/main-menu, attract idle timeout, and demo state callbacks. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/frontend_title_demo.h"

static void *FrontendPart03_AddrToPtr(u32 addr) {
    SwarmByteView *view = (SwarmByteView *)(uintptr_t)addr;

    return view;
}

static void FrontendPart03_DrawPromptIfReady(void *world_ptr) {
    const FrontendTitleDemoWorldState *world = world_ptr;
    void *frame_counter_raw = kCameraTable_0008;
    const SwarmU32Slot *frame_counter = frame_counter_raw;

    if ((15.0f <= world->state_timer_1d574) &&
        ((frame_counter->value & FRONTEND_PART03_BLINK_MASK) != 0U)) {
        void *screen_width_raw = kAnimTable_0016;
        const SwarmS32Slot *screen_width = screen_width_raw;
        uintptr_t text_slot_addr = FRONTEND_PART03_PROMPT_TEXT_PTR_ADDR;
        const SwarmOverlayPtrSlot *text_slot =
            (const SwarmOverlayPtrSlot *)text_slot_addr;

        CoreCmd_Update_0093(world_ptr,
                            0,
                            FrontendPart03_AddrToPtr(text_slot->addr),
                            screen_width->value / 2,
                            FRONTEND_PART03_PROMPT_TEXT_Y,
                            FRONTEND_PART03_PROMPT_LINE_STEP,
                            1.0f,
                            1.0f);
    }
}

void Menu_Update_0033(void *world_ptr) {
    CoreCmd_Update_0086(world_ptr, FRONTEND_PART03_SCENE_ID_0384);
    FrontendPart03_DrawPromptIfReady(world_ptr);
}

void Menu_Update_0034(void *world_ptr) {
    FrontendTitleDemoWorldState *world = world_ptr;

    CameraScript_Get_0007();
    Menu_Update_0001((s32)(uintptr_t)world_ptr, (s32)world->menu_mode_1d3da, 0);
    Hud_Update_0127(1);
    LevelLoad_Update_0026(gSceneRegistry, 0, 0);
    MissionScript_Update_0025(&world->menu_list_head_addr_1c6cc,
                              &gMenuState_0001,
                              0,
                              (s32)(uintptr_t)gActorState_0073,
                              0);
}

void Menu_Update_0035(void *world_ptr) {
    FrontendTitleDemoWorldState *world = world_ptr;

    if (gCoreState_0080 != 0) {
        world->state_timer_1d574 = 0.0f;
    }

    if (300.0f < world->state_timer_1d574) {
        void *active_menu_raw = FrontendPart03_AddrToPtr(world->menu_list_head_addr_1c6cc);
        const FrontendTitleDemoScriptNode *active_menu = active_menu_raw;

        if ((active_menu->mode_28 != FRONTEND_PART03_MENU_MODE_4) &&
            (FrontendPart03_AddrToPtr(active_menu->menu_desc_addr_14) == &gMenuState_0001)) {
            Menu_Get_0005(world_ptr, FRONTEND_PART03_STATE_8);
        }
    }
}

void Menu_Update_0036(void *world_ptr) {
    Menu_Update_0012(world_ptr);
}

s32 Menu_Get_0037(void) {
    void *counter_raw = kMenuTable_0022;
    SwarmS32Slot *counter = counter_raw;

    counter->value += 1;
    return counter->value;
}

void Menu_Update_0038(void *world_ptr) {
    CameraScript_Get_0008();
    Menu_Calc_0007(world_ptr, 0.0f, FRONTEND_PART03_STATE_12, FRONTEND_PART03_STATE_7);
}

void Menu_Update_0039(void *world_ptr) {
    Menu_Update_0010(world_ptr);
    FrontendPart03_DrawPromptIfReady(world_ptr);
}

void Menu_Stub_0040(void) {
}

void Menu_Stub_0041(void) {
}

void Menu_Stub_0042(void) {
}

void Menu_Stub_0043(void) {
}

void Menu_Update_0044(void *world_ptr) {
    CameraScript_Get_0008();
    Menu_Update_0009(world_ptr, FRONTEND_PART03_STATE_12);
}

void Menu_Update_0045(void *world_ptr) {
    Menu_Update_0010(world_ptr);
}

void Menu_Update_0046(s32 world_addr) {
    CameraScript_Get_0007();
    Menu_Update_0008(world_addr, FRONTEND_PART03_DEMO_SCENE_ID);
}

void Menu_Update_0047(void *world_ptr) {
    Menu_Update_0009(world_ptr, FRONTEND_PART03_STATE_12);
}

void Menu_Update_0048(void *world_ptr) {
    Menu_Update_0010(world_ptr);
}
