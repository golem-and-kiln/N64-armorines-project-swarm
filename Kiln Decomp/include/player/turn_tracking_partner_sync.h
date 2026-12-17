#ifndef PLAYER_TURN_TRACKING_PARTNER_SYNC_H
#define PLAYER_TURN_TRACKING_PARTNER_SYNC_H

#include "common.h"

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerMoveFrameTiming {
    u32 pad_00;    /* 0x00: unreferenced padding */
    f32 frame_step; /* 0x04: per-frame delta time */
} PlayerMoveFrameTiming;

STATIC_ASSERT(offsetof(PlayerMoveFrameTiming, frame_step) == 0x04, "PlayerMoveFrameTiming frame_step mismatch");

/* Actor descriptor block referenced from PlayerMoveActor::desc (0x14). */
typedef struct PlayerMoveDesc {
    u8 pad_00[0x6C]; /* 0x00: unreferenced padding */
    f32 turn_rate_6c;     /* 0x6C: base angular turn rate */
    u8 pad_70[0x1C]; /* 0x70: unreferenced padding */
    u16 mode_mask_8c;     /* 0x8C: 5-bit-per-mode mask checked per sub_mode_143 */
} PlayerMoveDesc;

STATIC_ASSERT(offsetof(PlayerMoveDesc, turn_rate_6c) == 0x6C, "PlayerMoveDesc turn_rate_6c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, mode_mask_8c) == 0x8C, "PlayerMoveDesc mode_mask_8c mismatch");

/* Actor instance fields accessed by turn_tracking_partner_sync update handlers. */
typedef struct PlayerMoveActor {
    u8 pad_00[0x14];    /* 0x00: unreferenced padding */
    PlayerMoveDesc *desc;    /* 0x14: pointer to actor movement descriptor */
    u8 pad_18[0xC8];    /* 0x18: unreferenced padding */
    u32 status_flags;        /* 0xE0: actor status bitflags */
    f32 anim_time_e4;        /* 0xE4: current animation frame cursor */
    s16 anim_id_e8;          /* 0xE8: active animation ID matched against RenderMesh_Update_0021 */
    u16 pad_ea;         /* 0xEA: unreferenced padding */
    s16 anim_len_ec;         /* 0xEC: total frame count of active animation */
    u8 pad_ee[0x62];    /* 0xEE: unreferenced padding */
    u8 inline_pose[0x154];   /* 0x150: inline pose block passed to WorldEvt_Update_0016 */
    u32 flags_2a4;           /* 0x2A4: actor auxiliary flags (bit 0x20 cleared on partner done) */
} PlayerMoveActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, desc) == 0x14, "PlayerMoveActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, status_flags) == 0xE0, "PlayerMoveActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, anim_time_e4) == 0xE4, "PlayerMoveActor anim_time_e4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, anim_id_e8) == 0xE8, "PlayerMoveActor anim_id_e8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, anim_len_ec) == 0xEC, "PlayerMoveActor anim_len_ec mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, inline_pose) == 0x150, "PlayerMoveActor inline_pose mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, flags_2a4) == 0x2A4, "PlayerMoveActor flags_2a4 mismatch");
#endif

/* Per-actor movement/pose state block passed as p2. */
typedef struct PlayerMoveState {
    u32 state_flags;                  /* 0x00: movement/pose state bitflags */
    u8 pad_04[0x31];             /* 0x04: unreferenced padding */
    s8 blend_flag_35;                 /* 0x35: blend reset sentinel */
    u8 pad_36[0x2E];             /* 0x36: unreferenced padding */
    f32 timer_64;                     /* 0x64: countdown/elapsed state timer */
    u8 pad_68[0x1C];             /* 0x68: unreferenced padding */
    void *target_entity_84;           /* 0x84: tracked target entity handle */
    u8 pad_88[0x44];             /* 0x88: unreferenced padding */
    u16 anim_tag_cc;                  /* 0xCC: animation tag value */
    u8 pad_ce;                   /* 0xCE: unreferenced padding */
    s8 anim_done_flag;                /* 0xCF: non-zero when current sequence finishes */
    u8 chance_weight_d0;              /* 0xD0: byte weight scaled to [100, 500] / 10000 */
    u8 pad_d1[0x53];             /* 0xD1: unreferenced padding */
    PlayerMoveActor *partner_actor_124; /* 0x124: linked partner actor cleared on completion */
    u8 pad_128[0x1B];            /* 0x128: unreferenced padding */
    s8 sub_mode_143;                  /* 0x143: movement sub-mode selector (0..2) */
} PlayerMoveState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveState, state_flags) == 0x00, "PlayerMoveState state_flags mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, blend_flag_35) == 0x35, "PlayerMoveState blend_flag_35 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, timer_64) == 0x64, "PlayerMoveState timer_64 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, target_entity_84) == 0x84, "PlayerMoveState target_entity_84 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, anim_tag_cc) == 0xCC, "PlayerMoveState anim_tag_cc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, anim_done_flag) == 0xCF, "PlayerMoveState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, chance_weight_d0) == 0xD0, "PlayerMoveState chance_weight_d0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, partner_actor_124) == 0x124, "PlayerMoveState partner_actor_124 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, sub_mode_143) == 0x143, "PlayerMoveState sub_mode_143 mismatch");
#endif

/* Single target/sense block (0x44 bytes) populated by WorldEvt_Update_0036. */
typedef struct PlayerMoveSenseBlock {
    s32 mode;             /* 0x00: sense result mode */
    void *entity;         /* 0x04: detected entity handle */
    f32 angle;            /* 0x08: target yaw/angle delta */
    u8 pad_0c[0x38]; /* 0x0C: unreferenced padding */
} PlayerMoveSenseBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerMoveSenseBlock) == 0x44, "PlayerMoveSenseBlock size mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSenseBlock, angle) == 0x08, "PlayerMoveSenseBlock angle mismatch");
#endif

/* Paired sense result buffer (0x88 bytes) passed to WorldEvt_Update_0036. */
typedef struct PlayerMoveSensePair {
    PlayerMoveSenseBlock primary;   /* 0x00: primary sensor result */
    PlayerMoveSenseBlock secondary; /* 0x44: secondary sensor result */
} PlayerMoveSensePair;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerMoveSensePair) == 0x88, "PlayerMoveSensePair size mismatch");
#endif

#endif /* PLAYER_TURN_TRACKING_PARTNER_SYNC_H */
