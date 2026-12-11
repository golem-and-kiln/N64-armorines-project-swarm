#ifndef ACTOR_ENTITY_SLOTS_PART02_H
#define ACTOR_ENTITY_SLOTS_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

/* Shared angle, math, and timing constants */
#define ACTOR_SLOT_RAD_TO_DEG_F          57.2957763671875f
#define ACTOR_SLOT_DEG_TO_RAD_F          0.01745329424738884f
#define ACTOR_SLOT_DEG_TO_RAD_D          0.01745329424738884
#define ACTOR_SLOT_HALF_PI_F             1.5707963705062866f
#define ACTOR_SLOT_PI_F                  3.1415927410125732f
#define ACTOR_SLOT_TWO_PI_F              6.2831854820251465f

/* Swim/water update thresholds and smoothing parameters (ActorSlot_Update_0008 / 0009) */
#define ACTOR_SLOT_SMOOTH_QUARTER_F      0.25f
#define ACTOR_SLOT_SMOOTH_HALF_F         0.5f
#define ACTOR_SLOT_SMOOTH_HIGH_F         0.8999999761581421f
#define ACTOR_SLOT_SMOOTH_LOW_F          0.10000000149011612f
#define ACTOR_SLOT_DIVE_PITCH_DEG_D      (-40.0)
#define ACTOR_SLOT_DIVE_HEIGHT_OFFSET_F  51.19999694824219f
#define ACTOR_SLOT_SURFACE_HEIGHT_SCALE  0.6
#define ACTOR_SLOT_BOB_FREQ_X_F          0.06981317698955536f
#define ACTOR_SLOT_BOB_FREQ_Y_F          0.0872664749622345f
#define ACTOR_SLOT_BOB_FREQ_Z_F          0.10471976548433304f
#define ACTOR_SLOT_BOB_AMP_SURFACE_D     0.0436332356184721
#define ACTOR_SLOT_JUMP_TIMER_MAX_D      11.25
#define ACTOR_SLOT_SWIM_SPEED_THRESH_D   1.0239999771118165
#define ACTOR_SLOT_SFX_SPEED_THRESH_D    5.119999885559082
#define ACTOR_SLOT_SFX_TIMER_LIMIT_D     11.25
#define ACTOR_SLOT_SUBMERGE_EXIT_PHASE_F 2.0f
#define ACTOR_SLOT_CAMERA_ALERT_TIME_F   52.5f
#define ACTOR_SLOT_SUBMERGE_SFX_LIMIT_F  45.0f
#define ACTOR_SLOT_SUBMERGE_SFX_RAND_F   15.0f

/* Climb/wall movement constants (ActorSlot_Update_0010) */
#define ACTOR_SLOT_CLIMB_YAW_SCALE_D     3.490658849477768
#define ACTOR_SLOT_CLIMB_INPUT_SCALE_D   80.0
#define ACTOR_SLOT_CLIMB_PITCH_POS_D     0.1875
#define ACTOR_SLOT_CLIMB_PITCH_NEG_D     2.25
#define ACTOR_SLOT_CLIMB_TURN_NEG_D      1.625
#define ACTOR_SLOT_CLIMB_TURN_POS_D      130.0
#define ACTOR_SLOT_CLIMB_PITCH_BASE_F    90.0f
#define ACTOR_SLOT_CLIMB_UPPER_DIST_F    184.3199920654297f
#define ACTOR_SLOT_CLIMB_UPPER_INV_F     0.005425347480922937f
#define ACTOR_SLOT_CLIMB_LOWER_DIST_F    81.91999816894531f
#define ACTOR_SLOT_CLIMB_LOWER_INV_F     0.01220703125f
#define ACTOR_SLOT_CLIMB_PITCH_MIN_F     (-90.0f)
#define ACTOR_SLOT_CLIMB_LEAP_SPEED_D    383.9999914169311
#define ACTOR_SLOT_CLIMB_SPEED_SCALE_D   2.047999954223633
#define ACTOR_SLOT_CLIMB_ACCEL_SCALE_D   14.335999679565427
#define ACTOR_SLOT_CLIMB_DECEL_STEP_F    4.095999717712402f
#define ACTOR_SLOT_CLIMB_PHASE_WRAP_D    11.25
#define ACTOR_SLOT_CLIMB_PHASE_DAMP_D    0.1
#define ACTOR_SLOT_CLIMB_DESCEND_SCALE_D 0.5

/* Path-arc interpolation constants (ActorSlot_Update_0012) */
#define ACTOR_SLOT_YAW_BLEND_D           0.2
#define ACTOR_SLOT_ARC_HEIGHT_SCALE_F    4.0f
#define ACTOR_SLOT_ARC_DURATION_MULT     15

/* Mount movement constants (ActorSlot_Update_0013) */
#define ACTOR_SLOT_MOUNT_WAVE_FREQ_F     0.27925270795822144f
#define ACTOR_SLOT_MOUNT_WAVE_AMP_D      0.00999999910593033
#define ACTOR_SLOT_MOUNT_WAVE_BASE_D     0.06
#define ACTOR_SLOT_MOUNT_TURN_SCALE_D    80.0
#define ACTOR_SLOT_MOUNT_LEAN_SCALE_D    8.0
#define ACTOR_SLOT_MOUNT_BOOST_ANGLE_F   90.0f
#define ACTOR_SLOT_MOUNT_BOOST_BASE_F    34.55999755859375f
#define ACTOR_SLOT_MOUNT_STEP_DAMP_D     0.5
#define ACTOR_SLOT_MOUNT_SHAKE_SCALE_D   2.5
#define ACTOR_SLOT_MOUNT_SHAKE_MAX_F     50.0f
#define ACTOR_SLOT_MOUNT_SPEED_THRESH_F  10.239999771118164f
#define ACTOR_SLOT_MOUNT_RUN_ANGLE_F     15.0f

/* Actor state IDs, mode tags, flags, and command codes */
#define ACTOR_SLOT_MODE_SWIM_IDLE        8
#define ACTOR_SLOT_MODE_SWIM_MOVE        9
#define ACTOR_SLOT_MODE_DIVE_IDLE        0x0A
#define ACTOR_SLOT_MODE_DIVE_MOVE        0x0B

#define ACTOR_SLOT_STATE_GROUND          2
#define ACTOR_SLOT_STATE_FALL            3
#define ACTOR_SLOT_STATE_JUMP            4
#define ACTOR_SLOT_STATE_SURFACE         9
#define ACTOR_SLOT_STATE_SUBMERGE        0x0B

#define ACTOR_SLOT_ACTION_LOCKED         0x1144
#define ACTOR_SLOT_ACTION_SWIM_FWD       0x08A2
#define ACTOR_SLOT_ACTION_SWIM_BACK      0x08A7
#define ACTOR_SLOT_ACTION_SWIM_IDLE      0x0014
#define ACTOR_SLOT_ACTION_CLIMB_UP       0x0A46
#define ACTOR_SLOT_ACTION_CLIMB_IDLE     0x0A3C

#define ACTOR_SLOT_POSE_FLAG_SUBMERGED   0x00000080U
#define ACTOR_SLOT_POSE_FLAG_IN_WATER    0x00000200U
#define ACTOR_SLOT_POSE_FLAG_CLIMBING    0x00001000U
#define ACTOR_SLOT_POSE_FLAG_NO_JUMP     0x00006000U
#define ACTOR_SLOT_POSE_FLAG_GROUNDED    0x000C0000U
#define ACTOR_SLOT_DESC_FLAG_CAN_JUMP    0x00000002U
#define ACTOR_SLOT_FLAG_7A0_LOCK_JUMP    0x00000001U
#define ACTOR_SLOT_FLAG_624_MOUNTED      0x00008000U
#define ACTOR_SLOT_BTN_JUMP              0x00000010U
#define ACTOR_SLOT_BTN_MOUNT_BOOST       0x00000008U
#define ACTOR_SLOT_SECTOR_BLOCK_ALL      0x01000000U
#define ACTOR_SLOT_SECTOR_RESTRICT_CMD   0x00080000U
#define ACTOR_SLOT_CMD_SPECIAL_0C        0x0C
#define ACTOR_SLOT_CMD_SAVE_STATE_0D     0x0D
#define ACTOR_SLOT_CMD_SPECIAL_0E        0x0E
#define ACTOR_SLOT_DESC_FILTER_SCALE     0x0C45
#define ACTOR_SLOT_MOUNT_EVT_BOOST       0x2FU
#define ACTOR_SLOT_MOUNT_SUBTYPE_BOOST   0x2F

/* Static pose descriptor referenced by ActorSlotPose::desc_14. */
typedef struct ActorSlotPoseDesc {
    u8 reserved_00[0x14U]; /* TODO: identify descriptor fields 0x00-0x13 */
    u32 flags_14;          /* 0x14: bit 0x02 enables state-4 jump transition */
} ActorSlotPoseDesc;

STATIC_ASSERT(offsetof(ActorSlotPoseDesc, flags_14) == 0x14U,
              "ActorSlotPoseDesc flags_14 mismatch");

/* Pose/physics state passed as the second parameter to entity slot update routines. */
typedef struct ActorSlotPose {
    u32 reserved_00;                  /* TODO: identify header word at 0x000 */
    Vec3f pos;                        /* 0x004: world position */
    void *resource_10;                /* 0x010: climb/sector resource handle */
    const ActorSlotPoseDesc *desc_14; /* 0x014: static pose descriptor */
    Vec3f vel_18;                     /* 0x018: linear velocity vector */
    u8 reserved_24[0x38U];            /* TODO: identify fields 0x024-0x05B */
    f32 yaw_5c;                       /* 0x05C: facing yaw angle in radians */
    u8 reserved_60[0xF0U];            /* TODO: identify fields 0x060-0x14F */
    u32 flags_150;                    /* 0x150: water/climb/ground/event state flags */
    u8 reserved_154[0x30U];           /* TODO: identify fields 0x154-0x183 */
    s8 subtype_184;                   /* 0x184: mount subtype byte (0x2F skips step damping) */
} ActorSlotPose;

STATIC_ASSERT(offsetof(ActorSlotPose, pos) == 0x004U, "ActorSlotPose pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotPose, resource_10) == 0x010U,
              "ActorSlotPose resource_10 mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, desc_14) == 0x014U, "ActorSlotPose desc_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, vel_18) == 0x018U, "ActorSlotPose vel_18 mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, yaw_5c) == 0x05CU, "ActorSlotPose yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, flags_150) == 0x150U, "ActorSlotPose flags_150 mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, subtype_184) == 0x184U,
              "ActorSlotPose subtype_184 mismatch");
#endif

/* Camera state referenced by ActorSlotEntity::camera. */
typedef struct ActorSlotCamera {
    u8 reserved_00[0x118U];  /* TODO: identify camera fields 0x000-0x117 */
    Vec3f pos_118;           /* 0x118: fallback world position for water-exit HUD alert */
    u8 reserved_124[0x3FCU]; /* TODO: identify camera fields 0x124-0x51F */
    u8 state_bytes_520[4];   /* 0x520: 4-byte state snapshot copied to gActorState_0060 */
} ActorSlotCamera;

STATIC_ASSERT(offsetof(ActorSlotCamera, pos_118) == 0x118U,
              "ActorSlotCamera pos_118 mismatch");
STATIC_ASSERT(offsetof(ActorSlotCamera, state_bytes_520) == 0x520U,
              "ActorSlotCamera state_bytes_520 mismatch");

/* Parabolic jump-arc target node referenced by ActorSlotEntity::path_node_7b4. */
typedef struct ActorSlotPathNode {
    u8 reserved_00[0x34U]; /* TODO: identify path node fields 0x00-0x33 */
    Vec3f target_pos_34;   /* 0x34: arc endpoint world position */
    f32 arc_height_40;     /* 0x40: parabolic peak height offset */
    u8 reserved_44[0x18U]; /* TODO: identify path node fields 0x44-0x5B */
    u8 duration_steps_5c;  /* 0x5C: arc duration multiplier (scaled by 15) */
} ActorSlotPathNode;

STATIC_ASSERT(offsetof(ActorSlotPathNode, target_pos_34) == 0x34U,
              "ActorSlotPathNode target_pos_34 mismatch");
STATIC_ASSERT(offsetof(ActorSlotPathNode, arc_height_40) == 0x40U,
              "ActorSlotPathNode arc_height_40 mismatch");
STATIC_ASSERT(offsetof(ActorSlotPathNode, duration_steps_5c) == 0x5CU,
              "ActorSlotPathNode duration_steps_5c mismatch");

/* Sector record returned by RenderSet_Update_0012. */
typedef struct ActorSlotSectorInfo {
    u8 reserved_00[0x44U]; /* TODO: identify sector fields 0x00-0x43 */
    u32 flags_44;          /* 0x44: sector restriction bitmask checked in ActorSlot_Update_0011 */
} ActorSlotSectorInfo;

STATIC_ASSERT(offsetof(ActorSlotSectorInfo, flags_44) == 0x44U,
              "ActorSlotSectorInfo flags_44 mismatch");

/* Descriptor vector record returned by RenderSet_Update_0061. */
typedef struct ActorSlotDescVec {
    u8 reserved_00[0x38U]; /* TODO: identify descriptor fields 0x00-0x37 */
    Vec3f scale_38;        /* 0x38: 3-component vector copied into actor->scale_40 */
} ActorSlotDescVec;

STATIC_ASSERT(offsetof(ActorSlotDescVec, scale_38) == 0x38U,
              "ActorSlotDescVec scale_38 mismatch");

/* Primary actor slot controller instance accessed by ActorSlot_Update_0008..0013. */
typedef struct ActorSlotEntity {
    u32 reserved_00;                       /* TODO: identify header word at 0x000 */
    Vec3f pos;                             /* 0x004: world position */
    void *sector_10;                       /* 0x010: active sector handle */
    u8 reserved_14[0x2CU];                 /* TODO: identify fields 0x014-0x03F */
    Vec3f scale_40;                        /* 0x040: descriptor vector copied in ActorSlot_Update_0011 */
    u8 reserved_4c[0x10U];                 /* TODO: identify fields 0x04C-0x05B */
    f32 yaw_5c;                            /* 0x05C: actor facing yaw in radians */
    u8 reserved_60[0x8EU];                 /* TODO: identify fields 0x060-0x0ED */
    s8 action_lock_ee;                     /* 0x0EE: zero holds action_code_7fc when equal to 0x1144 */
    u8 reserved_ef[0x21DU];                /* TODO: identify fields 0x0EF-0x30B */
    f32 yaw_30c;                           /* 0x30C: mirrored facing yaw updated with yaw_5c */
    u8 reserved_310[0x264U];               /* TODO: identify fields 0x310-0x573 */
    ActorSlotCamera *camera;               /* 0x574: associated camera context */
    u8 reserved_578[0x98U];                /* TODO: identify fields 0x578-0x60F */
    s16 mode_610;                          /* 0x610: swim/dive locomotion submode */
    u8 reserved_612[0x06U];                /* TODO: identify fields 0x612-0x617 */
    f32 phase_618;                         /* 0x618: locomotion/bob cycle phase timer */
    u8 reserved_61c[0x08U];                /* TODO: identify fields 0x61C-0x623 */
    u32 flags_624;                         /* 0x624: actor state flags (bit 0x8000 = mounted) */
    u32 reserved_628;                      /* TODO: identify field at 0x628 */
    f32 frame_scale_62c;                   /* 0x62C: velocity frame integration scale */
    u8 reserved_630[0x2CU];                /* TODO: identify fields 0x630-0x65B */
    f32 turn_input_65c;                    /* 0x65C: horizontal turn input axis */
    f32 look_input_660;                    /* 0x660: vertical look/pitch input axis */
    f32 strafe_input_664;                  /* 0x664: lateral strafe input axis */
    f32 fwd_input_668;                     /* 0x668: forward/backward input axis */
    u32 reserved_66c;                      /* TODO: identify field at 0x66C */
    u32 buttons_670;                       /* 0x670: pressed button mask (bit 0x10 = jump) */
    u32 reserved_674;                      /* TODO: identify field at 0x674 */
    u32 buttons_678;                       /* 0x678: trigger button mask (bit 0x08 = mount boost) */
    u32 reserved_67c;                      /* TODO: identify field at 0x67C */
    f32 move_speed_x_680;                  /* 0x680: forward locomotion speed */
    f32 move_speed_z_684;                  /* 0x684: lateral strafe speed */
    f32 swim_speed_688;                    /* 0x688: swim speed magnitude */
    u8 reserved_68c[0x14U];                /* TODO: identify fields 0x68C-0x69F */
    f32 stride_sign_6a0;                   /* 0x6A0: alternating climb stride sign */
    f32 jump_timer_6a4;                    /* 0x6A4: jump window timer checked against 11.25 */
    Vec3f saved_pos_6a8;                   /* 0x6A8: integrated target world position */
    f32 slot_6b4;                          /* TODO: confirm mount boost/run angle scalar at 0x6B4 */
    u8 reserved_6b8[0x14U];                /* TODO: identify fields 0x6B8-0x6CB */
    s32 slot_6cc;                          /* TODO: confirm jump-gate flag cleared in swim updates */
    f32 pitch_6d0;                         /* 0x6D0: smoothed body pitch angle in radians */
    f32 yaw_offset_6d4;                    /* 0x6D4: smoothed climb yaw offset in radians */
    f32 roll_6d8;                          /* 0x6D8: smoothed body roll/lean angle in radians */
    Vec3f bob_rot_6dc;                     /* 0x6DC: sinusoidal swim bob rotation offsets */
    Vec3f offset_6e8;                      /* 0x6E8: local offset vector (.y at 0x6EC = actor height) */
    u8 reserved_6f4[0xACU];                /* TODO: identify fields 0x6F4-0x79F */
    u32 flags_7a0;                         /* 0x7A0: locomotion flags (bit 0x01 blocks jump) */
    u8 reserved_7a4[0x08U];                /* TODO: identify fields 0x7A4-0x7AB */
    f32 interp_time_7ac;                   /* 0x7AC: elapsed parabolic arc interpolation timer */
    f32 target_yaw_7b0;                    /* 0x7B0: target yaw angle for arc interpolation */
    const ActorSlotPathNode *path_node_7b4; /* 0x7B4: active parabolic arc path node */
    Vec3f arc_start_7b8;                   /* 0x7B8: parabolic arc starting world position */
    ActorSlotPose *target_7c4;             /* 0x7C4: mounted target pose */
    s32 target_type_7c8;                   /* 0x7C8: active mount subtype ID */
    u8 reserved_7cc[0x0CU];                /* TODO: identify fields 0x7CC-0x7D7 */
    f32 mount_phase_7d8;                   /* 0x7D8: mount steering oscillation phase */
    f32 step_accum_7dc;                    /* 0x7DC: accumulated mount stride distance */
    f32 timer_7e0;                         /* 0x7E0: elapsed submerge timer checked against 52.5 */
    u32 reserved_7e4;                      /* TODO: identify field at 0x7E4 */
    s32 flag_7e8;                          /* 0x7E8: non-zero uses actor->pos for exit HUD alert */
    s32 command_allowed_7ec;               /* 0x7EC: cached result of command gate checks */
    u8 reserved_7f0[0x0CU];                /* TODO: identify fields 0x7F0-0x7FB */
    s32 action_code_7fc;                   /* 0x7FC: animation/action code */
    u8 reserved_800[0xC8U];                /* TODO: identify fields 0x800-0x8C7 */
    SwarmSubsystemStatus sub_status_8c8;   /* 0x8C8: embedded subsystem status reset on water exit */
    u8 reserved_a80[0x20CU];               /* TODO: identify fields 0xA80-0xC8B */
    f32 sfx_timer_c8c;                     /* 0xC8C: swim SFX cadence accumulator */
} ActorSlotEntity;

STATIC_ASSERT(offsetof(ActorSlotEntity, pos) == 0x004U, "ActorSlotEntity pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotEntity, sector_10) == 0x010U,
              "ActorSlotEntity sector_10 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, scale_40) == 0x040U,
              "ActorSlotEntity scale_40 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, yaw_5c) == 0x05CU, "ActorSlotEntity yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, action_lock_ee) == 0x0EEU,
              "ActorSlotEntity action_lock_ee mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, yaw_30c) == 0x30CU, "ActorSlotEntity yaw_30c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, camera) == 0x574U, "ActorSlotEntity camera mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, mode_610) == 0x610U,
              "ActorSlotEntity mode_610 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, phase_618) == 0x618U,
              "ActorSlotEntity phase_618 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_624) == 0x624U,
              "ActorSlotEntity flags_624 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, frame_scale_62c) == 0x62CU,
              "ActorSlotEntity frame_scale_62c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, turn_input_65c) == 0x65CU,
              "ActorSlotEntity turn_input_65c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, look_input_660) == 0x660U,
              "ActorSlotEntity look_input_660 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, strafe_input_664) == 0x664U,
              "ActorSlotEntity strafe_input_664 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, fwd_input_668) == 0x668U,
              "ActorSlotEntity fwd_input_668 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, buttons_670) == 0x670U,
              "ActorSlotEntity buttons_670 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, buttons_678) == 0x678U,
              "ActorSlotEntity buttons_678 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, move_speed_x_680) == 0x680U,
              "ActorSlotEntity move_speed_x_680 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, move_speed_z_684) == 0x684U,
              "ActorSlotEntity move_speed_z_684 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, swim_speed_688) == 0x688U,
              "ActorSlotEntity swim_speed_688 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, stride_sign_6a0) == 0x6A0U,
              "ActorSlotEntity stride_sign_6a0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, jump_timer_6a4) == 0x6A4U,
              "ActorSlotEntity jump_timer_6a4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, saved_pos_6a8) == 0x6A8U,
              "ActorSlotEntity saved_pos_6a8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_6b4) == 0x6B4U,
              "ActorSlotEntity slot_6b4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_6cc) == 0x6CCU,
              "ActorSlotEntity slot_6cc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, pitch_6d0) == 0x6D0U,
              "ActorSlotEntity pitch_6d0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, yaw_offset_6d4) == 0x6D4U,
              "ActorSlotEntity yaw_offset_6d4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, roll_6d8) == 0x6D8U,
              "ActorSlotEntity roll_6d8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, bob_rot_6dc) == 0x6DCU,
              "ActorSlotEntity bob_rot_6dc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, offset_6e8) == 0x6E8U,
              "ActorSlotEntity offset_6e8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_7a0) == 0x7A0U,
              "ActorSlotEntity flags_7a0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, interp_time_7ac) == 0x7ACU,
              "ActorSlotEntity interp_time_7ac mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, target_yaw_7b0) == 0x7B0U,
              "ActorSlotEntity target_yaw_7b0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, path_node_7b4) == 0x7B4U,
              "ActorSlotEntity path_node_7b4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, arc_start_7b8) == 0x7B8U,
              "ActorSlotEntity arc_start_7b8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, target_7c4) == 0x7C4U,
              "ActorSlotEntity target_7c4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, target_type_7c8) == 0x7C8U,
              "ActorSlotEntity target_type_7c8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, mount_phase_7d8) == 0x7D8U,
              "ActorSlotEntity mount_phase_7d8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, step_accum_7dc) == 0x7DCU,
              "ActorSlotEntity step_accum_7dc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, timer_7e0) == 0x7E0U,
              "ActorSlotEntity timer_7e0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flag_7e8) == 0x7E8U,
              "ActorSlotEntity flag_7e8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, command_allowed_7ec) == 0x7ECU,
              "ActorSlotEntity command_allowed_7ec mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, action_code_7fc) == 0x7FCU,
              "ActorSlotEntity action_code_7fc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, sub_status_8c8) == 0x8C8U,
              "ActorSlotEntity sub_status_8c8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, sfx_timer_c8c) == 0xC8CU,
              "ActorSlotEntity sfx_timer_c8c mismatch");
#endif

/* Global frame-timing record overlaid at kCameraTable_0008. */
typedef struct ActorSlotFrameTiming {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    f32 frame_delta; /* 0x04: per-frame step delta */
} ActorSlotFrameTiming;

STATIC_ASSERT(offsetof(ActorSlotFrameTiming, frame_delta) == 0x04U,
              "ActorSlotFrameTiming frame_delta mismatch");

/* Scalar 16-bit SFX ID wrapper overlaid at kActorTable_0029 and kActorTable_0031. */
typedef struct ActorSlotSfxId {
    s16 sfx_id;
} ActorSlotSfxId;

/* Shared mount/command parameter block overlaid at kActorTable_0040. */
typedef struct ActorSlotTable40 {
    s32 flag_00;           /* 0x00: command state latch set on command 0x0D */
    f32 step_threshold_04; /* 0x04: mount step distance threshold */
} ActorSlotTable40;

STATIC_ASSERT(offsetof(ActorSlotTable40, step_threshold_04) == 0x04U,
              "ActorSlotTable40 step_threshold_04 mismatch");

/* Scalar 32-bit flag word overlaid at kWorldTable_0011. */
typedef struct ActorSlotS32Word {
    s32 value;
} ActorSlotS32Word;

#endif /* ACTOR_ENTITY_SLOTS_PART02_H */
