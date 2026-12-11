#ifndef ACTOR_ENTITY_SLOTS_PART01_H
#define ACTOR_ENTITY_SLOTS_PART01_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_SLOT_HALF_D                0.5
#define ACTOR_SLOT_THREE_QUARTERS_D      0.75
#define ACTOR_SLOT_DRAG_SPEED_SCALE_F    4.0f
#define ACTOR_SLOT_LEAN_STRAFE_WEIGHT_D  1.8
#define ACTOR_SLOT_INPUT_SCALE_F         80.0f
#define ACTOR_SLOT_LEAN_TURN_WEIGHT_D    0.2
#define ACTOR_SLOT_DEG_TO_RAD_D          0.01745329424738884
#define ACTOR_SLOT_DEG_TO_RAD_F          0.01745329424738884f
#define ACTOR_SLOT_LEAN_SMOOTH_F         0.04f
#define ACTOR_SLOT_IMPULSE_COOLDOWN_D    7.5

#define ACTOR_SLOT_LEAN_RESET_SMOOTH_F   0.25f
#define ACTOR_SLOT_EYE_SMOOTH_F          0.5f
#define ACTOR_SLOT_VIEW_DECAY_RAD_F      0.0872664749622345f
#define ACTOR_SLOT_BOB_FREQ_MAX_D        21.0
#define ACTOR_SLOT_BOB_FREQ_MAX_F        21.0f
#define ACTOR_SLOT_BOB_AMP_MAX_D         0.1
#define ACTOR_SLOT_BOB_AMP_MAX_F         0.10000000149011612f
#define ACTOR_SLOT_BOB_FREQ_DECAY_F      0.11666666716337204f
#define ACTOR_SLOT_BOB_AMP_DECAY_F       0.0005555555690079927f
#define ACTOR_SLOT_BOB_AMP_MIN_D         0.06
#define ACTOR_SLOT_EYE_HEIGHT_RATIO_D    0.9
#define ACTOR_SLOT_EYE_HEIGHT_DEFAULT_F  82.94400024414062f
#define ACTOR_SLOT_IDLE_BOB_Y_AMP_F      10.239999771118164f
#define ACTOR_SLOT_IDLE_BOB_XZ_AMP_D     8.191999816894532
#define ACTOR_SLOT_PI_F                  3.1415927410125732f
#define ACTOR_SLOT_HALF_PI_F             1.5707963705062866f
#define ACTOR_SLOT_PEEK_HALF_PI_F        1.5707964897155762f

#define ACTOR_SLOT_SPEED_NORM_INV_D      0.03255208406092911
#define ACTOR_SLOT_UNIT_F                1.0f
#define ACTOR_SLOT_FULL_CIRCLE_DEG_F     360.0f
#define ACTOR_SLOT_WALK_PHASE_SCALE_F    0.0014544412260875106f
#define ACTOR_SLOT_WALK_BOB_Y_AMP_D      15.359999656677246
#define ACTOR_SLOT_WALK_BOB_XZ_AMP_D     7.679999828338623
#define ACTOR_SLOT_WALK_ROLL_SCALE_F     0.09765625f

#define ACTOR_SLOT_FLY_YAW_STEP_D        0.00436332356184721
#define ACTOR_SLOT_FLY_PITCH_STEP_D      0.002181661780923605
#define ACTOR_SLOT_FLY_LOOK_SMOOTH_F     0.8999999761581421f
#define ACTOR_SLOT_FLY_ACCEL_F           8.533332824707031f
#define ACTOR_SLOT_FLY_MAX_SPEED_F       102.39999389648438f
#define ACTOR_SLOT_FLY_DECEL_F           17.066665649414062f
#define ACTOR_SLOT_FLY_VERT_ACCEL_F      5.973333358764648f
#define ACTOR_SLOT_FLY_VERT_DECEL_F      11.946666717529297f
#define ACTOR_SLOT_FLY_VERT_MAX_F        71.68f

#define ACTOR_SLOT_PEEK_DEADZONE_F       0.10000000149011612f
#define ACTOR_SLOT_PEEK_OFFSET_F         204.79998779296875f
#define ACTOR_SLOT_PEEK_SMOOTH_F         0.05000000074505806f
#define ACTOR_SLOT_JUMP_COOLDOWN_MAX_D   11.25
#define ACTOR_SLOT_FOOTSTEP_MIN_SPEED_D  5.119999885559082
#define ACTOR_SLOT_FOOTSTEP_PERIOD_D     6.0
#define ACTOR_SLOT_JUMP_VEL_BASE_F       389.1199951171875f
#define ACTOR_SLOT_JUMP_HORIZ_SPEED_F    30.719999313354492f

#define ACTOR_SLOT_INPUT_BOOST_BACK      0x0004U
#define ACTOR_SLOT_INPUT_BOOST_FWD       0x0008U
#define ACTOR_SLOT_INPUT_JUMP_ASCEND     0x0010U
#define ACTOR_SLOT_INPUT_DESCEND_MASK    0x2020U
#define ACTOR_SLOT_INPUT_ALT_STRAFE_POS  0x0001U
#define ACTOR_SLOT_INPUT_ALT_STRAFE_NEG  0x0002U

#define ACTOR_SLOT_FLAG_7A0_NO_JUMP      0x0001U
#define ACTOR_SLOT_FLAG_7A0_LOCK_FWD     0x0002U
#define ACTOR_SLOT_POSE_FLAG_WATER_STEP  0x0400U
#define ACTOR_SLOT_POSE_FLAG_LOCK_JUMP   0x6000U
#define ACTOR_SLOT_DESC_FLAG_CAN_JUMP    0x0002U

#define ACTOR_SLOT_STANCE_STAND          0
#define ACTOR_SLOT_STANCE_CROUCH         1
#define ACTOR_SLOT_STANCE_PRONE          2

#define ACTOR_SLOT_STATE_IDLE            2
#define ACTOR_SLOT_STATE_MOVE            3
#define ACTOR_SLOT_STATE_JUMP            4

#define ACTOR_SLOT_ANIM_IDLE_STAND       0x0001
#define ACTOR_SLOT_ANIM_CROUCH_PEEK_POS  0x003C
#define ACTOR_SLOT_ANIM_IDLE_PRONE       0x0046
#define ACTOR_SLOT_ANIM_CROUCH_PEEK_NEG  0x01F4
#define ACTOR_SLOT_ANIM_IDLE_CROUCH      0x01FE
#define ACTOR_SLOT_ANIM_MOVE_FWD         0x07DA
#define ACTOR_SLOT_ANIM_MOVE_BACK        0x07DF
#define ACTOR_SLOT_ANIM_STRAFE_NEG       0x0802
#define ACTOR_SLOT_ANIM_STRAFE_POS       0x080C
#define ACTOR_SLOT_ANIM_CROUCH_FWD       0x0A32
#define ACTOR_SLOT_ANIM_CROUCH_BACK      0x0A37
#define ACTOR_SLOT_ANIM_PRONE_FWD        0x0AFA
#define ACTOR_SLOT_ANIM_PRONE_BACK       0x0AFF
#define ACTOR_SLOT_ANIM_HOLD_1130        0x1130
#define ACTOR_SLOT_ANIM_HOLD_1135        0x1135
#define ACTOR_SLOT_ANIM_HOLD_113F        0x113F

#define ACTOR_SLOT_HUD_EVT_JUMP          0
#define ACTOR_SLOT_HUD_EVT_STEP_DEFAULT  0x0160
#define ACTOR_SLOT_HUD_EVT_STEP_ALT      0x0166

/* Frame delta timing block overlaid at kCameraTable_0008. */
typedef struct ActorSlotFrameTiming {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    f32 delta_time;  /* 0x04: current frame delta time */
} ActorSlotFrameTiming;

STATIC_ASSERT(offsetof(ActorSlotFrameTiming, delta_time) == 0x04U, "ActorSlotFrameTiming delta_time mismatch");

/* Collision profile record referenced by kWorldTable_0022 entries. */
typedef struct ActorSlotCollisionProfile {
    u32 reserved_00[2]; /* TODO: identify words at 0x00-0x07 */
    f32 drag_scale_08;  /* 0x08: vertical drag scale applied when descending */
} ActorSlotCollisionProfile;

STATIC_ASSERT(offsetof(ActorSlotCollisionProfile, drag_scale_08) == 0x08U, "ActorSlotCollisionProfile drag_scale_08 mismatch");

/* Stride-0x18 collision table entry overlaid at kWorldTable_0022. */
typedef struct ActorSlotCollisionEntry {
    const ActorSlotCollisionProfile *profile;
    u8 reserved_tail[0x18U - sizeof(const ActorSlotCollisionProfile *)];
} ActorSlotCollisionEntry;

STATIC_ASSERT(sizeof(ActorSlotCollisionEntry) == 0x18U, "ActorSlotCollisionEntry size mismatch");

/* 3D swim/impulse movement parameter block passed to ActorSlot_Update_0001. */
typedef struct ActorSlotSwimParams {
    f32 accel_00;        /* 0x00: forward/strafe acceleration scale */
    f32 max_speed_04;    /* 0x04: max speed and step scale */
    f32 decel_08;        /* 0x08: idle/overspeed deceleration rate */
    f32 boost_speed_0c;  /* 0x0C: directional impulse burst speed */
    f32 boost_decel_10;  /* 0x10: impulse burst deceleration rate */
    f32 vert_accel_14;   /* 0x14: held ascent acceleration */
    f32 vert_max_18;     /* 0x18: held ascent vertical velocity cap */
    f32 vert_impulse_1c; /* 0x1C: instant vertical impulse on press */
    u16 reserved_20;     /* TODO: identify halfword at 0x20 */
    s16 hud_event_22;    /* 0x22: HUD/audio event ID triggered on impulse */
} ActorSlotSwimParams;

STATIC_ASSERT(offsetof(ActorSlotSwimParams, max_speed_04) == 0x04U, "ActorSlotSwimParams max_speed_04 mismatch");
STATIC_ASSERT(offsetof(ActorSlotSwimParams, decel_08) == 0x08U, "ActorSlotSwimParams decel_08 mismatch");
STATIC_ASSERT(offsetof(ActorSlotSwimParams, boost_speed_0c) == 0x0CU, "ActorSlotSwimParams boost_speed_0c mismatch");
STATIC_ASSERT(offsetof(ActorSlotSwimParams, boost_decel_10) == 0x10U, "ActorSlotSwimParams boost_decel_10 mismatch");
STATIC_ASSERT(offsetof(ActorSlotSwimParams, vert_accel_14) == 0x14U, "ActorSlotSwimParams vert_accel_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotSwimParams, vert_max_18) == 0x18U, "ActorSlotSwimParams vert_max_18 mismatch");
STATIC_ASSERT(offsetof(ActorSlotSwimParams, vert_impulse_1c) == 0x1CU, "ActorSlotSwimParams vert_impulse_1c mismatch");
STATIC_ASSERT(offsetof(ActorSlotSwimParams, hud_event_22) == 0x22U, "ActorSlotSwimParams hud_event_22 mismatch");

/* Shared actor/pose static descriptor referenced via offset 0x14. */
typedef struct ActorSlotBaseDesc {
    u8 reserved_00[0x14U]; /* TODO: identify descriptor fields 0x00-0x13 */
    u32 flags_14;          /* 0x14: capability bitmask (bit 0x02 enables jumping) */
    u8 reserved_18[0x08U]; /* TODO: identify descriptor fields 0x18-0x1F */
    f32 jump_scale_20;     /* 0x20: jump launch vertical velocity multiplier */
    u8 reserved_24[0x0CU]; /* TODO: identify descriptor fields 0x24-0x2F */
    f32 eye_height_30;     /* 0x30: standing eye height scaled by 0.9 */
} ActorSlotBaseDesc;

STATIC_ASSERT(offsetof(ActorSlotBaseDesc, flags_14) == 0x14U, "ActorSlotBaseDesc flags_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotBaseDesc, jump_scale_20) == 0x20U, "ActorSlotBaseDesc jump_scale_20 mismatch");
STATIC_ASSERT(offsetof(ActorSlotBaseDesc, eye_height_30) == 0x30U, "ActorSlotBaseDesc eye_height_30 mismatch");

/* Raw controller input structure referenced by ActorSlotEntity::controller_658. */
typedef struct ActorSlotController {
    u8 reserved_00[0xC2U]; /* TODO: identify controller buffer fields 0x00-0xC1 */
    s8 stick_x_c2;         /* 0xC2: signed analog stick X axis */
    s8 stick_y_c3;         /* 0xC3: signed analog stick Y axis */
} ActorSlotController;

STATIC_ASSERT(offsetof(ActorSlotController, stick_x_c2) == 0xC2U, "ActorSlotController stick_x_c2 mismatch");
STATIC_ASSERT(offsetof(ActorSlotController, stick_y_c3) == 0xC3U, "ActorSlotController stick_y_c3 mismatch");

/* Pose/physics body passed as the second parameter to ActorSlot_Update_0001..0007. */
typedef struct ActorSlotPose {
    u32 reserved_00;                  /* TODO: identify header word at 0x00 */
    Vec3f pos;                        /* 0x04: world position */
    s32 sector_10;                    /* 0x10: current sector handle/ID */
    const ActorSlotBaseDesc *desc_14; /* 0x14: static pose descriptor */
    Vec3f vel_18;                     /* 0x18: linear velocity (vel_18.y at 0x1C) */
    u8 reserved_24[0x38U];            /* TODO: identify fields 0x24-0x5B */
    f32 yaw_5c;                       /* 0x5C: facing yaw angle in radians */
    u8 reserved_60[0xF0U];            /* TODO: identify fields 0x60-0x14F */
    u32 flags_150;                    /* 0x150: contact/water/state flags */
} ActorSlotPose;

STATIC_ASSERT(offsetof(ActorSlotPose, pos) == 0x04U, "ActorSlotPose pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, sector_10) == 0x10U, "ActorSlotPose sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotPose, desc_14) == 0x14U, "ActorSlotPose desc_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, vel_18) == 0x18U, "ActorSlotPose vel_18 mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, yaw_5c) == 0x5CU, "ActorSlotPose yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, flags_150) == 0x150U, "ActorSlotPose flags_150 mismatch");
#endif

/* Primary player/actor controller structure passed as the first parameter to ActorSlot_Update_0001..0007. */
typedef struct ActorSlotEntity {
    u8 reserved_00[0x14U];                     /* TODO: identify fields 0x000-0x013 */
    const ActorSlotBaseDesc *desc_14;          /* 0x014: static actor descriptor */
    u8 reserved_18[0x44U];                     /* TODO: identify fields 0x018-0x05B */
    f32 yaw_5c;                                /* 0x05C: actor facing yaw angle in radians */
    u8 reserved_60[0x8EU];                     /* TODO: identify fields 0x060-0x0ED */
    s8 anim_done_ee;                           /* 0x0EE: non-zero when held transition anim has finished */
    u8 reserved_ef[0x521U];                    /* TODO: identify fields 0x0EF-0x60F */
    s16 state_id_610;                          /* 0x610: state index into kWorldTable_0022 */
    u8 reserved_612[0x06U];                    /* TODO: identify fields 0x612-0x617 */
    f32 state_time_618;                        /* 0x618: elapsed time/phase counter for head bob */
    u8 reserved_61c[0x10U];                    /* TODO: identify fields 0x61C-0x62B */
    f32 frame_scale_62c;                       /* 0x62C: frame velocity integration scale */
    u8 reserved_630[0x28U];                    /* TODO: identify fields 0x630-0x657 */
    const ActorSlotController *controller_658; /* 0x658: controller input state pointer */
    f32 input_turn_65c;                        /* 0x65C: turn input axis */
    f32 reserved_660;                          /* TODO: confirm pitch axis at 0x660 */
    f32 input_strafe_664;                      /* 0x664: strafe input axis */
    f32 input_fwd_668;                         /* 0x668: forward input axis */
    u32 input_held_66c;                        /* 0x66C: held action button bitmask */
    u32 input_pressed_670;                     /* 0x670: newly pressed action button bitmask */
    u32 reserved_674;                          /* TODO: identify field at 0x674 */
    u32 input_alt_678;                         /* 0x678: secondary strafe-impulse input bitmask */
    u32 reserved_67c;                          /* TODO: identify field at 0x67C */
    f32 move_speed_fwd_680;                    /* 0x680: forward movement speed */
    f32 move_speed_strafe_684;                 /* 0x684: strafe movement speed */
    f32 horiz_speed_688;                       /* 0x688: horizontal speed checked for footsteps */
    f32 reserved_68c;                          /* TODO: identify field at 0x68C */
    s32 footstep_enabled_690;                  /* 0x690: non-zero when footstep sound stepping is active */
    f32 boost_fwd_694;                         /* 0x694: forward impulse burst speed */
    f32 boost_strafe_698;                      /* 0x698: strafe impulse burst speed */
    f32 impulse_cooldown_69c;                  /* 0x69C: cooldown timer between impulse bursts */
    u32 reserved_6a0;                          /* TODO: identify field at 0x6A0 */
    f32 jump_cooldown_6a4;                     /* 0x6A4: cooldown threshold preventing jump when > 11.25 */
    Vec3f saved_pos_6a8;                       /* 0x6A8: accumulated target world position */
    u8 reserved_6b4[0x18U];                    /* TODO: identify fields 0x6B4-0x6CB */
    s32 stance_mode_6cc;                       /* 0x6CC: stance selector (0 = stand, 1 = crouch, 2 = prone) */
    f32 pitch_angle_6d0;                       /* 0x6D0: smoothed view pitch angle */
    f32 tilt_angle_6d4;                        /* 0x6D4: smoothed view tilt offset */
    f32 lean_angle_6d8;                        /* 0x6D8: smoothed strafe/turn roll lean angle */
    f32 view_rot_6dc;                          /* 0x6DC: view offset rotation X */
    f32 view_rot_6e0;                          /* 0x6E0: view offset rotation Y */
    f32 view_rot_6e4;                          /* 0x6E4: view offset rotation Z / bob roll */
    f32 eye_offset_x_6e8;                      /* 0x6E8: camera eye X offset */
    f32 eye_offset_y_6ec;                      /* 0x6EC: camera eye Y offset */
    f32 eye_offset_z_6f0;                      /* 0x6F0: camera eye Z offset */
    u8 reserved_6f4[0x10U];                    /* TODO: identify fields 0x6F4-0x703 */
    f32 bob_amp_704;                           /* 0x704: idle breathing/bob amplitude */
    f32 bob_freq_708;                          /* 0x708: idle breathing/bob frequency */
    u8 reserved_70c[0x24U];                    /* TODO: identify fields 0x70C-0x72F */
    f32 bob_rate_730;                          /* 0x730: walk bob cycle rate multiplier */
    u8 reserved_734[0x6CU];                    /* TODO: identify fields 0x734-0x79F */
    u32 flags_7a0;                             /* 0x7A0: movement lock flags (0x01 no-jump, 0x02 lock-fwd) */
    u8 reserved_7a4[0x58U];                    /* TODO: identify fields 0x7A4-0x7FB */
    s32 anim_id_7fc;                           /* 0x7FC: requested animation ID */
    u8 reserved_800[0x48CU];                   /* TODO: identify fields 0x800-0xC8B */
    f32 footstep_timer_c8c;                    /* 0xC8C: footstep interval accumulator */
} ActorSlotEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotEntity, desc_14) == 0x014U, "ActorSlotEntity desc_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, yaw_5c) == 0x05CU, "ActorSlotEntity yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, anim_done_ee) == 0x0EEU, "ActorSlotEntity anim_done_ee mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, state_id_610) == 0x610U, "ActorSlotEntity state_id_610 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, state_time_618) == 0x618U, "ActorSlotEntity state_time_618 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, frame_scale_62c) == 0x62CU, "ActorSlotEntity frame_scale_62c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, controller_658) == 0x658U, "ActorSlotEntity controller_658 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, input_turn_65c) == 0x65CU, "ActorSlotEntity input_turn_65c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, input_strafe_664) == 0x664U, "ActorSlotEntity input_strafe_664 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, input_fwd_668) == 0x668U, "ActorSlotEntity input_fwd_668 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, input_held_66c) == 0x66CU, "ActorSlotEntity input_held_66c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, input_pressed_670) == 0x670U, "ActorSlotEntity input_pressed_670 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, input_alt_678) == 0x678U, "ActorSlotEntity input_alt_678 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, move_speed_fwd_680) == 0x680U, "ActorSlotEntity move_speed_fwd_680 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, move_speed_strafe_684) == 0x684U, "ActorSlotEntity move_speed_strafe_684 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, horiz_speed_688) == 0x688U, "ActorSlotEntity horiz_speed_688 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, footstep_enabled_690) == 0x690U, "ActorSlotEntity footstep_enabled_690 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, boost_fwd_694) == 0x694U, "ActorSlotEntity boost_fwd_694 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, boost_strafe_698) == 0x698U, "ActorSlotEntity boost_strafe_698 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, impulse_cooldown_69c) == 0x69CU, "ActorSlotEntity impulse_cooldown_69c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, jump_cooldown_6a4) == 0x6A4U, "ActorSlotEntity jump_cooldown_6a4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, saved_pos_6a8) == 0x6A8U, "ActorSlotEntity saved_pos_6a8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, stance_mode_6cc) == 0x6CCU, "ActorSlotEntity stance_mode_6cc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, pitch_angle_6d0) == 0x6D0U, "ActorSlotEntity pitch_angle_6d0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, tilt_angle_6d4) == 0x6D4U, "ActorSlotEntity tilt_angle_6d4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, lean_angle_6d8) == 0x6D8U, "ActorSlotEntity lean_angle_6d8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, view_rot_6dc) == 0x6DCU, "ActorSlotEntity view_rot_6dc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, view_rot_6e0) == 0x6E0U, "ActorSlotEntity view_rot_6e0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, view_rot_6e4) == 0x6E4U, "ActorSlotEntity view_rot_6e4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, eye_offset_x_6e8) == 0x6E8U, "ActorSlotEntity eye_offset_x_6e8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, eye_offset_y_6ec) == 0x6ECU, "ActorSlotEntity eye_offset_y_6ec mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, eye_offset_z_6f0) == 0x6F0U, "ActorSlotEntity eye_offset_z_6f0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, bob_amp_704) == 0x704U, "ActorSlotEntity bob_amp_704 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, bob_freq_708) == 0x708U, "ActorSlotEntity bob_freq_708 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, bob_rate_730) == 0x730U, "ActorSlotEntity bob_rate_730 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_7a0) == 0x7A0U, "ActorSlotEntity flags_7a0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, anim_id_7fc) == 0x7FCU, "ActorSlotEntity anim_id_7fc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, footstep_timer_c8c) == 0xC8CU, "ActorSlotEntity footstep_timer_c8c mismatch");
#endif

#endif /* ACTOR_ENTITY_SLOTS_PART01_H */
