/*
 * Character selection validation/commit callbacks, credits screen setup and
 * scaling, header/icon selection, text render override, and scrolling line rows.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/char_select_credits_setup.h"

static s32 MissionScript_IsCharacterSelectable(s32 character_id) {
    s32 unlock_flags = gMissionState_0695;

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
    if (gWorldState_0096 == MISSION_WORLD_MODE_UNLOCKED) {
        return 1;
    }
    return character_id < MISSION_CHARACTER_BASE_LIMIT;
}

static s32 MissionScript_BindCreditsHeaderItem(
    void *menu_item_raw,
    void *primary_label,
    void *alt_label) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *base_x_raw = kMissionTable_0626;
    const MissionHalfwordSlot *base_x = base_x_raw;
    const void *mode_raw = kMissionTable_0622;
    const MissionWordSlot *page_mode = mode_raw;

    menu_item->pos_x_0c = base_x->value;
    if (page_mode->value == MISSION_CREDITS_MODE_ALT) {
        menu_item->pos_x_0c = (u16)(base_x->value + MISSION_CREDITS_HEADER_X_OFFSET);
        menu_item->label_ptr_14 = alt_label;
    } else {
        menu_item->label_ptr_14 = primary_label;
    }
    return 0;
}

static s32 MissionScript_BindCreditsLine(
    void *menu_item_raw,
    s32 line_offset,
    f32 y_offset) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *top_line_raw = kMissionTable_0621;
    const MissionWordSlot *top_line = top_line_raw;
    const void *mode_raw = kMissionTable_0622;
    const MissionWordSlot *page_mode = mode_raw;
    const void *base_x_raw = kMissionTable_0626;
    const MissionHalfwordSlot *base_x = base_x_raw;
    u32 line_index = (u32)(top_line->value + line_offset);
    void *label_entry;

    if (line_index < MISSION_CREDITS_LINE_COUNT) {
        if (page_mode->value == MISSION_CREDITS_MODE_PRIMARY) {
            const void *primary_table_raw = kMissionTable_0619;
            const MissionCreditsLineTable *primary_table = primary_table_raw;

            label_entry = primary_table->entries[line_index];
        } else {
            const void *alt_table_raw = kMissionTable_0620;
            const MissionCreditsLineTable *alt_table = alt_table_raw;

            label_entry = alt_table->entries[line_index];
        }
    } else {
        label_entry = kActorTable_0003;
    }

    menu_item->opacity_1c = MISSION_MENU_ALPHA_OPAQUE;
    menu_item->label_ptr_14 = label_entry;
    menu_item->flags_08 &= ~MISSION_MENU_FLAG_400;
    menu_item->pos_x_0c = base_x->value;
    menu_item->pos_y_0e = (s16)(s32)(gMissionFloat_0627 + y_offset);
    return 0;
}

s32 MissionScript_Get_0081(void) {
    const void *match_raw = gWorldState_0099;
    const MissionMatchState *match_state = match_raw;

    if ((match_state->secondary_status_28 != 0) ||
        (match_state->completion_gate_1c != 0) ||
        (match_state->completion_latched_20 != 0)) {
        return 1;
    }
    return 0;
}

s32 MissionScript_Update_0082(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionPlayerActor *player = menu_ctx->player_1c;
    MissionPlayerProfile *profile = player->profile_570;
    s32 selected_id = (s32)profile->character_32;

    menu_item->opacity_1c = MISSION_MENU_ALPHA_100;
    if (MissionScript_IsCharacterSelectable(selected_id) == 0) {
        MissionScript_Update_0047(&selected_id);
        LevelLoad_Update_0058(player, selected_id);
        MissionScript_Update_0014(
            (s32)(uintptr_t)menu_item_raw,
            MISSION_CHAR_MODEL_SLOT,
            selected_id);
        profile->character_32 = (s8)selected_id;
    }
    return 0;
}

f32 MissionScript_Calc_0083(void) {
    void *top_line_raw = kMissionTable_0621;
    MissionWordSlot *top_line = top_line_raw;
    void *offset_a_raw = kMissionTable_0617;
    MissionFloatSlot *offset_a = offset_a_raw;
    void *offset_b_raw = kMissionTable_0618;
    MissionFloatSlot *offset_b = offset_b_raw;

    top_line->value = MISSION_CREDITS_INIT_TOP_LINE;
    offset_a->value = MISSION_CREDITS_INIT_OFFSET;
    offset_b->value = MISSION_CREDITS_INIT_OFFSET;
    return MISSION_CREDITS_INIT_OFFSET;
}

void MissionScript_Update_0084(
    s32 menu_item_addr,
    s32 menu_ctx_addr,
    s32 menu_stack_addr) {
    MissionTextContext *menu_ctx = (MissionTextContext *)(uintptr_t)(u32)menu_ctx_addr;

    MissionText_Get_0042(menu_ctx, 1);

    /*
     * Note: in MIPS asm, all three arguments ($a0, $a1, $a2) are forwarded to
     * MissionScript_Update_0019, which consumes $a2 (menu_stack_addr);
     * game_api.h declares MissionScript_Update_0019 as a 1-arg function.
     */
    (void)menu_item_addr;
    MissionScript_Update_0019(menu_stack_addr);
}

s32 MissionScript_Update_0085(
    void *menu_item_raw,
    void *menu_ctx_raw,
    s32 menu_stack_addr) {
    const MissionMenuItem *menu_item = menu_item_raw;
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    void *render_state_raw = gRenderState_0108;
    MissionRenderStateBlock *render_state = render_state_raw;
    const SwarmEntitySlot *entity_slot = render_state_raw;
    s8 port_index = menu_ctx->ctrl_20->port_index_00;
    MissionPlayerActor *player = SwarmEntitySlot_GetFirstEntity(entity_slot);
    const MissionCharacterOptionDesc *option_desc = menu_item->label_ptr_14;

    player->profile_570->character_32 = (s8)option_desc->character_id_0b;
    MissionText_Update_0127((s32)port_index);

    if (MissionText_Get_0129((s32)port_index) == 0) {
        s32 dialog_handle = MissionScript_Update_0026(
            &render_state->menu_stack_5cc,
            menu_ctx_raw,
            &gActorState_0004);
        void *cb_get = MissionScript_Get_0058;
        void *cb_update = MissionScript_Update_0059;

        MissionScript_Get_0057(dialog_handle, cb_get, cb_update);
        return 1;
    }

    /*
     * Note: in MIPS asm, the call to MissionScript_Update_0059 places
     * (menu_item, menu_ctx, menu_stack_addr) in ($a0..$a2), which the callee
     * ignores; game_api.h declares MissionScript_Update_0059 as (void).
     */
    (void)menu_stack_addr;
    return MissionScript_Update_0059();
}

void MissionScript_Update_0086(void *draw_style_raw) {
    /*
     * Note: in MIPS asm, this draw callback receives (item, draw_style, arg2,
     * arg3) in ($a0..$a3), updates draw_style ($a1), and forwards ($a0..$a3)
     * to SwarmAi_Update_0114; game_api.h declares MissionScript_Update_0086
     * with a 1-arg signature carrying draw_style.
     */
    MissionDrawStyle *draw_style = draw_style_raw;
    const void *width_raw = kAnimTable_0016;
    const MissionWordSlot *screen_width = width_raw;
    const void *height_raw = kAnimTable_0017;
    const MissionWordSlot *screen_height = height_raw;

    draw_style->scale_x_0c = (f32)screen_width->value * MISSION_CREDITS_SCALE_X_FACTOR;
    draw_style->scale_y_10 = (f32)screen_height->value * MISSION_CREDITS_SCALE_Y_FACTOR;
    SwarmAi_Update_0114(NULL, draw_style_raw, NULL, NULL);
}

s32 MissionScript_Get_0087(void *icon_item_raw) {
    MissionMenuIconItem *icon_item = icon_item_raw;
    const void *base_x_raw = kMissionTable_0626;
    const MissionHalfwordSlot *base_x = base_x_raw;
    const void *mode_raw = kMissionTable_0622;
    const MissionWordSlot *page_mode = mode_raw;

    icon_item->pos_x_0c = base_x->value;
    if (page_mode->value == MISSION_CREDITS_MODE_PRIMARY) {
        icon_item->pos_x_0c = (u16)(base_x->value + MISSION_CREDITS_ICON_X_OFFSET);
    }

    if (page_mode->value == MISSION_CREDITS_MODE_ALT) {
        icon_item->icon_id_14 = MISSION_CREDITS_ICON_ALT_ID;
    } else {
        icon_item->icon_id_14 = MISSION_CREDITS_ICON_PRIMARY_ID;
    }
    return 0;
}

s32 MissionScript_Get_0088(void *menu_item_raw) {
    return MissionScript_BindCreditsHeaderItem(
        menu_item_raw,
        kMissionTable_0159,
        kMissionTable_0163);
}

s32 MissionScript_Get_0089(void *menu_item_raw) {
    return MissionScript_BindCreditsHeaderItem(
        menu_item_raw,
        kMissionTable_0160,
        kMissionTable_0164);
}

s32 MissionScript_Get_0090(void *menu_item_raw) {
    return MissionScript_BindCreditsHeaderItem(
        menu_item_raw,
        kMissionTable_0161,
        kMissionTable_0165);
}

s32 MissionScript_Get_0091(void *menu_item_raw) {
    return MissionScript_BindCreditsHeaderItem(
        menu_item_raw,
        kMissionTable_0162,
        kMissionTable_0166);
}

s32 MissionScript_Update_0092(void) {
    /*
     * Note: the two instructions immediately preceding the split label load
     * the text render percent from kMissionTable_0628 into $v0, and the call
     * to MissionScript_Update_0010 forwards incoming ($a0..$a3); game_api.h
     * declares MissionScript_Update_0092 as s32 (void) and
     * MissionScript_Update_0010 as a 4-arg function.
     */
    const void *override_raw = kMissionTable_0628;
    const MissionWordSlot *override_percent = override_raw;
    void *percent_raw = kAiTable_0007;
    MissionWordSlot *text_percent = percent_raw;

    text_percent->value = override_percent->value;
    MissionScript_Update_0010(NULL, NULL, 0, NULL);
    text_percent->value = MISSION_TEXT_FULL_PERCENT;
    return MISSION_TEXT_FULL_PERCENT;
}

s32 MissionScript_Calc_0093(void *menu_item_raw) {
    return MissionScript_BindCreditsLine(
        menu_item_raw,
        1,
        MISSION_CREDITS_ROW1_Y_OFFSET);
}

s32 MissionScript_Calc_0094(void *menu_item_raw) {
    return MissionScript_BindCreditsLine(
        menu_item_raw,
        2,
        MISSION_CREDITS_ROW2_Y_OFFSET);
}

s32 MissionScript_Calc_0095(void *menu_item_raw) {
    return MissionScript_BindCreditsLine(
        menu_item_raw,
        3,
        MISSION_CREDITS_ROW3_Y_OFFSET);
}

s32 MissionScript_Calc_0096(void *menu_item_raw) {
    return MissionScript_BindCreditsLine(
        menu_item_raw,
        4,
        MISSION_CREDITS_ROW4_Y_OFFSET);
}
