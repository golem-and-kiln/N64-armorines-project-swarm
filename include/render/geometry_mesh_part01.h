#ifndef RENDER_GEOMETRY_MESH_PART01_H
#define RENDER_GEOMETRY_MESH_PART01_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_MESH_PART01_UNINIT_OFFSET       0xDEADBEEFU
#define RENDER_MESH_PART01_ANIM_CACHE_TAG      4
#define RENDER_MESH_PART01_FLAG_FORCE_END      0x08000000U
#define RENDER_MESH_PART01_SHORT_ANGLE_TO_RAD  9.5876726845745e-05f
#define RENDER_MESH_PART01_FRAME_RATE_SCALE    0.06666666666666667
#define RENDER_MESH_PART01_TRACK_MIN_POS       (-2000.0f)
#define RENDER_MESH_PART01_TRACK_MAX_POS       2000.0f
#define RENDER_MESH_PART01_TRACK_MIN_NORM      (-1.0f)
#define RENDER_MESH_PART01_TRACK_MAX_NORM      1.0f

/* Consecutive 32-bit words read across an unaligned bit boundary. */
typedef struct RenderMeshBitWordPair {
    u32 low;
    u32 high;
} RenderMeshBitWordPair;

/* Single 32-bit bit-address cursor passed to WorldObj_Get_0043. */
typedef struct RenderMeshBitCursor {
    u32 bit_cursor;
} RenderMeshBitCursor;

/* Byte-indexed view for variable-size offset-table arenas. */
typedef struct RenderMeshByteBuffer {
    u8 data[1];
} RenderMeshByteBuffer;

/* Data block with an 8-byte header before the packed payload. */
typedef struct RenderMeshStreamBlock {
    u32 header[2]; /* TODO: identify 8-byte stream block header */
    u8 data[1];    /* 0x08: packed payload bytes */
} RenderMeshStreamBlock;

STATIC_ASSERT(offsetof(RenderMeshStreamBlock, data) == 0x08U, "RenderMeshStreamBlock data mismatch");

/* Quantized bit-stream reader passed to RenderMesh_Calc_0001. */
typedef struct RenderMeshQuantBitStream {
    u32 bit_cursor;  /* 0x00: packed bit address */
    u32 bit_width;   /* 0x04: bits per quantized sample */
    f32 min_value;   /* 0x08: quantized minimum offset */
    f32 range_value; /* 0x0C: quantized value span */
} RenderMeshQuantBitStream;

STATIC_ASSERT(sizeof(RenderMeshQuantBitStream) == 0x10U, "RenderMeshQuantBitStream size mismatch");

/* 16-byte sample channel stride written by RenderMesh_Update_0005 and RenderMesh_Update_0006. */
typedef struct RenderMeshSampleChannel {
    f32 value;          /* 0x00: decoded channel scalar */
    u32 reserved_04[3]; /* TODO: remaining vector/quaternion lanes */
} RenderMeshSampleChannel;

STATIC_ASSERT(sizeof(RenderMeshSampleChannel) == 0x10U, "RenderMeshSampleChannel size mismatch");

/* Spline/segment track decoder state shared with WorldObj_Update_0032/0033/0034. */
typedef struct RenderMeshSplineState {
    u32 degree;          /* 0x00: spline degree/order (stride_bits = degree * 4 + 6) */
    f32 base_value;      /* 0x04: value offset */
    f32 range_value;     /* 0x08: value scale */
    u32 base_bit_cursor; /* 0x0C: bit cursor at segment 0 */
    u32 ctrl_words[4];   /* 0x10: active segment control data */
    u32 span_count;      /* 0x20: sample span covered by current segment */
    u32 curr_span_start; /* 0x24: first sample index of current segment */
    u32 curr_segment_idx;/* 0x28: active segment index */
    u32 bits_per_ctrl;   /* 0x2C: bits per control element */
} RenderMeshSplineState;

STATIC_ASSERT(sizeof(RenderMeshSplineState) == 0x30U, "RenderMeshSplineState size mismatch");
STATIC_ASSERT(offsetof(RenderMeshSplineState, span_count) == 0x20U, "RenderMeshSplineState span_count mismatch");
STATIC_ASSERT(offsetof(RenderMeshSplineState, curr_span_start) == 0x24U, "RenderMeshSplineState curr_span_start mismatch");
STATIC_ASSERT(offsetof(RenderMeshSplineState, curr_segment_idx) == 0x28U, "RenderMeshSplineState curr_segment_idx mismatch");
STATIC_ASSERT(offsetof(RenderMeshSplineState, bits_per_ctrl) == 0x2CU, "RenderMeshSplineState bits_per_ctrl mismatch");

/* Track conversion header returned by SwarmOffsetTable_GetEntry(table, 0) in RenderMesh_Update_0007. */
typedef struct RenderMeshTrackHeader {
    s32 param_00;    /* 0x00: TODO identify parameter passed as arg 5 to WorldObj_Update_0030 */
    u32 reserved_04; /* TODO: identify word at 0x04 */
    s32 param_08;    /* 0x08: TODO identify parameter passed as arg 6 to WorldObj_Update_0030 */
    f32 scale_0c;    /* 0x0C: global track scale written to gWorldState_0034 */
    s32 count_10;    /* 0x10: sample count for second track */
    s32 count_14;    /* 0x14: sample count for first track */
} RenderMeshTrackHeader;

STATIC_ASSERT(sizeof(RenderMeshTrackHeader) == 0x18U, "RenderMeshTrackHeader size mismatch");
STATIC_ASSERT(offsetof(RenderMeshTrackHeader, scale_0c) == 0x0CU, "RenderMeshTrackHeader scale_0c mismatch");
STATIC_ASSERT(offsetof(RenderMeshTrackHeader, count_10) == 0x10U, "RenderMeshTrackHeader count_10 mismatch");
STATIC_ASSERT(offsetof(RenderMeshTrackHeader, count_14) == 0x14U, "RenderMeshTrackHeader count_14 mismatch");

/* Frame timing block overlaid on kCameraTable_0008. */
typedef struct RenderMeshTimingStep {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    f32 frame_step;  /* 0x04: frame delta scale */
} RenderMeshTimingStep;

STATIC_ASSERT(offsetof(RenderMeshTimingStep, frame_step) == 0x04U, "RenderMeshTimingStep frame_step mismatch");

/* Per-actor animation playback slot (0x14 bytes). */
typedef struct RenderMeshSlotState {
    f32 frame;                         /* 0x00: current animation frame */
    s16 anim_id;                       /* 0x04: active animation slot index (-1 if none) */
    s16 target_id;                     /* 0x06: requested animation slot index */
    s16 frame_count;                   /* 0x08: total frames in active animation */
    u8 loop_flag;                      /* 0x0A: set to 1 on wraparound */
    u8 dirty_flag;                     /* 0x0B: pending/active animation flag */
    s32 loop_start_frame;              /* 0x0C: loop restart frame (0xFFFF if non-looping/reset to 0) */
    SwarmOffsetTable **cache_handle;   /* 0x10: streamed animation buffer handle */
} RenderMeshSlotState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderMeshSlotState) == 0x14U, "RenderMeshSlotState size mismatch");
STATIC_ASSERT(offsetof(RenderMeshSlotState, anim_id) == 0x04U, "RenderMeshSlotState anim_id mismatch");
STATIC_ASSERT(offsetof(RenderMeshSlotState, target_id) == 0x06U, "RenderMeshSlotState target_id mismatch");
STATIC_ASSERT(offsetof(RenderMeshSlotState, frame_count) == 0x08U, "RenderMeshSlotState frame_count mismatch");
STATIC_ASSERT(offsetof(RenderMeshSlotState, loop_flag) == 0x0AU, "RenderMeshSlotState loop_flag mismatch");
STATIC_ASSERT(offsetof(RenderMeshSlotState, dirty_flag) == 0x0BU, "RenderMeshSlotState dirty_flag mismatch");
STATIC_ASSERT(offsetof(RenderMeshSlotState, loop_start_frame) == 0x0CU, "RenderMeshSlotState loop_start_frame mismatch");
STATIC_ASSERT(offsetof(RenderMeshSlotState, cache_handle) == 0x10U, "RenderMeshSlotState cache_handle mismatch");
#endif

/* Animation root-yaw header returned by SwarmOffsetTable_GetEntry(anim_table, 0). */
typedef struct RenderMeshAngleTable {
    u8 reserved_00[6]; /* TODO: identify fields 0x00-0x05 */
    u16 frame_count;   /* 0x06: total animation frames */
    s16 angles[1];     /* 0x08: packed yaw angle samples */
} RenderMeshAngleTable;

STATIC_ASSERT(offsetof(RenderMeshAngleTable, frame_count) == 0x06U, "RenderMeshAngleTable frame_count mismatch");
STATIC_ASSERT(offsetof(RenderMeshAngleTable, angles) == 0x08U, "RenderMeshAngleTable angles mismatch");

/* Animation metadata header returned by SwarmOffsetTable_GetEntry(group_table, 0). */
typedef struct RenderMeshAnimMeta {
    u16 reserved_00;      /* TODO: identify halfword at 0x00 */
    u16 loop_start_frame; /* 0x02: loop restart frame (0xFFFF = restart at 0) */
    u32 reserved_04;      /* TODO: identify word at 0x04 */
    f32 anim_speed;       /* 0x08: animation playback rate */
} RenderMeshAnimMeta;

STATIC_ASSERT(offsetof(RenderMeshAnimMeta, loop_start_frame) == 0x02U, "RenderMeshAnimMeta loop_start_frame mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimMeta, anim_speed) == 0x08U, "RenderMeshAnimMeta anim_speed mismatch");

/* Partial actor view exposing status_flags at 0xE0. */
typedef struct RenderMeshActorView {
    u32 reserved_00[56]; /* TODO: identify actor fields 0x00-0xDF */
    u32 status_flags;    /* 0xE0: actor status bitflags */
} RenderMeshActorView;

STATIC_ASSERT(offsetof(RenderMeshActorView, status_flags) == 0xE0U, "RenderMeshActorView status_flags mismatch");

/* Evaluated bone frame lookup state filled by RenderMesh_Update_0011 (0x24 bytes). */
typedef struct RenderMeshEvalState {
    void *rot_data;         /* 0x00: rotation track payload */
    void *pos_data;         /* 0x04: position track payload */
    void *scale_data_a;     /* 0x08: auxiliary track table 1 */
    void *scale_data_b;     /* 0x0C: auxiliary track table 2 */
    s32 frame_a_offset;     /* 0x10: clamped frame A byte offset (idx * 4) */
    s32 frame_b_offset;     /* 0x14: clamped frame B byte offset (idx * 4) */
    s32 frame_a_offset_alt; /* 0x18: wrapped frame A byte offset (idx * 4) */
    s32 frame_b_offset_alt; /* 0x1C: wrapped frame B byte offset (idx * 4) */
    f32 frac;               /* 0x20: fractional frame blend factor */
} RenderMeshEvalState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderMeshEvalState) == 0x24U, "RenderMeshEvalState size mismatch");
STATIC_ASSERT(offsetof(RenderMeshEvalState, frame_a_offset) == 0x10U, "RenderMeshEvalState frame_a_offset mismatch");
STATIC_ASSERT(offsetof(RenderMeshEvalState, frame_b_offset) == 0x14U, "RenderMeshEvalState frame_b_offset mismatch");
STATIC_ASSERT(offsetof(RenderMeshEvalState, frame_a_offset_alt) == 0x18U, "RenderMeshEvalState frame_a_offset_alt mismatch");
STATIC_ASSERT(offsetof(RenderMeshEvalState, frame_b_offset_alt) == 0x1CU, "RenderMeshEvalState frame_b_offset_alt mismatch");
STATIC_ASSERT(offsetof(RenderMeshEvalState, frac) == 0x20U, "RenderMeshEvalState frac mismatch");
#endif

#endif /* RENDER_GEOMETRY_MESH_PART01_H */
