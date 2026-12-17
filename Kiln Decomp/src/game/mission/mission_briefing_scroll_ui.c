/*
 * Mission briefing screen lifecycle, scrolling text row binding, header label
 * selection, text render percent override, and briefing state save callbacks.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mission_briefing_scroll_ui.h"

static MissionLocalizedString *MissionText_ResolveBriefingLine(
    const MissionBriefingState *state,
    s32 line_offset) {
    const MissionBriefingDesc *desc = state->desc_2c;
    s32 line_index = state->top_line_08 + line_offset;
    void *empty_raw = kActorTable_0003;
    MissionLocalizedString *empty_entry = empty_raw;

    if ((line_index >= 0) &&
        (line_index < (s32)desc->line_counts_40[state->section_index_20])) {
        return desc->line_tables_2c[state->section_index_20][line_index];
    }
    return empty_entry;
}

static s32 MissionText_BindBriefingRow(
    void *item_raw,
    void *screen_raw,
    s32 line_offset) {
    MissionBriefingTextItem *item = item_raw;
    const MissionBriefingScreen *screen = screen_raw;
    const MissionBriefingState *state = screen->state_24;
    s32 base_y = MISSION_BRIEFING_LINE_BASE_Y +
                 ((line_offset - 1) * MISSION_BRIEFING_LINE_STEP_Y);

    item->label_ptr_14 = MissionText_ResolveBriefingLine(state, line_offset);
    item->pos_y_0e = (s16)((s32)state->scroll_y_10 + base_y);
    return 0;
}

void MissionText_Update_0081(void *screen_raw) {
    MissionBriefingScreen *screen = screen_raw;
    MissionBriefingState *state = screen->state_24;
    void *ai_flag_raw = gAiState_0053;
    MissionBriefingWordSlot *ai_flag = ai_flag_raw;
    s32 source_id;
    s32 slot_idx;

    state->fx_handle_1c = ActorFx_Dispatch_0109(state->primary_id_18);
    if (state->desc_2c->use_primary_id_4c != 0) {
        source_id = state->primary_id_18;
    } else {
        source_id = state->secondary_id_14;
    }

    state->section_index_20 = (source_id / MISSION_BRIEFING_ID_STRIDE) - 1;
    state->top_line_08 = MISSION_BRIEFING_INIT_TOP_LINE;
    state->text_percent_0c = MISSION_BRIEFING_FULL_PERCENT;
    state->scroll_y_10 = 0.0f;
    ai_flag->value = 1;

    /*
     * Clear the 4-byte slot array rooted at kAiTable_0014 (in MIPS asm, this
     * reverse loop begins at &kAiTable_0014[3], aliased by kMissionTable_0611).
     */
    for (slot_idx = MISSION_BRIEFING_FLAG_SLOT_COUNT - 1; slot_idx >= 0; slot_idx--) {
        kAiTable_0014[slot_idx] = 0U;
    }
}

s32 MissionText_Update_0082(void *screen_raw, s32 target_ctx) {
    /*
     * Note: in MIPS asm, this callback receives (menu_item, screen, target_ctx)
     * in ($a0, $a1, $a2) and ignores $a0; game_api.h declares a 2-arg signature
     * carrying (screen, target_ctx).
     */
    MissionBriefingScreen *screen = screen_raw;
    MissionBriefingState *state = screen->state_24;
    void *next_desc = NULL;
    s32 widget_idx;

    for (widget_idx = 0; widget_idx < screen->widget_count_10; widget_idx++) {
        MissionBriefingWidget *widget = &screen->widgets_0c[widget_idx];

        if (widget->widget_id_14 == MISSION_BRIEFING_TARGET_WIDGET_ID) {
            widget->flags_08 |= MISSION_BRIEFING_WIDGET_FLAG_20;
        }
    }

    switch (state->desc_2c->next_screen_mode_50) {
        case MISSION_BRIEFING_MODE_0:
            next_desc = kMissionTable_0680;
            break;
        case MISSION_BRIEFING_MODE_1:
            next_desc = kMissionTable_0682;
            break;
        default:
            next_desc = NULL;
            break;
    }

    if (next_desc != NULL) {
        MissionText_Update_0037(
            target_ctx,
            (s32)(uintptr_t)next_desc,
            (s32)(uintptr_t)screen->player_ctx_1c,
            (s32)(uintptr_t)screen->ctrl_ctx_20,
            state->primary_id_18,
            state->secondary_id_14);
    } else {
        MissionText_Update_0038(
            target_ctx,
            (s32)(uintptr_t)&gMissionState_0606,
            (s32)(uintptr_t)screen->player_ctx_1c,
            (s32)(uintptr_t)screen->ctrl_ctx_20,
            state->primary_id_18,
            state->secondary_id_14);
    }

    return 1;
}

s32 MissionText_Calc_0083(void *item_raw, void *screen_raw) {
    return MissionText_BindBriefingRow(item_raw, screen_raw, 1);
}

s32 MissionText_Calc_0084(void *item_raw, void *screen_raw) {
    return MissionText_BindBriefingRow(item_raw, screen_raw, 2);
}

s32 MissionText_Calc_0085(void *item_raw, void *screen_raw) {
    return MissionText_BindBriefingRow(item_raw, screen_raw, 3);
}

s32 MissionText_Calc_0086(void *item_raw, void *screen_raw) {
    return MissionText_BindBriefingRow(item_raw, screen_raw, 4);
}

s32 MissionText_Calc_0087(void *item_raw, void *screen_raw) {
    return MissionText_BindBriefingRow(item_raw, screen_raw, 5);
}

s32 MissionText_Calc_0088(void *item_raw, void *screen_raw) {
    return MissionText_BindBriefingRow(item_raw, screen_raw, 6);
}

s32 MissionText_Calc_0089(void *item_raw, void *screen_raw) {
    MissionBriefingTextItem *item = item_raw;
    MissionBriefingScreen *screen = screen_raw;
    MissionBriefingState *state = screen->state_24;
    const MissionBriefingDesc *desc = state->desc_2c;
    MissionLocalizedString *line_entry = MissionText_ResolveBriefingLine(state, 7);
    s32 base_y = MISSION_BRIEFING_LINE_BASE_Y + (6 * MISSION_BRIEFING_LINE_STEP_Y);

    if ((s32)desc->line_counts_40[state->section_index_20] < state->top_line_08) {
        state->text_percent_0c = MISSION_BRIEFING_FULL_PERCENT;
    } else {
        u8 first_char = line_entry->text[0];

        if ((first_char == 0U) || (first_char == (u8)' ')) {
            state->text_percent_0c = MISSION_BRIEFING_FULL_PERCENT;
        }
    }

    item->label_ptr_14 = line_entry;
    item->pos_y_0e = (s16)((s32)state->scroll_y_10 + base_y);
    return 0;
}

s32 MissionText_Get_0090(void *item_raw, void *screen_raw) {
    MissionBriefingTextItem *item = item_raw;
    const MissionBriefingScreen *screen = screen_raw;
    const MissionBriefingState *state = screen->state_24;

    item->label_ptr_14 = state->desc_2c->title_labels_00[state->section_index_20];
    return 0;
}

s32 MissionText_Get_0091(void *item_raw, void *screen_raw) {
    MissionBriefingTextItem *item = item_raw;
    const MissionBriefingScreen *screen = screen_raw;
    const MissionBriefingState *state = screen->state_24;

    item->label_ptr_14 = state->desc_2c->subtitle_labels_14[state->section_index_20];
    return 0;
}

s32 MissionText_Get_0092(void *item_raw, void *screen_raw) {
    MissionBriefingTextItem *item = item_raw;
    const MissionBriefingScreen *screen = screen_raw;

    item->label_ptr_14 = screen->state_24->desc_2c->header_label_28;
    return 0;
}

void MissionText_Update_0093(void *screen_raw) {
    /*
     * Note: in MIPS asm, this draw callback receives (item, layout, draw_flags,
     * screen) in ($a0..$a3), reads screen->state_24->text_percent_0c from $a3,
     * and forwards ($a0..$a3) to 4-arg MissionScript_Update_0010; game_api.h
     * declares a 1-arg signature carrying screen.
     */
    const MissionBriefingScreen *screen = screen_raw;
    void *percent_raw = kAiTable_0007;
    MissionBriefingWordSlot *percent_slot = percent_raw;

    percent_slot->value = screen->state_24->text_percent_0c;
    MissionScript_Update_0010(NULL, NULL, 0, screen_raw);
    percent_slot->value = MISSION_BRIEFING_FULL_PERCENT;
}

void MissionText_Update_0094(void *screen_raw) {
    MissionBriefingScreen *screen = screen_raw;
    MissionBriefingState *state = screen->state_24;

    state->fx_handle_1c = ActorFx_Dispatch_0109(state->secondary_id_14);
}

void MissionText_Update_0095(void *screen_raw) {
    const MissionBriefingScreen *screen = screen_raw;

    Boot_Update_0016(0, screen->state_24->alloc_handle_00);
}

s32 MissionText_Update_0096(void *screen_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, screen) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying screen.
     */
    const MissionBriefingScreen *screen = screen_raw;

    if (screen->player_ctx_1c == NULL) {
        return 0;
    }

    {
        void *saved_raw = gMissionState_0784;
        MissionBriefingState *saved_state = saved_raw;

        *saved_state = *screen->state_24;
    }

    return (s32)(uintptr_t)MissionScript_Update_0256(screen_raw, &gMissionState_0603);
}
