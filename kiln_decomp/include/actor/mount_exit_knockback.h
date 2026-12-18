#ifndef ACTOR_MOUNT_EXIT_KNOCKBACK_H
#define ACTOR_MOUNT_EXIT_KNOCKBACK_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_STATE_UNIT_SCALE_F       1.0f
#define ACTOR_STATE_WARP_X_OFFSET      204.79998779296875f
#define ACTOR_STATE_PI_F               3.1415927410125732f
#define ACTOR_STATE_HALF_PI_F          1.5707963705062866f
#define ACTOR_STATE_HIT_HORIZ_SPEED    20.0f
#define ACTOR_STATE_HIT_VERT_SPEED     30.0f
#define ACTOR_STATE_SHAKE_AMP_HIGH_XZ  50.0f
#define ACTOR_STATE_SHAKE_AMP_HIGH_Y   100.0f
#define ACTOR_STATE_SHAKE_AMP_LOW_XZ   30.0f
#define ACTOR_STATE_SHAKE_AMP_LOW_Y    60.0f
#define ACTOR_STATE_INV_128_F          0.0078125f
#define ACTOR_STATE_SENS_HALF_D        0.5
#define ACTOR_STATE_SENS_BASE_D        0.9
#define ACTOR_STATE_INPUT_SCALE        80.0f
#define ACTOR_STATE_DAMPING_FACTOR     0.9900000095367432f
#define ACTOR_STATE_DEG_TO_RAD_F       0.01745329424738884f
#define ACTOR_STATE_PITCH_NEG_SCALE    (-0.71619713306427f)
#define ACTOR_STATE_PITCH_POS_SCALE    0.71619713306427f
#define ACTOR_STATE_TIMER_STEP_D       7.5

#define ACTOR_STATE_FLAG_ACTIVE_MOUNT  0x8000U
#define ACTOR_STATE_FLAG_E0_MOUNT      0x00012000U
#define ACTOR_STATE_FLAG_LOCK_FWD      0x00000002U
#define ACTOR_STATE_MOUNT_EXIT_STATE   5
#define ACTOR_STATE_MOUNT_BOOT_STEP    8
#define ACTOR_STATE_POSE_KIND_PLAYER   1U
#define ACTOR_STATE_POSE_FLAG_HIT      0x00400000U
#define ACTOR_STATE_POSE_HIT_TYPE_2F   0x2F
#define ACTOR_STATE_WORLD_EVT_HIT      0x35U
#define ACTOR_STATE_RES_MASK_6000      0x6000U
#define ACTOR_STATE_RES_LOCK_2000      0x2000U
#define ACTOR_STATE_WORLD_DOUBLE_ACCEL 0x40U

/* Stride-0x218 controller/port state entry in gActorState_0074. */
typedef struct ActorStateControllerSlot {
    u8 pad_00[0x218U]; /* 0x00: unreferenced padding */
} ActorStateControllerSlot;

STATIC_ASSERT(sizeof(ActorStateControllerSlot) == 0x218U, "ActorStateControllerSlot size mismatch");

/* Warp destination record filled by LevelLoad_Update_0037. */
typedef struct ActorStateWarpEntry {
    Vec3f pos;     /* 0x00: destination world position */
    u32 pad_0c;    /* 0x0C: unreferenced padding */
    s16 pad_10;    /* 0x10: unreferenced padding */
    s16 sector_id; /* 0x12: destination sector index */
} ActorStateWarpEntry;

STATIC_ASSERT(sizeof(ActorStateWarpEntry) == 0x14U, "ActorStateWarpEntry size mismatch");
STATIC_ASSERT(offsetof(ActorStateWarpEntry, pos) == 0x00U, "ActorStateWarpEntry pos mismatch");
STATIC_ASSERT(offsetof(ActorStateWarpEntry, sector_id) == 0x12U, "ActorStateWarpEntry sector_id mismatch");

/* Session flags overlaid at gWorldState_0093. */
typedef struct ActorStateSessionFlags {
    u32 flags_00; /* 0x00: bit 0x40 doubles forward acceleration */
} ActorStateSessionFlags;

/* Descriptor record referenced by ActorStatePose::desc_14. */
typedef struct ActorStatePoseDesc {
    s32 expected_kind_00; /* 0x00: expected pose kind compared against hit_actor->kind_00 */
} ActorStatePoseDesc;

/* Pose/physics actor state accessed during mount exit, collision knockback, and movement. */
typedef struct ActorStatePose {
    u8 kind_00;                     /* 0x00: pose/actor kind tag (1 checked in ActorState_Update_0034) */
    u8 pad_01[3];              /* 0x01: unreferenced padding */
    Vec3f pos;                      /* 0x04: world position */
    void *resource_10;              /* 0x10: anim/sector resource handle */
    const ActorStatePoseDesc *desc_14; /* 0x14: static pose descriptor */
    Vec3f vel_18;                   /* 0x18: knockback/linear velocity */
    u8 pad_24[0x38U];          /* 0x24: unreferenced padding */
    f32 yaw_5c;                     /* 0x5C: facing yaw angle in radians */
    u8 pad_60[0xF0U];          /* 0x60: unreferenced padding */
    u32 flags_150;                  /* 0x150: pose/event flags */
    s32 health_154;                 /* 0x154: fixed-point health transferred on mount exit and tested on hit */
    u8 pad_158[0x2CU];         /* 0x158: unreferenced padding */
    s8 subtype_184;                 /* 0x184: mount subtype byte (0x2F applies hit flag on collision) */
    s8 hit_state_185;               /* 0x185: hit-response state byte cleared to -1 on knockback */
} ActorStatePose;

STATIC_ASSERT(offsetof(ActorStatePose, pos) == 0x04U, "ActorStatePose pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStatePose, resource_10) == 0x10U, "ActorStatePose resource_10 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, desc_14) == 0x14U, "ActorStatePose desc_14 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, vel_18) == 0x18U, "ActorStatePose vel_18 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, yaw_5c) == 0x5CU, "ActorStatePose yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, flags_150) == 0x150U, "ActorStatePose flags_150 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, health_154) == 0x154U, "ActorStatePose health_154 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, subtype_184) == 0x184U, "ActorStatePose subtype_184 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, hit_state_185) == 0x185U, "ActorStatePose hit_state_185 mismatch");
#endif

/* Global actor pointer slot overlaid at gRenderState_0085. */
typedef struct ActorStateGlobalSlot {
    ActorStatePose *actor; /* 0x00: active target pose/actor pointer */
} ActorStateGlobalSlot;

/* Resource record returned by SwarmAnimHandle_QueryResource. */
typedef struct ActorStateResource {
    u8 pad_00[0x50U]; /* 0x00: unreferenced padding */
    u32 flags_50;          /* 0x50: resource flags (0x6000 mask tested against 0x2000) */
} ActorStateResource;

STATIC_ASSERT(offsetof(ActorStateResource, flags_50) == 0x50U, "ActorStateResource flags_50 mismatch");

/* Static actor descriptor referenced by ActorStateEntity::desc_570. */
typedef struct ActorStateDesc {
    u8 pad_00[0x2BU]; /* 0x00: unreferenced padding */
    u8 turn_sens_2b;       /* 0x2B: quantized yaw sensitivity byte */
    u8 pitch_sens_2c;      /* 0x2C: quantized pitch sensitivity byte */
} ActorStateDesc;

STATIC_ASSERT(offsetof(ActorStateDesc, turn_sens_2b) == 0x2BU, "ActorStateDesc turn_sens_2b mismatch");
STATIC_ASSERT(offsetof(ActorStateDesc, pitch_sens_2c) == 0x2CU, "ActorStateDesc pitch_sens_2c mismatch");

/* Movement/aiming parameter table passed to ActorState_Update_0035 and ActorState_Update_0036. */
typedef struct ActorStateMoveParams {
    f32 slot_00;             /* 0x00: primary speed/turn scale */
    f32 slot_04;             /* 0x04: primary acceleration/smoothing factor */
    f32 slot_08;             /* 0x08: primary deceleration step */
    f32 slot_0c;             /* 0x0C: secondary speed/pitch smoothing factor */
    f32 slot_10;             /* 0x10: secondary acceleration / negative pitch scale */
    f32 slot_14;             /* 0x14: secondary deceleration / positive pitch scale */
    u8 pad_18[0x0AU];   /* 0x18: unreferenced padding */
    s16 hud_event_22;        /* 0x22: HUD event ID passed to Hud_Update_0112 */
} ActorStateMoveParams;

STATIC_ASSERT(offsetof(ActorStateMoveParams, slot_00) == 0x00U, "ActorStateMoveParams slot_00 mismatch");
STATIC_ASSERT(offsetof(ActorStateMoveParams, slot_04) == 0x04U, "ActorStateMoveParams slot_04 mismatch");
STATIC_ASSERT(offsetof(ActorStateMoveParams, slot_08) == 0x08U, "ActorStateMoveParams slot_08 mismatch");
STATIC_ASSERT(offsetof(ActorStateMoveParams, slot_0c) == 0x0CU, "ActorStateMoveParams slot_0c mismatch");
STATIC_ASSERT(offsetof(ActorStateMoveParams, slot_10) == 0x10U, "ActorStateMoveParams slot_10 mismatch");
STATIC_ASSERT(offsetof(ActorStateMoveParams, slot_14) == 0x14U, "ActorStateMoveParams slot_14 mismatch");
STATIC_ASSERT(offsetof(ActorStateMoveParams, hud_event_22) == 0x22U, "ActorStateMoveParams hud_event_22 mismatch");

/* Primary actor controller instance accessed by ActorState_Update_0033..0036. */
typedef struct ActorStateEntity {
    u32 pad_00;                       /* 0x000: unreferenced padding */
    Vec3f pos;                        /* 0x004: world position */
    void *sector_10;                  /* 0x010: current sector/resource pointer */
    u8 pad_14[0xCCU];            /* 0x14: unreferenced padding */
    u32 flags_e0;                     /* 0x0E0: visibility/mount flags */
    u8 pad_e4[0x488U];           /* 0xE4: unreferenced padding */
    s32 port_index_56c;               /* 0x56C: index into gActorState_0074 */
    const ActorStateDesc *desc_570;   /* 0x570: static actor descriptor */
    void *camera;                     /* 0x574: associated camera context */
    s32 character_id_578;             /* 0x578: character/variant ID (1 applies warp X offset) */
    u32 pad_57c;                 /* 0x57C: unreferenced padding */
    s32 mount_health_580;             /* 0x580: stored mount health restored from target_pose->health_154 */
    u8 pad_584[0xA0U];           /* 0x584: unreferenced padding */
    u32 flags_624;                    /* 0x624: state flags (bit 0x8000 checked on mount exit/hit) */
    u32 pad_628;                 /* 0x628: unreferenced padding */
    f32 slot_62c;                     /* 0x62C: velocity frame delta scale */
    u8 pad_630[0x18U];           /* 0x630: unreferenced padding */
    u8 event_state_648[0x14U];        /* 0x648: start of 0x38-byte block reset by WorldEvt_Step_0055 */
    f32 slot_65c;                     /* 0x65C: turn input axis */
    f32 slot_660;                     /* 0x660: look/pitch input axis */
    f32 slot_664;                     /* 0x664: strafe input axis */
    f32 slot_668;                     /* 0x668: forward input axis */
    u8 pad_66c[0x14U];           /* 0x66C: unreferenced padding */
    f32 move_speed_x_680;             /* 0x680: forward movement speed */
    f32 move_speed_z_684;             /* 0x684: strafe movement speed */
    f32 horiz_speed_688;              /* 0x688: horizontal speed zeroed on mount exit */
    f32 prev_vel_y_68c;               /* 0x68C: previous vertical velocity zeroed on mount exit */
    s32 slot_690;                     /* 0x690: reset to 1 on state reset */
    f32 slot_694;                     /* 0x694: auxiliary forward velocity contribution */
    f32 slot_698;                     /* 0x698: auxiliary strafe velocity contribution */
    f32 slot_69c;                     /* 0x69C: distance/bob phase accumulator (+= 7.5) */
    u32 pad_6a0;                 /* 0x6A0: unreferenced padding */
    s32 jump_cooldown_6a4;            /* 0x6A4: jump cooldown timer zeroed on mount exit */
    Vec3f saved_pos_6a8;              /* 0x6A8: accumulated target position */
    u32 pad_6b4;                 /* 0x6B4: unreferenced padding */
    f32 cam_pitch_offset_6b8;         /* 0x6B8: camera pitch offset zeroed on mount exit */
    f32 cam_offset_6bc;               /* 0x6BC: camera offset zeroed on mount exit */
    f32 cam_offset_6c0;               /* 0x6C0: camera offset zeroed on mount exit */
    f32 cam_offset_6c4;               /* 0x6C4: camera offset zeroed on mount exit */
    u8 pad_6c8[0x08U];           /* 0x6C8: unreferenced padding */
    f32 slot_6d0;                     /* 0x6D0: smoothed pitch/lean angle */
    f32 tilt_angle_6d4;               /* 0x6D4: smoothed view tilt angle zeroed on mount exit */
    f32 lean_angle_6d8;               /* 0x6D8: smoothed roll/lean angle zeroed on mount exit */
    f32 view_rot_x_6dc;               /* 0x6DC: view offset rotation X zeroed on mount exit */
    f32 view_rot_y_6e0;               /* 0x6E0: view offset rotation Y zeroed on mount exit */
    f32 view_rot_z_6e4;               /* 0x6E4: view offset rotation Z zeroed on mount exit */
    f32 eye_offset_x_6e8;             /* 0x6E8: camera eye X offset zeroed on mount exit */
    f32 slot_6ec;                     /* 0x6EC: height scalar initialized via ActorSlot_Calc_0064 */
    f32 eye_offset_z_6f0;             /* 0x6F0: camera eye Z offset zeroed on mount exit */
    Vec3f slot_vec_6f4;               /* 0x6F4: vector zeroed on state reset */
    f32 slot_700;                     /* 0x700: reset to 1.0f on state reset */
    s32 bob_amp_704;                  /* 0x704: idle bob amplitude zeroed on mount exit */
    s32 bob_freq_708;                 /* 0x708: idle bob frequency zeroed on mount exit */
    u8 pad_70c[0x20U];           /* 0x70C: unreferenced padding */
    f32 eye_height_delta_72c;         /* 0x72C: smoothed eye height delta zeroed on mount exit */
    f32 slot_730;                     /* 0x730: reset to 1.0f on state reset */
    u8 pad_734[0x6CU];           /* 0x734: unreferenced padding */
    u32 flags_7a0;                    /* 0x7A0: movement flags (bit 2 locks forward accel) */
    f32 slot_7a4;                     /* 0x7A4: sensitivity damping factor */
    u8 pad_7a8[0x1CU];           /* 0x7A8: unreferenced padding */
    ActorStatePose *target_7c4;       /* 0x7C4: mounted/linked target pose */
    s32 target_type_7c8;              /* 0x7C8: linked target subtype ID */
    u8 pad_7cc[0x4B4U];          /* 0x7CC: unreferenced padding */
    s32 slot_c80;                     /* 0xC80: non-zero suppresses aiming/turning update */
} ActorStateEntity;

STATIC_ASSERT(offsetof(ActorStateEntity, pos) == 0x004U, "ActorStateEntity pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateEntity, sector_10) == 0x010U, "ActorStateEntity sector_10 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flags_e0) == 0x0E0U, "ActorStateEntity flags_e0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, port_index_56c) == 0x56CU, "ActorStateEntity port_index_56c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, desc_570) == 0x570U, "ActorStateEntity desc_570 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, camera) == 0x574U, "ActorStateEntity camera mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, character_id_578) == 0x578U, "ActorStateEntity character_id_578 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, mount_health_580) == 0x580U, "ActorStateEntity mount_health_580 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flags_624) == 0x624U, "ActorStateEntity flags_624 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_62c) == 0x62CU, "ActorStateEntity slot_62c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, event_state_648) == 0x648U, "ActorStateEntity event_state_648 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_65c) == 0x65CU, "ActorStateEntity slot_65c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_660) == 0x660U, "ActorStateEntity slot_660 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_664) == 0x664U, "ActorStateEntity slot_664 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_668) == 0x668U, "ActorStateEntity slot_668 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, move_speed_x_680) == 0x680U, "ActorStateEntity move_speed_x_680 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, move_speed_z_684) == 0x684U, "ActorStateEntity move_speed_z_684 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_690) == 0x690U, "ActorStateEntity slot_690 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_694) == 0x694U, "ActorStateEntity slot_694 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_698) == 0x698U, "ActorStateEntity slot_698 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_69c) == 0x69CU, "ActorStateEntity slot_69c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, jump_cooldown_6a4) == 0x6A4U, "ActorStateEntity jump_cooldown_6a4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, saved_pos_6a8) == 0x6A8U, "ActorStateEntity saved_pos_6a8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, cam_pitch_offset_6b8) == 0x6B8U, "ActorStateEntity cam_pitch_offset_6b8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_6d0) == 0x6D0U, "ActorStateEntity slot_6d0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_6ec) == 0x6ECU, "ActorStateEntity slot_6ec mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_vec_6f4) == 0x6F4U, "ActorStateEntity slot_vec_6f4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_700) == 0x700U, "ActorStateEntity slot_700 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, bob_amp_704) == 0x704U, "ActorStateEntity bob_amp_704 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, eye_height_delta_72c) == 0x72CU, "ActorStateEntity eye_height_delta_72c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_730) == 0x730U, "ActorStateEntity slot_730 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flags_7a0) == 0x7A0U, "ActorStateEntity flags_7a0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_7a4) == 0x7A4U, "ActorStateEntity slot_7a4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, target_7c4) == 0x7C4U, "ActorStateEntity target_7c4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, target_type_7c8) == 0x7C8U, "ActorStateEntity target_type_7c8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_c80) == 0xC80U, "ActorStateEntity slot_c80 mismatch");
#endif

#endif /* ACTOR_MOUNT_EXIT_KNOCKBACK_H */
