/*
 * Cinema track/buffer helpers, cubic/linear interpolation utilities, menu
 * value-editor formatting and editing callbacks, and menu widget layout sizing.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/cinema_track_value_editor.h"

static s32 SwarmPart09_F32ToBits(f32 value) {
    SwarmPart09F32Bits bits;

    bits.as_f32 = value;
    return bits.as_s32;
}

static f32 SwarmMenu_ReadValueAsFloat(const SwarmPart09ValueCell *cell, u32 value_type) {
    switch (value_type) {
    case SWARM_MENU_VALUE_TYPE_F32:
        return cell->as_f32;
    case SWARM_MENU_VALUE_TYPE_S32_ALT:
    case SWARM_MENU_VALUE_TYPE_BOOL:
    case SWARM_MENU_VALUE_TYPE_S32:
        return (f32)cell->as_s32;
    case SWARM_MENU_VALUE_TYPE_S8:
        return (f32)cell->as_s8;
    case SWARM_MENU_VALUE_TYPE_S16:
        return (f32)cell->as_s16;
    case SWARM_MENU_VALUE_TYPE_U8:
        return (f32)cell->as_u8;
    case SWARM_MENU_VALUE_TYPE_U16:
        return (f32)cell->as_u16;
    case SWARM_MENU_VALUE_TYPE_U32:
        return (f32)cell->as_u32;
    default:
        return 0.0f;
    }
}

static void SwarmMenu_WriteValueFromFloat(SwarmPart09ValueCell *cell, u32 value_type, f32 value) {
    switch (value_type) {
    case SWARM_MENU_VALUE_TYPE_F32:
        cell->as_f32 = value;
        break;
    case SWARM_MENU_VALUE_TYPE_S32_ALT:
    case SWARM_MENU_VALUE_TYPE_BOOL:
    case SWARM_MENU_VALUE_TYPE_S32:
        cell->as_s32 = (s32)value;
        break;
    case SWARM_MENU_VALUE_TYPE_S8:
        cell->as_s8 = (s8)(s32)value;
        break;
    case SWARM_MENU_VALUE_TYPE_S16:
        cell->as_s16 = (s16)(s32)value;
        break;
    case SWARM_MENU_VALUE_TYPE_U8:
        cell->as_u8 = (u8)(u32)value;
        break;
    case SWARM_MENU_VALUE_TYPE_U16:
        cell->as_u16 = (u16)(u32)value;
        break;
    case SWARM_MENU_VALUE_TYPE_U32:
        cell->as_u32 = (u32)value;
        break;
    default:
        break;
    }
}

static s32 SwarmMenu_GetFontCellSize(s32 font_id) {
    switch (font_id) {
    case SWARM_MENU_FONT_PROPORTIONAL_24:
        return SWARM_MENU_FONT_CELL_24;
    case SWARM_MENU_FONT_MEDIUM_12:
    case SWARM_MENU_FONT_ALT_12:
        return SWARM_MENU_FONT_CELL_12;
    case SWARM_MENU_FONT_SMALL_8:
    default:
        return SWARM_MENU_FONT_CELL_8;
    }
}

static char *SwarmMenu_GetItemLabelText(CinemaTrackValueEditorMenuItem *item) {
    if (item->item_type_04 == SWARM_MENU_ITEM_TYPE_VALUE) {
        return SwarmAi_Step_0109(item);
    }

    {
        CinemaTrackValueEditorTextData *text_data = item->data_14;

        return text_data->text_00;
    }
}

void SwarmAi_Update_0097(void *payload) {
    if (payload != NULL) {
        CinemaTrackValueEditorTempHeader *header = payload;

        Boot_Update_0016(0, header[-1].alloc_handle);
    }
}

s32 SwarmAi_Update_0098(void *shot_table) {
    SwarmOffsetTable *table = shot_table;
    const CinemaTrackValueEditorCinemaTrack *eye_track = SwarmOffsetTable_GetEntry(table, SWARM_CINEMA_CHANNEL_EYE);
    const CinemaTrackValueEditorCinemaTrack *aux_track = SwarmOffsetTable_GetEntry(table, SWARM_CINEMA_CHANNEL_AUX);
    s32 total_words = (aux_track->keyframe_count * SWARM_CINEMA_KEYFRAME_WORDS) +
                      (eye_track->keyframe_count * SWARM_CINEMA_KEYFRAME_WORDS);

    return (total_words * SWARM_CINEMA_WORD_BYTES) + SWARM_CINEMA_SHOT_BUFFER_BASE_SIZE;
}

s32 SwarmAi_Get_0099(void) {
    const SwarmOffsetTable *dir_table = (const SwarmOffsetTable *)(uintptr_t)(u32)gAiState_0044;

    return (s32)dir_table->count - 1;
}

s32 SwarmAi_Update_0100(void) {
    void *registry_raw = gSceneRegistry;
    const CinemaTrackValueEditorSceneDir *scene_dir = registry_raw;
    u32 entry_size = 0U;
    void *entry_ptr = SwarmOffsetTable_GetEntryWithSize(
        scene_dir->cinema_dir_table_60,
        scene_dir->cinema_base_data_24,
        0,
        &entry_size
    );

    if (entry_ptr != NULL) {
        return Boot_Update_0003(
            0,
            (s32)(uintptr_t)entry_ptr,
            (s32)entry_size,
            SWARM_CINEMA_ALLOC_FLAGS,
            0,
            0,
            "Cinema",
            1
        );
    }

    return 0;
}

f32 SwarmAi_Calc_0101(f32 start_accel, f32 end_accel, f32 interp_t) {
    f32 inv_t = 1.0f - interp_t;

    return (start_accel * ((inv_t * inv_t * inv_t) - inv_t)) +
           (end_accel * ((interp_t * interp_t * interp_t) - interp_t));
}

f32 SwarmAi_Calc_0102(f32 start_val, f32 end_val, f32 interp_t) {
    return (start_val * (1.0f - interp_t)) + (end_val * interp_t);
}

void *SwarmAi_Update_0103(s32 shot_index) {
    void *config_raw = gEngineConfig;
    const CinemaTrackValueEditorCinemaConfig *config = config_raw;
    SwarmOffsetTable *shot_list = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_SHOTS);

    return SwarmOffsetTable_GetEntry(shot_list, shot_index);
}

u32 SwarmAi_Update_0104(s32 shot_index) {
    void *config_raw = gEngineConfig;
    const CinemaTrackValueEditorCinemaConfig *config = config_raw;
    SwarmOffsetTable *shot_list = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_SHOTS);
    SwarmOffsetTable *shot_table = SwarmOffsetTable_GetEntry(shot_list, shot_index);
    const CinemaTrackValueEditorCinemaTrack *aux_track = SwarmOffsetTable_GetEntry(shot_table, SWARM_CINEMA_CHANNEL_AUX);

    return aux_track->hold_eye_at_start;
}

s32 SwarmAi_Update_0105(s32 shot_index) {
    void *config_raw = gEngineConfig;
    const CinemaTrackValueEditorCinemaConfig *config = config_raw;
    SwarmOffsetTable *shot_list = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_SHOTS);
    SwarmOffsetTable *shot_table = SwarmOffsetTable_GetEntry(shot_list, shot_index);
    const CinemaTrackValueEditorCinemaTrack *aux_track = SwarmOffsetTable_GetEntry(shot_table, SWARM_CINEMA_CHANNEL_AUX);

    return aux_track->keyframe_count;
}

void *SwarmAi_Update_0106(s32 shot_index) {
    void *config_raw = gEngineConfig;
    const CinemaTrackValueEditorCinemaConfig *config = config_raw;
    SwarmOffsetTable *shot_list = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_SHOTS);
    SwarmOffsetTable *shot_table = SwarmOffsetTable_GetEntry(shot_list, shot_index);

    return SwarmOffsetTable_GetEntry(shot_table, SWARM_CINEMA_CHANNEL_TARGET);
}

s32 SwarmAi_Update_0107(void) {
    void *config_raw = gEngineConfig;
    const CinemaTrackValueEditorCinemaConfig *config = config_raw;
    void *extra_table = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_EXTRA);

    return (s32)(uintptr_t)extra_table;
}

s32 SwarmAi_Get_0108(void *fx_entry_raw) {
    const CinemaTrackValueEditorCinemaFxEntry *fx_entry = fx_entry_raw;

    switch (fx_entry->event_type_15) {
    case SWARM_CINEMA_FX_TYPE_01:
        return (fx_entry->event_subtype_16 == SWARM_CINEMA_FX_SUBTYPE_01_CHAIN) ? 1 : 0;
    case SWARM_CINEMA_FX_TYPE_09:
        return (fx_entry->event_subtype_16 == SWARM_CINEMA_FX_SUBTYPE_09_CHAIN) ? 1 : 0;
    case SWARM_CINEMA_FX_TYPE_0A:
        return (fx_entry->event_subtype_16 == SWARM_CINEMA_FX_SUBTYPE_0A_CHAIN) ? 1 : 0;
    default:
        return 0;
    }
}

char *SwarmAi_Step_0109(void *item_raw) {
    CinemaTrackValueEditorMenuItem *item = item_raw;
    CinemaTrackValueEditorValueDesc *value_desc = item->data_14;
    void *cell_raw = value_desc->get_value_ptr_18(item);
    const SwarmPart09ValueCell *cell = cell_raw;
    void *out_buf_raw = &gAiState_0063;
    void *val_buf_raw = &gAiState_0064;
    char *out_buf = out_buf_raw;
    char *val_buf = val_buf_raw;
    f32 raw_value = SwarmMenu_ReadValueAsFloat(cell, value_desc->value_type_04);
    f32 scaled_value = raw_value / value_desc->display_divisor_14;
    s32 int_part = (s32)scaled_value;
    f64 scaled_hundreds = (f64)scaled_value * SWARM_MENU_FRAC_SCALE_D;
    f64 int_hundreds = (f64)(f32)(int_part * SWARM_MENU_FRAC_SCALE_INT);
    f32 frac_part = (f32)((scaled_hundreds - int_hundreds) + SWARM_MENU_FRAC_ROUND_EPS_D);

    if (frac_part >= SWARM_MENU_FRAC_SCALE_F) {
        frac_part = 0.0f;
        int_part += 1;
    }

    switch (value_desc->value_type_04) {
    case SWARM_MENU_VALUE_TYPE_F32:
        sprintf(val_buf, "%d.%02d", int_part, (s32)frac_part);
        break;
    case SWARM_MENU_VALUE_TYPE_BOOL:
        sprintf(val_buf, "%s", (int_part != 0) ? "TRUE" : "FALSE");
        break;
    default:
        sprintf(val_buf, "%d", int_part);
        break;
    }

    if (value_desc->label_00 != NULL) {
        sprintf(out_buf, "%s %s", value_desc->label_00, val_buf);
    } else {
        sprintf(out_buf, "%s", val_buf);
    }

    return out_buf;
}

s32 SwarmAi_Dispatch_0110(s32 item_addr) {
    /*
     * In MIPS asm, SwarmAi_Step_0109 is the 4-byte stack prologue falling directly
     * into this body; delegate to SwarmAi_Step_0109 for the shared formatting logic.
     */
    CinemaTrackValueEditorMenuItem *item = (CinemaTrackValueEditorMenuItem *)(uintptr_t)(u32)item_addr;

    return (s32)(uintptr_t)SwarmAi_Step_0109(item);
}

s32 SwarmAi_Dispatch_0111(void *item_raw, void *menu_raw) {
    CinemaTrackValueEditorMenuItem *item = item_raw;
    CinemaTrackValueEditorMenuInstance *menu = menu_raw;
    CinemaTrackValueEditorValueDesc *value_desc = item->data_14;
    void *read_cell_raw = value_desc->get_value_ptr_18(item);
    const SwarmPart09ValueCell *read_cell = read_cell_raw;
    f32 value = SwarmMenu_ReadValueAsFloat(read_cell, value_desc->value_type_04);
    void *write_cell_raw;
    SwarmPart09ValueCell *write_cell;

    if (CoreCmd_Update_0056(menu->ctrl_20) != 0) {
        value -= value_desc->step_10;
        if (value < value_desc->min_val_08) {
            value = value_desc->min_val_08;
        }
    } else if (CoreCmd_Update_0057(menu->ctrl_20) != 0) {
        value += value_desc->step_10;
        if (value > value_desc->max_val_0c) {
            value = value_desc->max_val_0c;
        }
    }

    value_desc = item->data_14;
    write_cell_raw = value_desc->get_value_ptr_18(item);
    write_cell = write_cell_raw;
    SwarmMenu_WriteValueFromFloat(write_cell, value_desc->value_type_04, value);

    return 0;
}

void SwarmAi_Dispatch_0112(void *item_raw, void *metrics_raw) {
    CinemaTrackValueEditorMenuItem *item = item_raw;
    CinemaTrackValueEditorBoxMetrics *metrics = metrics_raw;
    s32 viewport_addr = MissionScript_Stub_0032(item->owner_menu_24->menu_stack_addr_44);
    const CinemaTrackValueEditorViewport *viewport = (const CinemaTrackValueEditorViewport *)(uintptr_t)(u32)viewport_addr;
    void *font_table_raw = kAiTable_0021;
    const CinemaTrackValueEditorFontStyle *font_styles = font_table_raw;
    void *screen_w_raw = kAnimTable_0016;
    const SwarmS32Slot *screen_width = screen_w_raw;
    void *screen_h_raw = kAnimTable_0017;
    const SwarmS32Slot *screen_height = screen_h_raw;
    f32 vp_width = viewport->width_28c;
    f32 vp_height = viewport->height_290;
    f32 pos_x;
    f32 pos_y;

    metrics->scale_x = 1.0f;
    metrics->scale_y = 1.0f;

    switch (item->item_type_04) {
    case SWARM_MENU_ITEM_TYPE_TEXT:
    case SWARM_MENU_ITEM_TYPE_VALUE: {
        const CinemaTrackValueEditorFontStyle *style = &font_styles[item->flags_08 & SWARM_MENU_FONT_STYLE_MASK];
        s32 cell_height;

        if (style->font_id_00 == SWARM_MENU_FONT_PROPORTIONAL_24) {
            char *label_text = SwarmMenu_GetItemLabelText(item);
            s32 font_size_bits = SwarmPart09_F32ToBits(SWARM_MENU_FONT_PROPORTIONAL_SIZE_F);
            f32 measured_w = MissionScript_Update_0017(label_text, font_size_bits, font_size_bits);

            metrics->width = (s32)(measured_w * style->scale_x_04);
        } else {
            const char *label_text = SwarmMenu_GetItemLabelText(item);
            s32 char_count = 0;
            s32 cell_width;

            if (label_text != NULL) {
                while ((label_text[char_count] != '\0') && (label_text[char_count] != '\n')) {
                    char_count++;
                }
            }

            cell_width = SwarmMenu_GetFontCellSize(style->font_id_00);
            metrics->width = (s32)((f32)(char_count * cell_width) * style->scale_x_04);
        }

        cell_height = SwarmMenu_GetFontCellSize(style->font_id_00);
        metrics->width = (s32)(((f32)metrics->width * vp_width) * SWARM_MENU_INV_REF_WIDTH_F);
        metrics->height = (s32)(((f32)cell_height * vp_height) *
                                (style->scale_y_08 * SWARM_MENU_INV_REF_HEIGHT_F));
        break;
    }

    case SWARM_MENU_ITEM_TYPE_SPACER: {
        const CinemaTrackValueEditorFontStyle *style = &font_styles[item->flags_08 & SWARM_MENU_FONT_STYLE_MASK];
        s32 cell_size = SwarmMenu_GetFontCellSize(style->font_id_00);

        metrics->width = cell_size;
        metrics->height = (cell_size * screen_height->value) / SWARM_MENU_REF_HEIGHT;
        break;
    }

    case SWARM_MENU_ITEM_TYPE_SPRITE: {
        void *world_state_raw = gWorldState_0097;
        const SwarmS32Slot *world_mode = world_state_raw;
        f32 scale_x;
        f32 scale_y;

        if (((world_mode->value == SWARM_MENU_WORLD_MODE_FULLSCREEN) &&
             ((item->flags_08 & SWARM_MENU_ITEM_FLAG_WORLD_FULLSCR) != 0U)) ||
            ((gActorFreezeFlag == SWARM_MENU_FREEZE_FLAG_COOP) &&
             ((item->flags_08 & SWARM_MENU_ITEM_FLAG_RAM4M_FULLSCR) != 0U) &&
             (AnimPose_Get_0094() == SWARM_MENU_BASE_RAM_BYTES))) {
            metrics->width = SWARM_MENU_REF_WIDTH;
            metrics->height = SWARM_MENU_REF_HEIGHT;
        } else {
            Ai_Update_0025((s32)(uintptr_t)item->data_14, 0, &metrics->width, &metrics->height);
        }

        if (((item->flags_08 & SWARM_MENU_ITEM_FLAG_STRETCH_X) != 0U) && ((f32)metrics->width != 0.0f)) {
            scale_x = vp_width / (f32)metrics->width;
        } else {
            scale_x = vp_width * SWARM_MENU_INV_REF_WIDTH_F;
        }

        if (((item->flags_08 & SWARM_MENU_ITEM_FLAG_STRETCH_Y) != 0U) && ((f32)metrics->height != 0.0f)) {
            scale_y = vp_height / (f32)metrics->height;
        } else {
            scale_y = vp_height * SWARM_MENU_INV_REF_HEIGHT_F;
        }

        metrics->scale_x = scale_x;
        metrics->scale_y = scale_y;
        break;
    }

    case SWARM_MENU_ITEM_TYPE_SLIDER: {
        CinemaTrackValueEditorBoxMetrics label_metrics = *metrics;
        CinemaTrackValueEditorBoxMetrics track_metrics;
        CinemaTrackValueEditorBoxMetrics knob_metrics;
        CinemaTrackValueEditorMenuItem sub_item = *item;
        f32 label_width;
        f32 bar_width;
        f32 chosen_width;
        f32 label_height;
        s32 cap_half_diff;

        sub_item.item_type_04 = SWARM_MENU_ITEM_TYPE_TEXT;
        SwarmAi_Dispatch_0112(&sub_item, &label_metrics);

        track_metrics = *metrics;
        sub_item = *item;
        sub_item.item_type_04 = SWARM_MENU_ITEM_TYPE_SPRITE;
        sub_item.data_14 = NULL;
        SwarmAi_Dispatch_0112(&sub_item, &track_metrics);

        knob_metrics = *metrics;
        sub_item = *item;
        sub_item.item_type_04 = SWARM_MENU_ITEM_TYPE_SPRITE;
        sub_item.data_14 = NULL;
        SwarmAi_Dispatch_0112(&sub_item, &knob_metrics);

        label_width = (f32)label_metrics.width * label_metrics.scale_x;
        bar_width = (f32)(track_metrics.width + knob_metrics.width);
        chosen_width = (label_width <= bar_width) ? bar_width : label_width;
        metrics->width = (s32)chosen_width;

        label_height = (f32)label_metrics.height * label_metrics.scale_y;
        cap_half_diff = (knob_metrics.height - track_metrics.height) / 2;
        metrics->height = (s32)((label_height + (f32)track_metrics.height) + (f32)cap_half_diff);
        break;
    }

    case SWARM_MENU_ITEM_TYPE_PANEL: {
        const CinemaTrackValueEditorPanelData *panel_data = item->data_14;

        metrics->width = (s32)(((f32)panel_data->width_24 * vp_width) / (f32)screen_width->value);
        metrics->height = (s32)(((f32)panel_data->height_28 * vp_height) / (f32)screen_height->value);
        break;
    }

    case SWARM_MENU_ITEM_TYPE_CUSTOM_BOX: {
        if (item->def_18->on_draw_14 != NULL) {
            metrics->width = 0;
            metrics->height = 0;
        } else {
            const CinemaTrackValueEditorCustomBoxData *box_data = item->data_14;

            metrics->width = (s32)(((f32)box_data->width_08 * vp_width) * SWARM_MENU_INV_REF_WIDTH_F);
            metrics->height = (s32)(((f32)box_data->height_0c * vp_height) * SWARM_MENU_INV_REF_HEIGHT_F);
        }
        break;
    }

    default:
        metrics->width = 1;
        metrics->height = 1;
        break;
    }

    pos_x = ((f32)item->pos_x_0c * vp_width) * SWARM_MENU_INV_REF_WIDTH_F;
    if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_KEEP_X) == 0U) {
        if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_REL_X) != 0U) {
            metrics->bounds.min_x = (s32)((f32)metrics->bounds.max_x + pos_x);
        } else {
            metrics->bounds.min_x = (s32)pos_x;
        }
    }
    metrics->bounds.max_x = (s32)((f32)metrics->bounds.min_x + ((f32)metrics->width * metrics->scale_x));

    pos_y = ((f32)item->pos_y_0e * vp_height) * SWARM_MENU_INV_REF_HEIGHT_F;
    if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_KEEP_Y) == 0U) {
        if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_REL_Y) != 0U) {
            metrics->bounds.min_y = (s32)(pos_y + (f32)metrics->bounds.max_y);
        } else {
            metrics->bounds.min_y = (s32)(pos_y + viewport->origin_y_298);
        }
    }
    metrics->bounds.max_y = (s32)((f32)metrics->bounds.min_y + ((f32)metrics->height * metrics->scale_y));
}
