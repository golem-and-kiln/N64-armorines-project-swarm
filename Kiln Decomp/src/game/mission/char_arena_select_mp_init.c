/*
 * Character/arena selection menus, scrolling credits controls, multiplayer
 * match initialization, and controller port assignment helpers.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/char_arena_select_mp_init.h"

static s32 MissionScript_IsCharacterSelectable(s32 character_id) {
    s32 unlock_flags = gMissionState_0695;
    u8 world_mode = gWorldState_0096;

    if ((u32)character_id >= MISSION_CHARACTER_COUNT) {
        return 0;
    }
    if (((unlock_flags & MISSION_UNLOCK_FLAG_SLOT_3) == 0) &&
        (character_id == MISSION_CHAR_SLOT_3)) {
        return 0;
    }
    if (((unlock_flags & MISSION_UNLOCK_FLAG_SLOT_6) == 0) &&
        (character_id == MISSION_CHAR_SLOT_6)) {
        return 0;
    }
    if (((unlock_flags & MISSION_UNLOCK_FLAG_SLOT_7) == 0) &&
        (character_id == MISSION_CHAR_SLOT_7)) {
        return 0;
    }
    if (((unlock_flags & MISSION_UNLOCK_FLAG_SLOT_8) == 0) &&
        (character_id == MISSION_CHAR_SLOT_8)) {
        return 0;
    }
    if (((unlock_flags & MISSION_UNLOCK_FLAG_SLOT_9) == 0) &&
        (character_id == MISSION_CHAR_SLOT_9)) {
        return 0;
    }
    if (world_mode != MISSION_WORLD_MODE_UNLOCKED) {
        return (character_id < MISSION_CHARACTER_BASE_LIMIT) ? 1 : 0;
    }
    return 1;
}

static s32 MissionScript_IsArenaSelectable(u32 arena_id) {
    s32 unlock_flags = gMissionState_0695;
    u8 game_type = gWorldState_0096;

    if (arena_id >= MISSION_ARENA_COUNT) {
        return 0;
    }
    if (((unlock_flags & MISSION_ARENA_UNLOCK_BIT_4) == 0) &&
        (arena_id == MISSION_ARENA_SLOT_4)) {
        return 0;
    }
    if (((unlock_flags & MISSION_ARENA_UNLOCK_BIT_KOH_1) == 0) &&
        (game_type == MISSION_GAME_TYPE_KING_OF_HILL) &&
        (arena_id == MISSION_ARENA_SLOT_1)) {
        return 0;
    }
    if (((unlock_flags & MISSION_ARENA_UNLOCK_BIT_KOH_3) == 0) &&
        (game_type == MISSION_GAME_TYPE_KING_OF_HILL) &&
        (arena_id == MISSION_ARENA_SLOT_3)) {
        return 0;
    }
    if (((unlock_flags & MISSION_ARENA_UNLOCK_BIT_CTF_2) == 0) &&
        (game_type == MISSION_GAME_TYPE_CTF) &&
        (arena_id == MISSION_ARENA_SLOT_2)) {
        return 0;
    }
    if (((unlock_flags & MISSION_ARENA_UNLOCK_BIT_CTF_6) == 0) &&
        (game_type == MISSION_GAME_TYPE_CTF) &&
        (arena_id == MISSION_ARENA_SLOT_6)) {
        return 0;
    }
    return 1;
}

static MissionStringSlot *MissionScript_LookupCreditsSlot(u32 line_index) {
    const void *mode_raw = kMissionTable_0622;
    const MissionWordSlot *page_mode = mode_raw;

    if (line_index < MISSION_CREDITS_LINE_COUNT) {
        if (page_mode->value_00 == MISSION_CREDITS_TAB_PRIMARY) {
            const void *primary_raw = kMissionTable_0619;
            const MissionCreditsLineTable *primary_table = primary_raw;

            return primary_table->entries[line_index];
        } else {
            const void *secondary_raw = kMissionTable_0620;
            const MissionCreditsLineTable *secondary_table = secondary_raw;

            return secondary_table->entries[line_index];
        }
    }

    {
        void *blank_raw = kActorTable_0003;
        MissionStringSlot *blank_slot = blank_raw;

        return blank_slot;
    }
}

s32 MissionScript_Update_0049(s32 menu_item_addr, void *menu_ctx_raw, s32 menu_stack_addr) {
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionPlayerActor *player = menu_ctx->player_1c;
    MissionPlayerProfile *profile = player->profile_570;
    s8 character_id = profile->character_32;
    s32 selected_char;

    if ((CoreCmd_Update_0055(menu_ctx->ctrl_20) != 0) &&
        (MissionScript_IsCharacterSelectable((s32)character_id) != 0)) {
        MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;

        LevelLoad_Update_0058(player, (s32)character_id);
        MissionScript_Update_0002(menu_stack, menu_ctx, &gMissionState_0558);
        return 1;
    }

    selected_char = (s32)character_id;
    if (CoreCmd_Update_0057(menu_ctx->ctrl_20) != 0) {
        MissionScript_Update_0047(&selected_char);
    } else if (CoreCmd_Update_0056(menu_ctx->ctrl_20) != 0) {
        MissionScript_Update_0048(&selected_char);
    }

    LevelLoad_Update_0058(player, selected_char);
    MissionScript_Update_0014(menu_item_addr, MISSION_CHAR_MENU_ACTION_ID, selected_char);
    profile->character_32 = (s8)selected_char;
    return 0;
}

s32 MissionScript_Calc_0050(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuItemInstance *menu_item = menu_item_raw;
    const MissionCreditsMenuContext *menu_ctx = menu_ctx_raw;
    MissionCreditsButtonData *button_data = menu_item->label_ptr_14;
    const void *actor_mode_raw = kActorTable_0052;
    const MissionWordSlot *actor_mode = actor_mode_raw;
    void *top_line_raw = kMissionTable_0621;
    MissionWordSlot *top_line = top_line_raw;
    void *page_mode_raw = kMissionTable_0622;
    MissionWordSlot *page_mode = page_mode_raw;
    void *tab0_raw = kMissionTable_0623;
    MissionWordSlot *tab0_progress = tab0_raw;
    void *tab1_raw = kMissionTable_0624;
    MissionWordSlot *tab1_progress = tab1_raw;
    void *anchor_x_raw = kMissionTable_0625;
    MissionWordSlot *anchor_x = anchor_x_raw;
    s32 progress;

    gMissionState_0709 = 0;
    if (menu_ctx->state_scale_34 == MISSION_CREDITS_ACTIVE_SCALE) {
        f32 target_depth;

        if ((s32)menu_ctx->selected_index_00 == menu_item->index_00) {
            progress = (s32)((f32)menu_item->opacity_1c +
                             (gActorFloat_0050 * MISSION_CREDITS_RATE_SCALE));
            if (progress > MISSION_CREDITS_PROGRESS_MAX) {
                progress = MISSION_CREDITS_PROGRESS_MAX;
            }
            menu_item->opacity_1c = progress;
        } else {
            progress = (s32)((f32)menu_item->opacity_1c -
                             (gActorFloat_0050 * MISSION_CREDITS_RATE_SCALE));
            if (progress < 0) {
                progress = 0;
            }
            menu_item->opacity_1c = progress;
        }

        target_depth = (actor_mode->value_00 == MISSION_CREDITS_ACTOR_MODE_ALT)
                           ? MISSION_CREDITS_DEPTH_ALT
                           : MISSION_CREDITS_DEPTH_DEFAULT;
        button_data->depth_14 =
            (((target_depth - MISSION_CREDITS_DEPTH_START) * (f32)menu_item->opacity_1c) *
             MISSION_CREDITS_PERCENT_TO_UNIT) +
            MISSION_CREDITS_DEPTH_START;
    } else {
        progress = (s32)((f32)menu_item->opacity_1c -
                         (gActorFloat_0050 * MISSION_CREDITS_RATE_SCALE));
        if (progress < 0) {
            progress = 0;
        }
        menu_item->opacity_1c = progress;
    }

    switch (button_data->tab_id_08) {
    case MISSION_CREDITS_TAB_PRIMARY:
        tab0_progress->value_00 = menu_item->opacity_1c;
        break;
    case MISSION_CREDITS_TAB_SECONDARY:
        tab1_progress->value_00 = menu_item->opacity_1c;
        break;
    default:
        break;
    }

    if ((tab0_progress->value_00 == 0) && (tab1_progress->value_00 == 0)) {
        page_mode->value_00 = MISSION_CREDITS_TAB_PRIMARY;
    } else if (tab1_progress->value_00 < tab0_progress->value_00) {
        if (page_mode->value_00 != MISSION_CREDITS_TAB_PRIMARY) {
            page_mode->value_00 = MISSION_CREDITS_TAB_PRIMARY;
            top_line->value_00 = MISSION_CREDITS_TOP_LINE_RESET;
            gMissionFloat_0627 = 0.0f;
        }
    } else if (page_mode->value_00 != MISSION_CREDITS_TAB_SECONDARY) {
        page_mode->value_00 = MISSION_CREDITS_TAB_SECONDARY;
        top_line->value_00 = MISSION_CREDITS_TOP_LINE_RESET;
        gMissionFloat_0627 = 0.0f;
    }

    switch (page_mode->value_00) {
    case MISSION_CREDITS_TAB_PRIMARY: {
        s32 delta = tab0_progress->value_00 - MISSION_CREDITS_PROGRESS_MID;
        if (delta >= 0) {
            anchor_x->value_00 =
                ((delta * MISSION_CREDITS_PRIMARY_X_DELTA) / MISSION_CREDITS_PROGRESS_MID) +
                MISSION_CREDITS_PRIMARY_X_BASE;
        } else {
            anchor_x->value_00 = MISSION_CREDITS_PRIMARY_X_BASE;
        }
        break;
    }
    case MISSION_CREDITS_TAB_SECONDARY: {
        s32 delta = tab1_progress->value_00 - MISSION_CREDITS_PROGRESS_MID;
        if (delta >= 0) {
            anchor_x->value_00 =
                ((delta * MISSION_CREDITS_SECONDARY_X_DELTA) / MISSION_CREDITS_PROGRESS_MID) +
                MISSION_CREDITS_SECONDARY_X_BASE;
        } else {
            anchor_x->value_00 = MISSION_CREDITS_SECONDARY_X_BASE;
        }
        break;
    }
    default:
        anchor_x->value_00 = MISSION_CREDITS_SECONDARY_X_BASE;
        break;
    }

    return 0;
}

s32 MissionScript_Update_0051(void *menu_item_raw) {
    MissionMenuItemInstance *menu_item = menu_item_raw;
    void *override_raw = kMissionTable_0628;
    MissionWordSlot *override_percent = override_raw;
    void *top_line_raw = kMissionTable_0621;
    MissionWordSlot *top_line = top_line_raw;
    const void *base_x_raw = kMissionTable_0626;
    const MissionHalfwordSlot *base_x = base_x_raw;

    override_percent->value_00 += MISSION_CREDITS_OVERRIDE_STEP;
    if (override_percent->value_00 > MISSION_CREDITS_PROGRESS_MAX) {
        override_percent->value_00 = MISSION_CREDITS_PROGRESS_MAX;
    }

    if (override_percent->value_00 == MISSION_CREDITS_PROGRESS_MAX) {
        gMissionFloat_0627 -= gActorFloat_0050 * MISSION_CREDITS_SCROLL_SPEED;
    } else {
        Hud_Update_0136(MISSION_CREDITS_HUD_SCALE);
        Hud_Update_0114((s16)MISSION_CREDITS_HUD_SFX_ID);
    }

    if (gMissionFloat_0627 < 0.0f) {
        override_percent->value_00 = 0;
        top_line->value_00 += 1;
        gMissionFloat_0627 += MISSION_CREDITS_LINE_HEIGHT;
        if (top_line->value_00 >= MISSION_CREDITS_TOP_LINE_WRAP) {
            top_line->value_00 = MISSION_CREDITS_TOP_LINE_RESET;
        }
    }

    menu_item->label_ptr_14 = MissionScript_LookupCreditsSlot((u32)top_line->value_00);
    menu_item->flags_08 |= MISSION_MENU_FLAG_400;
    menu_item->pos_x_0c = base_x->value_00;
    menu_item->pos_y_0e = (s16)(s32)(gMissionFloat_0627 + MISSION_CREDITS_ROW0_Y_OFFSET);
    menu_item->opacity_1c =
        (s32)((gMissionFloat_0627 + MISSION_CREDITS_FADE_BIAS) * MISSION_CREDITS_FADE_SCALE);
    return 0;
}

void MissionScript_Get_0052(void *arena_id_raw) {
    s32 *arena_id = arena_id_raw;

    do {
        *arena_id += 1;
    } while ((MissionScript_IsArenaSelectable((u32)*arena_id) == 0) &&
             (*arena_id < MISSION_ARENA_MAX_INDEX));

    if (MissionScript_IsArenaSelectable((u32)*arena_id) == 0) {
        *arena_id = 0;
    }
}

void MissionScript_Update_0053(void *arena_id_raw) {
    s32 *arena_id = arena_id_raw;

    do {
        *arena_id -= 1;
    } while ((MissionScript_IsArenaSelectable((u32)*arena_id) == 0) && (*arena_id > 0));

    if (MissionScript_IsArenaSelectable((u32)*arena_id) == 0) {
        *arena_id = MISSION_ARENA_MAX_INDEX;
        if (MissionScript_IsArenaSelectable((u32)*arena_id) == 0) {
            MissionScript_Update_0053(arena_id);
        }
    }
}

s32 MissionScript_Dispatch_0054(s32 menu_item_addr) {
    MissionMenuItemInstance *menu_item =
        (MissionMenuItemInstance *)(uintptr_t)(u32)menu_item_addr;
    const void *prefix_raw = kMissionTable_0027;
    const MissionArenaPrefixTable *prefix_table = prefix_raw;
    void *label_buf_raw = &gMissionState_0738;
    MissionOptionTextBuffer *label_buf = label_buf_raw;
    const void *arena_slot_raw;
    const MissionStringSlot *arena_slot;
    s32 arena_id = (s32)(u8)gMissionState_0701;

    if (MissionScript_IsArenaSelectable((u32)arena_id) == 0) {
        MissionScript_Get_0052(&arena_id);
        gMissionState_0701 = (s8)arena_id;
    }

    switch (arena_id) {
    case 0:
        arena_slot_raw = kMissionTable_0028;
        break;
    case 1:
        arena_slot_raw = kMissionTable_0029;
        break;
    case 2:
        arena_slot_raw = kMissionTable_0030;
        break;
    case 3:
        arena_slot_raw = kMissionTable_0031;
        break;
    case 4:
        arena_slot_raw = kMissionTable_0032;
        break;
    case 5:
        arena_slot_raw = kMissionTable_0033;
        break;
    case 6:
        arena_slot_raw = kMissionTable_0034;
        break;
    default:
        arena_slot_raw = kMissionTable_0028;
        gMissionState_0701 = 0;
        break;
    }

    arena_slot = arena_slot_raw;
    sprintf(label_buf->text, "%s : %s", prefix_table->arena_prefix_2c, arena_slot->text_00);
    menu_item->label_ptr_14 = &gMissionState_0565;
    return 0;
}

s32 MissionScript_Update_0055(void) {
    void *session_raw = gWorldState_0093;
    MissionWorldSessionState *session = session_raw;
    void *match_raw = gWorldState_0099;
    MissionMatchState *match_state = match_raw;
    void *controller_slots_raw = &gActorState_0074;
    MissionControllerSlot *controller_slots = controller_slots_raw;
    s32 level_id = 0;
    u8 arena_index = session->arena_index_22;
    s32 team_mode = 0;
    f32 time_ticks;
    s32 slot_index;
    s32 port_index;

    if (((session->flags_24 & MISSION_TEAM_FLAG_BIT0) != 0U) ||
        (session->game_type_23 == MISSION_GAME_TYPE_CTF)) {
        team_mode = 1;
    }

    if (arena_index != MISSION_ARENA_RANDOM) {
        if (MissionScript_IsArenaSelectable((u32)arena_index) == 0) {
            return 0;
        }
    }

    gActorState_0089 = 0;
    gMissionState_0713 = team_mode;
    gMissionState_0711 = 0;
    gMissionState_0715 = 0;
    gMissionState_0716 = 0;
    gMissionState_0714 = 0;
    gMissionState_0712 = 0;
    gRenderState_0114 = 0;
    gRenderState_0115 = 0;
    match_state->team_a_event_40 = 1;
    match_state->team_b_event_3c = 1;
    gActorState_0088 = (s32)session->frag_limit_21;

    time_ticks = (f32)((f64)(f32)(s32)session->time_limit_20 * MISSION_MATCH_TICKS_PER_MINUTE);
    gActorFloat_0087 = time_ticks;
    if ((f64)time_ticks == 0.0) {
        match_state->time_remaining_14 = MISSION_MATCH_TIME_UNLIMITED;
    }

    for (slot_index = (s32)MISSION_PLAYER_PORT_COUNT - 1; slot_index >= 0; slot_index--) {
        session->mp_slots_82[slot_index].character_32 = 0;
    }

    for (port_index = 0; port_index < (s32)MISSION_PLAYER_PORT_COUNT; port_index++) {
        if (CoreCmd_Update_0055(&controller_slots[port_index]) != 0) {
            session->mp_slots_82[port_index].active_2a = 1U;
            session->mp_slots_82[port_index].controller_port_31 = (s8)port_index;
            break;
        }
    }

    if (arena_index != MISSION_ARENA_RANDOM) {
        if ((u32)(arena_index - 1U) >= (u32)MISSION_ARENA_RANDOM_COUNT) {
            arena_index = MISSION_ARENA_RANDOM;
            gMissionState_0701 = 0;
        } else {
            level_id = (s32)arena_index + MISSION_ARENA_LEVEL_BASE;
        }
    }

    if (arena_index == MISSION_ARENA_RANDOM) {
        s32 random_index;

        do {
            random_index = Math_Update_0056() % MISSION_ARENA_RANDOM_COUNT;
        } while (MissionScript_IsArenaSelectable((u32)(random_index + 1)) == 0);
        level_id = random_index + MISSION_ARENA_LEVEL_BASE + 1;
    }

    CameraScript_Update_0034(gWorldState_0081, level_id);
    return 1;
}

void MissionScript_Update_0056(void *menu_ctx_raw) {
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    void *session_raw = gWorldState_0093;
    MissionWorldSessionState *session = session_raw;
    void *primary_slot_raw = gMissionState_0703;
    MissionSessionPlayerSlot *primary_slot = primary_slot_raw;
    void *controller_slots_raw = &gActorState_0074;
    MissionControllerSlot *controller_slots = controller_slots_raw;
    s32 slot_index;
    s32 port_index;

    for (slot_index = (s32)MISSION_PLAYER_PORT_COUNT - 1; slot_index >= 0; slot_index--) {
        session->mp_slots_82[slot_index].active_2a = 0U;
    }

    for (port_index = 0; port_index < (s32)MISSION_PLAYER_PORT_COUNT; port_index++) {
        if (CoreCmd_Update_0055(&controller_slots[port_index]) != 0) {
            primary_slot->active_2a = 1U;
            primary_slot->controller_port_31 = (s8)port_index;
            menu_ctx->ctrl_20 = &controller_slots[port_index];
            break;
        }
    }

    Hud_Update_0131();
}

s32 MissionScript_Get_0057(s32 menu_addr, void *setup_cb_raw, void *confirm_cb_raw) {
    MissionMenuInstance *menu = (MissionMenuInstance *)(uintptr_t)(u32)menu_addr;
    MissionDialogSetupCast setup_cast;
    void *callback_slot_raw = kMissionTable_0615;
    MissionCallbackSlot *callback_slot = callback_slot_raw;

    setup_cast.raw = setup_cb_raw;
    setup_cast.fn(menu->items_0c);

    if (confirm_cb_raw != NULL) {
        callback_slot->callback_00 = confirm_cb_raw;
    } else {
        MissionConfirmCallbackCast default_cb;

        default_cb.fn = MissionScript_Update_0019;
        callback_slot->callback_00 = default_cb.raw;
    }

    /* Note: in MIPS asm this dialog configuration helper has no return value. */
    return 0;
}

void MissionScript_Get_0058(void *items_raw) {
    MissionMenuItemInstance *items = items_raw;

    items[2].label_ptr_14 = kMissionTable_0042;
    items[3].label_ptr_14 = kMissionTable_0071;
    items[4].label_ptr_14 = kMissionTable_0072;
    items[5].label_ptr_14 = kMissionTable_0073;
    items[6].label_ptr_14 = kMissionTable_0074;
    items[7].label_ptr_14 = kMissionTable_0075;
    items[8].label_ptr_14 = kMissionTable_0043;
}

s32 MissionScript_Update_0059(void) {
    CameraScript_Update_0033(gWorldState_0081);
    return 1;
}

void MissionScript_Update_0060(void *menu_ctx_raw, s32 enable_flag) {
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    s32 port_index = (s32)menu_ctx->ctrl_20->port_index_00;

    if (enable_flag != 0) {
        CoreCmd_Get_0074(port_index);
    } else {
        CoreCmd_Step_0075(port_index);
    }
}

void MissionScript_Calc_0061(
    f32 time_limit_minutes,
    s32 frag_limit,
    s32 mode_param,
    s32 team_mode) {
    void *match_raw = gWorldState_0099;
    MissionMatchState *match_state = match_raw;
    f32 time_ticks;

    match_state->mode_flag_44 = mode_param;
    match_state->team_mode_24 = team_mode;
    match_state->frag_limit_18 = frag_limit;
    match_state->completion_gate_1c = 0;
    match_state->team_b_score_2c = 0;
    match_state->team_a_score_30 = 0;
    match_state->secondary_status_28 = 0;
    match_state->completion_latched_20 = 0;
    match_state->team_a_flag_34 = 0;
    match_state->team_b_flag_38 = 0;
    match_state->team_a_event_40 = 1;
    match_state->team_b_event_3c = 1;

    time_ticks = (f32)((f64)time_limit_minutes * MISSION_MATCH_TICKS_PER_MINUTE);
    match_state->time_remaining_14 = time_ticks;
    if ((f64)time_ticks == 0.0) {
        match_state->time_remaining_14 = MISSION_MATCH_TIME_UNLIMITED;
    }
}

void MissionScript_Update_0062(void) {
    void *session_raw = gWorldState_0093;
    MissionWorldSessionState *session = session_raw;
    void *controller_slots_raw = &gActorState_0074;
    MissionControllerSlot *controller_slots = controller_slots_raw;
    s32 slot_index;
    s32 port_index;

    for (slot_index = (s32)MISSION_PLAYER_PORT_COUNT - 1; slot_index >= 0; slot_index--) {
        session->mp_slots_82[slot_index].character_32 = 0;
    }

    for (port_index = 0; port_index < (s32)MISSION_PLAYER_PORT_COUNT; port_index++) {
        if (CoreCmd_Update_0055(&controller_slots[port_index]) != 0) {
            session->mp_slots_82[port_index].active_2a = 1U;
            session->mp_slots_82[port_index].controller_port_31 = (s8)port_index;
            break;
        }
    }
}

s32 MissionScript_Update_0063(s32 out_port_addr) {
    MissionWordSlot *out_port = (MissionWordSlot *)(uintptr_t)(u32)out_port_addr;
    void *controller_slots_raw = &gActorState_0074;
    MissionControllerSlot *controller_slots = controller_slots_raw;
    s32 port_index;

    for (port_index = 0; port_index < (s32)MISSION_PLAYER_PORT_COUNT; port_index++) {
        if (CoreCmd_Update_0055(&controller_slots[port_index]) != 0) {
            out_port->value_00 = port_index;
            return (s32)(uintptr_t)&controller_slots[port_index];
        }
    }

    out_port->value_00 = -1;
    return 0;
}

s32 MissionScript_Get_0064(void) {
    const void *session_raw = gWorldState_0093;
    const MissionWorldSessionState *session = session_raw;
    const void *status_slots_raw = gCoreState_0095;
    const MissionControllerStatusSlot *status_slots = status_slots_raw;
    s32 active_count = 0;
    s32 port_index;

    for (port_index = 0; port_index < (s32)MISSION_PLAYER_PORT_COUNT; port_index++) {
        if ((status_slots[port_index].connected_flags_00 & MISSION_CTRL_CONNECTED_BIT) != 0U) {
            active_count += 1;
            if (session->mp_slots_82[port_index].active_2a == 0U) {
                return 0;
            }
        }
    }

    return active_count;
}
