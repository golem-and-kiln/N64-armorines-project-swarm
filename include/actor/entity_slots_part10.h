#ifndef ACTOR_ENTITY_SLOTS_PART10_H
#define ACTOR_ENTITY_SLOTS_PART10_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_SLOT_STATE_IDLE_2           2
#define ACTOR_SLOT_STATE_3                3
#define ACTOR_SLOT_STATE_4                4
#define ACTOR_SLOT_STATE_5                5
#define ACTOR_SLOT_STATE_7                7
#define ACTOR_SLOT_STATE_0C               0x0C
#define ACTOR_SLOT_STATE_0D               0x0D
#define ACTOR_SLOT_STATE_0E               0x0E
#define ACTOR_SLOT_STATE_0F               0x0F
#define ACTOR_SLOT_STATE_10               0x10
#define ACTOR_SLOT_STATE_11               0x11
#define ACTOR_SLOT_STATE_12               0x12
#define ACTOR_SLOT_STATE_20               0x20

#define ACTOR_SLOT_POSE_DESC_FLAG_1       0x00000001U
#define ACTOR_SLOT_POSE_DESC_FLAG_2       0x00000002U

#define ACTOR_SLOT_POSE_FLAG_80           0x00000080U
#define ACTOR_SLOT_POSE_FLAG_800          0x00000800U
#define ACTOR_SLOT_POSE_FLAG_1000         0x00001000U
#define ACTOR_SLOT_POSE_FLAG_6000         0x00006000U

#define ACTOR_SLOT_ENTITY_FLAG_620_8000   0x00008000U
#define ACTOR_SLOT_ENTITY_FLAG_624_8000   0x00008000U
#define ACTOR_SLOT_ENTITY_FLAG_66C_10     0x00000010U
#define ACTOR_SLOT_ENTITY_FLAG_670_10     0x00000010U
#define ACTOR_SLOT_ENTITY_FLAG_7A0_1      0x00000001U

#define ACTOR_SLOT_VIEW_VAL_025           0.25f
#define ACTOR_SLOT_VIEW_VAL_01875         0.1875f
#define ACTOR_SLOT_VIEW_HALF_PI           1.5707964897155762f
#define ACTOR_SLOT_VIEW_BOUND_POS         437.5f
#define ACTOR_SLOT_VIEW_BOUND_NEG         (-675.0f)

#define ACTOR_SLOT_TIMER_LIMIT_11_25      11.25
#define ACTOR_SLOT_TIMER_LIMIT_3_0        3.0
#define ACTOR_SLOT_TIMER_LIMIT_1_5        1.5
#define ACTOR_SLOT_STATE_TIMEOUT_75S      75.0f
#define ACTOR_SLOT_SMOOTH_RATE_025        0.25f
#define ACTOR_SLOT_VEL_SCALE_389          389.1199951171875f
#define ACTOR_SLOT_GROUND_CLEARANCE_61    61.439998626708984f
#define ACTOR_SLOT_AXIS_SPEED_NEG_30      (-30.719999313354492f)
#define ACTOR_SLOT_AXIS_SPEED_POS_30      30.719999313354492f
#define ACTOR_SLOT_JUMP_VEL_Y_307         307.1999816894531f

#define ACTOR_SLOT_HUD_EVENT_015E         0x15E
#define ACTOR_SLOT_ACTION_CODE_07F8       0x07F8

/* View/bounds parameter block initialized by ActorSlot_Calc_0119. */
typedef struct ActorSlotViewConfig {
    s32 slot_00;          /* TODO: confirm index/ID cleared to -1 at 0x00 */
    s32 slot_04;          /* TODO: confirm index/ID cleared to -1 at 0x04 */
    s32 slot_08;          /* TODO: confirm field cleared to 0 at 0x08 */
    u32 reserved_0c[33];  /* TODO: identify fields 0x0C-0x8F */
    f32 slot_90;          /* TODO: confirm scalar initialized to 0.25f at 0x90 */
    f32 slot_94;          /* TODO: confirm scalar initialized to 0.1875f at 0x94 */
    f32 slot_98;          /* TODO: confirm scalar initialized to 0.25f at 0x98 */
    s32 slot_9c;          /* TODO: confirm field cleared to 0 at 0x9C */
    f32 slot_a0;          /* TODO: confirm angle initialized to pi/2 at 0xA0 */
    s32 slot_a4;          /* TODO: confirm field cleared to 0 at 0xA4 */
    s32 slot_a8;          /* TODO: confirm field cleared to 0 at 0xA8 */
    f32 slot_ac;          /* TODO: confirm bound initialized to 437.5f at 0xAC */
    f32 slot_b0;          /* TODO: confirm bound initialized to -675.0f at 0xB0 */
    s32 slot_b4;          /* TODO: confirm field cleared to 0 at 0xB4 */
    s32 slot_b8;          /* TODO: confirm field cleared to 0 at 0xB8 */
} ActorSlotViewConfig;

STATIC_ASSERT(offsetof(ActorSlotViewConfig, slot_08) == 0x08U, "ActorSlotViewConfig slot_08 mismatch");
STATIC_ASSERT(offsetof(ActorSlotViewConfig, slot_90) == 0x90U, "ActorSlotViewConfig slot_90 mismatch");
STATIC_ASSERT(offsetof(ActorSlotViewConfig, slot_9c) == 0x9CU, "ActorSlotViewConfig slot_9c mismatch");
STATIC_ASSERT(offsetof(ActorSlotViewConfig, slot_a0) == 0xA0U, "ActorSlotViewConfig slot_a0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotViewConfig, slot_ac) == 0xACU, "ActorSlotViewConfig slot_ac mismatch");
STATIC_ASSERT(offsetof(ActorSlotViewConfig, slot_b8) == 0xB8U, "ActorSlotViewConfig slot_b8 mismatch");

/* Actor profile descriptor referenced at offset 0x570. */
typedef struct ActorSlotProfile {
    u8 reserved_00[0x40U]; /* TODO: identify fields 0x00-0x3F */
    u8 alt_model_flag_40;  /* 0x40: non-zero bypasses freeze gate in ActorSlot_Update_0126 */
} ActorSlotProfile;

STATIC_ASSERT(offsetof(ActorSlotProfile, alt_model_flag_40) == 0x40U,
              "ActorSlotProfile alt_model_flag_40 mismatch");

/* Pose descriptor referenced by ActorSlotPose::desc. */
typedef struct ActorSlotPoseDesc {
    u32 reserved_00[5]; /* TODO: identify fields 0x00-0x13 */
    u32 flags_14;       /* 0x14: capability flags checked for bits 0x1 and 0x2 */
    u32 reserved_18[2]; /* TODO: identify fields 0x18-0x1F */
    f32 scale_20;       /* 0x20: vertical velocity scale multiplier */
} ActorSlotPoseDesc;

STATIC_ASSERT(offsetof(ActorSlotPoseDesc, flags_14) == 0x14U, "ActorSlotPoseDesc flags_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotPoseDesc, scale_20) == 0x20U, "ActorSlotPoseDesc scale_20 mismatch");

/* Pose/physics actor state passed as the secondary argument to ActorSlot callbacks. */
typedef struct ActorSlotPose {
    u32 reserved_00;              /* TODO: identify header word at 0x00 */
    Vec3f pos;                    /* 0x04: world position */
    void *resource_ptr;           /* 0x10: SwarmAnimHandle resource pointer */
    const ActorSlotPoseDesc *desc;/* 0x14: pose descriptor */
    Vec3f vel;                    /* 0x18: velocity vector (cleared in ActorSlot_Step_0127) */
    u32 reserved_24[75];          /* TODO: identify fields 0x24-0x14F */
    u32 flags_150;                /* 0x150: pose flags (0x80, 0x800, 0x1000, 0x6000) */
} ActorSlotPose;

STATIC_ASSERT(offsetof(ActorSlotPose, pos) == 0x04U, "ActorSlotPose pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotPose, resource_ptr) == 0x10U, "ActorSlotPose resource_ptr mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, desc) == 0x14U, "ActorSlotPose desc mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, vel) == 0x18U, "ActorSlotPose vel mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, flags_150) == 0x150U, "ActorSlotPose flags_150 mismatch");
#endif

/* Primary actor slot controller state accessed by entity_slots_part10. */
typedef struct ActorSlotEntity {
    u8 reserved_00[0xEEU];               /* TODO: identify fields 0x000-0x0ED */
    s8 slot_ee;                          /* TODO: confirm byte flag checked on freeze */
    u8 reserved_ef[0x481U];              /* TODO: identify fields 0x0EF-0x56F */
    const ActorSlotProfile *profile_570; /* 0x570: character profile descriptor */
    u32 reserved_574[39];                /* TODO: identify fields 0x574-0x60F */
    s16 state_id;                        /* 0x610: current actor state ID */
    u16 reserved_612[3];                 /* TODO: identify fields 0x612-0x617 */
    f32 state_timer;                     /* 0x618: elapsed state timer */
    u32 reserved_61c;                    /* TODO: identify field 0x61C */
    u32 flags_620;                       /* 0x620: flags checked for bit 0x8000 */
    u32 flags_624;                       /* 0x624: flags checked for bit 0x8000 */
    u32 reserved_628[15];                /* TODO: identify fields 0x628-0x663 */
    f32 slot_664;                        /* TODO: confirm directional input/axis float at 0x664 */
    u32 reserved_668;                    /* TODO: identify field 0x668 */
    u32 flags_66c;                       /* 0x66C: flags checked for bit 0x10 */
    u32 flags_670;                       /* 0x670: flags checked for bit 0x10 */
    u32 reserved_674[3];                 /* TODO: identify fields 0x674-0x67F */
    f32 slot_680;                        /* TODO: confirm axis speed at 0x680 */
    f32 slot_684;                        /* TODO: confirm paired axis speed at 0x684 */
    u32 reserved_688[7];                 /* TODO: identify fields 0x688-0x6A3 */
    f32 slot_6a4;                        /* TODO: confirm timer/cooldown at 0x6A4 */
    u32 reserved_6a8[9];                 /* TODO: identify fields 0x6A8-0x6CB */
    s32 slot_6cc;                        /* TODO: confirm height/state mode at 0x6CC */
    u32 reserved_6d0[2];                 /* TODO: identify fields 0x6D0-0x6D7 */
    f32 slot_6d8;                        /* TODO: confirm smoothed value at 0x6D8 */
    u32 reserved_6dc[49];                /* TODO: identify fields 0x6DC-0x79F */
    u32 flags_7a0;                       /* 0x7A0: flags checked for bit 0x1 */
    u32 reserved_7a4[20];                /* TODO: identify fields 0x7A4-0x7F3 */
    s32 slot_7f4;                        /* TODO: confirm gate/flag set to 1 at 0x7F4 */
    u32 reserved_7f8;                    /* TODO: identify field 0x7F8 */
    s32 slot_7fc;                        /* TODO: confirm action/anim code at 0x7FC */
} ActorSlotEntity;

STATIC_ASSERT(offsetof(ActorSlotEntity, slot_ee) == 0x0EEU, "ActorSlotEntity slot_ee mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, profile_570) == 0x570U,
              "ActorSlotEntity profile_570 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotEntity, state_id) == 0x610U, "ActorSlotEntity state_id mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, state_timer) == 0x618U,
              "ActorSlotEntity state_timer mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_620) == 0x620U, "ActorSlotEntity flags_620 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_624) == 0x624U, "ActorSlotEntity flags_624 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_664) == 0x664U, "ActorSlotEntity slot_664 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_66c) == 0x66CU, "ActorSlotEntity flags_66c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_670) == 0x670U, "ActorSlotEntity flags_670 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_680) == 0x680U, "ActorSlotEntity slot_680 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_684) == 0x684U, "ActorSlotEntity slot_684 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_6a4) == 0x6A4U, "ActorSlotEntity slot_6a4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_6cc) == 0x6CCU, "ActorSlotEntity slot_6cc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_6d8) == 0x6D8U, "ActorSlotEntity slot_6d8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_7a0) == 0x7A0U, "ActorSlotEntity flags_7a0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_7f4) == 0x7F4U, "ActorSlotEntity slot_7f4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_7fc) == 0x7FCU, "ActorSlotEntity slot_7fc mismatch");
#endif

#endif /* ACTOR_ENTITY_SLOTS_PART10_H */
