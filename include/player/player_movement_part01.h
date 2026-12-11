#ifndef PLAYER_MOVEMENT_PART01_H
#define PLAYER_MOVEMENT_PART01_H

#include "common.h"
#include "types/swarm_structs.h"

#define PLAYER_MOVE_DEFAULT_6A0        0.024348905310034752f
#define PLAYER_MOVE_TIMER_LIMIT_75     75.0
#define PLAYER_MOVE_ANIM_TIME_185      185.0f
#define PLAYER_MOVE_FALL_VEL_Y         (-307.1999816894531f)
#define PLAYER_MOVE_ANGLE_TARGET_RAD   1.3089970350265503f
#define PLAYER_MOVE_SMOOTH_RATE_025    0.25f
#define PLAYER_MOVE_STATE_TIMER_LIMIT  37.5f

#define PLAYER_MOVE_FREEZE_MODE_1      1U
#define PLAYER_MOVE_FREEZE_MODE_2      2U

#define PLAYER_MOVE_FLAG_BIT_13        0x00002000U
#define PLAYER_MOVE_FLAG_BIT_15        0x00008000U
#define PLAYER_MOVE_FLAG_BIT_23        0x00800000U
#define PLAYER_MOVE_FLAG_BIT_24        0x01000000U

#define PLAYER_MOVE_STATE_0F           0x0F
#define PLAYER_MOVE_STATE_10           0x10
#define PLAYER_MOVE_STATE_11           0x11
#define PLAYER_MOVE_STATE_13           0x13
#define PLAYER_MOVE_STATE_17           0x17

#define PLAYER_MOVE_SLOT_MODE_0A       0x0A
#define PLAYER_MOVE_EVENT_1F48         0x1F48
#define PLAYER_MOVE_SLOT_568_VAL       5

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerMoveFrameTiming {
    u32 word_00;    /* TODO: identify header word at 0x00 */
    f32 frame_step; /* 0x04: per-frame delta time */
} PlayerMoveFrameTiming;

STATIC_ASSERT(offsetof(PlayerMoveFrameTiming, frame_step) == 0x04U, "PlayerMoveFrameTiming frame_step mismatch");

/* Global world state block overlaid at gWorldState_0099. */
typedef struct PlayerMoveWorldState {
    u8 reserved_00[0x1CU]; /* TODO: identify fields 0x00-0x1B */
    s32 flag_1c;           /* 0x1C: transition gate flag */
    u8 reserved_20[0x08U]; /* TODO: identify fields 0x20-0x27 */
    s32 flag_28;           /* 0x28: transition gate flag */
} PlayerMoveWorldState;

STATIC_ASSERT(offsetof(PlayerMoveWorldState, flag_1c) == 0x1CU, "PlayerMoveWorldState flag_1c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveWorldState, flag_28) == 0x28U, "PlayerMoveWorldState flag_28 mismatch");

/* Sub-info descriptor block pointed to by PlayerMoveActor::sub_info (0x570). */
typedef struct PlayerMoveSubInfo {
    u8 reserved_00[0x40U]; /* TODO: identify fields 0x00-0x3F */
    u8 flag_40;            /* 0x40: non-zero permits state 0x0F transition while freeze mode is 1 */
} PlayerMoveSubInfo;

STATIC_ASSERT(offsetof(PlayerMoveSubInfo, flag_40) == 0x40U, "PlayerMoveSubInfo flag_40 mismatch");

/* Script/camera context block pointed to by PlayerMoveActor::script_ctx (0x574). */
typedef struct PlayerMoveScriptContext {
    u8 reserved_00[0x554U]; /* TODO: identify fields 0x000-0x553 */
    u32 script_slot_554;    /* 0x554: script block passed to MissionScript_Update_0025 */
} PlayerMoveScriptContext;

STATIC_ASSERT(offsetof(PlayerMoveScriptContext, script_slot_554) == 0x554U,
              "PlayerMoveScriptContext script_slot_554 mismatch");

/* Secondary movement/velocity target passed as the second parameter to Calc_0001 and Update_0002. */
typedef struct PlayerMoveVelTarget {
    u8 reserved_00[0x18U]; /* TODO: identify fields 0x00-0x17 */
    Vec3f vel;             /* 0x18: velocity vector cleared to zero */
} PlayerMoveVelTarget;

STATIC_ASSERT(offsetof(PlayerMoveVelTarget, vel) == 0x18U, "PlayerMoveVelTarget vel mismatch");

/* Player/actor instance fields accessed by player_movement_part01 handlers. */
typedef struct PlayerMoveActor {
    u8 reserved_00[0x18U];              /* TODO: identify fields 0x000-0x017 */
    Vec3f vel;                          /* 0x018: actor velocity vector */
    u8 reserved_24[0xBCU];              /* TODO: identify fields 0x024-0x0DF */
    u32 status_flags;                   /* 0x0E0: actor status bitflags */
    f32 anim_time_e4;                   /* 0x0E4: animation progress/time compared against 185.0f */
    u8 reserved_e8[0x06U];              /* TODO: identify fields 0x0E8-0x0ED */
    s8 slot_ee;                         /* 0x0EE: byte flag permitting state 0x0F while frozen */
    u8 reserved_ef[0x479U];             /* TODO: identify fields 0x0EF-0x567 */
    s32 slot_568;                       /* 0x568: set to 5 under freeze mode 2 */
    u32 reserved_56c;                   /* TODO: identify field 0x56C */
    PlayerMoveSubInfo *sub_info;        /* 0x570: pointer to actor sub-info descriptor */
    PlayerMoveScriptContext *script_ctx;/* 0x574: pointer to context holding script_slot_554 */
    u32 reserved_578;                   /* TODO: identify field 0x578 */
    s32 active_flag_57c;                /* 0x57C: cleared to 0 when freeze mode is not 1 */
    u8 reserved_580[0x90U];             /* TODO: identify fields 0x580-0x60F */
    s16 state_id_610;                   /* 0x610: movement state ID checked for 0x13 and 0x17 */
    u8 reserved_612[0x06U];             /* TODO: identify fields 0x612-0x617 */
    f32 state_timer_618;                /* 0x618: timer compared against 37.5f */
    u8 reserved_61c[0x08U];             /* TODO: identify fields 0x61C-0x623 */
    u32 flags_624;                      /* 0x624: flags checked for bit 0x8000 */
    u8 reserved_628[0x30U];             /* TODO: identify fields 0x628-0x657 */
    s32 slot_658;                       /* 0x658: argument passed to MissionScript_Update_0025 */
    u8 reserved_65c[0x24U];             /* TODO: identify fields 0x65C-0x67F */
    f32 move_speed_x_680;               /* 0x680: horizontal speed cleared in Calc_0001 */
    f32 move_speed_z_684;               /* 0x684: paired horizontal speed cleared in Calc_0001 */
    u8 reserved_688[0x18U];             /* TODO: identify fields 0x688-0x69F */
    f32 slot_6a0;                       /* 0x6A0: scalar initialized to 0.024348905f */
    u8 reserved_6a4[0x34U];             /* TODO: identify fields 0x6A4-0x6D7 */
    f32 slot_6d8;                       /* 0x6D8: float smoothed toward 1.308997f at rate 0.25f */
    u8 reserved_6dc[0x110U];            /* TODO: identify fields 0x6DC-0x7EB */
    s32 slot_7ec;                       /* 0x7EC: non-zero skips smoothing and state 0x0F check */
    u8 reserved_7f0[0x08U];             /* TODO: identify fields 0x7F0-0x7F7 */
    f32 timer_7f8;                      /* 0x7F8: timer reset in Update_0008 and accumulated in Update_0009 */
    s32 action_code_7fc;                /* 0x7FC: set to 1 in Update_0008 and Update_0009 */
    u8 reserved_800[0x490U];            /* TODO: identify fields 0x800-0xC8F */
    s32 slot_c90;                       /* 0xC90: cleared to 0 on movement updates */
} PlayerMoveActor;

STATIC_ASSERT(offsetof(PlayerMoveActor, vel) == 0x018U, "PlayerMoveActor vel mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, status_flags) == 0x0E0U, "PlayerMoveActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, anim_time_e4) == 0x0E4U, "PlayerMoveActor anim_time_e4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_ee) == 0x0EEU, "PlayerMoveActor slot_ee mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_568) == 0x568U, "PlayerMoveActor slot_568 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, sub_info) == 0x570U, "PlayerMoveActor sub_info mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, script_ctx) == 0x574U, "PlayerMoveActor script_ctx mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, active_flag_57c) == 0x57CU, "PlayerMoveActor active_flag_57c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, state_id_610) == 0x610U, "PlayerMoveActor state_id_610 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, state_timer_618) == 0x618U, "PlayerMoveActor state_timer_618 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, flags_624) == 0x624U, "PlayerMoveActor flags_624 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_658) == 0x658U, "PlayerMoveActor slot_658 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, move_speed_x_680) == 0x680U, "PlayerMoveActor move_speed_x_680 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, move_speed_z_684) == 0x684U, "PlayerMoveActor move_speed_z_684 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_6a0) == 0x6A0U, "PlayerMoveActor slot_6a0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_6d8) == 0x6D8U, "PlayerMoveActor slot_6d8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_7ec) == 0x7ECU, "PlayerMoveActor slot_7ec mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, timer_7f8) == 0x7F8U, "PlayerMoveActor timer_7f8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, action_code_7fc) == 0x7FCU, "PlayerMoveActor action_code_7fc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_c90) == 0xC90U, "PlayerMoveActor slot_c90 mismatch");
#endif

#endif /* PLAYER_MOVEMENT_PART01_H */
