#ifndef PLAYER_ACTION_TIMED_EVENT_GATING_H
#define PLAYER_ACTION_TIMED_EVENT_GATING_H

#include "common.h"

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerWepFrameTiming {
    u32 pad_00;    /* 0x00: unreferenced padding */
    f32 frame_step; /* 0x04: per-frame delta time */
} PlayerWepFrameTiming;

STATIC_ASSERT(offsetof(PlayerWepFrameTiming, frame_step) == 0x04U, "PlayerWepFrameTiming frame_step mismatch");

/* Weapon/action configuration block embedded at offset 0x14 of PlayerWepDesc. */
typedef struct PlayerWepActionConfig {
    u32 pad_00[9]; /* 0x00: unreferenced padding */
    u32 flags_24;       /* 0x24: weapon/event gate flags (offset 0x38 from PlayerWepDesc) */
    u32 pad_28[4]; /* 0x28: unreferenced padding */
    f32 duration_38;    /* 0x38: progress normalization duration */
    u32 pad_3c[4]; /* 0x3C: unreferenced padding */
    f32 threshold_4c;   /* 0x4C: primary timer threshold */
    f32 threshold_50;   /* 0x50: secondary timer threshold */
} PlayerWepActionConfig;

STATIC_ASSERT(offsetof(PlayerWepActionConfig, flags_24) == 0x24U, "PlayerWepActionConfig flags_24 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, duration_38) == 0x38U, "PlayerWepActionConfig duration_38 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, threshold_4c) == 0x4CU, "PlayerWepActionConfig threshold_4c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, threshold_50) == 0x50U, "PlayerWepActionConfig threshold_50 mismatch");

/* Actor descriptor block referenced from PlayerWepActor::desc (0x14). */
typedef struct PlayerWepDesc {
    u32 pad_00[5];           /* 0x00: unreferenced padding */
    PlayerWepActionConfig config; /* 0x14: embedded action configuration block */
} PlayerWepDesc;

STATIC_ASSERT(offsetof(PlayerWepDesc, config) == 0x14U, "PlayerWepDesc config mismatch");

/* Actor instance fields accessed by action_timed_event_gating callbacks. */
typedef struct PlayerWepActor {
    u32 pad_00[5];        /* 0x00: unreferenced padding */
    const PlayerWepDesc *desc; /* 0x14: actor weapon/action descriptor */
    u32 pad_18[50];       /* 0x18: unreferenced padding */
    u32 status_flags;          /* 0xE0: actor status bitflags */
} PlayerWepActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepActor, desc) == 0x14U, "PlayerWepActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, status_flags) == 0xE0U, "PlayerWepActor status_flags mismatch");
#endif

/* Per-actor weapon/pose state block passed as p2. */
typedef struct PlayerWepState {
    u32 state_flags;    /* 0x00: active state bitflags */
    u32 pad_04[15]; /* 0x04: unreferenced padding */
    f32 timer_40;       /* 0x40: elapsed hold/charge timer */
    u32 pad_44[8]; /* 0x44: unreferenced padding */
    f32 progress_64;    /* 0x64: normalized transition progress [0, 1] */
    u32 pad_68[12]; /* 0x68: unreferenced padding */
    s8 mode_98;         /* 0x98: sub-mode selector (1 selects alternate event) */
} PlayerWepState;

STATIC_ASSERT(offsetof(PlayerWepState, state_flags) == 0x00U, "PlayerWepState state_flags mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_40) == 0x40U, "PlayerWepState timer_40 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, progress_64) == 0x64U, "PlayerWepState progress_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, mode_98) == 0x98U, "PlayerWepState mode_98 mismatch");

/* Render-set toggle descriptor passed to PlayerWep_Update_0156 and PlayerWep_Update_0158. */
typedef struct PlayerWepRenderSlot {
    u32 pad_00;    /* 0x00: unreferenced padding */
    u16 bit_index;      /* 0x04: render-set bit index */
    u16 pad_06[2]; /* 0x06: unreferenced padding */
    u16 group_index;    /* 0x0A: render-set group index */
} PlayerWepRenderSlot;

STATIC_ASSERT(offsetof(PlayerWepRenderSlot, bit_index) == 0x04U, "PlayerWepRenderSlot bit_index mismatch");
STATIC_ASSERT(offsetof(PlayerWepRenderSlot, group_index) == 0x0AU, "PlayerWepRenderSlot group_index mismatch");

#endif /* PLAYER_ACTION_TIMED_EVENT_GATING_H */
