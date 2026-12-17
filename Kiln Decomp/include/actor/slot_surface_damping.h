#ifndef ACTOR_SLOT_SURFACE_DAMPING_H
#define ACTOR_SLOT_SURFACE_DAMPING_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_SLOT_POSE_FLAG_SURFACE_LOCK 0x000C0000U
#define ACTOR_SLOT_POSE_FLAG_HOLD_STATE   0x00000800U

#define ACTOR_SLOT_DAMP_HALF              0.5
#define ACTOR_SLOT_HEIGHT_SCALE_06        0.6
#define ACTOR_SLOT_VEL_DAMP_075           0.75
#define ACTOR_SLOT_VEL_Y_MIN              (-51.19999694824219f)
#define ACTOR_SLOT_HEIGHT_SMOOTH_RATE     0.5f
#define ACTOR_SLOT_SPEED_POS_THRESH       1.0239999771118165
#define ACTOR_SLOT_SPEED_NEG_THRESH       (-1.0239999771118165)
#define ACTOR_SLOT_STATE_TIMEOUT_2S       2.0f

#define ACTOR_SLOT_HUD_EVENT_0165         0x165
#define ACTOR_SLOT_SUBSYS_NONE            0xFFFFFFFFU

/* Pose/physics actor state passed as the secondary argument to ActorSlot_*_0135..0138. */
typedef struct ActorSlotPose {
    u32 pad_00;    /* 0x00: unreferenced padding */
    Vec3f pos;          /* 0x04: world position */
    u32 pad_10[3]; /* 0x10: unreferenced padding */
    f32 vel_y_1c;       /* 0x1C: vertical velocity component damped/clamped on water updates */
    u32 pad_20[76]; /* 0x20: unreferenced padding */
    u32 flags_150;      /* 0x150: bitmask flags checked for 0xC0000 and 0x800 */
} ActorSlotPose;

STATIC_ASSERT(offsetof(ActorSlotPose, pos) == 0x04U, "ActorSlotPose pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, vel_y_1c) == 0x1CU, "ActorSlotPose vel_y_1c mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, flags_150) == 0x150U, "ActorSlotPose flags_150 mismatch");

/* Primary actor slot controller state accessed by ActorSlot_*_0135..0138. */
typedef struct ActorSlotEntity {
    u8 pad_00[0xEE];  /* 0x00: unreferenced padding */
    s8 action_lock_ee;     /* 0x0EE: byte flag allowing action_code_7fc update when 0x1144 */
    u8 pad_ef[0x485]; /* 0xEF: unreferenced padding */
    void *camera;          /* 0x574: camera context passed to Camera_Calc_0016 */
    u32 pad_578[38];  /* 0x578: unreferenced padding */
    s16 state_id;          /* 0x610: state selector (0xC when swim_speed_688 == 0.0f, else 0xD) */
    u16 pad_612[3];   /* 0x612: unreferenced padding */
    f32 state_timer;       /* 0x618: timer compared against 2.0f before state 3 transition */
    u32 pad_61c[25];  /* 0x61C: unreferenced padding */
    f32 move_speed_x_680;  /* 0x680: forward locomotion speed damped by 0.5 */
    f32 move_speed_z_684;  /* 0x684: lateral strafe speed damped by 0.5 */
    f32 swim_speed_688;    /* 0x688: horizontal/swim speed tested against 0.0f for state_id */
    u32 pad_68c[8];   /* 0x68C: unreferenced padding */
    f32 saved_pos_y_6ac;   /* 0x6AC: smoothed target surface height */
    u32 pad_6b0[15];  /* 0x6B0: unreferenced padding */
    f32 eye_offset_y_6ec;  /* 0x6EC: vertical height offset subtracted from surface height */
    u32 pad_6f0[62];  /* 0x6F0: unreferenced padding */
    s32 exit_alert_use_pos_7e8; /* 0x7E8: alert/surface flag cleared to 0 alongside Camera_Calc_0016 */
    u32 pad_7ec[4];   /* 0x7EC: unreferenced padding */
    s32 action_code_7fc;   /* 0x7FC: animation/action code (0x8A2, 0x8A7, 0x14, 0x1144) */
    u32 pad_800[50];  /* 0x800: unreferenced padding */
    SwarmSubsystemStatus subsystem_status; /* 0x8C8: embedded subsystem status block */
} ActorSlotEntity;

STATIC_ASSERT(offsetof(ActorSlotEntity, action_lock_ee) == 0x0EEU, "ActorSlotEntity action_lock_ee mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotEntity, camera) == 0x574U, "ActorSlotEntity camera mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, state_id) == 0x610U, "ActorSlotEntity state_id mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, state_timer) == 0x618U, "ActorSlotEntity state_timer mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, move_speed_x_680) == 0x680U, "ActorSlotEntity move_speed_x_680 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, move_speed_z_684) == 0x684U, "ActorSlotEntity move_speed_z_684 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, swim_speed_688) == 0x688U, "ActorSlotEntity swim_speed_688 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, saved_pos_y_6ac) == 0x6ACU, "ActorSlotEntity saved_pos_y_6ac mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, eye_offset_y_6ec) == 0x6ECU, "ActorSlotEntity eye_offset_y_6ec mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, exit_alert_use_pos_7e8) == 0x7E8U, "ActorSlotEntity exit_alert_use_pos_7e8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, action_code_7fc) == 0x7FCU, "ActorSlotEntity action_code_7fc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, subsystem_status) == 0x8C8U,
              "ActorSlotEntity subsystem_status mismatch");
#endif

#endif /* ACTOR_SLOT_SURFACE_DAMPING_H */
