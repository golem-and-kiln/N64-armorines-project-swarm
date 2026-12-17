#ifndef PLAYER_WEAPON_TIMER_WEIGHTS_H
#define PLAYER_WEAPON_TIMER_WEIGHTS_H

#include "common.h"

#define PLAYER_WEP_WEIGHT_LIMIT        0x100
#define PLAYER_WEP_WEIGHT_MAX          0xFF
#define PLAYER_WEP_WEIGHT_STEP_0A      0x0A
#define PLAYER_WEP_WEIGHT_STEP_19      0x19

#define PLAYER_WEP_BYTE_NORM           0.00392156862745098
#define PLAYER_WEP_CALC67_SCALE        (-120.0f)
#define PLAYER_WEP_CALC67_OFFSET       240.0f
#define PLAYER_WEP_CALC70_SCALE        (-45.0f)
#define PLAYER_WEP_CALC70_OFFSET       105.0f

#define PLAYER_WEP_TIMER_MAX_75        75.0f
#define PLAYER_WEP_TIMER_MAX_105       105.0f
#define PLAYER_WEP_TIMER_MAX_240       240.0f
#define PLAYER_WEP_TIMER_MAX_300       300.0f

#define PLAYER_WEP_TIMESTEP_TO_FIXED   34.13333511352539f
#define PLAYER_WEP_EVT_PARAM_FLOAT_BIT 0x424CCCCC
#define PLAYER_WEP_EVT_FLAG_MASK       0x100000

#define PLAYER_WEP_EVT_0A              0x0A
#define PLAYER_WEP_EVT_1F              0x1F
#define PLAYER_WEP_EVT_35              0x35
#define PLAYER_WEP_EVT_39              0x39
#define PLAYER_WEP_EVT_3D              0x3D

#define PLAYER_WEP_STUB_RET_1C20       0x1C20

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerWepFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;  /* 0x04: per-frame delta time */
} PlayerWepFrameTiming;

STATIC_ASSERT(offsetof(PlayerWepFrameTiming, frame_step) == 0x04U, "PlayerWepFrameTiming frame_step mismatch");

/* 20-byte world event packet initialized via WorldEvt_Get_0026. */
typedef struct PlayerWepWorldEvent {
    u32 words[5];
} PlayerWepWorldEvent;

STATIC_ASSERT(sizeof(PlayerWepWorldEvent) == 0x14U, "PlayerWepWorldEvent size mismatch");

/* Sub-descriptor embedded at offset 0x14 of PlayerWepDesc. */
typedef struct PlayerWepDescSub {
    u8 pad_00[0x61]; /* 0x00: unreferenced padding */
    s8 evt_mode_61;       /* 0x61: event selector (-1 selects event 0x35, otherwise 0x39) */
    u8 pad_62[0x06]; /* 0x62: unreferenced padding */
} PlayerWepDescSub;

STATIC_ASSERT(offsetof(PlayerWepDescSub, evt_mode_61) == 0x61U, "PlayerWepDescSub evt_mode_61 mismatch");
STATIC_ASSERT(sizeof(PlayerWepDescSub) == 0x68U, "PlayerWepDescSub size mismatch");

/* Actor descriptor referenced by PlayerWepActor::desc (0x14). */
typedef struct PlayerWepDesc {
    u8 pad_00[0x14];    /* 0x00: unreferenced padding */
    PlayerWepDescSub sub_14; /* 0x14: nested weapon/state descriptor */
    s16 slot_7c;             /* 0x7C: signed halfword getter value */
    s16 slot_7e;             /* 0x7E: signed halfword getter value */
} PlayerWepDesc;

STATIC_ASSERT(offsetof(PlayerWepDesc, sub_14) == 0x14U, "PlayerWepDesc sub_14 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, slot_7c) == 0x7CU, "PlayerWepDesc slot_7c mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, slot_7e) == 0x7EU, "PlayerWepDesc slot_7e mismatch");

/* Player/actor instance fields accessed by weapon_timer_weights handlers. */
typedef struct PlayerWepActor {
    u8 pad_00[0x14]; /* 0x00: unreferenced padding */
    PlayerWepDesc *desc;  /* 0x14: pointer to weapon/actor descriptor */
} PlayerWepActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepActor, desc) == 0x14U, "PlayerWepActor desc mismatch");
#endif

/* Per-actor weapon/pose state block passed as p2. */
typedef struct PlayerWepState {
    u8 pad_00[0x04]; /* 0x00: unreferenced padding */
    s32 slot_04;          /* 0x04: cleared in Update_0073, selects event in Update_0077 */
    u8 pad_08[0x5C]; /* 0x08: unreferenced padding */
    f32 timer_64;         /* 0x64: countdown timer decremented by frame_step */
    u8 pad_68[0x67]; /* 0x68: unreferenced padding */
    s8 anim_done_flag;    /* 0xCF: non-zero when current sequence finishes */
    u8 weight_d0;         /* 0xD0: saturated byte weight driving initial timer_64 */
} PlayerWepState;

STATIC_ASSERT(offsetof(PlayerWepState, slot_04) == 0x04U, "PlayerWepState slot_04 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_64) == 0x64U, "PlayerWepState timer_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, anim_done_flag) == 0xCFU, "PlayerWepState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, weight_d0) == 0xD0U, "PlayerWepState weight_d0 mismatch");

#endif /* PLAYER_WEAPON_TIMER_WEIGHTS_H */
