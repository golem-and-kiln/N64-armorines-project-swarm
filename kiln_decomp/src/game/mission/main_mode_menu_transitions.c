/*
 * Main/mode menu transition callbacks: single-player and multiplayer session
 * setup, controller availability gating, submenu navigation, and SI polling.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/main_mode_menu_transitions.h"

static void MissionScript_InitSinglePlayerSession(MissionMenuContext *menu_ctx, s32 clear_actor_flag) {
    void *session_raw = gWorldState_0093;
    MissionWorldSessionState *session = session_raw;
    void *primary_slot_raw = gMissionState_0703;
    MissionSessionPlayerSlot *primary_slot = primary_slot_raw;
    void *controller_slots_raw = &gActorState_0074;
    MissionControllerSlot *controller_slots = controller_slots_raw;
    s32 slot_index;
    s32 port_index;

    session->multiplayer_mode_19 = 0U;
    session->player_count_1a = 1U;
    if (clear_actor_flag != 0) {
        void *actor_flag_raw = kActorTable_0041;
        MissionWordSlot *actor_flag = actor_flag_raw;

        actor_flag->value_00 = 0;
    }

    for (slot_index = (s32)MISSION_PLAYER_PORT_COUNT - 1; slot_index >= 0; slot_index--) {
        session->mp_slots_82[slot_index].active_2a = 0U;
    }

    for (port_index = 0; port_index < (s32)MISSION_PLAYER_PORT_COUNT; port_index++) {
        if (CoreCmd_Update_0055(&controller_slots[port_index]) != 0) {
            primary_slot->active_2a = 1U;
            gMissionState_0704 = (s8)port_index;
            menu_ctx->ctrl_20 = &controller_slots[port_index];
            break;
        }
    }

    Hud_Update_0131();
}

void MissionScript_Update_0113(void *menu_ctx_raw) {
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    s8 port_index = menu_ctx->ctrl_20->port_index_00;

    CoreCmd_Get_0074((s32)port_index);
    MissionText_Update_0127((s32)port_index);
}

void MissionScript_Get_0114(void) {
}

void MissionScript_Get_0115(void) {
    /*
     * Note: the two instructions immediately preceding the split label load
     * the callback pointer from kMissionTable_0615 into $v0 before jalr $v0.
     */
    const void *callback_raw = kMissionTable_0615;
    const MissionCallbackSlot *callback_slot = callback_raw;

    callback_slot->callback_00();
}

s32 MissionScript_Update_0116(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_raw.
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    void *render_state_raw = gRenderState_0108;
    MissionRenderStateBlock *render_state = render_state_raw;
    const SwarmEntitySlot *entity_slot = render_state_raw;

    MissionScript_InitSinglePlayerSession(menu_ctx, 1);
    menu_ctx->player_1c = SwarmEntitySlot_GetFirstEntity(entity_slot);
    CameraScript_Get_0007();
    MissionScript_Update_0002(&render_state->menu_stack_5cc, menu_ctx, &gMissionState_0560);
    return 1;
}

s32 MissionScript_Update_0117(void *menu_ctx_raw, void *menu_stack_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2) and ignores $a0; game_api.h declares a
     * 2-arg signature carrying (menu_ctx_raw, menu_stack_raw).
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    const void *entity_slot_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = entity_slot_raw;

    MissionScript_InitSinglePlayerSession(menu_ctx, 0);
    menu_ctx->player_1c = SwarmEntitySlot_GetFirstEntity(entity_slot);
    MissionScript_Update_0002(menu_stack_raw, menu_ctx, &gMissionState_0585);
    return 1;
}

void MissionScript_Update_0118(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_raw.
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    const void *entity_slot_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = entity_slot_raw;
    MissionPlayerActor *player;
    s8 port_index;

    MissionScript_InitSinglePlayerSession(menu_ctx, 0);
    player = SwarmEntitySlot_GetFirstEntity(entity_slot);
    menu_ctx->player_1c = player;
    port_index = player->ctrl_658->port_index_00;
    CoreCmd_Get_0074((s32)port_index);
    MissionText_Update_0127((s32)port_index);
    MissionScript_Update_0256(menu_ctx, &gMissionState_0604);
}

s32 MissionScript_Update_0119(void) {
    void *render_state_raw = gRenderState_0108;
    MissionRenderStateBlock *render_state = render_state_raw;
    const SwarmEntitySlot *entity_slot = render_state_raw;
    MissionPlayerActor *player = SwarmEntitySlot_GetFirstEntity(entity_slot);

    MissionScript_Update_0025(
        &render_state->menu_stack_5cc,
        &gMenuState_0001,
        (s32)(uintptr_t)player,
        (s32)(uintptr_t)player->ctrl_658,
        0);
    return 1;
}

s32 MissionScript_Update_0120(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_raw.
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;

    if (CoreCmd_Get_0071() >= MISSION_MP_MIN_CONTROLLERS) {
        menu_ctx->layout_0c->item3_flags_80 |= MISSION_MENU_ITEM_ENABLED_FLAG;
    } else {
        menu_ctx->layout_0c->item3_flags_80 &= ~MISSION_MENU_ITEM_ENABLED_FLAG;
        if (menu_ctx->selected_index_00 == MISSION_MENU_ITEM_INDEX_3) {
            menu_ctx->selected_index_00 = MISSION_MENU_FALLBACK_INDEX;
        }
    }
    return 0;
}

s32 MissionScript_Update_0121(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_raw.
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;

    if (CoreCmd_Get_0071() >= MISSION_MP_MIN_CONTROLLERS) {
        menu_ctx->layout_0c->item6_flags_f8 |= MISSION_MENU_ITEM_ENABLED_FLAG;
    } else {
        menu_ctx->layout_0c->item6_flags_f8 &= ~MISSION_MENU_ITEM_ENABLED_FLAG;
        if (menu_ctx->selected_index_00 == MISSION_MENU_ITEM_INDEX_6) {
            menu_ctx->selected_index_00 = MISSION_MENU_FALLBACK_INDEX;
        }
    }
    return 0;
}

s32 MissionScript_Update_0122(void *menu_stack_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2), ignores $a0, and forwards (menu_stack,
     * menu_ctx, &gMissionState_0566) to MissionScript_Update_0002; game_api.h
     * declares a 1-arg signature carrying menu_stack_raw.
     */
    void *session_raw = gWorldState_0093;
    MissionWorldSessionState *session = session_raw;
    void *actor_flag_raw = kActorTable_0041;
    MissionWordSlot *actor_flag = actor_flag_raw;
    s32 slot_index;

    session->multiplayer_mode_19 = 1U;
    session->player_count_1a = (u8)MISSION_PLAYER_PORT_COUNT;
    actor_flag->value_00 = 0;
    for (slot_index = (s32)MISSION_PLAYER_PORT_COUNT - 1; slot_index >= 0; slot_index--) {
        session->mp_slots_82[slot_index].active_2a = 0U;
    }

    MissionScript_Update_0002(menu_stack_raw, NULL, &gMissionState_0566);
    return 1;
}

s32 MissionScript_Update_0123(void *menu_stack_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2), ignores $a0, and forwards (menu_stack,
     * menu_ctx, &gMissionState_0590) to MissionScript_Update_0002; game_api.h
     * declares a 1-arg signature carrying menu_stack_raw.
     */
    MissionScript_Update_0002(menu_stack_raw, NULL, &gMissionState_0590);
    return 1;
}

s32 MissionScript_Update_0124(void *menu_stack_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2), ignores $a0, and forwards (menu_stack,
     * menu_ctx, &gMissionState_0584) to MissionScript_Update_0002; game_api.h
     * declares a 1-arg signature carrying menu_stack_raw.
     */
    MissionScript_Update_0002(menu_stack_raw, NULL, &gMissionState_0584);
    return 1;
}

s32 MissionScript_Update_0125(void) {
    /* Action code 0x0F dispatched on gWorldState_0081. */
    Menu_Get_0005(gWorldState_0081, 0x0F);
    return 1;
}

s32 MissionScript_Update_0126(void *menu_ctx_raw, void *menu_stack_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2) and ignores $a0; game_api.h declares a
     * 2-arg signature carrying (menu_ctx_raw, menu_stack_raw).
     */
    void *saved_hud_raw = kMissionTable_0630;
    MissionWordSlot *saved_hud = saved_hud_raw;
    void *hud_flag_raw = kMissionTable_0631;
    MissionWordSlot *hud_flag = hud_flag_raw;
    const void *target_hud_raw = kMissionTable_0632;
    const MissionWordSlot *target_hud = target_hud_raw;

    Hud_Update_0122(-1);
    saved_hud->value_00 = Hud_Get_0126();
    Hud_Update_0127(target_hud->value_00);
    Hud_Update_0125(1);
    hud_flag->value_00 = 0;
    CoreCmd_Step_0082();
    MissionScript_Update_0002(menu_stack_raw, menu_ctx_raw, &gMissionState_0582);
    return 1;
}

s32 MissionScript_Update_0127(void *menu_stack_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2), ignores $a0, and forwards (menu_stack,
     * menu_ctx, &gMissionState_0567) to MissionScript_Update_0002; game_api.h
     * declares a 1-arg signature carrying menu_stack_raw.
     */
    MissionScript_Update_0002(menu_stack_raw, NULL, &gMissionState_0567);
    return 1;
}

s32 MissionScript_Update_0128(void) {
    void *poll_timer_raw = kMissionTable_0614;
    MissionWordSlot *poll_timer = poll_timer_raw;
    s32 remaining = poll_timer->value_00 - 1;

    poll_timer->value_00 = remaining;
    if (remaining < 0) {
        poll_timer->value_00 = MISSION_CTRL_POLL_RELOAD;
        CoreCmd_Update_0064(MISSION_OS_MESG_BLOCK);
        gCoreState_0096 = 1;
        osRecvMesg(&gCoreState_0103, &gCoreState_0098, MISSION_OS_MESG_BLOCK);
        gCoreState_0096 = 2;
        CoreCmd_Update_0065();
    }
    return 0;
}
