#ifndef ACTOR_ACTOR_STATE_PART07_H
#define ACTOR_ACTOR_STATE_PART07_H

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
    u8 reserved_00[0x218U]; /* TODO: identify controller slot fields */
} ActorStateControllerSlot;

STATIC_ASSERT(sizeof(ActorStateControllerSlot) == 0x218U, "ActorStateControllerSlot size mismatch");

/* Warp destination record filled by LevelLoad_Update_0037. */
typedef struct ActorStateWarpEntry {
    Vec3f pos;     /* 0x00: destination world position */
    u32 slot_0c;   /* TODO: identify word at 0x0C */
    s16 slot_10;   /* TODO: identify halfword at 0x10 */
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
    s32 slot_00; /* TODO: confirm kind/active check field at 0x00 */
} ActorStatePoseDesc;

/* Pose/physics actor state accessed during mount exit, collision knockback, and movement. */
typedef struct ActorStatePose {
    u8 kind_00;                     /* 0x00: pose/actor kind tag (1 checked in ActorState_Update_0034) */
    u8 reserved_01[3];              /* TODO: identify padding bytes 0x01-0x03 */
    Vec3f pos;                      /* 0x04: world position */
    void *resource_10;              /* 0x10: anim/sector resource handle */
    const ActorStatePoseDesc *desc_14; /* 0x14: static pose descriptor */
    Vec3f vel_18;                   /* 0x18: knockback/linear velocity */
    u8 reserved_24[0x38U];          /* TODO: identify fields 0x24-0x5B */
    f32 yaw_5c;                     /* 0x5C: facing yaw angle in radians */
    u8 reserved_60[0xF0U];          /* TODO: identify fields 0x60-0x14F */
    u32 flags_150;                  /* 0x150: pose/event flags */
    s32 slot_154;                   /* TODO: confirm active/transferred value at 0x154 */
    u8 reserved_158[0x2CU];         /* TODO: identify fields 0x158-0x183 */
    s8 slot_184;                    /* TODO: confirm subtype byte checked against 0x2F */
    s8 slot_185;                    /* TODO: confirm byte cleared to -1 on hit */
} ActorStatePose;

STATIC_ASSERT(offsetof(ActorStatePose, pos) == 0x04U, "ActorStatePose pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStatePose, resource_10) == 0x10U, "ActorStatePose resource_10 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, desc_14) == 0x14U, "ActorStatePose desc_14 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, vel_18) == 0x18U, "ActorStatePose vel_18 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, yaw_5c) == 0x5CU, "ActorStatePose yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, flags_150) == 0x150U, "ActorStatePose flags_150 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, slot_154) == 0x154U, "ActorStatePose slot_154 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, slot_184) == 0x184U, "ActorStatePose slot_184 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, slot_185) == 0x185U, "ActorStatePose slot_185 mismatch");
#endif

/* Global actor pointer slot overlaid at gRenderState_0085. */
typedef struct ActorStateGlobalSlot {
    ActorStatePose *actor; /* 0x00: active target pose/actor pointer */
} ActorStateGlobalSlot;

/* Resource record returned by SwarmAnimHandle_QueryResource. */
typedef struct ActorStateResource {
    u8 reserved_00[0x50U]; /* TODO: identify fields 0x00-0x4F */
    u32 flags_50;          /* 0x50: resource flags (0x6000 mask tested against 0x2000) */
} ActorStateResource;

STATIC_ASSERT(offsetof(ActorStateResource, flags_50) == 0x50U, "ActorStateResource flags_50 mismatch");

/* Static actor descriptor referenced by ActorStateEntity::desc_570. */
typedef struct ActorStateDesc {
    u8 reserved_00[0x2BU]; /* TODO: identify fields 0x00-0x2A */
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
    u8 reserved_18[0x0AU];   /* TODO: identify fields 0x18-0x21 */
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
    u32 reserved_00;                  /* TODO: identify header word at 0x000 */
    Vec3f pos;                        /* 0x004: world position */
    void *sector_10;                  /* 0x010: current sector/resource pointer */
    u8 reserved_14[0xCCU];            /* TODO: identify fields 0x014-0x0DF */
    u32 flags_e0;                     /* 0x0E0: visibility/mount flags */
    u8 reserved_e4[0x488U];           /* TODO: identify fields 0x0E4-0x56B */
    s32 port_index_56c;               /* 0x56C: index into gActorState_0074 */
    const ActorStateDesc *desc_570;   /* 0x570: static actor descriptor */
    void *camera;                     /* 0x574: associated camera context */
    s32 slot_578;                     /* TODO: confirm warp X-offset mode flag at 0x578 */
    u32 reserved_57c;                 /* TODO: identify field at 0x57C */
    s32 slot_580;                     /* TODO: confirm value restored from target pose at 0x580 */
    u8 reserved_584[0xA0U];           /* TODO: identify fields 0x584-0x623 */
    u32 flags_624;                    /* 0x624: state flags (bit 0x8000 checked on mount exit/hit) */
    u32 reserved_628;                 /* TODO: identify field at 0x628 */
    f32 slot_62c;                     /* 0x62C: velocity frame delta scale */
    u8 reserved_630[0x18U];           /* TODO: identify fields 0x630-0x647 */
    u8 event_state_648[0x14U];        /* 0x648: start of 0x38-byte block reset by WorldEvt_Step_0055 */
    f32 slot_65c;                     /* 0x65C: turn input axis */
    f32 slot_660;                     /* 0x660: look/pitch input axis */
    f32 slot_664;                     /* 0x664: strafe input axis */
    f32 slot_668;                     /* 0x668: forward input axis */
    u8 reserved_66c[0x14U];           /* TODO: identify fields 0x66C-0x67F */
    f32 move_speed_x_680;             /* 0x680: forward movement speed */
    f32 move_speed_z_684;             /* 0x684: strafe movement speed */
    f32 slot_688;                     /* TODO: identify field at 0x688 */
    f32 slot_68c;                     /* TODO: identify field at 0x68C */
    s32 slot_690;                     /* 0x690: reset to 1 on state reset */
    f32 slot_694;                     /* 0x694: auxiliary forward velocity contribution */
    f32 slot_698;                     /* 0x698: auxiliary strafe velocity contribution */
    f32 slot_69c;                     /* 0x69C: distance/bob phase accumulator (+= 7.5) */
    u32 reserved_6a0;                 /* TODO: identify field at 0x6A0 */
    s32 slot_6a4;                     /* TODO: identify field at 0x6A4 */
    Vec3f saved_pos_6a8;              /* 0x6A8: accumulated target position */
    u32 reserved_6b4;                 /* TODO: identify field at 0x6B4 */
    f32 slot_6b8;                     /* TODO: identify field at 0x6B8 */
    f32 slot_6bc;                     /* TODO: identify field at 0x6BC */
    f32 slot_6c0;                     /* TODO: identify field at 0x6C0 */
    f32 slot_6c4;                     /* TODO: identify field at 0x6C4 */
    u8 reserved_6c8[0x08U];           /* TODO: identify fields 0x6C8-0x6CF */
    f32 slot_6d0;                     /* 0x6D0: smoothed pitch/lean angle */
    f32 slot_6d4;                     /* TODO: identify field at 0x6D4 */
    f32 slot_6d8;                     /* TODO: identify field at 0x6D8 */
    f32 slot_6dc;                     /* TODO: identify field at 0x6DC */
    f32 slot_6e0;                     /* TODO: identify field at 0x6E0 */
    f32 slot_6e4;                     /* TODO: identify field at 0x6E4 */
    f32 slot_6e8;                     /* TODO: identify field at 0x6E8 */
    f32 slot_6ec;                     /* 0x6EC: height scalar initialized via ActorSlot_Calc_0064 */
    f32 slot_6f0;                     /* TODO: identify field at 0x6F0 */
    Vec3f slot_vec_6f4;               /* 0x6F4: vector zeroed on state reset */
    f32 slot_700;                     /* 0x700: reset to 1.0f on state reset */
    s32 slot_704;                     /* TODO: identify field at 0x704 */
    s32 slot_708;                     /* TODO: identify field at 0x708 */
    u8 reserved_70c[0x20U];           /* TODO: identify fields 0x70C-0x72B */
    f32 slot_72c;                     /* TODO: identify field at 0x72C */
    f32 slot_730;                     /* 0x730: reset to 1.0f on state reset */
    u8 reserved_734[0x6CU];           /* TODO: identify fields 0x734-0x79F */
    u32 flags_7a0;                    /* 0x7A0: movement flags (bit 2 locks forward accel) */
    f32 slot_7a4;                     /* 0x7A4: sensitivity damping factor */
    u8 reserved_7a8[0x1CU];           /* TODO: identify fields 0x7A8-0x7C3 */
    ActorStatePose *target_7c4;       /* 0x7C4: mounted/linked target pose */
    s32 target_type_7c8;              /* 0x7C8: linked target subtype ID */
    u8 reserved_7cc[0x4B4U];          /* TODO: identify fields 0x7CC-0xC7F */
    s32 slot_c80;                     /* 0xC80: non-zero suppresses aiming/turning update */
} ActorStateEntity;

STATIC_ASSERT(offsetof(ActorStateEntity, pos) == 0x004U, "ActorStateEntity pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateEntity, sector_10) == 0x010U, "ActorStateEntity sector_10 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flags_e0) == 0x0E0U, "ActorStateEntity flags_e0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, port_index_56c) == 0x56CU, "ActorStateEntity port_index_56c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, desc_570) == 0x570U, "ActorStateEntity desc_570 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, camera) == 0x574U, "ActorStateEntity camera mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_578) == 0x578U, "ActorStateEntity slot_578 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_580) == 0x580U, "ActorStateEntity slot_580 mismatch");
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
STATIC_ASSERT(offsetof(ActorStateEntity, slot_6a4) == 0x6A4U, "ActorStateEntity slot_6a4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, saved_pos_6a8) == 0x6A8U, "ActorStateEntity saved_pos_6a8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_6b8) == 0x6B8U, "ActorStateEntity slot_6b8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_6d0) == 0x6D0U, "ActorStateEntity slot_6d0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_6ec) == 0x6ECU, "ActorStateEntity slot_6ec mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_vec_6f4) == 0x6F4U, "ActorStateEntity slot_vec_6f4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_700) == 0x700U, "ActorStateEntity slot_700 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_704) == 0x704U, "ActorStateEntity slot_704 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_72c) == 0x72CU, "ActorStateEntity slot_72c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_730) == 0x730U, "ActorStateEntity slot_730 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flags_7a0) == 0x7A0U, "ActorStateEntity flags_7a0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_7a4) == 0x7A4U, "ActorStateEntity slot_7a4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, target_7c4) == 0x7C4U, "ActorStateEntity target_7c4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, target_type_7c8) == 0x7C8U, "ActorStateEntity target_type_7c8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_c80) == 0xC80U, "ActorStateEntity slot_c80 mismatch");
#endif

#endif /* ACTOR_ACTOR_STATE_PART07_H */
