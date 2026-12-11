#ifndef PLAYER_MOVEMENT_PART11_H
#define PLAYER_MOVEMENT_PART11_H

#include "common.h"

/* Player descriptor animation-selection bitmasks read by movement/weapon helpers. */
typedef struct PlayerMoveDesc {
    u32 reserved_00[36]; /* TODO: identify fields 0x00-0x8F */
    u16 anim_mask_90;    /* 0x90: animation table bitmask (Update_0162, Update_0165) TODO: exact action */
    u16 anim_mask_92;    /* 0x92: animation table bitmask (Update_0161) TODO: exact action */
    u16 anim_mask_94;    /* 0x94: animation table bitmask (Update_0163, Update_0164) TODO: exact action */
    u16 anim_mask_96;    /* 0x96: animation table bitmask (Update_0166-0168) TODO: exact action */
    u16 reserved_98;     /* 0x98: animation table bitmask used by adjacent movement helpers TODO */
    u16 anim_mask_9a;    /* 0x9A: fallback animation table bitmask (Update_0169-0171) TODO: exact action */
    u16 anim_mask_9c;    /* 0x9C: primary animation table bitmask (Update_0172-0174) TODO: exact action */
    u16 anim_mask_9e;    /* 0x9E: secondary animation table bitmask (Update_0175-0176) TODO: exact action */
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
    u32 reserved_00[5];  /* TODO: identify fields 0x00-0x13 */
    PlayerMoveDesc *desc; /* 0x14: player descriptor containing animation masks */
} PlayerMoveActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, desc) == 0x14, "PlayerMoveActor desc mismatch");
#endif

#endif /* PLAYER_MOVEMENT_PART11_H */
