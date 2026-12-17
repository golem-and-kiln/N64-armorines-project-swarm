/* Player movement state callbacks dispatching actor descriptor bitmasks through world event tables. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/descriptor_world_event_cb.h"

s16 PlayerMove_Update_0177(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0060, (s32)actor->desc->event_mask_9e);
}

s16 PlayerMove_Update_0178(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0061, (s32)actor->desc->event_mask_a0);
}

s16 PlayerMove_Update_0179(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0062, (s32)actor->desc->event_mask_a0);
}

s16 PlayerMove_Update_0180(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0063, (s32)actor->desc->event_mask_a0);
}

s16 PlayerMove_Update_0181(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0064, (s32)actor->desc->event_mask_9a);
}

s16 PlayerMove_Update_0182(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0065, (s32)actor->desc->event_mask_9a);
}

s16 PlayerMove_Update_0183(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;

    return WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0066, (s32)actor->desc->event_mask_9a);
}

void PlayerMove_Update_0184(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0067, (s32)actor->desc->event_mask_8c);
}

void PlayerMove_Update_0185(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0068, (s32)actor->desc->event_mask_8c);
}

void PlayerMove_Update_0186(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0069, (s32)actor->desc->event_mask_8c);
}

void PlayerMove_Update_0187(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0070, (s32)actor->desc->event_mask_8c);
}

void PlayerMove_Update_0188(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0071, (s32)actor->desc->event_mask_8c);
}

void PlayerMove_Update_0189(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0072, (s32)actor->desc->event_mask_8c);
}

void PlayerMove_Update_0190(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0073, (s32)actor->desc->event_mask_88);
}

void PlayerMove_Update_0191(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0074, (s32)actor->desc->event_mask_88);
}

void PlayerMove_Update_0192(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0075, (s32)actor->desc->event_mask_88);
}
