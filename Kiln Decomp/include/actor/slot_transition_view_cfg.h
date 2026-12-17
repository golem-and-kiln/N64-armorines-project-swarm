#ifndef ACTOR_SLOT_TRANSITION_VIEW_CFG_H
#define ACTOR_SLOT_TRANSITION_VIEW_CFG_H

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
    s32 init_idx_00;      /* 0x00: config index initialized to -1 */
    s32 init_idx_04;      /* 0x04: config index initialized to -1 */
    s32 init_word_08;     /* 0x08: config word cleared to 0 */
    u32 pad_0c[33];  /* 0x0C: unreferenced padding */
    f32 view_scale_90;    /* 0x90: view scale initialized to 0.25f */
    f32 view_scale_94;    /* 0x94: view scale initialized to 0.1875f */
    f32 view_scale_98;    /* 0x98: view scale initialized to 0.25f */
    s32 init_word_9c;     /* 0x9C: config word cleared to 0 */
    f32 view_angle_a0;    /* 0xA0: view angle initialized to pi/2 */
    s32 init_word_a4;     /* 0xA4: config word cleared to 0 */
    s32 init_word_a8;     /* 0xA8: config word cleared to 0 */
    f32 bound_pos_ac;     /* 0xAC: upper view bound initialized to 437.5f */
    f32 bound_neg_b0;     /* 0xB0: lower view bound initialized to -675.0f */
    s32 init_word_b4;     /* 0xB4: config word cleared to 0 */
    s32 init_word_b8;     /* 0xB8: config word cleared to 0 */
} ActorSlotViewConfig;

STATIC_ASSERT(offsetof(ActorSlotViewConfig, init_word_08) == 0x08U, "ActorSlotViewConfig init_word_08 mismatch");
STATIC_ASSERT(offsetof(ActorSlotViewConfig, view_scale_90) == 0x90U, "ActorSlotViewConfig view_scale_90 mismatch");
STATIC_ASSERT(offsetof(ActorSlotViewConfig, init_word_9c) == 0x9CU, "ActorSlotViewConfig init_word_9c mismatch");
STATIC_ASSERT(offsetof(ActorSlotViewConfig, view_angle_a0) == 0xA0U, "ActorSlotViewConfig view_angle_a0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotViewConfig, bound_pos_ac) == 0xACU, "ActorSlotViewConfig bound_pos_ac mismatch");
STATIC_ASSERT(offsetof(ActorSlotViewConfig, init_word_b8) == 0xB8U, "ActorSlotViewConfig init_word_b8 mismatch");

/* Actor profile descriptor referenced at offset 0x570. */
typedef struct ActorSlotProfile {
    u8 pad_00[0x40U]; /* 0x00: unreferenced padding */
    u8 alt_model_flag_40;  /* 0x40: non-zero bypasses freeze gate in ActorSlot_Update_0126 */
} ActorSlotProfile;

STATIC_ASSERT(offsetof(ActorSlotProfile, alt_model_flag_40) == 0x40U,
              "ActorSlotProfile alt_model_flag_40 mismatch");

/* Pose descriptor referenced by ActorSlotPose::desc. */
typedef struct ActorSlotPoseDesc {
    u32 pad_00[5]; /* 0x00: unreferenced padding */
    u32 flags_14;       /* 0x14: capability flags checked for bits 0x1 and 0x2 */
    u32 pad_18[2]; /* 0x18: unreferenced padding */
    f32 scale_20;       /* 0x20: vertical velocity scale multiplier */
} ActorSlotPoseDesc;

STATIC_ASSERT(offsetof(ActorSlotPoseDesc, flags_14) == 0x14U, "ActorSlotPoseDesc flags_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotPoseDesc, scale_20) == 0x20U, "ActorSlotPoseDesc scale_20 mismatch");

/* Pose/physics actor state passed as the secondary argument to ActorSlot callbacks. */
typedef struct ActorSlotPose {
    u32 pad_00;              /* 0x00: unreferenced padding */
    Vec3f pos;                    /* 0x04: world position */
    void *resource_ptr;           /* 0x10: SwarmAnimHandle resource pointer */
    const ActorSlotPoseDesc *desc;/* 0x14: pose descriptor */
    Vec3f vel;                    /* 0x18: velocity vector (cleared in ActorSlot_Step_0127) */
    u32 pad_24[75];          /* 0x24: unreferenced padding */
    u32 flags_150;                /* 0x150: pose flags (0x80, 0x800, 0x1000, 0x6000) */
} ActorSlotPose;

STATIC_ASSERT(offsetof(ActorSlotPose, pos) == 0x04U, "ActorSlotPose pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotPose, resource_ptr) == 0x10U, "ActorSlotPose resource_ptr mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, desc) == 0x14U, "ActorSlotPose desc mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, vel) == 0x18U, "ActorSlotPose vel mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, flags_150) == 0x150U, "ActorSlotPose flags_150 mismatch");
#endif

/* Primary actor slot controller state accessed by slot_transition_view_cfg. */
typedef struct ActorSlotEntity {
    u8 pad_00[0xEEU];               /* 0x00: unreferenced padding */
    s8 action_lock_ee;                   /* 0x0EE: byte flag bypassing freeze gate in ActorSlot_Update_0126 */
    u8 pad_ef[0x481U];              /* 0xEF: unreferenced padding */
    const ActorSlotProfile *profile_570; /* 0x570: character profile descriptor */
    u32 pad_574[39];                /* 0x574: unreferenced padding */
    s16 state_id;                        /* 0x610: current actor state ID */
    u16 pad_612[3];                 /* 0x612: unreferenced padding */
    f32 state_timer;                     /* 0x618: elapsed state timer */
    u32 pad_61c;                    /* 0x61C: unreferenced padding */
    u32 flags_620;                       /* 0x620: flags checked for bit 0x8000 */
    u32 flags_624;                       /* 0x624: flags checked for bit 0x8000 */
    u32 pad_628[15];                /* 0x628: unreferenced padding */
    f32 strafe_input_664;                /* 0x664: lateral strafe input axis */
    u32 pad_668;                    /* 0x668: unreferenced padding */
    u32 flags_66c;                       /* 0x66C: flags checked for bit 0x10 */
    u32 flags_670;                       /* 0x670: flags checked for bit 0x10 */
    u32 pad_674[3];                 /* 0x674: unreferenced padding */
    f32 move_speed_x_680;                /* 0x680: forward locomotion speed */
    f32 move_speed_z_684;                /* 0x684: lateral strafe speed */
    u32 pad_688[7];                 /* 0x688: unreferenced padding */
    f32 jump_timer_6a4;                  /* 0x6A4: jump cooldown timer checked against 11.25 */
    u32 pad_6a8[9];                 /* 0x6A8: unreferenced padding */
    s32 stance_mode_6cc;                 /* 0x6CC: stance mode (non-zero blocks jump transition) */
    u32 pad_6d0[2];                 /* 0x6D0: unreferenced padding */
    f32 lean_angle_6d8;                  /* 0x6D8: smoothed roll/lean angle decayed toward 0 */
    u32 pad_6dc[49];                /* 0x6DC: unreferenced padding */
    u32 flags_7a0;                       /* 0x7A0: flags checked for bit 0x1 */
    u32 pad_7a4[20];                /* 0x7A4: unreferenced padding */
    s32 transition_gate_7f4;             /* 0x7F4: gate flag set to 1 in ActorSlot_Stub_0125 */
    u32 pad_7f8;                    /* 0x7F8: unreferenced padding */
    s32 action_code_7fc;                 /* 0x7FC: animation/action code set to 0x07F8 near ground */
} ActorSlotEntity;

STATIC_ASSERT(offsetof(ActorSlotEntity, action_lock_ee) == 0x0EEU, "ActorSlotEntity action_lock_ee mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, profile_570) == 0x570U,
              "ActorSlotEntity profile_570 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotEntity, state_id) == 0x610U, "ActorSlotEntity state_id mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, state_timer) == 0x618U,
              "ActorSlotEntity state_timer mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_620) == 0x620U, "ActorSlotEntity flags_620 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_624) == 0x624U, "ActorSlotEntity flags_624 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, strafe_input_664) == 0x664U, "ActorSlotEntity strafe_input_664 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_66c) == 0x66CU, "ActorSlotEntity flags_66c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_670) == 0x670U, "ActorSlotEntity flags_670 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, move_speed_x_680) == 0x680U, "ActorSlotEntity move_speed_x_680 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, move_speed_z_684) == 0x684U, "ActorSlotEntity move_speed_z_684 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, jump_timer_6a4) == 0x6A4U, "ActorSlotEntity jump_timer_6a4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, stance_mode_6cc) == 0x6CCU, "ActorSlotEntity stance_mode_6cc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, lean_angle_6d8) == 0x6D8U, "ActorSlotEntity lean_angle_6d8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_7a0) == 0x7A0U, "ActorSlotEntity flags_7a0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, transition_gate_7f4) == 0x7F4U, "ActorSlotEntity transition_gate_7f4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, action_code_7fc) == 0x7FCU, "ActorSlotEntity action_code_7fc mismatch");
#endif

#endif /* ACTOR_SLOT_TRANSITION_VIEW_CFG_H */
