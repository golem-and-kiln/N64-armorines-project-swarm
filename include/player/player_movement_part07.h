#ifndef PLAYER_MOVEMENT_PART07_H
#define PLAYER_MOVEMENT_PART07_H

#include "common.h"
#include "types/swarm_structs.h"

/* Scene registry header overlaid at gSceneRegistry. */
typedef struct PlayerMoveSceneRegistry {
    s32 mode; /* 0x00: active scene mode (4 skips weapon table reload when unchanged) */
} PlayerMoveSceneRegistry;

STATIC_ASSERT(offsetof(PlayerMoveSceneRegistry, mode) == 0x00U, "PlayerMoveSceneRegistry mode mismatch");

/* Minimal entity header read by tracked-slot position sync in Update_0102. */
typedef struct PlayerMoveTrackedEntity {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    Vec3f pos_04;    /* 0x04..0x0F: world position copied into tracked slot */
} PlayerMoveTrackedEntity;

STATIC_ASSERT(offsetof(PlayerMoveTrackedEntity, pos_04) == 0x04U, "PlayerMoveTrackedEntity pos_04 mismatch");

/* 28-byte slot entry in gPlayerState_0103 (4 slots total). */
typedef struct PlayerMoveTrackedSlot {
    u16 active_00;   /* 0x00: non-zero while slot is occupied */
    u16 reserved_02; /* TODO: identify halfword at 0x02-0x03 */
    Vec3f pos_04;    /* 0x04..0x0F: cached entity world position */
    s32 sector_10;   /* 0x10: world grid result from WorldGrid_Update_0018 */
    u32 reserved_14; /* TODO: identify word at 0x14-0x17 */
    void *entity_18; /* 0x18: tracked entity pointer (NULL when free) */
} PlayerMoveTrackedSlot;

STATIC_ASSERT(offsetof(PlayerMoveTrackedSlot, active_00) == 0x00U, "PlayerMoveTrackedSlot active_00 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveTrackedSlot, pos_04) == 0x04U, "PlayerMoveTrackedSlot pos_04 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveTrackedSlot, sector_10) == 0x10U, "PlayerMoveTrackedSlot sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerMoveTrackedSlot) == 0x1CU, "PlayerMoveTrackedSlot size mismatch");
STATIC_ASSERT(offsetof(PlayerMoveTrackedSlot, entity_18) == 0x18U, "PlayerMoveTrackedSlot entity_18 mismatch");
#endif

/* Weapon/item metadata descriptor referenced by kRenderTable_0017. */
typedef struct PlayerMoveItemDesc {
    u8 reserved_00[0x14];      /* TODO: identify fields 0x00-0x13 */
    u32 flags_14;              /* 0x14: item behavior bitflags (bit 0x4 enables Update_0110 check) */
    f32 speed_scale_18;        /* 0x18: rate multiplier scaled by 15.0f in Calc_0112 */
    u32 reserved_1c;           /* TODO: identify word at 0x1C-0x1F */
    const s16 *ammo_id_ptr_20; /* 0x20: optional pointer to ammo slot index */
    u8 reserved_24[0x1C];      /* TODO: identify fields 0x24-0x3F */
    void *slot_40;             /* 0x40: value/table pointer copied to PlayerMoveState::slot_2c */
    s32 slot_44;               /* 0x44: value copied to PlayerMoveState::slot_118 */
} PlayerMoveItemDesc;

STATIC_ASSERT(offsetof(PlayerMoveItemDesc, flags_14) == 0x14U, "PlayerMoveItemDesc flags_14 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, speed_scale_18) == 0x18U,
              "PlayerMoveItemDesc speed_scale_18 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, ammo_id_ptr_20) == 0x20U,
              "PlayerMoveItemDesc ammo_id_ptr_20 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, slot_40) == 0x40U, "PlayerMoveItemDesc slot_40 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, slot_44) == 0x44U, "PlayerMoveItemDesc slot_44 mismatch");
#endif

/* Sub-info descriptor block pointed to by PlayerMoveSubActor::sub_info_570. */
typedef struct PlayerMoveSubInfo {
    u8 reserved_00[0x40]; /* TODO: identify fields 0x00-0x3F */
    u8 flag_40;           /* 0x40: non-zero selects default done event in Update_0110 */
} PlayerMoveSubInfo;

STATIC_ASSERT(offsetof(PlayerMoveSubInfo, flag_40) == 0x40U, "PlayerMoveSubInfo flag_40 mismatch");

/* Sub-actor instance referenced by PlayerMoveActor::sub_actor_1bc. */
typedef struct PlayerMoveSubActor {
    u8 reserved_00[0x10];            /* TODO: identify fields 0x000-0x00F */
    s32 target_id_10;                /* 0x010: identifier queried in Update_0111 */
    u8 reserved_14[0x55C];           /* TODO: identify fields 0x014-0x56F */
    PlayerMoveSubInfo *sub_info_570; /* 0x570: pointer to actor sub-info descriptor */
    u8 reserved_574[0x4C];           /* TODO: identify fields 0x574-0x5BF */
    s16 weapon_slot_5c0;             /* 0x5C0: active weapon slot index */
    u8 reserved_5c2[0xAA];           /* TODO: identify fields 0x5C2-0x66B */
    u32 flags_66c;                   /* 0x66C: actor bitflags (0x2000 enables special event check) */
    u8 reserved_670[0xAC];           /* TODO: identify fields 0x670-0x71B */
    s16 equipped_weapon_71c;         /* 0x71C: pending/equipped weapon slot index */
    u8 reserved_71e[0x16];           /* TODO: identify fields 0x71E-0x733 */
    s32 slot_734;                    /* 0x734: set to 1 in Update_0110 */
    s32 slot_738;                    /* 0x738: cleared to 0 in Update_0110 */
    u32 reserved_73c;                /* TODO: identify word at 0x73C-0x73F */
    s32 slot_740;                    /* 0x740: cleared to 0 in Update_0110 */
} PlayerMoveSubActor;

STATIC_ASSERT(offsetof(PlayerMoveSubActor, target_id_10) == 0x10U, "PlayerMoveSubActor target_id_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveSubActor, sub_info_570) == 0x570U,
              "PlayerMoveSubActor sub_info_570 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, weapon_slot_5c0) == 0x5C0U,
              "PlayerMoveSubActor weapon_slot_5c0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, flags_66c) == 0x66CU, "PlayerMoveSubActor flags_66c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, equipped_weapon_71c) == 0x71CU,
              "PlayerMoveSubActor equipped_weapon_71c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, slot_734) == 0x734U, "PlayerMoveSubActor slot_734 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, slot_738) == 0x738U, "PlayerMoveSubActor slot_738 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, slot_740) == 0x740U, "PlayerMoveSubActor slot_740 mismatch");
#endif

/* Outer player/actor handle containing sub-actor pointer at 0x1BC. */
typedef struct PlayerMoveActor {
    u8 reserved_00[0x1BC];             /* TODO: identify fields 0x000-0x1BB */
    PlayerMoveSubActor *sub_actor_1bc; /* 0x1BC: inner actor state block */
} PlayerMoveActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, sub_actor_1bc) == 0x1BCU, "PlayerMoveActor sub_actor_1bc mismatch");
#endif

/* Per-actor movement/pose state block passed as p2 to movement callbacks. */
typedef struct PlayerMoveState {
    u8 reserved_00[0x2C];                 /* TODO: identify fields 0x00-0x2B */
    void *slot_2c;                        /* 0x2C: item metadata slot_40 or state table pointer */
    u8 reserved_30[0x9F];                 /* TODO: identify fields 0x30-0xCE */
    s8 anim_done_flag;                    /* 0xCF: non-zero when current sequence finishes */
    u8 reserved_d0[0x30];                 /* TODO: identify fields 0xD0-0xFF */
    void (*on_enter_100)(void *, void *); /* 0x100: state enter callback */
    s32 (*on_dispatch_104)(s32, s32, s32); /* 0x104: state dispatch callback */
    u8 reserved_108[0x10]; /* TODO: identify fields 0x108-0x117 */
    s32 slot_118;          /* 0x118: item metadata slot_44 copied on weapon change */
    s32 slot_11c;          /* 0x11C: cleared on weapon change, set to 1 in Calc_0112 */
    u32 reserved_120;      /* TODO: identify word at 0x120-0x123 */
    f32 scale_124;         /* 0x124: pose rate scale (initialized to 1.0f in Update_0108) */
    f32 timer_128;         /* 0x128: cleared on weapon change, scaled in Calc_0112 */
    u32 reserved_12c;      /* TODO: identify word at 0x12C-0x12F */
    s32 slot_130;          /* 0x130: cleared to 0 in Update_0108 */
    s32 slot_134;          /* 0x134: cleared to 0 in Update_0108 */
    s32 slot_138;          /* 0x138: cleared to 0 on weapon change / Update_0108 */
    s32 slot_13c;          /* 0x13C: cleared in Update_0108, set to 1 in Calc_0112 */
    s32 slot_140;          /* 0x140: cleared to 0 in Update_0108 */
} PlayerMoveState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveState, slot_2c) == 0x2CU, "PlayerMoveState slot_2c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, anim_done_flag) == 0xCFU, "PlayerMoveState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, on_enter_100) == 0x100U, "PlayerMoveState on_enter_100 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, on_dispatch_104) == 0x104U,
              "PlayerMoveState on_dispatch_104 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_118) == 0x118U, "PlayerMoveState slot_118 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_11c) == 0x11CU, "PlayerMoveState slot_11c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, scale_124) == 0x124U, "PlayerMoveState scale_124 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, timer_128) == 0x128U, "PlayerMoveState timer_128 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_130) == 0x130U, "PlayerMoveState slot_130 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_134) == 0x134U, "PlayerMoveState slot_134 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_138) == 0x138U, "PlayerMoveState slot_138 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_13c) == 0x13CU, "PlayerMoveState slot_13c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_140) == 0x140U, "PlayerMoveState slot_140 mismatch");
#endif

#endif /* PLAYER_MOVEMENT_PART07_H */
