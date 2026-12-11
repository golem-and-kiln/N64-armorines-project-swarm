#ifndef RENDER_GEOMETRY_MESH_PART04_H
#define RENDER_GEOMETRY_MESH_PART04_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_MESH_FLAG_WOBBLE          0x00800000U
#define RENDER_MESH_FLAG_FLOOR_CLAMP     0x20000000U
#define RENDER_MESH_TRI_FLAG_CLAMP_FLOOR 0x0040U

#define RENDER_MESH_QUAT_FIXED_SCALE     3.0518509447574615e-05f
#define RENDER_MESH_POS_FIXED_TO_WORLD   1.52587890625e-05f
#define RENDER_MESH_WORLD_TO_FIXED_POS   65536.0f
#define RENDER_MESH_FIXED16_SIGN_MAX     2147483648.0f
#define RENDER_MESH_CHAIN_TWIST_BASE_LEN 0x19
#define RENDER_MESH_CHAIN_TWIST_SCALE    0.1
#define RENDER_MESH_CHAIN_TWIST_ALT      -2.0

#define RENDER_MESH_BONE_MASK_ALL        0xC7U
#define RENDER_MESH_BONE_MASK_LOW        0x03U
#define RENDER_MESH_BONE_TAG_C2          0xC2U
#define RENDER_MESH_BONE_TAG_C3          0xC3U
#define RENDER_MESH_BONE_TAG_C6          0xC6U
#define RENDER_MESH_BONE_TAG_C7          0xC7U
#define RENDER_MESH_BONE_TAG_01          0x01U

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

/* Bone chain twist state embedded at offset 0x150 of RenderMeshActor. */
typedef struct RenderMeshBoneChainState {
    u8 reserved_00[0x12]; /* TODO: identify fields 0x00-0x11 */
    s8 count_12;
    u8 reserved_13;       /* TODO: identify byte at 0x13 */
    s8 chain_ids_14[4];
    Vec3f dir_18;
} RenderMeshBoneChainState;

STATIC_ASSERT(sizeof(RenderMeshBoneChainState) == 0x24U, "RenderMeshBoneChainState size mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneChainState, count_12) == 0x12U, "RenderMeshBoneChainState count_12 mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneChainState, chain_ids_14) == 0x14U, "RenderMeshBoneChainState chain_ids_14 mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneChainState, dir_18) == 0x18U, "RenderMeshBoneChainState dir_18 mismatch");

/* Actor instance fields accessed during hierarchical skeletal bone evaluation. */
typedef struct RenderMeshActor {
    u32 reserved_00;                  /* TODO: identify actor header word */
    Vec3f pos;
    RenderMeshTriSurface *tri_10;
    RenderMeshActorDesc *desc;
    u32 reserved_18[18];              /* TODO: identify actor fields 0x18-0x5F */
    f32 height_offset_60;
    u32 reserved_64[31];              /* TODO: identify actor fields 0x64-0xDF */
    u32 status_flags;
    u32 reserved_e4[11];              /* TODO: identify actor fields 0xE4-0x10F */
    f32 blend_alpha_110;
    u32 reserved_114[15];             /* TODO: identify actor fields 0x114-0x14F */
    RenderMeshBoneChainState chain_state;
    u32 reserved_174[61];             /* TODO: identify actor fields 0x174-0x267 */
    void (*bone_mtx_cb)(Matrix4f *local_mtx, void *anim_ctx);
} RenderMeshActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshActor, pos) == 0x04U, "RenderMeshActor pos mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, tri_10) == 0x10U, "RenderMeshActor tri_10 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, desc) == 0x14U, "RenderMeshActor desc mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, height_offset_60) == 0x60U, "RenderMeshActor height_offset_60 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, status_flags) == 0xE0U, "RenderMeshActor status_flags mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, blend_alpha_110) == 0x110U, "RenderMeshActor blend_alpha_110 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, chain_state) == 0x150U, "RenderMeshActor chain_state mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, bone_mtx_cb) == 0x268U, "RenderMeshActor bone_mtx_cb mismatch");
#endif

/* Bone metadata record stored at index 1 of each bone offset-table entry. */
typedef struct RenderMeshBoneMeta {
    u8 reserved_00[0x65]; /* TODO: identify bone metadata bytes 0x00-0x64 */
    u8 flags_65;
} RenderMeshBoneMeta;

STATIC_ASSERT(offsetof(RenderMeshBoneMeta, flags_65) == 0x65U, "RenderMeshBoneMeta flags_65 mismatch");

/* Child bone index list stored at index 0 of each bone offset-table entry. */
typedef struct RenderMeshBoneChildList {
    u32 reserved_00; /* TODO: identify child list header word */
    u32 child_count;
    s32 child_indices[1];
} RenderMeshBoneChildList;

STATIC_ASSERT(offsetof(RenderMeshBoneChildList, child_count) == 0x04U, "RenderMeshBoneChildList child_count mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneChildList, child_indices) == 0x08U, "RenderMeshBoneChildList child_indices mismatch");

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

/* Skeletal pose evaluation context passed through RenderMesh_Update_0032. */
typedef struct RenderMeshAnimCtx {
    u32 reserved_00; /* TODO: identify context header word */
    RenderMeshFixedMtx *fixed_mtx_out;
    Matrix4f *float_mtx_out;
    SwarmOffsetTable *bone_table;
    u32 reserved_10[4]; /* TODO: identify context fields 0x10-0x1F */
    RenderMeshAnimChannel primary;
    RenderMeshAnimChannel blend;
    s32 lock_root_xy;
    s32 has_blend_channel;
    s32 use_slerp;
    s32 scale_mode_01;
    s32 scale_mode_c3;
    s32 scale_mode_c7;
    s32 scale_mode_c2;
    s32 scale_mode_c6;
    s32 half_scale_fixed;
    RenderMeshBoneMeta *curr_bone_meta;
    s32 curr_bone_idx;
} RenderMeshAnimCtx;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, fixed_mtx_out) == 0x04U, "RenderMeshAnimCtx fixed_mtx_out mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, float_mtx_out) == 0x08U, "RenderMeshAnimCtx float_mtx_out mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, bone_table) == 0x0CU, "RenderMeshAnimCtx bone_table mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, primary) == 0x20U, "RenderMeshAnimCtx primary mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, blend) == 0x44U, "RenderMeshAnimCtx blend mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, lock_root_xy) == 0x68U, "RenderMeshAnimCtx lock_root_xy mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, has_blend_channel) == 0x6CU, "RenderMeshAnimCtx has_blend_channel mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, use_slerp) == 0x70U, "RenderMeshAnimCtx use_slerp mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, scale_mode_01) == 0x74U, "RenderMeshAnimCtx scale_mode_01 mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, scale_mode_c3) == 0x78U, "RenderMeshAnimCtx scale_mode_c3 mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, scale_mode_c7) == 0x7CU, "RenderMeshAnimCtx scale_mode_c7 mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, scale_mode_c2) == 0x80U, "RenderMeshAnimCtx scale_mode_c2 mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, scale_mode_c6) == 0x84U, "RenderMeshAnimCtx scale_mode_c6 mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, half_scale_fixed) == 0x88U, "RenderMeshAnimCtx half_scale_fixed mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, curr_bone_meta) == 0x8CU, "RenderMeshAnimCtx curr_bone_meta mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimCtx, curr_bone_idx) == 0x90U, "RenderMeshAnimCtx curr_bone_idx mismatch");
#endif

/* Shared render table layout at kRenderTable_0002 (FX counter + bone twist weights). */
typedef struct RenderMeshFxGlobalsBlock {
    u32 fx_counter;
    f32 chain_twist_weights[26];
} RenderMeshFxGlobalsBlock;

STATIC_ASSERT(offsetof(RenderMeshFxGlobalsBlock, chain_twist_weights) == 0x04U, "RenderMeshFxGlobalsBlock chain_twist_weights mismatch");

#endif /* RENDER_GEOMETRY_MESH_PART04_H */
