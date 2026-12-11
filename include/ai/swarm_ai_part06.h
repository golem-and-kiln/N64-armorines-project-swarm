#ifndef AI_SWARM_AI_PART06_H
#define AI_SWARM_AI_PART06_H

#include "common.h"
#include "types/swarm_structs.h"

/* Top-level track table indices inside gEngineConfig->track_table. */
#define SWARM_CINEMA_TABLE_SHOTS          0
#define SWARM_CINEMA_TABLE_TIMELINE       1
#define SWARM_CINEMA_TABLE_FOV            3

/* Channel indices inside each cinema shot offset table. */
#define SWARM_CINEMA_CHANNEL_EYE          0
#define SWARM_CINEMA_CHANNEL_TARGET       1
#define SWARM_CINEMA_CHANNEL_FLAGS        2

/* Anchor-relative transform flags in SwarmCinemaConfig::anchor_flags_74. */
#define SWARM_CINEMA_ANCHOR_ACTOR_FLAG    0x00000001U
#define SWARM_CINEMA_ANCHOR_PLAYER_FLAG   0x00000002U

/* Natural cubic spline factor (1 / 6) used by SwarmAi_Calc_0069. */
#define SWARM_CINEMA_ONE_SIXTH_F          0.1666666716337204f
/* Fade contrast margin applied to timeline alpha in SwarmAi_Update_0073. */
#define SWARM_CINEMA_FADE_MARGIN_F        0.20000000298023224f
/* Default camera FOV returned when the FOV curve has no keyframes. */
#define SWARM_CINEMA_DEFAULT_FOV_F        47.5f
/* World-space scale factor applied to sampled cinema spline coordinates. */
#define SWARM_CINEMA_WORLD_SCALE_F        10.239999771118164f
/* Half-pi offset (radians) added to anchor actor yaw in double precision. */
#define SWARM_CINEMA_HALF_PI_D            1.5707963267948966

/* Camera spline keyframe (0x24-byte stride) evaluated by SwarmAi_Calc_0069. */
typedef struct SwarmCinemaKeyframe {
    Vec3f pos;          /* 0x00: world-space keyframe position */
    Vec3f second_deriv; /* 0x0C: precomputed natural cubic spline 2nd derivative */
    f32 arc_length;     /* 0x18: cumulative spline arc-length parameter */
    f32 time;           /* 0x1C: keyframe timestamp within the shot */
    u32 slot_20;        /* TODO: verify trailing keyframe word at 0x20 */
} SwarmCinemaKeyframe;

STATIC_ASSERT(sizeof(SwarmCinemaKeyframe) == 0x24U, "SwarmCinemaKeyframe size mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaKeyframe, second_deriv) == 0x0CU, "SwarmCinemaKeyframe second_deriv mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaKeyframe, arc_length) == 0x18U, "SwarmCinemaKeyframe arc_length mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaKeyframe, time) == 0x1CU, "SwarmCinemaKeyframe time mismatch");

/* Camera spline track containing keyframe count and inline keyframes. */
typedef struct SwarmCinemaTrack {
    u32 header_word_00; /* TODO: verify cinema track header word at 0x00 */
    s32 keyframe_count; /* 0x04: number of keyframes in keyframes[] */
    SwarmCinemaKeyframe keyframes[1];
} SwarmCinemaTrack;

STATIC_ASSERT(offsetof(SwarmCinemaTrack, keyframe_count) == 0x04U, "SwarmCinemaTrack keyframe_count mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaTrack, keyframes) == 0x08U, "SwarmCinemaTrack keyframes mismatch");

/* Per-shot hold flags stored in shot offset table entry 2. */
typedef struct SwarmCinemaShotFlags {
    s32 hold_eye_at_start;    /* 0x00: non-zero pins eye track time to shot start */
    s32 hold_target_at_start; /* 0x04: non-zero pins target track time to shot start */
} SwarmCinemaShotFlags;

STATIC_ASSERT(offsetof(SwarmCinemaShotFlags, hold_target_at_start) == 0x04U, "SwarmCinemaShotFlags offset mismatch");

/* Screen fade/tint timeline keyframe (0x14-byte stride) in track table entry 1. */
typedef struct SwarmCinemaFadeKey {
    Vec3f color; /* 0x00: RGB fade/tint vector sampled by SwarmAi_Update_0072 */
    f32 weight;  /* 0x0C: fade weight sampled by SwarmAi_Update_0073 */
    f32 time;    /* 0x10: keyframe timestamp */
} SwarmCinemaFadeKey;

STATIC_ASSERT(sizeof(SwarmCinemaFadeKey) == 0x14U, "SwarmCinemaFadeKey size mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaFadeKey, weight) == 0x0CU, "SwarmCinemaFadeKey weight mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaFadeKey, time) == 0x10U, "SwarmCinemaFadeKey time mismatch");

/* Screen fade/tint keyframe table returned by track table entry 1. */
typedef struct SwarmCinemaFadeTable {
    u32 header_word_00; /* TODO: verify fade table header word at 0x00 */
    s32 count;          /* 0x04: number of fade keyframes in keys[] */
    SwarmCinemaFadeKey keys[1];
} SwarmCinemaFadeTable;

STATIC_ASSERT(offsetof(SwarmCinemaFadeTable, count) == 0x04U, "SwarmCinemaFadeTable count mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaFadeTable, keys) == 0x08U, "SwarmCinemaFadeTable keys mismatch");

/* Camera FOV curve keyframe (0x08-byte stride) in track table entry 3. */
typedef struct SwarmCinemaFovKey {
    f32 fov;  /* 0x00: vertical field-of-view angle in degrees */
    f32 time; /* 0x04: keyframe timestamp */
} SwarmCinemaFovKey;

STATIC_ASSERT(sizeof(SwarmCinemaFovKey) == 0x08U, "SwarmCinemaFovKey size mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaFovKey, time) == 0x04U, "SwarmCinemaFovKey time mismatch");

/* Camera FOV keyframe table returned by track table entry 3. */
typedef struct SwarmCinemaFovTable {
    u32 header_word_00; /* TODO: verify FOV table header word at 0x00 */
    s32 count;          /* 0x04: number of FOV keyframes in keys[] */
    SwarmCinemaFovKey keys[1];
} SwarmCinemaFovTable;

STATIC_ASSERT(offsetof(SwarmCinemaFovTable, count) == 0x04U, "SwarmCinemaFovTable count mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaFovTable, keys) == 0x08U, "SwarmCinemaFovTable keys mismatch");

/* Actor view exposing position and yaw used as a cinema camera anchor. */
typedef struct SwarmCinemaAnchorActor {
    u32 header_word_00;   /* TODO: verify actor header word at 0x00 */
    Vec3f pos;            /* 0x04: world-space actor position */
    u32 reserved_10[19];  /* TODO: verify actor fields 0x10-0x5B */
    f32 yaw_5c;           /* 0x5C: actor heading angle in radians */
} SwarmCinemaAnchorActor;

STATIC_ASSERT(offsetof(SwarmCinemaAnchorActor, pos) == 0x04U, "SwarmCinemaAnchorActor pos mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaAnchorActor, yaw_5c) == 0x5CU, "SwarmCinemaAnchorActor yaw_5c mismatch");

/* Global player actor pointer slot overlaid on gAnimState_0048. */
typedef struct SwarmCinemaPlayerSlot {
    const SwarmCinemaAnchorActor *head; /* 0x00: active player actor pointer */
} SwarmCinemaPlayerSlot;

/* Camera target state updated by SwarmAi_Update_0075. */
typedef struct SwarmCinemaCameraTarget {
    u32 reserved_00[10]; /* TODO: verify camera fields 0x00-0x27 */
    f32 yaw_28;          /* 0x28: camera yaw angle in radians */
    f32 pitch_2c;        /* 0x2C: camera pitch angle in radians */
    u32 reserved_30[2];  /* TODO: verify camera fields 0x30-0x37 */
    Vec3f pos_38;        /* 0x38: world-space camera eye position */
} SwarmCinemaCameraTarget;

STATIC_ASSERT(offsetof(SwarmCinemaCameraTarget, yaw_28) == 0x28U, "SwarmCinemaCameraTarget yaw_28 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaCameraTarget, pitch_2c) == 0x2CU, "SwarmCinemaCameraTarget pitch_2c mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaCameraTarget, pos_38) == 0x38U, "SwarmCinemaCameraTarget pos_38 mismatch");

/* Cinema playback controller state overlaid on gEngineConfig. */
typedef struct SwarmCinemaConfig {
    void *alloc_block;                             /* 0x00: active cinema buffer handle */
    SwarmOffsetTable *track_table;                 /* 0x04: top-level cinema offset table */
    u32 reserved_08[4];                            /* TODO: verify config fields 0x08-0x17 */
    const SwarmCinemaAnchorActor *anchor_actor_18; /* 0x18: optional actor anchor for relative cinema */
    f32 current_time;                              /* 0x1C: current cinema playback timestamp */
    u32 reserved_20[4];                            /* TODO: verify config fields 0x20-0x2F */
    f32 range_min;                                 /* 0x30: minimum active camera playback time */
    f32 range_max;                                 /* 0x34: maximum active camera playback time */
    u32 active_mode;                               /* 0x38: non-zero while a cinema is active */
    u32 reserved_3c[14];                           /* TODO: verify config fields 0x3C-0x73 */
    u32 anchor_flags_74;                           /* 0x74: bit 0 = anchor_actor_18, bit 1 = player actor */
    u32 reserved_78[36];                           /* TODO: verify config fields 0x78-0x107 */
    Vec3f anchor_origin_108;                       /* 0x108: cached world anchor translation */
    f32 anchor_yaw_114;                            /* 0x114: cached world anchor yaw angle */
} SwarmCinemaConfig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmCinemaConfig, track_table) == 0x04U, "SwarmCinemaConfig track_table mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, anchor_actor_18) == 0x18U, "SwarmCinemaConfig anchor_actor_18 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, current_time) == 0x1CU, "SwarmCinemaConfig current_time mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, range_min) == 0x30U, "SwarmCinemaConfig range_min mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, range_max) == 0x34U, "SwarmCinemaConfig range_max mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, active_mode) == 0x38U, "SwarmCinemaConfig active_mode mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, anchor_flags_74) == 0x74U, "SwarmCinemaConfig anchor_flags_74 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, anchor_origin_108) == 0x108U, "SwarmCinemaConfig anchor_origin_108 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, anchor_yaw_114) == 0x114U, "SwarmCinemaConfig anchor_yaw_114 mismatch");
#endif

#endif /* AI_SWARM_AI_PART06_H */
