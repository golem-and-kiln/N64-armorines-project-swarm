#ifndef PLAYER_WEAPONS_PART10_H
#define PLAYER_WEAPONS_PART10_H

#include "common.h"

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerWepFrameTiming {
    u32 word_00;    /* TODO: identify header word at 0x00 */
    f32 frame_step; /* 0x04: per-frame delta time */
} PlayerWepFrameTiming;

STATIC_ASSERT(offsetof(PlayerWepFrameTiming, frame_step) == 0x04U, "PlayerWepFrameTiming frame_step mismatch");

/* Weapon/action configuration block embedded at offset 0x14 of PlayerWepDesc. */
typedef struct PlayerWepActionConfig {
    u32 reserved_00[9]; /* TODO: identify fields 0x00-0x23 */
    u32 flags_24;       /* 0x24: weapon/event gate flags (offset 0x38 from PlayerWepDesc) */
    u32 reserved_28[4]; /* TODO: identify fields 0x28-0x37 */
    f32 duration_38;    /* 0x38: progress normalization duration */
    u32 reserved_3c[4]; /* TODO: identify fields 0x3C-0x4B */
    f32 threshold_4c;   /* 0x4C: primary timer threshold */
    f32 threshold_50;   /* 0x50: secondary timer threshold */
} PlayerWepActionConfig;

STATIC_ASSERT(offsetof(PlayerWepActionConfig, flags_24) == 0x24U, "PlayerWepActionConfig flags_24 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, duration_38) == 0x38U, "PlayerWepActionConfig duration_38 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, threshold_4c) == 0x4CU, "PlayerWepActionConfig threshold_4c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, threshold_50) == 0x50U, "PlayerWepActionConfig threshold_50 mismatch");

/* Actor descriptor block referenced from PlayerWepActor::desc (0x14). */
typedef struct PlayerWepDesc {
    u32 reserved_00[5];           /* TODO: identify fields 0x00-0x13 */
    PlayerWepActionConfig config; /* 0x14: embedded action configuration block */
} PlayerWepDesc;

STATIC_ASSERT(offsetof(PlayerWepDesc, config) == 0x14U, "PlayerWepDesc config mismatch");

/* Actor instance fields accessed by player_weapons_part10 callbacks. */
typedef struct PlayerWepActor {
    u32 reserved_00[5];        /* TODO: identify fields 0x00-0x13 */
    const PlayerWepDesc *desc; /* 0x14: actor weapon/action descriptor */
    u32 reserved_18[50];       /* TODO: identify fields 0x18-0xDF */
    u32 status_flags;          /* 0xE0: actor status bitflags */
} PlayerWepActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepActor, desc) == 0x14U, "PlayerWepActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, status_flags) == 0xE0U, "PlayerWepActor status_flags mismatch");
#endif

/* Per-actor weapon/pose state block passed as p2. */
typedef struct PlayerWepState {
    u32 state_flags;    /* 0x00: active state bitflags */
    u32 reserved_04[15]; /* TODO: identify fields 0x04-0x3F */
    f32 timer_40;       /* 0x40: elapsed hold/charge timer */
    u32 reserved_44[8]; /* TODO: identify fields 0x44-0x63 */
    f32 progress_64;    /* 0x64: normalized transition progress [0, 1] */
    u32 reserved_68[12]; /* TODO: identify fields 0x68-0x97 */
    s8 mode_98;         /* 0x98: sub-mode selector (1 selects alternate event) */
} PlayerWepState;

STATIC_ASSERT(offsetof(PlayerWepState, state_flags) == 0x00U, "PlayerWepState state_flags mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_40) == 0x40U, "PlayerWepState timer_40 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, progress_64) == 0x64U, "PlayerWepState progress_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, mode_98) == 0x98U, "PlayerWepState mode_98 mismatch");

/* Render-set toggle descriptor passed to PlayerWep_Update_0156 and PlayerWep_Update_0158. */
typedef struct PlayerWepRenderSlot {
    u32 reserved_00;    /* TODO: identify word at 0x00 */
    u16 bit_index;      /* 0x04: render-set bit index */
    u16 reserved_06[2]; /* TODO: identify halfwords at 0x06-0x09 */
    u16 group_index;    /* 0x0A: render-set group index */
} PlayerWepRenderSlot;

STATIC_ASSERT(offsetof(PlayerWepRenderSlot, bit_index) == 0x04U, "PlayerWepRenderSlot bit_index mismatch");
STATIC_ASSERT(offsetof(PlayerWepRenderSlot, group_index) == 0x0AU, "PlayerWepRenderSlot group_index mismatch");

#endif /* PLAYER_WEAPONS_PART10_H */
