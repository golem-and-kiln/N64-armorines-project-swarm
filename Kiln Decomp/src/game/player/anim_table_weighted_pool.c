/* Player movement animation table selectors and weighted pool dispatchers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/anim_table_weighted_pool.h"

static s16 PlayerMove_SelectTableAnim(void *actor_raw, s32 state_param, void *anim_table, u16 mask) {
    PlayerMoveStateOpaque *state_ptr = (PlayerMoveStateOpaque *)(uintptr_t)(u32)state_param;

    return WorldEvt_Update_0030(actor_raw, state_ptr, anim_table, (s32)mask);
}

s16 PlayerMove_Update_0145(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0033, actor->desc->anim_mask_aa);
}

s16 PlayerMove_Update_0146(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0034, actor->desc->anim_mask_aa);
}

s16 PlayerMove_Update_0147(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0035, actor->desc->anim_mask_aa);
}

s16 PlayerMove_Update_0148(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;
    const PlayerMoveDesc *desc = actor->desc;
    PlayerMoveWeightedPool pool;

    ActorFx_Stub_0074(&pool);
    if ((desc->anim_mask_8e & PLAYER_ANIM_MASK_LOW5) != 0U) {
        ActorFx_Get_0075(&pool, PlayerMove_Update_0154(actor_raw, state_param), PLAYER_ANIM_POOL_WEIGHT);
    }
    if ((desc->anim_mask_90 & PLAYER_ANIM_MASK_LOW5) != 0U) {
        ActorFx_Get_0075(&pool, PlayerMove_Update_0157(actor_raw, state_param), PLAYER_ANIM_POOL_WEIGHT);
    }
    if ((desc->anim_mask_96 & PLAYER_ANIM_MASK_LOW5) != 0U) {
        ActorFx_Get_0075(&pool, PlayerMove_Update_0166(actor_raw, state_param), PLAYER_ANIM_POOL_WEIGHT);
    }

    return ActorFx_Update_0076(&pool);
}

s16 PlayerMove_Update_0149(void *actor_raw, s32 state_param) {
    PlayerMoveWeightedPool pool;

    ActorFx_Stub_0074(&pool);
    ActorFx_Get_0075(&pool, PlayerMove_Update_0155(actor_raw, state_param), PLAYER_ANIM_POOL_WEIGHT);
    ActorFx_Get_0075(&pool, PlayerMove_Update_0158(actor_raw, state_param), PLAYER_ANIM_POOL_WEIGHT);
    ActorFx_Get_0075(&pool, PlayerMove_Update_0167(actor_raw, state_param), PLAYER_ANIM_POOL_WEIGHT);

    return ActorFx_Update_0076(&pool);
}

s16 PlayerMove_Update_0150(void *actor_raw, s32 state_param) {
    PlayerMoveWeightedPool pool;

    ActorFx_Stub_0074(&pool);
    ActorFx_Get_0075(&pool, PlayerMove_Update_0156(actor_raw, state_param), PLAYER_ANIM_POOL_WEIGHT);
    ActorFx_Get_0075(&pool, PlayerMove_Update_0159(actor_raw, state_param), PLAYER_ANIM_POOL_WEIGHT);
    ActorFx_Get_0075(&pool, PlayerMove_Update_0168(actor_raw, state_param), PLAYER_ANIM_POOL_WEIGHT);

    return ActorFx_Update_0076(&pool);
}

s16 PlayerMove_Update_0151(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0036, actor->desc->anim_mask_98);
}

s16 PlayerMove_Update_0152(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0037, actor->desc->anim_mask_98);
}

s16 PlayerMove_Update_0153(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0038, actor->desc->anim_mask_98);
}

s16 PlayerMove_Update_0154(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0039, actor->desc->anim_mask_8e);
}

s16 PlayerMove_Update_0155(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0040, actor->desc->anim_mask_8e);
}

s16 PlayerMove_Update_0156(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0041, actor->desc->anim_mask_8e);
}

s16 PlayerMove_Update_0157(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0042, actor->desc->anim_mask_90);
}

s16 PlayerMove_Update_0158(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0043, actor->desc->anim_mask_90);
}

s16 PlayerMove_Update_0159(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0044, actor->desc->anim_mask_90);
}

s16 PlayerMove_Update_0160(void *actor_raw, s32 state_param) {
    const PlayerMoveActor *actor = actor_raw;

    return PlayerMove_SelectTableAnim(actor_raw, state_param, kPlayerTable_0045, actor->desc->anim_mask_92);
}
