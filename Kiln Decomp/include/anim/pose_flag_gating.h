#ifndef ANIM_POSE_FLAG_GATING_H
#define ANIM_POSE_FLAG_GATING_H

#include "common.h"

typedef struct AnimPoseSubState {
    u32 pad_00[7]; /* 0x00: unreferenced padding */
    u32 flags_1c;  /* 0x1C: sub-state capability bitflags (bit 16 disables query) */
} AnimPoseSubState;

STATIC_ASSERT(offsetof(AnimPoseSubState, flags_1c) == 0x1C, "AnimPoseSubState flags_1c mismatch");

typedef struct AnimPoseDetail {
    u32 pad_00[497];   /* 0x00: unreferenced padding */
    s32 mount_target_7c4; /* 0x7C4: non-zero when mounted on a linked target */
} AnimPoseDetail;

STATIC_ASSERT(offsetof(AnimPoseDetail, mount_target_7c4) == 0x7C4, "AnimPoseDetail mount_target_7c4 mismatch");

typedef struct AnimPoseDesc {
    s32 kind;              /* 0x00: descriptor variant kind (1..14) */
    u32 header_flags;      /* 0x04: descriptor header bitflags */
    u32 pad_08[3];         /* 0x08: unreferenced padding */
    u32 variant_flags;     /* 0x14: variant-specific flags */
    union {
        struct {
            u16 has_override; /* 0x18: non-zero enables override_val */
            u16 pad_1a;  /* 0x1A: unreferenced padding */
            f32 override_val; /* 0x1C: override float value */
        } step;
        f32 float_val;        /* 0x18: primary variant float value */
    } payload;
    u32 pad_20[2];         /* 0x20: unreferenced padding */
    f32 param_28;          /* 0x28: descriptor float parameter for kind 11 */
    f32 param_2c;          /* 0x2C: descriptor float parameter for kind 1 */
    u32 pad_30;            /* 0x30: unreferenced padding */
    f32 scale_34;          /* 0x34: descriptor float scale returned by AnimPose_Calc_0160 */
    u32 pad_38[7];         /* 0x38: unreferenced padding */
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
    u8 pad_01[0x13];             /* 0x01: unreferenced padding */
    AnimPoseDesc *desc;          /* 0x14: pose descriptor */
    u32 pad_18[50];              /* 0x18: unreferenced padding */
    u32 status_flags;            /* 0xE0: actor status bitflags */
    u32 pad_e4[28];              /* 0xE4: unreferenced padding */
    s32 override_timer_154;      /* 0x154: countdown timer/state tested <= 0 in timer-or-flag checks */
    u32 pad_158[10];        /* 0x158: unreferenced padding */
    AnimPoseSubState *sub_state; /* 0x180: optional sub-state pointer */
    u32 pad_184[14];        /* 0x184: unreferenced padding */
    AnimPoseDetail *detail;      /* 0x1BC: detail state pointer */
} AnimPoseActor;

STATIC_ASSERT(offsetof(AnimPoseActor, active_type) == 0x00, "AnimPoseActor active_type mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseActor, desc) == 0x14, "AnimPoseActor desc mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, status_flags) == 0xE0, "AnimPoseActor status_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, override_timer_154) == 0x154, "AnimPoseActor override_timer_154 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, sub_state) == 0x180, "AnimPoseActor sub_state mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, detail) == 0x1BC, "AnimPoseActor detail mismatch");
#endif

#endif /* ANIM_POSE_FLAG_GATING_H */
