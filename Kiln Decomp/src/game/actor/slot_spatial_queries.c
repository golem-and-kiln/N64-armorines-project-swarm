/* Actor entity slot list traversal, spatial queries, and camera/state dispatch helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/slot_spatial_queries.h"

static void ActorSlot_AppendQueueEntry(ActorSlotEntity **entries,
                                       s32 *count,
                                       s32 capacity,
                                       ActorSlotEntity *entity) {
    if (*count != capacity) {
        entries[*count] = entity;
        *count = *count + 1;
    }
}

static ActorSlotEntity *ActorSlot_FindNearestEntity(const ActorSlotContainer *slot,
                                                    f32 target_x,
                                                    f32 target_y,
                                                    f32 target_z,
                                                    s32 require_active,
                                                    const ActorSlotEntity *exclude_entity) {
    f32 best_dist_sq = ACTOR_SLOT_DIST_MAX;
    ActorSlotEntity *best_entity = NULL;
    ActorSlotEntity *entity = slot->first_entity;

    while (entity != NULL) {
        if (((require_active == 0) || (entity->active_57c != 0)) && (entity != exclude_entity)) {
            f32 dx = entity->pos.x - target_x;
            f32 dy = entity->pos.y - target_y;
            f32 dz = entity->pos.z - target_z;
            f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

            if (dist_sq < best_dist_sq) {
                best_dist_sq = dist_sq;
                best_entity = entity;
            }
        }
        entity = entity->next;
    }

    return best_entity;
}

void ActorSlot_Update_0024(void *slot_raw, void *registry_raw) {
    const ActorSlotContainer *slot = slot_raw;
    ActorSlotRenderRegistry *registry = registry_raw;
    ActorSlotEntity *entity = slot->first_entity;

    while (entity != NULL) {
        entity->render_mark_60 = 0;
        entity->mirror_mark_310 = 0;
        if (AnimPose_Get_0118(entity) != 0) {
            ActorSlot_AppendQueueEntry(
                registry->primary_entries,
                &registry->primary_count,
                ACTOR_SLOT_PRIMARY_CAP,
                entity
            );
            ActorSlot_AppendQueueEntry(
                registry->secondary_entries,
                &registry->secondary_count,
                ACTOR_SLOT_SECONDARY_CAP,
                entity
            );
        }
        entity = entity->next;
    }
}

void ActorSlot_Update_0025(void *slot_raw, void *camera_raw) {
    const ActorSlotContainer *slot = slot_raw;
    const ActorSlotCamera *camera = camera_raw;
    ActorSlotEntity *entity;

    SwarmGlobals_ResetState();
    entity = slot->first_entity;
    while (entity != NULL) {
        if ((entity->camera != camera) || (camera->mode_24 == 1) || (CoreCmd_Update_0029() != 0)) {
            ActorState_Update_0013(entity, (s32)(uintptr_t)camera_raw);
        }
        entity = entity->next;
    }
    CoreCtx_Update_0014();
}

void ActorSlot_Update_0026(void *slot_raw, void *camera_raw) {
    const ActorSlotContainer *slot = slot_raw;
    const ActorSlotCamera *camera = camera_raw;
    void *table_raw = kActorTable_0041;
    const ActorSlotIntWord *actor_table = table_raw;
    ActorSlotEntity *entity;

    if (actor_table->value == 0) {
        return;
    }

    entity = slot->first_entity;
    while (entity != NULL) {
        if ((entity->camera == camera) && (camera->mode_24 == 0)) {
            ActorState_Update_0014(entity, camera_raw);
        }
        entity = entity->next;
    }
}

void ActorSlot_Update_0027(void *slot_raw, s32 camera_addr) {
    const ActorSlotContainer *slot = slot_raw;
    ActorSlotCamera *camera = (ActorSlotCamera *)(uintptr_t)(u32)camera_addr;
    ActorSlotEntity *entity;

    Camera_Get_0030(camera_addr);
    entity = slot->first_entity;
    while (entity != NULL) {
        if (entity->camera == camera) {
            ActorState_Update_0028(entity, camera);
        }
        entity = entity->next;
    }
}

void ActorSlot_Update_0028(void *slot_raw, void *text_id_raw) {
    const ActorSlotContainer *slot = slot_raw;
    const ActorSlotIntWord *text_id_ptr = text_id_raw;
    ActorSlotEntity *entity;

    if (text_id_ptr == NULL) {
        return;
    }

    entity = slot->first_entity;
    while (entity != NULL) {
        Camera_Update_0036(gWorldState_0088, (s32)(uintptr_t)entity->camera, text_id_ptr->value);
        entity = entity->next;
    }
}

void ActorSlot_Update_0029(void *slot_raw, void *view_raw) {
    ActorSlot_Update_0092(slot_raw, view_raw);
}

void *SwarmEntitySlot_GetFirstEntity(const SwarmEntitySlot *slot) {
    return slot->first_entity;
}

void *ActorSlot_Get_0030(void *slot_raw) {
    const ActorSlotContainer *slot = slot_raw;
    ActorSlotEntity *entity = slot->first_entity;

    while (entity != NULL) {
        if (entity->desc_570->roulette_selected_40 == 1U) {
            return entity;
        }
        entity = entity->next;
    }

    return NULL;
}

void *ActorSlot_Calc_0031(void *slot_raw, f32 target_x, f32 target_y, f32 target_z) {
    const ActorSlotContainer *slot = slot_raw;

    return ActorSlot_FindNearestEntity(slot, target_x, target_y, target_z, 0, NULL);
}

void *ActorSlot_Calc_0032(void *slot_raw,
                          f32 target_x,
                          f32 target_y,
                          f32 target_z,
                          void *exclude_raw) {
    const ActorSlotContainer *slot = slot_raw;
    const ActorSlotEntity *exclude_entity = exclude_raw;

    return ActorSlot_FindNearestEntity(
        slot,
        target_x,
        target_y,
        target_z,
        1,
        exclude_entity
    );
}

s32 ActorSlot_Get_0033(void *slot_raw, void *entity_raw) {
    const ActorSlotContainer *slot = slot_raw;
    const ActorSlotEntity *entity = entity_raw;

    return (s32)(entity - slot->entities_base);
}

void *ActorSlot_Get_0034(void *slot_raw, s32 target_substate_id) {
    const ActorSlotContainer *slot = slot_raw;
    ActorSlotEntity *entity = slot->first_entity;

    while (entity != NULL) {
        if ((s32)(uintptr_t)entity->substate_658 == target_substate_id) {
            return entity;
        }
        entity = entity->next;
    }

    return NULL;
}

s32 ActorSlot_Get_0035(void *slot_raw) {
    const ActorSlotContainer *slot = slot_raw;
    void *world_raw = gWorldState_0099;
    ActorSlotWorldState *world_state = world_raw;
    const ActorSlotEntity *entity;
    s32 matched_count = 0;

    if ((world_state->completion_latched_20 != 0) || (world_state->completion_gate_1c == 0)) {
        return 0;
    }

    entity = slot->first_entity;
    while (entity != NULL) {
        if (entity->desc_570->completion_ready_3f == 1U) {
            matched_count++;
        }
        entity = entity->next;
    }

    if (matched_count == slot->entity_count) {
        world_state->completion_latched_20 = 1;
        world_state->completion_gate_1c = 0;
        return 1;
    }

    return 0;
}

void ActorSlot_Update_0036(void *slot_raw) {
    const ActorSlotContainer *slot = slot_raw;
    void *world_raw = gWorldState_0099;
    ActorSlotWorldState *world_state = world_raw;
    ActorSlotEntity *entity;

    if ((world_state->completion_gate_1c != 0) || (world_state->completion_latched_20 != 0)) {
        return;
    }

    CoreCmd_Update_0079(0);
    world_state->activated_28 = 1;
    world_state->completion_gate_1c = 1;

    entity = slot->first_entity;
    while (entity != NULL) {
        void *entity_raw = entity;

        SwarmActor_SetState(entity_raw, (s32)(uintptr_t)entity, ACTOR_SLOT_STATE_GROUP_CLEAR);
        entity = entity->next;
    }

    MissionScript_Dispatch_0246(NULL);
}

void ActorSlot_Update_0037(void *slot_raw, s32 param1, s32 param2, s32 param3) {
    const ActorSlotContainer *slot = slot_raw;
    ActorSlotEntity *entity = slot->first_entity;

    while (entity != NULL) {
        ActorState_Update_0010(entity, param1, param2, param3);
        entity = entity->next;
    }
}

void ActorSlot_Update_0038(void *slot_raw) {
    const ActorSlotContainer *slot = slot_raw;
    ActorSlotEntity *entity = slot->first_entity;

    while (entity != NULL) {
        ActorFx_Update_0104(&entity->substate_658->fx_pool_138);
        entity->substate_658->cleared_c8 = 0;
        entity = entity->next;
    }
}
