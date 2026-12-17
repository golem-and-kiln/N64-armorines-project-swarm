/*
 * Cutscene/cinema letterbox bar and border rendering, screen-fade overlay
 * compositing, and cinema directory lookup/queuing by trigger descriptor or ID.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/cinema_letterbox_fade.h"

static s32 SwarmCinema_F32ToBits(f32 value) {
    union {
        s32 bits;
        f32 value;
    } conv;

    conv.value = value;
    return conv.bits;
}

static void SwarmCinema_EmitRdpCmd(u32 w0, u32 w1) {
    SwarmCinemaRdpCommand *dl_cmd = (SwarmCinemaRdpCommand *)(uintptr_t)gBootState_0044;

    gBootState_0044 += (u32)sizeof(SwarmCinemaRdpCommand);
    dl_cmd->w0 = w0;
    dl_cmd->w1 = w1;
}

static void SwarmCinema_EmitFillRectU32(u32 ulx, u32 uly, u32 lrx, u32 lry) {
    u32 w0 = SWARM_CINEMA_RDP_FILLRECT |
             ((lrx & SWARM_CINEMA_RDP_COORD_MASK) << 14) |
             ((lry & SWARM_CINEMA_RDP_COORD_MASK) << 2);
    u32 w1 = ((ulx & SWARM_CINEMA_RDP_COORD_MASK) << 14) |
             ((uly & SWARM_CINEMA_RDP_COORD_MASK) << 2);

    SwarmCinema_EmitRdpCmd(w0, w1);
}

static void SwarmCinema_EmitFillRectF(f32 ulx, f32 uly, f32 lrx, f32 lry) {
    SwarmCinema_EmitFillRectU32((u32)ulx, (u32)uly, (u32)lrx, (u32)lry);
}

static u8 SwarmCinema_FloatToColorByte(f32 value) {
    f32 scaled = value * SWARM_CINEMA_COLOR_BYTE_MAX_F;

    if (scaled > SWARM_CINEMA_COLOR_BYTE_MAX_F) {
        scaled = SWARM_CINEMA_COLOR_BYTE_MAX_F;
    }
    if (scaled < 0.0f) {
        scaled = 0.0f;
    }
    return (u8)(u32)scaled;
}

static SwarmCinemaDirHandle *SwarmCinema_LoadDirectoryHandle(void) {
    const SwarmOffsetTable *dir_table = (const SwarmOffsetTable *)(uintptr_t)(u32)gAiState_0044;
    SwarmCinemaOpaqueHandle *base_data = (SwarmCinemaOpaqueHandle *)(uintptr_t)(u32)gAiState_0043;
    u32 entry_size = 0U;
    void *entry_rom_ptr = SwarmOffsetTable_GetEntryWithSize(dir_table, base_data, 0, &entry_size);
    s32 handle_addr;

    if (entry_rom_ptr == NULL) {
        return NULL;
    }

    handle_addr = Boot_Update_0003(
        0,
        (s32)(uintptr_t)entry_rom_ptr,
        (s32)entry_size,
        SWARM_CINEMA_ALLOC_FLAGS,
        0,
        0,
        "Cinema",
        1
    );
    return (SwarmCinemaDirHandle *)(uintptr_t)(u32)handle_addr;
}

void SwarmAi_Update_0076(s32 bar_height) {
    void *screen_w_raw = kAnimTable_0016;
    const SwarmCinemaIntSlot *screen_w_slot = screen_w_raw;
    void *screen_h_raw = kAnimTable_0017;
    const SwarmCinemaIntSlot *screen_h_slot = screen_h_raw;
    f32 bar_y;
    f32 screen_w;
    f32 inner_h;
    f32 bottom_y;

    SwarmGlobals_ClearIndices();

    bar_y = (f32)bar_height;
    screen_w = (f32)screen_w_slot->value;
    inner_h = (f32)(screen_h_slot->value - (bar_height * 2));
    bottom_y = bar_y + inner_h;

    /* First pass: 2-pixel translucent black inner frame border in 1-cycle mode. */
    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_PIPESYNC, 0U);
    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_SETOTHERMODE_CYC, SWARM_CINEMA_RDP_CYC_1CYCLE);
    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_SETCOMBINE_HI, SWARM_CINEMA_RDP_COMBINE_PRIM_LO);
    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_SETOTHERMODE_RM, SWARM_CINEMA_RDP_RM_XLU_SURF);
    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_SETPRIMCOLOR, 0U);

    SwarmCinema_EmitFillRectF(0.0f, bar_y, screen_w - 1.0f, bar_y + 2.0f);
    SwarmCinema_EmitFillRectF(0.0f, bottom_y - 2.0f, screen_w - 1.0f, bottom_y - 1.0f);
    SwarmCinema_EmitFillRectF(0.0f, bar_y, 2.0f, bottom_y - 1.0f);
    SwarmCinema_EmitFillRectF(screen_w - 2.0f, bar_y, screen_w - 1.0f, bottom_y - 1.0f);

    /* Second pass: 1-pixel solid black frame outline in fill mode. */
    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_PIPESYNC, 0U);
    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_SETOTHERMODE_CYC, SWARM_CINEMA_RDP_CYC_FILL);
    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_SETCOMBINE_HI, SWARM_CINEMA_RDP_COMBINE_FILL_LO);
    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_SETOTHERMODE_RM, 0U);
    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_SETFILLCOLOR, SWARM_CINEMA_RDP_FILL_BLACK_RGBA5551);

    SwarmCinema_EmitFillRectF(0.0f, bar_y, screen_w - 1.0f, bar_y);
    SwarmCinema_EmitFillRectF(0.0f, bottom_y - 1.0f, screen_w - 1.0f, bottom_y - 1.0f);
    SwarmCinema_EmitFillRectF(0.0f, bar_y, 0.0f, bottom_y - 1.0f);
    SwarmCinema_EmitFillRectF(screen_w - 1.0f, bar_y, screen_w, bottom_y - 1.0f);
}

s32 SwarmAi_Update_0077(void) {
    /*
     * In MIPS asm this function is void (returns directly after calling SwarmAi_Update_0076);
     * game_api.h declares s32(void), so return 0.
     */
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    void *screen_w_raw = kAnimTable_0016;
    const SwarmCinemaIntSlot *screen_w_slot = screen_w_raw;
    void *screen_h_raw = kAnimTable_0017;
    const SwarmCinemaIntSlot *screen_h_slot = screen_h_raw;
    f32 fade_factor = 1.0f;
    f32 current_time = config->current_time;
    f32 range_min = config->range_min;
    f32 range_max;
    f32 max_bar_height;
    f32 bar_height_f;
    s32 clamped_w;
    s32 clamped_h;
    s32 top_bar_h;
    f32 bottom_bar_top;

    max_bar_height = ((f32)screen_h_slot->value - ((f32)screen_w_slot->value / config->active_entry.aspect_ratio)) * 0.5f;

    if (current_time < range_min) {
        f32 ramp = (range_min - current_time) / SWARM_CINEMA_BAR_FADE_DURATION_F;

        if (ramp > 1.0f) {
            ramp = 1.0f;
        }
        fade_factor = 1.0f - ramp;
    }

    config_raw = gEngineConfig;
    config = config_raw;
    current_time = config->current_time;
    range_max = config->range_max;
    if (range_max < current_time) {
        f32 ramp = (current_time - range_max) / SWARM_CINEMA_BAR_FADE_DURATION_F;

        if (ramp > 1.0f) {
            ramp = 1.0f;
        }
        fade_factor = 1.0f - ramp;
    }

    bar_height_f = max_bar_height * fade_factor;

    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_PIPESYNC, 0U);
    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_SETOTHERMODE_CYC, SWARM_CINEMA_RDP_CYC_1CYCLE);
    Boot_Get_0063(SWARM_CINEMA_RENDER_STATE_13);
    Boot_Get_0062(SWARM_CINEMA_RENDER_STATE_19);

    SwarmCinema_EmitRdpCmd(SWARM_CINEMA_RDP_SETPRIMCOLOR_OPAQUE, SWARM_CINEMA_RDP_PRIM_BLACK_ALPHA);

    clamped_w = screen_w_slot->value;
    if (clamped_w < 0) {
        clamped_w = 0;
    }
    top_bar_h = (s32)bar_height_f;
    if (top_bar_h < 0) {
        top_bar_h = 0;
    }
    SwarmCinema_EmitFillRectU32(0U, 0U, (u32)clamped_w, (u32)top_bar_h);

    clamped_w = screen_w_slot->value;
    if (clamped_w < 0) {
        clamped_w = 0;
    }
    clamped_h = screen_h_slot->value;
    if (clamped_h < 0) {
        clamped_h = 0;
    }
    bottom_bar_top = (f32)screen_h_slot->value - bar_height_f;
    if (bottom_bar_top < 0.0f) {
        bottom_bar_top = 0.0f;
    }
    SwarmCinema_EmitFillRectU32(0U, (u32)bottom_bar_top, (u32)clamped_w, (u32)clamped_h);

    SwarmAi_Update_0076((s32)bar_height_f);
    return 0;
}

void SwarmAi_Update_0078(void *camera_raw) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    void *force_letterbox_raw = kCoreTable_0031;
    const SwarmCinemaIntSlot *force_letterbox = force_letterbox_raw;
    const SwarmCinemaViewport *camera = camera_raw;
    u32 vp_x0;
    u32 vp_y0;
    u32 vp_x1;
    u32 vp_y1;
    Vec3f sampled_color;
    Vec3f display_color;
    f32 fade_alpha;
    SwarmCinemaRgba overlay_rgba;

    if (config->active_mode == 0U) {
        if (force_letterbox->value != 0) {
            SwarmAi_Update_0077();
        }
        return;
    }

    vp_x0 = (u32)camera->viewport_x;
    vp_y0 = (u32)camera->viewport_y;
    vp_x1 = (u32)((f32)vp_x0 + camera->viewport_w);
    vp_y1 = (u32)((f32)vp_y0 + camera->viewport_h);

    SwarmAi_Update_0072(&sampled_color, SwarmCinema_F32ToBits(config->current_time));
    config_raw = gEngineConfig;
    config = config_raw;
    fade_alpha = SwarmAi_Update_0073(config->current_time);

    display_color = sampled_color;

    config_raw = gEngineConfig;
    config = config_raw;
    if (config->fade_override_active != 0) {
        f32 scale = config->fade_override_scale;

        if (scale < 0.0f) {
            scale = 0.0f;
        }
        display_color.x = sampled_color.x * scale;
        display_color.y = sampled_color.y * scale;
        display_color.z = sampled_color.z * scale;
        fade_alpha += 1.0f - scale;
    }

    overlay_rgba.r = SwarmCinema_FloatToColorByte(display_color.x);
    overlay_rgba.g = SwarmCinema_FloatToColorByte(display_color.y);
    overlay_rgba.b = SwarmCinema_FloatToColorByte(display_color.z);
    overlay_rgba.a = SwarmCinema_FloatToColorByte(fade_alpha);

    CoreCmd_Update_0109(
        gWorldState_0081,
        &overlay_rgba,
        (s32)vp_x0,
        (s32)vp_y0,
        (s32)vp_x1,
        (s32)vp_y1
    );
    SwarmAi_Update_0077();
}

void SwarmAi_Update_0079(s32 anchor_actor_addr, void *trigger_raw) {
    void *cinema_flag_raw = kCoreTable_0030;
    const SwarmCinemaIntSlot *cinema_flag = cinema_flag_raw;
    const SwarmCinemaTriggerDesc *trigger = trigger_raw;
    s32 matched_index = SWARM_CINEMA_INDEX_NONE;
    u16 target_trigger_id;
    u16 target_level_id;
    SwarmCinemaDirHandle *alloc_handle;
    const SwarmOffsetTable *dir_table;
    s32 entry_count;

    if (cinema_flag->value == 0) {
        return;
    }

    target_trigger_id = trigger->trigger_id_04;
    target_level_id = trigger->level_id_0a;
    alloc_handle = SwarmCinema_LoadDirectoryHandle();

    dir_table = (const SwarmOffsetTable *)(uintptr_t)(u32)gAiState_0044;
    entry_count = (s32)dir_table->count - 1;
    if ((alloc_handle != NULL) && (entry_count > 0)) {
        const SwarmCinemaDirectory *directory = alloc_handle->directory;
        s32 entry_idx;

        for (entry_idx = 0; entry_idx < entry_count; entry_idx++) {
            const SwarmCinemaDirEntry *entry = &directory->entries[entry_idx];

            if ((entry->trigger_id_04 == (s32)target_trigger_id) &&
                (entry->level_id == (s32)target_level_id)) {
                matched_index = entry_idx;
            }
        }
    }

    if (matched_index != SWARM_CINEMA_INDEX_NONE) {
        void *config_raw = gEngineConfig;
        SwarmCinemaConfig *config = config_raw;

        config->anchor_actor_18 = (SwarmCinemaOpaqueHandle *)(uintptr_t)(u32)anchor_actor_addr;
        config->pending_level = (s32)target_level_id;
        config->pending_cinema_index = matched_index;
        config->cinema_pending = 1;
    }

    Boot_Update_0015(0, alloc_handle);
}

void *SwarmAi_Update_0080(s32 cinema_id) {
    void *cinema_flag_raw = kCoreTable_0030;
    const SwarmCinemaIntSlot *cinema_flag = cinema_flag_raw;
    SwarmCinemaDirHandle *alloc_handle;
    const SwarmOffsetTable *dir_table;
    s32 entry_count;
    void *config_raw;
    SwarmCinemaConfig *config;
    SwarmCinemaOpaqueHandle *result_handle;

    if (cinema_flag->value == 0) {
        return NULL;
    }

    alloc_handle = SwarmCinema_LoadDirectoryHandle();
    dir_table = (const SwarmOffsetTable *)(uintptr_t)(u32)gAiState_0044;
    entry_count = (s32)dir_table->count - 1;
    if ((alloc_handle != NULL) && (entry_count > 0)) {
        const SwarmCinemaDirectory *directory = alloc_handle->directory;
        s32 entry_idx;

        config_raw = gEngineConfig;
        config = config_raw;
        for (entry_idx = 0; entry_idx < entry_count; entry_idx++) {
            const SwarmCinemaDirEntry *entry = &directory->entries[entry_idx];

            if (entry->cinema_id == cinema_id) {
                if ((entry->flags_0c & SWARM_CINEMA_DIR_LEVEL_OVERRIDE_MASK) == 0U) {
                    config->pending_level = entry->level_id;
                } else {
                    config->pending_level = gActorState_0076;
                }
                config->pending_cinema_id = cinema_id;
                config->pending_cinema_index = entry_idx;
                config->cinema_pending = 1;
            }
        }
    }

    Boot_Update_0015(0, alloc_handle);

    /*
     * In MIPS asm this returns config->pending_level as an integer in $v0;
     * game_api.h declares void *(s32), so return it via an opaque handle.
     */
    config_raw = gEngineConfig;
    config = config_raw;
    result_handle = (SwarmCinemaOpaqueHandle *)(uintptr_t)(u32)config->pending_level;
    return result_handle;
}
