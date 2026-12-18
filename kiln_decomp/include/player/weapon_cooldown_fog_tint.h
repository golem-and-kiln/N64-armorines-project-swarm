#ifndef PLAYER_WEAPON_COOLDOWN_FOG_TINT_H
#define PLAYER_WEAPON_COOLDOWN_FOG_TINT_H

#include "common.h"

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerWepFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;  /* 0x04: per-frame delta time */
} PlayerWepFrameTiming;

STATIC_ASSERT(offsetof(PlayerWepFrameTiming, frame_step) == 0x04U, "PlayerWepFrameTiming frame_step mismatch");

/* Fog/tint color state rooted at kBootTable_0018. */
typedef struct PlayerWepFogColorState {
    u32 active; /* 0x00: fog/tint mode flags */
    f32 red;    /* 0x04: red tint component */
    f32 green;  /* 0x08: green tint component */
    f32 blue;   /* 0x0C: blue tint component */
} PlayerWepFogColorState;

STATIC_ASSERT(offsetof(PlayerWepFogColorState, active) == 0x00U, "PlayerWepFogColorState active mismatch");
STATIC_ASSERT(offsetof(PlayerWepFogColorState, red) == 0x04U, "PlayerWepFogColorState red mismatch");
STATIC_ASSERT(offsetof(PlayerWepFogColorState, green) == 0x08U, "PlayerWepFogColorState green mismatch");
STATIC_ASSERT(offsetof(PlayerWepFogColorState, blue) == 0x0CU, "PlayerWepFogColorState blue mismatch");

/* Fog/tint scalar parameters rooted at kBootTable_0020. */
typedef struct PlayerWepFogParams {
    f32 intensity; /* 0x00: tint intensity */
    f32 alpha;     /* 0x04: tint alpha */
} PlayerWepFogParams;

STATIC_ASSERT(offsetof(PlayerWepFogParams, intensity) == 0x00U, "PlayerWepFogParams intensity mismatch");
STATIC_ASSERT(offsetof(PlayerWepFogParams, alpha) == 0x04U, "PlayerWepFogParams alpha mismatch");

/* Current double-buffered frame index overlaid at kBootTable_0027. */
typedef struct PlayerWepFrameIndex {
    s32 index; /* 0x00: active frame buffer index (0 or 1) */
} PlayerWepFrameIndex;

/* Opaque target descriptor pointer placeholder for integer-address conversion. */
typedef struct PlayerWepTargetDesc {
    u32 pad_00; /* 0x00: unreferenced padding */
} PlayerWepTargetDesc;

/* Per-frame lighting slot stored inline on PlayerWepActor at 0x120 (0x18-byte stride). */
typedef struct PlayerWepLightSlot {
    u8 pad_00[0x18]; /* 0x00: unreferenced padding */
} PlayerWepLightSlot;

STATIC_ASSERT(sizeof(PlayerWepLightSlot) == 0x18U, "PlayerWepLightSlot size mismatch");

/* Event/render descriptor passed as third argument to mesh render callbacks. */
typedef struct PlayerWepEventDesc {
    u8 pad_00[0x0C];  /* 0x00: unreferenced padding */
    void *model_handle_0c; /* 0x0C: model handle passed to CoreCtx_Update_0008 */
    u8 pad_10[0x0B];  /* 0x10: unreferenced padding */
    s8 group_idx_1b;       /* 0x1B: mesh group index passed to CoreCtx_Update_0008 */
} PlayerWepEventDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepEventDesc, model_handle_0c) == 0x0CU, "PlayerWepEventDesc model_handle_0c mismatch");
STATIC_ASSERT(offsetof(PlayerWepEventDesc, group_idx_1b) == 0x1BU, "PlayerWepEventDesc group_idx_1b mismatch");
#endif

/* Actor descriptor block referenced from PlayerWepActor::desc (0x14). */
typedef struct PlayerWepDesc {
    u32 kind_id;          /* 0x00: actor kind identifier (1 checked in Update_0030) */
    u8 pad_04[0x10]; /* 0x04: unreferenced padding */
    u32 flags_14;         /* 0x14: descriptor capability flags (bit 5 skips grid update) */
    u8 pad_18[0x08]; /* 0x18: unreferenced padding */
    s32 evt_flags_20;     /* 0x20: event bitmask forwarded to WorldEvt_Update_0041 */
    u8 pad_24[0x48]; /* 0x24: unreferenced padding */
    f32 turn_rate_6c;     /* 0x6C: base angular turn rate */
    u8 pad_70[0x1C]; /* 0x70: unreferenced padding */
    u16 flags_8c;         /* 0x8C: per-submode 5-bit attack enable mask */
} PlayerWepDesc;

STATIC_ASSERT(offsetof(PlayerWepDesc, kind_id) == 0x00U, "PlayerWepDesc kind_id mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, flags_14) == 0x14U, "PlayerWepDesc flags_14 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, evt_flags_20) == 0x20U, "PlayerWepDesc evt_flags_20 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, turn_rate_6c) == 0x6CU, "PlayerWepDesc turn_rate_6c mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, flags_8c) == 0x8CU, "PlayerWepDesc flags_8c mismatch");

/* Shared storage at pose offset 0x148 (timer in Update_0025, integer count in Update_0023). */
typedef union PlayerWepSlot148 {
    f32 timer; /* 0x148: secondary countdown timer */
    s32 count; /* 0x148 (actor 0x298): active count thresholded in Update_0023 */
} PlayerWepSlot148;

STATIC_ASSERT(sizeof(PlayerWepSlot148) == 0x04U, "PlayerWepSlot148 size mismatch");

/* Per-actor weapon/pose state block passed as p2 (0x154 bytes when inline at actor+0x150). */
typedef struct PlayerWepState {
    u32 state_flags;          /* 0x00: pose/weapon state bitflags */
    s32 slot_04;              /* 0x04: active state slot word */
    u8 pad_08[0x2C];     /* 0x08: unreferenced padding */
    s8 state_34;              /* 0x34: weapon/pose state code */
    u8 pad_35[0x0B];     /* 0x35: unreferenced padding */
    f32 timer_40;             /* 0x40: secondary state timer */
    u8 pad_44[0x40];     /* 0x44: unreferenced padding */
    void *target_entity_84;   /* 0x84: tracked target entity handle */
    u8 pad_88[0x48];     /* 0x88: unreferenced padding */
    u8 weight_d0;             /* 0xD0: byte weight scaled to chance or range */
    u8 pad_d1[0x63];     /* 0xD1: unreferenced padding */
    f32 timer_134;            /* 0x134: attack cooldown timer */
    u8 pad_138[0x08];    /* 0x138: unreferenced padding */
    s8 slot_bytes_140[3];     /* 0x140: per-submode state byte array (actor 0x290..0x292) */
    s8 sub_mode_143;          /* 0x143: active sub-mode index (0..2, actor 0x293) */
    f32 timer_144;            /* 0x144: primary countdown timer */
    PlayerWepSlot148 slot_148;/* 0x148: secondary timer / inline counter (actor 0x298) */
    u8 pad_14c[0x08];    /* 0x14C: unreferenced padding */
} PlayerWepState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerWepState) == 0x154U, "PlayerWepState size mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, state_flags) == 0x00U, "PlayerWepState state_flags mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_04) == 0x04U, "PlayerWepState slot_04 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, state_34) == 0x34U, "PlayerWepState state_34 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_40) == 0x40U, "PlayerWepState timer_40 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, target_entity_84) == 0x84U, "PlayerWepState target_entity_84 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, weight_d0) == 0xD0U, "PlayerWepState weight_d0 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_134) == 0x134U, "PlayerWepState timer_134 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_bytes_140) == 0x140U, "PlayerWepState slot_bytes_140 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, sub_mode_143) == 0x143U, "PlayerWepState sub_mode_143 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_144) == 0x144U, "PlayerWepState timer_144 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_148) == 0x148U, "PlayerWepState slot_148 mismatch");
#endif

/* Actor instance fields accessed by weapon_cooldown_fog_tint callbacks. */
typedef struct PlayerWepActor {
    u8 pad_00[0x10];               /* 0x00: unreferenced padding */
    void *parent_10;                    /* 0x10: parent/target handle for secondary dispatch */
    PlayerWepDesc *desc;                /* 0x14: pointer to weapon/actor descriptor */
    u8 pad_18[0x8C];               /* 0x18: unreferenced padding */
    s32 mtx_addr;                       /* 0xA4: model transform matrix address */
    u8 pad_a8[0x38];               /* 0xA8: unreferenced padding */
    u32 status_flags;                   /* 0xE0: actor status bitflags */
    u8 pad_e4[0x3C];               /* 0xE4: unreferenced padding */
    PlayerWepLightSlot frame_lights[2]; /* 0x120: double-buffered lighting slots */
    PlayerWepState inline_pose;         /* 0x150: inline pose state block */
    u32 flags_2a4;                      /* 0x2A4: auxiliary interaction flags */
} PlayerWepActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepActor, parent_10) == 0x10U, "PlayerWepActor parent_10 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, desc) == 0x14U, "PlayerWepActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, mtx_addr) == 0xA4U, "PlayerWepActor mtx_addr mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, status_flags) == 0xE0U, "PlayerWepActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, frame_lights) == 0x120U, "PlayerWepActor frame_lights mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, inline_pose) == 0x150U, "PlayerWepActor inline_pose mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, flags_2a4) == 0x2A4U, "PlayerWepActor flags_2a4 mismatch");
#endif

#endif /* PLAYER_WEAPON_COOLDOWN_FOG_TINT_H */
