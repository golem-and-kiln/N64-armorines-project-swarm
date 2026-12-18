#ifndef WORLD_GRID_FRUSTUM_CELL_DISPATCH_H
#define WORLD_GRID_FRUSTUM_CELL_DISPATCH_H

#include "common.h"
#include "types/swarm_structs.h"

/* Viewport mode values from gWorldState_0094::viewport_mode. */
#define WORLD_GRID_VIEWPORT_MODE_ALT          1U
#define WORLD_GRID_VIEWPORT_MODE_COMPACT      2U

/* Layer visibility bit masks selected by viewport_mode. */
#define WORLD_GRID_VIEWPORT_MASK_DEFAULT      0x00000800U
#define WORLD_GRID_VIEWPORT_MASK_ALT          0x00000400U
#define WORLD_GRID_VIEWPORT_MASK_COMPACT      0x00000008U

/* Tag table entry ID checked to gate special-queue submission. */
#define WORLD_GRID_SPECIAL_TAG_ID             0x0033U

/* Maximum number of entries in the special and deferred render queues. */
#define WORLD_GRID_QUEUE_CAPACITY             0x40

/* Camera actor flag selecting tight frustum clip ratio (FRUSTRATIO_1 vs FRUSTRATIO_2). */
#define WORLD_GRID_CAM_ACTOR_FLAG_TIGHT_CLIP  0x00000100U

/* Static world object flag bits (WorldGridStaticObj::flags_88). */
#define WORLD_GRID_STATIC_FLAG_DEFERRED       0x0004U
#define WORLD_GRID_STATIC_FLAG_SPECIAL_QUEUE  0x0008U

/* Dynamic prop object flag bits (WorldGridPropObj::flags_17c). */
#define WORLD_GRID_PROP_FLAG_HIDDEN           0x0001U
#define WORLD_GRID_PROP_FLAG_VISIBLE          0x0002U
#define WORLD_GRID_PROP_FLAG_DEFERRED         0x0020U

/* Pose IDs filtered during dynamic prop visibility checks. */
#define WORLD_GRID_POSE_FILTER_ALT_BASE       0x06B5U
#define WORLD_GRID_POSE_FILTER_ALT_COUNT      2U
#define WORLD_GRID_POSE_FILTER_DEFAULT_A      0x06B2U
#define WORLD_GRID_POSE_FILTER_DEFAULT_B      0x06ABU

/* COP0 Count profiler exponential moving average weights and microsecond conversion. */
#define WORLD_GRID_PROF_EMA_KEEP              0.9700000286102295f
#define WORLD_GRID_PROF_EMA_NEW               0.029999999329447746f
#define WORLD_GRID_COP0_TICKS_NUM             64ULL
#define WORLD_GRID_COP0_TICKS_DEN             3000ULL

/* N64 RDP/RSP display list commands emitted for world grid pass setup. */
#define WORLD_GRID_RDP_PIPESYNC               0xE7000000U
#define WORLD_GRID_RDP_SETOTHERMODE_H         0xE3000A01U
#define WORLD_GRID_RDP_CYCLE_MODE_DATA        0x00100000U
#define WORLD_GRID_RSP_MOVEWORD_CLIP_RNX      0xDB040004U
#define WORLD_GRID_RSP_MOVEWORD_CLIP_RNY      0xDB04000CU
#define WORLD_GRID_RSP_MOVEWORD_CLIP_RPX      0xDB040014U
#define WORLD_GRID_RSP_MOVEWORD_CLIP_RPY      0xDB04001CU
#define WORLD_GRID_CLIP_RATIO_1_POS           0x00000001U
#define WORLD_GRID_CLIP_RATIO_1_NEG           0x0000FFFFU
#define WORLD_GRID_CLIP_RATIO_2_POS           0x00000002U
#define WORLD_GRID_CLIP_RATIO_2_NEG           0x0000FFFEU

/* 32-bit signed integer view over byte-typed global state arrays. */
typedef struct WorldGridIntSlot {
    s32 value;
} WorldGridIntSlot;

STATIC_ASSERT(sizeof(WorldGridIntSlot) == 0x04U, "WorldGridIntSlot size mismatch");

/* 64-bit N64 RDP/RSP display list command entry. */
typedef struct WorldGridRdpCommand {
    u32 w0;
    u32 w1;
} WorldGridRdpCommand;

STATIC_ASSERT(sizeof(WorldGridRdpCommand) == 0x08U, "WorldGridRdpCommand size mismatch");

/* Per-pass COP0 Count profiling accumulator (0x30 bytes). */
typedef struct WorldGridProfileTimer {
    s32 active;          /* 0x00 */
    u32 start_count;     /* 0x04 */
    u32 pad_08[2];  /* 0x08: unreferenced padding */
    s32 last_frame_tag;  /* 0x10 */
    s32 prev_call_count; /* 0x14 */
    s32 call_count;      /* 0x18 */
    u32 pad_1c;     /* 0x1C: unreferenced padding */
    f32 prev_accum_us;   /* 0x20 */
    f32 accum_us;        /* 0x24 */
    f32 smoothed_avg_us; /* 0x28 */
    u32 pad_2c;     /* 0x2C: unreferenced padding */
} WorldGridProfileTimer;

STATIC_ASSERT(sizeof(WorldGridProfileTimer) == 0x30U, "WorldGridProfileTimer size mismatch");
STATIC_ASSERT(offsetof(WorldGridProfileTimer, start_count) == 0x04U,
              "WorldGridProfileTimer start_count mismatch");
STATIC_ASSERT(offsetof(WorldGridProfileTimer, last_frame_tag) == 0x10U,
              "WorldGridProfileTimer last_frame_tag mismatch");
STATIC_ASSERT(offsetof(WorldGridProfileTimer, call_count) == 0x18U,
              "WorldGridProfileTimer call_count mismatch");
STATIC_ASSERT(offsetof(WorldGridProfileTimer, accum_us) == 0x24U,
              "WorldGridProfileTimer accum_us mismatch");
STATIC_ASSERT(offsetof(WorldGridProfileTimer, smoothed_avg_us) == 0x28U,
              "WorldGridProfileTimer smoothed_avg_us mismatch");

/* Global render layer and viewport mode configuration overlaid on gWorldState_0094. */
typedef struct WorldGridRenderConfig {
    u32 render_layer_mask;  /* 0x00 */
    u8 pad_04[0x0DU];  /* 0x04: unreferenced padding */
    u8 viewport_mode;       /* 0x11 */
} WorldGridRenderConfig;

STATIC_ASSERT(offsetof(WorldGridRenderConfig, viewport_mode) == 0x11U,
              "WorldGridRenderConfig viewport_mode mismatch");

/* Shared layer-mask header referenced by static objects and dynamic props. */
typedef struct WorldGridLayerInfo {
    u32 pad_00;   /* 0x00: unreferenced padding */
    u32 layer_mask_04; /* 0x04 */
} WorldGridLayerInfo;

STATIC_ASSERT(offsetof(WorldGridLayerInfo, layer_mask_04) == 0x04U,
              "WorldGridLayerInfo layer_mask_04 mismatch");

/* Lookup table of u16 tag IDs referenced from WorldGridContext::tag_table_74. */
typedef struct WorldGridTagTable {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 count;       /* 0x04 */
    u16 ids[1];      /* 0x08 */
} WorldGridTagTable;

STATIC_ASSERT(offsetof(WorldGridTagTable, count) == 0x04U, "WorldGridTagTable count mismatch");
STATIC_ASSERT(offsetof(WorldGridTagTable, ids) == 0x08U, "WorldGridTagTable ids mismatch");

/* 2D horizontal (XZ) bounding rectangle for a world grid cell. */
typedef struct WorldGridCellBounds2D {
    f32 min_x; /* 0x00 */
    f32 min_z; /* 0x04 */
    f32 max_x; /* 0x08 */
    f32 max_z; /* 0x0C */
} WorldGridCellBounds2D;

STATIC_ASSERT(sizeof(WorldGridCellBounds2D) == 0x10U, "WorldGridCellBounds2D size mismatch");

/* World grid cell descriptor pairing a streamable chunk handle with its XZ bounds. */
typedef struct WorldGridCellEntry {
    SwarmOffsetTable **chunk_handle;        /* 0x00 */
    const WorldGridCellBounds2D *bounds_xz; /* 0x04 */
} WorldGridCellEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldGridCellEntry) == 0x08U, "WorldGridCellEntry size mismatch");
STATIC_ASSERT(offsetof(WorldGridCellEntry, bounds_xz) == 0x04U,
              "WorldGridCellEntry bounds_xz mismatch");
#endif

/* Static world geometry object entry (0x90 bytes on N64) stored in chunk section 0. */
typedef struct WorldGridStaticObj {
    u16 pad_00;                        /* 0x00: unreferenced padding */
    u16 tag_index_02;                       /* 0x02 */
    u8 pad_04[0x10U];                  /* 0x04: unreferenced padding */
    const WorldGridLayerInfo *layer_info_14;/* 0x14 */
    u8 pad_18[0x0CU];                  /* 0x18: unreferenced padding */
    SwarmOffsetTable **chunk_handle_24;     /* 0x24 */
    u8 pad_28[0x40U];                  /* 0x28: unreferenced padding */
    BBox3f bounds_68;                       /* 0x68..0x7F */
    u32 pad_80;                        /* 0x80: unreferenced padding */
    u32 visibility_mask_84;                 /* 0x84 */
    u16 flags_88;                           /* 0x88 */
    u8 pad_8a[0x06U];                  /* 0x8A: unreferenced padding */
} WorldGridStaticObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldGridStaticObj) == 0x90U, "WorldGridStaticObj size mismatch");
STATIC_ASSERT(offsetof(WorldGridStaticObj, tag_index_02) == 0x02U,
              "WorldGridStaticObj tag_index_02 mismatch");
STATIC_ASSERT(offsetof(WorldGridStaticObj, layer_info_14) == 0x14U,
              "WorldGridStaticObj layer_info_14 mismatch");
STATIC_ASSERT(offsetof(WorldGridStaticObj, chunk_handle_24) == 0x24U,
              "WorldGridStaticObj chunk_handle_24 mismatch");
STATIC_ASSERT(offsetof(WorldGridStaticObj, bounds_68) == 0x68U,
              "WorldGridStaticObj bounds_68 mismatch");
STATIC_ASSERT(offsetof(WorldGridStaticObj, visibility_mask_84) == 0x84U,
              "WorldGridStaticObj visibility_mask_84 mismatch");
STATIC_ASSERT(offsetof(WorldGridStaticObj, flags_88) == 0x88U,
              "WorldGridStaticObj flags_88 mismatch");
#endif

/* Header for section 0 of a world cell offset table (static objects). */
typedef struct WorldGridStaticList {
    u32 pad_00;               /* 0x00: unreferenced padding */
    s32 count;                     /* 0x04 */
    WorldGridStaticObj entries[1]; /* 0x08 */
} WorldGridStaticList;

/* Dynamic prop object entry (0x1A8 bytes on N64) stored in chunk section 1. */
typedef struct WorldGridPropObj {
    u8 pad_00[0x14U];                  /* 0x00: unreferenced padding */
    const WorldGridLayerInfo *layer_info_14;/* 0x14 */
    u8 pad_18[0x144U];                 /* 0x18: unreferenced padding */
    BBox3f bounds_15c;                      /* 0x15C..0x173 */
    u8 pad_174[0x08U];                 /* 0x174: unreferenced padding */
    u16 flags_17c;                          /* 0x17C */
    u8 pad_17e[0x22U];                 /* 0x17E: unreferenced padding */
    u32 visibility_mask_1a0;                /* 0x1A0 */
    u32 pad_1a4;                       /* 0x1A4: unreferenced padding */
} WorldGridPropObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldGridPropObj) == 0x1A8U, "WorldGridPropObj size mismatch");
STATIC_ASSERT(offsetof(WorldGridPropObj, layer_info_14) == 0x14U,
              "WorldGridPropObj layer_info_14 mismatch");
STATIC_ASSERT(offsetof(WorldGridPropObj, bounds_15c) == 0x15CU,
              "WorldGridPropObj bounds_15c mismatch");
STATIC_ASSERT(offsetof(WorldGridPropObj, flags_17c) == 0x17CU,
              "WorldGridPropObj flags_17c mismatch");
STATIC_ASSERT(offsetof(WorldGridPropObj, visibility_mask_1a0) == 0x1A0U,
              "WorldGridPropObj visibility_mask_1a0 mismatch");
#endif

/* Header for section 1 of a world cell offset table (dynamic props). */
typedef struct WorldGridPropList {
    u32 pad_00;             /* 0x00: unreferenced padding */
    s32 count;                   /* 0x04 */
    WorldGridPropObj entries[1]; /* 0x08 */
} WorldGridPropList;

/* Camera-bound actor record returned by Camera_Get_0022. */
typedef struct WorldGridCameraActor {
    u8 pad_00[0x624U]; /* 0x00: unreferenced padding */
    u32 flags_624;          /* 0x624 */
} WorldGridCameraActor;

STATIC_ASSERT(offsetof(WorldGridCameraActor, flags_624) == 0x624U,
              "WorldGridCameraActor flags_624 mismatch");

/* Player profile block referenced from WorldGridPlayerEntity::profile_570. */
typedef struct WorldGridPlayerProfile {
    u8 pad_00[0x32U]; /* 0x00: unreferenced padding */
    s8 mode_flag_32;       /* 0x32 */
} WorldGridPlayerProfile;

STATIC_ASSERT(offsetof(WorldGridPlayerProfile, mode_flag_32) == 0x32U,
              "WorldGridPlayerProfile mode_flag_32 mismatch");

/* First player entity returned by SwarmEntitySlot_GetFirstEntity. */
typedef struct WorldGridPlayerEntity {
    u8 pad_00[0x570U];                    /* 0x00: unreferenced padding */
    const WorldGridPlayerProfile *profile_570; /* 0x570 */
} WorldGridPlayerEntity;

STATIC_ASSERT(offsetof(WorldGridPlayerEntity, profile_570) == 0x570U,
              "WorldGridPlayerEntity profile_570 mismatch");

/* Six-plane frustum block passed to Hud_Calc_0005. */
typedef struct WorldGridFrustumPlanes {
    Vec4f planes[6];
} WorldGridFrustumPlanes;

STATIC_ASSERT(sizeof(WorldGridFrustumPlanes) == 0x60U, "WorldGridFrustumPlanes size mismatch");

/* Camera culling state consumed by WorldGrid_Update_0027. */
typedef struct WorldGridCamera {
    u8 pad_00[0x64U];                   /* 0x00: unreferenced padding */
    u32 visibility_mask_64;                  /* 0x64 */
    u8 pad_68[0x278U];                  /* 0x68: unreferenced padding */
    WorldGridFrustumPlanes frustum_planes_2e0;/* 0x2E0 */
    BBox3f frustum_bounds_340;               /* 0x340..0x357 */
} WorldGridCamera;

STATIC_ASSERT(offsetof(WorldGridCamera, visibility_mask_64) == 0x64U,
              "WorldGridCamera visibility_mask_64 mismatch");
STATIC_ASSERT(offsetof(WorldGridCamera, frustum_planes_2e0) == 0x2E0U,
              "WorldGridCamera frustum_planes_2e0 mismatch");
STATIC_ASSERT(offsetof(WorldGridCamera, frustum_bounds_340) == 0x340U,
              "WorldGridCamera frustum_bounds_340 mismatch");

/* World collision/render grid context owning cell lists and deferred object queues. */
typedef struct WorldGridContext {
    u8 pad_00[0x74U];                         /* 0x00: unreferenced padding */
    const WorldGridTagTable *tag_table_74;         /* 0x74 */
    u8 pad_78[0xA7CU];                        /* 0x78: unreferenced padding */
    void *special_queue_af4[WORLD_GRID_QUEUE_CAPACITY]; /* 0xAF4 */
    s32 special_count_bf4;                         /* 0xBF4 */
    u8 pad_bf8[0x5A4U];                       /* 0xBF8: unreferenced padding */
    s32 deferred_count_119c;                       /* 0x119C */
    void *deferred_queue_11a0[WORLD_GRID_QUEUE_CAPACITY]; /* 0x11A0 */
    u8 pad_12a0[0x340U];                      /* 0x12A0: unreferenced padding */
    s32 cell_count_15e0;                           /* 0x15E0 */
    WorldGridCellEntry cells_15e4[1];              /* 0x15E4 */
} WorldGridContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldGridContext, tag_table_74) == 0x74U,
              "WorldGridContext tag_table_74 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, special_queue_af4) == 0xAF4U,
              "WorldGridContext special_queue_af4 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, special_count_bf4) == 0xBF4U,
              "WorldGridContext special_count_bf4 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, deferred_count_119c) == 0x119CU,
              "WorldGridContext deferred_count_119c mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, deferred_queue_11a0) == 0x11A0U,
              "WorldGridContext deferred_queue_11a0 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, cell_count_15e0) == 0x15E0U,
              "WorldGridContext cell_count_15e0 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, cells_15e4) == 0x15E4U,
              "WorldGridContext cells_15e4 mismatch");
#endif

#endif /* WORLD_GRID_FRUSTUM_CELL_DISPATCH_H */
