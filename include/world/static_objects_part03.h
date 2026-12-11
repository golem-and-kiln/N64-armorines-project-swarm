#ifndef WORLD_STATIC_OBJECTS_PART03_H
#define WORLD_STATIC_OBJECTS_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

#define WORLD_OBJ_QUAT_FIXED_SCALE   3.0518509447574615e-05f
#define WORLD_OBJ_LOOP_START_DEFAULT 0xFFFFU
#define WORLD_OBJ_UNINIT_OFFSET      0xDEADBEEFU

#define WORLD_OBJ_DECODE_SPLINE      0
#define WORLD_OBJ_DECODE_QUANT       1
#define WORLD_OBJ_DECODE_RAW         2
#define WORLD_OBJ_QUAT_COMPONENTS    4

/* Per-actor animation playback slot referencing streamed track tables. */
typedef struct WorldObjAnimSlot {
    f32 frame;                         /* 0x00: current animation frame */
    s16 anim_id;                       /* 0x04: active animation slot index */
    s16 target_id;                     /* 0x06: requested animation slot index */
    s16 frame_count;                   /* 0x08: total frames in active animation */
    u8 loop_flag;                      /* 0x0A: wraparound indicator */
    u8 dirty_flag;                     /* 0x0B: pending/active animation flag */
    u32 loop_start_frame;              /* 0x0C: loop restart frame (0xFFFF = restart at 0) */
    SwarmOffsetTable **cache_handle;   /* 0x10: streamed animation offset-table handle */
} WorldObjAnimSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldObjAnimSlot) == 0x14U, "WorldObjAnimSlot size mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimSlot, loop_start_frame) == 0x0CU, "WorldObjAnimSlot loop_start_frame mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimSlot, cache_handle) == 0x10U, "WorldObjAnimSlot cache_handle mismatch");
#endif

/* Track group timing descriptor stored at entry 0 of track group table (entry 5). */
typedef struct WorldObjAnimTrackHeader {
    u32 reserved_00[6]; /* TODO: identify track header words 0x00-0x17 */
    f32 sample_count_f; /* 0x18: total keyframe sample count */
    f32 sample_rate;    /* 0x1C: sample frames per animation frame */
} WorldObjAnimTrackHeader;

STATIC_ASSERT(sizeof(WorldObjAnimTrackHeader) == 0x20U, "WorldObjAnimTrackHeader size mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimTrackHeader, sample_count_f) == 0x18U, "WorldObjAnimTrackHeader sample_count_f mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimTrackHeader, sample_rate) == 0x1CU, "WorldObjAnimTrackHeader sample_rate mismatch");

/* Per-bone track indices (-1 selects the default rest pose). */
typedef struct WorldObjBoneTrackRef {
    s16 pos_track_idx; /* 0x00: position track index */
    s16 rot_track_idx; /* 0x02: rotation track index */
} WorldObjBoneTrackRef;

STATIC_ASSERT(sizeof(WorldObjBoneTrackRef) == 0x04U, "WorldObjBoneTrackRef size mismatch");

/* Bone track-reference block stored at entry 1 of an animation table. */
typedef struct WorldObjBoneTrackTable {
    u32 reserved_00[2];           /* TODO: identify 8-byte track table header */
    WorldObjBoneTrackRef refs[1]; /* 0x08: per-bone position/rotation track refs */
} WorldObjBoneTrackTable;

STATIC_ASSERT(offsetof(WorldObjBoneTrackTable, refs) == 0x08U, "WorldObjBoneTrackTable refs mismatch");

/* Default bone rest pose (float translation + s16 normalized quaternion). */
typedef struct WorldObjRestPose {
    Vec3f pos;       /* 0x00: default bone translation */
    s16 quat_raw[4]; /* 0x0C: fixed-point quaternion components */
} WorldObjRestPose;

STATIC_ASSERT(sizeof(WorldObjRestPose) == 0x14U, "WorldObjRestPose size mismatch");
STATIC_ASSERT(offsetof(WorldObjRestPose, quat_raw) == 0x0CU, "WorldObjRestPose quat_raw mismatch");

/* Rest-pose block stored at entry 2 of an animation table. */
typedef struct WorldObjRestPoseTable {
    u32 stride;      /* 0x00: byte stride between rest pose records */
    u32 reserved_04; /* TODO: identify header word at 0x04 */
    u8 data[1];      /* 0x08: packed rest pose records */
} WorldObjRestPoseTable;

STATIC_ASSERT(offsetof(WorldObjRestPoseTable, data) == 0x08U, "WorldObjRestPoseTable data mismatch");

/* 16-byte sample channel stride written by WorldObj_Update_0029. */
typedef struct WorldObjSampleChannel {
    f32 value;          /* 0x00: decoded channel sample */
    u32 reserved_04[3]; /* TODO: remaining vector/quaternion component lanes */
} WorldObjSampleChannel;

STATIC_ASSERT(sizeof(WorldObjSampleChannel) == 0x10U, "WorldObjSampleChannel size mismatch");

#endif /* WORLD_STATIC_OBJECTS_PART03_H */
