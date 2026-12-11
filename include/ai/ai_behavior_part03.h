#ifndef AI_BEHAVIOR_PART03_H
#define AI_BEHAVIOR_PART03_H

#include "common.h"

#define AI_PART03_RDP_PIPESYNC            0xE7000000U
#define AI_PART03_RDP_SETOTHERMODE_CYC    0xE3000A01U
#define AI_PART03_RDP_SETPRIMCOLOR_FULL   0xFA00FFFFU
#define AI_PART03_RDP_FILLRECT            0xF6000000U
#define AI_PART03_RDP_COORD_MASK          0x3FFU

#define AI_PART03_RENDER_MODE_FILL        0x15
#define AI_PART03_COMBINE_MODE_FILL       0x19

#define AI_PART03_CHANNEL_MODE_ACTIVE     2
#define AI_PART03_CHANNEL_DEFAULT_COUNTER 100

#define AI_PART03_SCENE_LOAD_FLAG_DEFAULT 0
#define AI_PART03_SCENE_LOAD_FLAG_DIRECT  3

/* Signed 32-bit scalar view for word globals declared as byte arrays. */
typedef struct AiPart03IntSlot {
    s32 value;
} AiPart03IntSlot;

STATIC_ASSERT(sizeof(AiPart03IntSlot) == 0x04U, "AiPart03IntSlot size mismatch");

/* N64 RDP 64-bit display list command pair. */
typedef struct AiPart03RdpCommand {
    u32 w0;
    u32 w1;
} AiPart03RdpCommand;

STATIC_ASSERT(sizeof(AiPart03RdpCommand) == 0x08U, "AiPart03RdpCommand size mismatch");

/* Per-frame directory entry inside a tiled sprite sheet resource. */
typedef struct AiSpriteEntry {
    u32 data_offset;   /* 0x00: byte offset from AiSpriteSheet base */
    u8 format_flag;    /* 0x04: nonzero = 4-bit tile stream, zero = 16-bit color + 4-bit mask */
    u8 reserved_05[3]; /* TODO */
} AiSpriteEntry;

STATIC_ASSERT(sizeof(AiSpriteEntry) == 0x08U, "AiSpriteEntry size mismatch");
STATIC_ASSERT(offsetof(AiSpriteEntry, format_flag) == 0x04U, "AiSpriteEntry format_flag mismatch");

/* Header of a multi-frame tiled sprite sheet asset. */
typedef struct AiSpriteSheet {
    s16 frame_count;          /* 0x00 */
    u8 reserved_02[0x06U];    /* TODO */
    AiSpriteEntry entries[1]; /* 0x08 */
} AiSpriteSheet;

STATIC_ASSERT(offsetof(AiSpriteSheet, entries) == 0x08U, "AiSpriteSheet entries mismatch");

/* Resource handle indirection pointing to a loaded AiSpriteSheet. */
typedef struct AiSpriteHandle {
    AiSpriteSheet *sheet; /* 0x00 */
} AiSpriteHandle;

/* Header of a single tiled sprite frame within an AiSpriteSheet. */
typedef struct AiSpriteFrameHeader {
    u16 tile_cols;   /* 0x00 */
    u16 tile_rows;   /* 0x02 */
    u16 width;       /* 0x04 */
    u16 height;      /* 0x06 */
    u8 tile_data[1]; /* 0x08 */
} AiSpriteFrameHeader;

STATIC_ASSERT(offsetof(AiSpriteFrameHeader, tile_rows) == 0x02U, "AiSpriteFrameHeader tile_rows mismatch");
STATIC_ASSERT(offsetof(AiSpriteFrameHeader, width) == 0x04U, "AiSpriteFrameHeader width mismatch");
STATIC_ASSERT(offsetof(AiSpriteFrameHeader, height) == 0x06U, "AiSpriteFrameHeader height mismatch");
STATIC_ASSERT(offsetof(AiSpriteFrameHeader, tile_data) == 0x08U, "AiSpriteFrameHeader tile_data mismatch");

/* Header preceding each tile's pixel payload inside an AiSpriteFrameHeader. */
typedef struct AiSpriteTileHeader {
    u32 width;    /* 0x00 */
    u32 height;   /* 0x04 */
    u8 pixels[1]; /* 0x08 */
} AiSpriteTileHeader;

STATIC_ASSERT(offsetof(AiSpriteTileHeader, height) == 0x04U, "AiSpriteTileHeader height mismatch");
STATIC_ASSERT(offsetof(AiSpriteTileHeader, pixels) == 0x08U, "AiSpriteTileHeader pixels mismatch");

/* Single 0x48-byte HUD/overlay channel state updated by AudioMix_Calc_0035. */
typedef struct AiOverlayChannel {
    s32 state_flag;        /* 0x00 */
    u32 script_addr;       /* 0x04: 32-bit pointer to channel descriptor table */
    s32 mode;              /* 0x08 */
    u32 reserved_0c;       /* TODO */
    f32 pos_x;             /* 0x10 */
    f32 pos_y;             /* 0x14 */
    u8 reserved_18[0x20U]; /* TODO */
    s32 active_id;         /* 0x38 */
    s32 secondary_value;   /* 0x3C */
    s32 primary_value;     /* 0x40 */
    s32 counter;           /* 0x44 */
} AiOverlayChannel;

STATIC_ASSERT(sizeof(AiOverlayChannel) == 0x48U, "AiOverlayChannel size mismatch");
STATIC_ASSERT(offsetof(AiOverlayChannel, script_addr) == 0x04U, "AiOverlayChannel script_addr mismatch");
STATIC_ASSERT(offsetof(AiOverlayChannel, mode) == 0x08U, "AiOverlayChannel mode mismatch");
STATIC_ASSERT(offsetof(AiOverlayChannel, pos_x) == 0x10U, "AiOverlayChannel pos_x mismatch");
STATIC_ASSERT(offsetof(AiOverlayChannel, pos_y) == 0x14U, "AiOverlayChannel pos_y mismatch");
STATIC_ASSERT(offsetof(AiOverlayChannel, active_id) == 0x38U, "AiOverlayChannel active_id mismatch");
STATIC_ASSERT(offsetof(AiOverlayChannel, secondary_value) == 0x3CU, "AiOverlayChannel secondary_value mismatch");
STATIC_ASSERT(offsetof(AiOverlayChannel, primary_value) == 0x40U, "AiOverlayChannel primary_value mismatch");
STATIC_ASSERT(offsetof(AiOverlayChannel, counter) == 0x44U, "AiOverlayChannel counter mismatch");

/* Paired HUD/overlay channel container (primary at 0x00, secondary at 0x48). */
typedef struct AiOverlayPair {
    AiOverlayChannel primary;   /* 0x00 */
    AiOverlayChannel secondary; /* 0x48 */
} AiOverlayPair;

STATIC_ASSERT(sizeof(AiOverlayPair) == 0x90U, "AiOverlayPair size mismatch");
STATIC_ASSERT(offsetof(AiOverlayPair, secondary) == 0x48U, "AiOverlayPair secondary mismatch");

#endif /* AI_BEHAVIOR_PART03_H */
