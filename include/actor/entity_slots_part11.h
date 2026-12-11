#ifndef ACTOR_ENTITY_SLOTS_PART11_H
#define ACTOR_ENTITY_SLOTS_PART11_H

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
    u32 reserved_00;    /* TODO: identify header word at 0x00 */
    Vec3f pos;          /* 0x04: world position */
    u32 reserved_10[3]; /* TODO: identify fields 0x10-0x1B */
    f32 slot_1c;        /* TODO: confirm vertical velocity role at 0x1C */
    u32 reserved_20[76]; /* TODO: identify fields 0x20-0x14F */
    u32 flags_150;      /* 0x150: bitmask flags checked for 0xC0000 and 0x800 */
} ActorSlotPose;

STATIC_ASSERT(offsetof(ActorSlotPose, pos) == 0x04U, "ActorSlotPose pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, slot_1c) == 0x1CU, "ActorSlotPose slot_1c mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, flags_150) == 0x150U, "ActorSlotPose flags_150 mismatch");

/* Primary actor slot controller state accessed by ActorSlot_*_0135..0138. */
typedef struct ActorSlotEntity {
    u8 reserved_00[0xEE];  /* TODO: identify fields 0x000-0x0ED */
    s8 slot_ee;            /* TODO: confirm byte flag checked when slot_7fc == 0x1144 */
    u8 reserved_ef[0x485]; /* TODO: identify fields 0x0EF-0x573 */
    void *camera;          /* 0x574: camera context passed to Camera_Calc_0016 */
    u32 reserved_578[38];  /* TODO: identify fields 0x578-0x60F */
    s16 state_id;          /* 0x610: state selector (0xC when slot_688 == 0.0f, else 0xD) */
    u16 reserved_612[3];   /* TODO: identify fields 0x612-0x617 */
    f32 state_timer;       /* 0x618: timer compared against 2.0f before state 3 transition */
    u32 reserved_61c[25];  /* TODO: identify fields 0x61C-0x67F */
    f32 slot_680;          /* TODO: confirm horizontal/axis speed scaled by 0.5 */
    f32 slot_684;          /* TODO: confirm paired axis speed scaled by 0.5 */
    f32 slot_688;          /* TODO: confirm float tested against 0.0f in ActorSlot_Update_0138 */
    u32 reserved_68c[8];   /* TODO: identify fields 0x68C-0x6AB */
    f32 slot_6ac;          /* TODO: confirm smoothed target height at 0x6AC */
    u32 reserved_6b0[15];  /* TODO: identify fields 0x6B0-0x6EB */
    f32 slot_6ec;          /* TODO: confirm height offset subtracted from AnimPose_Update_0172 */
    u32 reserved_6f0[62];  /* TODO: identify fields 0x6F0-0x7E7 */
    s32 slot_7e8;          /* TODO: confirm field cleared to 0 alongside Camera_Calc_0016 */
    u32 reserved_7ec[4];   /* TODO: identify fields 0x7EC-0x7FB */
    s32 slot_7fc;          /* TODO: confirm action/anim code (0x8A2, 0x8A7, 0x14, 0x1144) */
    u32 reserved_800[50];  /* TODO: identify fields 0x800-0x8C7 */
    SwarmSubsystemStatus subsystem_status; /* 0x8C8: embedded subsystem status block */
} ActorSlotEntity;

STATIC_ASSERT(offsetof(ActorSlotEntity, slot_ee) == 0x0EEU, "ActorSlotEntity slot_ee mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotEntity, camera) == 0x574U, "ActorSlotEntity camera mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, state_id) == 0x610U, "ActorSlotEntity state_id mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, state_timer) == 0x618U, "ActorSlotEntity state_timer mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_680) == 0x680U, "ActorSlotEntity slot_680 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_684) == 0x684U, "ActorSlotEntity slot_684 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_688) == 0x688U, "ActorSlotEntity slot_688 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_6ac) == 0x6ACU, "ActorSlotEntity slot_6ac mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_6ec) == 0x6ECU, "ActorSlotEntity slot_6ec mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_7e8) == 0x7E8U, "ActorSlotEntity slot_7e8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_7fc) == 0x7FCU, "ActorSlotEntity slot_7fc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, subsystem_status) == 0x8C8U,
              "ActorSlotEntity subsystem_status mismatch");
#endif

#endif /* ACTOR_ENTITY_SLOTS_PART11_H */
