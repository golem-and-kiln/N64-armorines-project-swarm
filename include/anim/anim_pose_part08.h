#ifndef ANIM_POSE_PART08_H
#define ANIM_POSE_PART08_H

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
    u32 reserved_00[7]; /* TODO: identify fields 0x00-0x1B */
    u32 flags_1c;       /* 0x1C: sub-state capability flags */
} AnimPoseSubState;

STATIC_ASSERT(offsetof(AnimPoseSubState, flags_1c) == 0x1C, "AnimPoseSubState flags_1c mismatch");

/* Detail state block referenced at offset 0x1BC of AnimPoseActor. */
typedef struct AnimPoseDetail {
    u32 reserved_000[434]; /* TODO: identify fields 0x000-0x6C7 */
    f32 slot_6c8;          /* TODO: confirm semantic name of 0x6C8 height offset */
    u32 reserved_6cc[24];  /* TODO: identify fields 0x6CC-0x72B */
    f32 slot_72c;          /* TODO: confirm semantic name of 0x72C height offset */
    u32 reserved_730[37];  /* TODO: identify fields 0x730-0x7C3 */
    s32 slot_7c4;          /* TODO: confirm semantic name of 0x7C4 state word */
    s32 slot_7c8;          /* TODO: confirm semantic name of 0x7C8 flag word */
    Vec3f vel_7cc;         /* 0x7CC: target velocity vector for lead aiming */
    u32 reserved_7d8[7];   /* TODO: identify fields 0x7D8-0x7F3 */
    s32 slot_7f4;          /* TODO: confirm semantic name of 0x7F4 freeze gate */
} AnimPoseDetail;

STATIC_ASSERT(offsetof(AnimPoseDetail, slot_6c8) == 0x6C8, "AnimPoseDetail slot_6c8 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetail, slot_72c) == 0x72C, "AnimPoseDetail slot_72c mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetail, slot_7c4) == 0x7C4, "AnimPoseDetail slot_7c4 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetail, slot_7c8) == 0x7C8, "AnimPoseDetail slot_7c8 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetail, vel_7cc) == 0x7CC, "AnimPoseDetail vel_7cc mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetail, slot_7f4) == 0x7F4, "AnimPoseDetail slot_7f4 mismatch");

/* Pose descriptor referenced at offset 0x14 of AnimPoseActor. */
typedef struct AnimPoseDesc {
    s32 kind;               /* 0x00: descriptor variant kind (0..14) */
    u32 reserved_04[4];     /* TODO: identify fields 0x04-0x13 */
    u32 flags_14;           /* 0x14: descriptor capability/state bitflags */
    union {
        f32 float_18;       /* 0x18: primary float parameter */
        struct {
            u16 mode_18;    /* 0x18: mode selector for kinds 0 and 2 */
            u16 reserved_1a; /* TODO: identify halfword at 0x1A */
        } mode;
    } payload_18;
    f32 float_1c;           /* TODO: confirm semantic name of 0x1C float parameter */
    f32 float_20;           /* TODO: confirm semantic name of 0x20 float parameter */
    f32 float_24;           /* TODO: confirm semantic name of 0x24 float parameter */
    f32 float_28;           /* TODO: confirm semantic name of 0x28 float parameter */
    u32 reserved_2c;        /* TODO: identify word at 0x2C */
    f32 float_30;           /* TODO: confirm semantic name of 0x30 float parameter */
    u32 reserved_34[4];     /* TODO: identify fields 0x34-0x43 */
    f32 float_44;           /* TODO: confirm semantic name of 0x44 float parameter */
    f32 float_48;           /* TODO: confirm semantic name of 0x48 float parameter */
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

/* Actor/pose instance block manipulated by anim_pose_part08 routines. */
typedef struct AnimPoseActor {
    u8 active_type;              /* 0x00: active state tag (1 = active) */
    u8 reserved_01[3];           /* TODO: identify bytes 0x01-0x03 */
    Vec3f pos;                   /* 0x04: world position */
    void *sector;                /* 0x10: current ground sector / handle */
    AnimPoseDesc *desc;          /* 0x14: pose descriptor */
    Vec3f vel_18;                /* 0x18: actor velocity vector */
    u32 reserved_24[6];          /* TODO: identify fields 0x24-0x3B */
    void *sub_actor_3c;          /* 0x3C: linked support/platform actor */
    u32 reserved_40[7];          /* TODO: identify fields 0x40-0x5B */
    f32 yaw;                     /* 0x5C: facing yaw angle in radians */
    f32 field_60;                /* TODO: confirm semantic name of 0x60 vertical offset */
    u32 reserved_64[31];         /* TODO: identify fields 0x64-0xDF */
    u32 status_flags;            /* 0xE0: actor status bitflags */
    u32 reserved_e4[27];         /* TODO: identify fields 0xE4-0x14F */
    u32 flags_150;               /* 0x150: secondary actor state bitflags */
    s32 timer_154;               /* TODO: confirm exact role of timer/count at 0x154 */
    u32 reserved_158[10];        /* TODO: identify fields 0x158-0x17F */
    AnimPoseSubState *sub_state; /* 0x180: optional sub-state pointer */
    u32 reserved_184[14];        /* TODO: identify fields 0x184-0x1BB */
    AnimPoseDetail *detail;      /* 0x1BC: detail state pointer */
    u32 reserved_1c0[5];         /* TODO: identify fields 0x1C0-0x1D3 */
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
STATIC_ASSERT(offsetof(AnimPoseActor, field_60) == 0x60, "AnimPoseActor field_60 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, status_flags) == 0xE0, "AnimPoseActor status_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, flags_150) == 0x150, "AnimPoseActor flags_150 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, timer_154) == 0x154, "AnimPoseActor timer_154 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, sub_state) == 0x180, "AnimPoseActor sub_state mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, detail) == 0x1BC, "AnimPoseActor detail mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, target_actor_1d4) == 0x1D4, "AnimPoseActor target_actor_1d4 mismatch");
#endif

#endif /* ANIM_POSE_PART08_H */
