#ifndef AI_BEHAVIOR_PART01_H
#define AI_BEHAVIOR_PART01_H

#include "common.h"

/* N64 RDP display list command words and field masks */
#define AI_PART01_RDP_SETTIMG_RGBA16     0xFD100000U
#define AI_PART01_RDP_SETTIMG_I16        0xFD900000U
#define AI_PART01_RDP_SETTILE_RGBA16     0xF5100000U
#define AI_PART01_RDP_SETTILE_I4_T100    0xF5800100U
#define AI_PART01_RDP_SETTILE_I4_T200    0xF5800200U
#define AI_PART01_RDP_SETTILE_I4_T300    0xF5800300U
#define AI_PART01_RDP_SETTILE_I16_T000   0xF5900000U
#define AI_PART01_RDP_SETTILE_I16_T100   0xF5900100U
#define AI_PART01_RDP_LOADBLOCK          0xF3000000U
#define AI_PART01_RDP_SETTILESIZE        0xF2000000U
#define AI_PART01_RDP_RDPHALF_2          0xF1000000U
#define AI_PART01_RDP_SETENVCOLOR        0xFB000000U
#define AI_PART01_RDP_SETPRIMCOLOR       0xFA000000U
#define AI_PART01_RDP_SETKEYR            0xEB000000U
#define AI_PART01_RDP_SETKEYGB_BASE      0xEA00000AU
#define AI_PART01_RDP_PIPESYNC           0xE7000000U
#define AI_PART01_RDP_LOADSYNC           0xE6000000U
#define AI_PART01_RDP_TEXRECT            0xE4000000U
#define AI_PART01_RDP_OTHERMODE_CYC      0xE3000A01U
#define AI_PART01_RDP_OTHERMODE_PERSP    0xE3000C00U
#define AI_PART01_RDP_OTHERMODE_TLUT     0xE3001001U
#define AI_PART01_RDP_OTHERMODE_TFILT    0xE3001201U
#define AI_PART01_RDP_RDPHALF_1          0xE1000000U
#define AI_PART01_RDP_TEXTURE_ENABLE     0xD7000002U

#define AI_PART01_RDP_CYC_2CYCLE         0x00100000U
#define AI_PART01_RDP_TF_BILERP          0x00002000U
#define AI_PART01_RDP_TEX_SCALE_HALF     0x80008000U
#define AI_PART01_RDP_TILE1_SHIFTED      0x01000000U
#define AI_PART01_RDP_TILE7_SHIFTED      0x07000000U
#define AI_PART01_RDP_DSDX_DTDY_ONE      0x04000400U
#define AI_PART01_RDP_KEYGB_WIDTH_LO     0x0A0AU
#define AI_PART01_RDP_ENV_RGB_WHITE      0xFFFFFF00U

/* Fixed glyph tile presets (16x8 4-bit intensity glyphs) */
#define AI_PART01_GLYPH_LOADTILE_W1      0x0700C040U
#define AI_PART01_GLYPH_LOADTILE_ALT_W1  0x0708C240U
#define AI_PART01_GLYPH_LOADBLOCK_W1     0x0701F800U
#define AI_PART01_GLYPH_TILE_W1          0x0000C040U
#define AI_PART01_GLYPH_TILE_ALT_W1      0x0008C240U
#define AI_PART01_GLYPH_TILESIZE_16X8    0x0003C01CU

#define AI_PART01_COORD_MASK             0xFFFU
#define AI_PART01_LINE_MASK              0x1FFU
#define AI_PART01_TEXRECT_SCALE_ONE      0x400
#define AI_PART01_LOADBLOCK_MAX_LRS      0x7FF
#define AI_PART01_LOADBLOCK_DXT_UNIT     0x800

#define AI_PART01_GLYPH_WIDTH_F          16.0f
#define AI_PART01_GLYPH_HEIGHT_F         8.0f
#define AI_PART01_SUBPIXEL_SCALE_F       4.0f

/* Font, sprite, and text layout constants */
#define AI_PART01_DEFAULT_FONT_STYLE     5
#define AI_PART01_DEFAULT_FONT_TYPE      2
#define AI_PART01_SPRITE_FLAG_FONT       0x10
#define AI_PART01_GLYPH_NONE             0xFFU
#define AI_PART01_CHAR_NEWLINE           0x0AU
#define AI_PART01_TEXT_MARGIN_X          44
#define AI_PART01_HALF_SCALE_D           0.5
#define AI_PART01_BASE_SCREEN_W          320
#define AI_PART01_BASE_SCREEN_H          240
#define AI_PART01_INV_BASE_SCREEN_W_D    0.003125
#define AI_PART01_INV_BASE_SCREEN_H_D    0.004166666666666667

#define AI_PART01_SPECIAL_GLYPH_A        0x25U
#define AI_PART01_SPECIAL_GLYPH_B        0x2BU
#define AI_PART01_SPECIAL_GLYPH_C        0x3DU

#define AI_PART01_COMBINE_MODE_KEYED     0x2A
#define AI_PART01_COMBINE_MODE_SPRITE    0x1B
#define AI_PART01_RENDER_MODE_2D         0x19
#define AI_PART01_KEY_LEVEL_MIN          0x14

/* Bit-exact float/s32 reinterpretation for MIPS O32 mixed-register arguments. */
typedef union AiPart01FloatBits {
    s32 bits;
    f32 value;
} AiPart01FloatBits;

STATIC_ASSERT(sizeof(AiPart01FloatBits) == 0x04U, "AiPart01FloatBits size mismatch");

/* Signed 32-bit scalar view for word globals declared as byte arrays. */
typedef struct AiPart01S32Slot {
    s32 value;
} AiPart01S32Slot;

STATIC_ASSERT(sizeof(AiPart01S32Slot) == 0x04U, "AiPart01S32Slot size mismatch");

/* Byte-stream view for text string addresses passed as 32-bit integers. */
typedef struct AiPart01TextBuffer {
    u8 bytes[1];
} AiPart01TextBuffer;

/* N64 RDP 64-bit display list command pair. */
typedef struct AiPart01RdpCommand {
    u32 w0;
    u32 w1;
} AiPart01RdpCommand;

STATIC_ASSERT(sizeof(AiPart01RdpCommand) == 0x08U, "AiPart01RdpCommand size mismatch");

/* Global 2D HUD text color, scale, and drop-shadow state stored at gAiState_0045. */
typedef struct AiPart01TextState {
    u8 reserved_00[0xA0U]; /* TODO */
    s32 env_r;             /* 0xA0: environment color red channel */
    s32 env_g;             /* 0xA4: environment color green channel */
    s32 env_b;             /* 0xA8: environment color blue channel */
    s32 prim_r;            /* 0xAC: primitive color red channel */
    s32 prim_g;            /* 0xB0: primitive color green channel */
    s32 prim_b;            /* 0xB4: primitive color blue channel */
    f32 scale_x;           /* 0xB8: horizontal text scale multiplier */
    f32 scale_y;           /* 0xBC: vertical text scale multiplier */
    s32 shadow_offset_x;   /* 0xC0: base drop-shadow X offset at 320px width */
    s32 shadow_offset_y;   /* 0xC4: base drop-shadow Y offset at 240px height */
} AiPart01TextState;

STATIC_ASSERT(offsetof(AiPart01TextState, env_r) == 0xA0U, "AiPart01TextState env_r mismatch");
STATIC_ASSERT(offsetof(AiPart01TextState, prim_r) == 0xACU, "AiPart01TextState prim_r mismatch");
STATIC_ASSERT(offsetof(AiPart01TextState, scale_x) == 0xB8U, "AiPart01TextState scale_x mismatch");
STATIC_ASSERT(offsetof(AiPart01TextState, scale_y) == 0xBCU, "AiPart01TextState scale_y mismatch");
STATIC_ASSERT(offsetof(AiPart01TextState, shadow_offset_x) == 0xC0U, "AiPart01TextState shadow_offset_x mismatch");
STATIC_ASSERT(offsetof(AiPart01TextState, shadow_offset_y) == 0xC4U, "AiPart01TextState shadow_offset_y mismatch");

#endif /* AI_BEHAVIOR_PART01_H */
