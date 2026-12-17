/* Actor effect HUD/camera callbacks, scene effect dispatch filtering, and pooled node management. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/scene_effect_callbacks.h"

static f32 ActorFx_BitsToFloat(s32 bits) {
    f32 value = 0.0f;

    memcpy(&value, &bits, sizeof(value));
    return value;
}

static f32 ActorFx_EvaluateNode(ActorFxNode *node, f32 x, f32 y, f32 z) {
    f32 dx = x - node->pos.x;
    f32 dy = y - node->pos.y;
    f32 dz = z - node->pos.z;
    f32 dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    f32 falloff;

    if ((dist == 0.0f) || (node->radius == 0.0f)) {
        falloff = 1.0f;
    } else {
        falloff = 0.0f;
        if (dist < node->radius) {
            falloff = (f32)(1.0 - (f64)(dist / node->radius));
        }
    }

    return (falloff * node->intensity) *
           ActorFx_Calc_0107(&node->channel_a) *
           ActorFx_Calc_0107(&node->channel_b);
}

static void ActorFx_InitNode(
    ActorFxNode *node,
    void *template_raw,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    f32 radius,
    f32 intensity,
    ActorFxNode **owner_slot
) {
    ActorFxTemplateDesc *template_desc = template_raw;

    node->template_desc = template_desc;
    node->pos.x = ActorFx_BitsToFloat(pos_x_bits);
    node->pos.y = ActorFx_BitsToFloat(pos_y_bits);
    node->pos.z = ActorFx_BitsToFloat(pos_z_bits);
    node->radius = radius;
    node->intensity = intensity;
    node->owner_slot = owner_slot;
    if (owner_slot != NULL) {
        *owner_slot = node;
    }

    ActorFx_Step_0105(&node->channel_a, RenderSet_Get_0058(gSceneRegistry, template_desc->channel_a_index));
    ActorFx_Step_0105(&node->channel_b, RenderSet_Get_0058(gSceneRegistry, template_desc->channel_b_index));
}

static s32 ActorFx_StepChannels(ActorFxNode *node) {
    if (ActorFx_Update_0106(&node->channel_a) != 0) {
        return 1;
    }
    if (ActorFx_Update_0106(&node->channel_b) != 0) {
        return 1;
    }
    return 0;
}

void ActorFx_Update_0088(void *command_raw) {
    const ActorFxCommand *cmd = command_raw;

    Hud_Update_0114(cmd->param_06);
}

void ActorFx_Update_0089(void *unused_actor, void *unused_pose, void *command_raw) {
    const ActorFxCommand *cmd = command_raw;

    (void)unused_actor;
    (void)unused_pose;
    Hud_Update_0124((s32)(u16)cmd->param_06);
}

void ActorFx_Update_0090(void *command_raw) {
    const ActorFxCommand *cmd = command_raw;

    Hud_Update_0124((s32)(u16)cmd->param_06);
}

void ActorFx_Get_0091(void *actor_raw) {
    SwarmActorInstance *actor = actor_raw;

    actor->status_flags &= ~ACTOR_FX_ACTOR_FLAG_MASK_BIT;
}

void ActorFx_Get_0092(void *actor_raw) {
    SwarmActorInstance *actor = actor_raw;

    actor->status_flags |= ACTOR_FX_ACTOR_FLAG_MASK_BIT;
}

void ActorFx_Calc_0093(void *unused_actor, void *unused_pose, void *command_raw) {
    const ActorFxCommand *cmd = command_raw;
    void *camera_raw = (ActorFxCameraState *)(uintptr_t)(u32)gWorldState_0089;
    ActorFxCameraState *camera = camera_raw;

    (void)unused_actor;
    (void)unused_pose;
    if ((cmd->flags_0e & ACTOR_FX_CMD_FLAG_SHAKE) != 0U) {
        camera->shake_level = (s32)((f32)cmd->amount_0c * ACTOR_FX_CMD_FIXED_SCALE);
        return;
    }
    camera->shake_level = 0;
}

void ActorFx_Update_0094(
    void *entries_raw,
    s32 count,
    s32 mask_a,
    s32 mask_b,
    s32 allow_mask,
    s32 deny_mask,
    s32 extra_param
) {
    ActorFxSceneEntry *entries = entries_raw;
    void *registry_raw = gSceneRegistry;
    const ActorFxRegistryHeader *registry = registry_raw;
    s32 i;

    for (i = 0; i < count; i++) {
        ActorFxSceneEntry *entry = &entries[i];
        s32 can_process = 1;
        s32 should_trigger = 1;
        u32 denied_bits;

        if (registry->mode != ACTOR_FX_SCENE_MODE_SKIP_BITSET) {
            can_process = (RenderSet_Update_0026(gSceneRegistry, entry) == 0);
        }
        if (!can_process) {
            continue;
        }

        if (((entry->flags_0e & ACTOR_FX_ENTRY_FLAG_LOCKED) == 0U) &&
            (mask_b != 0) &&
            ((entry->flags_00 & (u32)mask_b) != 0U)) {
            u8 group_id = entry->group_id_10;

            entry->flags_0e = (u16)(entry->flags_0e | ACTOR_FX_ENTRY_FLAG_MARKED);
            if ((group_id != 0U) && (RenderSet_Get_0039(gSceneRegistry, (s32)group_id) != 0)) {
                RenderSet_Get_0040(gSceneRegistry);
            }
        }

        if (mask_a != 0) {
            should_trigger = ((entry->flags_00 & (u32)mask_a) != 0U);
        }
        if ((mask_b != 0) && ((entry->flags_00 & (u32)mask_b) == 0U)) {
            should_trigger = 0;
        }

        denied_bits = entry->flags_00 & (u32)deny_mask;
        if ((denied_bits != 0U) && ((denied_bits & (u32)allow_mask) == 0U)) {
            should_trigger = 0;
        }

        if ((entry->flags_0e & ACTOR_FX_ENTRY_FLAG_MASK_11) == ACTOR_FX_ENTRY_FLAG_ACTIVE) {
            should_trigger = 0;
        }

        if (ActorFx_Update_0095(entry, extra_param) == 0) {
            should_trigger = 0;
        }

        if (should_trigger != 0) {
            if (entry->group_id_10 != 0U) {
                if ((entry->flags_0e & ACTOR_FX_ENTRY_FLAG_DISPATCHED) == 0U) {
                    RenderSet_Update_0025(gSceneRegistry, entry, 1);
                    entry->flags_0e = (u16)(entry->flags_0e | ACTOR_FX_ENTRY_FLAG_DISPATCHED);
                    RenderSet_Update_0028(gSceneRegistry, (s32)entry->group_id_10);
                    if (RenderSet_Update_0029(gSceneRegistry, (s32)entry->group_id_10) != 0) {
                        RenderSet_Update_0038(gSceneRegistry, (s32)entry->group_id_10);
                    }
                }
            } else {
                ActorFx_Update_0079(entry);
            }
        }
    }
}

s32 ActorFx_Update_0095(void *entry_raw, s32 check_pose) {
    const ActorFxSceneEntry *entry = entry_raw;

    if (((s32)entry->level_id_0a == gActorState_0076) && (check_pose != 0)) {
        void *actors_raw = (ActorFxWorldActor *)(uintptr_t)(u32)gActorState_0075;
        const ActorFxWorldActor *actors = actors_raw;
        const ActorFxWorldActor *actor = &actors[entry->actor_index_04];

        (void)actor;
        if ((entry->kind_15 == ACTOR_FX_KIND_POSE_CHECK) && (entry->sub_kind_16 == 1U)) {
            return AnimPose_Stub_0020();
        }
    }

    return 1;
}

f32 ActorFx_Update_0096(void *pool_raw, f32 x, f32 y, f32 z) {
    const ActorFxPool *pool = pool_raw;
    f32 total = pool->base_intensity;
    u32 int_mask = __osDisableInt();

    if ((SwarmSubsystem_GetActiveValue() != 0U) || (CoreCmd_Calc_0019() != 0)) {
        total = 0.0f;
    } else {
        ActorFxNode *node = (ActorFxNode *)(uintptr_t)pool->active_list.head;

        while (node != NULL) {
            total += ActorFx_EvaluateNode(node, x, y, z);
            node = node->prev;
        }
    }

    __osRestoreInt(int_mask);

    if ((f64)total > 1.0) {
        return 1.0f;
    }
    if ((f64)total < 0.0) {
        return 0.0f;
    }
    return total;
}

void ActorFx_Update_0097(
    void *node_raw,
    void *template_raw,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    f32 radius,
    f32 intensity,
    void *owner_slot_raw
) {
    ActorFxNode *node = node_raw;
    ActorFxNode **owner_slot = owner_slot_raw;

    ActorFx_InitNode(
        node,
        template_raw,
        pos_x_bits,
        pos_y_bits,
        pos_z_bits,
        radius,
        intensity,
        owner_slot
    );
}

void ActorFx_Stub_0098(void *node_raw, s32 owner_slot_addr) {
    ActorFxNode *node = node_raw;

    node->owner_slot = (ActorFxNode **)(uintptr_t)(u32)owner_slot_addr;
}

s32 ActorFx_Update_0099(s32 node_addr) {
    ActorFxNode *node = (ActorFxNode *)(uintptr_t)(u32)node_addr;

    return ActorFx_StepChannels(node);
}

f32 ActorFx_Update_0100(void *node_raw, f32 x, f32 y, f32 z) {
    ActorFxNode *node = node_raw;

    return ActorFx_EvaluateNode(node, x, y, z);
}

void ActorFx_Update_0101(void *pool_raw, void *nodes_raw, s32 count) {
    ActorFxPool *pool = pool_raw;
    ActorFxNode *nodes = nodes_raw;
    u32 int_mask = __osDisableInt();
    s32 i;

    ListHead_Init(&pool->free_list, 0U, 4U);
    ListHead_Init(&pool->active_list, 0U, 4U);

    for (i = 0; i < count; i++) {
        CoreList_Get_0002(&pool->free_list, (s32)(uintptr_t)&nodes[i]);
    }

    pool->base_intensity = 0.0f;
    __osRestoreInt(int_mask);
}

s32 ActorFx_Update_0102(
    s32 pool_addr,
    void *template_raw,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    f32 radius,
    f32 intensity,
    s32 owner_slot_addr
) {
    ActorFxPool *pool = (ActorFxPool *)(uintptr_t)(u32)pool_addr;
    u32 int_mask = __osDisableInt();
    ActorFxNode *node = (ActorFxNode *)(uintptr_t)pool->free_list.head;

    if (node != NULL) {
        ActorFxNode **owner_slot = (ActorFxNode **)(uintptr_t)(u32)owner_slot_addr;

        ListHead_Remove(&pool->free_list, node);
        CoreList_Get_0002(&pool->active_list, (s32)(uintptr_t)node);
        ActorFx_InitNode(
            node,
            template_raw,
            pos_x_bits,
            pos_y_bits,
            pos_z_bits,
            radius,
            intensity,
            owner_slot
        );
    }

    __osRestoreInt(int_mask);
    return (s32)(uintptr_t)node;
}

void ActorFx_Update_0103(void *pool_raw) {
    ActorFxPool *pool = pool_raw;
    u32 int_mask = __osDisableInt();
    ActorFxNode *node = (ActorFxNode *)(uintptr_t)pool->active_list.head;

    while (node != NULL) {
        ActorFxNode *next_node = node->prev;

        if (ActorFx_StepChannels(node) != 0) {
            if (node->owner_slot != NULL) {
                *node->owner_slot = NULL;
            }
            ListHead_Remove(&pool->active_list, node);
            CoreList_Get_0002(&pool->free_list, (s32)(uintptr_t)node);
        }

        node = next_node;
    }

    __osRestoreInt(int_mask);
}
