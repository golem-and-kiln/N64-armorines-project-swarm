/* Player movement weapon-state sync, pose event dispatch, and masked table wrappers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/weapon_state_pose_dispatch.h"

#define PLAYER_MOVE_TABLE_SKIP_KIND_1  1
#define PLAYER_MOVE_TABLE_SKIP_KIND_A  0xA
#define PLAYER_MOVE_SCENE_MODE_KEEP    4
#define PLAYER_MOVE_WEAPON_PAIR_LIMIT  2U
#define PLAYER_MOVE_ALT_POSE_SLOT      2
#define PLAYER_MOVE_POSE_SUPPRESS_FLAG 0x2000U
#define PLAYER_MOVE_POSE_SCALE_INV     0.13333334028720856f
#define PLAYER_MOVE_POSE_SCALE_BIAS    1.0f

static void PlayerMove_TriggerMaskedEvent(void *actor_raw, void *event_table, u16 event_mask) {
    WorldEvt_Update_0030(actor_raw, NULL, event_table, (s32)event_mask);
}

void PlayerMove_Update_0113(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    LevelLoad_Update_0067(actor->sub_actor_1bc);
}

void PlayerMove_Update_0114(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *pose = pose_raw;
    PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    void *player_table_raw = kPlayerTable_0002;
    const PlayerMoveTableEntry *player_table = player_table_raw;
    s16 table_kind = player_table[sub_actor->state_id_610].kind_00;

    sub_actor->sub_state_658->slot_160 = 0U;
    pose->slot_130 = 0;

    if ((table_kind != PLAYER_MOVE_TABLE_SKIP_KIND_1) &&
        (table_kind != PLAYER_MOVE_TABLE_SKIP_KIND_A) &&
        (pose->anim_done_flag != 0)) {
        void *scene_raw = gSceneRegistry;
        const PlayerMoveSceneRegistry *scene_reg = scene_raw;
        void *item_table_raw = kRenderTable_0017;
        const PlayerMoveItemDesc *const *item_table = item_table_raw;
        s16 target_weapon;

        sub_actor = actor->sub_actor_1bc;
        target_weapon = sub_actor->equipped_weapon_71c;

        if ((sub_actor->weapon_slot_5c0 != target_weapon) ||
            (scene_reg->mode != PLAYER_MOVE_SCENE_MODE_KEEP)) {
            sub_actor->weapon_slot_5c0 = target_weapon;
            pose->slot_2c = item_table[target_weapon]->slot_40;
            pose->slot_138 = 0;
            pose->slot_11c = 0;
            pose->slot_128 = 0;
            pose->slot_118 = item_table[sub_actor->weapon_slot_5c0]->slot_44;

            if ((u32)(s32)target_weapon < PLAYER_MOVE_WEAPON_PAIR_LIMIT) {
                PlayerMove_Update_0104(actor_raw);
            }
        }

        WorldEvt_Update_0016(actor_raw, pose_raw, 0U);
    }
}

void PlayerMove_Update_0115(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;
    const PlayerMoveState *pose = pose_raw;
    void *item_table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = item_table_raw;

    if (pose->anim_done_flag != 0) {
        PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
        const s16 *ammo_id_ptr = item_table[sub_actor->weapon_slot_5c0]->ammo_id_ptr_20;
        s16 ammo_id = (ammo_id_ptr != NULL) ? *ammo_id_ptr : -1;
        s32 current_ammo = ActorSlot_Get_0060(sub_actor, (s32)ammo_id, 0);

        ActorSlot_Get_0061((s32)(uintptr_t)sub_actor, (s32)ammo_id, current_ammo);
        WorldEvt_Update_0016(actor_raw, pose_raw, 2U);
    }
}

s32 PlayerMove_Update_0116(s32 target_id) {
    s32 count = (s32)(uintptr_t)CoreCmd_Stub_0101(gWorldState_0099);
    s32 index;

    for (index = 0; index < count; index++) {
        if ((s32)(uintptr_t)CoreCmd_Get_0102((s32)(uintptr_t)gWorldState_0099, index) == target_id) {
            return 1;
        }
    }

    return 0;
}

void PlayerMove_Update_0117(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;
    const PlayerMoveState *pose = pose_raw;
    const PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    u8 pose_index = sub_actor->pose_index_565;
    u32 scaled_index;
    s32 pose_result;

    if (sub_actor->weapon_slot_5c0 == PLAYER_MOVE_ALT_POSE_SLOT) {
        pose_index = PLAYER_MOVE_ALT_POSE_SLOT;
    }

    scaled_index = (u32)((pose->scale_40 * PLAYER_MOVE_POSE_SCALE_INV) + PLAYER_MOVE_POSE_SCALE_BIAS);
    pose_result = AnimPose_Get_0108((s32)pose_index, (s32)(scaled_index & 0xFFU));

    if ((sub_actor->flags_66c & PLAYER_MOVE_POSE_SUPPRESS_FLAG) == 0U) {
        switch ((u8)pose_result) {
        case 1U:
            WorldEvt_Update_0016(actor_raw, pose_raw, 7U);
            break;
        case 2U:
            WorldEvt_Update_0016(actor_raw, pose_raw, 8U);
            break;
        case 3U:
            WorldEvt_Update_0016(actor_raw, pose_raw, 9U);
            break;
        default:
            break;
        }
    }
}

void PlayerMove_Update_0118(void *actor_raw, void *pose_raw) {
    const PlayerMoveState *pose = pose_raw;

    if (pose->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, pose_raw, 2U);
    }
}

void PlayerMove_Get_0119(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    u8 counter = sub_actor->slot_564;

    if (counter >= 2U) {
        sub_actor->slot_564 = (u8)(counter - 2U);
    } else {
        sub_actor->slot_564 = 0U;
    }
}

void PlayerMove_Step_0120(void *actor_raw) {
    /* In the ROM binary, this label is the stack-frame prologue directly entering PlayerMove_Update_0121. */
    PlayerMove_Update_0121(actor_raw);
}

void PlayerMove_Update_0121(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0006, actor->desc->event_mask_86);
}

void PlayerMove_Update_0122(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0007, actor->desc->event_mask_86);
}

void PlayerMove_Update_0123(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0008, actor->desc->event_mask_86);
}

void PlayerMove_Update_0124(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0012, actor->desc->event_mask_a2);
}

void PlayerMove_Update_0125(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0013, actor->desc->event_mask_a2);
}

void PlayerMove_Update_0126(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0014, actor->desc->event_mask_a2);
}

void PlayerMove_Update_0127(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0015, actor->desc->event_mask_a4);
}

void PlayerMove_Update_0128(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    PlayerMove_TriggerMaskedEvent(actor_raw, kPlayerTable_0016, actor->desc->event_mask_a4);
}
