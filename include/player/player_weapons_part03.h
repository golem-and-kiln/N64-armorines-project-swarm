#ifndef PLAYER_WEAPONS_PART03_H
#define PLAYER_WEAPONS_PART03_H

#include "common.h"

/* Scalar f32 overlay for globals declared as u8[0x400] in swarm_globals.h. */
typedef struct PlayerWepScalarF32 {
    f32 value;
} PlayerWepScalarF32;

/* 20-byte world event packet initialized via WorldEvt_Get_0026. */
typedef struct PlayerWepWorldEvent {
    u32 words[5];
} PlayerWepWorldEvent;

STATIC_ASSERT(sizeof(PlayerWepWorldEvent) == 0x14U, "PlayerWepWorldEvent size mismatch");

/* Event descriptor passed as p3 to PlayerWep_Update_0035. */
typedef struct PlayerWepEventConfig {
    u8 reserved_00[0x0C]; /* TODO: identify fields 0x00-0x0B */
    u16 event_type_0c;    /* 0x0C: event type code passed to WorldEvt_Get_0026 */
} PlayerWepEventConfig;

STATIC_ASSERT(offsetof(PlayerWepEventConfig, event_type_0c) == 0x0CU, "PlayerWepEventConfig event_type_0c mismatch");

/* Scene animation playback cursor embedded at offset 0x98 of PlayerWepState. */
typedef struct PlayerWepAnimState {
    s8 mode;
    u8 sub_id;
    s16 frame;
    s16 prev_frame;
} PlayerWepAnimState;

STATIC_ASSERT(sizeof(PlayerWepAnimState) == 0x06U, "PlayerWepAnimState size mismatch");

/* Actor descriptor block referenced from PlayerWepActor::desc (0x14). */
typedef struct PlayerWepDesc {
    u32 kind_id;          /* 0x00: actor kind identifier (5 checked in Update_0039) */
    u8 reserved_04[0x18]; /* TODO: identify fields 0x04-0x1B */
    void *field_1c;       /* 0x1C: handle/value returned by PlayerWep_Get_0040 */
    u8 reserved_20[0x4C]; /* TODO: identify fields 0x20-0x6B */
    f32 turn_rate_6c;     /* 0x6C: base angular turn rate */
} PlayerWepDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepDesc, field_1c) == 0x1CU, "PlayerWepDesc field_1c mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, turn_rate_6c) == 0x6CU, "PlayerWepDesc turn_rate_6c mismatch");
#endif

typedef struct PlayerWepActor PlayerWepActor;

/* Per-actor weapon/pose state block passed as p2 (0x154 bytes when inline at actor+0x150). */
typedef struct PlayerWepState {
    u32 state_flags;                 /* 0x00: pose/weapon state bitflags */
    s32 slot_04;                     /* 0x04: active state/partner slot word */
    u8 reserved_08[0x2C];            /* TODO: identify fields 0x08-0x33 */
    u8 state_34;                     /* 0x34: weapon/pose state code */
    u8 reserved_35[0x02];            /* TODO: identify fields 0x35-0x36 */
    s8 field_37;                     /* 0x37: step completion/reset flag */
    u8 reserved_38[0x04];            /* TODO: identify fields 0x38-0x3B */
    u32 flags_3c;                    /* 0x3C: auxiliary pose bitflags */
    f32 timer_40;                    /* 0x40: secondary state timer */
    u8 reserved_44[0x20];            /* TODO: identify fields 0x44-0x63 */
    f32 timer_64;                    /* 0x64: primary phase/countdown timer */
    u8 reserved_68[0x1C];            /* TODO: identify fields 0x68-0x83 */
    void *target_entity_84;          /* 0x84: tracked target entity handle */
    u32 reserved_88;                 /* TODO: identify word at 0x88 */
    PlayerWepActor *detected_actor_8c; /* 0x8C: candidate partner actor handle */
    u8 reserved_90[0x08];            /* TODO: identify fields 0x90-0x97 */
    PlayerWepAnimState anim_ctrl_98; /* 0x98: embedded animation playback state */
    u8 reserved_9e[0x2E];            /* TODO: identify fields 0x9E-0xCB */
    u16 anim_tag_cc;                 /* 0xCC: animation tag value */
    u8 reserved_ce;                  /* TODO: identify byte at 0xCE */
    s8 anim_done_flag;               /* 0xCF: non-zero when sequence completes */
    u8 weight_d0;                    /* 0xD0: byte weight scaled to timer duration */
    u8 reserved_d1[0x53];            /* TODO: identify fields 0xD1-0x123 */
    PlayerWepActor *partner_actor_124; /* 0x124: linked partner actor handle */
    u8 reserved_128[0x08];           /* TODO: identify fields 0x128-0x12F */
    f32 timer_130;                   /* 0x130: computed timer duration */
    u8 reserved_134[0x0C];           /* TODO: identify fields 0x134-0x13F */
    u8 slot_140;                     /* 0x140: mode slot byte 0 */
    u8 slot_141;                     /* 0x141: mode slot byte 1 */
    u8 slot_142;                     /* 0x142: mode slot byte 2 */
    u8 reserved_143[0x11];           /* TODO: identify fields 0x143-0x153 */
} PlayerWepState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerWepState) == 0x154U, "PlayerWepState size mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, flags_3c) == 0x3CU, "PlayerWepState flags_3c mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_40) == 0x40U, "PlayerWepState timer_40 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_64) == 0x64U, "PlayerWepState timer_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, target_entity_84) == 0x84U, "PlayerWepState target_entity_84 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, detected_actor_8c) == 0x8CU, "PlayerWepState detected_actor_8c mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, anim_ctrl_98) == 0x98U, "PlayerWepState anim_ctrl_98 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, anim_tag_cc) == 0xCCU, "PlayerWepState anim_tag_cc mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, anim_done_flag) == 0xCFU, "PlayerWepState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, weight_d0) == 0xD0U, "PlayerWepState weight_d0 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, partner_actor_124) == 0x124U, "PlayerWepState partner_actor_124 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_130) == 0x130U, "PlayerWepState timer_130 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_140) == 0x140U, "PlayerWepState slot_140 mismatch");
#endif

/* Actor instance fields accessed by player_weapons_part03 callbacks. */
struct PlayerWepActor {
    u8 reserved_00[0x14];      /* TODO: identify fields 0x00-0x13 */
    PlayerWepDesc *desc;       /* 0x14: pointer to weapon/actor descriptor */
    u8 reserved_18[0xAC];      /* TODO: identify fields 0x18-0xC3 */
    u16 type_id_c4;            /* 0xC4: actor/weapon subtype ID for dispatch */
    u8 reserved_c6[0x1A];      /* TODO: identify fields 0xC6-0xDF */
    u32 status_flags;          /* 0xE0: actor status bitflags */
    u8 reserved_e4[0x6C];      /* TODO: identify fields 0xE4-0x14F */
    PlayerWepState inline_pose; /* 0x150: inline pose state block */
    u32 flags_2a4;             /* 0x2A4: auxiliary partner/interaction flags */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepActor, desc) == 0x14U, "PlayerWepActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, type_id_c4) == 0xC4U, "PlayerWepActor type_id_c4 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, status_flags) == 0xE0U, "PlayerWepActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, inline_pose) == 0x150U, "PlayerWepActor inline_pose mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, flags_2a4) == 0x2A4U, "PlayerWepActor flags_2a4 mismatch");
#endif

/* Global actor pointer slot overlaid at gRenderState_0085. */
typedef struct PlayerWepActorSlot {
    PlayerWepActor *actor;
} PlayerWepActorSlot;

/* Single target/sense block (0x44 bytes) populated by WorldEvt_Update_0036. */
typedef struct PlayerWepSenseBlock {
    s32 mode;             /* 0x00: sense result mode */
    void *entity;         /* 0x04: detected entity handle */
    f32 angle;            /* 0x08: target yaw/angle delta */
    u8 reserved_0c[0x38]; /* TODO: identify fields 0x0C-0x43 */
} PlayerWepSenseBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerWepSenseBlock) == 0x44U, "PlayerWepSenseBlock size mismatch");
STATIC_ASSERT(offsetof(PlayerWepSenseBlock, angle) == 0x08U, "PlayerWepSenseBlock angle mismatch");
#endif

/* Paired sense result buffer (0x88 bytes) passed to WorldEvt_Update_0036. */
typedef struct PlayerWepSensePair {
    PlayerWepSenseBlock primary;   /* 0x00: primary sensor result */
    PlayerWepSenseBlock secondary; /* 0x44: secondary sensor result */
} PlayerWepSensePair;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerWepSensePair) == 0x88U, "PlayerWepSensePair size mismatch");
#endif

#endif /* PLAYER_WEAPONS_PART03_H */
