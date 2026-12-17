/* Swept actor/quad collision probes and item/weapon pickup dispatch handlers. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/swept_quad_pickup_probe.h"

static s32 RenderLight_FloatToBits(f32 value) {
    s32 bits = 0;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void RenderLight_RecordHitState(RenderLightSweepQuery *query, void *target_actor) {
    RenderLightHitState *hit_state = (RenderLightHitState *)(uintptr_t)(u32)gAnimState_0031;

    query->hit_sub_34 = &hit_state->vec_08;
    query->hit_sub_38 = &hit_state->aux_hit_word_04;
    query->hit_sub_3c = &hit_state->hit_index_14;
    query->part_index_40 = -1;
    query->hit_state_44 = hit_state;
    query->hit_actor_48 = target_actor;
}

static s32 RenderLight_CheckCapHit(
    RenderLightSweepQuery *query,
    RenderLightActor *origin,
    f32 target_x,
    f32 target_z,
    f32 combined_radius,
    f32 cap_y,
    f32 start_y,
    Vec3f *cap_normal,
    s32 response_type
) {
    f32 t = (cap_y - start_y) / query->delta.y;
    Vec3f hit_pos;
    f32 dx;
    f32 dz;

    if (!(t < query->best_t)) {
        return 0;
    }

    Math_Calc_0009(&hit_pos, t, &origin->pos, &query->target_pos);
    dx = target_x - hit_pos.x;
    dz = target_z - hit_pos.z;
    if (((dx * dx) + (dz * dz)) >= (combined_radius * combined_radius)) {
        return 0;
    }

    return RenderFx_Dispatch_0081(query, cap_normal, &hit_pos, 0, response_type, 0.0f, 1);
}

static void RenderLight_EmitPickupAlert(
    const RenderLightActor *actor,
    RenderLightIntSlot *text_id_ptr,
    s16 sound_id,
    s32 broadcast_all
) {
    Camera_Get_0019(
        actor->camera,
        RENDER_LIGHT_FLASH_ALPHA,
        RENDER_LIGHT_FLASH_R,
        RENDER_LIGHT_FLASH_G,
        RENDER_LIGHT_FLASH_B,
        RENDER_LIGHT_FLASH_PARAM,
        RENDER_LIGHT_FLASH_PARAM,
        RENDER_LIGHT_FLASH_FADE_OUT
    );

    if (text_id_ptr != NULL) {
        if (broadcast_all != 0) {
            ActorSlot_Update_0028(gRenderState_0108, text_id_ptr);
        } else {
            Camera_Update_0036(gWorldState_0088, (s32)(uintptr_t)actor->camera, text_id_ptr->value);
        }
    }

    if (sound_id != 0) {
        Hud_Update_0112(
            sound_id,
            RenderLight_FloatToBits(actor->pos.x),
            RenderLight_FloatToBits(actor->pos.y),
            RenderLight_FloatToBits(actor->pos.z),
            0,
            -1
        );
    }
}

void RenderLight_Update_0031(void *query_raw, void *target_raw) {
    RenderLightSweepQuery *query = query_raw;
    RenderLightActor *origin = query->origin_obj;
    void *quad_table_raw = kRenderTable_0011;
    const RenderLightQuadExtractFn *quad_fn = quad_table_raw;
    RenderLightBoxCorners box_corners;
    s32 hit_found = 0;

    RenderLight_Update_0030(target_raw, &box_corners, origin);

    while (*quad_fn != NULL) {
        RenderLightQuad quad;
        Vec3f hit_pos;

        (*quad_fn)(&quad, &box_corners);
        if ((RenderLight_Update_0007(&quad, &origin->pos, &query->target_pos) != 0) &&
            (RenderLight_Update_0009(&quad, &origin->pos, &query->target_pos,
                                     (s32)(uintptr_t)&hit_pos) != 0) &&
            (RenderLight_Update_0010(&quad,
                                     RenderLight_FloatToBits(hit_pos.x),
                                     RenderLight_FloatToBits(hit_pos.y),
                                     RenderLight_FloatToBits(hit_pos.z)) != 0)) {
            hit_found |= RenderFx_Dispatch_0081(
                query,
                &quad.normal,
                &quad,
                1,
                (s32)query->config->mode_04,
                0.0f,
                0
            );
        }

        quad_fn++;
    }

    if (hit_found != 0) {
        RenderLight_RecordHitState(query, target_raw);
        query->update_pos = 0;
    }
}

void RenderLight_Update_0032(void *query_raw, void *bounds_raw, void *target_raw) {
    RenderLightSweepQuery *query = query_raw;
    const RenderLightProbeBounds *bounds = bounds_raw;
    RenderLightActor *target = target_raw;
    RenderLightActor *origin;
    const RenderLightQueryConfig *config;
    f32 target_x = target->pos.x;
    f32 target_z = target->pos.z;
    f32 target_radius = AnimPose_Dispatch_0120(target);
    f32 target_min_y;
    f32 target_max_y;
    f32 combined_radius;
    Vec3f cap_normal = { 0.0f, 0.0f, 0.0f };
    s32 is_orient_actor = 0;
    s32 hit_found = 0;
    s32 response_type;

    if (!(((target_x - target_radius) < bounds->sweep_max_x) &&
          (bounds->sweep_min_x < (target_x + target_radius)) &&
          ((target_z - target_radius) < bounds->sweep_max_z) &&
          (bounds->sweep_min_z < (target_z + target_radius)))) {
        return;
    }

    origin = query->origin_obj;
    config = query->config;

    if ((origin->kind_00 == RENDER_LIGHT_ACTOR_KIND_PLAYER) &&
        (origin->desc->kind == RENDER_LIGHT_DESC_KIND_WORLD_EVT)) {
        if (target->kind_00 == RENDER_LIGHT_ACTOR_KIND_PLAYER) {
            WorldEvt_Update_0005(query, target);
        }
        return;
    }

    if ((target->kind_00 == RENDER_LIGHT_ACTOR_KIND_PLAYER) &&
        (target->desc->kind == RENDER_LIGHT_DESC_KIND_WORLD_EVT)) {
        if (origin->kind_00 == RENDER_LIGHT_ACTOR_KIND_PLAYER) {
            WorldEvt_Update_0010(query, target);
        }
        return;
    }

    if (target->kind_00 == RENDER_LIGHT_ACTOR_KIND_ORIENT) {
        if (RenderLight_Get_0039(target, origin) == 0) {
            return;
        }
        is_orient_actor = 1;
    } else {
        const RenderLightActorDesc *target_desc = target->desc;

        if ((target_desc->kind == 0) &&
            (origin->kind_00 == RENDER_LIGHT_ACTOR_KIND_PLAYER) &&
            (target_desc->payload_18.sub_kind_18 == RENDER_LIGHT_DESC_SUBKIND_QUAD)) {
            RenderLight_Update_0031(query, target);
            return;
        }
    }

    target_min_y = target->pos.y + AnimPose_Calc_0161(target);
    target_max_y = AnimPose_Dispatch_0119(target) + target_min_y;
    combined_radius = bounds->radius + target_radius;

    if ((bounds->sweep_vertical_mask != 0U) && (query->delta.y != 0.0f)) {
        if ((query->cache_mode == RENDER_LIGHT_CACHE_CYLINDER) &&
            (query->cached_radius == combined_radius) &&
            (query->cached_source.x == target->pos.x) &&
            (query->cached_source.y == target->pos.y) &&
            (query->cached_source.z == target->pos.z)) {
            return;
        }

        if ((bounds->start_max_y <= target_min_y) && (target_min_y < bounds->end_max_y)) {
            cap_normal.y = -1.0f;
            hit_found |= RenderLight_CheckCapHit(
                query,
                origin,
                target_x,
                target_z,
                combined_radius,
                target_min_y,
                bounds->start_max_y,
                &cap_normal,
                RENDER_LIGHT_RESP_PASSTHROUGH
            );
        }

        if ((target_max_y <= bounds->start_min_y) && (bounds->end_min_y < target_max_y)) {
            cap_normal.y = 1.0f;
            if ((target->desc->flags_04 & RENDER_LIGHT_DESC_LANDABLE_FLAG) != 0U) {
                if (RenderLight_CheckCapHit(
                        query,
                        origin,
                        target_x,
                        target_z,
                        combined_radius,
                        target_max_y,
                        bounds->start_min_y,
                        &cap_normal,
                        RENDER_LIGHT_RESP_SLIDE) != 0) {
                    hit_found |= 1;
                    if (origin->vel.y < 0.0f) {
                        origin->vel.y = 0.0f;
                        origin->standing_actor_3c = target;
                    }
                }
            } else {
                hit_found |= RenderLight_CheckCapHit(
                    query,
                    origin,
                    target_x,
                    target_z,
                    combined_radius,
                    target_max_y,
                    bounds->start_min_y,
                    &cap_normal,
                    RENDER_LIGHT_RESP_PASSTHROUGH
                );
            }
        }
    }

    response_type = (is_orient_actor != 0)
                        ? RENDER_LIGHT_RESP_PASSTHROUGH
                        : (s32)config->mode_04;
    hit_found |= RenderFx_Update_0082(
        query,
        &target->pos,
        combined_radius,
        1,
        target_max_y - bounds->local_min_y,
        target_min_y - bounds->local_max_y,
        1,
        response_type,
        0.0f,
        1
    );

    if (hit_found != 0) {
        const RenderLightHitState *hit_state =
            (const RenderLightHitState *)(uintptr_t)(u32)gAnimState_0031;

        if (hit_state->actor_00 != NULL) {
            RenderLight_Calc_0002(&query->best_t);
        } else {
            RenderLight_RecordHitState(query, target);
        }

        if (bounds->sweep_vertical_mask != 0U) {
            query->hit_kind = RENDER_LIGHT_HIT_CYLINDER;
            query->hit_source = target->pos;
            query->hit_radius = combined_radius;
        }
    }
}

void RenderLight_Update_0033(void *query_raw) {
    RenderLightSweepQuery *query = query_raw;
    const RenderLightQueryConfig *config = query->config;
    const void *config_raw = query->config;
    const void *disabled_cfg_raw = &gRenderState_0083;
    RenderLightActor *origin;
    RenderLightProbeBounds bounds;
    void *scene_raw = gSceneRegistry;
    RenderLightSceneRegistry *scene = scene_raw;
    s32 actor_count;
    s32 idx;

    if ((config->mode_04 == 0) ||
        ((config->flags_00 & RENDER_LIGHT_CFG_DISABLED) != 0U) ||
        (config_raw == disabled_cfg_raw)) {
        return;
    }

    origin = query->origin_obj;
    actor_count = gRenderState_0101;
    RenderLight_Update_0034(query, &bounds);

    for (idx = 0; idx < actor_count; idx++) {
        RenderLightActor *target = scene->actors[idx];

        if (target == origin) {
            continue;
        }

        switch (target->kind_00) {
        case RENDER_LIGHT_ACTOR_KIND_PLAYER:
            if (((config->flags_00 & RENDER_LIGHT_CFG_SKIP_UNFROZEN) != 0U) &&
                (target->timer_154 == 0)) {
                break;
            }
            if ((target->flags_e0 & RENDER_LIGHT_ACTOR_FLAG_COLLIDE) != 0U) {
                RenderLight_Update_0032(query, &bounds, target);
            }
            break;

        case RENDER_LIGHT_ACTOR_KIND_ORIENT:
            if ((config->flags_00 & RENDER_LIGHT_CFG_ORIENT_ALLOW) != 0U) {
                RenderLight_Update_0032(query, &bounds, target);
            }
            break;

        case RENDER_LIGHT_ACTOR_KIND_ATTACH:
        default:
            RenderLight_Update_0032(query, &bounds, target);
            break;
        }
    }
}

void RenderLight_Update_0034(void *query_raw, void *bounds_raw) {
    const RenderLightSweepQuery *query = query_raw;
    RenderLightProbeBounds *bounds = bounds_raw;
    const RenderLightActor *origin = query->origin_obj;
    const RenderLightQueryConfig *config = query->config;
    f32 radius;
    f32 min_x;
    f32 max_x;
    f32 min_z;
    f32 max_z;

    radius = AnimPose_Dispatch_0120(query->origin_obj);
    bounds->radius = radius;
    bounds->sweep_vertical_mask = config->flags_00 & RENDER_LIGHT_CFG_VERT_SWEEP;
    bounds->local_min_y = AnimPose_Calc_0161(query->origin_obj);
    bounds->local_max_y = bounds->local_min_y + AnimPose_Dispatch_0119(query->origin_obj);
    bounds->start_min_y = origin->pos.y + bounds->local_min_y;
    bounds->start_max_y = origin->pos.y + bounds->local_max_y;
    bounds->end_min_y = query->target_pos.y + bounds->local_min_y;
    bounds->end_max_y = query->target_pos.y + bounds->local_max_y;

    min_x = (query->target_pos.x <= origin->pos.x) ? query->target_pos.x : origin->pos.x;
    max_x = (origin->pos.x <= query->target_pos.x) ? query->target_pos.x : origin->pos.x;
    min_z = (query->target_pos.z <= origin->pos.z) ? query->target_pos.z : origin->pos.z;
    max_z = (origin->pos.z <= query->target_pos.z) ? query->target_pos.z : origin->pos.z;

    bounds->sweep_min_x = min_x - radius;
    bounds->sweep_max_x = max_x + radius;
    bounds->sweep_min_z = min_z - radius;
    bounds->sweep_max_z = max_z + radius;
}

s32 RenderLight_Get_0035(void *actor_raw, void *target_raw, s32 type_id) {
    const RenderLightActor *actor = actor_raw;
    const RenderLightActor *target = target_raw;
    void *table12_raw = kRenderTable_0012;
    void *table13_raw = kRenderTable_0013;
    void *table14_raw = kRenderTable_0014;
    void *table15_raw = kRenderTable_0015;
    RenderLightTable14Entry *entry12 = table12_raw;
    RenderLightTable10Entry *entry13 = table13_raw;
    RenderLightTable14Entry *entry14 = table14_raw;
    RenderLightTable0CEntry *entry15 = table15_raw;
    s32 result = 0;
    s32 idx;

    for (idx = 0; idx < RENDER_LIGHT_TABLE12_COUNT; idx++, entry12++) {
        if ((s32)entry12->type_id == type_id) {
            result = entry12->handler(actor_raw, entry12, -1);
            break;
        }
    }
    if (result != 0) {
        return result;
    }

    for (idx = 0; idx < RENDER_LIGHT_TABLE13_COUNT; idx++, entry13++) {
        if ((s32)entry13->type_id == type_id) {
            if ((entry13->slot_08 != 5) || (actor->surface == target->surface)) {
                result = entry13->handler(actor_raw, entry13, -1);
            }
            break;
        }
    }
    if (result != 0) {
        return result;
    }

    for (idx = 0; idx < RENDER_LIGHT_TABLE14_COUNT; idx++, entry14++) {
        if ((s32)entry14->type_id == type_id) {
            result = entry14->handler(actor_raw, entry14, -1);
            break;
        }
    }
    if (result != 0) {
        return result;
    }

    for (idx = 0; idx < RENDER_LIGHT_TABLE15_COUNT; idx++, entry15++) {
        if ((s32)entry15->type_id == type_id) {
            result = entry15->handler(actor_raw, entry15, target_raw);
            break;
        }
    }

    return result;
}

s32 RenderLight_Update_0036(void *actor_raw, void *entry_raw) {
    RenderLightActor *actor = actor_raw;
    const RenderLightWeaponPickupEntry *entry = entry_raw;
    void *item_table_raw = kRenderTable_0017;
    const RenderLightItemDesc *const *item_table = item_table_raw;
    const RenderLightItemDesc *item_desc;
    s16 ammo_type = entry->ammo_type;
    s16 weapon_id = entry->weapon_id;
    s32 ammo_applied = 0;
    s8 prev_owned;

    if ((ammo_type != -1) && (actor->owned_weapons[weapon_id] != 0)) {
        ammo_applied = ActorSlot_Get_0061(
            (s32)(uintptr_t)actor,
            (s32)ammo_type,
            (s32)entry->ammo_amount
        );
    }

    if ((PlayerMove_Get_0093((u32)(s32)weapon_id) != 0) &&
        (actor->owned_weapons[weapon_id] != 0) &&
        ((u32)actor->pickup_count_565 < RENDER_LIGHT_PICKUP_MAX_COUNT)) {
        actor->pickup_count_565 = (u8)(actor->pickup_count_565 + 1U);
        RenderLight_EmitPickupAlert(actor, entry->text_id_ptr, entry->sound_id, 0);
        return 1;
    }

    item_desc = item_table[weapon_id];
    if ((gActorFreezeFlag == 1U) && ((item_desc->flags_14 & RENDER_LIGHT_ITEM_FREEZE_BIT) == 0U)) {
        return 0;
    }

    prev_owned = actor->owned_weapons[weapon_id];
    actor->owned_weapons[weapon_id] = 1;

    if (actor->weapon_limit_5c0 < weapon_id) {
        u32 switch_mask = ((actor->flags_150 & RENDER_LIGHT_ACTOR_ALT_WEAPON) != 0U)
                              ? RENDER_LIGHT_ITEM_SWITCH_BIT2
                              : RENDER_LIGHT_ITEM_SWITCH_BIT1;

        if (((item_desc->flags_14 & switch_mask) != 0U) &&
            (gActorFreezeFlag != 1U) &&
            (prev_owned == 0)) {
            actor->equipped_weapon_71c = (u16)weapon_id;
        }
    }

    RenderLight_EmitPickupAlert(actor, entry->text_id_ptr, entry->sound_id, 0);

    if (ammo_applied == 0) {
        ActorSlot_Get_0061((s32)(uintptr_t)actor, (s32)ammo_type, (s32)entry->ammo_amount);
    }

    return 1;
}

/* Note: in the original binary, an unreferenced kRenderTable_0012 lookup helper follows this return. */
s32 RenderLight_Update_0037(void *actor_raw, void *entry_raw) {
    RenderLightActor *actor = actor_raw;
    const RenderLightTable0CEntry *entry = entry_raw;
    s32 is_special_a = 0;
    s32 is_flag_one;

    if (entry->type_id == RENDER_LIGHT_EVT_CAMERA) {
        RenderLight_EmitPickupAlert(actor, entry->text_id_ptr, entry->sound_id, 0);
        return 1;
    }

    if (entry->type_id == RENDER_LIGHT_EVT_SPECIAL_A) {
        is_special_a = 1;
    }

    is_flag_one = (actor->team_id_7f0 == 1U) ? 1 : 0;
    if (is_special_a != 0) {
        if ((is_flag_one == 0) || (gRenderState_0114 != 0)) {
            return 0;
        }
    } else if ((is_flag_one != 0) || (gRenderState_0115 != 0)) {
        return 0;
    }

    RenderLight_EmitPickupAlert(actor, entry->text_id_ptr, entry->sound_id, 1);

    if (is_special_a != 0) {
        gRenderState_0114 = 1;
    } else {
        gRenderState_0115 = 1;
    }
    actor->carrying_flag_798 = 1;
    return 1;
}

/* Note: in the original binary, unreferenced kRenderTable_0014 and kRenderTable_0015 lookup helpers follow. */
s32 RenderLight_Get_0038(s32 type_id) {
    void *table13_raw = kRenderTable_0013;
    RenderLightTable10Entry *entry = table13_raw;
    s32 idx;

    for (idx = 0; idx < RENDER_LIGHT_TABLE13_COUNT; idx++, entry++) {
        if ((s32)entry->type_id == type_id) {
            return (s32)(uintptr_t)entry;
        }
    }

    return 0;
}

s32 RenderLight_Get_0039(void *target_raw, void *actor_raw) {
    const RenderLightActor *actor = actor_raw;

    (void)target_raw;
    if ((actor->kind_00 == RENDER_LIGHT_ACTOR_KIND_PLAYER) &&
        ((actor->flags_e0 & RENDER_LIGHT_ACTOR_ORIENT_MASK) != 0U)) {
        return 1;
    }

    return 0;
}

void RenderLight_Update_0040(void *actor_raw, void *pickup_raw) {
    RenderLightActor *pickup = pickup_raw;
    u16 flags_17c = pickup->flags_17c;
    s32 can_collect;

    if ((flags_17c & RENDER_LIGHT_PICKUP_LINKED_BIT) != 0U) {
        can_collect = ((pickup->flags_1b0 & RENDER_LIGHT_PICKUP_STATE_BIT) != 0U) ? 1 : 0;
    } else {
        can_collect = ((flags_17c & RENDER_LIGHT_PICKUP_ACTIVE_BIT) == 0U) ? 1 : 0;
    }

    if (can_collect == 0) {
        return;
    }

    if (RenderLight_Get_0035(actor_raw, pickup_raw, (s32)(uintptr_t)AnimPose_Update_0176(pickup)) != 0) {
        pickup->flags_17c |= RENDER_LIGHT_PICKUP_ACTIVE_BIT;
        if ((pickup->flags_17c & RENDER_LIGHT_PICKUP_LINKED_BIT) != 0U) {
            Anim_Get_0037(pickup);
            return;
        }
        RenderSet_Update_0022(gSceneRegistry, pickup, 1);
        SwarmActor_DispatchEffectSecondary(
            pickup->surface,
            RENDER_LIGHT_DISPATCH_FLAG_400,
            (u32)(uintptr_t)actor_raw
        );
    }
}

s32 RenderLight_Update_0041(void *actor_raw, void *entry_raw) {
    const RenderLightActor *actor = actor_raw;
    const RenderLightTable10Entry *entry = entry_raw;
    s16 slot_id = entry->slot_08;
    s32 applied = 0;

    if (slot_id != -1) {
        applied = ActorSlot_Get_0061((s32)(uintptr_t)actor, (s32)slot_id, (s32)entry->param_0a);
    }

    if (applied != 0) {
        RenderLight_EmitPickupAlert(actor, entry->text_id_ptr, entry->sound_id, 0);
    }

    return applied;
}

s32 RenderLight_Update_0042(void *actor_raw, void *entry_raw) {
    const RenderLightActor *actor = actor_raw;
    const RenderLightTable10Entry *entry = entry_raw;
    s32 surface_id = (s32)(uintptr_t)actor->surface;
    s16 slot_id;
    s32 applied = 0;

    if (ActorFx_Update_0051(surface_id) != NULL) {
        return 0;
    }

    slot_id = entry->slot_08;
    if (slot_id != -1) {
        applied = ActorSlot_Get_0061((s32)(uintptr_t)actor, (s32)slot_id, (s32)entry->param_0a);
    }

    if (applied != 0) {
        RenderLight_EmitPickupAlert(actor, entry->text_id_ptr, entry->sound_id, 0);
        CoreCmd_Get_0103(gWorldState_0099, surface_id);
        return 1;
    }

    return 0;
}

s32 RenderLight_Update_0043(void *actor_raw, void *entry_raw) {
    RenderLightActor *actor = actor_raw;
    const RenderLightTable14Entry *entry = entry_raw;
    s32 max_val = entry->param_0c << 8;
    s32 cur_val = actor->stat_57c;
    s32 applied = 0;

    if (cur_val < max_val) {
        s32 next_val = cur_val + (entry->param_08 << 8);

        actor->stat_57c = next_val;
        if (gActorFreezeFlag == 1U) {
            u32 freeze_cap = (u32)(actor->desc->payload_18.max_stat_18 << 8);
            u32 clamped = ((u32)next_val < freeze_cap) ? (u32)next_val : freeze_cap;

            actor->stat_57c = (s32)clamped;
            actor->timer_154 = (s32)clamped;
        } else if (max_val < next_val) {
            actor->stat_57c = max_val;
        }
        applied = 1;
    }

    if (applied != 0) {
        RenderLight_EmitPickupAlert(actor, entry->text_id_ptr, entry->sound_id, 0);
    }

    return applied;
}
