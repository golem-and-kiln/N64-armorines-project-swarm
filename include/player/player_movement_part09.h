#ifndef PLAYER_MOVEMENT_PART09_H
#define PLAYER_MOVEMENT_PART09_H

#include "common.h"

/* Player/actor descriptor block holding event filter bitmasks at 0x88-0xA8. */
typedef struct PlayerMoveDesc {
    u32 reserved_00[34];    /* TODO: identify fields 0x00-0x87 */
    u16 event_mask_88;      /* 0x88: event mask passed to WorldEvt_Update_0030 */
    u16 event_mask_8a;      /* 0x8A: event mask passed to WorldEvt_Update_0030 */
    u32 reserved_8c[6];     /* TODO: identify fields 0x8C-0xA3 */
    u16 event_mask_a4;      /* 0xA4: event mask passed to WorldEvt_Update_0030 */
    u16 event_mask_a6;      /* 0xA6: event mask passed to WorldEvt_Update_0030 */
    u16 event_mask_a8;      /* 0xA8: event mask passed to WorldEvt_Update_0030 */
} PlayerMoveDesc;

STATIC_ASSERT(offsetof(PlayerMoveDesc, event_mask_88) == 0x88, "PlayerMoveDesc event_mask_88 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, event_mask_8a) == 0x8A, "PlayerMoveDesc event_mask_8a mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, event_mask_a4) == 0xA4, "PlayerMoveDesc event_mask_a4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, event_mask_a6) == 0xA6, "PlayerMoveDesc event_mask_a6 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, event_mask_a8) == 0xA8, "PlayerMoveDesc event_mask_a8 mismatch");

/* Player/actor instance header containing descriptor pointer at 0x14. */
typedef struct PlayerMoveActor {
    u32 reserved_00[5];         /* TODO: identify fields 0x00-0x13 */
    const PlayerMoveDesc *desc; /* 0x14: player/actor descriptor */
} PlayerMoveActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, desc) == 0x14, "PlayerMoveActor desc mismatch");
#endif

#endif /* PLAYER_MOVEMENT_PART09_H */
