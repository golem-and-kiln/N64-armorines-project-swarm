/*
 * Menu widget rendering (text labels, sprites, sliders, and 3D model previews)
 * and runtime menu screen instance initialization.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/runtime_menu_widgets.h"

static s32 SwarmMenu_ClampColorChannel(s32 channel_value) {
    return (channel_value < SWARM_MENU_COLOR_LIMIT) ? channel_value : SWARM_MENU_COLOR_MAX;
}

static s32 SwarmMenu_ShouldUseFallbackBox(const RuntimeMenuWidgetsMenuItem *item) {
    void *world_mode_raw = gWorldState_0097;
    const SwarmS32Slot *world_mode = world_mode_raw;

    if ((world_mode->value == SWARM_MENU_WORLD_MODE_FULLSCREEN) &&
        ((item->flags_08 & SWARM_MENU_ITEM_FLAG_WORLD_FULLSCR) != 0U)) {
        return TRUE;
    }

    if ((gActorFreezeFlag == SWARM_MENU_FREEZE_FLAG_COOP) &&
        ((item->flags_08 & SWARM_MENU_ITEM_FLAG_RAM4M_FULLSCR) != 0U) &&
        (AnimPose_Get_0094() == SWARM_MENU_BASE_RAM_BYTES)) {
        return TRUE;
    }

    return FALSE;
}

void SwarmAi_Update_0113(
    void *item_raw,
    void *item_box_raw,
    void *menu_box_raw,
    void *menu_raw,
    s32 text_addr,
    s32 force_alt_font) {
    const RuntimeMenuWidgetsMenuItem *item = item_raw;
    const RuntimeMenuWidgetsBoxMetrics *item_box = item_box_raw;
    RuntimeMenuWidgetsMenuInstance *menu = menu_raw;
    void *font_table_raw = kAiTable_0021;
    const RuntimeMenuWidgetsFontStyle *font_styles = font_table_raw;
    void *render_mode_raw = kAiTable_0019;
    SwarmS32Slot *active_render_mode = render_mode_raw;
    void *shadow_offset_raw = gAudioState_0021;
    RuntimeMenuWidgetsShadowOffset *shadow_offset = shadow_offset_raw;
    const RuntimeMenuWidgetsFontStyle *style;
    const RuntimeMenuWidgetsViewport *viewport;
    s32 viewport_addr;
    s32 target_mode;
    f32 brightness;
    s32 top_r;
    s32 top_g;
    s32 top_b;
    s32 bot_r;
    s32 bot_g;
    s32 bot_b;
    u8 shadow_arg = 1U;
    s32 alpha_base;
    s32 final_alpha;

    (void)menu_box_raw;

    if (SwarmMenu_ShouldUseFallbackBox(item)) {
        menu->shadow_enabled_38 = 0;
    }
    if (menu->shadow_enabled_38 == 0) {
        shadow_arg = 0U;
    }

    style = &font_styles[item->flags_08 & SWARM_MENU_FONT_STYLE_MASK];
    target_mode = (force_alt_font != 0) ? SWARM_MENU_RENDER_MODE_VALUE_FONT : style->font_id_00;

    if (active_render_mode->value != target_mode) {
        switch (target_mode) {
        case SWARM_MENU_RENDER_MODE_FONT_0:
            AudioMix_Update_0039();
            break;
        case SWARM_MENU_RENDER_MODE_FONT_1:
            AudioMix_Update_0039();
            AudioMix_Update_0041();
            break;
        case SWARM_MENU_RENDER_MODE_FONT_2:
            AudioMix_Update_0039();
            Ai_Update_0001();
            break;
        case SWARM_MENU_RENDER_MODE_VALUE_FONT:
            AudioMix_Update_0039();
            AudioMix_Update_0041();
            gAudioState_0018 = 1;
            break;
        default:
            break;
        }
        active_render_mode->value = target_mode;
    }

    brightness = ((item->flags_08 & SWARM_MENU_ITEM_FLAG_ENABLED) != 0U)
                     ? SWARM_MENU_BRIGHTNESS_ENABLED_F
                     : SWARM_MENU_BRIGHTNESS_DISABLED_F;

    if (item_box->item_index == (s32)menu->selected_index_00) {
        top_r = SwarmMenu_ClampColorChannel((s32)((f32)style->top_r_0d * brightness) + SWARM_MENU_HILITE_ADD);
        top_g = SwarmMenu_ClampColorChannel((s32)((f32)style->top_g_0e * brightness) + SWARM_MENU_HILITE_ADD);
        top_b = SwarmMenu_ClampColorChannel((s32)((f32)style->top_b_0f * brightness) - SWARM_MENU_HILITE_TOP_B_SUB);
        bot_r = SwarmMenu_ClampColorChannel((s32)((f32)style->bot_r_10 * brightness) + SWARM_MENU_HILITE_ADD);
        bot_g = SwarmMenu_ClampColorChannel((s32)((f32)style->bot_g_11 * brightness) + SWARM_MENU_HILITE_ADD);
        bot_b = SwarmMenu_ClampColorChannel((s32)((f32)style->bot_b_12 * brightness) - SWARM_MENU_HILITE_BOT_B_SUB);
    } else {
        top_r = SwarmMenu_ClampColorChannel((s32)((f32)style->top_r_0d * brightness));
        top_g = SwarmMenu_ClampColorChannel((s32)((f32)style->top_g_0e * brightness));
        top_b = SwarmMenu_ClampColorChannel((s32)((f32)style->top_b_0f * brightness));
        bot_r = SwarmMenu_ClampColorChannel((s32)((f32)style->bot_r_10 * brightness));
        bot_g = SwarmMenu_ClampColorChannel((s32)((f32)style->bot_g_11 * brightness));
        bot_b = SwarmMenu_ClampColorChannel((s32)((f32)style->bot_b_12 * brightness));
    }

    Ai_Get_0029(top_r, top_g, top_b, bot_r, bot_g, bot_b);

    shadow_offset->offset_x_00 = (s32)style->shadow_0c;
    shadow_offset->offset_y_04 = (s32)style->shadow_0c;

    viewport_addr = MissionScript_Stub_0032(item->owner_menu_24->viewport_id_44);
    viewport = (const RuntimeMenuWidgetsViewport *)(uintptr_t)(u32)viewport_addr;
    Ai_Get_0030(
        (style->scale_x_04 * viewport->width_28c) * SWARM_MENU_INV_REF_WIDTH_F,
        (style->scale_y_08 * viewport->height_290) * SWARM_MENU_INV_REF_HEIGHT_F);

    if (shadow_arg != 0U) {
        shadow_arg = style->shadow_0c;
    }

    alpha_base = ((item->flags_08 & SWARM_MENU_ITEM_FLAG_CUSTOM_ALPHA) != 0U)
                     ? item->slider_value_1c
                     : SWARM_MENU_COLOR_MAX;
    final_alpha = (s32)(((f32)(alpha_base & SWARM_MENU_COLOR_MAX) * menu->open_progress_30) *
                        menu->fade_progress_34);

    Ai_Update_0004(
        text_addr,
        item_box->bounds.min_x,
        item_box->bounds.min_y,
        final_alpha,
        0,
        (s32)shadow_arg,
        SWARM_MENU_BRIGHTNESS_ENABLED_F,
        SWARM_MENU_BRIGHTNESS_ENABLED_F);
}

void SwarmAi_Update_0114(
    void *item_raw,
    void *item_box_raw,
    void *menu_box_raw,
    void *menu_raw) {
    const RuntimeMenuWidgetsMenuItem *item = item_raw;
    const RuntimeMenuWidgetsBoxMetrics *item_box = item_box_raw;
    RuntimeMenuWidgetsMenuInstance *menu = menu_raw;
    void *render_mode_raw = kAiTable_0019;
    SwarmS32Slot *active_render_mode = render_mode_raw;
    void *cached_alpha_raw = kAiTable_0020;
    SwarmS32Slot *cached_sprite_alpha = cached_alpha_raw;
    s32 sprite_alpha;

    (void)menu_box_raw;

    if (SwarmMenu_ShouldUseFallbackBox(item)) {
        void *world_dim_raw = gWorldState_0098;
        const SwarmS32Slot *world_dim_flag = world_dim_raw;
        s32 right_x = (s32)((f32)item_box->bounds.min_x + ((f32)item_box->width * item_box->scale_x));
        s32 bottom_y = (s32)((f32)item_box->bounds.min_y + ((f32)item_box->height * item_box->scale_y));
        u8 rect_alpha = SWARM_MENU_FALLBACK_ALPHA_DIM;

        menu->fallback_rect_drawn_3c = 1;
        if (active_render_mode->value != SWARM_MENU_RENDER_MODE_SPRITE) {
            active_render_mode->value = SWARM_MENU_RENDER_MODE_SPRITE;
        }
        Ai_Update_0027();

        if ((world_dim_flag->value != 0) && (gActorFreezeFlag == SWARM_MENU_FREEZE_FLAG_COOP)) {
            if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_RAM4M_FULLSCR) != 0U) {
                rect_alpha = SWARM_MENU_FALLBACK_ALPHA_FULL;
            } else {
                rect_alpha = SWARM_MENU_FALLBACK_ALPHA_MED;
            }
        }

        AudioMix_Get_0037(
            item_box->bounds.min_x,
            item_box->bounds.min_y,
            right_x,
            bottom_y,
            1,
            0,
            0U,
            0U,
            0U,
            rect_alpha);
        return;
    }

    if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_OPAQUE_SPRITE) != 0U) {
        sprite_alpha = SWARM_MENU_COLOR_MAX;
    } else {
        sprite_alpha = (s32)(menu->open_progress_30 * (menu->fade_progress_34 * SWARM_MENU_ALPHA_MAX_F));
    }

    if (active_render_mode->value != SWARM_MENU_RENDER_MODE_SPRITE) {
        active_render_mode->value = SWARM_MENU_RENDER_MODE_SPRITE;
        Ai_Update_0006(sprite_alpha);
    } else if (sprite_alpha != cached_sprite_alpha->value) {
        RuntimeMenuWidgetsGfx *dl = (RuntimeMenuWidgetsGfx *)(uintptr_t)gBootState_0044;

        cached_sprite_alpha->value = sprite_alpha;
        gBootState_0044 += (u32)sizeof(RuntimeMenuWidgetsGfx);
        dl->w0 = SWARM_GFX_SETENVCOLOR;
        dl->w1 = ((u32)sprite_alpha) | SWARM_GFX_RGBA_WHITE_RGB_MASK;
    }

    Ai_Update_0034(
        (s32)(uintptr_t)item->data_14,
        0,
        (s16)item_box->bounds.min_x,
        (s16)item_box->bounds.min_y,
        item_box->scale_x,
        item_box->scale_y,
        1);
}

void SwarmAi_Update_0115(
    void *item_raw,
    void *item_box_raw,
    void *menu_box_raw,
    void *menu_raw) {
    const RuntimeMenuWidgetsMenuItem *item = item_raw;
    RuntimeMenuWidgetsBoxMetrics *item_box = item_box_raw;
    const RuntimeMenuWidgetsBoxMetrics *menu_box = menu_box_raw;
    RuntimeMenuWidgetsMenuInstance *menu = menu_raw;
    RuntimeMenuWidgetsMenuItem sub_item;
    RuntimeMenuWidgetsBoxMetrics label_metrics = {0};
    RuntimeMenuWidgetsBoxMetrics track_metrics = {0};
    RuntimeMenuWidgetsBoxMetrics knob_metrics = {0};
    const RuntimeMenuWidgetsTextData *label_data;
    s32 center_x = (menu_box->bounds.min_x + menu_box->bounds.max_x) / 2;
    s32 knob_offset;

    sub_item = *item;
    sub_item.item_type_04 = SWARM_MENU_ITEM_TYPE_TEXT;
    SwarmAi_Dispatch_0112(&sub_item, &label_metrics);

    sub_item = *item;
    sub_item.item_type_04 = SWARM_MENU_ITEM_TYPE_SPRITE;
    sub_item.data_14 = NULL;
    SwarmAi_Dispatch_0112(&sub_item, &track_metrics);

    sub_item = *item;
    sub_item.item_type_04 = SWARM_MENU_ITEM_TYPE_SPRITE;
    sub_item.data_14 = NULL;
    SwarmAi_Dispatch_0112(&sub_item, &knob_metrics);

    sub_item = *item;
    sub_item.data_14 = NULL;
    item_box->bounds.min_y += label_metrics.height;
    if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_ALIGN_CENTER) != 0U) {
        item_box->bounds.min_x = center_x - ((track_metrics.width + knob_metrics.width) / 2);
    }
    item_box->bounds.min_x += knob_metrics.width / 2;
    SwarmAi_Update_0114(&sub_item, item_box, menu_box_raw, menu);

    sub_item = *item;
    sub_item.data_14 = NULL;
    knob_offset = (item->slider_value_1c * track_metrics.width) / SWARM_MENU_SLIDER_RANGE_DIV;
    item_box->bounds.min_x += knob_offset - (knob_metrics.width / 2);
    item_box->bounds.min_y += (track_metrics.height / 2) - (knob_metrics.height / 2);
    SwarmAi_Update_0114(&sub_item, item_box, menu_box_raw, menu);

    sub_item = *item;
    if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_ALIGN_CENTER) != 0U) {
        item_box->bounds.min_x = center_x - (label_metrics.width / 2);
    }
    label_data = sub_item.data_14;
    SwarmAi_Update_0113(
        &sub_item,
        item_box,
        menu_box_raw,
        menu,
        (s32)(uintptr_t)label_data->text_00,
        0);
}

void SwarmAi_Update_0116(
    void *item_raw,
    void *item_box_raw,
    void *menu_box_raw,
    void *menu_raw) {
    RuntimeMenuWidgetsMenuItem *item = item_raw;
    const RuntimeMenuWidgetsBoxMetrics *item_box = item_box_raw;
    RuntimeMenuWidgetsMenuInstance *menu = menu_raw;
    RuntimeMenuWidgetsPreviewData *preview;
    const RuntimeMenuWidgetsPreviewConfig *preview_cfg;
    RuntimeMenuWidgetsMeshInstance *mesh_inst;
    RuntimeMenuWidgetsModelDesc *loaded_desc = NULL;
    RuntimeMenuWidgetsViewport *viewport;
    void *frame_slot_raw = kBootTable_0027;
    const SwarmS32Slot *frame_slot = frame_slot_raw;
    void *frame_counter_raw = kBootTable_0028;
    const SwarmU32Slot *frame_counter = frame_counter_raw;
    void *world_handle_raw = kWorldTable_0028;
    const RuntimeMenuWidgetsPtrSlot *world_handle = world_handle_raw;
    void *render_mode_raw = kAiTable_0019;
    SwarmS32Slot *active_render_mode = render_mode_raw;
    void *frame_timing_raw = kCameraTable_0008;
    const RuntimeMenuWidgetsFrameTiming *frame_timing = frame_timing_raw;
    Vec3f zero_vec;
    Vec3f local_pos;
    Vec3f world_pos;
    Vec3f scaled_scale;
    RuntimeMenuWidgetsGfx *dl;
    f32 pulse_angle_rad;
    f64 pulse_level;
    f32 visibility_scale;

    (void)menu_box_raw;

    AnimPose_Get_0096(&zero_vec, 0, (s32)sizeof(Vec3f));

    preview = item->ext_data_20;
    if (preview == NULL) {
        return;
    }

    preview_cfg = item->data_14;
    if (preview->active_360 == 0) {
        return;
    }

    mesh_inst = &preview->mesh_b0;
    viewport = menu->viewport_40;

    dl = (RuntimeMenuWidgetsGfx *)(uintptr_t)gBootState_0044;
    dl->w0 = SWARM_GFX_MTX_PROJECTION_LOAD;
    dl->w1 = (u32)(uintptr_t)&viewport->proj_mtx_380[frame_slot->value];
    gBootState_0044 += (u32)sizeof(RuntimeMenuWidgetsGfx);

    scaled_scale.x = preview_cfg->scale_18.x * viewport->aspect_scale_x_74;
    scaled_scale.z = preview_cfg->scale_18.z * viewport->aspect_scale_x_74;
    scaled_scale.y = preview_cfg->scale_18.y * viewport->aspect_scale_y_78;
    preview->model_height_364 = preview->model_desc_04.height_30;

    if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_MODEL_INIT) == 0U) {
        s32 object_id = preview_cfg->object_id_04;
        RuntimeMenuWidgetsPreviewData *preview_buf = item->ext_data_20;
        s32 src_desc_addr = RenderSet_Update_0061(gSceneRegistry, object_id, preview_cfg->variant_id_08);
        const RuntimeMenuWidgetsModelDesc *src_desc = (const RuntimeMenuWidgetsModelDesc *)(uintptr_t)(u32)src_desc_addr;

        if (src_desc != NULL) {
            preview_buf->object_id_00 = object_id;
            preview_buf->active_360 = 1;
            preview_buf->model_desc_04 = *src_desc;
            loaded_desc = &preview_buf->model_desc_04;
            preview_buf->model_desc_04.slot_00 = 0U;
            preview_buf->model_desc_04.slot_04 = 0U;
            preview_buf->model_desc_04.slot_14 = 0U;
            preview_buf->model_desc_04.slot_1c = 0U;
            preview_buf->model_desc_04.slot_24 = 0U;
            preview_buf->model_desc_04.lod_dist_08 = SWARM_PREVIEW_LOD_DIST_F;
            preview_buf->model_height_364 = preview_buf->model_desc_04.height_30;
        } else {
            preview_buf->active_360 = 0;
        }
    }

    local_pos = preview_cfg->offset_0c;
    local_pos.y = (f32)((f64)local_pos.y -
                        ((f64)(preview->model_height_364 * scaled_scale.y) * SWARM_PREVIEW_HEIGHT_BIAS_D));
    Math_Calc_0022(&menu->viewport_40->camera_mtx_150, &local_pos, &world_pos);

    if ((loaded_desc != NULL) && ((item->flags_08 & SWARM_MENU_ITEM_FLAG_MODEL_INIT) == 0U)) {
        RenderMesh_Update_0020(
            mesh_inst,
            -1,
            preview_cfg->mesh_type_00,
            world_handle->ptr,
            (s32)(uintptr_t)loaded_desc,
            -1,
            NULL,
            menu->viewport_40->yaw_28 + SWARM_PREVIEW_PI_F,
            world_pos.x,
            world_pos.y,
            world_pos.z,
            0U,
            preview_cfg->scale_18.x,
            preview_cfg->scale_18.y,
            preview_cfg->scale_18.z,
            zero_vec.x,
            zero_vec.y,
            zero_vec.z,
            0);
        RenderMesh_Get_0039(mesh_inst, 0);
        item->flags_08 |= SWARM_MENU_ITEM_FLAG_MODEL_INIT;
    }

    pulse_angle_rad = (f32)((f64)(frame_counter->value * SWARM_PREVIEW_PULSE_STEP_DEG)) *
                      SWARM_PREVIEW_DEG_TO_RAD_F;
    pulse_level = (((f64)sinf(pulse_angle_rad) + SWARM_PREVIEW_PULSE_OFFSET_D) *
                   SWARM_PREVIEW_PULSE_SCALE_D) +
                  SWARM_PREVIEW_PULSE_SCALE_D;
    visibility_scale = menu->open_progress_30 * menu->fade_progress_34;
    mesh_inst->callback_254 = MissionScript_Update_0041;
    gAiState_0065 = (s32)((f64)visibility_scale * pulse_level);

    if (Boot_Get_0030() == 0) {
        Boot_Step_0029(1);
    }

    if (preview->object_id_00 == SWARM_PREVIEW_SPECIAL_OBJECT_ID) {
        void *actor_table_raw = kActorTable_0009;
        const s32 *actor_table = actor_table_raw;
        s32 anim_id;
        s32 loop_flag = 0;
        s16 anim_slot;
        s32 model_id;

        if ((s32)menu->selected_index_00 == item_box->item_index) {
            if (item->slider_value_1c < SWARM_PREVIEW_SELECT_PROGRESS_MAX) {
                anim_id = SWARM_PREVIEW_ANIM_SELECT_IN;
                loop_flag = 1;
            } else {
                anim_id = (((s32)menu->elapsed_time_2c % SWARM_PREVIEW_IDLE_CYCLE_FRAMES) <
                           SWARM_PREVIEW_IDLE_ALT_WINDOW)
                              ? SWARM_PREVIEW_ANIM_IDLE_B
                              : SWARM_PREVIEW_ANIM_IDLE_A;
            }
        } else {
            if (item->slider_value_1c > 0) {
                anim_id = SWARM_PREVIEW_ANIM_SELECT_OUT;
                loop_flag = 1;
            } else {
                anim_id = SWARM_PREVIEW_ANIM_IDLE_A;
            }
        }

        anim_slot = RenderMesh_Update_0021(mesh_inst, anim_id, -1);
        RenderMesh_Update_0047(mesh_inst, (s32)anim_slot, loop_flag);

        model_id = actor_table[mesh_inst->desc_14->table_index_0c];
        if ((model_id >= SWARM_PREVIEW_ACTOR_FLAG_MIN) && (model_id < SWARM_PREVIEW_ACTOR_FLAG_MAX)) {
            mesh_inst->flags_18c |= SWARM_PREVIEW_MESH_FLAG_HIGHLIGHT;
        } else {
            mesh_inst->flags_18c &= ~SWARM_PREVIEW_MESH_FLAG_HIGHLIGHT;
        }

        /* Original assembly also loads anim_id into $a3, which RenderSet_Update_0011 omits. */
        RenderSet_Update_0011(gSceneRegistry, mesh_inst, (u16)model_id);
    }

    if (active_render_mode->value != SWARM_MENU_RENDER_MODE_MODEL) {
        active_render_mode->value = SWARM_MENU_RENDER_MODE_MODEL;
        dl = (RuntimeMenuWidgetsGfx *)(uintptr_t)gBootState_0044;
        dl[0].w0 = SWARM_GFX_RDP_PIPESYNC;
        dl[0].w1 = 0U;
        dl[1].w0 = SWARM_GFX_SETOTHERMODE_H_PERSP;
        dl[1].w1 = SWARM_GFX_TEXTPERSP_PERSP;
        dl[2].w0 = SWARM_GFX_SETOTHERMODE_H_FILTER;
        dl[2].w1 = SWARM_GFX_TEXTFILT_BILERP;
        dl[3].w0 = SWARM_GFX_SETOTHERMODE_H_CONVERT;
        dl[3].w1 = SWARM_GFX_TEXTCONV_FILT;
        gBootState_0044 += (u32)(4U * sizeof(RuntimeMenuWidgetsGfx));
    }

    mesh_inst->scale_40 = scaled_scale;
    mesh_inst->pos_04 = world_pos;
    mesh_inst->prev_pos_1a4 = world_pos;
    RenderMesh_Get_0050(mesh_inst);

    mesh_inst->pos_04 = world_pos;
    mesh_inst->prev_pos_1a4 = world_pos;
    RenderMesh_Update_0023(mesh_inst);

    mesh_inst->yaw_5c += preview_cfg->spin_speed_2c * frame_timing->delta_time_04;
    mesh_inst->pos_04 = world_pos;
    mesh_inst->prev_pos_1a4 = world_pos;

    viewport = menu->viewport_40;
    CoreCmd_Update_0110(
        gWorldState_0081,
        (s32)viewport->origin_x_294,
        (s32)(viewport->origin_x_294 + viewport->width_28c),
        (s32)viewport->origin_y_298,
        (s32)(viewport->origin_y_298 + viewport->height_290));
    SwarmGlobals_ResetState();
    RenderMesh_Update_0034(mesh_inst, menu->viewport_40);
    CoreCtx_Update_0014();
}

void SwarmAi_Update_0117(
    void *menu_raw,
    void *alloc_handle,
    void *desc_raw,
    s32 prev_desc_addr,
    s32 player_addr,
    void *ctrl_raw,
    s32 user_data,
    s32 viewport_id) {
    RuntimeMenuWidgetsMenuInstance *menu = menu_raw;
    RuntimeMenuWidgetsMenuDesc *desc = desc_raw;
    RuntimeMenuWidgetsController *ctrl = ctrl_raw;
    void *ext_cursor_raw;
    RuntimeMenuWidgetsPreviewData *ext_cursor;
    void *table_22_raw = kAiTable_0022;
    const RuntimeMenuWidgetsStridedU16Entry *table_22 = table_22_raw;
    void *table_23_raw = kAiTable_0023;
    const RuntimeMenuWidgetsStridedU16Entry *table_23 = table_23_raw;
    void *table_24_raw = kAiTable_0024;
    const RuntimeMenuWidgetsStridedU16Entry *table_24 = table_24_raw;
    void *table_25_raw = kAiTable_0025;
    const RuntimeMenuWidgetsStridedU8Entry *table_25 = table_25_raw;
    void *table_26_raw = kAiTable_0026;
    const RuntimeMenuWidgetsStridedU8Entry *table_26 = table_26_raw;
    void *table_27_raw = kAiTable_0027;
    const RuntimeMenuWidgetsStridedU8Entry *table_27 = table_27_raw;
    s32 item_idx;
    s32 bank_idx;
    s32 slot_idx;
    s32 viewport_addr;

    menu->selected_index_00 = desc->default_selected_18;
    menu->offset_x_02 = desc->offset_x_1a;
    menu->offset_y_04 = desc->offset_y_1c;
    menu->alloc_handle_08 = alloc_handle;
    menu->items_0c = menu->inline_items_1e8;
    menu->item_count_10 = (s32)desc->item_count_04;

    ext_cursor_raw = &menu->items_0c[desc->item_count_04];
    ext_cursor = ext_cursor_raw;

    for (item_idx = 0; item_idx < (s32)desc->item_count_04; item_idx++) {
        RuntimeMenuWidgetsMenuItem *item = &menu->items_0c[item_idx];
        const RuntimeMenuWidgetsMenuItemDef *item_def = &desc->item_defs_00[item_idx];

        item->index_00 = item_idx;
        item->item_type_04 = item_def->item_type_00;
        item->flags_08 = item_def->flags_04 | SWARM_MENU_ITEM_FLAG_FOCUSABLE;
        item->pos_x_0c = item_def->pos_x_08;
        item->pos_y_0e = item_def->pos_y_0a;
        item->nav_left_10 = item_def->nav_left_0c;
        item->nav_right_11 = item_def->nav_right_0d;
        item->nav_up_12 = item_def->nav_up_0e;
        item->nav_down_13 = item_def->nav_down_0f;
        item->def_18 = item_def;
        item->slider_value_1c = -1;
        item->owner_menu_24 = menu;
        item->data_14 = item_def->data_10;

        if (item_def->item_type_00 == SWARM_MENU_ITEM_TYPE_MODEL) {
            item->ext_data_20 = ext_cursor;
            ext_cursor->active_360 = 1;
            ext_cursor += 1;
        }

        if ((item_def->flags_04 & SWARM_MENU_ITEM_FLAG_DEFAULT_FOCUS) != 0U) {
            menu->selected_index_00 = (s16)item_idx;
        }
    }

    menu->desc_14 = desc;
    menu->prev_desc_18 = prev_desc_addr;
    menu->ctrl_20 = ctrl;
    menu->player_addr_1c = player_addr;
    menu->state_28 = 0;
    menu->elapsed_time_2c = 0.0f;
    menu->open_progress_30 = 0.0f;
    menu->fade_progress_34 = 0.0f;
    menu->fallback_rect_drawn_3c = 0;
    menu->user_data_24 = user_data;
    menu->shadow_enabled_38 = 1;

    viewport_addr = MissionScript_Stub_0032(viewport_id);
    menu->viewport_40 = (RuntimeMenuWidgetsViewport *)(uintptr_t)(u32)viewport_addr;
    menu->viewport_id_44 = viewport_id;

    for (bank_idx = 0; bank_idx < SWARM_MENU_SLOT_BANK_COUNT; bank_idx++) {
        for (slot_idx = 0; slot_idx < SWARM_MENU_SLOTS_PER_BANK; slot_idx++) {
            RuntimeMenuWidgetsMenuSlot *slot = &menu->slot_banks_48[bank_idx][slot_idx];

            slot->param_a_00 = table_22[slot_idx].value;
            slot->param_b_02 = table_23[slot_idx].value;
            slot->param_c_04 = table_24[slot_idx].value;
            slot->attr_c_0c = table_25[slot_idx].value;
            slot->attr_d_0d = table_26[slot_idx].value;
            slot->attr_e_0e = table_27[slot_idx].value;
            slot->attr_f_0f = SWARM_MENU_SLOT_DEFAULT_ATTR_F;
            slot->state_08 = 0U;
            slot->state_0a = 0U;
        }
    }

    ctrl->latched_buttons_ac = 0U;
    ctrl->repeat_state_b0 = 0U;
    ctrl->repeat_timer_b8 = 0U;

    if (desc->on_init_08 != NULL) {
        desc->on_init_08(menu, viewport_id);
    }

    for (item_idx = 0; item_idx < menu->item_count_10; item_idx++) {
        RuntimeMenuWidgetsMenuItem *item = &menu->items_0c[item_idx];
        const RuntimeMenuWidgetsMenuItemDef *item_def = item->def_18;

        if (((item_def->flags_04 & SWARM_MENU_ITEM_FLAG_INIT_CALLBACK) != 0U) &&
            (item_def->on_action_1c != NULL)) {
            item_def->on_action_1c(item, menu, viewport_id);
        }
    }
}
