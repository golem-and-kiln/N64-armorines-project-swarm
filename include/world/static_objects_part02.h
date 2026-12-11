#ifndef WORLD_STATIC_OBJECTS_PART02_H
#define WORLD_STATIC_OBJECTS_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

#define WORLD_OBJ_FLAG_DISABLED         0x0040U
#define WORLD_OBJ_EVENT_ALWAYS_SPAWN    8U
#define WORLD_OBJ_LIT_MODE_ANIMATED     1
#define WORLD_OBJ_LIT_MODE_STATIC       0
#define WORLD_OBJ_VTX_FLICKER_MASK      0x0070U
#define WORLD_OBJ_VTX_SHIFT_MASK        0x000CU
#define WORLD_OBJ_FLICKER_LUT_MASK      0x003FU
#define WORLD_OBJ_LIGHT_ID_BASE         0x00380000
#define WORLD_OBJ_LIGHT_ID_MAX          0x003FFFFF
#define WORLD_OBJ_INDEX_BLOCK_BYTES     0x18
#define WORLD_OBJ_INVALID_INDEX         0xFFFFU
#define WORLD_OBJ_SIMPLE_PROP_TYPE      3U
#define WORLD_OBJ_PROP_FLAG_ACTIVE      0x0002U
#define WORLD_OBJ_PROP_FLAG_GROWING     0x0010U
#define WORLD_OBJ_YAW_BYTE_TO_RAD       0.024736950173974037f
#define WORLD_OBJ_DEFAULT_SCALE         0.3499999940395355f
#define WORLD_OBJ_GROW_SCALE_RATE       0.46666666865348816f
#define WORLD_OBJ_GROW_TIME_STEP        0.06666666666666667
#define WORLD_OBJ_GROW_DURATION         0.75
#define WORLD_OBJ_SHADOW_RADIUS_SCALE   0.5
#define WORLD_OBJ_SHADOW_HEIGHT_FALLOFF 0.1
#define WORLD_OBJ_SHADOW_ALPHA          0x96
#define WORLD_OBJ_POS_WRAP_LIMIT        20000.0f

/* Single 32-bit word view for untyped byte-array global buffers. */
typedef struct WorldObjWordSlot {
    s32 word;
} WorldObjWordSlot;

/* Frame delta timing view for kCameraTable_0008. */
typedef struct WorldObjTimingGlobals {
    u32 reserved_00; /* TODO: identify timing word at 0x00 */
    f32 frame_delta; /* 0x04: per-frame step scaling factor */
} WorldObjTimingGlobals;

STATIC_ASSERT(offsetof(WorldObjTimingGlobals, frame_delta) == 0x04U,
              "WorldObjTimingGlobals frame_delta mismatch");

/* World lighting override state view for gWorldState_0099. */
typedef struct WorldObjWorldFlags {
    u32 reserved_00[29];    /* TODO: identify world state words 0x00-0x73 */
    s32 override_lit_color; /* 0x74: non-zero forces kWorldTable_0025 RGB override */
} WorldObjWorldFlags;

STATIC_ASSERT(offsetof(WorldObjWorldFlags, override_lit_color) == 0x74U,
              "WorldObjWorldFlags override_lit_color mismatch");

/* 3-byte RGB color override stored in kWorldTable_0025. */
typedef struct WorldObjRgbColor {
    u8 r;
    u8 g;
    u8 b;
} WorldObjRgbColor;

/* 4-byte base RGBA vertex color entry used by animated vertex lighting. */
typedef struct WorldObjColor4 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} WorldObjColor4;

STATIC_ASSERT(sizeof(WorldObjColor4) == 0x04U, "WorldObjColor4 size mismatch");

/* Signed 64-entry lighting flicker table view for kWorldTable_0009. */
typedef struct WorldObjFlickerLut {
    s8 entries[64];
} WorldObjFlickerLut;

/* 64-byte N64 fixed-point matrix buffer. */
typedef struct WorldObjMtxBuf {
    u32 words[16];
} WorldObjMtxBuf;

STATIC_ASSERT(sizeof(WorldObjMtxBuf) == 0x40U, "WorldObjMtxBuf size mismatch");

/* 24-byte N64 Lights1 block (Ambient + Light). */
typedef struct WorldObjLightSlot {
    u32 words[6];
} WorldObjLightSlot;

STATIC_ASSERT(sizeof(WorldObjLightSlot) == 0x18U, "WorldObjLightSlot size mismatch");

/* Streamed cache entry handle whose first word points to payload data. */
typedef struct WorldObjCacheHandle {
    void *data;
} WorldObjCacheHandle;

/* Cache request slot passed to streamed-resource build callbacks. */
typedef struct WorldObjCacheSlot {
    WorldObjCacheHandle *entry;
} WorldObjCacheSlot;

/* Per-object render group metadata referenced at offset 0x14. */
typedef struct WorldObjRenderGroup {
    u8 reserved_00[0x0E]; /* TODO: identify render group header bytes 0x00-0x0D */
    s8 group_index;       /* 0x0E: render group index */
    u8 reserved_0f[0x03]; /* TODO: identify render group bytes 0x0F-0x11 */
    s8 anim_frame;        /* 0x12: render group animation frame */
} WorldObjRenderGroup;

STATIC_ASSERT(offsetof(WorldObjRenderGroup, group_index) == 0x0EU,
              "WorldObjRenderGroup group_index mismatch");
STATIC_ASSERT(offsetof(WorldObjRenderGroup, anim_frame) == 0x12U,
              "WorldObjRenderGroup anim_frame mismatch");

/* Standard 16-byte N64 Vtx layout with flicker flag bits and RGB color bytes. */
typedef struct WorldObjLitVertex {
    s16 pos[3]; /* 0x00: vertex position */
    u16 flag;   /* 0x06: bits 4..6 = flicker phase, bits 2..3 = shift */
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
    u32 base_colors_off; /* 0x08: byte offset to base WorldObjColor4 array */
} WorldObjLitAnimHeader;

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

/* Pre-baked RGB555 vertex light stream stored in section table entry 3. */
typedef struct WorldObjPackedLightBlock {
    u32 reserved_00;      /* TODO: identify light block header word at 0x00 */
    s32 color_count;      /* 0x04: non-zero when pre-baked RGB555 colors are present */
    u16 packed_colors[1]; /* 0x08: RGB555 packed vertex colors */
} WorldObjPackedLightBlock;

STATIC_ASSERT(offsetof(WorldObjPackedLightBlock, color_count) == 0x04U,
              "WorldObjPackedLightBlock color_count mismatch");
STATIC_ASSERT(offsetof(WorldObjPackedLightBlock, packed_colors) == 0x08U,
              "WorldObjPackedLightBlock packed_colors mismatch");

/* Static-object spawned event entry (stride 0x1C). */
typedef struct WorldObjStaticEvent {
    u16 reserved_00; /* TODO: identify event header halfword at 0x00 */
    u16 event_type;  /* 0x02: event type ID */
    u32 reserved_04; /* TODO: identify event header word at 0x04 */
    Vec3f local_pos; /* 0x08: object-space anchor position */
    s32 event_arg_a; /* 0x14: first event argument */
    s32 event_arg_b; /* 0x18: second event argument */
} WorldObjStaticEvent;

STATIC_ASSERT(sizeof(WorldObjStaticEvent) == 0x1CU, "WorldObjStaticEvent size mismatch");
STATIC_ASSERT(offsetof(WorldObjStaticEvent, local_pos) == 0x08U,
              "WorldObjStaticEvent local_pos mismatch");

/* Static-object event table loaded from index entry 3. */
typedef struct WorldObjEventTable {
    u32 reserved_00;               /* TODO: identify event table header word at 0x00 */
    s32 count;                     /* 0x04: number of static events */
    WorldObjStaticEvent events[1]; /* 0x08: event record array */
} WorldObjEventTable;

STATIC_ASSERT(offsetof(WorldObjEventTable, events) == 0x08U,
              "WorldObjEventTable events mismatch");

/* Static world geometry instance with cached lit vertices and events. */
typedef struct WorldObjStatic {
    u32 reserved_00[5];                /* TODO: identify static object header words 0x00-0x13 */
    WorldObjRenderGroup *render_group; /* 0x14: render group/animation frame descriptor */
    void *rom_index_base;              /* 0x18: ROM address of static object index table */
    s32 geom_rom_addr;                 /* 0x1C: cached ROM address of static geometry */
    u32 geom_size;                     /* 0x20: cached byte size of static geometry */
    SwarmOffsetTable **section_handle; /* 0x24: level section offset-table handle */
    WorldObjMtxBuf transform_mtx;      /* 0x28: 0x40-byte transform matrix */
    BBox3f bounds;                     /* 0x68: world-space bounding box */
    u32 light_cache_id;                /* 0x80: per-object lit-vertex cache key suffix */
    u32 reserved_84;                   /* TODO: identify word at 0x84 */
    u16 flags;                         /* 0x88: bit 0x40 = disabled/hidden */
    u8 last_frame_tag;                 /* 0x8A: last rendered frame tag */
    u8 reserved_8b;                    /* TODO: alignment byte at 0x8B */
    s32 light_entry_index;             /* 0x8C: index into section light-block table */
} WorldObjStatic;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldObjStatic, render_group) == 0x14U, "WorldObjStatic render_group mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, rom_index_base) == 0x18U, "WorldObjStatic rom_index_base mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, geom_rom_addr) == 0x1CU, "WorldObjStatic geom_rom_addr mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, section_handle) == 0x24U, "WorldObjStatic section_handle mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, transform_mtx) == 0x28U, "WorldObjStatic transform_mtx mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, bounds) == 0x68U, "WorldObjStatic bounds mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, light_cache_id) == 0x80U, "WorldObjStatic light_cache_id mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, flags) == 0x88U, "WorldObjStatic flags mismatch");
STATIC_ASSERT(offsetof(WorldObjStatic, light_entry_index) == 0x8CU, "WorldObjStatic light_entry_index mismatch");
#endif

/* Collision sector record (stride 0x20). */
typedef struct WorldObjSector {
    u32 reserved_00[7]; /* TODO: identify sector fields 0x00-0x1B */
    s32 surface_id;     /* 0x1C: sector surface/lighting identifier */
} WorldObjSector;

STATIC_ASSERT(sizeof(WorldObjSector) == 0x20U, "WorldObjSector size mismatch");
STATIC_ASSERT(offsetof(WorldObjSector, surface_id) == 0x1CU, "WorldObjSector surface_id mismatch");

/* Initialization descriptor for a simple world prop (size 0x20). */
typedef struct WorldObjSimplePropDesc {
    s32 surface_id; /* 0x00: initial surface/lighting identifier */
    Vec3f pos;      /* 0x04: initial world-space position */
    f32 radius;     /* 0x10: bounding box half-extent */
    u16 prop_id;    /* 0x14: prop subtype/ID */
    u16 sector_idx; /* 0x16: sector array index (0xFFFF = none) */
    u16 flags;      /* 0x18: initial prop flags */
    u16 aux_1a;     /* 0x1A: auxiliary halfword copied to prop+0x17E */
    u16 group_id;   /* 0x1C: render group ID (0xFFFF = default group) */
    s8 yaw_byte;    /* 0x1E: quantized yaw byte */
    u8 reserved_1f; /* TODO: alignment byte at 0x1F */
} WorldObjSimplePropDesc;

STATIC_ASSERT(sizeof(WorldObjSimplePropDesc) == 0x20U, "WorldObjSimplePropDesc size mismatch");

/* Simple world prop instance (stride 0x1A8). */
typedef struct WorldObjSimpleProp {
    u8 type_id;                        /* 0x00: entity type (3 = simple prop) */
    u8 reserved_01;                    /* TODO: alignment byte at 0x01 */
    u16 prop_id;                       /* 0x02: prop subtype/ID */
    Vec3f pos;                         /* 0x04: world-space position */
    WorldObjSector *sector;            /* 0x10: owning sector pointer (or NULL) */
    WorldObjRenderGroup *render_group; /* 0x14: render group/animation frame descriptor */
    u32 reserved_18[10];               /* TODO: identify prop fields 0x18-0x3F */
    void *rom_index_base;              /* 0x40: ROM address of simple object index table */
    u32 reserved_44;                   /* TODO: identify word at 0x44 */
    WorldObjMtxBuf model_mtx[2];       /* 0x48: double-buffered model N64 matrices */
    WorldObjMtxBuf shadow_mtx[2];      /* 0xC8: double-buffered shadow N64 matrices */
    u32 reserved_148[3];               /* TODO: identify prop fields 0x148-0x153 */
    f32 yaw;                           /* 0x154: yaw angle in radians */
    u32 reserved_158;                  /* TODO: identify word at 0x158 */
    BBox3f bounds;                     /* 0x15C: world-space bounding box */
    f32 scale;                         /* 0x174: uniform model scale */
    f32 y_offset;                      /* 0x178: vertical render offset */
    u16 flags;                         /* 0x17C: bit 0x02 = active, bit 0x10 = growing */
    u16 aux_17e;                       /* 0x17E: auxiliary halfword from descriptor */
    f32 grow_timer;                    /* 0x180: pop-in scale timer */
    u32 reserved_184;                  /* TODO: identify word at 0x184 */
    WorldObjLightSlot lights;          /* 0x188: N64 Lights1 block */
    s32 surface_id;                    /* 0x1A0: current sector/default surface ID */
    u8 render_frame_tag;               /* 0x1A4: last matrix-update frame tag */
    u8 update_frame_tag;               /* 0x1A5: last logic-update frame tag */
    u16 reserved_1a6;                  /* TODO: trailing alignment halfword */
} WorldObjSimpleProp;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldObjSimpleProp) == 0x1A8U, "WorldObjSimpleProp size mismatch");
STATIC_ASSERT(offsetof(WorldObjSimpleProp, rom_index_base) == 0x40U, "WorldObjSimpleProp rom_index_base mismatch");
STATIC_ASSERT(offsetof(WorldObjSimpleProp, model_mtx) == 0x48U, "WorldObjSimpleProp model_mtx mismatch");
STATIC_ASSERT(offsetof(WorldObjSimpleProp, shadow_mtx) == 0xC8U, "WorldObjSimpleProp shadow_mtx mismatch");
STATIC_ASSERT(offsetof(WorldObjSimpleProp, yaw) == 0x154U, "WorldObjSimpleProp yaw mismatch");
STATIC_ASSERT(offsetof(WorldObjSimpleProp, bounds) == 0x15CU, "WorldObjSimpleProp bounds mismatch");
STATIC_ASSERT(offsetof(WorldObjSimpleProp, scale) == 0x174U, "WorldObjSimpleProp scale mismatch");
STATIC_ASSERT(offsetof(WorldObjSimpleProp, flags) == 0x17CU, "WorldObjSimpleProp flags mismatch");
STATIC_ASSERT(offsetof(WorldObjSimpleProp, lights) == 0x188U, "WorldObjSimpleProp lights mismatch");
STATIC_ASSERT(offsetof(WorldObjSimpleProp, surface_id) == 0x1A0U, "WorldObjSimpleProp surface_id mismatch");
STATIC_ASSERT(offsetof(WorldObjSimpleProp, render_frame_tag) == 0x1A4U, "WorldObjSimpleProp render_frame_tag mismatch");
#endif

#endif /* WORLD_STATIC_OBJECTS_PART02_H */
