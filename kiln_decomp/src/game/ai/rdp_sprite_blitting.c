/* N64 RDP 2D sprite blitting routines for scaled, wrapped, cropped, and single-tile I4/RGBA16 textured rectangles. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/rdp_sprite_blitting.h"

static void AiPart02_EmitRdpCmd(u32 w0, u32 w1) {
    SwarmRdpCommand *dl_cmd = (SwarmRdpCommand *)(uintptr_t)gBootState_0044;

    gBootState_0044 += (u32)sizeof(SwarmRdpCommand);
    dl_cmd->w0 = w0;
    dl_cmd->w1 = w1;
}

static void AiPart02_EmitLoadBlock(s32 words_per_row, s32 lrs) {
    s32 dxt_numerator = AI_PART02_LOADBLOCK_DXT_UNIT;
    u32 lrs_field;
    u32 dxt_field;

    if (words_per_row > 0) {
        dxt_numerator = words_per_row + (AI_PART02_LOADBLOCK_DXT_UNIT - 1);
    }
    if (lrs > AI_PART02_LOADBLOCK_MAX_LRS) {
        lrs = AI_PART02_LOADBLOCK_MAX_LRS;
    }

    lrs_field = (((u32)lrs & AI_PART02_COORD_MASK) << 12) | AI_PART02_RDP_TILE7_SHIFTED;
    if (words_per_row > 0) {
        dxt_field = (u32)(dxt_numerator / words_per_row) & AI_PART02_COORD_MASK;
    } else {
        dxt_field = (u32)dxt_numerator & AI_PART02_COORD_MASK;
    }

    AiPart02_EmitRdpCmd(AI_PART02_RDP_LOADBLOCK, lrs_field | dxt_field);
}

static u32 AiPart02_MakeTileSizeWord(s32 width, s32 height) {
    u32 lrs_field = (((u32)((width - 1) * 4)) & AI_PART02_COORD_MASK) << 12;
    u32 lrt_field = ((u32)((height - 1) * 4)) & AI_PART02_COORD_MASK;

    return lrs_field | lrt_field;
}

static void AiPart02_LoadI4TextureTile(s32 texture_addr, s32 width, s32 height, u32 wrap_flags) {
    s32 pixel_count = width * height;
    s32 mask_words_per_row = width / 16;
    s32 mask_line = ((width >> 1) + 7) >> 3;
    u32 tile_size_w1 = AiPart02_MakeTileSizeWord(width, height);

    AiPart02_EmitRdpCmd(AI_PART02_RDP_SETTIMG_I16, (u32)texture_addr);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_SETTILE_I16_T100, AI_PART02_RDP_TILE7_SHIFTED | wrap_flags);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_LOADSYNC, 0U);
    AiPart02_EmitLoadBlock(mask_words_per_row, ((pixel_count + 3) >> 2) - 1);

    AiPart02_EmitRdpCmd(AI_PART02_RDP_PIPESYNC, 0U);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_SETTILE_I4_T100 | (((u32)mask_line & AI_PART02_LINE_MASK) << 9),
                        wrap_flags);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_SETTILESIZE, tile_size_w1);
}

static void AiPart02_LoadDualTextureTiles(s32 color_tex_addr, s32 mask_tex_addr, s32 width,
                                          s32 height, u32 wrap_flags) {
    s32 pixel_count = width * height;
    s32 mask_words_per_row = width / 16;
    s32 color_words_per_row = width / 4;
    s32 color_line = ((width * 2) + 7) >> 3;
    u32 tile_size_w1 = AiPart02_MakeTileSizeWord(width, height);

    /* Load 4-bit intensity mask texture into TMEM at 0x100. */
    AiPart02_LoadI4TextureTile(mask_tex_addr, width, height, wrap_flags);

    /* Load 16-bit RGBA color texture into TMEM at 0x000. */
    AiPart02_EmitRdpCmd(AI_PART02_RDP_SETTIMG_RGBA16, (u32)color_tex_addr);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_SETTILE_RGBA16, AI_PART02_RDP_TILE7_SHIFTED | wrap_flags);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_LOADSYNC, 0U);
    AiPart02_EmitLoadBlock(color_words_per_row, pixel_count - 1);

    /* Configure render tile 0 (RGBA16 color) and tile 1 (I4 mask). */
    AiPart02_EmitRdpCmd(AI_PART02_RDP_PIPESYNC, 0U);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_SETTILE_RGBA16 | (((u32)color_line & AI_PART02_LINE_MASK) << 9),
                        wrap_flags);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_SETTILESIZE, tile_size_w1);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_SETTILE_I4_T100 | (((u32)mask_words_per_row & AI_PART02_LINE_MASK) << 9),
                        AI_PART02_RDP_TILE1_SHIFTED);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_SETTILESIZE, AI_PART02_RDP_TILE1_SHIFTED | tile_size_w1);
}

static s32 AiPart02_CalcTexRectStep(f32 scale) {
    if ((f64)scale != 0.0) {
        return (s32)((f32)AI_PART02_TEXRECT_SCALE_ONE / scale);
    }
    return AI_PART02_TEXRECT_SCALE_ONE;
}

static s32 AiPart02_CalcClippedTexCoord(s16 ul_coord, s16 step) {
    s32 shifted = ((s32)ul_coord * (s32)step) >> 7;

    if (step < 0) {
        if (shifted < 0) {
            shifted = 0;
        }
    } else if (shifted > 0) {
        shifted = 0;
    }
    return -shifted;
}

void Ai_Calc_0008(s32 color_tex_addr, s32 mask_tex_addr, f32 pos_x, f32 pos_y, s32 width,
                  s32 height, f32 scale_x, f32 scale_y) {
    s32 dsdx = AiPart02_CalcTexRectStep(scale_x);
    s32 dtdy = AiPart02_CalcTexRectStep(scale_y);
    s32 ul_x = (s32)(pos_x * AI_PART02_SUBPIXEL_SCALE_F);
    s32 lr_x = (s32)((pos_x + ((f32)width * scale_x)) * AI_PART02_SUBPIXEL_SCALE_F);
    s32 ul_y = (s32)(pos_y * AI_PART02_SUBPIXEL_SCALE_F);
    s32 lr_y = (s32)((pos_y + ((f32)height * scale_y)) * AI_PART02_SUBPIXEL_SCALE_F);
    s16 ul_x_s16 = (s16)ul_x;
    s16 lr_x_s16 = (s16)lr_x;
    s16 ul_y_s16 = (s16)ul_y;
    s16 lr_y_s16 = (s16)lr_y;
    u32 texrect_w0 = AI_PART02_RDP_TEXRECT;
    u32 texrect_w1 = 0U;
    u32 start_st = 0U;

    AiPart02_LoadDualTextureTiles(color_tex_addr, mask_tex_addr, width, height, 0U);

    if (lr_x_s16 > 0) {
        texrect_w0 |= ((u32)lr_x_s16 & AI_PART02_COORD_MASK) << 12;
    }
    if (lr_y_s16 > 0) {
        texrect_w0 |= (u32)lr_y_s16 & AI_PART02_COORD_MASK;
    }
    if (ul_x_s16 > 0) {
        texrect_w1 |= ((u32)ul_x_s16 & AI_PART02_COORD_MASK) << 12;
    }
    if (ul_y_s16 > 0) {
        texrect_w1 |= (u32)ul_y_s16 & AI_PART02_COORD_MASK;
    }
    AiPart02_EmitRdpCmd(texrect_w0, texrect_w1);

    if (ul_x_s16 < 0) {
        s32 start_s = AiPart02_CalcClippedTexCoord(ul_x_s16, (s16)dsdx);

        start_st = (u32)start_s << 16;
    }
    if (ul_y < 0) {
        s32 start_t = AiPart02_CalcClippedTexCoord(ul_y_s16, (s16)dtdy);

        start_st |= (u32)start_t & 0xFFFFU;
    }
    AiPart02_EmitRdpCmd(AI_PART02_RDP_RDPHALF_1, start_st);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_RDPHALF_2, ((u32)dsdx << 16) | ((u32)dtdy & 0xFFFFU));
}

void Ai_Get_0009(s32 color_tex_addr, s32 mask_tex_addr, s32 pos_x, s32 pos_y, s32 width,
                 s32 height, s32 src_x, s32 src_y) {
    u32 lr_x = ((u32)((pos_x + (width - src_x)) * 4)) & AI_PART02_COORD_MASK;
    u32 lr_y = ((u32)((pos_y + (height - src_y)) * 4)) & AI_PART02_COORD_MASK;
    u32 ul_x = ((u32)(pos_x * 4)) & AI_PART02_COORD_MASK;
    u32 ul_y = ((u32)(pos_y * 4)) & AI_PART02_COORD_MASK;
    u32 start_st = ((u32)src_x << 21) | (((u32)src_y << 5) & 0xFFFFU);

    AiPart02_LoadDualTextureTiles(color_tex_addr, mask_tex_addr, width, height,
                                  AI_PART02_RDP_TILE_WRAP_32X32);

    AiPart02_EmitRdpCmd(AI_PART02_RDP_TEXRECT | (lr_x << 12) | lr_y, (ul_x << 12) | ul_y);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_RDPHALF_1, start_st);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_RDPHALF_2, AI_PART02_RDP_DSDX_DTDY_ONE);
}

void Ai_Get_0010(s32 color_tex_addr, s32 mask_tex_addr, s32 pos_x, s32 pos_y, s32 width,
                 s32 height, s32 draw_width, s32 draw_height) {
    u32 lr_x = ((u32)((pos_x + draw_width) * 4)) & AI_PART02_COORD_MASK;
    u32 lr_y = ((u32)((pos_y + draw_height) * 4)) & AI_PART02_COORD_MASK;
    u32 ul_x = ((u32)(pos_x * 4)) & AI_PART02_COORD_MASK;
    u32 ul_y = ((u32)(pos_y * 4)) & AI_PART02_COORD_MASK;

    AiPart02_LoadDualTextureTiles(color_tex_addr, mask_tex_addr, width, height, 0U);

    AiPart02_EmitRdpCmd(AI_PART02_RDP_TEXRECT | (lr_x << 12) | lr_y, (ul_x << 12) | ul_y);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_RDPHALF_1, 0U);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_RDPHALF_2, AI_PART02_RDP_DSDX_DTDY_ONE);
}

void Ai_Get_0011(s32 texture_addr, s32 pos_x, s32 pos_y, s32 width, s32 height) {
    u32 lr_x = ((u32)((pos_x + width) * 4)) & AI_PART02_COORD_MASK;
    u32 lr_y = ((u32)((pos_y + height) * 4)) & AI_PART02_COORD_MASK;
    u32 ul_x = ((u32)(pos_x * 4)) & AI_PART02_COORD_MASK;
    u32 ul_y = ((u32)(pos_y * 4)) & AI_PART02_COORD_MASK;

    AiPart02_LoadI4TextureTile(texture_addr, width, height, 0U);

    AiPart02_EmitRdpCmd(AI_PART02_RDP_TEXRECT | (lr_x << 12) | lr_y, (ul_x << 12) | ul_y);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_RDPHALF_1, 0U);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_RDPHALF_2, AI_PART02_RDP_DSDX_DTDY_ONE);
}

void Ai_Calc_0012(s32 texture_addr, f32 pos_x, f32 pos_y, s32 width, s32 height, f32 scale_x,
                  f32 scale_y) {
    s32 dsdx = AiPart02_CalcTexRectStep(scale_x);
    s32 dtdy = AiPart02_CalcTexRectStep(scale_y);
    s32 ul_x = (s32)(pos_x * AI_PART02_SUBPIXEL_SCALE_F);
    s32 lr_x = (s32)((pos_x + ((f32)width * scale_x)) * AI_PART02_SUBPIXEL_SCALE_F);
    s32 ul_y = (s32)(pos_y * AI_PART02_SUBPIXEL_SCALE_F);
    s32 lr_y = (s32)((pos_y + ((f32)height * scale_y)) * AI_PART02_SUBPIXEL_SCALE_F);
    u32 lr_x_field = ((u32)lr_x & AI_PART02_COORD_MASK) << 12;
    u32 lr_y_field = (u32)lr_y & AI_PART02_COORD_MASK;
    u32 ul_x_field = ((u32)ul_x & AI_PART02_COORD_MASK) << 12;
    u32 ul_y_field = (u32)ul_y & AI_PART02_COORD_MASK;

    AiPart02_LoadI4TextureTile(texture_addr, width, height, 0U);

    AiPart02_EmitRdpCmd(AI_PART02_RDP_TEXRECT | lr_x_field | lr_y_field, ul_x_field | ul_y_field);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_RDPHALF_1, 0U);
    AiPart02_EmitRdpCmd(AI_PART02_RDP_RDPHALF_2, ((u32)dsdx << 16) | ((u32)dtdy & 0xFFFFU));
}
