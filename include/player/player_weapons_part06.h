#ifndef PLAYER_WEAPONS_PART06_H
#define PLAYER_WEAPONS_PART06_H

#include "common.h"
#include "types/swarm_structs.h"

/* Scalar u32 slot overlay for globals declared as u8[0x400] in swarm_globals.h. */
typedef struct PlayerWepWordSlot {
    u32 value;
} PlayerWepWordSlot;

/* Scalar f32 slot overlay for globals declared as u8[0x400] in swarm_globals.h. */
typedef struct PlayerWepScalarF32 {
    f32 value;
} PlayerWepScalarF32;

/* Global player input/status table overlaid at gPlayerState_0105. */
typedef struct PlayerWepInputState {
    u16 slot_00;          /* 0x00: active trigger halfword 0 */
    u16 reserved_02[2];   /* TODO: identify halfwords 0x02-0x05 */
    u16 slot_06;          /* 0x06: active trigger halfword 1 */
    u16 reserved_08[2];   /* TODO: identify halfwords 0x08-0x0B */
    u16 slot_0c;          /* 0x0C: active trigger halfword 2 */
} PlayerWepInputState;

STATIC_ASSERT(offsetof(PlayerWepInputState, slot_00) == 0x00U, "PlayerWepInputState slot_00 mismatch");
STATIC_ASSERT(offsetof(PlayerWepInputState, slot_06) == 0x06U, "PlayerWepInputState slot_06 mismatch");
STATIC_ASSERT(offsetof(PlayerWepInputState, slot_0c) == 0x0CU, "PlayerWepInputState slot_0c mismatch");

/* Actor descriptor block referenced by PlayerWepActor::desc (0x14). */
typedef struct PlayerWepDesc {
    u8 reserved_00[0x14]; /* TODO: identify fields 0x00-0x13 */
    u32 flags_14;         /* 0x14: descriptor capability bitflags (0x20 skips grid update) */
    u8 reserved_18[0x54]; /* TODO: identify fields 0x18-0x6B */
    f32 turn_rate_6c;     /* 0x6C: base angular turn rate */
    u8 reserved_70[0x10]; /* TODO: identify fields 0x70-0x7F */
    s16 slot_80;          /* 0x80: signed halfword getter value */
    s16 slot_82;          /* 0x82: signed halfword getter value */
    s16 slot_84;          /* 0x84: signed halfword getter value */
} PlayerWepDesc;

STATIC_ASSERT(offsetof(PlayerWepDesc, flags_14) == 0x14U, "PlayerWepDesc flags_14 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, turn_rate_6c) == 0x6CU, "PlayerWepDesc turn_rate_6c mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, slot_80) == 0x80U, "PlayerWepDesc slot_80 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, slot_82) == 0x82U, "PlayerWepDesc slot_82 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, slot_84) == 0x84U, "PlayerWepDesc slot_84 mismatch");

/* Partner data sub-block referenced by PlayerWepPartnerActor::data_1bc (0x1BC). */
typedef struct PlayerWepPartnerData {
    u8 reserved_00[0x610]; /* TODO: identify fields 0x000-0x60F */
    s16 kind_610;          /* 0x610: partner kind code (0x1D -> evt 0x2D, 0x1E -> evt 0x2E) */
} PlayerWepPartnerData;

STATIC_ASSERT(offsetof(PlayerWepPartnerData, kind_610) == 0x610U, "PlayerWepPartnerData kind_610 mismatch");

/* Linked partner actor referenced by PlayerWepState::partner_actor_124 (0x124). */
typedef struct PlayerWepPartnerActor {
    u8 reserved_00[0x1BC];         /* TODO: identify fields 0x000-0x1BB */
    PlayerWepPartnerData *data_1bc; /* 0x1BC: partner data descriptor */
} PlayerWepPartnerActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepPartnerActor, data_1bc) == 0x1BCU, "PlayerWepPartnerActor data_1bc mismatch");
#endif

/* Actor instance fields accessed by player_weapons_part06 callbacks. */
typedef struct PlayerWepActor {
    u8 reserved_00[0x14]; /* TODO: identify fields 0x00-0x13 */
    PlayerWepDesc *desc;  /* 0x14: pointer to weapon/actor descriptor */
    u8 reserved_18[0xC8]; /* TODO: identify fields 0x18-0xDF */
    u32 status_flags;     /* 0xE0: actor status bitflags */
    u8 reserved_e4[0x36]; /* TODO: identify fields 0xE4-0x119 */
    u8 alpha_11a;         /* 0x11A: render opacity/fade byte */
} PlayerWepActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepActor, desc) == 0x14U, "PlayerWepActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, status_flags) == 0xE0U, "PlayerWepActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, alpha_11a) == 0x11AU, "PlayerWepActor alpha_11a mismatch");
#endif

/* Per-actor weapon/pose state block passed as p2. */
typedef struct PlayerWepState {
    u8 reserved_00[0x34];                 /* TODO: identify fields 0x00-0x33 */
    s8 state_34;                          /* 0x34: weapon/pose state code */
    s8 slot_35;                           /* 0x35: transition sub-state flag (-1 on match) */
    u8 reserved_36[0x0A];                 /* TODO: identify fields 0x36-0x3F */
    f32 timer_40;                         /* 0x40: elapsed state timer */
    u8 reserved_44[0x2C];                 /* TODO: identify fields 0x44-0x6F */
    u32 slot_70;                          /* 0x70: cleared auxiliary word 0 */
    u32 slot_74;                          /* 0x74: cleared auxiliary word 1 */
    u32 slot_78;                          /* 0x78: cleared auxiliary word 2 */
    u8 reserved_7c[0x08];                 /* TODO: identify fields 0x7C-0x83 */
    void *target_entity_84;               /* 0x84: tracked target entity handle */
    u8 reserved_88[0x47];                 /* TODO: identify fields 0x88-0xCE */
    s8 anim_done_flag;                    /* 0xCF: sequence completion flag / counter */
    u8 reserved_d0[0x08];                 /* TODO: identify fields 0xD0-0xD7 */
    f32 timer_d8;                         /* 0xD8: auxiliary countdown timer */
    u8 reserved_dc[0x28];                 /* TODO: identify fields 0xDC-0x103 */
    void *update_fn_104;                  /* 0x104: active render/update callback */
    u8 reserved_108[0x1C];                /* TODO: identify fields 0x108-0x123 */
    PlayerWepPartnerActor *partner_actor_124; /* 0x124: linked partner actor handle */
    u8 reserved_128[0x1C];                /* TODO: identify fields 0x128-0x143 */
    f32 timer_144;                        /* 0x144: fade/cloak effect timer */
} PlayerWepState;

STATIC_ASSERT(offsetof(PlayerWepState, state_34) == 0x34U, "PlayerWepState state_34 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_35) == 0x35U, "PlayerWepState slot_35 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_40) == 0x40U, "PlayerWepState timer_40 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_70) == 0x70U, "PlayerWepState slot_70 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_74) == 0x74U, "PlayerWepState slot_74 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_78) == 0x78U, "PlayerWepState slot_78 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepState, target_entity_84) == 0x84U, "PlayerWepState target_entity_84 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, anim_done_flag) == 0xCFU, "PlayerWepState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_d8) == 0xD8U, "PlayerWepState timer_d8 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, update_fn_104) == 0x104U, "PlayerWepState update_fn_104 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, partner_actor_124) == 0x124U, "PlayerWepState partner_actor_124 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_144) == 0x144U, "PlayerWepState timer_144 mismatch");
#endif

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

/* Target offset/distance summary (0x40 bytes) populated by WorldEvt_Update_0029. */
typedef struct PlayerWepTargetDelta {
    Vec3f delta_00;       /* 0x00: 3D delta to target */
    Vec3f dir_0c;         /* 0x0C: normalized 3D direction */
    f32 dist_18;          /* 0x18: 3D distance */
    Vec3f horiz_delta_1c; /* 0x1C: XZ horizontal delta */
    Vec3f horiz_dir_28;   /* 0x28: normalized XZ direction */
    f32 dist_2d_34;       /* 0x34: 2D horizontal distance */
    f32 height_diff_38;   /* 0x38: vertical offset difference */
    u32 reserved_3c;      /* TODO: alignment/unused word at 0x3C */
} PlayerWepTargetDelta;

STATIC_ASSERT(sizeof(PlayerWepTargetDelta) == 0x40U, "PlayerWepTargetDelta size mismatch");

#endif /* PLAYER_WEAPONS_PART06_H */
