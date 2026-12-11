#ifndef AI_BEHAVIOR_PART04_H
#define AI_BEHAVIOR_PART04_H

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

/* Signed 32-bit scalar view for word globals declared as byte arrays. */
typedef struct AiPart04S32Slot {
    s32 value;
} AiPart04S32Slot;

STATIC_ASSERT(sizeof(AiPart04S32Slot) == 0x04U, "AiPart04S32Slot size mismatch");

/* Unsigned 32-bit scalar view for word/address globals declared as byte arrays. */
typedef struct AiPart04U32Slot {
    u32 value;
} AiPart04U32Slot;

STATIC_ASSERT(sizeof(AiPart04U32Slot) == 0x04U, "AiPart04U32Slot size mismatch");

/* Six-word HUD/text configuration block stored in gAiState_0046. */
typedef struct AiPart04ConfigBlock {
    s32 slot_00; /* TODO */
    s32 slot_04; /* TODO */
    s32 slot_08; /* TODO */
    s32 slot_0c; /* TODO */
    s32 slot_10; /* TODO */
    s32 slot_14; /* TODO */
} AiPart04ConfigBlock;

STATIC_ASSERT(sizeof(AiPart04ConfigBlock) == 0x18U, "AiPart04ConfigBlock size mismatch");

/* N64 RDP 64-bit display list command pair. */
typedef struct AiPart04RdpCommand {
    u32 w0;
    u32 w1;
} AiPart04RdpCommand;

STATIC_ASSERT(sizeof(AiPart04RdpCommand) == 0x08U, "AiPart04RdpCommand size mismatch");

/* Core render context layout subset exposing the active display list buffer base. */
typedef struct AiPart04RenderState {
    u8 reserved_00[0x114U]; /* TODO */
    u32 dl_start_addr;      /* 0x114: start address of active RDP display list buffer */
} AiPart04RenderState;

STATIC_ASSERT(offsetof(AiPart04RenderState, dl_start_addr) == 0x114U, "AiPart04RenderState dl_start_addr mismatch");

/* Per-frame directory entry inside a tiled sprite sheet resource. */
typedef struct AiPart04SpriteEntry {
    u32 data_offset;   /* 0x00: byte offset from AiPart04SpriteSheet base */
    u8 format_flag;    /* 0x04: nonzero = 4-bit tile stream, zero = 16-bit color + 4-bit mask */
    u8 reserved_05[3]; /* TODO */
} AiPart04SpriteEntry;

STATIC_ASSERT(sizeof(AiPart04SpriteEntry) == 0x08U, "AiPart04SpriteEntry size mismatch");
STATIC_ASSERT(offsetof(AiPart04SpriteEntry, format_flag) == 0x04U, "AiPart04SpriteEntry format_flag mismatch");

/* Header of a multi-frame tiled sprite sheet asset. */
typedef struct AiPart04SpriteSheet {
    s16 frame_count;                /* 0x00 */
    u8 reserved_02[0x06U];          /* TODO */
    AiPart04SpriteEntry entries[1]; /* 0x08 */
} AiPart04SpriteSheet;

STATIC_ASSERT(offsetof(AiPart04SpriteSheet, entries) == 0x08U, "AiPart04SpriteSheet entries mismatch");

/* Resource handle indirection pointing to a loaded AiPart04SpriteSheet. */
typedef struct AiPart04SpriteHandle {
    AiPart04SpriteSheet *sheet; /* 0x00 */
} AiPart04SpriteHandle;

/* Header of a single tiled sprite frame within an AiPart04SpriteSheet. */
typedef struct AiPart04SpriteFrameHeader {
    u16 tile_cols;   /* 0x00 */
    u16 tile_rows;   /* 0x02 */
    u16 width;       /* 0x04 */
    u16 height;      /* 0x06 */
    u8 tile_data[1]; /* 0x08 */
} AiPart04SpriteFrameHeader;

STATIC_ASSERT(offsetof(AiPart04SpriteFrameHeader, tile_rows) == 0x02U, "AiPart04SpriteFrameHeader tile_rows mismatch");
STATIC_ASSERT(offsetof(AiPart04SpriteFrameHeader, width) == 0x04U, "AiPart04SpriteFrameHeader width mismatch");
STATIC_ASSERT(offsetof(AiPart04SpriteFrameHeader, height) == 0x06U, "AiPart04SpriteFrameHeader height mismatch");
STATIC_ASSERT(offsetof(AiPart04SpriteFrameHeader, tile_data) == 0x08U, "AiPart04SpriteFrameHeader tile_data mismatch");

/* Header preceding each tile's pixel payload inside an AiPart04SpriteFrameHeader. */
typedef struct AiPart04SpriteTileHeader {
    u32 width;    /* 0x00 */
    u32 height;   /* 0x04 */
    u8 pixels[1]; /* 0x08 */
} AiPart04SpriteTileHeader;

STATIC_ASSERT(offsetof(AiPart04SpriteTileHeader, height) == 0x04U, "AiPart04SpriteTileHeader height mismatch");
STATIC_ASSERT(offsetof(AiPart04SpriteTileHeader, pixels) == 0x08U, "AiPart04SpriteTileHeader pixels mismatch");

/* Byte-indexed lookup pair used to populate a 256-entry remapping table. */
typedef struct AiPart04MapPair {
    u8 index;
    u8 value;
} AiPart04MapPair;

STATIC_ASSERT(sizeof(AiPart04MapPair) == 0x02U, "AiPart04MapPair size mismatch");

#endif /* AI_BEHAVIOR_PART04_H */
