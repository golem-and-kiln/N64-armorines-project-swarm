/* Actor slot list updates, state queries, checkpoint save/restore, and mesh mirror sync. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/slot_checkpoint_sync.h"

void ActorSlot_Update_0039(void *slot_raw, void *target_raw) {
    const SwarmEntitySlot *slot = slot_raw;
    ActorSlotEntity *target = target_raw;
    ActorSlotEntity *entity;

    for (entity = slot->first_entity; entity != NULL; entity = entity->next) {
        if (target != NULL) {
            u8 subtype = target->desc->subtype_18;

            if ((subtype >= ACTOR_SLOT_SUBTYPE_MIN) && (subtype <= ACTOR_SLOT_SUBTYPE_MAX)) {
                void *entity_raw = entity;
                u8 refreshed_subtype;

                WorldEvt_Update_0016(target_raw, &target->flags_150, ACTOR_SLOT_MOUNT_EVENT_66);
                SwarmActor_SetState(entity_raw, (s32)(uintptr_t)target_raw, ACTOR_SLOT_STATE_MOUNT_1F);

                entity->pos = target->pos;
                entity->sector_10 = target->sector_10;
                entity->yaw_5c = target->yaw_5c;
                entity->target_7c4 = target_raw;
                entity->lean_angle_6d8 = target->mount_lean_274;

                refreshed_subtype = target->desc->subtype_18;
                entity->target_type_7c8 = (s32)refreshed_subtype;
                entity->flags_e0 &= ~ACTOR_SLOT_FLAG_MOUNT_CLEAR;

                if (refreshed_subtype == ACTOR_SLOT_SUBTYPE_MAX) {
                    target->health_154 = entity->mount_health_580;
                }

                Boot_Step_0029(ACTOR_SLOT_MOUNT_BOOT_STEP_8);
            }
        }
    }
}

void ActorSlot_Update_0040(void *slot_raw) {
    const SwarmEntitySlot *slot = slot_raw;
    ActorSlotEntity *entity;

    for (entity = slot->first_entity; entity != NULL; entity = entity->next) {
        ActorState_Update_0033(entity, (s32)(uintptr_t)entity);
    }
}

void ActorSlot_Get_0041(void *slot_raw) {
    const SwarmEntitySlot *slot = slot_raw;
    ActorSlotEntity *entity;

    for (entity = slot->first_entity; entity != NULL; entity = entity->next) {
        s32 i;

        entity->saved_5cc = entity->health_57c;
        entity->saved_5d0 = entity->mount_health_580;
        entity->saved_5d4 = entity->checkpoint_stat_584;

        for (i = 0; i < ACTOR_SLOT_AMMO_SLOTS; i++) {
            entity->saved_ammo_5d6[i] = entity->ammo[i];
        }
        for (i = 0; i < ACTOR_SLOT_WEAPON_SLOTS; i++) {
            entity->saved_owned_5f4[i] = entity->owned_weapons[i];
        }
        for (i = 0; i < ACTOR_SLOT_EXTRA_SLOTS; i++) {
            entity->saved_608[i] = entity->extra_slots_5c2[i];
        }

        entity->saved_weapon_limit_606 = entity->weapon_limit_5c0;
    }
}

void ActorSlot_Get_0042(void *slot_raw) {
    const SwarmEntitySlot *slot = slot_raw;
    ActorSlotEntity *entity;
    void *actor_table_raw = kActorTable_0049;
    ActorSlotPtrSlot *actor_table_slot = actor_table_raw;

    for (entity = slot->first_entity; entity != NULL; entity = entity->next) {
        s32 i;

        entity->health_57c = entity->saved_5cc;
        entity->mount_health_580 = entity->saved_5d0;
        entity->checkpoint_stat_584 = entity->saved_5d4;

        for (i = 0; i < ACTOR_SLOT_AMMO_SLOTS; i++) {
            entity->ammo[i] = entity->saved_ammo_5d6[i];
        }
        for (i = 0; i < ACTOR_SLOT_WEAPON_SLOTS; i++) {
            entity->owned_weapons[i] = entity->saved_owned_5f4[i];
        }
        for (i = 0; i < ACTOR_SLOT_EXTRA_SLOTS; i++) {
            entity->extra_slots_5c2[i] = entity->saved_608[i];
        }

        entity->equipped_slot_71c = entity->saved_weapon_limit_606;
    }

    actor_table_slot->value = kActorTable_0003;
}

void ActorSlot_Update_0043(void *slot_raw, s32 run_update) {
    const SwarmEntitySlot *slot = slot_raw;
    const void *world_raw = gWorldState_0094;
    const ActorSlotWorldState94 *world_state = world_raw;
    ActorSlotEntity *entity;

    for (entity = slot->first_entity; entity != NULL; entity = entity->next) {
        if (world_state->active_mask != ACTOR_SLOT_WORLD_MODE_32) {
            entity->health_57c = ACTOR_SLOT_HEALTH_FULL;
        }
        if (run_update != 0) {
            ActorState_Update_0009(entity);
        }
    }
}

void ActorSlot_Update_0044(void *slot_raw) {
    const SwarmEntitySlot *slot = slot_raw;
    s32 actor_id;
    s32 fx_handle;
    ActorSlotEntity *entity;

    if (SwarmContext_GetActiveMode() != 0U) {
        const void *config_raw = gEngineConfig;
        const ActorSlotEngineConfig *config = config_raw;

        actor_id = config->pending_actor_b;
    } else {
        actor_id = gActorState_0077;
    }

    fx_handle = ActorFx_Get_0108(ActorFx_Dispatch_0109(actor_id) + 1);
    for (entity = slot->first_entity; entity != NULL; entity = entity->next) {
        ActorState_Update_0010(entity, fx_handle, 2, 0);
    }
}

s32 ActorSlot_Get_0045(void *slot_raw) {
    const SwarmEntitySlot *slot = slot_raw;
    const ActorSlotEntity *entity;

    for (entity = slot->first_entity; entity != NULL; entity = entity->next) {
        if (entity->health_57c != 0) {
            return 0;
        }
    }

    return 1;
}

s32 ActorSlot_Get_0046(void *slot_raw) {
    const SwarmEntitySlot *slot = slot_raw;
    const ActorSlotEntity *entity;

    for (entity = slot->first_entity; entity != NULL; entity = entity->next) {
        if (entity->state_mode_568 != ACTOR_SLOT_STATE_WAIT_3) {
            return 0;
        }
    }

    return 1;
}

s32 ActorSlot_Get_0047(void *slot_raw) {
    const SwarmEntitySlot *slot = slot_raw;
    const ActorSlotEntity *entity = slot->first_entity;

    if (entity == NULL) {
        return 0;
    }

    while (entity != NULL) {
        if ((u32)(entity->state_mode_568 - ACTOR_SLOT_STATE_HOLD_MIN) >= ACTOR_SLOT_STATE_HOLD_SPAN) {
            return 0;
        }
        entity = entity->next;
    }

    return 1;
}

s32 ActorSlot_Get_0048(void *slot_raw, s8 target_id) {
    const SwarmEntitySlot *slot = slot_raw;
    const ActorSlotEntity *entity;

    for (entity = slot->first_entity; entity != NULL; entity = entity->next) {
        if (((u32)(entity->state_mode_568 - ACTOR_SLOT_STATE_ACTIVE_MIN) < ACTOR_SLOT_STATE_ACTIVE_SPAN) &&
            (entity->port_index_56c == (s32)target_id)) {
            return 1;
        }
    }

    return 0;
}

void ActorSlot_Update_0049(void *slot_raw) {
    const SwarmEntitySlot *slot = slot_raw;
    const ActorSlotEntity *entity;

    for (entity = slot->first_entity; entity != NULL; entity = entity->next) {
        CoreCmd_Update_0078(entity->controller_658);
        CoreCmd_Update_0051(entity->controller_658, ACTOR_SLOT_CMD_FLAG_1);
    }
}

void ActorSlot_Update_0050(void *state_raw, s32 target_value) {
    ActorSlotSyncState *state = state_raw;

    if (state->tracked_value_04 == target_value) {
        state->sync_status_b4 = ACTOR_SLOT_SYNC_ACTIVE;
        Hud_Update_0114(ACTOR_SLOT_HUD_EVENT_012F);
    }
    state->tracked_value_04 = target_value;
}

void ActorSlot_Update_0051(void *state_raw) {
    ActorSlotSyncState *state = state_raw;

    if ((state->sync_status_b4 != 0) && (state->sync_status_b4 != ACTOR_SLOT_SYNC_CLEARED)) {
        state->sync_status_b4 = ACTOR_SLOT_SYNC_CLEARED;
        Hud_Update_0114(ACTOR_SLOT_HUD_EVENT_012F);
    }
}

void ActorSlot_Update_0052(void *actor_raw) {
    const ActorSlotEntity *actor = actor_raw;

    if (actor->health_57c != 0) {
        ActorSlot_Get_0091(actor_raw);
    }
}

void ActorSlot_Update_0053(void *actor_raw) {
    ActorSlotEntity *actor = actor_raw;
    void *timing_raw = kCameraTable_0008;
    ActorSlotFrameTiming *frame_timing = timing_raw;
    const void *gate_raw = gWorldState_0098;
    const ActorSlotWorldGate *world_gate = gate_raw;
    f32 saved_frame_step = frame_timing->frame_step;
    u8 next_counter = (u8)(actor->special_ammo_564 + 1U);
    s32 prev_action_code_7fc;

    if ((u32)next_counter >= ACTOR_SLOT_COUNTER_LIMIT) {
        next_counter = ACTOR_SLOT_COUNTER_MAX;
    }

    actor->special_ammo_564 = next_counter;
    prev_action_code_7fc = actor->action_code_7fc;
    actor->mirror_2b0.flags_e0 &= ~ACTOR_SLOT_MIRROR_FLAG_20000;

    if (world_gate->disabled == 0) {
        RenderMesh_Update_0060((s32)(uintptr_t)&actor->mirror_2b0);
    }
    RenderMesh_Update_0023(&actor->mirror_2b0);

    frame_timing->frame_step = saved_frame_step;
    if (prev_action_code_7fc != actor->action_code_7fc) {
        actor->action_lock_ee = 0;
    }

    actor->mirror_2b0.pos = actor->pos;
    actor->mirror_2b0.yaw_5c = actor->yaw_5c;
    actor->mirror_2b0.sector_10 = actor->sector_10;
    actor->mirror_2b0.quat_4c = actor->quat_4c;
}

f32 ActorSlot_Calc_0054(void *actor_raw) {
    const ActorSlotEntity *actor = actor_raw;
    f32 normalized;

    if (actor->submerge_alert_7e8 != 0) {
        normalized = ACTOR_SLOT_SCALE_ONE_F;
    } else {
        normalized = (actor->submerge_timer_7e0 - ACTOR_SLOT_CALC_BASE_585) * ACTOR_SLOT_CALC_INV_15;
        if (ACTOR_SLOT_SCALE_ONE_D < (f64)normalized) {
            normalized = ACTOR_SLOT_SCALE_ONE_F;
        }
    }

    return (f32)(ACTOR_SLOT_SCALE_ONE_D - (f64)normalized);
}
