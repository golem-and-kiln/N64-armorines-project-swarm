#ifndef PLAYER_MOVEMENT_PART15_H
#define PLAYER_MOVEMENT_PART15_H

#include "common.h"

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerMoveFrameTiming {
    u32 word_00;    /* TODO: identify header word at 0x00 */
    f32 frame_step; /* 0x04: per-frame delta time */
} PlayerMoveFrameTiming;

STATIC_ASSERT(offsetof(PlayerMoveFrameTiming, frame_step) == 0x04, "PlayerMoveFrameTiming frame_step mismatch");

/* Actor descriptor block referenced from PlayerMoveActor::desc (0x14). */
typedef struct PlayerMoveDesc {
    u8 reserved_00[0x6C]; /* TODO: identify fields 0x00-0x6B */
    f32 turn_rate_6c;     /* 0x6C: base angular turn rate */
    u8 reserved_70[0x1C]; /* TODO: identify fields 0x70-0x8B */
    u16 mode_mask_8c;     /* 0x8C: 5-bit-per-mode mask checked per sub_mode_143 */
} PlayerMoveDesc;

STATIC_ASSERT(offsetof(PlayerMoveDesc, turn_rate_6c) == 0x6C, "PlayerMoveDesc turn_rate_6c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, mode_mask_8c) == 0x8C, "PlayerMoveDesc mode_mask_8c mismatch");

/* Actor instance fields accessed by player_movement_part15 update handlers. */
typedef struct PlayerMoveActor {
    u8 reserved_00[0x14];    /* TODO: identify fields 0x00-0x13 */
    PlayerMoveDesc *desc;    /* 0x14: pointer to actor movement descriptor */
    u8 reserved_18[0xC8];    /* TODO: identify fields 0x18-0xDF */
    u32 status_flags;        /* 0xE0: actor status bitflags */
    f32 anim_time_e4;        /* 0xE4: current animation time/progress; TODO: confirm unit */
    s16 anim_id_e8;          /* 0xE8: active animation ID matched against RenderMesh_Update_0021 */
    u16 reserved_ea;         /* TODO: identify halfword at 0xEA */
    s16 anim_len_ec;         /* 0xEC: animation frame count/duration; TODO: confirm unit */
    u8 reserved_ee[0x62];    /* TODO: identify fields 0xEE-0x14F */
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
    u8 reserved_04[0x31];             /* TODO: identify fields 0x04-0x34 */
    s8 blend_flag_35;                 /* 0x35: blend reset sentinel */
    u8 reserved_36[0x2E];             /* TODO: identify fields 0x36-0x63 */
    f32 timer_64;                     /* 0x64: countdown/elapsed state timer */
    u8 reserved_68[0x1C];             /* TODO: identify fields 0x68-0x83 */
    void *target_entity_84;           /* 0x84: tracked target entity handle */
    u8 reserved_88[0x44];             /* TODO: identify fields 0x88-0xCB */
    u16 anim_tag_cc;                  /* 0xCC: animation tag value */
    u8 reserved_ce;                   /* TODO: identify byte at 0xCE */
    s8 anim_done_flag;                /* 0xCF: non-zero when current sequence finishes */
    u8 chance_weight_d0;              /* 0xD0: byte weight scaled to [100, 500] / 10000 */
    u8 reserved_d1[0x53];             /* TODO: identify fields 0xD1-0x123 */
    PlayerMoveActor *partner_actor_124; /* 0x124: linked partner actor cleared on completion */
    u8 reserved_128[0x1B];            /* TODO: identify fields 0x128-0x142 */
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
    u8 reserved_0c[0x38]; /* TODO: identify fields 0x0C-0x43 */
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

#endif /* PLAYER_MOVEMENT_PART15_H */
