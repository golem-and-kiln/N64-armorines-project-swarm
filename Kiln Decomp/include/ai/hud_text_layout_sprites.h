#ifndef AI_HUD_TEXT_LAYOUT_SPRITES_H
#define AI_HUD_TEXT_LAYOUT_SPRITES_H

#include "common.h"

#define AI_PART04_RDP_SETTIMG_I16        0xFD900000U
#define AI_PART04_RDP_DL                 0xDE000000U
#define AI_PART04_RDP_TEXRECT            0xE4000000U
#define AI_PART04_RDP_RDPHALF_1          0xE1000000U
#define AI_PART04_RDP_RDPHALF_2          0xF1000000U
#define AI_PART04_TEXRECT_COORD_MASK     0xFFFU
#define AI_PART04_TEXRECT_SCALE_ONE      0x400
#define AI_PART04_TILE_SIZE_F            16.0f
#define AI_PART04_SUBPIXEL_SCALE_F       4.0f

#define AI_PART04_DL_MIN_REMAINING_CMDS  1000U
#define AI_PART04_FONT_SPRITE_ID         2
#define AI_PART04_FONT_CACHE_FRAME_INDEX 42
#define AI_PART04_FONT_CACHE_SIZE        0x90U
#define AI_PART04_AUDIO_STATE_MODE_ALT   2

#define AI_PART04_LUT_LAST_INDEX         0xFF
#define AI_PART04_LUT_NONE               0xFFU
#define AI_PART04_TIMINGS_TEXT_ALPHA     0xFF
#define AI_PART04_TIMINGS_BUF_SIZE       256U
#define AI_PART04_SINGLE_ENTRY_COUNT     1

/* Bit-exact float/s32 reinterpretation for MIPS O32 mixed-register arguments. */
typedef union AiPart04FloatBits {
    s32 bits;
    f32 value;
} AiPart04FloatBits;

STATIC_ASSERT(sizeof(AiPart04FloatBits) == 0x04U, "AiPart04FloatBits size mismatch");

/* Six-word HUD/text configuration block stored in gAiState_0046. */
typedef struct HudTextLayoutSpritesConfigBlock {
    s32 top_r; /* 0x00: top gradient red channel */
    s32 top_g; /* 0x04: top gradient green channel */
    s32 top_b; /* 0x08: top gradient blue channel */
    s32 bot_r; /* 0x0C: bottom gradient red channel */
    s32 bot_g; /* 0x10: bottom gradient green channel */
    s32 bot_b; /* 0x14: bottom gradient blue channel */
} HudTextLayoutSpritesConfigBlock;

STATIC_ASSERT(sizeof(HudTextLayoutSpritesConfigBlock) == 0x18U, "HudTextLayoutSpritesConfigBlock size mismatch");

/* Core render context layout subset exposing the active display list buffer base. */
typedef struct HudTextLayoutSpritesRenderState {
    u8 pad_00[0x114U]; /* 0x00: unreferenced padding */
    u32 dl_start_addr;      /* 0x114: start address of active RDP display list buffer */
} HudTextLayoutSpritesRenderState;

STATIC_ASSERT(offsetof(HudTextLayoutSpritesRenderState, dl_start_addr) == 0x114U, "HudTextLayoutSpritesRenderState dl_start_addr mismatch");

/* Per-frame directory entry inside a tiled sprite sheet resource. */
typedef struct HudTextLayoutSpritesSpriteEntry {
    u32 data_offset;   /* 0x00: byte offset from HudTextLayoutSpritesSpriteSheet base */
    u8 format_flag;    /* 0x04: nonzero = 4-bit tile stream, zero = 16-bit color + 4-bit mask */
    u8 pad_05[3]; /* 0x05: unreferenced padding */
} HudTextLayoutSpritesSpriteEntry;

STATIC_ASSERT(sizeof(HudTextLayoutSpritesSpriteEntry) == 0x08U, "HudTextLayoutSpritesSpriteEntry size mismatch");
STATIC_ASSERT(offsetof(HudTextLayoutSpritesSpriteEntry, format_flag) == 0x04U, "HudTextLayoutSpritesSpriteEntry format_flag mismatch");

/* Header of a multi-frame tiled sprite sheet asset. */
typedef struct HudTextLayoutSpritesSpriteSheet {
    s16 frame_count;                /* 0x00 */
    u8 pad_02[0x06U];          /* 0x02: unreferenced padding */
    HudTextLayoutSpritesSpriteEntry entries[1]; /* 0x08 */
} HudTextLayoutSpritesSpriteSheet;

STATIC_ASSERT(offsetof(HudTextLayoutSpritesSpriteSheet, entries) == 0x08U, "HudTextLayoutSpritesSpriteSheet entries mismatch");

/* Resource handle indirection pointing to a loaded HudTextLayoutSpritesSpriteSheet. */
typedef struct HudTextLayoutSpritesSpriteHandle {
    HudTextLayoutSpritesSpriteSheet *sheet; /* 0x00 */
} HudTextLayoutSpritesSpriteHandle;

/* Header of a single tiled sprite frame within an HudTextLayoutSpritesSpriteSheet. */
typedef struct HudTextLayoutSpritesSpriteFrameHeader {
    u16 tile_cols;   /* 0x00 */
    u16 tile_rows;   /* 0x02 */
    u16 width;       /* 0x04 */
    u16 height;      /* 0x06 */
    u8 tile_data[1]; /* 0x08 */
} HudTextLayoutSpritesSpriteFrameHeader;

STATIC_ASSERT(offsetof(HudTextLayoutSpritesSpriteFrameHeader, tile_rows) == 0x02U, "HudTextLayoutSpritesSpriteFrameHeader tile_rows mismatch");
STATIC_ASSERT(offsetof(HudTextLayoutSpritesSpriteFrameHeader, width) == 0x04U, "HudTextLayoutSpritesSpriteFrameHeader width mismatch");
STATIC_ASSERT(offsetof(HudTextLayoutSpritesSpriteFrameHeader, height) == 0x06U, "HudTextLayoutSpritesSpriteFrameHeader height mismatch");
STATIC_ASSERT(offsetof(HudTextLayoutSpritesSpriteFrameHeader, tile_data) == 0x08U, "HudTextLayoutSpritesSpriteFrameHeader tile_data mismatch");

/* Header preceding each tile's pixel payload inside an HudTextLayoutSpritesSpriteFrameHeader. */
typedef struct HudTextLayoutSpritesSpriteTileHeader {
    u32 width;    /* 0x00 */
    u32 height;   /* 0x04 */
    u8 pixels[1]; /* 0x08 */
} HudTextLayoutSpritesSpriteTileHeader;

STATIC_ASSERT(offsetof(HudTextLayoutSpritesSpriteTileHeader, height) == 0x04U, "HudTextLayoutSpritesSpriteTileHeader height mismatch");
STATIC_ASSERT(offsetof(HudTextLayoutSpritesSpriteTileHeader, pixels) == 0x08U, "HudTextLayoutSpritesSpriteTileHeader pixels mismatch");

/* Byte-indexed lookup pair used to populate a 256-entry remapping table. */
typedef struct HudTextLayoutSpritesMapPair {
    u8 index;
    u8 value;
} HudTextLayoutSpritesMapPair;

STATIC_ASSERT(sizeof(HudTextLayoutSpritesMapPair) == 0x02U, "HudTextLayoutSpritesMapPair size mismatch");

#endif /* AI_HUD_TEXT_LAYOUT_SPRITES_H */
