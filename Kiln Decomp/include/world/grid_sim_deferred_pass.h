#ifndef WORLD_GRID_SIM_DEFERRED_PASS_H
#define WORLD_GRID_SIM_DEFERRED_PASS_H

#include "common.h"
#include "types/swarm_structs.h"

/* Lighting cache key override flag and cache flush tag used in WorldGrid_Update_0015. */
#define WORLD_GRID_LIGHT_KEY_OVERRIDE_BIT     0x00000200U
#define WORLD_GRID_CACHE_FLUSH_TAG            8

/* World pause/mode constants checked during frame simulation updates. */
#define WORLD_GRID_PAUSE_MODE_FROZEN          1
#define WORLD_GRID_FREEZE_MODE_COOP           2U
#define WORLD_GRID_WORLD_MODE_GAMEPLAY        0x0C

/* Actor priority category and post-update flag checked in WorldGrid_Update_0016. */
#define WORLD_GRID_ACTOR_KIND_PRIORITY        2
#define WORLD_GRID_ACTOR_FLAG_POST_UPDATE     0x00002000U

/* Per-frame Y-axis rotation increment (5 deg in rad) and half-angle scale for quaternion. */
#define WORLD_GRID_SPIN_ANGLE_RATE            0.0872664749622345f
#define WORLD_GRID_HALF_SCALE                 0.5f

/* COP0 Count profiler exponential moving average weights and microsecond conversion. */
#define WORLD_GRID_PROF_EMA_KEEP              0.9700000286102295f
#define WORLD_GRID_PROF_EMA_NEW               0.029999999329447746f
#define WORLD_GRID_COP0_TICKS_NUM             64ULL
#define WORLD_GRID_COP0_TICKS_DEN             3000ULL

/* N64 RSP moveword clip-ratio commands (FRUSTRATIO_1) emitted by WorldGrid_Update_0017. */
#define WORLD_GRID_RSP_MOVEWORD_CLIP_RNX      0xDB040004U
#define WORLD_GRID_RSP_MOVEWORD_CLIP_RNY      0xDB04000CU
#define WORLD_GRID_RSP_MOVEWORD_CLIP_RPX      0xDB040014U
#define WORLD_GRID_RSP_MOVEWORD_CLIP_RPY      0xDB04001CU
#define WORLD_GRID_CLIP_RATIO_1_POS           0x00000001U
#define WORLD_GRID_CLIP_RATIO_1_NEG           0x0000FFFFU

/* Deferred render object kinds and sorting constants for WorldGrid_Update_0017. */
#define WORLD_GRID_DEFERRED_KIND_STATIC       0U
#define WORLD_GRID_DEFERRED_KIND_MESH         1U
#define WORLD_GRID_DEFERRED_KIND_SIMPLE_PROP  3U
#define WORLD_GRID_NEG_TWO_SCALE              (-2.0f)
#define WORLD_GRID_DEFERRED_SORT_CAP          0x800
#define WORLD_GRID_ACTOR_UPDATE_CAP           0x80
#define WORLD_GRID_DEFERRED_QUEUE_CAP         0x40

/* Collision table sub-entry indices used by WorldGrid_Update_0018. */
#define WORLD_GRID_COLLISION_POLYS_IDX        2
#define WORLD_GRID_COLLISION_REGIONS_IDX      3

/* 32-bit signed integer view over byte-typed global state arrays. */
typedef struct WorldGridIntSlot {
    s32 value;
} WorldGridIntSlot;

STATIC_ASSERT(sizeof(WorldGridIntSlot) == 0x04U, "WorldGridIntSlot size mismatch");

/* 32-bit unsigned integer view over byte-typed global state arrays. */
typedef struct WorldGridU32Slot {
    u32 value;
} WorldGridU32Slot;

STATIC_ASSERT(sizeof(WorldGridU32Slot) == 0x04U, "WorldGridU32Slot size mismatch");

/* Frame timing block overlaid on kCameraTable_0008. */
typedef struct WorldGridFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;  /* 0x04: per-frame step delta */
} WorldGridFrameTiming;

STATIC_ASSERT(offsetof(WorldGridFrameTiming, frame_step) == 0x04U,
              "WorldGridFrameTiming frame_step mismatch");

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

/* Re-entrant nested COP0 Count profiler accumulator (0x20 bytes). */
typedef struct WorldGridNestedTimer {
    u64 start_count;    /* 0x00: start tick captured when depth transitions 0 -> 1 */
    u64 accum_count;    /* 0x08: total accumulated COP0 ticks */
    u32 pad_10[2]; /* 0x10: unreferenced padding */
    s32 depth;          /* 0x18: active re-entrant scope depth */
    u32 pad_1c;    /* 0x1C: unreferenced padding */
} WorldGridNestedTimer;

STATIC_ASSERT(sizeof(WorldGridNestedTimer) == 0x20U, "WorldGridNestedTimer size mismatch");
STATIC_ASSERT(offsetof(WorldGridNestedTimer, accum_count) == 0x08U,
              "WorldGridNestedTimer accum_count mismatch");
STATIC_ASSERT(offsetof(WorldGridNestedTimer, depth) == 0x18U,
              "WorldGridNestedTimer depth mismatch");

/* Session lighting state subset overlaid on gWorldState_0093. */
typedef struct WorldGridSessionState {
    u8 pad_00[0x0CU];  /* 0x00: unreferenced padding */
    u32 blend_alpha_0c;     /* 0x0C: global ambient blend factor [0..255] */
    u8 pad_10[0x24CU]; /* 0x10: unreferenced padding */
    s32 override_light_25c; /* 0x25C: non-zero sets 0x200 override bit in light cache key */
} WorldGridSessionState;

STATIC_ASSERT(offsetof(WorldGridSessionState, blend_alpha_0c) == 0x0CU,
              "WorldGridSessionState blend_alpha_0c mismatch");
STATIC_ASSERT(offsetof(WorldGridSessionState, override_light_25c) == 0x25CU,
              "WorldGridSessionState override_light_25c mismatch");

/* Static descriptor header attached to a scene actor at +0x14. */
typedef struct WorldGridActorDesc {
    s32 actor_kind; /* 0x00: actor category index (2 = priority pre-pass actor) */
} WorldGridActorDesc;

STATIC_ASSERT(offsetof(WorldGridActorDesc, actor_kind) == 0x00U,
              "WorldGridActorDesc actor_kind mismatch");

/* Scene actor instance updated during WorldGrid_Update_0016. */
typedef struct WorldGridActor {
    u32 pad_00[5];             /* 0x00: unreferenced padding */
    const WorldGridActorDesc *desc; /* 0x14: static actor descriptor */
    u8 pad_18[0xC8U];          /* 0x18: unreferenced padding */
    u32 status_flags;               /* 0xE0: actor status flags (0x2000 = post-update pass) */
} WorldGridActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldGridActor, desc) == 0x14U, "WorldGridActor desc mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, status_flags) == 0xE0U,
              "WorldGridActor status_flags mismatch");
#endif

/* Deferred render queue item sorted back-to-front in WorldGrid_Update_0017. */
typedef struct WorldGridDeferredObj {
    u8 kind_00;            /* 0x00: 0 = static world obj, 1 = mesh actor, 3 = simple prop */
    u8 pad_01[3];     /* 0x01: unreferenced padding */
    Vec3f pos_04;          /* 0x04..0x0F: world position for non-static entries */
    u8 pad_10[0x58U]; /* 0x10: unreferenced padding */
    BBox3f bounds_68;      /* 0x68..0x7F: world AABB for static entries (kind == 0) */
} WorldGridDeferredObj;

STATIC_ASSERT(offsetof(WorldGridDeferredObj, pos_04) == 0x04U,
              "WorldGridDeferredObj pos_04 mismatch");
STATIC_ASSERT(offsetof(WorldGridDeferredObj, bounds_68) == 0x68U,
              "WorldGridDeferredObj bounds_68 mismatch");

/* 8-byte sort entry matching AnimSortEntry for Anim_Update_0031 / Anim_Calc_0023 / Anim_Get_0021. */
typedef struct WorldGridSortEntry {
    u32 obj_addr; /* 0x00: deferred object pointer word */
    f32 dist_sq;  /* 0x04: 4 * squared distance from camera */
} WorldGridSortEntry;

STATIC_ASSERT(sizeof(WorldGridSortEntry) == 0x08U, "WorldGridSortEntry size mismatch");
STATIC_ASSERT(offsetof(WorldGridSortEntry, dist_sq) == 0x04U,
              "WorldGridSortEntry dist_sq mismatch");

/* 0x20-byte floor collision polygon entry in collision_table_58 sub-table 2. */
typedef struct WorldGridFloorPoly {
    u8 pad_00[0x20U]; /* 0x00: unreferenced padding */
} WorldGridFloorPoly;

STATIC_ASSERT(sizeof(WorldGridFloorPoly) == 0x20U, "WorldGridFloorPoly size mismatch");

/* Header for collision_table_58 sub-table 2 (contiguous floor polygon array). */
typedef struct WorldGridFloorPolyTable {
    u32 pad_00[2];          /* 0x00: unreferenced padding */
    WorldGridFloorPoly polys[1]; /* 0x08 */
} WorldGridFloorPolyTable;

STATIC_ASSERT(offsetof(WorldGridFloorPolyTable, polys) == 0x08U,
              "WorldGridFloorPolyTable polys mismatch");

/* 0x14-byte XZ bounding region entry in collision_table_58 sub-table 3. */
typedef struct WorldGridFloorRegion {
    f32 min_x;      /* 0x00 */
    f32 min_z;      /* 0x04 */
    f32 max_x;      /* 0x08 */
    f32 max_z;      /* 0x0C */
    u32 poly_count; /* 0x10: number of polygons belonging to this region */
} WorldGridFloorRegion;

STATIC_ASSERT(sizeof(WorldGridFloorRegion) == 0x14U, "WorldGridFloorRegion size mismatch");
STATIC_ASSERT(offsetof(WorldGridFloorRegion, poly_count) == 0x10U,
              "WorldGridFloorRegion poly_count mismatch");

/* Header for collision_table_58 sub-table 3 (floor region bounds array). */
typedef struct WorldGridFloorRegionTable {
    u32 pad_00;                 /* 0x00: unreferenced padding */
    s32 count;                       /* 0x04: number of regions */
    WorldGridFloorRegion regions[1]; /* 0x08 */
} WorldGridFloorRegionTable;

STATIC_ASSERT(offsetof(WorldGridFloorRegionTable, count) == 0x04U,
              "WorldGridFloorRegionTable count mismatch");
STATIC_ASSERT(offsetof(WorldGridFloorRegionTable, regions) == 0x08U,
              "WorldGridFloorRegionTable regions mismatch");

/* Trigger descriptor passed to WorldGrid_Update_0019 for bitfield-gated ActorFx dispatch. */
typedef struct WorldGridFxTriggerDesc {
    u8 pad_00[0x10U]; /* 0x00: unreferenced padding */
    u8 flag_index_10;      /* 0x10: byte index into global state flag table (0 = skip check) */
    u8 pad_11[0x06U]; /* 0x11: unreferenced padding */
    u8 bit_index_17;       /* 0x17: bit index into per-level save bitfield (sub-table 2) */
} WorldGridFxTriggerDesc;

STATIC_ASSERT(offsetof(WorldGridFxTriggerDesc, flag_index_10) == 0x10U,
              "WorldGridFxTriggerDesc flag_index_10 mismatch");
STATIC_ASSERT(offsetof(WorldGridFxTriggerDesc, bit_index_17) == 0x17U,
              "WorldGridFxTriggerDesc bit_index_17 mismatch");

/* Opaque embedded subsystem block inside WorldGridContext. */
typedef struct WorldGridSubBlock {
    u32 pad_00; /* 0x00: unreferenced padding */
} WorldGridSubBlock;

/* World collision/render grid context owning update lists, deferred queue, and level tables. */
typedef struct WorldGridContext {
    u8 pad_00[0x58U];                                       /* 0x00: unreferenced padding */
    SwarmOffsetTable *collision_table_58;                        /* 0x58 */
    u8 pad_5c[0x10U];                                       /* 0x5C: unreferenced padding */
    SwarmOffsetTable *save_data_root_6c;                         /* 0x6C */
    u8 pad_70[0x58U];                                       /* 0x70: unreferenced padding */
    void *cache_handle_c8;                                       /* 0xC8 */
    u32 pad_cc;                                             /* 0xCC: unreferenced padding */
    WorldGridSubBlock boot_state_d0;                             /* 0xD0 */
    u8 pad_d4[0xB24U];                                      /* 0xD4: unreferenced padding */
    WorldGridActor *actor_update_list_bf8[WORLD_GRID_ACTOR_UPDATE_CAP]; /* 0xBF8 */
    s32 actor_update_count_df8;                                  /* 0xDF8 */
    u8 pad_dfc[0x3A0U];                                     /* 0xDFC: unreferenced padding */
    s32 deferred_count_119c;                                     /* 0x119C */
    WorldGridDeferredObj *deferred_queue_11a0[WORLD_GRID_DEFERRED_QUEUE_CAP]; /* 0x11A0 */
    u8 pad_12a0[0x748U];                                    /* 0x12A0: unreferenced padding */
    WorldGridSubBlock render_dl_19e8;                            /* 0x19E8 */
    u8 pad_19ec[0x7864U];                                   /* 0x19EC: unreferenced padding */
    WorldGridSubBlock anim_ctx_9250;                             /* 0x9250 */
    u8 pad_9254[0x9088U];                                   /* 0x9254: unreferenced padding */
    f32 spin_angle_122dc;                                        /* 0x122DC */
    Quat4f spin_quat_122e0;                                      /* 0x122E0..0x122EF */
    u8 pad_122f0[0xF0U];                                         /* 0x122F0: unreferenced padding */
    s32 level_slot_idx_123e0;                                    /* 0x123E0 */
    u32 pad_123e4;                                               /* 0x123E4: unreferenced padding */
    s32 pause_mode_123e8;                                        /* 0x123E8 */
} WorldGridContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldGridContext, collision_table_58) == 0x58U,
              "WorldGridContext collision_table_58 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, save_data_root_6c) == 0x6CU,
              "WorldGridContext save_data_root_6c mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, cache_handle_c8) == 0xC8U,
              "WorldGridContext cache_handle_c8 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, boot_state_d0) == 0xD0U,
              "WorldGridContext boot_state_d0 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, actor_update_list_bf8) == 0xBF8U,
              "WorldGridContext actor_update_list_bf8 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, actor_update_count_df8) == 0xDF8U,
              "WorldGridContext actor_update_count_df8 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, deferred_count_119c) == 0x119CU,
              "WorldGridContext deferred_count_119c mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, deferred_queue_11a0) == 0x11A0U,
              "WorldGridContext deferred_queue_11a0 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, render_dl_19e8) == 0x19E8U,
              "WorldGridContext render_dl_19e8 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, anim_ctx_9250) == 0x9250U,
              "WorldGridContext anim_ctx_9250 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, spin_angle_122dc) == 0x122DCU,
              "WorldGridContext spin_angle_122dc mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, spin_quat_122e0) == 0x122E0U,
              "WorldGridContext spin_quat_122e0 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, level_slot_idx_123e0) == 0x123E0U,
              "WorldGridContext level_slot_idx_123e0 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, pause_mode_123e8) == 0x123E8U,
              "WorldGridContext pause_mode_123e8 mismatch");
#endif

#endif /* WORLD_GRID_SIM_DEFERRED_PASS_H */
