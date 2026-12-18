#ifndef PLAYER_HOVER_BOBBING_RADIAL_FX_H
#define PLAYER_HOVER_BOBBING_RADIAL_FX_H

#include "common.h"
#include "types/swarm_structs.h"

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerWepFrameTiming {
    u32 pad_00;    /* 0x00: unreferenced padding */
    f32 frame_step; /* 0x04: per-frame delta time */
} PlayerWepFrameTiming;

STATIC_ASSERT(offsetof(PlayerWepFrameTiming, frame_step) == 0x04, "PlayerWepFrameTiming frame_step mismatch");

/* Auxiliary effect descriptor referenced by PlayerWepState::fx_owner_30 (0x30). */
typedef struct PlayerWepFxOwner {
    u32 pad_00[3]; /* 0x00: unreferenced padding */
    void *fx_config_0c; /* 0x0C: effect config passed to RenderFx_Update_0078 */
} PlayerWepFxOwner;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepFxOwner, fx_config_0c) == 0x0C, "PlayerWepFxOwner fx_config_0c mismatch");
#endif

/* Actor instance fields accessed by player weapon update callbacks. */
typedef struct PlayerWepActor {
    u32 pad_00;    /* 0x00: unreferenced padding */
    Vec3f pos;          /* 0x04: world-space position */
    u32 pad_10[2]; /* 0x10: unreferenced padding */
    Vec3f vel;          /* 0x18: world-space velocity */
} PlayerWepActor;

STATIC_ASSERT(offsetof(PlayerWepActor, pos) == 0x04, "PlayerWepActor pos mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, vel) == 0x18, "PlayerWepActor vel mismatch");

/* Per-actor weapon/pose state block passed as p2. */
typedef struct PlayerWepState {
    u8 pad_00[0x30];          /* 0x00: unreferenced padding */
    PlayerWepFxOwner *fx_owner_30; /* 0x30: effect owner descriptor */
    s8 state_34;                   /* 0x34: weapon/pose state code (0x3D checked) */
    u8 pad_35[0x1F];          /* 0x35: unreferenced padding */
    Vec3f saved_pos_54;            /* 0x54: cached actor world position */
    u32 pad_60;               /* 0x60: unreferenced padding */
    f32 phase_timer_64;            /* 0x64: bobbing phase timer in degrees */
    u8 pad_68[0x4C];          /* 0x68: unreferenced padding */
    Vec3f fx_origin_b4;            /* 0xB4: origin position for radial effect spawn */
    u8 pad_c0[0x0F];          /* 0xC0: unreferenced padding */
    s8 anim_done_flag;             /* 0xCF: non-zero (or >= 4) when sequence completes */
    u8 pad_d0[0x73];          /* 0xD0: unreferenced padding */
    s8 sub_mode_143;               /* 0x143: weapon sub-mode selector (0..2) */
    f32 rand_val_144;              /* 0x144: random parameter in [150.0, 300.0] */
    f32 rand_val_148;              /* 0x148: random parameter in [150.0, 300.0] */
} PlayerWepState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepState, fx_owner_30) == 0x30, "PlayerWepState fx_owner_30 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, state_34) == 0x34, "PlayerWepState state_34 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, saved_pos_54) == 0x54, "PlayerWepState saved_pos_54 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, phase_timer_64) == 0x64, "PlayerWepState phase_timer_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, fx_origin_b4) == 0xB4, "PlayerWepState fx_origin_b4 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, anim_done_flag) == 0xCF, "PlayerWepState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, sub_mode_143) == 0x143, "PlayerWepState sub_mode_143 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, rand_val_144) == 0x144, "PlayerWepState rand_val_144 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, rand_val_148) == 0x148, "PlayerWepState rand_val_148 mismatch");
#endif

/* Single target/sense block (0x44 bytes) populated by WorldEvt_Update_0036. */
typedef struct PlayerWepSenseBlock {
    s32 mode;             /* 0x00: sense result mode */
    void *entity;         /* 0x04: detected entity handle */
    f32 angle;            /* 0x08: target yaw/angle delta */
    Vec3f target_pos;     /* 0x0C: target world-space position */
    Vec3f target_vel;     /* 0x18: target velocity / vertical offset */
    u8 pad_24[0x20]; /* 0x24: unreferenced padding */
} PlayerWepSenseBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerWepSenseBlock) == 0x44, "PlayerWepSenseBlock size mismatch");
STATIC_ASSERT(offsetof(PlayerWepSenseBlock, target_pos) == 0x0C, "PlayerWepSenseBlock target_pos mismatch");
STATIC_ASSERT(offsetof(PlayerWepSenseBlock, target_vel) == 0x18, "PlayerWepSenseBlock target_vel mismatch");
#endif

/* Paired sense result buffer (0x88 bytes) passed to WorldEvt_Update_0036. */
typedef struct PlayerWepSensePair {
    PlayerWepSenseBlock primary;   /* 0x00: primary sensor result */
    PlayerWepSenseBlock secondary; /* 0x44: secondary sensor result */
} PlayerWepSensePair;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerWepSensePair) == 0x88, "PlayerWepSensePair size mismatch");
#endif

#endif /* PLAYER_HOVER_BOBBING_RADIAL_FX_H */
