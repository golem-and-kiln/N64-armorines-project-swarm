#ifndef PLAYER_MOVEMENT_PART08_H
#define PLAYER_MOVEMENT_PART08_H

#include "common.h"

/* Scene registry header overlaid at gSceneRegistry. */
typedef struct PlayerMoveSceneRegistry {
    s32 mode; /* 0x00: active scene mode (4 skips table reload when weapon unchanged) */
} PlayerMoveSceneRegistry;

STATIC_ASSERT(offsetof(PlayerMoveSceneRegistry, mode) == 0x00U, "PlayerMoveSceneRegistry mode mismatch");

/* 24-byte entry in kPlayerTable_0002 indexed by PlayerMoveSubActor::state_id_610. */
typedef struct PlayerMoveTableEntry {
    s16 kind_00;          /* 0x00: state category (1 and 0xA bypass update_0114 dispatch) */
    u8 reserved_02[0x16]; /* TODO: identify fields 0x02-0x17 */
} PlayerMoveTableEntry;

STATIC_ASSERT(sizeof(PlayerMoveTableEntry) == 0x18U, "PlayerMoveTableEntry size mismatch");
STATIC_ASSERT(offsetof(PlayerMoveTableEntry, kind_00) == 0x00U, "PlayerMoveTableEntry kind_00 mismatch");

/* Weapon/item metadata descriptor referenced by kRenderTable_0017. */
typedef struct PlayerMoveItemDesc {
    u8 reserved_00[0x20];       /* TODO: identify fields 0x00-0x1F */
    const s16 *ammo_id_ptr_20;  /* 0x20: optional pointer to ammo slot index */
    u8 reserved_24[0x1C];       /* TODO: identify fields 0x24-0x3F */
    s32 slot_40;                /* 0x40: value copied to PlayerMoveState::slot_2c */
    s32 slot_44;                /* 0x44: value copied to PlayerMoveState::slot_118 */
} PlayerMoveItemDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, ammo_id_ptr_20) == 0x20U,
              "PlayerMoveItemDesc ammo_id_ptr_20 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, slot_40) == 0x40U, "PlayerMoveItemDesc slot_40 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, slot_44) == 0x44U, "PlayerMoveItemDesc slot_44 mismatch");
#endif

/* Sub-state block referenced by PlayerMoveSubActor::sub_state_658. */
typedef struct PlayerMoveWeaponSubState {
    u8 reserved_00[0x160]; /* TODO: identify fields 0x000-0x15F */
    u32 slot_160;          /* 0x160: cleared to 0 on Update_0114 */
} PlayerMoveWeaponSubState;

STATIC_ASSERT(offsetof(PlayerMoveWeaponSubState, slot_160) == 0x160U,
              "PlayerMoveWeaponSubState slot_160 mismatch");

/* Sub-actor instance referenced by PlayerMoveActor::sub_actor_1bc. */
typedef struct PlayerMoveSubActor {
    u8 reserved_00[0x564];                    /* TODO: identify fields 0x000-0x563 */
    u8 slot_564;                              /* 0x564: step-down counter decremented by 2 */
    u8 pose_index_565;                        /* 0x565: base pose index passed to AnimPose_Get_0108 */
    u8 reserved_566[0x5A];                    /* TODO: identify fields 0x566-0x5BF */
    s16 weapon_slot_5c0;                      /* 0x5C0: active weapon slot index */
    u8 reserved_5c2[0x4E];                    /* TODO: identify fields 0x5C2-0x60F */
    s16 state_id_610;                         /* 0x610: index into kPlayerTable_0002 */
    u8 reserved_612[0x46];                    /* TODO: identify fields 0x612-0x657 */
    PlayerMoveWeaponSubState *sub_state_658;  /* 0x658: sub-state cleared at offset 0x160 */
    u8 reserved_65c[0x10];                    /* TODO: identify fields 0x65C-0x66B */
    u32 flags_66c;                            /* 0x66C: actor flags (bit 0x2000 suppresses Update_0117) */
    u8 reserved_670[0xAC];                    /* TODO: identify fields 0x670-0x71B */
    s16 equipped_weapon_71c;                  /* 0x71C: pending/equipped weapon slot index */
} PlayerMoveSubActor;

STATIC_ASSERT(offsetof(PlayerMoveSubActor, slot_564) == 0x564U, "PlayerMoveSubActor slot_564 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, pose_index_565) == 0x565U,
              "PlayerMoveSubActor pose_index_565 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, weapon_slot_5c0) == 0x5C0U,
              "PlayerMoveSubActor weapon_slot_5c0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, state_id_610) == 0x610U,
              "PlayerMoveSubActor state_id_610 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, sub_state_658) == 0x658U,
              "PlayerMoveSubActor sub_state_658 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveSubActor, flags_66c) == 0x66CU, "PlayerMoveSubActor flags_66c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, equipped_weapon_71c) == 0x71CU,
              "PlayerMoveSubActor equipped_weapon_71c mismatch");
#endif

/* Actor descriptor block holding event filter bitmasks at 0x86-0xA4. */
typedef struct PlayerMoveDesc {
    u8 reserved_00[0x86]; /* TODO: identify fields 0x00-0x85 */
    u16 event_mask_86;    /* 0x86: event mask passed to WorldEvt_Update_0030 */
    u8 reserved_88[0x1A]; /* TODO: identify fields 0x88-0xA1 */
    u16 event_mask_a2;    /* 0xA2: event mask passed to WorldEvt_Update_0030 */
    u16 event_mask_a4;    /* 0xA4: event mask passed to WorldEvt_Update_0030 */
} PlayerMoveDesc;

STATIC_ASSERT(offsetof(PlayerMoveDesc, event_mask_86) == 0x86U, "PlayerMoveDesc event_mask_86 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, event_mask_a2) == 0xA2U, "PlayerMoveDesc event_mask_a2 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, event_mask_a4) == 0xA4U, "PlayerMoveDesc event_mask_a4 mismatch");

/* Outer player/actor handle containing descriptor (0x14) and sub-actor pointer (0x1BC). */
typedef struct PlayerMoveActor {
    u8 reserved_00[0x14];             /* TODO: identify fields 0x000-0x013 */
    const PlayerMoveDesc *desc;       /* 0x014: actor descriptor */
    u8 reserved_18[0x1A4];            /* TODO: identify fields 0x018-0x1BB */
    PlayerMoveSubActor *sub_actor_1bc;/* 0x1BC: inner actor state block */
} PlayerMoveActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, desc) == 0x14U, "PlayerMoveActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, sub_actor_1bc) == 0x1BCU,
              "PlayerMoveActor sub_actor_1bc mismatch");
#endif

/* Per-actor movement/pose state block passed as p2 to movement callbacks. */
typedef struct PlayerMoveState {
    u8 reserved_00[0x2C]; /* TODO: identify fields 0x00-0x2B */
    s32 slot_2c;          /* 0x2C: item metadata slot_40 copied on weapon change */
    u8 reserved_30[0x10]; /* TODO: identify fields 0x30-0x3F */
    f32 scale_40;         /* 0x40: scalar mapped to AnimPose_Get_0108 parameter */
    u8 reserved_44[0x8B]; /* TODO: identify fields 0x44-0xCE */
    s8 anim_done_flag;    /* 0xCF: non-zero when current sequence finishes */
    u8 reserved_d0[0x48]; /* TODO: identify fields 0xD0-0x117 */
    s32 slot_118;         /* 0x118: item metadata slot_44 copied on weapon change */
    s32 slot_11c;         /* 0x11C: cleared to 0 on weapon change */
    u8 reserved_120[0x08];/* TODO: identify fields 0x120-0x127 */
    s32 slot_128;         /* 0x128: cleared to 0 on weapon change */
    u8 reserved_12c[0x04];/* TODO: identify fields 0x12C-0x12F */
    s32 slot_130;         /* 0x130: cleared to 0 on Update_0114 */
    u8 reserved_134[0x04];/* TODO: identify fields 0x134-0x137 */
    s32 slot_138;         /* 0x138: cleared to 0 on weapon change */
} PlayerMoveState;

STATIC_ASSERT(offsetof(PlayerMoveState, slot_2c) == 0x2CU, "PlayerMoveState slot_2c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, scale_40) == 0x40U, "PlayerMoveState scale_40 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, anim_done_flag) == 0xCFU, "PlayerMoveState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_118) == 0x118U, "PlayerMoveState slot_118 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_11c) == 0x11CU, "PlayerMoveState slot_11c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_128) == 0x128U, "PlayerMoveState slot_128 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_130) == 0x130U, "PlayerMoveState slot_130 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_138) == 0x138U, "PlayerMoveState slot_138 mismatch");

#endif /* PLAYER_MOVEMENT_PART08_H */
