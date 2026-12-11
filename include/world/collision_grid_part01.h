#ifndef WORLD_COLLISION_GRID_PART01_H
#define WORLD_COLLISION_GRID_PART01_H

#include "common.h"
#include "types/swarm_structs.h"

#define WORLD_GRID_ACTOR_KIND_LIMIT     16U
#define WORLD_GRID_ACTOR_KIND_PLAYER    11U
#define WORLD_GRID_LIT_VTX_MODE_SPLIT   1U
#define WORLD_GRID_BEND_CURVE_MAX_STEP  0x19
#define WORLD_GRID_BEND_MODE_REVERSE    5
#define WORLD_GRID_BEND_BASE_SCALE      0.1
#define WORLD_GRID_BEND_REVERSE_SCALE   -2.0
#define WORLD_GRID_S16_NORM_SCALE       3.0518509447574615e-05f
#define WORLD_GRID_U32_HIGH_BIT_F32     2147483648.0f
#define WORLD_GRID_ACTOR_FLAG_DYNAMIC   0x00080000U
#define WORLD_GRID_SCENE_MODE_SKIP      2
#define WORLD_GRID_DESC_KIND_FILTER_MIN 9
#define WORLD_GRID_DESC_KIND_FILTER_LEN 2U
#define WORLD_GRID_DESC_FLAG_SKIP_SAVE  0x00000200U
#define WORLD_GRID_TRACK_NONE           (-1)

/* 32-bit word view for byte-array global symbols. */
typedef struct WorldGridWordSlot {
    u32 value;
} WorldGridWordSlot;

STATIC_ASSERT(sizeof(WorldGridWordSlot) == 0x04U, "WorldGridWordSlot size mismatch");

/* Actor-kind handler pointer table (kRenderTable_0001). */
typedef struct WorldGridPtrTable {
    s32 entries[WORLD_GRID_ACTOR_KIND_LIMIT];
} WorldGridPtrTable;

STATIC_ASSERT(sizeof(WorldGridPtrTable) == 0x40U, "WorldGridPtrTable size mismatch");

/* Bend curve float table (kRenderTable_0002, float values start at +0x04). */
typedef struct WorldGridCurveTable {
    u32 header_word; /* TODO: identify header word at 0x00 */
    f32 values[32];  /* 0x04: indexed curve weights */
} WorldGridCurveTable;

STATIC_ASSERT(offsetof(WorldGridCurveTable, values) == 0x04U, "WorldGridCurveTable values mismatch");

/* Render state header holding the active player-slot array (gRenderState_0108). */
typedef struct WorldGridRenderState {
    u32 reserved_00;       /* TODO: identify header word at 0x00 */
    u32 player_slots_addr; /* 0x04: base address of WorldGridPlayerSlot array */
    s32 player_slot_count; /* 0x08: number of active player slots */
} WorldGridRenderState;

STATIC_ASSERT(offsetof(WorldGridRenderState, player_slots_addr) == 0x04U,
              "WorldGridRenderState player_slots_addr mismatch");
STATIC_ASSERT(offsetof(WorldGridRenderState, player_slot_count) == 0x08U,
              "WorldGridRenderState player_slot_count mismatch");

/* Player slot pairing a primary actor at +0x000 with a secondary actor at +0x2B0 (0xD18 stride). */
typedef struct WorldGridPlayerSlot {
    u8 primary_actor[0x2B0];          /* 0x000: primary player actor storage */
    u8 secondary_actor[0xD18 - 0x2B0]; /* 0x2B0: secondary/weapon actor storage */
} WorldGridPlayerSlot;

STATIC_ASSERT(sizeof(WorldGridPlayerSlot) == 0xD18U, "WorldGridPlayerSlot size mismatch");
STATIC_ASSERT(offsetof(WorldGridPlayerSlot, secondary_actor) == 0x2B0U,
              "WorldGridPlayerSlot secondary_actor mismatch");

/* Animation root-motion timing parameter passed to WorldGrid_Update_0002. */
typedef struct WorldGridAnimParam {
    f32 time; /* 0x00: current animation frame/time */
} WorldGridAnimParam;

STATIC_ASSERT(offsetof(WorldGridAnimParam, time) == 0x00U, "WorldGridAnimParam time mismatch");

/* Static descriptor attached to WorldGridActor at +0x14. */
typedef struct WorldGridActorDesc {
    s32 actor_kind;    /* 0x00: actor category index (0..15) */
    u32 desc_flags;    /* 0x04: descriptor flags (0x200 skips save-bit writes for kinds 9..10) */
    u8 reserved_08[6]; /* TODO: identify bytes 0x08-0x0D */
    s8 primary_group;  /* 0x0E: primary render group index */
    u8 reserved_0f;    /* TODO: identify byte at 0x0F */
    s8 primary_frame;  /* 0x10: secondary/shadow render group index */
} WorldGridActorDesc;

STATIC_ASSERT(offsetof(WorldGridActorDesc, actor_kind) == 0x00U,
              "WorldGridActorDesc actor_kind mismatch");
STATIC_ASSERT(offsetof(WorldGridActorDesc, desc_flags) == 0x04U,
              "WorldGridActorDesc desc_flags mismatch");
STATIC_ASSERT(offsetof(WorldGridActorDesc, primary_group) == 0x0EU,
              "WorldGridActorDesc primary_group mismatch");
STATIC_ASSERT(offsetof(WorldGridActorDesc, primary_frame) == 0x10U,
              "WorldGridActorDesc primary_frame mismatch");

/* Scene actor instance (0x2B0-byte stride in WorldGridScene::actors). */
typedef struct WorldGridActor {
    u32 reserved_00;          /* TODO: identify header word at 0x00 */
    Vec3f pos;                /* 0x04: world position */
    void *tri_10;             /* 0x10: current floor/surface triangle */
    WorldGridActorDesc *desc; /* 0x14: static actor descriptor */
    u32 reserved_18[10];      /* TODO: identify fields 0x18-0x3F */
    Vec3f scale;              /* 0x40: world scale vector */
    u32 reserved_4c[4];       /* TODO: identify fields 0x4C-0x5B */
    f32 yaw;                  /* 0x5C: actor yaw angle */
    u32 reserved_60[17];      /* TODO: identify fields 0x60-0xA3 */
    s32 mtx_addr;             /* 0xA4: current transform matrix handle/address */
    u32 reserved_a8[14];      /* TODO: identify fields 0xA8-0xDF */
    u32 status_flags;         /* 0xE0: actor status bitflags */
    u32 reserved_e4[30];      /* TODO: identify fields 0xE4-0x15B */
    u32 group_mask_15c;       /* 0x15C: active mesh group bitmask */
    u8 reserved_160;          /* TODO: identify byte at 0x160 */
    s8 anim_state_161;        /* 0x161: signed animation state parameter */
    u8 reserved_162[2];       /* TODO: identify bytes 0x162-0x163 */
    u32 reserved_164[81];     /* TODO: identify fields 0x164-0x2A7 */
    u32 tick_id_2a8;          /* 0x2A8: cache key tag for lit-vertex lookup */
    u32 reserved_2ac;         /* TODO: identify trailing word at 0x2AC */
} WorldGridActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldGridActor) == 0x2B0U, "WorldGridActor size mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, pos) == 0x04U, "WorldGridActor pos mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, tri_10) == 0x10U, "WorldGridActor tri_10 mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, desc) == 0x14U, "WorldGridActor desc mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, scale) == 0x40U, "WorldGridActor scale mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, yaw) == 0x5CU, "WorldGridActor yaw mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, mtx_addr) == 0xA4U, "WorldGridActor mtx_addr mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, status_flags) == 0xE0U,
              "WorldGridActor status_flags mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, group_mask_15c) == 0x15CU,
              "WorldGridActor group_mask_15c mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, anim_state_161) == 0x161U,
              "WorldGridActor anim_state_161 mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, tick_id_2a8) == 0x2A8U,
              "WorldGridActor tick_id_2a8 mismatch");
#endif

/* Pose/render event descriptor passed as the 3rd argument to WorldGrid_Update_0003. */
typedef struct WorldGridEventDesc {
    s32 ctx_flag;         /* 0x00: non-zero submits lit-vertex model to CoreCtx */
    s32 render_flag;      /* 0x04: non-zero invokes RenderMesh_Update_0035 */
    u32 reserved_08;      /* TODO: identify word at 0x08 */
    void *model_handle;   /* 0x0C: model handle */
    u32 reserved_10[2];   /* TODO: identify fields 0x10-0x17 */
    s32 group_idx;        /* 0x18: active mesh group index */
    s32 shadow_group_idx; /* 0x1C: secondary/shadow mesh group index */
} WorldGridEventDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldGridEventDesc, render_flag) == 0x04U,
              "WorldGridEventDesc render_flag mismatch");
STATIC_ASSERT(offsetof(WorldGridEventDesc, model_handle) == 0x0CU,
              "WorldGridEventDesc model_handle mismatch");
STATIC_ASSERT(offsetof(WorldGridEventDesc, group_idx) == 0x18U,
              "WorldGridEventDesc group_idx mismatch");
STATIC_ASSERT(offsetof(WorldGridEventDesc, shadow_group_idx) == 0x1CU,
              "WorldGridEventDesc shadow_group_idx mismatch");
#endif

/* Cached lit-vertex data header returned by Boot_Update_0004. */
typedef struct WorldGridLitVtxBlock {
    u32 mode;             /* 0x00: 1 = split vtx/light offsets; otherwise inline payload at 0x08 */
    u32 vtx_table_offset; /* 0x04: byte offset to vertex table when mode == 1 */
    u32 light_offset;     /* 0x08: byte offset to light data when mode == 1, or inline start */
} WorldGridLitVtxBlock;

STATIC_ASSERT(offsetof(WorldGridLitVtxBlock, vtx_table_offset) == 0x04U,
              "WorldGridLitVtxBlock vtx_table_offset mismatch");
STATIC_ASSERT(offsetof(WorldGridLitVtxBlock, light_offset) == 0x08U,
              "WorldGridLitVtxBlock light_offset mismatch");

/* Handle slot pointing to a cached WorldGridLitVtxBlock. */
typedef struct WorldGridLitVtxHandle {
    WorldGridLitVtxBlock *block; /* 0x00: dereferenced lit-vertex payload */
} WorldGridLitVtxHandle;

/* Pivot-rotation bend/recoil state updated by WorldGrid_Update_0005. */
typedef struct WorldGridBendState {
    u8 reserved_00[0x12]; /* TODO: identify bytes 0x00-0x11 */
    s8 step_index;        /* 0x12: curve step index (counted down from 0x19) */
    u8 reserved_13;       /* TODO: identify byte at 0x13 */
    s8 target_part;       /* 0x14: part ID that decrements step_index */
    u8 reserved_15[3];    /* TODO: identify bytes 0x15-0x17 */
    Vec3f rot_axis;       /* 0x18: axis of pivot rotation */
} WorldGridBendState;

STATIC_ASSERT(offsetof(WorldGridBendState, step_index) == 0x12U,
              "WorldGridBendState step_index mismatch");
STATIC_ASSERT(offsetof(WorldGridBendState, target_part) == 0x14U,
              "WorldGridBendState target_part mismatch");
STATIC_ASSERT(offsetof(WorldGridBendState, rot_axis) == 0x18U,
              "WorldGridBendState rot_axis mismatch");

/* Per-bone keyframe track map entry (0x04-byte stride). */
typedef struct WorldGridTrackMapEntry {
    s16 pos_track_idx; /* 0x00: translation track index (-1 = use rest pose) */
    s16 rot_track_idx; /* 0x02: rotation track index (-1 = use rest pose) */
} WorldGridTrackMapEntry;

STATIC_ASSERT(sizeof(WorldGridTrackMapEntry) == 0x04U, "WorldGridTrackMapEntry size mismatch");

/* Per-bone default rest pose (0x14-byte stride). */
typedef struct WorldGridRestPose {
    Vec3f pos; /* 0x00: rest translation */
    s16 rot_x; /* 0x0C: S16-quantized quaternion X */
    s16 rot_y; /* 0x0E: S16-quantized quaternion Y */
    s16 rot_z; /* 0x10: S16-quantized quaternion Z */
    s16 rot_w; /* 0x12: S16-quantized quaternion W */
} WorldGridRestPose;

STATIC_ASSERT(sizeof(WorldGridRestPose) == 0x14U, "WorldGridRestPose size mismatch");
STATIC_ASSERT(offsetof(WorldGridRestPose, rot_x) == 0x0CU, "WorldGridRestPose rot_x mismatch");
STATIC_ASSERT(offsetof(WorldGridRestPose, rot_w) == 0x12U, "WorldGridRestPose rot_w mismatch");

/* Animation track sampling state used by WorldGrid_Update_0008..0010. */
typedef struct WorldGridAnimSampler {
    const WorldGridTrackMapEntry *track_map; /* 0x00: bone-to-track index table */
    const WorldGridRestPose *rest_poses;     /* 0x04: default rest poses */
    SwarmOffsetTable *pos_tracks;            /* 0x08: translation keyframe tracks */
    SwarmOffsetTable *rot_tracks;            /* 0x0C: rotation keyframe tracks */
    s32 rot_frame_a_word;                    /* 0x10: float word index for rot frame A */
    s32 rot_frame_b_word;                    /* 0x14: float word index for rot frame B */
    s32 pos_frame_a_word;                    /* 0x18: float word index for pos frame A */
    s32 pos_frame_b_word;                    /* 0x1C: float word index for pos frame B */
    f32 blend_factor;                        /* 0x20: inter-keyframe blend factor */
} WorldGridAnimSampler;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldGridAnimSampler, rest_poses) == 0x04U,
              "WorldGridAnimSampler rest_poses mismatch");
STATIC_ASSERT(offsetof(WorldGridAnimSampler, pos_tracks) == 0x08U,
              "WorldGridAnimSampler pos_tracks mismatch");
STATIC_ASSERT(offsetof(WorldGridAnimSampler, rot_tracks) == 0x0CU,
              "WorldGridAnimSampler rot_tracks mismatch");
STATIC_ASSERT(offsetof(WorldGridAnimSampler, rot_frame_a_word) == 0x10U,
              "WorldGridAnimSampler rot_frame_a_word mismatch");
STATIC_ASSERT(offsetof(WorldGridAnimSampler, rot_frame_b_word) == 0x14U,
              "WorldGridAnimSampler rot_frame_b_word mismatch");
STATIC_ASSERT(offsetof(WorldGridAnimSampler, pos_frame_a_word) == 0x18U,
              "WorldGridAnimSampler pos_frame_a_word mismatch");
STATIC_ASSERT(offsetof(WorldGridAnimSampler, pos_frame_b_word) == 0x1CU,
              "WorldGridAnimSampler pos_frame_b_word mismatch");
STATIC_ASSERT(offsetof(WorldGridAnimSampler, blend_factor) == 0x20U,
              "WorldGridAnimSampler blend_factor mismatch");
#endif

/* N64 RSP 4x4 S15.16 fixed-point matrix layout (0x40 bytes). */
typedef struct WorldGridFixedMtx {
    u32 int_part[8];  /* 0x00: packed upper 16-bit integer parts */
    u32 frac_part[8]; /* 0x20: packed lower 16-bit fractional parts */
} WorldGridFixedMtx;

STATIC_ASSERT(sizeof(WorldGridFixedMtx) == 0x40U, "WorldGridFixedMtx size mismatch");
STATIC_ASSERT(offsetof(WorldGridFixedMtx, frac_part) == 0x20U,
              "WorldGridFixedMtx frac_part mismatch");

/* Active scene registry accessed by persistent actor state bitfield helpers. */
typedef struct WorldGridScene {
    s32 mode;                               /* 0x00: scene mode (2 skips save-bit updates) */
    u32 reserved_04[26];                    /* TODO: identify fields 0x04-0x6B */
    SwarmOffsetTable *save_data_root;       /* 0x6C: persistent level state offset table */
    u32 reserved_70[28];                    /* TODO: identify fields 0x70-0xDF */
    WorldGridActor *actors;                 /* 0xE0: contiguous static scene actor array */
    u32 reserved_e4;                        /* TODO: identify word at 0xE4 */
    s32 actor_count;                        /* 0xE8: number of entries in actors[] */
    u8 reserved_ec[0x123E0 - 0xEC];         /* TODO: identify fields 0xEC-0x123DF */
    s32 level_slot_idx;                     /* 0x123E0: active level index in save_data_root */
} WorldGridScene;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldGridScene, save_data_root) == 0x6CU,
              "WorldGridScene save_data_root mismatch");
STATIC_ASSERT(offsetof(WorldGridScene, actors) == 0xE0U, "WorldGridScene actors mismatch");
STATIC_ASSERT(offsetof(WorldGridScene, actor_count) == 0xE8U,
              "WorldGridScene actor_count mismatch");
STATIC_ASSERT(offsetof(WorldGridScene, level_slot_idx) == 0x123E0U,
              "WorldGridScene level_slot_idx mismatch");
#endif

#endif /* WORLD_COLLISION_GRID_PART01_H */
