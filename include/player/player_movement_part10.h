#ifndef PLAYER_MOVEMENT_PART10_H
#define PLAYER_MOVEMENT_PART10_H

#include "common.h"

#define PLAYER_ANIM_MASK_LOW5   0x1FU
#define PLAYER_ANIM_POOL_WEIGHT 10

/* Opaque state argument forwarded to WorldEvt_Update_0030. */
typedef struct PlayerMoveStateOpaque {
    u32 reserved_00; /* TODO: identify state fields if read by callers */
} PlayerMoveStateOpaque;

/* Weighted animation selection entry passed to ActorFx_Get_0075. */
typedef struct PlayerMoveWeightedAnim {
    s16 anim_id;
    s16 weight;
} PlayerMoveWeightedAnim;

/* Weighted animation selection pool passed to ActorFx_Stub_0074/Get_0075/Update_0076. */
typedef struct PlayerMoveWeightedPool {
    s16 count;
    PlayerMoveWeightedAnim entries[25];
    s16 end_sentinel;
} PlayerMoveWeightedPool;

STATIC_ASSERT(sizeof(PlayerMoveWeightedPool) == 0x68U, "PlayerMoveWeightedPool size mismatch");

/* Actor descriptor animation mask fields read by player movement table selectors. */
typedef struct PlayerMoveDesc {
    u8 reserved_00[0x8E]; /* TODO: identify fields 0x00-0x8D */
    u16 anim_mask_8e;     /* 0x8E: animation variant mask A (variant+0x7A) */
    u16 anim_mask_90;     /* 0x90: animation variant mask B (variant+0x7C) */
    u16 anim_mask_92;     /* 0x92: animation variant mask C */
    u16 reserved_94;      /* TODO: identify halfword at 0x94 */
    u16 anim_mask_96;     /* 0x96: animation variant mask D (variant+0x82) */
    u16 anim_mask_98;     /* 0x98: animation variant mask E */
    u8 reserved_9a[0x10]; /* TODO: identify fields 0x9A-0xA9 */
    u16 anim_mask_aa;     /* 0xAA: animation variant mask F */
} PlayerMoveDesc;

STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_8e) == 0x8EU, "PlayerMoveDesc anim_mask_8e mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_90) == 0x90U, "PlayerMoveDesc anim_mask_90 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_92) == 0x92U, "PlayerMoveDesc anim_mask_92 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_96) == 0x96U, "PlayerMoveDesc anim_mask_96 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_98) == 0x98U, "PlayerMoveDesc anim_mask_98 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, anim_mask_aa) == 0xAAU, "PlayerMoveDesc anim_mask_aa mismatch");

/* Player actor header fields accessed by movement animation table selectors. */
typedef struct PlayerMoveActor {
    u32 reserved_00[5];   /* TODO: identify fields 0x00-0x13 */
    PlayerMoveDesc *desc; /* 0x14: static actor/player descriptor */
} PlayerMoveActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, desc) == 0x14U, "PlayerMoveActor desc mismatch");
#endif

#endif /* PLAYER_MOVEMENT_PART10_H */
