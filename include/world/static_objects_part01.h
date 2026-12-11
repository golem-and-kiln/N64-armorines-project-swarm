#ifndef WORLD_STATIC_OBJECTS_PART01_H
#define WORLD_STATIC_OBJECTS_PART01_H

#include "common.h"
#include "types/swarm_structs.h"

#define WORLD_OBJ_LIT_MODE_STATIC       0
#define WORLD_OBJ_LIT_MODE_ANIMATED     1
#define WORLD_OBJ_ANIM_HEADER_BYTES     0x10U
#define WORLD_OBJ_STATIC_HEADER_BYTES   0x08U
#define WORLD_OBJ_ANIM_SENTINEL         0xDEADBEEFU

#define WORLD_OBJ_MAX_MATCHED_LIGHTS    64
#define WORLD_OBJ_LIGHT_TABLE_INDEX     2
#define WORLD_OBJ_FLICKER_PHASE_MOD     7
#define WORLD_OBJ_FLICKER_PHASE_STEP    16
#define WORLD_OBJ_FLICKER_PERIOD        90

#define WORLD_OBJ_VTX_FLAG_SKIP_LIT     0x0080U
#define WORLD_OBJ_INV_255               0.003921568859368563f
#define WORLD_OBJ_MIN_LIGHT_CHANNEL     5.0f
#define WORLD_OBJ_MAX_LIGHT_CHANNEL     255.0f

#define WORLD_OBJ_ORIENT_YAW_MASK       0x03U
#define WORLD_OBJ_ORIENT_NEG_X          0x10U
#define WORLD_OBJ_ORIENT_NEG_Z          0x20U
#define WORLD_OBJ_HALF_PI               1.5707964897155762f
#define WORLD_OBJ_PI                    3.1415929794311523f
#define WORLD_OBJ_THREE_HALF_PI         4.7123894691467285f
#define WORLD_OBJ_COMPACT_Y_SCALE       5.119999885559082
#define WORLD_OBJ_COMPACT_BBOX_SCALE    10.239999771118164f
#define WORLD_OBJ_DEFAULT_BBOX_EXTENT   102.39999389648438f
#define WORLD_OBJ_BBOX_MARGIN           0.5
#define WORLD_OBJ_QUAT_INV_127          0.007874015748031496

/* Bit 0x40 selects float Matrix4f storage, +/-102.4 default bounds, and default surface ID. */
#define WORLD_OBJ_FLAG_FLOAT_MTX        0x0040U
#define WORLD_OBJ_INVALID_INDEX         0xFFFFU
#define WORLD_OBJ_LIGHT_ID_BASE         0x00380000
#define WORLD_OBJ_LIGHT_ID_MAX          0x003FFFFF
#define WORLD_OBJ_LIGHT_ID_SHIFT        10U

/* Single 32-bit word view for untyped byte-array global buffers. */
typedef struct WorldObjWordSlot {
    s32 word;
} WorldObjWordSlot;

/* 3-byte RGB color override stored in kWorldTable_0025..0027. */
typedef struct WorldObjRgbColor {
    u8 r;
    u8 g;
    u8 b;
} WorldObjRgbColor;

/* Signed 90-entry lighting flicker table view for kWorldTable_0009. */
typedef struct WorldObjFlickerLut {
    s8 entries[WORLD_OBJ_FLICKER_PERIOD];
} WorldObjFlickerLut;

/* 64-byte N64 matrix buffer (holds either Matrix4f or fixed-point Mtx). */
typedef struct WorldObjMtxBuf {
    u32 words[16];
} WorldObjMtxBuf;

STATIC_ASSERT(sizeof(WorldObjMtxBuf) == 0x40U, "WorldObjMtxBuf size mismatch");

/* Streamed cache entry handle whose first word points to payload data. */
typedef struct WorldObjCacheHandle {
    void *data;
} WorldObjCacheHandle;

/* Baked per-vertex packed RGB light-delta stream (offset 0x08 after 8-byte header). */
typedef struct WorldObjBakedDeltaBlock {
    u32 reserved_00[2]; /* TODO: identify baked delta header words 0x00-0x07 */
    u32 packed_rgb[1];  /* 0x08: packed [unused:8, r:8, g:8, b:8] signed deltas */
} WorldObjBakedDeltaBlock;

STATIC_ASSERT(offsetof(WorldObjBakedDeltaBlock, packed_rgb) == 0x08U,
              "WorldObjBakedDeltaBlock packed_rgb mismatch");

/* Standard 16-byte N64 Vtx layout with lighting flag bits and RGB color bytes. */
typedef struct WorldObjLitVertex {
    s16 pos[3]; /* 0x00: vertex position */
    u16 flag;   /* 0x06: bit 0x80 skips vertex color write */
    s16 tc[2];  /* 0x08: texture coordinates */
    u8 r;       /* 0x0C: red channel */
    u8 g;       /* 0x0D: green channel */
    u8 b;       /* 0x0E: blue channel */
    u8 a;       /* 0x0F: alpha channel */
} WorldObjLitVertex;

STATIC_ASSERT(sizeof(WorldObjLitVertex) == 0x10U, "WorldObjLitVertex size mismatch");
STATIC_ASSERT(offsetof(WorldObjLitVertex, flag) == 0x06U, "WorldObjLitVertex flag mismatch");
STATIC_ASSERT(offsetof(WorldObjLitVertex, r) == 0x0CU, "WorldObjLitVertex r mismatch");

/* Per-chunk lit vertex block indexed via a SwarmOffsetTable. */
typedef struct WorldObjLitVertexChunk {
    u32 reserved_00;            /* TODO: identify vertex chunk header word at 0x00 */
    s32 count;                  /* 0x04: number of vertices in chunk */
    WorldObjLitVertex verts[1]; /* 0x08: vertex array */
} WorldObjLitVertexChunk;

STATIC_ASSERT(offsetof(WorldObjLitVertexChunk, count) == 0x04U,
              "WorldObjLitVertexChunk count mismatch");
STATIC_ASSERT(offsetof(WorldObjLitVertexChunk, verts) == 0x08U,
              "WorldObjLitVertexChunk verts mismatch");

/* Header for mode-1 animated lit-vertex cache buffers. */
typedef struct WorldObjLitAnimHeader {
    s32 mode;            /* 0x00: 1 = animated flicker vertices */
    u32 vtx_table_off;   /* 0x04: byte offset to vertex chunk SwarmOffsetTable */
    u32 base_colors_off; /* 0x08: byte offset to base RGBA color array */
    u32 sentinel;        /* 0x0C: 0xDEADBEEF marker */
} WorldObjLitAnimHeader;

STATIC_ASSERT(sizeof(WorldObjLitAnimHeader) == 0x10U, "WorldObjLitAnimHeader size mismatch");

/* Header for mode-0 static lit-vertex cache buffers. */
typedef struct WorldObjLitStaticBuffer {
    s32 mode;                      /* 0x00: 0 = static lit vertices */
    u32 reserved_04;               /* TODO: identify word at 0x04 */
    SwarmOffsetTable inline_table; /* 0x08: inline vertex chunk offset table */
} WorldObjLitStaticBuffer;

STATIC_ASSERT(offsetof(WorldObjLitStaticBuffer, inline_table) == 0x08U,
              "WorldObjLitStaticBuffer inline_table mismatch");

/* Union view of a cached lit-vertex buffer (static or animated). */
typedef union WorldObjLitBuffer {
    WorldObjLitAnimHeader anim;
    WorldObjLitStaticBuffer static_buf;
    u8 raw_bytes[1];
} WorldObjLitBuffer;

/* Spatial light volume entry stored in section offset-table entry 2 (stride 0xC0). */
typedef struct WorldObjLightEntry {
    u32 reserved_00[40]; /* TODO: map light transform and color payload 0x00-0x9F */
    BBox3f bounds;       /* 0xA0: world-space bounding box */
    u8 reserved_b8[2];   /* TODO: identify bytes 0xB8-0xB9 */
    u8 flicker_mode;     /* 0xBA: non-zero enables animated vertex flicker */
    u8 reserved_bb;      /* TODO: identify byte at 0xBB */
    u8 color_index;      /* 0xBC: phase seed for flicker table lookup */
    u8 reserved_bd[3];   /* TODO: trailing bytes 0xBD-0xBF */
} WorldObjLightEntry;

STATIC_ASSERT(sizeof(WorldObjLightEntry) == 0xC0U, "WorldObjLightEntry size mismatch");
STATIC_ASSERT(offsetof(WorldObjLightEntry, bounds) == 0xA0U, "WorldObjLightEntry bounds mismatch");
STATIC_ASSERT(offsetof(WorldObjLightEntry, flicker_mode) == 0xBAU,
              "WorldObjLightEntry flicker_mode mismatch");
STATIC_ASSERT(offsetof(WorldObjLightEntry, color_index) == 0xBCU,
              "WorldObjLightEntry color_index mismatch");

/* Light volume table header stored at section offset-table entry 2. */
typedef struct WorldObjLightTable {
    u32 reserved_00;               /* TODO: identify light table header word at 0x00 */
    s32 count;                     /* 0x04: number of light entries */
    WorldObjLightEntry entries[1]; /* 0x08: light volume array */
} WorldObjLightTable;

STATIC_ASSERT(offsetof(WorldObjLightTable, count) == 0x04U, "WorldObjLightTable count mismatch");
STATIC_ASSERT(offsetof(WorldObjLightTable, entries) == 0x08U,
              "WorldObjLightTable entries mismatch");

/* Scene registry entry pairing a region offset-table handle with its 2D bounds. */
typedef struct WorldObjSceneRegionSlot {
    SwarmOffsetTable **table_handle;
    void *bounds_2d;
} WorldObjSceneRegionSlot;

/* Scene registry layout starting at the region table count (gSceneRegistry + 0x15E0). */
typedef struct WorldObjSceneRegistry {
    u8 reserved_header[0x15E0];         /* TODO: map earlier gSceneRegistry fields */
    s32 region_count;                   /* 0x15E0: number of loaded scene regions */
    WorldObjSceneRegionSlot regions[1]; /* 0x15E4: region slot array */
} WorldObjSceneRegistry;

STATIC_ASSERT(offsetof(WorldObjSceneRegistry, region_count) == 0x15E0U,
              "WorldObjSceneRegistry region_count mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldObjSceneRegistry, regions) == 0x15E4U,
              "WorldObjSceneRegistry regions mismatch");
STATIC_ASSERT(sizeof(WorldObjSceneRegionSlot) == 0x08U,
              "WorldObjSceneRegionSlot size mismatch");
#endif

/* Collision sector record (stride 0x20). */
typedef struct WorldObjSector {
    u32 reserved_00[8]; /* TODO: map sector fields 0x00-0x1F */
} WorldObjSector;

STATIC_ASSERT(sizeof(WorldObjSector) == 0x20U, "WorldObjSector size mismatch");

/* Compact static object placement descriptor consumed by WorldObj_Update_0009. */
typedef struct WorldObjCompactStaticDesc {
    s32 surface_id;      /* 0x00: surface/lighting identifier */
    f32 scale;           /* 0x04: uniform scale */
    u16 obj_id;          /* 0x08: static object ID */
    u16 sector_idx;      /* 0x0A: sector array index (0xFFFF = none) */
    u16 flags;           /* 0x0C: static object flags */
    u16 group_id;        /* 0x0E: render group ID */
    s16 pos_y_quantized; /* 0x10: signed quantized Y coordinate (scaled by 5.12) */
    s8 min_x_delta;      /* 0x12: signed local min-X delta (scaled by 10.24) */
    s8 max_x_delta;      /* 0x13: signed local max-X delta (scaled by 10.24) */
    s8 min_y_delta;      /* 0x14: signed local min-Y delta (scaled by 10.24) */
    s8 max_y_delta;      /* 0x15: signed local max-Y delta (scaled by 10.24) */
    s8 min_z_delta;      /* 0x16: signed local min-Z delta (scaled by 10.24) */
    s8 max_z_delta;      /* 0x17: signed local max-Z delta (scaled by 10.24) */
    u8 orient_flags;     /* 0x18: bits 0..1 = quarter-turn yaw, 0x10 = neg X, 0x20 = neg Z */
    u8 pos_x_quantized;  /* 0x19: unsigned quantized X offset */
    u8 pos_z_quantized;  /* 0x1A: unsigned quantized Z offset */
    u8 reserved_1b;      /* TODO: alignment byte at 0x1B */
} WorldObjCompactStaticDesc;

STATIC_ASSERT(sizeof(WorldObjCompactStaticDesc) == 0x1CU,
              "WorldObjCompactStaticDesc size mismatch");
STATIC_ASSERT(offsetof(WorldObjCompactStaticDesc, pos_y_quantized) == 0x10U,
              "WorldObjCompactStaticDesc pos_y_quantized mismatch");
STATIC_ASSERT(offsetof(WorldObjCompactStaticDesc, orient_flags) == 0x18U,
              "WorldObjCompactStaticDesc orient_flags mismatch");
STATIC_ASSERT(offsetof(WorldObjCompactStaticDesc, pos_z_quantized) == 0x1AU,
              "WorldObjCompactStaticDesc pos_z_quantized mismatch");

/* Full static object placement descriptor consumed by WorldObj_Update_0010. */
typedef struct WorldObjFullStaticDesc {
    s32 surface_id;  /* 0x00: surface/lighting identifier */
    Vec3f pos;       /* 0x04: world-space position */
    Vec3f scale;     /* 0x10: non-uniform XYZ scale */
    u16 min_x_half;  /* 0x1C: encoded local min-X offset (decoded by ActorFx_Calc_0066) */
    u16 min_y_half;  /* 0x1E: encoded local min-Y offset */
    u16 min_z_half;  /* 0x20: encoded local min-Z offset */
    u16 max_x_half;  /* 0x22: encoded local max-X offset */
    u16 max_y_half;  /* 0x24: encoded local max-Y offset */
    u16 max_z_half;  /* 0x26: encoded local max-Z offset */
    u16 obj_id;      /* 0x28: static object ID */
    u16 sector_idx;  /* 0x2A: sector array index (0xFFFF = none) */
    u16 group_id;    /* 0x2C: render group ID */
    u8 flags;        /* 0x2E: static object flags (zero-extended to u16) */
    s8 quat_x;       /* 0x2F: quantized quaternion X (/ 127.0) */
    s8 quat_y;       /* 0x30: quantized quaternion Y (/ 127.0) */
    s8 quat_z;       /* 0x31: quantized quaternion Z (/ 127.0) */
    s8 quat_w;       /* 0x32: quantized quaternion W (/ 127.0) */
    u8 reserved_33;  /* TODO: alignment byte at 0x33 */
} WorldObjFullStaticDesc;

STATIC_ASSERT(sizeof(WorldObjFullStaticDesc) == 0x34U, "WorldObjFullStaticDesc size mismatch");
STATIC_ASSERT(offsetof(WorldObjFullStaticDesc, min_x_half) == 0x1CU,
              "WorldObjFullStaticDesc min_x_half mismatch");
STATIC_ASSERT(offsetof(WorldObjFullStaticDesc, obj_id) == 0x28U,
              "WorldObjFullStaticDesc obj_id mismatch");
STATIC_ASSERT(offsetof(WorldObjFullStaticDesc, flags) == 0x2EU,
              "WorldObjFullStaticDesc flags mismatch");
STATIC_ASSERT(offsetof(WorldObjFullStaticDesc, quat_w) == 0x32U,
              "WorldObjFullStaticDesc quat_w mismatch");

/* Static world object runtime instance initialized by WorldObj_Update_0009 / 0010. */
typedef struct WorldObjStatic {
    u8 type_id;                   /* 0x00: entity type (0 = static world object) */
    u8 reserved_01;               /* TODO: alignment byte at 0x01 */
    u16 obj_id;                   /* 0x02: static object ID */
    Vec3f pos;                    /* 0x04: world-space position */
    WorldObjSector *sector;       /* 0x10: owning sector pointer (or NULL) */
    s32 render_group_addr;        /* 0x14: render group descriptor pointer/address */
    s32 rom_index_addr;           /* 0x18: ROM address of static object index table */
    s32 geom_rom_addr;            /* 0x1C: cached ROM address of static geometry */
    u32 reserved_20[2];           /* TODO: geometry size and section handle at 0x20-0x27 */
    WorldObjMtxBuf transform_mtx; /* 0x28: 0x40-byte transform matrix */
    BBox3f bounds;                /* 0x68: world-space bounding box */
    u32 light_cache_id;           /* 0x80: per-object lit-vertex cache key suffix */
    s32 surface_id;               /* 0x84: surface/lighting identifier */
    u16 flags;                    /* 0x88: bit 0x40 = float-matrix/disabled static mode */
    u8 last_frame_tag;            /* 0x8A: last rendered frame tag */
    u8 reserved_8b;               /* TODO: alignment byte at 0x8B */
} WorldObjStatic;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldObjStatic, pos) == 0x04U, "WorldObjStatic pos mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, sector) == 0x10U, "WorldObjStatic sector mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, render_group_addr) == 0x14U,
              "WorldObjStatic render_group_addr mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, rom_index_addr) == 0x18U,
              "WorldObjStatic rom_index_addr mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, geom_rom_addr) == 0x1CU,
              "WorldObjStatic geom_rom_addr mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, transform_mtx) == 0x28U,
              "WorldObjStatic transform_mtx mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, bounds) == 0x68U, "WorldObjStatic bounds mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, light_cache_id) == 0x80U,
              "WorldObjStatic light_cache_id mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, surface_id) == 0x84U,
              "WorldObjStatic surface_id mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, flags) == 0x88U, "WorldObjStatic flags mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, last_frame_tag) == 0x8AU,
              "WorldObjStatic last_frame_tag mismatch");
#endif

#endif /* WORLD_STATIC_OBJECTS_PART01_H */
