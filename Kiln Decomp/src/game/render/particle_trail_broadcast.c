/* Particle trail rendering/matrix updaters, scene event broadcast dispatch, hit evaluation, and HUD/sound triggers. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/particle_trail_broadcast.h"

static s32 RenderFx_FloatToBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static f32 RenderFx_BitsToFloat(s32 bits) {
    f32 value;

    memcpy(&value, &bits, sizeof(value));
    return value;
}

static s32 RenderFx_CanTargetReceivePlayerHit(const RenderFxActor *target) {
    if (gActorFreezeFlag == 1U) {
        return 1;
    }
    if ((target->flags_e0 & RENDER_FX_FLAG_PLAYER_ATTACK) == 0U) {
        return 0;
    }

    switch (target->desc->type_id) {
    case 1:
    case 4:
    case 7:
    case 11:
    case 13:
        return 1;
    default:
        return 0;
    }
}

static void RenderFx_InvokeDispatch(
    const RenderFxDispatchEntry *table,
    s32 target_addr,
    s32 source_addr,
    s32 fx_type,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_param0,
    s32 fx_param1
) {
    RenderFxEventFn fn = table[fx_type].fn;

    if (fn != NULL) {
        fn(target_addr, source_addr, fx_type, pos_x, pos_y, pos_z, fx_param0, fx_param1);
    }
}

static void RenderFx_DispatchAnimList(
    const RenderFxDispatchEntry *table,
    s32 target_addr,
    s32 source_addr,
    s32 fx_type,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_param0,
    s32 fx_param1
) {
    void *anim_head_raw = gAnimState_0048;
    RenderFxAnimActor *node = anim_head_raw;

    while (node != NULL) {
        s32 node_addr = (s32)(uintptr_t)node;
        void *sub_raw = node->sub_actor_2b0;
        s32 sub_addr = (s32)(uintptr_t)sub_raw;

        if ((node_addr != target_addr) && (sub_addr != target_addr)) {
            RenderFx_InvokeDispatch(
                table,
                node_addr,
                source_addr,
                fx_type,
                pos_x,
                pos_y,
                pos_z,
                fx_param0,
                fx_param1
            );
        }
        node = node->next_d10;
    }
}

static void RenderFx_RenderTrail(s32 ctx_addr, RenderFxTrail *trail, s32 camera_ctx_addr) {
    if ((trail->flags & RENDER_FX_TRAIL_FLAG_NODE_ATTACH) != 0U) {
        RenderDl_Update_0054(trail);
    }
    if ((trail->flags & RENDER_FX_TRAIL_FLAG_SCALE) != 0U) {
        RenderDl_Update_0053(trail, camera_ctx_addr);
    }
    if (trail->node_count >= 2) {
        if (trail->tex_index_34 >= 0) {
            RenderDl_Update_0055(ctx_addr, trail);
        } else {
            RenderFx_Update_0001(ctx_addr, trail);
        }
    }
}

void RenderFx_Update_0025(void *unused_ctx, void *trail_raw, void *owner_raw) {
    RenderFxTrail *trail = trail_raw;

    (void)unused_ctx;

    if (trail->tex_index_34 != -1) {
        Boot_Update_0057(&trail->tex_desc, trail->tex_index_34);
        if (owner_raw != NULL) {
            RenderDl_Get_0017(owner_raw, &trail->tex_desc);
        }
    }
}

void RenderFx_Calc_0026(void *trail_raw) {
    RenderFxTrail *trail = trail_raw;
    RenderFxOwner *owner = trail->owner;

    if (owner != NULL) {
        if (((trail->flags & RENDER_FX_TRAIL_FLAG_REF_A) != 0U) && (owner->ref_count_11b != 0U)) {
            owner->ref_count_11b--;
        }
        if (((trail->flags & RENDER_FX_TRAIL_FLAG_REF_B) != 0U) && (owner->ref_count_1bd != 0U)) {
            owner->ref_count_1bd--;
        }
    }

    trail->owner = NULL;
    if (trail->life < trail->config->min_life) {
        trail->life = trail->config->min_life;
    }
}

void RenderFx_Update_0027(void *trail_raw, void *node_raw) {
    RenderFxTrail *trail = trail_raw;
    RenderFxTrailNode *node = node_raw;
    RenderFxOwner *owner = node->owner_b0;
    void *sentinel = (RenderFxOwner *)(uintptr_t)(u32)-1;
    void *frame_idx_raw = kBootTable_0027;
    const u32 *frame_buf_idx = frame_idx_raw;
    Matrix4f bone_mtx;
    f32 scale;

    if (owner == NULL) {
        return;
    }

    if (owner == sentinel) {
        u32 curr_idx = *frame_buf_idx;
        u32 prev_idx = curr_idx ^ 1U;

        node->mtx_buffers[curr_idx] = node->mtx_buffers[prev_idx];
        node->owner_b0 = NULL;
    } else {
        CoreCtx_Calc_0028(&bone_mtx, &owner->mtx_buffers[*frame_buf_idx]);
        scale = (owner->desc_100->use_alt_scale != 0)
                    ? RENDER_FX_MATRIX_SCALE_ALT
                    : RENDER_FX_MATRIX_SCALE_BASE;
        Math_Calc_0037(&bone_mtx, scale, scale, scale);
        Math_Calc_0021(&bone_mtx);
        Math_Calc_0033(&bone_mtx, &node->pos);
        if ((trail->flags & RENDER_FX_TRAIL_FLAG_SCALE) != 0U) {
            Math_Update_0034(&bone_mtx, &node->scale);
        } else {
            CoreCtx_Calc_0026(&bone_mtx, &node->mtx_buffers[*frame_buf_idx]);
        }
    }

    node->life = trail->config->node_life;
}

void RenderFx_Update_0028(s32 ctx_addr, void *trail_raw, s32 camera_ctx_addr) {
    RenderFxTrail *trail = trail_raw;

    RenderFx_RenderTrail(ctx_addr, trail, camera_ctx_addr);
}

void RenderFx_Update_0029(s32 ctx_addr, void *trail_raw, s32 owner_addr, s32 bone_mtx_addr) {
    RenderFxTrail *trail = trail_raw;
    RenderFxOwner *owner = trail->owner;
    void *target_owner = (RenderFxOwner *)(uintptr_t)(u32)owner_addr;

    if ((owner == target_owner) && (trail->life > 0.0f)) {
        void *bone_mtx_raw = (RenderFxFixedMtx *)(uintptr_t)(u32)bone_mtx_addr;
        Matrix4f bone_mtx;
        f32 scale;

        CoreCtx_Calc_0028(&bone_mtx, bone_mtx_raw);
        scale = (owner->desc_100->use_alt_scale != 0)
                    ? RENDER_FX_MATRIX_SCALE_ALT
                    : RENDER_FX_MATRIX_SCALE_BASE;
        Math_Calc_0037(&bone_mtx, scale, scale, scale);
        Math_Calc_0021(&bone_mtx);
        RenderDl_Update_0048((RenderFxContext *)(uintptr_t)(u32)ctx_addr, trail, &bone_mtx);
    }
}

void RenderFx_Update_0030(void *ctx_raw, s32 camera_ctx_addr) {
    RenderFxContext *ctx = ctx_raw;
    s32 ctx_addr = (s32)(uintptr_t)ctx;
    RenderFxTrail *trail = ctx->active_head;

    while (trail != NULL) {
        if (trail->tex_index_34 < 0) {
            RenderFx_RenderTrail(ctx_addr, trail, camera_ctx_addr);
        }
        trail = trail->next;
    }

    trail = ctx->active_head;
    while (trail != NULL) {
        if (trail->tex_index_34 > 0) {
            RenderFx_RenderTrail(ctx_addr, trail, camera_ctx_addr);
        }
        trail = trail->next;
    }
}

void RenderFx_Get_0031(
    s32 target_addr,
    s32 source_addr,
    s32 fx_type,
    s32 unused_param,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_param0,
    s32 fx_param1
) {
    void *registry_raw = gSceneRegistry;
    const RenderFxSceneRegistry *registry = registry_raw;
    void *table_raw = kRenderTable_0008;
    const RenderFxDispatchEntry *table = table_raw;
    u32 dispatch_flags;

    (void)unused_param;

    dispatch_flags = table[fx_type].flags;
    if ((registry->mode_00 != RENDER_FX_SCENE_MODE_ACTIVE) &&
        ((dispatch_flags & RENDER_FX_DISPATCH_FORCE_ALL) == 0U)) {
        return;
    }

    if ((dispatch_flags & RENDER_FX_DISPATCH_BROADCAST) == 0U) {
        RenderFx_InvokeDispatch(
            table,
            target_addr,
            source_addr,
            fx_type,
            pos_x,
            pos_y,
            pos_z,
            fx_param0,
            fx_param1
        );
    } else if ((dispatch_flags & RENDER_FX_DISPATCH_ALT_LIST) != 0U) {
        s32 count = registry->actor_count_e8;
        s32 idx;

        for (idx = 0; idx < count; idx++) {
            s32 actor_addr = (s32)(uintptr_t)&registry->actors_e0[idx];

            if (actor_addr != target_addr) {
                RenderFx_InvokeDispatch(
                    table,
                    actor_addr,
                    source_addr,
                    fx_type,
                    pos_x,
                    pos_y,
                    pos_z,
                    fx_param0,
                    fx_param1
                );
            }
        }
        RenderFx_DispatchAnimList(
            table,
            target_addr,
            source_addr,
            fx_type,
            pos_x,
            pos_y,
            pos_z,
            fx_param0,
            fx_param1
        );
    } else {
        s32 count = registry->actor_count_df8;
        s32 idx;

        for (idx = 0; idx < count; idx++) {
            s32 actor_addr = registry->actor_addrs_bf8[idx];

            if (actor_addr != target_addr) {
                RenderFx_InvokeDispatch(
                    table,
                    actor_addr,
                    source_addr,
                    fx_type,
                    pos_x,
                    pos_y,
                    pos_z,
                    fx_param0,
                    fx_param1
                );
            }
        }
        RenderFx_DispatchAnimList(
            table,
            target_addr,
            source_addr,
            fx_type,
            pos_x,
            pos_y,
            pos_z,
            fx_param0,
            fx_param1
        );
    }
}

s32 RenderFx_Dispatch_0032(void *target_raw, void *source_raw) {
    const RenderFxActor *target = target_raw;
    const RenderFxActor *source = source_raw;

    if (target == source) {
        return 0;
    }

    if ((target->flags_e0 & RENDER_FX_FLAG_PLAYER_MASK) != 0U) {
        if (AnimPose_Get_0118(target_raw) == 0) {
            return 0;
        }
    }

    if (source->kind == RENDER_FX_ACTOR_KIND_PLAYER) {
        return RenderFx_CanTargetReceivePlayerHit(target);
    }

    if (source->kind == RENDER_FX_ACTOR_KIND_ATTACH) {
        const RenderFxActor *owner = source->owner_114;

        if (owner == NULL) {
            return 1;
        }
        if ((owner->kind == RENDER_FX_ACTOR_KIND_PLAYER) &&
            (RenderFx_CanTargetReceivePlayerHit(target) == 0)) {
            return 0;
        }
        if (target != owner) {
            return 1;
        }
        return ((source->desc_100->flags_00 & RENDER_FX_OWNER_DESC_NO_SELF) == 0U) ? 1 : 0;
    }

    return 1;
}

void RenderFx_Update_0033(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_arg0,
    s32 fx_arg1,
    s32 check_dist,
    s32 turn_flag,
    u32 flags
) {
    RenderFxActor *target = target_raw;
    RenderFxActor *source = source_raw;
    void *cache_raw = gRenderState_0085;
    RenderFxHitCache *cache = cache_raw;
    void *hit_61_raw = &gRenderState_0061;
    RenderFxHitInfo *hit_61 = hit_61_raw;
    RenderFxHitInfo *hit = NULL;
    f32 base_radius;
    f32 radius_mul;
    f32 eff_radius;
    f32 scale = RENDER_FX_UNIT_SCALE;
    f32 falloff_scale;
    f32 base_amount;
    f32 scaled_amount;
    s32 apply_hit_scale = 1;
    s32 use_cache = 0;
    s32 pos_x_bits = RenderFx_FloatToBits(pos_x);
    s32 pos_y_bits = RenderFx_FloatToBits(pos_y);
    s32 pos_z_bits = RenderFx_FloatToBits(pos_z);

    (void)evt_kind;

    if (RenderFx_Dispatch_0032(target_raw, source_raw) == 0) {
        return;
    }

    base_radius = (f32)(u16)((u32)fx_arg0 >> 16) * RENDER_FX_RADIUS_TIME_SCALE;
    radius_mul = (source->kind == RENDER_FX_ACTOR_KIND_PLAYER)
                     ? RenderMesh_Update_0062(source_raw)
                     : RENDER_FX_UNIT_SCALE;
    eff_radius = base_radius * radius_mul;
    base_amount = (f32)(u16)((u32)fx_arg0 & 0xFFFFU);

    if (gActorFreezeFlag == 1U) {
        apply_hit_scale = ((flags & RENDER_FX_FLAG_FORCE_LOCAL_AIM) == 0U);
    }

    if (source->kind == RENDER_FX_ACTOR_KIND_ATTACH) {
        if ((cache->target == target_raw) && (cache->state_14 != RENDER_FX_HIT_CACHE_INVALID)) {
            hit = &cache->hit_18;
            check_dist = 0;
            use_cache = 1;
        } else if (RenderDl_Get_0018(source_raw, (s32)(uintptr_t)target_raw) != NULL) {
            check_dist = 0;
        }
    }

    if (use_cache == 0) {
        if (RenderMesh_Update_0037(target_raw, pos_x_bits, pos_y_bits, pos_z_bits, &gRenderState_0061) != 0) {
            hit = hit_61;
        }
    }

    if ((apply_hit_scale != 0) && (hit != NULL)) {
        scale *= hit->scale_68;
    }

    falloff_scale = scale;
    if (check_dist != 0) {
        Vec3f ref_pos = target->pos;
        Vec3f query_pos;
        f32 min_y = target->pos.y + target->y_offset;
        f32 max_y = min_y + AnimPose_Dispatch_0119(target_raw);
        f32 max_dist;
        f32 dist;

        if (max_y < pos_y) {
            ref_pos.y = max_y;
        } else if (!(pos_y < min_y)) {
            ref_pos.y = pos_y;
        } else {
            ref_pos.y = min_y;
        }

        max_dist = eff_radius + AnimPose_Dispatch_0120(target_raw);
        query_pos.x = pos_x;
        query_pos.y = pos_y;
        query_pos.z = pos_z;
        dist = Math_Update_0018(&query_pos, &ref_pos);
        if (max_dist < dist) {
            falloff_scale = 0.0f;
        } else {
            falloff_scale = scale * (RENDER_FX_UNIT_SCALE - (dist / max_dist));
        }
    }

    scaled_amount = base_amount * falloff_scale;
    if (scaled_amount != 0.0f) {
        Vec3f dir;
        Vec3f aim_dir;
        Vec3f impulse_vec;
        Quat4f aim_quat;
        Matrix4f rot_mtx;
        RenderFxWorldEvent evt_data;
        f32 dir_scale;
        s32 desc_type;

        dir.x = (f32)(s8)(((u32)fx_arg1 >> 16) & 0xFFU);
        dir.y = (f32)(s8)(((u32)fx_arg1 >> 8) & 0xFFU);
        dir.z = (f32)(s8)((u32)fx_arg1 & 0xFFU);
        dir_scale = (f32)(s8)(((u32)fx_arg1 >> 24) & 0xFFU) * RENDER_FX_DIR_SCALE_FACTOR;
        Math_Calc_0008(&dir, &dir, dir_scale);

        switch (source->kind) {
        case RENDER_FX_ACTOR_KIND_PLAYER:
            if ((source->flags_18c & RENDER_FX_FLAG_SHAKE_SMALL) != 0U) {
                dir.x = 0.0f;
                dir.y = RENDER_FX_UPWARD_IMPULSE;
                dir.z = 0.0f;
            }
            Math_Update_0040(&rot_mtx, RenderFx_FloatToBits(source->yaw + RENDER_FX_PI_RADIANS));
            break;
        case RENDER_FX_ACTOR_KIND_ATTACH:
            if ((flags & RENDER_FX_FLAG_FORCE_LOCAL_AIM) != 0U) {
                Math_Calc_0007(&aim_dir, &target->pos, &source->pos);
                aim_dir.y = RENDER_FX_AIM_Y_BIAS;
            } else {
                aim_dir.x = 0.0f;
                aim_dir.y = 0.0f;
                aim_dir.z = RENDER_FX_UNIT_SCALE;
            }
            Math_Update_0004(&aim_quat, &aim_dir);
            Math_Calc_0054(&aim_quat, &rot_mtx);
            break;
        default:
            Math_Calc_0020(&rot_mtx);
            break;
        }

        if (((target->flags_e0 & RENDER_FX_FLAG_PLAYER_MASK) != 0U) &&
            (target->player_ctx->dampen_flag_7c4 != 0U)) {
            Math_Calc_0008(&dir, &dir, RENDER_FX_DAMPEN_SCALE);
        }

        Math_Calc_0025(&rot_mtx, &dir, &impulse_vec);
        WorldEvt_Get_0026(
            &evt_data,
            (s32)(uintptr_t)source_raw,
            (s32)scaled_amount,
            RenderFx_FloatToBits(eff_radius),
            (s32)flags,
            (s32)(uintptr_t)hit
        );
        WorldEvt_Get_0044(target_raw, &target->flags_150, &evt_data);

        if (source->kind == RENDER_FX_ACTOR_KIND_PLAYER) {
            source->flags_150 |= RENDER_FX_FLAG_ACTIVE_EFFECT;

            if ((target->flags_e0 & RENDER_FX_FLAG_PLAYER_MASK) != 0U) {
                u32 fx_flags = source->flags_18c;

                if ((fx_flags & RENDER_FX_FLAG_SHAKE_LARGE) != 0U) {
                    Camera_Calc_0023(
                        target->player_ctx->camera_target,
                        RENDER_FX_SHAKE_LARGE_AMP,
                        RENDER_FX_SHAKE_LARGE_FREQ,
                        RENDER_FX_SHAKE_LARGE_AMP,
                        RENDER_FX_SHAKE_DURATION,
                        1,
                        pos_x_bits,
                        pos_y_bits,
                        pos_z_bits
                    );
                } else if ((fx_flags & RENDER_FX_FLAG_SHAKE_SMALL) != 0U) {
                    Camera_Calc_0023(
                        target->player_ctx->camera_target,
                        RENDER_FX_SHAKE_SMALL_AMP,
                        RENDER_FX_SHAKE_SMALL_FREQ,
                        RENDER_FX_SHAKE_SMALL_AMP,
                        RENDER_FX_SHAKE_DURATION,
                        1,
                        pos_x_bits,
                        pos_y_bits,
                        pos_z_bits
                    );
                }
            }

            if (((source->flags_e0 & RENDER_FX_FLAG_PLAYER_MASK) != 0U) &&
                ((flags & RENDER_FX_FLAG_FORCE_LOCAL_AIM) != 0U)) {
                const SwarmActorInstance *swarm_target = target_raw;

                SwarmActor_DispatchEffectPrimary(
                    swarm_target,
                    RENDER_FX_DISPATCH_FLAG_PRIMARY,
                    (u32)(uintptr_t)source_raw
                );
            }
        }

        desc_type = target->desc->type_id;
        if ((desc_type == RENDER_FX_DESC_TYPE_PRIMARY) || (desc_type == RENDER_FX_DESC_TYPE_ALT)) {
            Math_Calc_0006(&target->vel_18, &target->vel_18, &impulse_vec);
            if (turn_flag != 0) {
                f32 turn_delta = WorldEvt_Update_0039(
                    target_raw,
                    source->pos.x,
                    source->pos.y,
                    source->pos.z
                );

                target->yaw = (f32)((f64)target->yaw + ((f64)turn_delta * RENDER_FX_TURN_BLEND_WEIGHT));
            }
        }
    }
}

void RenderFx_Get_0034(
    s32 target_addr,
    s32 source_addr,
    s32 fx_type,
    s32 param3,
    s32 param4,
    s32 param5,
    s32 param6,
    s32 param7
) {
    void *table_raw = kRenderTable_0008;
    const RenderFxRawDispatchEntry *table = table_raw;
    RenderFxRawDispatchFn fn = table[fx_type].fn;

    if (fn != NULL) {
        fn(target_addr, source_addr, fx_type, param3, param4, param5, param6, param7);
    }
}

void RenderFx_Get_0035(
    s32 target_addr,
    s32 source_addr,
    s32 fx_type,
    s32 param3,
    s32 param4,
    s32 param5,
    s32 param6,
    s32 param7
) {
    void *table_raw = kRenderTable_0008;
    const RenderFxRawDispatchEntry *table = table_raw;
    RenderFxRawDispatchFn fn = table[fx_type].fn;

    if (fn != NULL) {
        fn(target_addr, source_addr, fx_type, param3, param4, param5, param6, param7);
    }
}

void RenderFx_Update_0036(void *actor_raw, s32 pos_x_bits, s32 pos_y_bits, s32 pos_z_bits, s32 mode) {
    Vec3f out_pos;
    RenderFxSectorInfo *out_sector = NULL;

    AnimPose_Update_0171(
        actor_raw,
        RenderFx_BitsToFloat(pos_x_bits),
        RenderFx_BitsToFloat(pos_y_bits),
        RenderFx_BitsToFloat(pos_z_bits),
        &out_pos,
        &out_sector,
        0,
        0
    );
    if (mode != 0) {
        ActorFx_Update_0035(out_sector);
    } else {
        ActorFx_Update_0036(out_sector);
    }
}

void RenderFx_Update_0037(
    void *unused_target,
    void *source_raw,
    s32 unused_fx_type,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    s16 sound_id
) {
    const RenderFxActor *source = source_raw;
    void *world_raw = gWorldState_0098;
    const RenderFxWorldGate *world_gate = world_raw;
    void *session_raw = gWorldState_0093;
    const RenderFxSessionFlags *session = session_raw;
    f32 hud_scale = RENDER_FX_HUD_SCALE_BASE;
    s32 hud_arg = -1;

    (void)unused_target;
    (void)unused_fx_type;

    if (world_gate->disabled != 0) {
        return;
    }

    if (source != NULL) {
        switch (source->kind) {
        case RENDER_FX_ACTOR_KIND_NONE:
            hud_arg = source->slot_80;
            break;
        case RENDER_FX_ACTOR_KIND_PLAYER:
            hud_arg = (s32)(uintptr_t)source;
            if ((source->desc->type_id == (s32)RENDER_FX_ACTOR_KIND_PLAYER) &&
                ((session->flags_00 & RENDER_FX_SESSION_BOOST_BIT) != 0U)) {
                hud_scale = RENDER_FX_HUD_SCALE_BOOST;
            }
            break;
        case RENDER_FX_ACTOR_KIND_ATTACH:
            hud_arg = (s32)(uintptr_t)source;
            break;
        default:
            break;
        }
    }

    Hud_Update_0113(sound_id, pos_x, pos_y, pos_z, 0, hud_arg, hud_scale);
}

void RenderFx_Stub_0038(s32 unused_param) {
    (void)unused_param;
}

void RenderFx_Dispatch_0039(
    void *target_raw,
    void *unused_source,
    s32 unused_fx_type,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    s32 evt_id
) {
    (void)unused_source;
    (void)unused_fx_type;

    WorldEvt_Update_0047(target_raw, evt_id, pos_x, pos_y, pos_z, 0);
}
