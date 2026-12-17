/*
 * Mission dialogue save-prompt and debriefing transitions, video resolution/VI
 * mode configuration helpers, scrolling briefing text updates, and stage dispatch.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/briefing_debrief_video_mode.h"

static s32 MissionText_GetTvRowIndex(s32 tv_type) {
    if (tv_type == MISSION_TV_TYPE_PAL) {
        return 1;
    }
    if (tv_type == MISSION_TV_TYPE_MPAL) {
        return 2;
    }
    return 0;
}

static void MissionText_SetTargetWidgetDisabled(MissionDialogueScreen *screen, s32 disable) {
    s32 widget_idx;

    for (widget_idx = 0; widget_idx < screen->widget_count_10; widget_idx++) {
        MissionDialogueWidget *widget = &screen->widgets_0c[widget_idx];

        if (widget->widget_id_14 == MISSION_TARGET_WIDGET_ID) {
            if (disable != 0) {
                widget->flags_08 |= MISSION_WIDGET_FLAG_DISABLED;
            } else {
                widget->flags_08 &= ~MISSION_WIDGET_FLAG_DISABLED;
            }
        }
    }
}

s32 MissionText_Update_0017(s32 menu_item_addr, void *screen_raw, s32 menu_stack_addr) {
    MissionDialogueScreen *screen = screen_raw;
    const MissionPlayerEntity *player = screen->player_ctx_1c;

    if (MissionText_Get_0129(player->profile_id_56c) == 0) {
        s32 dialog_handle = MissionScript_Update_0026(
            gActorState_0083,
            screen_raw,
            &gActorState_0004);
        void *setup_cb = MissionScript_Get_0058;
        void *confirm_cb = MissionText_Update_0032;

        MissionScript_Get_0057(dialog_handle, setup_cb, confirm_cb);
        return 1;
    }

    return MissionText_Update_0032(menu_item_addr, screen_raw, menu_stack_addr);
}

void MissionText_Get_0018(void *items_raw) {
    MissionMenuItem *items = items_raw;

    items[2].label_ptr_14 = kMissionTable_0042;
    items[3].label_ptr_14 = kMissionTable_0104;
    items[4].label_ptr_14 = kMissionTable_0105;
    items[5].label_ptr_14 = kMissionTable_0106;
    items[6].label_ptr_14 = kMissionTable_0107;
    items[7].label_ptr_14 = kMissionTable_0108;
    items[8].label_ptr_14 = kMissionTable_0043;
}

void MissionText_Get_0019(void *items_raw) {
    MissionMenuItem *items = items_raw;

    items[2].label_ptr_14 = &kMissionTable_0113[MISSION_LABEL_STRIDE_OFFSET];
    items[3].label_ptr_14 = kMissionTable_0114;
    items[4].label_ptr_14 = kMissionTable_0115;
    items[5].label_ptr_14 = kMissionTable_0116;
    items[6].label_ptr_14 = kActorTable_0003;
    items[7].label_ptr_14 = kActorTable_0003;
    items[8].label_ptr_14 = kMissionTable_0043;
}

void MissionText_Update_0020(void) {
    void *res_mode_raw = kActorTable_0052;
    MissionWordSlot *res_mode = res_mode_raw;
    const MissionVideoPreset *preset = NULL;

    gMissionState_0694 = 2;
    if (res_mode->value == -1) {
        if (AnimPose_Get_0094() != MISSION_MEM_SIZE_4MB) {
            res_mode->value = 1;
        } else {
            res_mode->value = 0;
        }
    }

    switch (gCoreState_0003) {
        case MISSION_TV_TYPE_NTSC: {
            const void *table_raw = kMissionTable_0667;
            const MissionVideoPreset *ntsc_presets = table_raw;

            preset = &ntsc_presets[res_mode->value];
            break;
        }
        case MISSION_TV_TYPE_PAL: {
            const void *table_raw = kMissionTable_0669;
            const MissionVideoPreset *pal_presets = table_raw;

            preset = &pal_presets[res_mode->value];
            break;
        }
        case MISSION_TV_TYPE_MPAL: {
            const void *table_raw = kMissionTable_0670;
            const MissionVideoPreset *mpal_presets = table_raw;

            preset = &mpal_presets[res_mode->value];
            break;
        }
        default:
            break;
    }

    if (preset != NULL) {
        const void *flags_table_raw = kMissionTable_0671;
        const MissionVideoFlagRow *flags_table = flags_table_raw;
        MissionVideoFlagRow active_flags = flags_table[res_mode->value];
        void *dither_raw = kMissionTable_0665;
        MissionWordSlot *dither_slot = dither_raw;
        void *boot12_raw = kBootTable_0012;
        MissionWordSlot *boot12_slot = boot12_raw;
        void *interlaced_raw = kMissionTable_0610;
        MissionWordSlot *interlaced_slot = interlaced_raw;
        void *boot13_raw = kBootTable_0013;
        MissionWordSlot *boot13_slot = boot13_raw;
        void *boot14_raw = kBootTable_0014;
        MissionWordSlot *boot14_slot = boot14_raw;
        void *fb_width_raw = kAnimTable_0016;
        MissionWordSlot *fb_width = fb_width_raw;
        void *fb_height_raw = kAnimTable_0017;
        MissionWordSlot *fb_height = fb_height_raw;
        s32 dither_feature;

        dither_slot->value = active_flags.dither_filter_00;
        boot12_slot->value = active_flags.rdp_othermode_alt_04;
        interlaced_slot->value = active_flags.interlaced_08;
        boot13_slot->value = active_flags.rdp_geom_preset_a_0c;
        boot14_slot->value = active_flags.rdp_geom_preset_b_10;
        fb_height->value = preset->height_04;
        fb_width->value = preset->width_00;

        MissionText_Update_0027(
            (u32)preset->width_00,
            preset->height_04,
            preset->offset_x_08,
            preset->offset_y_0c,
            preset->margin_x_10,
            preset->margin_y_14);

        dither_feature = (dither_slot->value != 0)
            ? MISSION_VI_DITHER_FILTER_ON
            : MISSION_VI_DITHER_FILTER_OFF;
        __osSdkHelper_065(dither_feature);
        __osSdkHelper_065(MISSION_VI_DIVOT_OFF);
        __osSdkHelper_065(MISSION_VI_GAMMA_OFF);
    }
}

void MissionText_Update_0021(
    s32 width,
    s32 height,
    s32 offset_x,
    s32 offset_y,
    s32 margin_x,
    s32 margin_y) {
    u32 vi_index = (u32)gMissionState_0778;
    s32 is_ntsc = ((vi_index < 4U) || ((u32)(vi_index - 8U) < 4U)) ? 1 : 0;
    s32 is_mpal = (((u32)(vi_index - 0x1CU) < 4U) || ((u32)(vi_index - 0x24U) < 4U)) ? 1 : 0;
    const void *vi_table_raw = kMenuTable_0042;
    const MissionViMode *vi_table = vi_table_raw;
    void *vi_mode_raw = gMissionState_0779;
    MissionViMode *vi_mode = vi_mode_raw;
    s32 half_width = width / 2;
    s32 half_height = height / 2;
    s32 half_margin_y = margin_y / 2;
    s32 double_margin_y = margin_y * 2;
    u32 orig_hstart;
    s32 orig_h_begin;
    s16 orig_h_end;
    s32 h_center;
    s32 new_h_begin;
    s32 new_h_end;
    u32 h_start_packed;
    s32 packed_h_begin;
    s32 packed_h_end;
    s32 x_scale;
    u32 orig_v0;
    s16 orig_v0_begin;
    s16 orig_v0_end;
    s16 v0_center;
    s16 v0_begin;
    s16 v0_end_raw;
    s16 v0_end;
    u32 orig_v1;
    s16 orig_v1_begin;
    s16 orig_v1_end;
    s16 v1_center;
    s16 v1_begin;
    s16 v1_end;
    s32 y_scale_low;
    u32 y_scale_reg;
    u32 v_start_0;
    u32 v_start_1;

    memcpy(vi_mode, &vi_table[(s16)gMissionState_0778], sizeof(MissionViMode));

    orig_hstart = vi_mode->com_regs.h_start_18;
    orig_h_end = (s16)(orig_hstart & 0xFFFFU);
    orig_h_begin = (s32)(s16)(orig_hstart >> 16);
    h_center = ((((s32)orig_h_end - orig_h_begin) / 2) + orig_h_begin) - offset_x;
    new_h_begin = (h_center - half_width) + (margin_x / 2);
    new_h_end = (h_center + half_width) - (margin_x * 2);
    h_start_packed = ((u32)new_h_begin << 16) | ((u32)new_h_end & 0xFFFFU);

    orig_v0 = vi_mode->fld_regs[0].v_start_08;
    orig_v0_begin = (s16)(orig_v0 >> 16);
    orig_v0_end = (s16)(orig_v0 & 0xFFFFU);
    v0_center = (s16)((u16)orig_v0_begin + (((s32)orig_v0_end - (s32)orig_v0_begin) / 2));
    v0_center = (s16)(v0_center - offset_y);
    v0_begin = (s16)((v0_center - half_height) + half_margin_y);
    v0_end_raw = (s16)((v0_center + half_height) - double_margin_y);
    y_scale_low = (height << 11) / ((s32)v0_end_raw - (s32)v0_begin);
    y_scale_reg = (vi_mode->fld_regs[0].y_scale_04 & 0xFFFF0000U)
        | ((u32)y_scale_low & 0xFFFFU);
    v0_end = (s16)(v0_end_raw - 3);

    orig_v1 = vi_mode->fld_regs[1].v_start_08;
    orig_v1_begin = (s16)(orig_v1 >> 16);
    orig_v1_end = (s16)(orig_v1 & 0xFFFFU);
    v1_center = (s16)((u16)orig_v1_begin + (((s32)orig_v1_end - (s32)orig_v1_begin) / 2));
    v1_center = (s16)(v1_center - offset_y);
    v1_begin = (s16)((v1_center - half_height) + half_margin_y);
    v1_end = (s16)(((v1_center + half_height) - double_margin_y) - 3);

    packed_h_end = (s32)(s16)(h_start_packed & 0xFFFFU);
    packed_h_begin = (s32)(s16)(h_start_packed >> 16);
    x_scale = (width << 10) / (packed_h_end - packed_h_begin);

    if ((is_ntsc != 0) || (is_mpal != 0)) {
        if (orig_v0_end < v0_end) {
            v0_end = orig_v0_end;
        }
        if (orig_v1_end < v1_end) {
            v1_end = orig_v1_end;
        }
        if ((s32)orig_h_end < packed_h_end) {
            h_start_packed = (h_start_packed & 0xFFFF0000U) | (orig_hstart & 0xFFFFU);
        }
    }

    v_start_0 = ((u32)(u16)v0_begin << 16) | (u32)(u16)v0_end;
    v_start_1 = ((u32)(u16)v1_begin << 16) | (u32)(u16)v1_end;

    vi_mode->fld_regs[0].y_scale_04 = y_scale_reg;
    vi_mode->fld_regs[1].y_scale_04 = y_scale_reg;
    vi_mode->fld_regs[0].origin_00 = 0U;
    vi_mode->fld_regs[1].origin_00 = (u32)(width * 2);
    vi_mode->com_regs.width_04 = (u32)width;
    vi_mode->com_regs.x_scale_1c = (u32)x_scale;
    vi_mode->com_regs.h_start_18 = h_start_packed;
    vi_mode->fld_regs[0].v_start_08 = v_start_0;
    vi_mode->fld_regs[1].v_start_08 = v_start_1;

    __osSdkHelper_064(vi_mode, (s32)v_start_0, (s32)v_start_1, x_scale);
}

void MissionText_Update_0022(void) {
    s32 tv_row = MissionText_GetTvRowIndex(gCoreState_0003);
    void *res_mode_raw = kActorTable_0052;
    MissionWordSlot *res_mode = res_mode_raw;
    const void *prev_mode_raw = kMissionTable_0664;
    const MissionWordSlot *prev_mode = prev_mode_raw;
    const void *counts_raw = kMissionTable_0666;
    const MissionVideoModeCounts *mode_counts = counts_raw;
    const void *presets_raw = kMissionTable_0667;
    const MissionVideoPresetRow *preset_rows = presets_raw;
    void *fb_width_raw = kAnimTable_0016;
    MissionWordSlot *fb_width = fb_width_raw;
    void *fb_height_raw = kAnimTable_0017;
    MissionWordSlot *fb_height = fb_height_raw;
    const MissionVideoPreset *initial_preset = &preset_rows[tv_row].modes[res_mode->value];
    const MissionVideoPreset *new_preset;
    const MissionVideoPreset *prev_preset;
    s32 max_pixels = (AnimPose_Get_0094() != MISSION_MEM_SIZE_4MB)
        ? MISSION_PIXEL_BUDGET_8MB
        : MISSION_PIXEL_BUDGET_4MB;
    s32 max_width;
    s32 max_height;

    res_mode->value = (res_mode->value + 1) % mode_counts->count[tv_row];
    while ((initial_preset->width_00 * initial_preset->height_04) > max_pixels) {
        res_mode->value = (res_mode->value + 1) % mode_counts->count[tv_row];
    }

    new_preset = &preset_rows[tv_row].modes[res_mode->value];
    prev_preset = &preset_rows[tv_row].modes[prev_mode->value];

    max_width = new_preset->width_00;
    if (max_width < prev_preset->width_00) {
        max_width = prev_preset->width_00;
    }
    fb_width->value = max_width;

    max_height = new_preset->height_04;
    if (max_height < prev_preset->height_04) {
        max_height = prev_preset->height_04;
    }
    fb_height->value = max_height;
}

void MissionText_Update_0023(s32 mode_index) {
    void *res_mode_raw = kActorTable_0052;
    MissionWordSlot *res_mode = res_mode_raw;

    if (res_mode->value != mode_index) {
        res_mode->value = mode_index;
        MissionText_Update_0020();
    }
}

void MissionText_Get_0024(void) {
    void *delay_raw = kCoreTable_0032;
    MissionWordSlot *delay_timer = delay_raw;

    if (delay_timer->value == 0) {
        delay_timer->value = MISSION_VI_MODE_DELAY_INITIAL;
    }
}

void MissionText_Update_0025(void) {
    void *res_mode_raw = kActorTable_0052;
    MissionWordSlot *res_mode = res_mode_raw;
    void *applied_mode_raw = kMissionTable_0664;
    MissionWordSlot *applied_mode = applied_mode_raw;
    const void *delay_raw = kCoreTable_0032;
    const MissionWordSlot *delay_timer = delay_raw;

    if (res_mode->value == -1) {
        if (AnimPose_Get_0094() != MISSION_MEM_SIZE_4MB) {
            res_mode->value = 1;
        } else {
            res_mode->value = 0;
        }
    }

    if ((delay_timer->value < MISSION_VI_MODE_APPLY_THRESHOLD)
        && (applied_mode->value != res_mode->value)) {
        MissionText_Update_0020();
        applied_mode->value = res_mode->value;
    }
}

s32 MissionText_Get_0026(void) {
    const void *res_mode_raw = kActorTable_0052;
    const MissionWordSlot *res_mode = res_mode_raw;

    switch (res_mode->value) {
        case 1:
            return (s32)(uintptr_t)kMissionTable_0023;
        case 2:
            return (s32)(uintptr_t)kMissionTable_0024;
        case 3:
            return (s32)(uintptr_t)kMissionTable_0025;
        default:
            return (s32)(uintptr_t)kMissionTable_0022;
    }
}

void MissionText_Update_0027(
    u32 width,
    s32 height,
    s32 offset_x,
    s32 offset_y,
    s32 margin_x,
    s32 margin_y) {
    s32 tv_row = MissionText_GetTvRowIndex(gCoreState_0003);
    s32 is_low_res = (width < MISSION_LOW_RES_MAX_WIDTH) ? 1 : 0;
    s32 mode_flags = 0;
    const void *interlaced_raw = kMissionTable_0610;
    const MissionWordSlot *interlaced_slot = interlaced_raw;
    const void *vi_index_raw = kMissionTable_0676;
    const MissionViModeIndexRow *vi_index_rows = vi_index_raw;
    const void *fb_width_raw = kAnimTable_0016;
    const MissionWordSlot *fb_width = fb_width_raw;
    const void *fb_height_raw = kAnimTable_0017;
    const MissionWordSlot *fb_height = fb_height_raw;
    void *primary_vp_raw = gAiState_0051;
    MissionViewportNode *primary_vp = primary_vp_raw;
    MissionViewportNode *vp_node;
    f32 width_f;
    f32 height_f;

    if (is_low_res == 0) {
        mode_flags |= 4;
    }
    if (interlaced_slot->value != 0) {
        mode_flags |= 2;
    }
    if (is_low_res == 0) {
        mode_flags |= 1;
    }

    gMissionState_0778 = vi_index_rows[tv_row].entries[mode_flags].vi_mode_id_00;

    MissionText_Update_0021(
        (s32)width,
        height,
        offset_x,
        offset_y,
        margin_x,
        margin_y);

    width_f = (f32)fb_width->value;
    height_f = (f32)fb_height->value;

    primary_vp->width_28c = width_f;
    primary_vp->origin_x_294 = 0;
    primary_vp->origin_y_298 = 0;
    primary_vp->height_290 = height_f;

    vp_node = (MissionViewportNode *)(uintptr_t)(u32)gWorldState_0089;
    while (vp_node != NULL) {
        vp_node->origin_x_294 = 0;
        vp_node->origin_y_298 = 0;
        vp_node->width_28c = width_f;
        vp_node->height_290 = height_f;
        vp_node = vp_node->next_04;
    }
}

s32 MissionText_Update_0028(void *screen_raw, s32 menu_stack_addr) {
    MissionDialogueScreen *screen = screen_raw;
    MissionDialogueState *state = screen->state_24;
    void *slot_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = slot_raw;
    void *world_raw = gWorldState_0099;
    MissionWorldStateBlock *world_state = world_raw;
    void *entity_raw;
    MissionPlayerEntity *entity;
    s32 chapter_changed;

    if (screen->elapsed_time_2c < 15.0f) {
        return 0;
    }

    if (state->is_review_mode_28 != 0U) {
        /*
         * Note: in MIPS asm, MissionScript_Update_0019 receives (item, screen,
         * menu_stack_addr) and consumes menu_stack_addr; game_api.h declares a
         * 1-arg signature.
         */
        MissionScript_Update_0019(menu_stack_addr);
        return 1;
    }

    entity_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
    entity = entity_raw;
    while (entity != NULL) {
        entity->slot_7a0 = 0;
        entity = entity->next_d10;
    }

    world_state->debrief_state_74 = 0;
    if (gActorFreezeFlag == MISSION_COOP_MODE_TWO_PLAYER) {
        s32 max_sync_rank = -1;

        ActorSlot_Update_0020(gRenderState_0108);
        entity_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
        entity = entity_raw;
        while (entity != NULL) {
            if (max_sync_rank < (s32)entity->sync_rank_587) {
                max_sync_rank = (s32)entity->sync_rank_587;
            }
            entity = entity->next_d10;
        }

        entity_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
        entity = entity_raw;
        while (entity != NULL) {
            entity->sync_rank_587 = (u8)max_sync_rank;
            entity = entity->next_d10;
        }
    }

    if (state->mission_passed_24 == 0U) {
        ActorSlot_Get_0042(gRenderState_0108);
        MissionText_Get_0113();
        MissionText_Dispatch_0034(
            state->primary_id_18,
            state->secondary_id_14,
            (s32)state->mission_passed_24);
        return 1;
    }

    chapter_changed = (((state->secondary_id_14 / MISSION_CHAPTER_DIVISOR) * MISSION_CHAPTER_DIVISOR)
        != ((state->primary_id_18 / MISSION_CHAPTER_DIVISOR) * MISSION_CHAPTER_DIVISOR))
        ? 1
        : 0;
    ActorSlot_Update_0043(gRenderState_0108, chapter_changed);
    MissionText_SetTargetWidgetDisabled(screen, 1);

    {
        void *new_screen_raw = MissionText_Update_0038(
            menu_stack_addr,
            (s32)(uintptr_t)&gMissionState_0609,
            (s32)(uintptr_t)screen->player_ctx_1c,
            (s32)(uintptr_t)screen->ctrl_ctx_20,
            state->primary_id_18,
            state->secondary_id_14);
        MissionDialogueScreen *new_screen = new_screen_raw;

        new_screen->state_24->mission_passed_24 = state->mission_passed_24;
    }
    return 1;
}

s32 MissionText_Update_0029(void *screen_raw, s32 menu_stack_addr) {
    MissionDialogueScreen *screen = screen_raw;
    MissionDialogueState *state = screen->state_24;
    s32 next_slot = state->slot_index_04 + 1;
    void *core_mode_raw = kCoreTable_0013;
    MissionWordSlot *core_mode = core_mode_raw;

    if ((next_slot < MISSION_GROUP_MAX_SLOTS)
        && (kMissionTable_0683[(state->fx_handle_1c * MISSION_GROUP_MAX_SLOTS) + next_slot] != 0U)) {
        MissionText_SetTargetWidgetDisabled(screen, 1);

        {
            void *new_screen_raw = MissionText_Update_0041(
                menu_stack_addr,
                (s32)(uintptr_t)screen_raw,
                (s32)(uintptr_t)&gMissionState_0607,
                state->primary_id_18,
                state->secondary_id_14);
            MissionDialogueScreen *new_screen = new_screen_raw;

            new_screen->state_24->slot_index_04 = next_slot;
        }
        return 1;
    }

    MissionText_SetTargetWidgetDisabled(screen, 0);

    if ((gActorFreezeFlag == MISSION_COOP_MODE_TWO_PLAYER) && (core_mode->value == 0)) {
        MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
        void *slot_raw = gRenderState_0108;
        const SwarmEntitySlot *entity_slot = slot_raw;
        void *setup_cb = MissionText_Get_0078;
        void *confirm_cb = MissionText_Update_0079;
        s32 dialog_handle = MissionScript_Update_0025(
            menu_stack,
            &gActorState_0004,
            (s32)(uintptr_t)screen->player_ctx_1c,
            (s32)(uintptr_t)gActorState_0073,
            0);
        void *first_raw;
        MissionPlayerEntity *first_player;

        MissionScript_Get_0057(dialog_handle, setup_cb, confirm_cb);
        first_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
        first_player = first_raw;
        LevelLoad_Update_0062(
            first_player,
            screen->player_ctx_1c->profile_id_56c,
            (s32)(uintptr_t)first_player->profile_data_570);
        first_player->slot_7f4 = 1;
        LevelLoad_Update_0058(first_player, 0);
        first_player->profile_data_570->character_32 = 0U;
        first_player->spawn_state_568 = 3;

        if (ActorSlot_Get_0046(gRenderState_0108) == 0) {
            return 1;
        }

        {
            void *player_zero_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
            const MissionPlayerEntity *player_zero = player_zero_raw;
            const MissionPlayerEntity *player_one = player_zero->next_d10;
            void *p0_slot_raw = kCoreTable_0014;
            MissionWordSlot *p0_slot = p0_slot_raw;
            void *p1_slot_raw = kCoreTable_0015;
            MissionWordSlot *p1_slot = p1_slot_raw;

            core_mode->value = 1;
            p0_slot->value = player_zero->profile_id_56c;
            p1_slot->value = player_one->profile_id_56c;
            ActorSlot_Update_0021(gRenderState_0108);
        }
    }

    ActorSlot_Get_0041(gRenderState_0108);
    return 1;
}

s32 MissionText_Update_0030(void *widget_raw, void *screen_raw) {
    MissionScrollTextWidget *widget = widget_raw;
    const MissionDialogueScreen *screen = screen_raw;
    MissionDialogueState *state = screen->state_24;
    const MissionBriefingDesc *desc = state->desc_2c;
    s32 top_line;
    void *line_label;

    state->text_percent_0c += MISSION_SCROLL_TEXT_STEP_PERCENT;
    if (state->text_percent_0c > MISSION_SCROLL_TEXT_MAX_PERCENT) {
        state->text_percent_0c = MISSION_SCROLL_TEXT_MAX_PERCENT;
    }

    if (state->text_percent_0c == MISSION_SCROLL_TEXT_MAX_PERCENT) {
        state->scroll_y_10 -= gActorFloat_0050 * 15.0f;
    } else {
        Hud_Update_0136(1.0f);
        Hud_Update_0114(MISSION_SCROLL_HUD_SOUND_ID);
    }

    if (state->scroll_y_10 < 0.0f) {
        state->text_percent_0c = 0;
        state->top_line_08 += 1;
        state->scroll_y_10 += 9.0f;
        if (state->top_line_08 > (s32)desc->line_counts_40[state->section_index_20]) {
            state->top_line_08 = MISSION_SCROLL_RESET_TOP_LINE;
        }
    }

    state = screen->state_24;
    top_line = state->top_line_08;
    desc = state->desc_2c;

    if ((top_line >= 0) && (top_line < (s32)desc->line_counts_40[state->section_index_20])) {
        line_label = desc->line_tables_2c[state->section_index_20][top_line];
    } else {
        line_label = kActorTable_0003;
    }

    widget->flags_08 |= MISSION_SCROLL_WIDGET_FLAG_ACTIVE;
    widget->label_ptr_14 = line_label;
    widget->alpha_1c = (s32)((state->scroll_y_10 + 1.0f) * 25.5f);
    widget->pos_y_0e = (s16)((s32)state->scroll_y_10 + MISSION_SCROLL_BASE_POS_Y);
    return 0;
}

s32 MissionText_Dispatch_0031(s32 primary_id, void *secondary_id_raw) {
    MissionWordSlot *secondary_id_slot = secondary_id_raw;
    s32 primary_group = ActorFx_Dispatch_0109(primary_id);
    s32 secondary_group = ActorFx_Dispatch_0109(secondary_id_slot->value);
    void *slot_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = slot_raw;
    void *entity_raw;
    MissionPlayerEntity *entity;
    const void *core_mode_raw = kCoreTable_0013;
    const MissionWordSlot *core_mode = core_mode_raw;
    void *ctrl_ctx;
    s32 all_complete = 1;
    s32 mission_passed;
    s32 row_base;
    s32 slot_idx;

    if (primary_group == secondary_group) {
        return 0;
    }

    entity_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
    entity = entity_raw;
    ctrl_ctx = entity->ctrl_ctx_658;
    if (core_mode->value != 0) {
        ctrl_ctx = gActorState_0073;
    }

    row_base = primary_group * MISSION_GROUP_MAX_SLOTS;
    for (slot_idx = 0; slot_idx < MISSION_GROUP_MAX_SLOTS; slot_idx++) {
        u8 mission_id = kMissionTable_0683[row_base + slot_idx];

        if (mission_id == 0U) {
            break;
        }
        if (gActorState_0090[mission_id] != MISSION_STATUS_COMPLETE) {
            all_complete = 0;
        }
    }

    mission_passed = (entity->objective_ready_57c != 0) ? all_complete : 0;

    if (mission_passed == 0) {
        secondary_id_slot->value = ActorFx_Get_0108(primary_group);
        gActorState_0082 &= ~1;
        LevelLoad_Update_0034(gSceneRegistry);
        LevelLoad_Update_0033(gSceneRegistry);
    } else {
        switch (primary_group) {
            case 4:
            case 7:
            case 11:
            case 15:
            case 20:
                MissionText_Update_0043((primary_id / MISSION_CHAPTER_DIVISOR) - 1);
                break;
            default:
                break;
        }
    }

    {
        void *new_screen_raw = MissionText_Update_0038(
            (s32)(uintptr_t)gActorState_0083,
            (s32)(uintptr_t)&gMissionState_0605,
            (s32)(uintptr_t)entity,
            (s32)(uintptr_t)ctrl_ctx,
            primary_id,
            secondary_id_slot->value);
        MissionDialogueScreen *new_screen = new_screen_raw;

        new_screen->state_24->is_review_mode_28 = 0U;
        new_screen->state_24->mission_passed_24 = (u32)mission_passed;
    }
    return 1;
}

s32 MissionText_Update_0032(s32 menu_item_addr, void *screen_raw, s32 menu_stack_addr) {
    MissionDialogueScreen *screen = screen_raw;
    /*
     * Note: in MIPS asm, Boot_Update_0012 receives (0, 0x30, 0x3B, "menu data");
     * rom_cache_pin_memmap.c prepends the leading 0 internally under the 3-arg
     * game_api.h signature.
     */
    s32 handle_addr = Boot_Update_0012(
        MISSION_DIALOGUE_STATE_SIZE,
        MISSION_MENU_ALLOC_FLAGS,
        (s32)(uintptr_t)"menu data");
    MissionAllocHandle *alloc_handle = (MissionAllocHandle *)(uintptr_t)(u32)handle_addr;
    MissionDialogueState *state = alloc_handle->state_00;
    const void *saved_raw = gMissionState_0784;
    const MissionDialogueState *saved_state = saved_raw;
    void *saved_flag_raw = kMissionTable_0677;
    MissionWordSlot *saved_flag = saved_flag_raw;

    saved_flag->value = 0;
    *state = *saved_state;
    state->alloc_handle_00 = alloc_handle;
    screen->state_24 = state;

    ActorSlot_Update_0049(gRenderState_0108);

    /*
     * Note: in MIPS asm, MissionScript_Update_0019 receives (menu_item_addr,
     * screen_raw, menu_stack_addr) and consumes menu_stack_addr; game_api.h
     * declares a 1-arg signature.
     */
    (void)menu_item_addr;
    return MissionScript_Update_0019(menu_stack_addr);
}
