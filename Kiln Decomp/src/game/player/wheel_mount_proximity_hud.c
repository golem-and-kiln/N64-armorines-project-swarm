/* Player wheel availability, mount/drop transitions, proximity HUD updates, and actor pool setup. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/wheel_mount_proximity_hud.h"

static s32 PlayerMove_FloatToBits(f32 value) {
    union {
        f32 as_float;
        s32 as_bits;
    } converter;

    converter.as_float = value;
    return converter.as_bits;
}

static void PlayerMove_TryFreezeResumeState(PlayerMoveActor *actor) {
    void *actor_raw = actor;
    SwarmActorInstance *actor_base = actor_raw;

    if ((gActorFreezeFlag != PLAYER_MOVE_FREEZE_MODE_1) ||
        (actor->slot_ee != 0) ||
        (actor->sub_info->special_role_40 != 0U)) {
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)actor_raw, PLAYER_MOVE_STATE_0F);
    }
}

void PlayerMove_Update_0065(void *wheel_raw, s32 actor_addr) {
    PlayerMoveWheel *wheel = wheel_raw;
    PlayerMoveActor *actor = (PlayerMoveActor *)(uintptr_t)(u32)actor_addr;
    s32 index;

    for (index = 0; index < wheel->entry_count; index++) {
        s32 slot_id = wheel->entries[index].slot_index;

        if (ActorSlot_Update_0058(actor, slot_id) == 0) {
            wheel->entries[index].available = 0;
        } else {
            wheel->entries[index].available = 1;
        }

        if (PlayerMove_Stub_0094((u32)slot_id) != 0) {
            wheel->entries[index].available = 1;
        }
    }
}

s32 PlayerMove_Get_0066(void *actor_raw, s32 slot_index) {
    const PlayerMoveActor *actor = actor_raw;
    void *table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = table_raw;
    const PlayerMoveItemDesc *desc = item_table[slot_index];
    u32 flag_mask;
    s16 linked_slot;

    if (actor->owned_slots[slot_index] == 0) {
        return 0;
    }

    flag_mask = ((actor->flags_400 & PLAYER_MOVE_ACTOR_ALT_MODE_FLAG) != 0U)
        ? PLAYER_MOVE_ITEM_FLAG_ALT
        : PLAYER_MOVE_ITEM_FLAG_NORMAL;
    if ((desc->flags_14 & flag_mask) == 0U) {
        return 0;
    }

    linked_slot = desc->linked_slot;
    if ((actor->owned_slots[linked_slot] != 0) && (slot_index < (s32)linked_slot)) {
        return 0;
    }

    return ((u32)slot_index < PLAYER_MOVE_PRIMARY_SLOT_LIMIT) ? 1 : 0;
}

s32 PlayerMove_Get_0067(s32 slot_id, s32 mode) {
    void *table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = table_raw;
    s16 table_index = (s16)slot_id;

    switch (mode) {
        case PLAYER_MOVE_SLOT_MODE_NORMAL:
            return ((item_table[table_index]->flags_14 & PLAYER_MOVE_ITEM_FLAG_NORMAL) != 0U) ? 1 : 0;
        case PLAYER_MOVE_SLOT_MODE_ALT:
            return ((item_table[table_index]->flags_14 & PLAYER_MOVE_ITEM_FLAG_ALT) != 0U) ? 1 : 0;
        case PLAYER_MOVE_SLOT_MODE_PAIR:
            return (((u32)(slot_id - PLAYER_MOVE_SPECIAL_PAIR_BASE) & 0xFFFFU) <
                    PLAYER_MOVE_SPECIAL_PAIR_SPAN)
                ? 1
                : 0;
        default:
            return 0;
    }
}

void PlayerMove_Update_0068(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    if ((SwarmContext_GetActiveMode() == 0U) &&
        ((actor->flags_670 & PLAYER_MOVE_FLAG_CAMERA_ALERT) != 0U)) {
        void *cam_raw = gWorldState_0088;
        PlayerMoveCameraManager *cam_mgr = cam_raw;
        void *text_slot_raw = kActorTable_0049;
        const PlayerMoveS32Slot *text_slot = text_slot_raw;

        Camera_Update_0038(
            cam_mgr,
            cam_mgr->view_40,
            text_slot->value,
            PLAYER_MOVE_CAMERA_ALERT_TAG,
            PLAYER_MOVE_CAMERA_ALERT_SEC
        );
    }
}

void PlayerMove_Update_0069(void *surface_raw, void *pos_raw) {
    PlayerMoveSurface *surface = surface_raw;
    const Vec3f *pos = pos_raw;
    f32 hud_strength = 0.0f;

    if ((surface != NULL) && (pos != NULL) &&
        ((surface->flags_02 & PLAYER_MOVE_SURFACE_FLAG_ACTIVE) != 0U)) {
        f32 top_height = ActorFx_Update_0007(surface, pos->x, pos->z);
        f32 base_height = ActorFx_Update_0027(surface, pos->x, pos->z);
        f32 delta_height = (f32)(s32)(top_height - base_height);

        if (delta_height < PLAYER_MOVE_PROXIMITY_MAX_DIST) {
            hud_strength = (f32)(PLAYER_MOVE_PROXIMITY_UNIT_ONE -
                                 (f64)(delta_height * PLAYER_MOVE_PROXIMITY_INV_DIST));
        }
    }

    Hud_Update_0136(hud_strength);
}

void PlayerMove_Update_0070(void *actor_raw, void *target_raw) {
    PlayerMoveActor *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;
    PlayerMoveMountTarget *target = target_raw;
    u8 subtype;
    u8 refreshed_subtype;

    if (target == NULL) {
        return;
    }

    subtype = target->desc->subtype_18;
    if ((subtype >= PLAYER_MOVE_MOUNT_SUBTYPE_MIN) && (subtype <= PLAYER_MOVE_MOUNT_SUBTYPE_MAX)) {
        WorldEvt_Update_0016(target, &target->flags_150, PLAYER_MOVE_MOUNT_EVENT_66);
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)target_raw, PLAYER_MOVE_STATE_MOUNT_1F);

        actor->pos = target->pos;
        actor->sector_10 = target->sector_10;
        actor->yaw_5c = target->yaw_5c;
        actor->target_7c4 = target_raw;
        actor->slot_6d8 = target->slot_274;

        refreshed_subtype = target->desc->subtype_18;
        actor->status_flags &= ~PLAYER_MOVE_FLAG_MOUNT_CLEAR;
        actor->target_type_7c8 = (s32)refreshed_subtype;
        if (refreshed_subtype == PLAYER_MOVE_MOUNT_SUBTYPE_MAX) {
            target->slot_154 = actor->slot_580;
        }

        Boot_Step_0029(PLAYER_MOVE_MOUNT_BOOT_STEP_8);
    }
}

s32 PlayerMove_Get_0071(void) {
    return 0;
}

s32 PlayerMove_Update_0072(void *actor_raw, void *pose_raw) {
    SwarmActorInstance *actor_base = actor_raw;
    PlayerMovePoseState *pose = pose_raw;

    if ((pose->vel_y_1c <= 0.0f) && (AnimPose_Update_0165(pose) != 0)) {
        AnimPose_Update_0165(pose);
        Hud_Update_0112(
            PLAYER_MOVE_HUD_DROP_EVENT,
            PlayerMove_FloatToBits(pose->pos.x),
            PlayerMove_FloatToBits(pose->pos.y),
            PlayerMove_FloatToBits(pose->pos.z),
            0,
            -1
        );
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, PLAYER_MOVE_STATE_DROP_2);
        return 1;
    }

    return 0;
}

void PlayerMove_Calc_0073(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;
    f64 speed_x;

    if ((actor->action_code_7fc == PLAYER_MOVE_ACTION_LOCKED_1144) && (actor->slot_ee == 0)) {
        return;
    }

    speed_x = (f64)actor->move_speed_x_680;
    if (PLAYER_MOVE_SPEED_POS_THRESHOLD <= speed_x) {
        actor->action_code_7fc = PLAYER_MOVE_ACTION_FORWARD_8A2;
    } else if (speed_x <= PLAYER_MOVE_SPEED_NEG_THRESHOLD) {
        actor->action_code_7fc = PLAYER_MOVE_ACTION_BACK_8A7;
    } else {
        actor->action_code_7fc = PLAYER_MOVE_ACTION_IDLE_14;
    }
}

void PlayerMove_Update_0074(void *actor_raw, void *pose_raw) {
    PlayerMoveActor *actor = actor_raw;
    PlayerMovePoseState *pose = pose_raw;

    if ((pose->flags_150 & PLAYER_MOVE_POSE_LOCK_MASK) == 0U) {
        f32 surface_height;
        f32 target_height;

        pose->vel_y_1c = 0.0f;
        surface_height = AnimPose_Update_0172(pose);
        target_height = (f32)((f64)surface_height - ((f64)actor->slot_6ec * PLAYER_MOVE_HEIGHT_SCALE_06));
        Math_Calc_0063(&actor->slot_6ac, target_height, PLAYER_MOVE_HEIGHT_SMOOTH_RATE);
    }
}

s32 PlayerMove_Update_0075(void) {
    PlayerMoveActor *actor = (PlayerMoveActor *)(uintptr_t)gActorState_0059;
    void *world_slot_raw = kWorldTable_0011;
    PlayerMoveS32Slot *world_slot = world_slot_raw;
    void *actor_slot_raw = kActorTable_0040;
    PlayerMoveS32Slot *actor_slot = actor_slot_raw;

    PlayerMove_TryFreezeResumeState(actor);
    world_slot->value = 1;
    actor_slot->value = 0;
    return 1;
}

void PlayerMove_Update_0076(void) {
    PlayerMoveActor *actor = (PlayerMoveActor *)(uintptr_t)(u32)gPlayerState_0102;

    PlayerMove_TryFreezeResumeState(actor);
}

void PlayerMove_Get_0077(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;

    actor->action_code_7fc = 1;
    actor->vel.x = 0.0f;
    actor->vel.y = 0.0f;
    actor->vel.z = 0.0f;
    actor->slot_c90 = 0;
    actor->status_flags = (actor->status_flags & ~PLAYER_MOVE_FLAG_BIT_23) | PLAYER_MOVE_FLAG_BIT_24;
}

void PlayerMove_Update_0078(void *pool_raw, s32 player_count) {
    PlayerMoveActorPool *pool = pool_raw;
    s32 alloc_bytes = player_count * PLAYER_MOVE_ACTOR_STRIDE;
    s32 handle_addr;
    const PlayerMoveAllocHandle *handle;
    PlayerMoveActor *actors;

    pool->count_08 = player_count;
    handle_addr = Boot_Update_0012(alloc_bytes, PLAYER_MOVE_ALLOC_FLAGS, (s32)(uintptr_t)"Players");
    handle = (const PlayerMoveAllocHandle *)(uintptr_t)(u32)handle_addr;
    pool->alloc_handle_00 = (u32)handle_addr;
    pool->actors_04 = handle->data_addr;
    actors = (PlayerMoveActor *)(uintptr_t)handle->data_addr;
    AnimPose_Get_0096(actors, 0, alloc_bytes);
}

void PlayerMove_Update_0079(void *pool_raw) {
    PlayerMoveActorPool *pool = pool_raw;

    CoreCmd_Update_0079(0);
    Boot_Update_0017();
    if (pool->alloc_handle_00 != 0U) {
        Boot_Update_0016(0, (PlayerMoveAllocHandle *)(uintptr_t)pool->alloc_handle_00);
        pool->alloc_handle_00 = 0U;
        pool->actors_04 = 0U;
        pool->count_08 = 0;
    }
}

void PlayerMove_Update_0080(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;
    s32 desc_addr;
    const PlayerMoveActorDesc *desc;

    actor->sub_info->special_role_40 = 1U;
    actor->wheel_8c8.active = 0U;
    actor->wheel_8c8.timer = 0.0f;
    actor->wheel_8c8.selected_entry = -1;
    actor->wheel_8c8.fade_08 = 0.0f;
    actor->slot_c80 = 0;

    WorldEvt_Update_0016(actor->mirror_2b0, &actor->flags_400, 1U);

    desc_addr = RenderSet_Update_0061(
        gSceneRegistry,
        PLAYER_MOVE_DESC_FILTER_PLAYER,
        actor->variant_id_578
    );
    if (desc_addr == 0) {
        desc_addr = RenderSet_Update_0061(
            gSceneRegistry,
            PLAYER_MOVE_DESC_FILTER_PLAYER,
            PLAYER_MOVE_DESC_FILTER_ANY
        );
        if (desc_addr == 0) {
            desc_addr = RenderSet_Update_0061(
                gSceneRegistry,
                PLAYER_MOVE_DESC_FILTER_ANY,
                PLAYER_MOVE_DESC_FILTER_ANY
            );
        }
    }

    desc = (const PlayerMoveActorDesc *)(uintptr_t)(u32)desc_addr;
    actor->actor_desc_14 = desc;
    actor->scale_40 = desc->scale_38;
    actor->health_57c = (s32)((u32)desc->base_health_18 << 8);
    actor->slot_161 = -1;
    actor->slot_154 = (s32)((u32)actor->actor_desc_14->base_health_18 << 8);
}
