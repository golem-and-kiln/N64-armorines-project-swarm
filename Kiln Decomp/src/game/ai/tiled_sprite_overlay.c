/* Tiled 2D sprite rendering, sprite sheet frame/dimension queries, overlay channel controls, and RDP solid fill helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/tiled_sprite_overlay.h"

static void AiPart03_EmitRdpCmd(u32 w0, u32 w1) {
    SwarmRdpCommand *dl_cmd = (SwarmRdpCommand *)(uintptr_t)gBootState_0044;

    gBootState_0044 += (u32)sizeof(SwarmRdpCommand);
    dl_cmd->w0 = w0;
    dl_cmd->w1 = w1;
}

static s32 AiPart03_IsSceneReady(void) {
    void *ready_raw = kWorldTable_0030;
    const SwarmS32Slot *ready_slot = ready_raw;

    return ready_slot->value;
}

void Ai_Update_0013(void *sprite_handle, s32 frame_index, s16 pos_x, s16 pos_y,
                    f32 scale_x, f32 scale_y, s32 use_scaling) {
    void *frame_raw = NULL;
    u8 is_compact_format = 0U;

    AiPart03_EmitRdpCmd(AI_PART03_RDP_PIPESYNC, 0U);
    if (sprite_handle == NULL) {
        return;
    }

    Ai_Get_0024(sprite_handle, frame_index, &frame_raw, &is_compact_format);
    if (frame_raw == NULL) {
        return;
    }

    {
        AiSpriteFrameHeader *frame = frame_raw;
        u8 *cursor = frame->tile_data;
        u32 row;
        u32 col;
        u32 tile_h = 0U;

        if (is_compact_format != 0U) {
            if (use_scaling != 0) {
                f32 draw_y = (f32)pos_y;

                for (row = 0U; row < (u32)frame->tile_rows; row++) {
                    f32 draw_x = (f32)pos_x;

                    for (col = 0U; col < (u32)frame->tile_cols; col++) {
                        void *tile_raw = cursor;
                        AiSpriteTileHeader *tile = tile_raw;
                        u32 tile_w = tile->width;

                        tile_h = tile->height;
                        Ai_Calc_0012((s32)(uintptr_t)tile->pixels, draw_x, draw_y,
                                     (s32)tile_w, (s32)tile_h, scale_x, scale_y);
                        cursor = &tile->pixels[(tile_w * tile_h) >> 1];
                        draw_x += (f32)tile_w * scale_x;
                    }
                    draw_y += (f32)tile_h * scale_y;
                }
            } else {
                s16 draw_y = pos_y;

                for (row = 0U; row < (u32)frame->tile_rows; row++) {
                    s32 draw_x = (s32)pos_x;

                    for (col = 0U; col < (u32)frame->tile_cols; col++) {
                        void *tile_raw = cursor;
                        AiSpriteTileHeader *tile = tile_raw;
                        u32 tile_w = tile->width;

                        tile_h = tile->height;
                        Ai_Get_0011((s32)(uintptr_t)tile->pixels, draw_x, (s32)draw_y,
                                    (s32)tile_w, (s32)tile_h);
                        draw_x += (s32)tile_w;
                        cursor = &tile->pixels[(tile_w * tile_h) >> 1];
                    }
                    draw_y = (s16)(draw_y + (s16)tile_h);
                }
            }
        } else if (use_scaling != 0) {
            f32 draw_y = (f32)pos_y;

            for (row = 0U; row < (u32)frame->tile_rows; row++) {
                f32 draw_x = (f32)pos_x;

                for (col = 0U; col < (u32)frame->tile_cols; col++) {
                    void *tile_raw = cursor;
                    AiSpriteTileHeader *tile = tile_raw;
                    u32 tile_w = tile->width;
                    u32 pixel_count;
                    u8 *mask_pixels;

                    tile_h = tile->height;
                    pixel_count = tile_w * tile_h;
                    mask_pixels = &tile->pixels[pixel_count * 2U];
                    Ai_Calc_0008((s32)(uintptr_t)tile->pixels, (s32)(uintptr_t)mask_pixels,
                                 draw_x, draw_y, (s32)tile_w, (s32)tile_h, scale_x, scale_y);
                    cursor = &tile->pixels[(pixel_count * 2U) + (pixel_count >> 1)];
                    draw_x += (f32)tile_w * scale_x;
                }
                draw_y += (f32)tile_h * scale_y;
            }
        } else {
            s16 draw_y = pos_y;

            for (row = 0U; row < (u32)frame->tile_rows; row++) {
                s32 draw_x = (s32)pos_x;

                for (col = 0U; col < (u32)frame->tile_cols; col++) {
                    void *tile_raw = cursor;
                    AiSpriteTileHeader *tile = tile_raw;
                    u32 tile_w = tile->width;
                    u32 pixel_count;
                    u8 *mask_pixels;

                    tile_h = tile->height;
                    pixel_count = tile_w * tile_h;
                    mask_pixels = &tile->pixels[pixel_count * 2U];
                    Ai_Get_0007((s32)(uintptr_t)tile->pixels, (s32)(uintptr_t)mask_pixels,
                                draw_x, (s32)draw_y, (s32)tile_w, (s32)tile_h);
                    draw_x += (s32)tile_w;
                    cursor = &tile->pixels[(pixel_count * 2U) + (pixel_count >> 1)];
                }
                draw_y = (s16)(draw_y + (s16)tile_h);
            }
        }

        Boot_Update_0020(NULL, sprite_handle);
    }
}

void Ai_Get_0014(void *channel_raw, s16 pos_x, s16 pos_y) {
    AiOverlayChannel *channel = channel_raw;

    channel->pos_x = (f32)pos_x;
    channel->active_id = -1;
    channel->state_flag = 0;
    channel->mode = 0;
    channel->pos_y = (f32)pos_y;
}

void Ai_Update_0015(void *channel_raw, void *script_data) {
    AiOverlayChannel *channel = channel_raw;

    channel->script_addr = (u32)(uintptr_t)script_data;
    channel->mode = AI_PART03_CHANNEL_MODE_ACTIVE;
    AudioMix_Calc_0035((s32)(uintptr_t)channel);
}

void Ai_Update_0016(void *pair_raw, s32 primary_value, s32 secondary_value) {
    AiOverlayPair *pair = pair_raw;

    pair->primary.primary_value = primary_value;
    pair->primary.secondary_value = secondary_value;
    pair->primary.counter = AI_PART03_CHANNEL_DEFAULT_COUNTER;
    Ai_Update_0015(&pair->primary, kAiTable_0009);
}

void Ai_Update_0017(void *pair_raw, s32 primary_value, s32 secondary_value) {
    AiOverlayPair *pair = pair_raw;

    pair->secondary.primary_value = primary_value;
    pair->secondary.secondary_value = secondary_value;
    pair->secondary.counter = AI_PART03_CHANNEL_DEFAULT_COUNTER;
    Ai_Update_0015(&pair->secondary, kAiTable_0010);
}

void Ai_Stub_0018(void *pair_raw, s32 counter) {
    AiOverlayPair *pair = pair_raw;

    pair->primary.counter = counter;
}

void Ai_Stub_0019(void *pair_raw, s32 counter) {
    AiOverlayPair *pair = pair_raw;

    pair->secondary.counter = counter;
}

void Ai_Stub_0020(void *pair_raw) {
    AiOverlayPair *pair = pair_raw;

    pair->primary.primary_value = 0;
}

void Ai_Stub_0021(void *pair_raw) {
    AiOverlayPair *pair = pair_raw;

    pair->secondary.primary_value = 0;
}

void Ai_Stub_0022(void) {
}

s32 Ai_Update_0023(s32 sprite_id) {
    if (AiPart03_IsSceneReady() != 0) {
        void *handle = RenderSet_Update_0033(gSceneRegistry, sprite_id,
                                             AI_PART03_SCENE_LOAD_FLAG_DIRECT, 1);

        return (s32)(uintptr_t)handle;
    }
    return 0;
}

void Ai_Get_0024(void *sprite_handle_raw, s32 frame_index, void *out_frame_raw, void *out_format_raw) {
    void **out_frame = out_frame_raw;
    u8 *out_format = out_format_raw;

    *out_frame = NULL;
    if (sprite_handle_raw != NULL) {
        AiSpriteHandle *handle = sprite_handle_raw;
        AiSpriteSheet *sheet = handle->sheet;
        s32 wrapped_index = frame_index % (s32)sheet->frame_count;
        const AiSpriteEntry *entry = &sheet->entries[wrapped_index];
        void *sheet_raw = sheet;
        u8 *sheet_bytes = sheet_raw;

        *out_format = entry->format_flag;
        *out_frame = &sheet_bytes[entry->data_offset];
    }
}

void Ai_Update_0025(s32 sprite_id, s32 frame_index, void *out_width_raw, void *out_height_raw) {
    if (AiPart03_IsSceneReady() != 0) {
        void *sprite_handle = RenderSet_Update_0033(gSceneRegistry, sprite_id,
                                                    AI_PART03_SCENE_LOAD_FLAG_DEFAULT, 1);

        if (sprite_handle != NULL) {
            void *frame_raw = NULL;
            u8 format_flag = 0U;
            const AiSpriteFrameHeader *frame;
            s32 *out_width = out_width_raw;
            s32 *out_height = out_height_raw;

            Ai_Get_0024(sprite_handle, frame_index, &frame_raw, &format_flag);
            frame = frame_raw;
            *out_width = (s32)frame->width;
            *out_height = (s32)frame->height;
            Boot_Update_0015(0, sprite_handle);
        }
    }
}

s16 Ai_Update_0026(s32 sprite_id) {
    s16 frame_count = 0;

    if (AiPart03_IsSceneReady() != 0) {
        void *sprite_handle_raw = RenderSet_Update_0033(gSceneRegistry, sprite_id,
                                                        AI_PART03_SCENE_LOAD_FLAG_DEFAULT, 1);

        if (sprite_handle_raw != NULL) {
            const AiSpriteHandle *handle = sprite_handle_raw;

            frame_count = handle->sheet->frame_count;
            Boot_Update_0015(0, sprite_handle_raw);
        }
    }
    return frame_count;
}

void Ai_Update_0027(void) {
    AiPart03_EmitRdpCmd(AI_PART03_RDP_PIPESYNC, 0U);
    AiPart03_EmitRdpCmd(AI_PART03_RDP_SETOTHERMODE_CYC, 0U);
    Boot_Get_0063(AI_PART03_RENDER_MODE_FILL);
    Boot_Get_0062(AI_PART03_COMBINE_MODE_FILL);
}

void Ai_Get_0028(s32 ulx, s32 uly, s32 lrx, s32 lry, u8 red, u8 green, u8 blue, u8 alpha) {
    u32 rgba;
    u32 rect_w0;
    u32 rect_w1;

    AiPart03_EmitRdpCmd(AI_PART03_RDP_PIPESYNC, 0U);

    rgba = ((u32)red << 24) |
           ((u32)green << 16) |
           ((u32)blue << 8) |
           (u32)alpha;
    AiPart03_EmitRdpCmd(AI_PART03_RDP_SETPRIMCOLOR_FULL, rgba);

    if (lrx < 0) {
        lrx = 0;
    }
    if (lry < 0) {
        lry = 0;
    }
    if (ulx < 0) {
        ulx = 0;
    }
    if (uly < 0) {
        uly = 0;
    }

    rect_w0 = AI_PART03_RDP_FILLRECT |
              (((u32)lrx & AI_PART03_RDP_COORD_MASK) << 14) |
              (((u32)lry & AI_PART03_RDP_COORD_MASK) << 2);
    rect_w1 = (((u32)ulx & AI_PART03_RDP_COORD_MASK) << 14) |
              (((u32)uly & AI_PART03_RDP_COORD_MASK) << 2);
    AiPart03_EmitRdpCmd(rect_w0, rect_w1);
}
