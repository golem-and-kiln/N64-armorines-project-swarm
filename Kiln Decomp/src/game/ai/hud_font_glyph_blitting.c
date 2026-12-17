/* 2D HUD font/glyph rendering, centered and shadowed text dispatch, RDP 2D sprite mode setup, and dual-tile RGBA16+I4 blitting. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/hud_font_glyph_blitting.h"

static void AiPart01_EmitRdpCmd(u32 w0, u32 w1) {
    SwarmRdpCommand *dl_cmd = (SwarmRdpCommand *)(uintptr_t)gBootState_0044;

    gBootState_0044 += (u32)sizeof(SwarmRdpCommand);
    dl_cmd->w0 = w0;
    dl_cmd->w1 = w1;
}

static s32 AiPart01_ReadS32Global(const void *raw) {
    const SwarmS32Slot *slot = raw;

    return slot->value;
}

static f32 AiPart01_BitsToF32(s32 raw_bits) {
    AiPart01FloatBits conv;

    conv.bits = raw_bits;
    return conv.value;
}

static s32 AiPart01_F32ToBits(f32 value) {
    AiPart01FloatBits conv;

    conv.value = value;
    return conv.bits;
}

static void AiPart01_EmitTextColors(const HudFontGlyphBlittingTextState *text_state, s32 alpha) {
    u32 env_rgba = (((u32)text_state->env_r & 0xFFU) << 24) |
                   (((u32)text_state->env_g & 0xFFU) << 16) |
                   (((u32)text_state->env_b & 0xFFU) << 8) |
                   ((u32)alpha & 0xFFU);
    u32 prim_rgba = (((u32)text_state->prim_r & 0xFFU) << 24) |
                    (((u32)text_state->prim_g & 0xFFU) << 16) |
                    (((u32)text_state->prim_b & 0xFFU) << 8) |
                    0xFFU;

    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETENVCOLOR, env_rgba);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETPRIMCOLOR, prim_rgba);
}

static void AiPart01_EmitLoadBlock(s32 words_per_row, s32 lrs) {
    s32 dxt_numerator = AI_PART01_LOADBLOCK_DXT_UNIT;
    u32 dxt_field;
    u32 lrs_field;

    if (words_per_row > 0) {
        dxt_numerator = words_per_row + (AI_PART01_LOADBLOCK_DXT_UNIT - 1);
    }
    if (lrs > AI_PART01_LOADBLOCK_MAX_LRS) {
        lrs = AI_PART01_LOADBLOCK_MAX_LRS;
    }

    lrs_field = (((u32)lrs & AI_PART01_COORD_MASK) << 12) | AI_PART01_RDP_TILE7_SHIFTED;
    if (words_per_row > 0) {
        dxt_field = (u32)(dxt_numerator / words_per_row) & AI_PART01_COORD_MASK;
    } else {
        dxt_field = (u32)dxt_numerator & AI_PART01_COORD_MASK;
    }

    AiPart01_EmitRdpCmd(AI_PART01_RDP_LOADBLOCK, lrs_field | dxt_field);
}

void Ai_Update_0001(void) {
    s32 texture_addr = Ai_Get_0036();

    if (texture_addr == 0) {
        return;
    }

    gAudioState_0018 = AI_PART01_DEFAULT_FONT_STYLE;
    gAudioState_0016 = AI_PART01_DEFAULT_FONT_TYPE;

    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTIMG_I16, (u32)texture_addr);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILE_I16_T100, AI_PART01_GLYPH_LOADTILE_W1);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_LOADSYNC, 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_LOADBLOCK, AI_PART01_GLYPH_LOADBLOCK_W1);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_PIPESYNC, 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILE_I4_T300, AI_PART01_GLYPH_TILE_W1);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILESIZE, AI_PART01_GLYPH_TILESIZE_16X8);
}

void Ai_Calc_0002(s32 texture_addr, f32 pos_x, f32 pos_y, s32 scale_x_bits, f32 scale_y) {
    f32 scale_x = AiPart01_BitsToF32(scale_x_bits);
    s32 dsdx = AI_PART01_TEXRECT_SCALE_ONE;
    s32 dtdy = AI_PART01_TEXRECT_SCALE_ONE;
    u32 lr_x;
    u32 lr_y;
    u32 ul_x;
    u32 ul_y;
    u32 texrect_w0;
    u32 texrect_w1;
    u32 dsdx_dtdy;

    if ((f64)scale_x != 0.0) {
        dsdx = (s32)((1.0f / scale_x) * (f32)AI_PART01_TEXRECT_SCALE_ONE);
    }
    if ((f64)scale_y != 0.0) {
        dtdy = (s32)((1.0f / scale_y) * (f32)AI_PART01_TEXRECT_SCALE_ONE);
    }

    lr_x = ((u32)(s32)((pos_x + (scale_x * AI_PART01_GLYPH_WIDTH_F)) * AI_PART01_SUBPIXEL_SCALE_F)) & AI_PART01_COORD_MASK;
    lr_y = ((u32)(s32)((pos_y + (scale_y * AI_PART01_GLYPH_HEIGHT_F)) * AI_PART01_SUBPIXEL_SCALE_F)) & AI_PART01_COORD_MASK;
    ul_x = ((u32)(s32)(pos_x * AI_PART01_SUBPIXEL_SCALE_F)) & AI_PART01_COORD_MASK;
    ul_y = ((u32)(s32)(pos_y * AI_PART01_SUBPIXEL_SCALE_F)) & AI_PART01_COORD_MASK;

    texrect_w0 = AI_PART01_RDP_TEXRECT | (lr_x << 12) | lr_y;
    texrect_w1 = (ul_x << 12) | ul_y;
    dsdx_dtdy = ((u32)dsdx << 16) | ((u32)dtdy & 0xFFFFU);

    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTIMG_I16, (u32)texture_addr);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILE_I16_T000, AI_PART01_GLYPH_LOADTILE_ALT_W1);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_LOADSYNC, 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_LOADBLOCK, AI_PART01_GLYPH_LOADBLOCK_W1);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_PIPESYNC, 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILE_I4_T200, AI_PART01_GLYPH_TILE_ALT_W1);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILESIZE, AI_PART01_GLYPH_TILESIZE_16X8);
    AiPart01_EmitRdpCmd(texrect_w0, texrect_w1);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_RDPHALF_1, 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_RDPHALF_2, dsdx_dtdy);
}

s32 Ai_Dispatch_0003(s32 text_addr, f32 pos_x, f32 pos_y, f32 scale_x,
                     s32 scale_y_bits, s32 is_shadow, s32 alpha,
                     s32 font_style, s32 max_chars) {
    void *state_raw = gAiState_0045;
    const HudFontGlyphBlittingTextState *text_state = state_raw;
    void *lut_a_raw = &gAiState_0048;
    const u8 *glyph_lut_a = lut_a_raw;
    void *lut_b_raw = &gAiState_0049;
    const u8 *glyph_lut_b = lut_b_raw;
    f32 scale_y = AiPart01_BitsToF32(scale_y_bits);
    s32 is_special_font = 0;
    s32 chars_drawn = 0;
    s32 sprite_id;
    void *sprite_handle;

    AiPart01_EmitRdpCmd(AI_PART01_RDP_PIPESYNC, 0U);

    if (is_shadow != 0) {
        s32 screen_w = AiPart01_ReadS32Global(kAnimTable_0016);
        s32 screen_h = AiPart01_ReadS32Global(kAnimTable_0017);
        s32 offset_x = text_state->shadow_offset_x * (screen_w / AI_PART01_BASE_SCREEN_W);
        s32 offset_y = text_state->shadow_offset_y * (screen_h / AI_PART01_BASE_SCREEN_H);

        AiPart01_EmitRdpCmd(AI_PART01_RDP_SETENVCOLOR, (u32)alpha & 0xFFU);
        AiPart01_EmitRdpCmd(AI_PART01_RDP_SETPRIMCOLOR, 0xFFU);
        pos_x += (f32)offset_x;
        pos_y += (f32)offset_y;
    } else {
        AiPart01_EmitTextColors(text_state, alpha);
    }

    switch (font_style) {
        case 0:
            sprite_id = 2;
            break;
        case 1:
            sprite_id = 1;
            is_special_font = 1;
            break;
        case 3:
            sprite_id = 7;
            break;
        case 4:
            sprite_id = 5;
            break;
        case 2:
        case 5:
        case 6:
        default:
            sprite_id = 6;
            break;
    }

    sprite_handle = RenderSet_Update_0033(gSceneRegistry, sprite_id, AI_PART01_SPRITE_FLAG_FONT, 1);
    if (sprite_handle == NULL) {
        return 0;
    }

    if (text_addr != 0) {
        const HudFontGlyphBlittingTextBuffer *text_buf = (const HudFontGlyphBlittingTextBuffer *)(uintptr_t)text_addr;
        const u8 *cursor = text_buf->bytes;
        s16 draw_y = (s16)(s32)pos_y;

        while (*cursor != 0U) {
            u8 ch = *cursor;
            u8 next_ch;
            u8 glyph_id;
            f32 glyph_scale_x = scale_x;
            f32 glyph_scale_y = scale_y;
            f32 advance_width;

            if (ch == AI_PART01_CHAR_NEWLINE) {
                break;
            }
            chars_drawn++;
            next_ch = cursor[1];
            if (chars_drawn > max_chars) {
                break;
            }

            switch (font_style) {
                case 0: {
                    f32 base_width;
                    s32 base_width_bits;

                    glyph_id = glyph_lut_b[ch];
                    (void)MissionScript_Get_0006(gAudioState_0016);
                    base_width = (f32)MissionScript_Get_0005(gAudioState_0016);
                    base_width_bits = AiPart01_F32ToBits(base_width);
                    advance_width = MissionScript_Calc_0016((s32)ch, next_ch,
                                                            base_width_bits, base_width_bits);
                    break;
                }
                case 3:
                case 4:
                    glyph_id = (ch == AI_PART01_GLYPH_NONE) ? AI_PART01_GLYPH_NONE : ch;
                    advance_width = (f32)MissionScript_Get_0005(gAudioState_0016);
                    (void)MissionScript_Get_0006(gAudioState_0016);
                    break;
                case 1:
                case 2:
                case 5:
                case 6:
                default:
                    glyph_id = glyph_lut_a[ch];
                    advance_width = (f32)MissionScript_Get_0005(gAudioState_0016);
                    (void)MissionScript_Get_0006(gAudioState_0016);
                    break;
            }

            if ((is_special_font != 0) &&
                ((glyph_id == AI_PART01_SPECIAL_GLYPH_A) ||
                 (glyph_id == AI_PART01_SPECIAL_GLYPH_B) ||
                 (glyph_id == AI_PART01_SPECIAL_GLYPH_C))) {
                s32 screen_w = AiPart01_ReadS32Global(kAnimTable_0016);
                s32 screen_h = AiPart01_ReadS32Global(kAnimTable_0017);

                glyph_scale_x = (f32)((f64)screen_w * AI_PART01_INV_BASE_SCREEN_W_D);
                glyph_scale_y = (f32)((f64)screen_h * AI_PART01_INV_BASE_SCREEN_H_D);
            }

            if (glyph_id != AI_PART01_GLYPH_NONE) {
                Ai_Update_0013(sprite_handle, (s32)glyph_id, (s16)(s32)pos_x, draw_y,
                               glyph_scale_x, glyph_scale_y, 1);
            }

            pos_x += advance_width * glyph_scale_x;
            cursor++;
        }
    }

    Boot_Update_0015(0, sprite_handle);
    return 0;
}

void Ai_Update_0004(s32 text_addr, s32 pos_x, s32 pos_y, s32 alpha,
                    s32 center_x, s32 draw_shadow, f32 scale_x, f32 scale_y) {
    void *state_raw = gAiState_0045;
    const HudFontGlyphBlittingTextState *text_state = state_raw;
    HudFontGlyphBlittingTextBuffer *text_buf = (HudFontGlyphBlittingTextBuffer *)(uintptr_t)text_addr;
    void *text_ptr = text_buf;
    s32 text_len;
    s32 reveal_pct;
    s32 max_chars;
    f32 final_scale_x;
    f32 final_scale_y;
    s32 final_scale_y_bits;
    f32 draw_x;
    f32 draw_y;
    s32 font_style;

    if (center_x != 0) {
        f32 base_width = (f32)MissionScript_Get_0005(gAudioState_0016);
        f32 scaled_width = text_state->scale_x * scale_x * base_width;
        f32 measured_width = MissionScript_Update_0017(text_ptr,
                                                       AiPart01_F32ToBits(scaled_width),
                                                       AiPart01_F32ToBits(base_width));
        f32 max_width = (f32)(AiPart01_ReadS32Global(kAnimTable_0016) - AI_PART01_TEXT_MARGIN_X);

        if (measured_width > max_width) {
            f32 fit_ratio = max_width / measured_width;

            scale_x *= fit_ratio;
            measured_width *= fit_ratio;
        }
        pos_x -= (s32)((f64)measured_width * AI_PART01_HALF_SCALE_D);
    }

    AiPart01_EmitRdpCmd(AI_PART01_RDP_PIPESYNC, 0U);
    AiPart01_EmitTextColors(text_state, alpha);

    text_len = MissionScript_Get_0018(text_ptr);
    reveal_pct = AiPart01_ReadS32Global(kAiTable_0007);
    max_chars = (text_len * reveal_pct) / 100;

    final_scale_x = text_state->scale_x * scale_x;
    final_scale_y = text_state->scale_y * scale_y;
    final_scale_y_bits = AiPart01_F32ToBits(final_scale_y);
    draw_x = (f32)pos_x;
    draw_y = (f32)pos_y;
    font_style = gAudioState_0018;

    if (draw_shadow != 0) {
        s32 shadow_alpha = (alpha * 3) / 4;

        Ai_Dispatch_0003(text_addr, draw_x, draw_y, final_scale_x,
                         final_scale_y_bits, 1, shadow_alpha, font_style, max_chars);
    }
    Ai_Dispatch_0003(text_addr, draw_x, draw_y, final_scale_x,
                     final_scale_y_bits, 0, alpha, font_style, max_chars);
}

void Ai_Update_0005(s32 alpha) {
    s32 key_level;
    u32 key_12;
    u32 key_8;

    AiPart01_EmitRdpCmd(AI_PART01_RDP_PIPESYNC, 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_OTHERMODE_CYC, AI_PART01_RDP_CYC_2CYCLE);
    Boot_Get_0062(AI_PART01_COMBINE_MODE_KEYED);
    (void)Boot_Get_0063(AI_PART01_RENDER_MODE_2D);

    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETENVCOLOR, (u32)alpha | AI_PART01_RDP_ENV_RGB_WHITE);

    key_level = 0xFF - alpha;
    if (key_level < AI_PART01_KEY_LEVEL_MIN) {
        key_level = AI_PART01_KEY_LEVEL_MIN;
    }

    key_12 = (u32)key_level & AI_PART01_COORD_MASK;
    key_8 = (u32)key_level & 0xFFU;

    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETKEYR, (key_12 << 16) | (key_8 << 8) | key_8);
    AiPart01_EmitRdpCmd((key_12 << 12) | AI_PART01_RDP_SETKEYGB_BASE,
                        (key_8 << 24) | (key_8 << 16) | AI_PART01_RDP_KEYGB_WIDTH_LO);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_TEXTURE_ENABLE, AI_PART01_RDP_TEX_SCALE_HALF);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_OTHERMODE_TLUT, 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_OTHERMODE_PERSP, 0U);
}

void Ai_Update_0006(s32 alpha) {
    s32 filter_enabled;

    AiPart01_EmitRdpCmd(AI_PART01_RDP_PIPESYNC, 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_OTHERMODE_CYC, AI_PART01_RDP_CYC_2CYCLE);
    Boot_Get_0062(AI_PART01_COMBINE_MODE_SPRITE);
    (void)Boot_Get_0063(AI_PART01_RENDER_MODE_2D);

    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETENVCOLOR, (u32)alpha | AI_PART01_RDP_ENV_RGB_WHITE);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_TEXTURE_ENABLE, AI_PART01_RDP_TEX_SCALE_HALF);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_OTHERMODE_TLUT, 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_OTHERMODE_PERSP, 0U);

    filter_enabled = AiPart01_ReadS32Global(kActorTable_0052);
    if (filter_enabled == 0) {
        AiPart01_EmitRdpCmd(AI_PART01_RDP_OTHERMODE_TFILT, 0U);
    } else {
        AiPart01_EmitRdpCmd(AI_PART01_RDP_OTHERMODE_TFILT, AI_PART01_RDP_TF_BILERP);
    }
}

void Ai_Get_0007(s32 color_tex_addr, s32 mask_tex_addr, s32 pos_x, s32 pos_y,
                 s32 width, s32 height) {
    s32 pixel_count = width * height;
    s32 mask_words_per_row = width / 16;
    s32 color_words_per_row = width / 4;
    s32 mask_line = ((width >> 1) + 7) >> 3;
    s32 color_line = ((width * 2) + 7) >> 3;
    u32 tile_lrs_field = (((u32)((width - 1) * 4)) & AI_PART01_COORD_MASK) << 12;
    u32 tile_lrt_field = ((u32)((height - 1) * 4)) & AI_PART01_COORD_MASK;
    u32 tile_size_w1 = tile_lrs_field | tile_lrt_field;
    u32 lr_x = ((u32)((pos_x + width) * 4)) & AI_PART01_COORD_MASK;
    u32 lr_y = ((u32)((pos_y + height) * 4)) & AI_PART01_COORD_MASK;
    u32 ul_x = ((u32)(pos_x * 4)) & AI_PART01_COORD_MASK;
    u32 ul_y = ((u32)(pos_y * 4)) & AI_PART01_COORD_MASK;

    /* Load 4-bit intensity mask texture into TMEM at 0x100. */
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTIMG_I16, (u32)mask_tex_addr);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILE_I16_T100, AI_PART01_RDP_TILE7_SHIFTED);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_LOADSYNC, 0U);
    AiPart01_EmitLoadBlock(mask_words_per_row, ((pixel_count + 3) >> 2) - 1);

    AiPart01_EmitRdpCmd(AI_PART01_RDP_PIPESYNC, 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILE_I4_T100 | (((u32)mask_line & AI_PART01_LINE_MASK) << 9), 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILESIZE, tile_size_w1);

    /* Load 16-bit RGBA color texture into TMEM at 0x000. */
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTIMG_RGBA16, (u32)color_tex_addr);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILE_RGBA16, AI_PART01_RDP_TILE7_SHIFTED);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_LOADSYNC, 0U);
    AiPart01_EmitLoadBlock(color_words_per_row, pixel_count - 1);

    /* Configure render tile 0 (RGBA16 color) and tile 1 (I4 mask), then blit. */
    AiPart01_EmitRdpCmd(AI_PART01_RDP_PIPESYNC, 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILE_RGBA16 | (((u32)color_line & AI_PART01_LINE_MASK) << 9), 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILESIZE, tile_size_w1);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILE_I4_T100 | (((u32)mask_words_per_row & AI_PART01_LINE_MASK) << 9),
                        AI_PART01_RDP_TILE1_SHIFTED);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_SETTILESIZE, AI_PART01_RDP_TILE1_SHIFTED | tile_size_w1);

    AiPart01_EmitRdpCmd(AI_PART01_RDP_TEXRECT | (lr_x << 12) | lr_y, (ul_x << 12) | ul_y);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_RDPHALF_1, 0U);
    AiPart01_EmitRdpCmd(AI_PART01_RDP_RDPHALF_2, AI_PART01_RDP_DSDX_DTDY_ONE);
}
