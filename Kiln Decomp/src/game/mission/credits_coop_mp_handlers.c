/*
 * Scrolling credits bottom rows, co-op/character menu callbacks, and
 * multiplayer setup formatting and input handlers.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/credits_coop_mp_handlers.h"

static MissionStringSlot *MissionScript_LookupCreditsSlot(u32 line_index) {
    const void *mode_raw = kMissionTable_0622;
    const MissionWordSlot *page_mode = mode_raw;

    if (line_index < MISSION_CREDITS_LINE_COUNT) {
        if (page_mode->value_00 == MISSION_CREDITS_MODE_PRIMARY) {
            const void *primary_table_raw = kMissionTable_0619;
            const MissionCreditsLineTable *primary_table = primary_table_raw;

            return primary_table->entries[line_index];
        } else {
            const void *alt_table_raw = kMissionTable_0620;
            const MissionCreditsLineTable *alt_table = alt_table_raw;

            return alt_table->entries[line_index];
        }
    }

    {
        void *blank_slot_raw = kActorTable_0003;
        MissionStringSlot *blank_slot = blank_slot_raw;

        return blank_slot;
    }
}

static s32 MissionScript_BindCreditsLine(
    void *menu_item_raw,
    s32 line_offset,
    f32 y_offset) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *top_line_raw = kMissionTable_0621;
    const MissionWordSlot *top_line = top_line_raw;
    const void *base_x_raw = kMissionTable_0626;
    const MissionHalfwordSlot *base_x = base_x_raw;
    u32 line_index = (u32)(top_line->value_00 + line_offset);

    menu_item->opacity_1c = MISSION_MENU_ALPHA_OPAQUE;
    menu_item->label_ptr_14 = MissionScript_LookupCreditsSlot(line_index);
    menu_item->flags_08 &= ~MISSION_MENU_FLAG_400;
    menu_item->pos_x_0c = base_x->value_00;
    menu_item->pos_y_0e = (s16)(s32)(gMissionFloat_0627 + y_offset);
    return 0;
}

static s32 MissionScript_OpenPlayerSelectionMenu(void *menu_ctx_raw, s32 selection_mode) {
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionPlayerActor *player = menu_ctx->player_1c;

    player->team_id_7f0 = selection_mode;
    player->profile_570->character_32 = 0;
    MissionScript_Update_0025(
        &player->owner_574->menu_stack_554,
        &gMissionState_0559,
        (s32)(uintptr_t)player,
        (s32)(uintptr_t)player->ctrl_658,
        player->port_index_56c);
    return 1;
}

s32 MissionScript_Calc_0097(void *menu_item_raw) {
    return MissionScript_BindCreditsLine(
        menu_item_raw,
        5,
        MISSION_CREDITS_ROW5_Y_OFFSET);
}

s32 MissionScript_Calc_0098(void *menu_item_raw) {
    return MissionScript_BindCreditsLine(
        menu_item_raw,
        6,
        MISSION_CREDITS_ROW6_Y_OFFSET);
}

s32 MissionScript_Calc_0099(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *top_line_raw = kMissionTable_0621;
    const MissionWordSlot *top_line = top_line_raw;
    const void *base_x_raw = kMissionTable_0626;
    const MissionHalfwordSlot *base_x = base_x_raw;
    s32 line_index = top_line->value_00 + 7;
    MissionStringSlot *label_slot = MissionScript_LookupCreditsSlot((u32)line_index);

    if ((line_index >= MISSION_CREDITS_END_LINE_INDEX) ||
        (label_slot->text_00[0] == '\0')) {
        void *override_raw = kMissionTable_0628;
        MissionWordSlot *override_percent = override_raw;

        override_percent->value_00 = MISSION_TEXT_FULL_PERCENT;
    }

    menu_item->label_ptr_14 = label_slot;
    menu_item->pos_x_0c = base_x->value_00;
    menu_item->pos_y_0e = (s16)(s32)(gMissionFloat_0627 + MISSION_CREDITS_ROW7_Y_OFFSET);
    return 0;
}

s32 MissionScript_Get_0100(void) {
    const void *match_raw = gWorldState_0099;
    const MissionMatchState *match_state = match_raw;

    if ((match_state->secondary_status_28 != 0) ||
        (match_state->completion_gate_1c != 0) ||
        (match_state->completion_latched_20 != 0)) {
        return 1;
    }
    return 0;
}

s32 MissionScript_Update_0101(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_raw.
     */
    return MissionScript_OpenPlayerSelectionMenu(menu_ctx_raw, 0);
}

s32 MissionScript_Update_0102(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_raw.
     */
    return MissionScript_OpenPlayerSelectionMenu(menu_ctx_raw, 1);
}

void MissionScript_Update_0103(
    s32 menu_item_addr,
    s32 menu_ctx_addr,
    s32 menu_stack_addr) {
    void *session_raw = gWorldState_0093;
    MissionWorldSessionState *session = session_raw;
    void *actor_flag_raw = kActorTable_0041;
    MissionWordSlot *actor_flag = actor_flag_raw;
    void *controller_slots_raw = &gActorState_0074;
    MissionControllerSlot *controller_slots = controller_slots_raw;
    void *found_port_raw = kMissionTable_0629;
    MissionWordSlot *found_port_slot = found_port_raw;
    s32 found_port = -1;
    s32 port_index;

    session->multiplayer_mode_19 = MISSION_COOP_MODE_ID;
    session->player_count_1a = MISSION_COOP_PLAYER_COUNT;
    actor_flag->value_00 = 0;

    for (port_index = 0; port_index < (s32)MISSION_PLAYER_PORT_COUNT; port_index++) {
        if (CoreCmd_Update_0055(&controller_slots[port_index]) != 0) {
            found_port = port_index;
            break;
        }
    }

    found_port_slot->value_00 = found_port;
    if (found_port >= 0) {
        MissionSessionPlayerSlot *player_slot = &session->mp_slots_82[found_port];

        player_slot->active_2a = 1U;
        player_slot->controller_port_31 = (s8)found_port;
        player_slot->character_32 = 0;
    }

    /*
     * Note: in MIPS asm, all three arguments ($a0..$a2) are forwarded to
     * MissionScript_Update_0059; game_api.h declares MissionScript_Update_0059
     * as (void).
     */
    (void)menu_item_addr;
    (void)menu_ctx_addr;
    (void)menu_stack_addr;
    MissionScript_Update_0059();
}

s32 MissionScript_Dispatch_0104(s32 menu_item_addr) {
    /*
     * Note: the two instructions immediately preceding the split label load
     * the active game type byte from gWorldState_0096 into $v1 before the
     * jump-table dispatch.
     */
    MissionMenuItem *menu_item = (MissionMenuItem *)(uintptr_t)(u32)menu_item_addr;
    void *text_buf_raw = &gMissionState_0734;
    MissionOptionTextBuffer *text_buf = text_buf_raw;
    const void *label_table_raw = kMissionTable_0025;
    const MissionMpLabelTable *label_table = label_table_raw;
    const void *mode_slot_raw;
    const MissionStringSlot *mode_slot;

    switch (gWorldState_0096) {
        case MISSION_GAME_TYPE_RACE_WARS:
            mode_slot_raw = kMissionTable_0155;
            break;
        case MISSION_GAME_TYPE_CTF:
            mode_slot_raw = kMissionTable_0156;
            break;
        case MISSION_GAME_TYPE_KING_OF_HILL:
            mode_slot_raw = kMissionTable_0157;
            break;
        case MISSION_GAME_TYPE_BUG_BALL:
            mode_slot_raw = kMissionTable_0158;
            break;
        case MISSION_GAME_TYPE_DEATHMATCH:
        default:
            mode_slot_raw = kMissionTable_0154;
            break;
    }

    mode_slot = mode_slot_raw;
    sprintf(text_buf->text, "%s : %s", label_table->game_type_label_40, mode_slot->text_00);
    menu_item->label_ptr_14 = &gMissionState_0561;
    return 0;
}

s32 MissionScript_Update_0105(s32 menu_ctx_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_addr.
     */
    MissionMenuContext *menu_ctx = (MissionMenuContext *)(uintptr_t)(u32)menu_ctx_addr;
    void *session_raw = gWorldState_0093;
    MissionWorldSessionState *session = session_raw;

    session->game_type_23 = (u8)MissionScript_Update_0022(
        menu_ctx,
        (s32)session->game_type_23,
        1,
        MISSION_GAME_TYPE_MIN,
        MISSION_GAME_TYPE_MAX,
        1);
    return 0;
}

s32 MissionScript_Update_0106(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    void *text_buf_raw = &gMissionState_0735;
    MissionOptionTextBuffer *text_buf = text_buf_raw;
    const void *label_table_raw = kMissionTable_0025;
    const MissionMpLabelTable *label_table = label_table_raw;
    const void *toggle_slot_raw = (gWorldState_0096 == MISSION_GAME_TYPE_CTF)
        ? kMissionTable_0139
        : kMissionTable_0140;
    const MissionStringSlot *toggle_slot = toggle_slot_raw;

    menu_item->flags_08 &= ~MISSION_MENU_ITEM_ENABLED_FLAG;
    sprintf(text_buf->text, "%s : %s", label_table->team_game_label_44, toggle_slot->text_00);
    menu_item->label_ptr_14 = &gMissionState_0562;
    return 0;
}

s32 MissionScript_Update_0107(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    void *text_buf_raw = &gMissionState_0736;
    MissionOptionTextBuffer *text_buf = text_buf_raw;
    const void *label_table_raw = kMissionTable_0025;
    const MissionMpLabelTable *label_table = label_table_raw;
    u8 time_limit = gMissionState_0699;

    if (time_limit != 0U) {
        sprintf(
            text_buf->text,
            "%s : %d %s",
            label_table->time_limit_label_48,
            (s32)time_limit,
            label_table->minutes_label_4c);
    } else {
        sprintf(
            text_buf->text,
            "%s : %s",
            label_table->time_limit_label_48,
            label_table->none_label_14);
    }

    menu_item->label_ptr_14 = &gMissionState_0563;
    return 0;
}

s32 MissionScript_Update_0108(s32 menu_ctx_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_addr.
     */
    MissionMenuContext *menu_ctx = (MissionMenuContext *)(uintptr_t)(u32)menu_ctx_addr;
    void *session_raw = gWorldState_0093;
    MissionWorldSessionState *session = session_raw;

    session->time_limit_20 = (u8)MissionScript_Update_0022(
        menu_ctx,
        (s32)session->time_limit_20,
        MISSION_TIME_LIMIT_STEP,
        MISSION_TIME_LIMIT_MIN,
        MISSION_TIME_LIMIT_MAX,
        0);
    return 0;
}

s32 MissionScript_Update_0109(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    void *text_buf_raw = &gMissionState_0737;
    MissionOptionTextBuffer *text_buf = text_buf_raw;
    const void *label_table_raw = kMissionTable_0025;
    const MissionMpLabelTable *label_table = label_table_raw;
    u8 frag_limit = gMissionState_0700;

    if (frag_limit != 0U) {
        sprintf(
            text_buf->text,
            "%s : %d",
            label_table->frag_limit_label_50,
            (s32)frag_limit);
    } else {
        sprintf(
            text_buf->text,
            "%s : %s",
            label_table->frag_limit_label_50,
            label_table->none_label_14);
    }

    menu_item->label_ptr_14 = &gMissionState_0564;
    return 0;
}

s32 MissionScript_Update_0110(s32 menu_ctx_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_addr.
     */
    MissionMenuContext *menu_ctx = (MissionMenuContext *)(uintptr_t)(u32)menu_ctx_addr;
    void *session_raw = gWorldState_0093;
    MissionWorldSessionState *session = session_raw;

    session->frag_limit_21 = (u8)MissionScript_Update_0022(
        menu_ctx,
        (s32)session->frag_limit_21,
        MISSION_FRAG_LIMIT_STEP,
        MISSION_FRAG_LIMIT_MIN,
        MISSION_FRAG_LIMIT_MAX,
        0);
    return 0;
}

s32 MissionScript_Update_0111(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_raw.
     */
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    s32 selected_arena = (s32)(u8)gMissionState_0701;

    if (CoreCmd_Update_0057(menu_ctx->ctrl_20) != 0) {
        MissionScript_Get_0052(&selected_arena);
    } else if (CoreCmd_Update_0056(menu_ctx->ctrl_20) != 0) {
        MissionScript_Update_0053(&selected_arena);
    }

    gMissionState_0701 = (s8)selected_arena;
    return 0;
}

s32 MissionScript_Get_0112(void) {
    gMissionState_0709 = 0;
    return 0;
}
