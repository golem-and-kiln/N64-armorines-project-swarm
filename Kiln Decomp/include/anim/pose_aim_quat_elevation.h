#ifndef ANIM_POSE_AIM_QUAT_ELEVATION_H
#define ANIM_POSE_AIM_QUAT_ELEVATION_H

#include "common.h"
#include "types/swarm_structs.h"

/* Descriptor fallback height and radius constants. */
#define ANIM_POSE_HEIGHT_FALLBACK_122_88 122.87999725341797f
#define ANIM_POSE_HEIGHT_FALLBACK_102_40 102.39999389648438f
#define ANIM_POSE_STEP_RADIUS_SCALE      1.4199999570846558f

/* Aiming and ground-platform tolerance constants. */
#define ANIM_POSE_AIM_HEIGHT_WEIGHT      0.75
#define ANIM_POSE_HALF_ANGLE_SCALE       0.5f
#define ANIM_POSE_PLATFORM_SNAP_TOL      5.119999885559082

/* Surface tilt and slope pitch clamping constants. */
#define ANIM_POSE_TILT_COS_CLAMP_ANGLE   0.4363323450088501f
#define ANIM_POSE_TILT_MAX_HALF_ANGLE    0.1636246293783188f
#define ANIM_POSE_TILT_ANGLE_WEIGHT      0.375
#define ANIM_POSE_SLOPE_MAX_DEG          25.0f
#define ANIM_POSE_SLOPE_CLAMPED_VAL      18.75f

/* Sub-state block referenced at offset 0x180 of AnimPoseActor. */
typedef struct AnimPoseSubState {
    u32 pad_00[7]; /* 0x00: unreferenced padding */
    u32 flags_1c;       /* 0x1C: sub-state capability flags */
} AnimPoseSubState;

STATIC_ASSERT(offsetof(AnimPoseSubState, flags_1c) == 0x1C, "AnimPoseSubState flags_1c mismatch");

/* Detail state block referenced at offset 0x1BC of AnimPoseActor. */
typedef struct AnimPoseDetail {
    u32 pad_000[434]; /* 0x000: unreferenced padding */
    f32 eye_height_offset_6c8; /* 0x6C8: vertical eye/crouch height offset subtracted from base height */
    u32 pad_6cc[24];           /* 0x6CC: unreferenced padding */
    f32 camera_eye_delta_72c;  /* 0x72C: camera eye height delta subtracted from base height */
    u32 pad_730[37];           /* 0x730: unreferenced padding */
    s32 mount_target_7c4;      /* 0x7C4: non-zero when mounted on a linked target */
    s32 mount_subtype_7c8;     /* 0x7C8: linked/mounted target subtype (0 = on foot) */
    Vec3f vel_7cc;             /* 0x7CC: target velocity vector for lead aiming */
    u32 pad_7d8[7];            /* 0x7D8: unreferenced padding */
    s32 freeze_gate_7f4;       /* 0x7F4: non-zero freeze gate checked when gActorFreezeFlag == 1 */
} AnimPoseDetail;

STATIC_ASSERT(offsetof(AnimPoseDetail, eye_height_offset_6c8) == 0x6C8, "AnimPoseDetail eye_height_offset_6c8 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetail, camera_eye_delta_72c) == 0x72C, "AnimPoseDetail camera_eye_delta_72c mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetail, mount_target_7c4) == 0x7C4, "AnimPoseDetail mount_target_7c4 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetail, mount_subtype_7c8) == 0x7C8, "AnimPoseDetail mount_subtype_7c8 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetail, vel_7cc) == 0x7CC, "AnimPoseDetail vel_7cc mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetail, freeze_gate_7f4) == 0x7F4, "AnimPoseDetail freeze_gate_7f4 mismatch");

/* Pose descriptor referenced at offset 0x14 of AnimPoseActor. */
typedef struct AnimPoseDesc {
    s32 kind;               /* 0x00: descriptor variant kind (0..14) */
    u32 pad_04[4];          /* 0x04: unreferenced padding */
    u32 flags_14;           /* 0x14: descriptor capability/state bitflags */
    union {
        f32 float_18;       /* 0x18: primary float parameter */
        struct {
            u16 mode_18;    /* 0x18: mode selector for kinds 0 and 2 */
            u16 pad_1a;     /* 0x1A: unreferenced padding */
        } mode;
    } payload_18;
    f32 float_1c;           /* 0x1C: descriptor float parameter (kinds 0, 2, 5, 8, 10, 12, 14) */
    f32 float_20;           /* 0x20: descriptor float parameter (kinds 0, 2, 12, 14) */
    f32 float_24;           /* 0x24: descriptor float parameter (kind 0) */
    f32 float_28;           /* 0x28: descriptor float parameter (kinds 0, 1, 2, 4, 11) */
    u32 pad_2c;             /* 0x2C: unreferenced padding */
    f32 float_30;           /* 0x30: descriptor base height parameter (kinds 1, 4, 11) */
    u32 pad_34[4];          /* 0x34: unreferenced padding */
    f32 float_44;           /* 0x44: descriptor float parameter (kinds 7, 13) */
    f32 float_48;           /* 0x48: descriptor float parameter (kinds 7, 13) */
} AnimPoseDesc;

STATIC_ASSERT(offsetof(AnimPoseDesc, kind) == 0x00, "AnimPoseDesc kind mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, flags_14) == 0x14, "AnimPoseDesc flags_14 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, payload_18) == 0x18, "AnimPoseDesc payload_18 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, float_1c) == 0x1C, "AnimPoseDesc float_1c mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, float_20) == 0x20, "AnimPoseDesc float_20 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, float_24) == 0x24, "AnimPoseDesc float_24 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, float_28) == 0x28, "AnimPoseDesc float_28 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, float_30) == 0x30, "AnimPoseDesc float_30 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, float_44) == 0x44, "AnimPoseDesc float_44 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, float_48) == 0x48, "AnimPoseDesc float_48 mismatch");

/* Actor/pose instance block manipulated by pose_aim_quat_elevation routines. */
typedef struct AnimPoseActor {
    u8 active_type;              /* 0x00: active state tag (1 = active) */
    u8 pad_01[3];                /* 0x01: unreferenced padding */
    Vec3f pos;                   /* 0x04: world position */
    void *sector;                /* 0x10: current ground sector / handle */
    AnimPoseDesc *desc;          /* 0x14: pose descriptor */
    Vec3f vel_18;                /* 0x18: actor velocity vector */
    u32 pad_24[6];               /* 0x24: unreferenced padding */
    void *sub_actor_3c;          /* 0x3C: linked support/platform actor */
    u32 pad_40[7];               /* 0x40: unreferenced padding */
    f32 yaw;                     /* 0x5C: facing yaw angle in radians */
    f32 aim_height_offset_60;    /* 0x60: vertical aim-point offset added before target height */
    u32 pad_64[31];              /* 0x64: unreferenced padding */
    u32 status_flags;            /* 0xE0: actor status bitflags */
    u32 pad_e4[27];              /* 0xE4: unreferenced padding */
    u32 flags_150;               /* 0x150: secondary actor state bitflags */
    s32 override_timer_154;      /* 0x154: countdown timer/state tested <= 0 to dispatch AnimPose_Calc_0160 */
    u32 pad_158[10];        /* 0x158: unreferenced padding */
    AnimPoseSubState *sub_state; /* 0x180: optional sub-state pointer */
    u32 pad_184[14];        /* 0x184: unreferenced padding */
    AnimPoseDetail *detail;      /* 0x1BC: detail state pointer */
    u32 pad_1c0[5];         /* 0x1C0: unreferenced padding */
    void *target_actor_1d4;      /* 0x1D4: explicit aim target actor */
} AnimPoseActor;

STATIC_ASSERT(offsetof(AnimPoseActor, active_type) == 0x00, "AnimPoseActor active_type mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, pos) == 0x04, "AnimPoseActor pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseActor, sector) == 0x10, "AnimPoseActor sector mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, desc) == 0x14, "AnimPoseActor desc mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, vel_18) == 0x18, "AnimPoseActor vel_18 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, sub_actor_3c) == 0x3C, "AnimPoseActor sub_actor_3c mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, yaw) == 0x5C, "AnimPoseActor yaw mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, aim_height_offset_60) == 0x60, "AnimPoseActor aim_height_offset_60 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, status_flags) == 0xE0, "AnimPoseActor status_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, flags_150) == 0x150, "AnimPoseActor flags_150 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, override_timer_154) == 0x154, "AnimPoseActor override_timer_154 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, sub_state) == 0x180, "AnimPoseActor sub_state mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, detail) == 0x1BC, "AnimPoseActor detail mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, target_actor_1d4) == 0x1D4, "AnimPoseActor target_actor_1d4 mismatch");
#endif

#endif /* ANIM_POSE_AIM_QUAT_ELEVATION_H */
