/* Player movement and weapon animation-table dispatch wrappers calling WorldEvt_Update_0030. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/weapon_anim_table_wrappers.h"

/*
 * WorldEvt_Update_0030 selects an s16 animation/event index from a table using
 * the descriptor's bitmask and ignores its second pointer parameter.
 * Update_0161..Update_0165 match void(void *) declarations in game_api.h,
 * Update_0166..Update_0168 take an unused s32 state parameter and return s16,
 * and Update_0169..Update_0176 forward their pose pointer and return s16.
 */

static const PlayerMoveDesc *PlayerMove_GetDesc(const void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    return actor->desc;
}

void PlayerMove_Update_0161(void *actor_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0046, (s32)desc->anim_mask_92);
}

void PlayerMove_Update_0162(void *actor_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0044, (s32)desc->anim_mask_90);
}

void PlayerMove_Update_0163(void *actor_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0047, (s32)desc->anim_mask_94);
}

void PlayerMove_Update_0164(void *actor_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0048, (s32)desc->anim_mask_94);
}

void PlayerMove_Update_0165(void *actor_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0044, (s32)desc->anim_mask_90);
}

s16 PlayerMove_Update_0166(void *actor_raw, s32 state_param) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    (void)state_param;
    return WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0049, (s32)desc->anim_mask_96);
}

s16 PlayerMove_Update_0167(void *actor_raw, s32 state_param) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    (void)state_param;
    return WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0050, (s32)desc->anim_mask_96);
}

s16 PlayerMove_Update_0168(void *actor_raw, s32 state_param) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    (void)state_param;
    return WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0051, (s32)desc->anim_mask_96);
}

s16 PlayerMove_Update_0169(void *actor_raw, void *pose_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0052, (s32)desc->anim_mask_9a);
}

s16 PlayerMove_Update_0170(void *actor_raw, void *pose_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0053, (s32)desc->anim_mask_9a);
}

s16 PlayerMove_Update_0171(void *actor_raw, void *pose_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0054, (s32)desc->anim_mask_9a);
}

s16 PlayerMove_Update_0172(void *actor_raw, void *pose_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0055, (s32)desc->anim_mask_9c);
}

s16 PlayerMove_Update_0173(void *actor_raw, void *pose_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0056, (s32)desc->anim_mask_9c);
}

s16 PlayerMove_Update_0174(void *actor_raw, void *pose_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0057, (s32)desc->anim_mask_9c);
}

s16 PlayerMove_Update_0175(void *actor_raw, void *pose_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0058, (s32)desc->anim_mask_9e);
}

s16 PlayerMove_Update_0176(void *actor_raw, void *pose_raw) {
    const PlayerMoveDesc *desc = PlayerMove_GetDesc(actor_raw);

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0059, (s32)desc->anim_mask_9e);
}
