/* Player movement event dispatch wrappers for descriptor event bitmasks and lookup tables. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/descriptor_bitmask_events.h"

static void PlayerMove_TriggerMaskedEvent(void *actor_raw, void *event_table, u16 event_mask) {
    WorldEvt_Update_0030(actor_raw, NULL, event_table, (s32)event_mask);
}

void PlayerMove_Update_0129(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0017, actor->desc->event_mask_a4);
}

void PlayerMove_Update_0130(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0018, actor->desc->event_mask_a6);
}

void PlayerMove_Update_0131(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0019, actor->desc->event_mask_a6);
}

void PlayerMove_Update_0132(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0020, actor->desc->event_mask_a6);
}

void PlayerMove_Update_0133(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0021, actor->desc->event_mask_a8);
}

void PlayerMove_Update_0134(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0022, actor->desc->event_mask_a8);
}

void PlayerMove_Update_0135(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0023, actor->desc->event_mask_a8);
}

void PlayerMove_Update_0136(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0024, actor->desc->event_mask_8a);
}

void PlayerMove_Update_0137(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0025, actor->desc->event_mask_8a);
}

void PlayerMove_Update_0138(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0026, actor->desc->event_mask_8a);
}

void PlayerMove_Update_0139(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0027, actor->desc->event_mask_88);
}

void PlayerMove_Update_0140(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0028, actor->desc->event_mask_88);
}

void PlayerMove_Update_0141(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0029, actor->desc->event_mask_88);
}

void PlayerMove_Update_0142(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0030, actor->desc->event_mask_88);
}

void PlayerMove_Update_0143(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0031, actor->desc->event_mask_88);
}

void PlayerMove_Update_0144(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0032, actor->desc->event_mask_88);
}
