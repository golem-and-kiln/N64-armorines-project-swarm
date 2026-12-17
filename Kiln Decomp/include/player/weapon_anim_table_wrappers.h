#ifndef PLAYER_WEAPON_ANIM_TABLE_WRAPPERS_H
#define PLAYER_WEAPON_ANIM_TABLE_WRAPPERS_H

#include "common.h"

/* Player descriptor animation-selection bitmasks read by movement/weapon helpers. */
typedef struct PlayerMoveDesc {
    u32 pad_00[36]; /* 0x00: unreferenced padding */
    u16 anim_mask_90;    /* 0x90: animation table bitmask for Update_0162/0165 (kPlayerTable_0044) */
    u16 anim_mask_92;    /* 0x92: animation table bitmask for Update_0161 (kPlayerTable_0046) */
    u16 anim_mask_94;    /* 0x94: animation table bitmask for Update_0163/0164 (kPlayerTable_0047/0048) */
    u16 anim_mask_96;    /* 0x96: animation table bitmask for Update_0166-0168 (kPlayerTable_0049-0051) */
    u16 pad_98;     /* 0x98: unreferenced padding */
    u16 anim_mask_9a;    /* 0x9A: fallback animation table bitmask for Update_0169-0171 (kPlayerTable_0052-0054) */
    u16 anim_mask_9c;    /* 0x9C: primary animation table bitmask for Update_0172-0174 (kPlayerTable_0055-0057) */
    u16 anim_mask_9e;    /* 0x9E: mid-phase animation table bitmask for Update_0175-0176 (kPlayerTable_0058-0059) */
} PlayerMoveDesc;

STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_90) == 0x90, "PlayerMoveDesc anim_mask_90 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_92) == 0x92, "PlayerMoveDesc anim_mask_92 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_94) == 0x94, "PlayerMoveDesc anim_mask_94 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_96) == 0x96, "PlayerMoveDesc anim_mask_96 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_9a) == 0x9A, "PlayerMoveDesc anim_mask_9a mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_9c) == 0x9C, "PlayerMoveDesc anim_mask_9c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_9e) == 0x9E, "PlayerMoveDesc anim_mask_9e mismatch");

/* Minimal player actor view accessing the shared descriptor pointer at 0x14. */
typedef struct PlayerMoveActor {
    u32 pad_00[5];  /* 0x00: unreferenced padding */
    PlayerMoveDesc *desc; /* 0x14: player descriptor containing animation masks */
} PlayerMoveActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, desc) == 0x14, "PlayerMoveActor desc mismatch");
#endif

#endif /* PLAYER_WEAPON_ANIM_TABLE_WRAPPERS_H */
