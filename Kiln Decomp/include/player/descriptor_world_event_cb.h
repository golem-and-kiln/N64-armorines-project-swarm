#ifndef PLAYER_DESCRIPTOR_WORLD_EVENT_CB_H
#define PLAYER_DESCRIPTOR_WORLD_EVENT_CB_H

#include "common.h"

/* Actor descriptor fields holding event selection bitmasks for movement callbacks. */
typedef struct PlayerMoveActorDesc {
    u8 pad_00[0x88];   /* 0x00: unreferenced padding */
    u16 event_mask_88;      /* 0x88: bitmask passed to WorldEvt_Update_0030 for tables 0073-0075 */
    u16 pad_8a;        /* 0x8A: unreferenced padding */
    u16 event_mask_8c;      /* 0x8C: bitmask passed to WorldEvt_Update_0030 for tables 0067-0072 */
    u8 pad_8e[0x0C];   /* 0x8E: unreferenced padding */
    u16 event_mask_9a;      /* 0x9A: bitmask passed to WorldEvt_Update_0030 for tables 0064-0066 */
    u16 pad_9c;        /* 0x9C: unreferenced padding */
    u16 event_mask_9e;      /* 0x9E: bitmask passed to WorldEvt_Update_0030 for table 0060 */
    u16 event_mask_a0;      /* 0xA0: bitmask passed to WorldEvt_Update_0030 for tables 0061-0063 */
} PlayerMoveActorDesc;

STATIC_ASSERT(offsetof(PlayerMoveActorDesc, event_mask_88) == 0x88, "PlayerMoveActorDesc event_mask_88 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActorDesc, event_mask_8c) == 0x8C, "PlayerMoveActorDesc event_mask_8c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActorDesc, event_mask_9a) == 0x9A, "PlayerMoveActorDesc event_mask_9a mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActorDesc, event_mask_9e) == 0x9E, "PlayerMoveActorDesc event_mask_9e mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActorDesc, event_mask_a0) == 0xA0, "PlayerMoveActorDesc event_mask_a0 mismatch");

/* Actor instance header used by player movement event dispatch wrappers. */
typedef struct PlayerMoveActor {
    u32 pad_00[5];               /* 0x00: unreferenced padding */
    const PlayerMoveActorDesc *desc;  /* 0x14: actor descriptor pointer */
} PlayerMoveActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, desc) == 0x14, "PlayerMoveActor desc mismatch");
#endif

#endif /* PLAYER_DESCRIPTOR_WORLD_EVENT_CB_H */
