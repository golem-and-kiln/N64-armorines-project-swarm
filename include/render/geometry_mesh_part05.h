#ifndef RENDER_GEOMETRY_MESH_PART05_H
#define RENDER_GEOMETRY_MESH_PART05_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_MESH_FLAG_SKIP_TARGET       0x00000001U
#define RENDER_MESH_FLAG_SHADOW_INIT       0x00000008U
#define RENDER_MESH_FLAG_SKIP_CULL         0x00000200U
#define RENDER_MESH_FLAG_LOCK_ANIM         0x00000400U
#define RENDER_MESH_FLAG_FORCE_DEF_LIGHT   0x00100000U
#define RENDER_MESH_FLAG_ORIENT_LOCKED     0x00300000U
#define RENDER_MESH_FLAG_WOBBLE            0x00800000U
#define RENDER_MESH_FLAG_FLOOR_CLAMP       0x20000000U
#define RENDER_MESH_TRI_FLAG_CLAMP_FLOOR   0x0040U

#define RENDER_MESH_ACTOR_KIND_STANDARD    1
#define RENDER_MESH_ACTOR_KIND_FIXED_HT    4
#define RENDER_MESH_ACTOR_KIND_ALT_LIGHT   8
#define RENDER_MESH_ACTOR_KIND_NO_ROOT_XY  9
#define RENDER_MESH_ACTOR_KIND_PLAYER      0x0B

#define RENDER_MESH_MAX_BONES              128

#define RENDER_MESH_QUAT_FIXED_SCALE       3.0518509447574615e-05f
#define RENDER_MESH_POS_FIXED_TO_WORLD     1.52587890625e-05f
#define RENDER_MESH_WORLD_TO_FIXED_POS     65536.0f
#define RENDER_MESH_FIXED16_SIGN_MAX       2147483648.0f
#define RENDER_MESH_CHAIN_TWIST_BASE_LEN   0x19
#define RENDER_MESH_CHAIN_TWIST_SCALE      0.1
#define RENDER_MESH_CHAIN_TWIST_ALT        (-2.0)

#define RENDER_MESH_COP0_TICKS_NUM         64U
#define RENDER_MESH_COP0_TICKS_DEN         3000U
#define RENDER_MESH_PROF_EMA_KEEP          0.9700000286102295f
#define RENDER_MESH_PROF_EMA_NEW           0.029999999329447746f

/* Single-word view for byte-array globals such as kBootTable_0027 and kCoreTable_0017. */
typedef struct RenderMeshWordSlot {
    u32 value;
} RenderMeshWordSlot;

STATIC_ASSERT(sizeof(RenderMeshWordSlot) == 0x04U, "RenderMeshWordSlot size mismatch");

/* Profiling state overlaid on gRenderState_0053..gRenderState_0055. */
typedef struct RenderMeshPerfStats {
    u32 active;          /* 0x00: cleared at start of mesh update */
    u32 start_count;     /* 0x04: CP0 Count sample (gRenderState_0054) */
    u32 reserved_08[2];  /* TODO: identify words 0x08-0x0F */
    u32 last_frame_tag;  /* 0x10: frame tag from kCoreTable_0017 */
    s32 prev_call_count; /* 0x14: previous frame call count */
    s32 call_count;      /* 0x18: current frame call count (gRenderState_0055) */
    u32 reserved_1c;     /* TODO: identify word at 0x1C */
    f32 prev_accum_us;   /* 0x20: previous frame accumulated microseconds */
    f32 accum_us;        /* 0x24: current frame accumulated microseconds */
    f32 smoothed_avg_us; /* 0x28: exponential moving average microseconds */
} RenderMeshPerfStats;

STATIC_ASSERT(offsetof(RenderMeshPerfStats, start_count) == 0x04U, "RenderMeshPerfStats start_count mismatch");
STATIC_ASSERT(offsetof(RenderMeshPerfStats, last_frame_tag) == 0x10U, "RenderMeshPerfStats last_frame_tag mismatch");
STATIC_ASSERT(offsetof(RenderMeshPerfStats, prev_call_count) == 0x14U, "RenderMeshPerfStats prev_call_count mismatch");
STATIC_ASSERT(offsetof(RenderMeshPerfStats, call_count) == 0x18U, "RenderMeshPerfStats call_count mismatch");
STATIC_ASSERT(offsetof(RenderMeshPerfStats, prev_accum_us) == 0x20U, "RenderMeshPerfStats prev_accum_us mismatch");
STATIC_ASSERT(offsetof(RenderMeshPerfStats, accum_us) == 0x24U, "RenderMeshPerfStats accum_us mismatch");
STATIC_ASSERT(offsetof(RenderMeshPerfStats, smoothed_avg_us) == 0x28U, "RenderMeshPerfStats smoothed_avg_us mismatch");

/* Collision triangle surface referenced by actor->tri_10. */
typedef struct RenderMeshTriSurface {
    u16 reserved_00; /* TODO: identify surface header halfword */
    u16 flags_02;
} RenderMeshTriSurface;

STATIC_ASSERT(offsetof(RenderMeshTriSurface, flags_02) == 0x02U, "RenderMeshTriSurface flags_02 mismatch");

/* Static actor descriptor referenced by actor->desc. */
typedef struct RenderMeshActorDesc {
    s32 actor_kind;
    u32 reserved_04[13]; /* TODO: identify descriptor fields 0x04-0x37 */
    f32 height_offset_38;
} RenderMeshActorDesc;

STATIC_ASSERT(offsetof(RenderMeshActorDesc, height_offset_38) == 0x38U, "RenderMeshActorDesc height_offset_38 mismatch");

/* Per-actor animation playback slot (0x14 bytes, embedded at 0xE4 and 0xF8). */
typedef struct RenderMeshAnimSlot {
    f32 frame;          /* 0x00: current animation frame */
    s16 anim_id;        /* 0x04: active animation slot index (-1 if none) */
    s16 target_id;      /* 0x06: requested animation slot index */
    s16 frame_count;    /* 0x08: total frames in active animation */
    u8 loop_flag;       /* 0x0A: loop/pause flag */
    u8 dirty_flag;      /* 0x0B: pending animation update flag */
    s32 word_0c;        /* 0x0C: header parameter */
    void *cache_handle; /* 0x10: streamed animation buffer handle */
} RenderMeshAnimSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderMeshAnimSlot) == 0x14U, "RenderMeshAnimSlot size mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimSlot, dirty_flag) == 0x0BU, "RenderMeshAnimSlot dirty_flag mismatch");
#endif

/* Per-frame lighting slot stored inline on RenderMeshActor at 0x120 (0x18-byte stride). */
typedef struct RenderMeshLightSlot {
    u8 primary_rgb[4];
    u8 primary_copy_rgb[4];
    u8 secondary_rgb[4];
    u8 secondary_copy_rgb[4];
    s8 dir_xyz[4];
    u32 reserved_14; /* TODO: identify trailing word at 0x14 */
} RenderMeshLightSlot;

STATIC_ASSERT(sizeof(RenderMeshLightSlot) == 0x18U, "RenderMeshLightSlot size mismatch");

/* Group mask and bone chain twist state embedded at offset 0x150 of RenderMeshActor. */
typedef struct RenderMeshBoneChainState {
    u32 reserved_00[3];  /* TODO: identify fields 0x00-0x0B */
    u32 group_mask_0c;   /* 0x0C (actor 0x15C): active mesh group bitmask */
    u8 reserved_10[2];   /* TODO: identify bytes 0x10-0x11 */
    s8 count_12;         /* 0x12 (actor 0x162): chain step counter */
    u8 reserved_13;      /* TODO: identify byte at 0x13 */
    s8 chain_ids_14[4];  /* 0x14 (actor 0x164): chained bone indices */
    Vec3f dir_18;        /* 0x18 (actor 0x168): twist axis direction */
} RenderMeshBoneChainState;

STATIC_ASSERT(sizeof(RenderMeshBoneChainState) == 0x24U, "RenderMeshBoneChainState size mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneChainState, group_mask_0c) == 0x0CU, "RenderMeshBoneChainState group_mask_0c mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneChainState, count_12) == 0x12U, "RenderMeshBoneChainState count_12 mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneChainState, chain_ids_14) == 0x14U, "RenderMeshBoneChainState chain_ids_14 mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneChainState, dir_18) == 0x18U, "RenderMeshBoneChainState dir_18 mismatch");

/* Actor instance fields accessed during iterative skeletal pose evaluation. */
typedef struct RenderMeshActor {
    u32 reserved_00;                  /* TODO: identify actor header word */
    Vec3f pos;                        /* 0x04: world position */
    RenderMeshTriSurface *tri_10;     /* 0x10: current floor/surface triangle */
    RenderMeshActorDesc *desc;        /* 0x14: static actor descriptor */
    u32 reserved_18[18];              /* TODO: identify actor fields 0x18-0x5F */
    f32 height_offset_60;             /* 0x60: vertical aim/height offset */
    Matrix4f transform_mtx;           /* 0x64: world transform matrix */
    s32 mtx_addr;                     /* 0xA4: fixed-point bone matrix table address */
    u32 reserved_a8[3];               /* TODO: identify fields 0xA8-0xB3 */
    s32 anim_table_rom_addr;          /* 0xB4: animations index ROM offset */
    u32 reserved_b8[3];               /* TODO: identify fields 0xB8-0xC3 */
    u16 reserved_c4;                  /* TODO: identify halfword at 0xC4 */
    s16 anim_key_c6;                  /* 0xC6: animation lookup count */
    u32 reserved_c8[6];               /* TODO: identify fields 0xC8-0xDF */
    u32 status_flags;                 /* 0xE0: actor status bitflags */
    RenderMeshAnimSlot anim_slot_e4;  /* 0xE4: primary animation slot */
    RenderMeshAnimSlot blend_slot_f8; /* 0xF8: blend animation slot */
    u32 reserved_10c;                 /* TODO: identify fields 0x10C-0x10F */
    f32 blend_alpha_110;              /* 0x110: blend interpolation alpha */
    u8 reserved_114[7];               /* TODO: identify bytes 0x114-0x11A */
    u8 byte_11b;                      /* 0x11B: particle effect emit flag */
    u32 reserved_11c;                 /* TODO: identify word at 0x11C */
    RenderMeshLightSlot frame_lights[2]; /* 0x120: double-buffered lighting slots */
    RenderMeshBoneChainState chain_state; /* 0x150: group mask & chain twist state */
    u32 reserved_174[61];             /* TODO: identify fields 0x174-0x267 */
    void (*bone_mtx_cb)(Matrix4f *local_mtx, void *anim_ctx); /* 0x268 */
    u32 reserved_26c[14];             /* TODO: identify fields 0x26C-0x2A3 */
    s32 word_2a4;                     /* 0x2A4: active attachment FX mask */
} RenderMeshActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshActor, pos) == 0x04U, "RenderMeshActor pos mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, tri_10) == 0x10U, "RenderMeshActor tri_10 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, desc) == 0x14U, "RenderMeshActor desc mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, height_offset_60) == 0x60U, "RenderMeshActor height_offset_60 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, transform_mtx) == 0x64U, "RenderMeshActor transform_mtx mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, mtx_addr) == 0xA4U, "RenderMeshActor mtx_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_table_rom_addr) == 0xB4U,
              "RenderMeshActor anim_table_rom_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_key_c6) == 0xC6U, "RenderMeshActor anim_key_c6 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, status_flags) == 0xE0U, "RenderMeshActor status_flags mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_slot_e4) == 0xE4U, "RenderMeshActor anim_slot_e4 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, blend_slot_f8) == 0xF8U, "RenderMeshActor blend_slot_f8 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, blend_alpha_110) == 0x110U, "RenderMeshActor blend_alpha_110 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, byte_11b) == 0x11BU, "RenderMeshActor byte_11b mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, frame_lights) == 0x120U, "RenderMeshActor frame_lights mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, chain_state) == 0x150U, "RenderMeshActor chain_state mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, bone_mtx_cb) == 0x268U, "RenderMeshActor bone_mtx_cb mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, word_2a4) == 0x2A4U, "RenderMeshActor word_2a4 mismatch");
#endif

/* Bone metadata record stored at index 1 of each bone offset-table entry. */
typedef struct RenderMeshBoneMeta {
    u8 reserved_00[0x64]; /* TODO: identify bone metadata bytes 0x00-0x63 */
    s8 parent_idx_64;     /* 0x64: parent bone index (-1 for root) */
    u8 flags_65;          /* 0x65: bone flags */
} RenderMeshBoneMeta;

STATIC_ASSERT(offsetof(RenderMeshBoneMeta, parent_idx_64) == 0x64U, "RenderMeshBoneMeta parent_idx_64 mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneMeta, flags_65) == 0x65U, "RenderMeshBoneMeta flags_65 mismatch");

/* Per-bone animation track indices (-1 selects rest pose). */
typedef struct RenderMeshBoneTrackRef {
    s16 pos_track_idx;
    s16 rot_track_idx;
} RenderMeshBoneTrackRef;

STATIC_ASSERT(sizeof(RenderMeshBoneTrackRef) == 0x04U, "RenderMeshBoneTrackRef size mismatch");

/* Default bone rest pose (float translation + s16 normalized quaternion). */
typedef struct RenderMeshRestPose {
    Vec3f pos;
    s16 quat_raw[4];
} RenderMeshRestPose;

STATIC_ASSERT(sizeof(RenderMeshRestPose) == 0x14U, "RenderMeshRestPose size mismatch");
STATIC_ASSERT(offsetof(RenderMeshRestPose, quat_raw) == 0x0CU, "RenderMeshRestPose quat_raw mismatch");

/* Animation channel sampling state for skeletal bone evaluation. */
typedef struct RenderMeshAnimChannel {
    RenderMeshBoneTrackRef *track_refs;
    RenderMeshRestPose *rest_poses;
    SwarmOffsetTable *pos_track_table;
    SwarmOffsetTable *rot_track_table;
    s32 rot_frame_a;
    s32 rot_frame_b;
    s32 pos_frame_a;
    s32 pos_frame_b;
    f32 interp_alpha;
} RenderMeshAnimChannel;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderMeshAnimChannel) == 0x24U, "RenderMeshAnimChannel size mismatch");
#endif

/* N64 RSP 16.16 fixed-point matrix (0x40 bytes per bone). */
typedef struct RenderMeshFixedMtx {
    u32 int_part[8];
    u32 frac_part[8];
} RenderMeshFixedMtx;

STATIC_ASSERT(sizeof(RenderMeshFixedMtx) == 0x40U, "RenderMeshFixedMtx size mismatch");

/* Skeletal pose evaluation context passed to bone_mtx_cb. */
typedef struct RenderMeshAnimCtx {
    RenderMeshActor *actor;        /* 0x00 */
    s32 fixed_mtx_addr;            /* 0x04 */
    Matrix4f *float_mtx_out;       /* 0x08 */
    SwarmOffsetTable *bone_table;  /* 0x0C */
    SwarmOffsetTable *geom_table;  /* 0x10 */
    s32 anim_info_addr;            /* 0x14 */
    RenderMeshAnimSlot *anim_slot; /* 0x18 */
    RenderMeshAnimSlot *blend_slot;/* 0x1C */
    RenderMeshAnimChannel primary; /* 0x20 */
    RenderMeshAnimChannel blend;   /* 0x44 */
    s32 lock_root_xy;              /* 0x68 */
    s32 has_blend_channel;         /* 0x6C */
    s32 use_slerp;                 /* 0x70 */
} RenderMeshAnimCtx;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, primary) == 0x20U, "RenderMeshAnimCtx primary mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, blend) == 0x44U, "RenderMeshAnimCtx blend mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, lock_root_xy) == 0x68U, "RenderMeshAnimCtx lock_root_xy mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, has_blend_channel) == 0x6CU,
              "RenderMeshAnimCtx has_blend_channel mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, use_slerp) == 0x70U, "RenderMeshAnimCtx use_slerp mismatch");
#endif

/* Shared render table layout at kRenderTable_0002 (FX counter + bone twist weights). */
typedef struct RenderMeshFxGlobalsBlock {
    u32 fx_counter;
    f32 chain_twist_weights[26];
} RenderMeshFxGlobalsBlock;

STATIC_ASSERT(offsetof(RenderMeshFxGlobalsBlock, chain_twist_weights) == 0x04U,
              "RenderMeshFxGlobalsBlock chain_twist_weights mismatch");

/* Group count header returned by SwarmOffsetTable_GetEntry(anim_info, 2). */
typedef struct RenderMeshAnimInfoCount {
    s32 count;
} RenderMeshAnimInfoCount;

/* Per-group FX descriptor entry returned by SwarmOffsetTable_GetEntry(anim_info, 4). */
typedef struct RenderMeshFxGroupEntry {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    s32 fx_count;    /* 0x04: effect marker count */
    s32 fx_data[1];  /* 0x08: effect marker stream */
} RenderMeshFxGroupEntry;

STATIC_ASSERT(offsetof(RenderMeshFxGroupEntry, fx_count) == 0x04U, "RenderMeshFxGroupEntry fx_count mismatch");
STATIC_ASSERT(offsetof(RenderMeshFxGroupEntry, fx_data) == 0x08U, "RenderMeshFxGroupEntry fx_data mismatch");

/* Matrix buffer with scaled world root transform preceding the 128 bone matrices. */
typedef struct RenderMeshMtxStack {
    Matrix4f root_parent_mtx;
    Matrix4f bone_mtx[RENDER_MESH_MAX_BONES];
} RenderMeshMtxStack;

#endif /* RENDER_GEOMETRY_MESH_PART05_H */
