#ifndef WORLD_STATIC_CUBIC_SPLINE_IO_H
#define WORLD_STATIC_CUBIC_SPLINE_IO_H

#include "common.h"
#include "types/swarm_structs.h"

#define WORLD_OBJ_UNINIT_OFFSET      0xDEADBEEFU
#define WORLD_OBJ_POS_RANGE_MIN      (-2000.0f)
#define WORLD_OBJ_POS_RANGE_MAX      2000.0f
#define WORLD_OBJ_ROT_RANGE_MIN      (-1.0f)
#define WORLD_OBJ_ROT_RANGE_MAX      1.0f
#define WORLD_OBJ_ONE_THIRD          0.3333333432674408f
#define WORLD_OBJ_QUAT_FIXED_SCALE   3.0518509447574615e-05f
#define WORLD_OBJ_TRACK_HEADER_BYTES 0x20U
#define WORLD_OBJ_TRACK_GROUP_OVERHEAD 0x38
#define WORLD_OBJ_ROOT_TABLE_ENTRIES 6
#define WORLD_OBJ_ROOT_TABLE_INIT_OFF 0x20U
#define WORLD_OBJ_TRACK_TABLE_ENTRIES 3
#define WORLD_OBJ_TRACK_TABLE_INIT_OFF 0x18U
#define WORLD_OBJ_POS_COMPONENTS     3
#define WORLD_OBJ_ROT_COMPONENTS     4
#define WORLD_OBJ_SAMPLE_STRIDE      0x10

#define WORLD_OBJ_BITADDR_SEG_MASK   0xF0000000U
#define WORLD_OBJ_BITADDR_OFF_MASK   0x0FFFFFFFU
#define WORLD_OBJ_BITADDR_WORD_MASK  0x0FFFFFE0U
#define WORLD_OBJ_BITADDR_SHIFT_MASK 0x1FU

/* Streamed animation cache entry containing a root offset table and byte length. */
typedef struct WorldObjAnimCacheEntry {
    void *data; /* 0x00: pointer to animation root SwarmOffsetTable */
    s32 size;   /* 0x04: total byte size of cached animation block */
} WorldObjAnimCacheEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldObjAnimCacheEntry) == 0x08U, "WorldObjAnimCacheEntry size mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimCacheEntry, size) == 0x04U, "WorldObjAnimCacheEntry size offset mismatch");
#endif

/* Animation track group header stored at entry 0 of section 5. */
typedef struct WorldObjAnimTrackDesc {
    s32 filter_radius;   /* 0x00: smoothing filter half-width for quaternion tracks */
    s32 frame_count;     /* 0x04: total animation keyframe count */
    s32 decode_mode;     /* 0x08: track codec (0=spline, 1=quantized, 2=raw) */
    f32 quant_tolerance; /* 0x0C: quantization tolerance copied to gWorldState_0034 */
    s32 rot_track_count; /* 0x10: number of 4-component rotation tracks */
    s32 pos_track_count; /* 0x14: number of 3-component position tracks */
    f32 sample_count_f;  /* 0x18: floating-point sample count */
    f32 sample_rate;     /* 0x1C: sample frames per animation frame */
} WorldObjAnimTrackDesc;

STATIC_ASSERT(sizeof(WorldObjAnimTrackDesc) == 0x20U, "WorldObjAnimTrackDesc size mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimTrackDesc, quant_tolerance) == 0x0CU, "WorldObjAnimTrackDesc quant_tolerance mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimTrackDesc, rot_track_count) == 0x10U, "WorldObjAnimTrackDesc rot_track_count mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimTrackDesc, pos_track_count) == 0x14U, "WorldObjAnimTrackDesc pos_track_count mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimTrackDesc, sample_count_f) == 0x18U, "WorldObjAnimTrackDesc sample_count_f mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimTrackDesc, sample_rate) == 0x1CU, "WorldObjAnimTrackDesc sample_rate mismatch");

/* Stateful cubic-spline bitstream channel decoder. */
typedef struct WorldObjSplineState {
    u32 bit_width;       /* 0x00: bits per quantized spline control point */
    f32 min_value;       /* 0x04: quantized minimum offset */
    f32 range_value;     /* 0x08: quantized value span (max - min) */
    u32 data_bit_cursor; /* 0x0C: packed bit address of first spline segment */
    f32 coeff0;          /* 0x10: active cubic polynomial constant term */
    f32 coeff1;          /* 0x14: active cubic polynomial linear term */
    f32 coeff2;          /* 0x18: active cubic polynomial quadratic term */
    f32 coeff3;          /* 0x1C: active cubic polynomial cubic term */
    u32 seg_duration;    /* 0x20: frame span of active segment */
    u32 seg_start_frame; /* 0x24: start frame index of active segment */
    s32 seg_index;       /* 0x28: active segment index */
    u32 seg_count;       /* 0x2C: total number of spline segments */
} WorldObjSplineState;

STATIC_ASSERT(sizeof(WorldObjSplineState) == 0x30U, "WorldObjSplineState size mismatch");
STATIC_ASSERT(offsetof(WorldObjSplineState, data_bit_cursor) == 0x0CU, "WorldObjSplineState data_bit_cursor mismatch");
STATIC_ASSERT(offsetof(WorldObjSplineState, coeff0) == 0x10U, "WorldObjSplineState coeff0 mismatch");
STATIC_ASSERT(offsetof(WorldObjSplineState, seg_duration) == 0x20U, "WorldObjSplineState seg_duration mismatch");
STATIC_ASSERT(offsetof(WorldObjSplineState, seg_start_frame) == 0x24U, "WorldObjSplineState seg_start_frame mismatch");
STATIC_ASSERT(offsetof(WorldObjSplineState, seg_index) == 0x28U, "WorldObjSplineState seg_index mismatch");
STATIC_ASSERT(offsetof(WorldObjSplineState, seg_count) == 0x2CU, "WorldObjSplineState seg_count mismatch");

/* Consecutive 32-bit words accessed across an unaligned bit boundary. */
typedef struct WorldObjBitWordPair {
    u32 low;  /* 0x00: lower-addressed 32-bit word containing starting bits */
    u32 high; /* 0x04: upper-addressed 32-bit word for bit-boundary spill */
} WorldObjBitWordPair;

STATIC_ASSERT(sizeof(WorldObjBitWordPair) == 0x08U, "WorldObjBitWordPair size mismatch");

/* Per-actor animation slot prefix exposing the active cache handle at offset 0x10. */
typedef struct WorldObjAnimSlotView {
    f32 frame;            /* 0x00: current animation frame */
    s16 anim_id;          /* 0x04: active animation slot index */
    s16 target_id;        /* 0x06: requested animation slot index */
    s16 frame_count;      /* 0x08: total frames in active animation */
    u8 loop_flag;         /* 0x0A: wraparound indicator */
    u8 dirty_flag;        /* 0x0B: pending/active animation flag */
    u32 loop_start_frame; /* 0x0C: loop restart frame */
    void **cache_handle;  /* 0x10: streamed animation offset-table handle */
} WorldObjAnimSlotView;

STATIC_ASSERT(offsetof(WorldObjAnimSlotView, cache_handle) == 0x10U, "WorldObjAnimSlotView cache_handle mismatch");

/* Per-bone track indices (-1 selects the default rest pose). */
typedef struct WorldObjBoneTrackPair {
    s16 pos_track_idx; /* 0x00: position track index */
    s16 rot_track_idx; /* 0x02: rotation track index */
} WorldObjBoneTrackPair;

STATIC_ASSERT(sizeof(WorldObjBoneTrackPair) == 0x04U, "WorldObjBoneTrackPair size mismatch");

/* Default bone rest pose (float translation + s16 normalized quaternion). */
typedef struct WorldObjBoneRestPose {
    Vec3f pos;       /* 0x00: default bone translation */
    s16 quat_raw[4]; /* 0x0C: fixed-point quaternion components */
} WorldObjBoneRestPose;

STATIC_ASSERT(sizeof(WorldObjBoneRestPose) == 0x14U, "WorldObjBoneRestPose size mismatch");
STATIC_ASSERT(offsetof(WorldObjBoneRestPose, quat_raw) == 0x0CU, "WorldObjBoneRestPose quat_raw mismatch");

/* Pre-resolved bone animation evaluation context for position/rotation sampling. */
typedef struct WorldObjAnimEvalCtx {
    const WorldObjBoneTrackPair *bone_refs; /* 0x00: per-bone track index table */
    const WorldObjBoneRestPose *rest_poses; /* 0x04: per-bone default rest poses */
    SwarmOffsetTable *pos_tracks;           /* 0x08: decoded position track table */
    SwarmOffsetTable *rot_tracks;           /* 0x0C: decoded rotation track table */
    s32 rot_offset_0;                       /* 0x10: first rotation keyframe float index */
    s32 rot_offset_1;                       /* 0x14: second rotation keyframe float index */
    s32 pos_offset_0;                       /* 0x18: first position keyframe float index */
    s32 pos_offset_1;                       /* 0x1C: second position keyframe float index */
    f32 blend_alpha;                        /* 0x20: interpolation fraction between keyframes */
} WorldObjAnimEvalCtx;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldObjAnimEvalCtx) == 0x24U, "WorldObjAnimEvalCtx size mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimEvalCtx, rot_tracks) == 0x0CU, "WorldObjAnimEvalCtx rot_tracks mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimEvalCtx, pos_offset_0) == 0x18U, "WorldObjAnimEvalCtx pos_offset_0 mismatch");
STATIC_ASSERT(offsetof(WorldObjAnimEvalCtx, blend_alpha) == 0x20U, "WorldObjAnimEvalCtx blend_alpha mismatch");
#endif

#endif /* WORLD_STATIC_CUBIC_SPLINE_IO_H */
