/* HUD/text layout configuration, scaled 16x16 RDP texture rectangle emission, tiled sprite blitters, and AI debug label helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/hud_text_layout_sprites.h"

static void AiPart04_EmitRdpCmd(u32 w0, u32 w1) {
    SwarmRdpCommand *dl_cmd = (SwarmRdpCommand *)(uintptr_t)gBootState_0044;

    gBootState_0044 += (u32)sizeof(SwarmRdpCommand);
    dl_cmd->w0 = w0;
    dl_cmd->w1 = w1;
}

static s32 AiPart04_ReadS32Global(const void *raw) {
    const SwarmS32Slot *slot = raw;

    return slot->value;
}

static u32 AiPart04_ReadU32Global(const void *raw) {
    const SwarmU32Slot *slot = raw;

    return slot->value;
}

static void AiPart04_WriteU32Global(void *raw, u32 value) {
    SwarmU32Slot *slot = raw;

    slot->value = value;
}

static f32 AiPart04_BitsToF32(s32 raw_bits) {
    AiPart04FloatBits conv;

    conv.bits = raw_bits;
    return conv.value;
}

void Ai_Get_0029(s32 top_r, s32 top_g, s32 top_b, s32 bot_r, s32 bot_g, s32 bot_b) {
    void *cfg_raw = gAiState_0046;
    HudTextLayoutSpritesConfigBlock *cfg = cfg_raw;

    cfg->top_r = top_r;
    cfg->top_g = top_g;
    cfg->top_b = top_b;
    cfg->bot_r = bot_r;
    cfg->bot_g = bot_g;
    cfg->bot_b = bot_b;
}

void Ai_Get_0030(f32 scale_x, f32 scale_y) {
    void *pair_raw = gAiState_0047;
    Vec2f *pair = pair_raw;

    pair->x = scale_x;
    pair->y = scale_y;
}

s32 Ai_Update_0031(void) {
    AudioMix_Update_0041();
    gAudioState_0018 = AI_PART04_AUDIO_STATE_MODE_ALT;
    return AI_PART04_AUDIO_STATE_MODE_ALT;
}

void Ai_Calc_0032(s32 texture_addr, f32 pos_x, f32 pos_y, s32 scale_x_bits, f32 scale_y) {
    f32 scale_x = AiPart04_BitsToF32(scale_x_bits);
    s32 dsdx = AI_PART04_TEXRECT_SCALE_ONE;
    s32 dtdy = AI_PART04_TEXRECT_SCALE_ONE;
    u32 lr_x;
    u32 lr_y;
    u32 ul_x;
    u32 ul_y;
    u32 texrect_w0;
    u32 texrect_w1;
    u32 dsdx_dtdy;

    if ((f64)scale_x != 0.0) {
        dsdx = (s32)((1.0f / scale_x) * (f32)AI_PART04_TEXRECT_SCALE_ONE);
    }
    if ((f64)scale_y != 0.0) {
        dtdy = (s32)((1.0f / scale_y) * (f32)AI_PART04_TEXRECT_SCALE_ONE);
    }

    lr_x = ((u32)(s32)((pos_x + (scale_x * AI_PART04_TILE_SIZE_F)) * AI_PART04_SUBPIXEL_SCALE_F)) & AI_PART04_TEXRECT_COORD_MASK;
    lr_y = ((u32)(s32)((pos_y + (scale_y * AI_PART04_TILE_SIZE_F)) * AI_PART04_SUBPIXEL_SCALE_F)) & AI_PART04_TEXRECT_COORD_MASK;
    ul_x = ((u32)(s32)(pos_x * AI_PART04_SUBPIXEL_SCALE_F)) & AI_PART04_TEXRECT_COORD_MASK;
    ul_y = ((u32)(s32)(pos_y * AI_PART04_SUBPIXEL_SCALE_F)) & AI_PART04_TEXRECT_COORD_MASK;

    texrect_w0 = AI_PART04_RDP_TEXRECT | (lr_x << 12) | lr_y;
    texrect_w1 = (ul_x << 12) | ul_y;
    dsdx_dtdy = ((u32)dsdx << 16) | ((u32)dtdy & 0xFFFFU);

    AiPart04_EmitRdpCmd(AI_PART04_RDP_SETTIMG_I16, (u32)texture_addr);
    AiPart04_EmitRdpCmd(AI_PART04_RDP_DL, (u32)(uintptr_t)kAiTable_0011);
    AiPart04_EmitRdpCmd(texrect_w0, texrect_w1);
    AiPart04_EmitRdpCmd(AI_PART04_RDP_RDPHALF_1, 0U);
    AiPart04_EmitRdpCmd(AI_PART04_RDP_RDPHALF_2, dsdx_dtdy);
}

void Ai_Update_0033(s32 text_ptr, s32 pos_x_bits, s32 pos_y_bits, s32 scale_x_bits,
                    s32 scale_y_bits, s32 draw_shadow, s32 alpha, s32 align_mode, s32 color_mode) {
    f32 pos_x = AiPart04_BitsToF32(pos_x_bits);
    f32 pos_y = AiPart04_BitsToF32(pos_y_bits);
    f32 scale_x = AiPart04_BitsToF32(scale_x_bits);

    if (draw_shadow != 0) {
        s32 shadow_alpha = (alpha * 3) / 4;

        Ai_Dispatch_0003(text_ptr, pos_x, pos_y, scale_x, scale_y_bits, 1,
                         shadow_alpha, align_mode, color_mode);
    }
    Ai_Dispatch_0003(text_ptr, pos_x, pos_y, scale_x, scale_y_bits, 0,
                     alpha, align_mode, color_mode);
}

s32 Ai_Update_0034(s32 sprite_id, s32 frame_index, s16 pos_x, s16 pos_y,
                   f32 scale_x, f32 scale_y, s32 use_scaling) {
    const HudTextLayoutSpritesRenderState *render_state = (const HudTextLayoutSpritesRenderState *)(uintptr_t)gCoreState_0112;
    u32 used_cmds = (gBootState_0044 - render_state->dl_start_addr) >> 3;
    u32 dl_capacity = AiPart04_ReadU32Global(kCoreTable_0034);
    void *sprite_handle;

    if ((dl_capacity - used_cmds) < AI_PART04_DL_MIN_REMAINING_CMDS) {
        return 0;
    }
    if (AiPart04_ReadS32Global(kWorldTable_0030) == 0) {
        return 0;
    }

    sprite_handle = RenderSet_Update_0033(gSceneRegistry, sprite_id, 0, 1);
    if (sprite_handle == NULL) {
        return 0;
    }

    Ai_Update_0013(sprite_handle, frame_index, pos_x, pos_y, scale_x, scale_y, use_scaling);
    Boot_Update_0015(0, sprite_handle);
    return 1;
}

void Ai_Update_0035(void) {
    void *sprite_handle;

    AiPart04_WriteU32Global(kAiTable_0008, 0U);
    sprite_handle = RenderSet_Update_0033(gSceneRegistry, AI_PART04_FONT_SPRITE_ID, 0, 1);
    if (sprite_handle != NULL) {
        HudTextLayoutSpritesSpriteHandle *handle = sprite_handle;
        HudTextLayoutSpritesSpriteSheet *sheet = handle->sheet;
        s32 frame_index = AI_PART04_FONT_CACHE_FRAME_INDEX % (s32)sheet->frame_count;
        const HudTextLayoutSpritesSpriteEntry *entry = &sheet->entries[frame_index];
        void *sheet_raw = sheet;
        u8 *sheet_bytes = sheet_raw;
        void *frame_raw = &sheet_bytes[entry->data_offset];
        const void *pixel_src = NULL;
        void *cache_dst = &gAiState_0030;

        if (frame_raw != NULL) {
            HudTextLayoutSpritesSpriteFrameHeader *frame = frame_raw;
            void *tile_raw = frame->tile_data;
            HudTextLayoutSpritesSpriteTileHeader *tile = tile_raw;

            pixel_src = tile->pixels;
        }

        memcpy(cache_dst, pixel_src, AI_PART04_FONT_CACHE_SIZE);
        Boot_Update_0015(0, sprite_handle);
        AiPart04_WriteU32Global(kAiTable_0008, (u32)(uintptr_t)&gAiState_0030);
    }
}

s32 Ai_Get_0036(void) {
    return AiPart04_ReadS32Global(kAiTable_0008);
}

void Ai_Update_0037(void *frame_raw, s32 pos_x, s16 pos_y) {
    HudTextLayoutSpritesSpriteFrameHeader *frame = frame_raw;
    u8 *cursor = frame->tile_data;
    s16 draw_y = pos_y;
    u32 tile_h = 0U;
    u32 row;
    u32 col;

    for (row = 0U; row < (u32)frame->tile_rows; row++) {
        s32 draw_x = (s32)(s16)pos_x;

        for (col = 0U; col < (u32)frame->tile_cols; col++) {
            void *tile_raw = cursor;
            HudTextLayoutSpritesSpriteTileHeader *tile = tile_raw;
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

void Ai_Update_0038(void *frame_raw, f32 pos_x, f32 pos_y, f32 scale_x, f32 scale_y) {
    HudTextLayoutSpritesSpriteFrameHeader *frame = frame_raw;
    u8 *cursor = frame->tile_data;
    f32 draw_y = pos_y;
    u32 tile_h = 0U;
    u32 row;
    u32 col;

    for (row = 0U; row < (u32)frame->tile_rows; row++) {
        f32 draw_x = pos_x;

        for (col = 0U; col < (u32)frame->tile_cols; col++) {
            void *tile_raw = cursor;
            HudTextLayoutSpritesSpriteTileHeader *tile = tile_raw;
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
}

void Ai_Update_0039(void *frame_raw, s32 pos_x, s16 pos_y) {
    HudTextLayoutSpritesSpriteFrameHeader *frame = frame_raw;
    u8 *cursor = frame->tile_data;
    s16 draw_y = pos_y;
    u32 tile_h = 0U;
    u32 row;
    u32 col;

    for (row = 0U; row < (u32)frame->tile_rows; row++) {
        s32 draw_x = (s32)(s16)pos_x;

        for (col = 0U; col < (u32)frame->tile_cols; col++) {
            void *tile_raw = cursor;
            HudTextLayoutSpritesSpriteTileHeader *tile = tile_raw;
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

void Ai_Update_0040(void *frame_raw, f32 pos_x, f32 pos_y, f32 scale_x, f32 scale_y) {
    HudTextLayoutSpritesSpriteFrameHeader *frame = frame_raw;
    u8 *cursor = frame->tile_data;
    f32 draw_y = pos_y;
    u32 tile_h = 0U;
    u32 row;
    u32 col;

    for (row = 0U; row < (u32)frame->tile_rows; row++) {
        f32 draw_x = pos_x;

        for (col = 0U; col < (u32)frame->tile_cols; col++) {
            void *tile_raw = cursor;
            HudTextLayoutSpritesSpriteTileHeader *tile = tile_raw;
            u32 tile_w = tile->width;

            tile_h = tile->height;
            Ai_Calc_0012((s32)(uintptr_t)tile->pixels, draw_x, draw_y,
                         (s32)tile_w, (s32)tile_h, scale_x, scale_y);
            cursor = &tile->pixels[(tile_w * tile_h) >> 1];
            draw_x += (f32)tile_w * scale_x;
        }
        draw_y += (f32)tile_h * scale_y;
    }
}

void Ai_Get_0041(void *unused_ctx, const void *pairs_raw, s32 pair_count, void *table_raw) {
    const HudTextLayoutSpritesMapPair *pairs = pairs_raw;
    u8 *lookup_table = table_raw;
    s32 i;

    (void)unused_ctx;
    for (i = AI_PART04_LUT_LAST_INDEX; i >= 0; i--) {
        lookup_table[i] = AI_PART04_LUT_NONE;
    }
    for (i = 0; i < pair_count; i++) {
        lookup_table[pairs[i].index] = pairs[i].value;
    }
}

s32 Ai_Get_0042(s32 ai_mode) {
    const char *label;

    switch (ai_mode) {
        case 0:
            label = "Patr";
            break;
        case 1:
            label = "Attk";
            break;
        case 2:
            label = "Flee";
            break;
        default:
            label = "????";
            break;
    }
    return (s32)(uintptr_t)label;
}

s32 Ai_Update_0043(s32 pos_x, s32 pos_y, f32 scale) {
    char text_buf[AI_PART04_TIMINGS_BUF_SIZE];

    sprintf(text_buf, "TIMINGS- not enabled");
    Ai_Update_0004((s32)(uintptr_t)text_buf, pos_x, pos_y,
                   AI_PART04_TIMINGS_TEXT_ALPHA, 0, 0, scale, scale);
    return pos_y + gAudioState_0017;
}

void Ai_Get_0044(void *table_raw, s32 entry_value) {
    s32 *entries = table_raw;
    s32 i;

    for (i = 0; i < AI_PART04_SINGLE_ENTRY_COUNT; i++) {
        entries[i] = entry_value;
    }
}
