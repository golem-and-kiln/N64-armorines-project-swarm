#ifndef ANIM_POSE_PART10_H
#define ANIM_POSE_PART10_H

#include "common.h"

typedef struct AnimPoseSubState {
    u32 reserved_00[7]; /* TODO: identify fields 0x00-0x1B */
    u32 flags_1c;       /* TODO: confirm bitmask semantics at 0x1C */
} AnimPoseSubState;

STATIC_ASSERT(offsetof(AnimPoseSubState, flags_1c) == 0x1C, "AnimPoseSubState flags_1c mismatch");

typedef struct AnimPoseDetail {
    u32 reserved_00[497]; /* TODO: identify fields 0x000-0x7C3 */
    s32 slot_7c4;         /* TODO: identify detail state field at 0x7C4 */
} AnimPoseDetail;

STATIC_ASSERT(offsetof(AnimPoseDetail, slot_7c4) == 0x7C4, "AnimPoseDetail slot_7c4 mismatch");

typedef struct AnimPoseDesc {
    s32 kind;              /* 0x00: descriptor variant kind (1..14) */
    u32 header_flags;      /* 0x04: descriptor header bitflags */
    u32 reserved_08[3];    /* TODO: identify fields 0x08-0x13 */
    u32 variant_flags;     /* 0x14: variant-specific flags */
    union {
        struct {
            u16 has_override; /* 0x18: non-zero enables override_val */
            u16 reserved_1a;  /* TODO: identify halfword at 0x1A */
            f32 override_val; /* 0x1C: override float value */
        } step;
        f32 float_val;        /* 0x18: primary variant float value */
    } payload;
    u32 reserved_20[2];    /* TODO: identify fields 0x20-0x27 */
    f32 param_28;          /* TODO: confirm semantic name of 0x28 float parameter */
    f32 param_2c;          /* TODO: confirm semantic name of 0x2C float parameter */
    u32 reserved_30;       /* TODO: identify field 0x30 */
    f32 scale_34;          /* TODO: confirm semantic name of 0x34 float parameter */
    u32 reserved_38[7];    /* TODO: identify fields 0x38-0x53 */
    u32 state_flags;       /* 0x54: pose state bitflags for kind 1 */
} AnimPoseDesc;

STATIC_ASSERT(offsetof(AnimPoseDesc, kind) == 0x00, "AnimPoseDesc kind mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, header_flags) == 0x04, "AnimPoseDesc header_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, variant_flags) == 0x14, "AnimPoseDesc variant_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, payload) == 0x18, "AnimPoseDesc payload mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, param_28) == 0x28, "AnimPoseDesc param_28 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, param_2c) == 0x2C, "AnimPoseDesc param_2c mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, scale_34) == 0x34, "AnimPoseDesc scale_34 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, state_flags) == 0x54, "AnimPoseDesc state_flags mismatch");

typedef struct AnimPoseActor {
    u8 active_type;              /* 0x00: actor/pose active type (1 = active) */
    u8 reserved_01[0x13];        /* TODO: identify fields 0x01-0x13 */
    AnimPoseDesc *desc;          /* 0x14: pose descriptor */
    u32 reserved_18[50];         /* TODO: identify fields 0x18-0xDF */
    u32 status_flags;            /* 0xE0: actor status bitflags */
    u32 reserved_e4[28];         /* TODO: identify fields 0xE4-0x153 */
    s32 timer_154;               /* TODO: confirm exact role of timer/count at 0x154 */
    u32 reserved_158[10];        /* TODO: identify fields 0x158-0x17F */
    AnimPoseSubState *sub_state; /* 0x180: optional sub-state pointer */
    u32 reserved_184[14];        /* TODO: identify fields 0x184-0x1BB */
    AnimPoseDetail *detail;      /* 0x1BC: detail state pointer */
} AnimPoseActor;

STATIC_ASSERT(offsetof(AnimPoseActor, active_type) == 0x00, "AnimPoseActor active_type mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseActor, desc) == 0x14, "AnimPoseActor desc mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, status_flags) == 0xE0, "AnimPoseActor status_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, timer_154) == 0x154, "AnimPoseActor timer_154 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, sub_state) == 0x180, "AnimPoseActor sub_state mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, detail) == 0x1BC, "AnimPoseActor detail mismatch");
#endif

#endif /* ANIM_POSE_PART10_H */
