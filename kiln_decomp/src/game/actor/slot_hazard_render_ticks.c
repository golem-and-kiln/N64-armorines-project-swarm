/* Actor slot descriptor resolution, render-set updates, hazard ticks, and animation rate helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/slot_hazard_render_ticks.h"

static const ActorSlotDesc *ActorSlot_ResolveDescriptor(ActorSlotEntity *actor) {
    s32 desc_addr = RenderSet_Update_0061(
        gSceneRegistry,
        ACTOR_SLOT_DESC_FILTER_PLAYER,
        actor->variant_id_578
    );

    if (desc_addr == 0) {
        desc_addr = RenderSet_Update_0061(
            gSceneRegistry,
            ACTOR_SLOT_DESC_FILTER_PLAYER,
            ACTOR_SLOT_DESC_FILTER_ANY
        );
        if (desc_addr == 0) {
            desc_addr = RenderSet_Update_0061(
                gSceneRegistry,
                ACTOR_SLOT_DESC_FILTER_ANY,
                ACTOR_SLOT_DESC_FILTER_ANY
            );
        }
    }

    return (const ActorSlotDesc *)(uintptr_t)(u32)desc_addr;
}

void ActorSlot_Update_0071(void *actor_raw, void *vec_raw) {
    ActorSlotEntity *actor = actor_raw;
    Vec3f *vec = vec_raw;
    Vec3f local_vec = *vec;

    Math_Calc_0022(&actor->camera->transform_mtx, &local_vec, vec);
}

void ActorSlot_Update_0072(void *actor_raw) {
    ActorSlotEntity *actor = actor_raw;
    const ActorSlotDesc *desc = ActorSlot_ResolveDescriptor(actor);

    actor->desc = desc;
    actor->scale = desc->scale_38;
}

void ActorSlot_Update_0073(void *actor_raw) {
    ActorSlotEntity *actor = actor_raw;
    void *world_raw = gWorldState_0093;
    const ActorSlotWorldState *world = world_raw;
    void *table_raw = kActorTable_0009;
    const s32 *model_table = table_raw;
    s32 model_id;

    if (world->mode_19 != ACTOR_SLOT_WORLD_MODE_ALT) {
        if (actor->profile_570->role_32 == 0) {
            model_id = (SwarmContext_GetActiveMode() != 0U)
                ? (s32)ACTOR_SLOT_MODEL_SINGLE_LOW
                : (s32)ACTOR_SLOT_MODEL_MULTI_LOW;
        } else {
            model_id = (SwarmContext_GetActiveMode() != 0U)
                ? (s32)ACTOR_SLOT_MODEL_SINGLE_HIGH
                : (s32)ACTOR_SLOT_MODEL_MULTI_HIGH;
        }
    } else if ((world->alt_model_gate_22c != 0) && (actor->profile_570->alt_model_flag_40 != 0U)) {
        model_id = model_table[0];
    } else {
        model_id = model_table[actor->desc->model_table_idx_0c];
    }

    /* Original assembly also loads actor->anim_id_7fc into $a3, which RenderSet_Update_0011 omits. */
    RenderSet_Update_0011(gSceneRegistry, actor_raw, (u16)model_id);
}

s32 ActorSlot_Get_0074(void) {
    return gRenderState_0110;
}

s32 ActorSlot_Get_0075(s32 slot_id) {
    if ((slot_id >= ACTOR_SLOT_SPECIAL_MIN) && (slot_id < ACTOR_SLOT_SPECIAL_MAX)) {
        return 1;
    }

    return 0;
}

s32 ActorSlot_Get_0076(void *actor_raw) {
    const ActorSlotEntity *actor = actor_raw;
    const ActorSlotCamera *camera = actor->camera;

    if (camera == NULL) {
        return 0;
    }

    return (camera->active_block_564 != 0U) ? 1 : 0;
}

s32 ActorSlot_Get_0077(void *actor_raw) {
    const ActorSlotEntity *actor = actor_raw;
    void *gate_raw = gWorldState_0098;
    const ActorSlotWorldGate *world_gate = gate_raw;
    const ActorSlotCamera *camera;
    const ActorSlotTarget *target;
    void *default_desc;

    if (world_gate->disabled != 0) {
        return 1;
    }

    camera = actor->camera;
    if (camera == NULL) {
        return 0;
    }

    target = camera->target_554;
    if (target == NULL) {
        return 0;
    }

    default_desc = &gActorState_0005;
    if (target->desc_14 == default_desc) {
        return 0;
    }

    return 1;
}

void ActorSlot_Update_0078(void *actor_raw) {
    ActorSlotEntity *actor = actor_raw;
    const ActorSlotDesc *desc = ActorSlot_ResolveDescriptor(actor);
    s32 scaled_health;

    actor->desc = desc;
    actor->scale = desc->scale_38;
    scaled_health = desc->base_health_18 << 8;
    actor->health_57c = scaled_health;
    actor->hit_state_161 = -1;
    actor->health_154 = actor->desc->base_health_18 << 8;
}

void ActorSlot_Update_0079(void *actor_raw) {
    ActorSlotEntity *actor = actor_raw;
    void *table_raw = kRenderTable_0017;
    const ActorSlotItemDesc *const *item_table = table_raw;
    u16 model_id = item_table[actor->weapon_id_5c0]->model_id_04;

    /* Original assembly also loads actor->slot_42c->render_arg_10 into $a3, which RenderSet_Update_0011 omits. */
    RenderSet_Update_0011(gSceneRegistry, actor->secondary_actor_2b0, model_id);
}

void ActorSlot_Update_0080(void *actor_raw, s32 unused_delta_flag) {
    ActorSlotEntity *actor = actor_raw;

    (void)unused_delta_flag;

    if ((actor->status_flags & ACTOR_SLOT_ANIM_INFO_LOAD_FLAG) != 0U) {
        s32 handle_addr = Boot_Update_0003(
            0,
            actor->anim_info_rom_addr,
            actor->anim_info_rom_size,
            ACTOR_SLOT_ANIM_INFO_TAG,
            0,
            0,
            "player anim object info",
            1
        );

        if (handle_addr != 0) {
            SwarmOffsetTable **info_handle = (SwarmOffsetTable **)(uintptr_t)(u32)handle_addr;
            void *anim_info_entry = SwarmOffsetTable_GetEntry(*info_handle, 0);

            RenderMesh_Update_0041(actor_raw, anim_info_entry);
            Boot_Update_0015(0, info_handle);
        }
    }
}

void ActorSlot_Update_0081(void *actor_raw, void *pose_raw, void *anim_res_raw) {
    ActorSlotEntity *actor = actor_raw;
    const ActorSlotPose *pose = pose_raw;
    const ActorSlotAnimResource *anim_res = anim_res_raw;

    if (anim_res != NULL) {
        u32 pose_flags = pose->flags_150;
        u32 res_active = (u32)anim_res->flags_52 & ACTOR_SLOT_RES_FLAG_ACTIVE;
        u32 pose_active = pose_flags & ACTOR_SLOT_POSE_FLAG_ACTIVE_7;

        if (pose_active == 0U) {
            actor->slot_7e0 = 0.0f;
        }
        if (((pose_flags & ACTOR_SLOT_POSE_FLAG_LOCK_8) == 0U) && (res_active != 0U)) {
            ActorSlot_Update_0084(actor_raw, pose_raw);
        }
        if ((pose_active != 0U) && (res_active == 0U)) {
            ActorSlot_Update_0082(actor_raw, pose_raw);
        }
    }
}

void ActorSlot_Update_0082(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    void *timing_raw = kCameraTable_0008;
    const ActorSlotCameraTiming *timing = timing_raw;
    f32 next_timer = actor->slot_7e0 + timing->delta_time;

    actor->slot_7e0 = next_timer;
    if (ACTOR_SLOT_ENV_TIMER_LIMIT < next_timer) {
        s32 missing_health = ACTOR_SLOT_ENV_HEALTH_REF - (actor->health_57c >> 8);
        s32 damage_ticks = 1;

        if (missing_health > 0) {
            s32 scaled_ticks = missing_health / ACTOR_SLOT_ENV_DAMAGE_DIVISOR;

            if (scaled_ticks > 0) {
                damage_ticks = scaled_ticks;
            }
        }

        actor->slot_7e8 = 1;
        ActorState_Update_0012(
            actor_raw,
            pose_raw,
            damage_ticks << 8,
            0,
            ACTOR_SLOT_STATE_EVENT_CODE
        );
        actor->slot_7e0 = (f32)((f64)actor->slot_7e0 - ACTOR_SLOT_ENV_TIMER_STEP);
    }
}

s32 ActorSlot_Get_0083(void *actor_raw) {
    const ActorSlotEntity *actor = actor_raw;
    void *table_raw = kRenderTable_0017;
    const ActorSlotItemDesc *const *item_table = table_raw;

    return (item_table[actor->weapon_id_5c0]->preview_model_08 > 0) ? 1 : 0;
}

void ActorSlot_Update_0084(void *actor_raw, void *pose_raw) {
    ActorState_Update_0012(
        actor_raw,
        pose_raw,
        ACTOR_SLOT_STATE_ENTER_PARAM,
        ACTOR_SLOT_STATE_ENTER_FLAGS,
        ACTOR_SLOT_STATE_EVENT_CODE
    );
}

void ActorSlot_Update_0085(void *actor_raw, s32 anim_handle_addr) {
    ActorSlotEntity *actor = actor_raw;
    const SwarmAnimHandle *anim_handle = (const SwarmAnimHandle *)(uintptr_t)(u32)anim_handle_addr;
    void *res_raw = SwarmAnimHandle_QueryResource(anim_handle);

    if (res_raw != NULL) {
        const ActorSlotAnimResource *res = res_raw;
        f32 current_val = actor->eye_height_delta_72c;

        actor->eye_height_delta_72c = (f32)((f64)current_val + ((f64)(res->target_eye_offset_2c - current_val) * ACTOR_SLOT_RATE_BLEND_ALPHA));
    }
}

void ActorSlot_Update_0086(void *actor_raw, void *pose_raw, void *anim_res_raw) {
    ActorSlotEntity *actor = actor_raw;
    const ActorSlotPose *pose = pose_raw;
    const ActorSlotAnimResource *anim_res = anim_res_raw;
    void *world_raw = gWorldState_0093;
    const ActorSlotWorldState *world = world_raw;
    f32 base_rate;

    if (actor->state_id_610 < 2U) {
        actor->slot_730 = ACTOR_SLOT_DEFAULT_ANIM_RATE;
        return;
    }

    base_rate = pose->desc->scale_1c;
    actor->slot_730 = base_rate;
    if (world->mode_19 == ACTOR_SLOT_WORLD_MODE_ALT) {
        actor->slot_730 = base_rate * world->speed_scale_1c;
    }

    if (((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_MASK_C0000) == 0U) &&
        (anim_res != NULL) &&
        ((AnimPose_Update_0165(pose_raw) != 0) ||
         (((u32)anim_res->flags_52 & ACTOR_SLOT_RES_FLAG_SCALE_RATE) != 0U))) {
        actor->slot_730 *= anim_res->scale_30;
    }
}
