/* Tracked-slot pool management, weapon slot synchronization, and movement state predicates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/tracked_slot_pool_sync.h"

#define PLAYER_MOVE_TRACKED_SLOT_COUNT 4U
#define PLAYER_MOVE_SCENE_MODE_KEEP    4
#define PLAYER_MOVE_WEAPON_PAIR_LIMIT  2U
#define PLAYER_MOVE_AMMO_SLOT_NONE     (-1)
#define PLAYER_MOVE_STATE_PAIR_MIN     0xEU
#define PLAYER_MOVE_STATE_PAIR_MAX     0x10U
#define PLAYER_MOVE_ITEM_FLAG_ACTIVE   0x4U
#define PLAYER_MOVE_ACTOR_FLAG_ALT     0x2000U
#define PLAYER_MOVE_ACTIVE_LIMIT       3
#define PLAYER_MOVE_DEFAULT_RATE_SCALE 1.0f
#define PLAYER_MOVE_CALC_RATE_SCALE    15.0f
#define PLAYER_MOVE_EVT_DEFAULT        0U
#define PLAYER_MOVE_EVT_DONE_ALT       2U
#define PLAYER_MOVE_EVT_DONE_SPECIAL   4U

static void PlayerMove_SyncWeaponState(void *actor_raw, PlayerMoveState *pose) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    void *scene_raw = gSceneRegistry;
    const PlayerMoveSceneRegistry *scene_reg = scene_raw;
    void *item_table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = item_table_raw;
    s16 next_weapon = sub_actor->equipped_weapon_71c;

    if ((sub_actor->weapon_slot_5c0 != next_weapon) ||
        (scene_reg->mode != PLAYER_MOVE_SCENE_MODE_KEEP)) {
        sub_actor->weapon_slot_5c0 = next_weapon;
        pose->slot_2c = item_table[next_weapon]->slot_40;
        pose->slot_138 = 0;
        pose->slot_11c = 0;
        pose->timer_128 = 0.0f;
        pose->slot_118 = item_table[sub_actor->weapon_slot_5c0]->slot_44;

        if ((u32)(s32)next_weapon < PLAYER_MOVE_WEAPON_PAIR_LIMIT) {
            PlayerMove_Update_0104(actor_raw);
        }
    }
}

s32 PlayerMove_Get_0097(void) {
    void *slots_raw = gPlayerState_0103;
    const PlayerMoveTrackedSlot *slots = slots_raw;
    u16 index;

    for (index = 0U; index < PLAYER_MOVE_TRACKED_SLOT_COUNT; index++) {
        if (slots[index].active_00 != 0U) {
            return 1;
        }
    }

    return 0;
}

s32 PlayerMove_Update_0098(s32 entity_addr) {
    void *slots_raw = gPlayerState_0103;
    PlayerMoveTrackedSlot *slots = slots_raw;
    PlayerMoveTrackedEntity *entity = (PlayerMoveTrackedEntity *)(uintptr_t)(u32)entity_addr;
    u16 slot_index = (u16)ActorSlot_Get_0033(gRenderState_0108, entity);
    PlayerMoveTrackedSlot *slot = &slots[slot_index];

    if (slot->active_00 == 0U) {
        return 0;
    }

    return (s32)(uintptr_t)slot;
}

void PlayerMove_Get_0099(s32 slot_index) {
    void *slots_raw = gPlayerState_0103;
    PlayerMoveTrackedSlot *slots = slots_raw;
    u16 index = (u16)slot_index;

    slots[index].active_00 = 0U;
    slots[index].entity_18 = NULL;
}

void PlayerMove_Get_0100(s32 entity_addr) {
    void *slots_raw = gPlayerState_0103;
    PlayerMoveTrackedSlot *slots = slots_raw;
    u16 index;

    for (index = 0U; index < PLAYER_MOVE_TRACKED_SLOT_COUNT; index++) {
        if ((s32)(uintptr_t)slots[index].entity_18 == entity_addr) {
            slots[index].active_00 = 0U;
            slots[index].entity_18 = NULL;
            return;
        }
    }
}

void PlayerMove_Get_0101(void) {
    void *slots_raw = gPlayerState_0103;
    PlayerMoveTrackedSlot *slots = slots_raw;
    u16 index;

    for (index = 0U; index < PLAYER_MOVE_TRACKED_SLOT_COUNT; index++) {
        slots[index].active_00 = 0U;
        slots[index].entity_18 = NULL;
    }
}

void PlayerMove_Update_0102(void) {
    void *slots_raw = gPlayerState_0103;
    PlayerMoveTrackedSlot *slots = slots_raw;
    u16 index;

    for (index = 0U; index < PLAYER_MOVE_TRACKED_SLOT_COUNT; index++) {
        PlayerMoveTrackedSlot *slot = &slots[index];

        if (slot->active_00 != 0U) {
            const PlayerMoveTrackedEntity *entity = slot->entity_18;

            slot->pos_04 = entity->pos_04;
            slot->sector_10 = WorldGrid_Update_0018(gSceneRegistry, &slot->pos_04);
        }
    }
}

void PlayerMove_Update_0103(void *actor_raw, void *pose_raw) {
    PlayerMoveState *pose = pose_raw;

    PlayerMove_SyncWeaponState(actor_raw, pose);
    WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_MOVE_EVT_DEFAULT);
}

void PlayerMove_Update_0104(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    void *item_table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = item_table_raw;
    const s16 *ammo_id_ptr = item_table[sub_actor->weapon_slot_5c0]->ammo_id_ptr_20;
    s16 ammo_id = (ammo_id_ptr != NULL) ? *ammo_id_ptr : PLAYER_MOVE_AMMO_SLOT_NONE;
    s32 current_ammo = ActorSlot_Get_0060(sub_actor, (s32)ammo_id, 0);

    ActorSlot_Get_0061((s32)(uintptr_t)sub_actor, (s32)ammo_id, current_ammo);
}

s32 PlayerMove_Get_0105(u32 state_id) {
    if ((state_id >= PLAYER_MOVE_STATE_PAIR_MIN) && (state_id < PLAYER_MOVE_STATE_PAIR_MAX)) {
        return 1;
    }

    return 0;
}

s32 PlayerMove_Get_0106(s32 state_id) {
    if ((state_id == 5) || ((state_id >= 7) && (state_id < 14))) {
        return 1;
    }

    return 0;
}

s32 PlayerMove_Get_0107(s32 state_id) {
    switch (state_id) {
    case 1:
    case 2:
    case 9:
    case 10:
    case 15:
        return 1;
    default:
        return 0;
    }
}

void PlayerMove_Update_0108(void *actor_raw, void *pose_raw) {
    PlayerMoveState *pose = pose_raw;

    pose->slot_2c = kPlayerTable_0005;
    pose->on_enter_100 = PlayerMove_Update_0084;
    pose->on_dispatch_104 = PlayerMove_Dispatch_0082;
    pose->timer_128 = 0.0f;
    pose->slot_130 = 0;
    pose->slot_134 = 0;
    pose->slot_138 = 0;
    pose->slot_13c = 0;
    pose->slot_140 = 0;
    pose->scale_124 = PLAYER_MOVE_DEFAULT_RATE_SCALE;
    PlayerMove_Update_0103(actor_raw, pose_raw);
}

void PlayerMove_Update_0109(void *actor_raw, void *pose_raw) {
    PlayerMoveState *pose = pose_raw;

    PlayerMove_SyncWeaponState(actor_raw, pose);
}

void PlayerMove_Update_0110(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;
    const PlayerMoveState *pose = pose_raw;
    PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;

    sub_actor->slot_734 = 1;
    sub_actor->slot_740 = 0;
    sub_actor->slot_738 = 0;

    if (pose->anim_done_flag != 0) {
        void *item_table_raw = kRenderTable_0017;
        const PlayerMoveItemDesc *const *item_table = item_table_raw;
        u8 event_id = PLAYER_MOVE_EVT_DONE_ALT;

        if (((item_table[sub_actor->weapon_slot_5c0]->flags_14 & PLAYER_MOVE_ITEM_FLAG_ACTIVE) != 0U) &&
            (PlayerMove_Update_0085(actor_raw, pose_raw) != 0) &&
            (ActorSlot_Update_0058(sub_actor, (s32)sub_actor->weapon_slot_5c0) != 0)) {
            if (((sub_actor->flags_66c & PLAYER_MOVE_ACTOR_FLAG_ALT) != 0U) &&
                (sub_actor->sub_info_570->special_role_40 == 0U)) {
                event_id = PLAYER_MOVE_EVT_DONE_SPECIAL;
            }
        }

        WorldEvt_Update_0016(actor_raw, pose_raw, event_id);
    }
}

s32 PlayerMove_Update_0111(void *sub_actor_raw) {
    const PlayerMoveSubActor *sub_actor = sub_actor_raw;
    s32 active_count = (s32)(uintptr_t)CoreCmd_Stub_0101(gWorldState_0099);
    s32 target_id = sub_actor->target_id_10;
    s32 missing;

    if (ActorFx_Update_0051(target_id) == NULL) {
        missing = 1;
    } else {
        missing = (ActorFx_Update_0020(
            target_id,
            (s32)(uintptr_t)ActorFx_Update_0051,
            (s32)(uintptr_t)PlayerMove_Update_0116
        ) == 0) ? 1 : 0;
    }

    if ((missing != 0) && (active_count < PLAYER_MOVE_ACTIVE_LIMIT)) {
        return 1;
    }

    return 0;
}

void PlayerMove_Calc_0112(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *pose = pose_raw;
    void *item_table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = item_table_raw;
    const PlayerMoveItemDesc *item_desc = item_table[actor->sub_actor_1bc->weapon_slot_5c0];

    pose->slot_13c = 1;
    pose->slot_11c = 1;
    pose->timer_128 = item_desc->speed_scale_18 * PLAYER_MOVE_CALC_RATE_SCALE;
}
