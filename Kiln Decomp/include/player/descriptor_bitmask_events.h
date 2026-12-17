#ifndef PLAYER_DESCRIPTOR_BITMASK_EVENTS_H
#define PLAYER_DESCRIPTOR_BITMASK_EVENTS_H

#include "common.h"

/* Player/actor descriptor block holding event filter bitmasks at 0x88-0xA8. */
typedef struct PlayerMoveDesc {
    u32 pad_00[34];    /* 0x00: unreferenced padding */
    u16 event_mask_88;      /* 0x88: event mask passed to WorldEvt_Update_0030 */
    u16 event_mask_8a;      /* 0x8A: event mask passed to WorldEvt_Update_0030 */
    u32 pad_8c[6];     /* 0x8C: unreferenced padding */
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
    u32 pad_00[5];         /* 0x00: unreferenced padding */
    const PlayerMoveDesc *desc; /* 0x14: player/actor descriptor */
} PlayerMoveActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, desc) == 0x14, "PlayerMoveActor desc mismatch");
#endif

#endif /* PLAYER_DESCRIPTOR_BITMASK_EVENTS_H */
