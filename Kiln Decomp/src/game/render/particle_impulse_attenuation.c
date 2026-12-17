/* Particle effect callbacks for directional impulse, hit attenuation, display-list FX, and camera flashes/shakes. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/particle_impulse_attenuation.h"

#include <string.h>

#define RENDER_FX_DIR_SCALE_FACTOR     0.8062991499900818f
#define RENDER_FX_UPWARD_IMPULSE       133.1199951171875f
#define RENDER_FX_PI_RADIANS           3.1415927410125732f
#define RENDER_FX_AIM_Y_BIAS           7.679999828338623f
#define RENDER_FX_UNIT_SCALE           1.0f
#define RENDER_FX_DAMPEN_SCALE         0.1f
#define RENDER_FX_POSE_Y_OFFSET        12.0f
#define RENDER_FX_SET_PARAM_A          10.239999771118164f
#define RENDER_FX_SET_PARAM_B          1.0f
#define RENDER_FX_SHAKE_LARGE_AMP      20.0f
#define RENDER_FX_SHAKE_LARGE_FREQ     100.0f
#define RENDER_FX_SHAKE_SMALL_AMP      10.0f
#define RENDER_FX_SHAKE_SMALL_FREQ     50.0f
#define RENDER_FX_SHAKE_DURATION       1.0f
#define RENDER_FX_TURN_BLEND_WEIGHT    0.5
#define RENDER_FX_SHAKE_TIME_SCALE     10.239999771118164f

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

static void RenderFx_ApplyPackedShake(
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    s32 amp_xy_packed,
    s32 amp_z_dur_packed,
    s32 shake_mode
) {
    s16 amp_x = (s16)((u32)amp_xy_packed >> 16);
    s16 amp_y = (s16)((u32)amp_xy_packed & 0xFFFFU);
    s16 amp_z = (s16)((u32)amp_z_dur_packed >> 16);
    s16 dur_ticks = (s16)((u32)amp_z_dur_packed & 0xFFFFU);
    f32 duration = (f32)dur_ticks * RENDER_FX_SHAKE_TIME_SCALE;

    Camera_Update_0033(
        gWorldState_0088,
        (f32)amp_x,
        (f32)amp_y,
        (f32)amp_z,
        duration,
        shake_mode,
        pos_x,
        pos_y,
        pos_z
    );
}

void RenderFx_Update_0040(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 packed_dir,
    s32 out_vec_addr,
    s32 flags
) {
    ParticleImpulseAttenuationActor *target = target_raw;
    ParticleImpulseAttenuationActor *source = source_raw;
    Vec3f *out_vec = (Vec3f *)(uintptr_t)(u32)out_vec_addr;
    Vec3f dir;
    Vec3f aim_dir;
    Quat4f aim_quat;
    Matrix4f rot_mtx;
    f32 scale;

    (void)evt_kind;

    dir.x = (f32)(s8)(((u32)packed_dir >> 16) & 0xFFU);
    dir.y = (f32)(s8)(((u32)packed_dir >> 8) & 0xFFU);
    dir.z = (f32)(s8)((u32)packed_dir & 0xFFU);
    scale = (f32)(s8)(((u32)packed_dir >> 24) & 0xFFU) * RENDER_FX_DIR_SCALE_FACTOR;
    Math_Calc_0008(&dir, &dir, scale);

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
        if (((u32)flags & RENDER_FX_FLAG_FORCE_LOCAL_AIM) != 0U) {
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

    Math_Calc_0025(&rot_mtx, &dir, out_vec);
}

f32 RenderFx_Update_0041(void *actor_raw) {
    const ParticleImpulseAttenuationActor *actor = actor_raw;

    if (actor->kind != RENDER_FX_ACTOR_KIND_PLAYER) {
        return RENDER_FX_UNIT_SCALE;
    }

    return RenderMesh_Update_0062(actor_raw);
}

f32 RenderFx_Update_0042(
    void *target_raw,
    void *source_raw,
    s32 pos_x_bits,
    f32 pos_y,
    s32 pos_z_bits,
    f32 base_radius,
    s32 check_dist,
    s32 flags,
    void *out_hit_raw
) {
    ParticleImpulseAttenuationActor *target = target_raw;
    ParticleImpulseAttenuationActor *source = source_raw;
    void *cache_raw = gRenderState_0085;
    ParticleImpulseAttenuationHitCache *cache = cache_raw;
    void *hit_61_raw = &gRenderState_0061;
    ParticleImpulseAttenuationHitInfo *hit_61 = hit_61_raw;
    ParticleImpulseAttenuationHitInfo **out_hit = out_hit_raw;
    ParticleImpulseAttenuationHitInfo *hit = NULL;
    s32 pos_y_bits = RenderFx_FloatToBits(pos_y);
    f32 scale = RENDER_FX_UNIT_SCALE;
    s32 apply_hit_scale = 1;
    s32 use_cache = 0;

    if (gActorFreezeFlag == 1U) {
        apply_hit_scale = (((u32)flags & RENDER_FX_FLAG_FORCE_LOCAL_AIM) == 0U);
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

    *out_hit = hit;
    if ((apply_hit_scale != 0) && (hit != NULL)) {
        scale *= hit->scale_68;
    }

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

        max_dist = base_radius + AnimPose_Dispatch_0120(target_raw);
        query_pos.x = RenderFx_BitsToFloat(pos_x_bits);
        query_pos.y = pos_y;
        query_pos.z = RenderFx_BitsToFloat(pos_z_bits);
        dist = Math_Update_0018(&query_pos, &ref_pos);
        if (max_dist < dist) {
            return 0.0f;
        }
        scale *= (RENDER_FX_UNIT_SCALE - (dist / max_dist));
    }

    return scale;
}

void RenderFx_Update_0043(
    void *unused_target,
    s32 source_addr,
    f32 pos_y,
    s32 pos_z_bits,
    f32 dir_x,
    f32 dir_y,
    f32 dir_z,
    s32 mode
) {
    void *source_raw = (ParticleImpulseAttenuationActor *)(uintptr_t)(u32)source_addr;
    const ParticleImpulseAttenuationActor *source = source_raw;
    ParticleImpulseAttenuationPlayerContext *player_ctx = source->player_ctx;
    Vec3f dir;
    Vec3f pose_pos;
    Quat4f orient_quat;
    s32 sector_id;
    s32 pos_x_bits = 0;
    s32 dl_mode = (mode == RENDER_FX_DL_MODE_SELECTOR) ? RENDER_FX_DL_MODE_ALT : RENDER_FX_DL_MODE_DEFAULT;

    (void)unused_target;

    dir.x = -dir_x;
    dir.y = dir_y;
    dir.z = dir_z;
    ActorSlot_Update_0071(player_ctx, &dir);

    dir.x -= player_ctx->camera_target->offset_118.x;
    dir.y -= player_ctx->camera_target->offset_118.y;
    dir.z -= player_ctx->camera_target->offset_118.z;
    Math_Update_0004(&orient_quat, &dir);

    /* Original assembly forwards $a2 (overwritten to 0 after ActorSlot_Update_0071) as pos_x. */
    AnimPose_Update_0171(
        source_raw,
        RenderFx_BitsToFloat(pos_x_bits),
        pos_y,
        RenderFx_BitsToFloat(pos_z_bits),
        &pose_pos,
        &sector_id,
        0,
        1
    );

    pose_pos.x = RenderFx_BitsToFloat(pos_x_bits);
    pose_pos.y = pos_y + RENDER_FX_POSE_Y_OFFSET;
    pose_pos.z = RenderFx_BitsToFloat(pos_z_bits);

    RenderDl_Dispatch_0014(
        &gAnimState_0040,
        source_raw,
        (s32)(uintptr_t)source_raw,
        0,
        0,
        0,
        0,
        0,
        0,
        RenderFx_FloatToBits(orient_quat.x),
        RenderFx_FloatToBits(orient_quat.y),
        RenderFx_FloatToBits(orient_quat.z),
        RenderFx_FloatToBits(orient_quat.w),
        RenderFx_FloatToBits(pose_pos.x),
        RenderFx_FloatToBits(pose_pos.y),
        RenderFx_FloatToBits(pose_pos.z),
        sector_id,
        -1,
        dl_mode
    );

    RenderSet_Update_0059(
        gSceneRegistry,
        (s32)(uintptr_t)player_ctx->fx_state->fx_pool,
        0U,
        0,
        0,
        0,
        RENDER_FX_SET_PARAM_A,
        RENDER_FX_SET_PARAM_B
    );
}

void RenderFx_Update_0044(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    f32 vel_x,
    f32 vel_y,
    f32 vel_z,
    s32 turn_flag,
    s32 unused_arg10,
    s32 flags
) {
    ParticleImpulseAttenuationActor *target = target_raw;
    ParticleImpulseAttenuationActor *source = source_raw;
    s32 desc_type;

    (void)evt_kind;
    (void)unused_arg10;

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
                    pos_x,
                    pos_y,
                    pos_z
                );
            } else if ((fx_flags & RENDER_FX_FLAG_SHAKE_SMALL) != 0U) {
                Camera_Calc_0023(
                    target->player_ctx->camera_target,
                    RENDER_FX_SHAKE_SMALL_AMP,
                    RENDER_FX_SHAKE_SMALL_FREQ,
                    RENDER_FX_SHAKE_SMALL_AMP,
                    RENDER_FX_SHAKE_DURATION,
                    1,
                    pos_x,
                    pos_y,
                    pos_z
                );
            }
        }

        if (((source->flags_e0 & RENDER_FX_FLAG_PLAYER_MASK) != 0U) &&
            (((u32)flags & RENDER_FX_FLAG_FORCE_LOCAL_AIM) != 0U)) {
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
        Vec3f vel;

        vel.x = vel_x;
        vel.y = vel_y;
        vel.z = vel_z;
        Math_Calc_0006(&target->vel_18, &target->vel_18, &vel);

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

void RenderFx_Update_0045(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_arg0,
    s32 fx_arg1
) {
    const ParticleImpulseAttenuationActor *target = target_raw;

    if (target->kind == RENDER_FX_ACTOR_KIND_PLAYER) {
        RenderFx_Update_0033(
            target_raw,
            source_raw,
            evt_kind,
            pos_x,
            pos_y,
            pos_z,
            fx_arg0,
            fx_arg1,
            0,
            0,
            RENDER_FX_EVENT_FLAG_MASK
        );
    }
}

void RenderFx_Update_0046(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_arg0,
    s32 fx_arg1
) {
    RenderFx_Update_0033(
        target_raw,
        source_raw,
        evt_kind,
        pos_x,
        pos_y,
        pos_z,
        fx_arg0,
        fx_arg1,
        1,
        0,
        RENDER_FX_EVENT_FLAG_MASK
    );
}

void RenderFx_Update_0047(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_arg0,
    s32 fx_arg1
) {
    RenderFx_Update_0033(
        target_raw,
        source_raw,
        evt_kind,
        pos_x,
        pos_y,
        pos_z,
        fx_arg0,
        fx_arg1,
        1,
        1,
        RENDER_FX_EVENT_FLAG_MASK
    );
}

void RenderFx_Stub_0048(s32 unused_param) {
    (void)unused_param;
}

void RenderFx_Update_0049(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z
) {
    (void)source_raw;
    (void)evt_kind;

    RenderFx_Update_0036(target_raw, pos_x, pos_y, pos_z, 1);
}

void RenderFx_Update_0050(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z
) {
    (void)source_raw;
    (void)evt_kind;

    RenderFx_Update_0036(target_raw, pos_x, pos_y, pos_z, 0);
}

void RenderFx_Update_0051(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    u32 rgba_packed,
    u32 timing_packed
) {
    void *head_raw = (ParticleImpulseAttenuationCameraNode *)(uintptr_t)(u32)gWorldState_0089;
    ParticleImpulseAttenuationCameraNode *camera = head_raw;

    (void)target_raw;
    (void)source_raw;
    (void)evt_kind;

    while (camera != NULL) {
        if (Camera_Update_0024(camera, pos_x, pos_y, pos_z) != 0) {
            s8 target_alpha = (s8)(u8)((rgba_packed >> 24) & 0xFFU);
            s8 red = (s8)(u8)((rgba_packed >> 16) & 0xFFU);
            s8 green = (s8)(u8)((rgba_packed >> 8) & 0xFFU);
            s32 blue = (s32)(rgba_packed & 0xFFU);
            s32 fade_in_dur = (s32)((timing_packed >> 24) & 0xFFU);
            s32 hold_dur = (s32)((timing_packed >> 16) & 0xFFU);
            s32 fade_out_dur = (s32)((timing_packed >> 8) & 0xFFU);

            Camera_Get_0019(
                camera,
                target_alpha,
                red,
                green,
                blue,
                fade_in_dur,
                hold_dur,
                fade_out_dur
            );
        }
        camera = camera->next;
    }
}

void RenderFx_Stub_0052(s32 unused_param) {
    (void)unused_param;
}

void RenderFx_Update_0053(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 move_param_0,
    s32 move_param_1,
    s32 move_param_2,
    s32 move_arg
) {
    ParticleImpulseAttenuationActor *source = source_raw;
    ParticleImpulseAttenuationPlayerContext *player_ctx = source->player_ctx;

    (void)target_raw;
    (void)evt_kind;

    player_ctx->move_param_720 = move_param_0;
    player_ctx->move_param_724 = move_param_1;
    player_ctx->move_param_728 = move_param_2;
    PlayerMove_Update_0092(source_raw, &source->flags_150, move_arg);
}

void RenderFx_Update_0054(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    s32 amp_xy_packed,
    s32 amp_z_dur_packed
) {
    (void)target_raw;
    (void)source_raw;
    (void)evt_kind;

    RenderFx_ApplyPackedShake(pos_x, pos_y, pos_z, amp_xy_packed, amp_z_dur_packed, 1);
}

void RenderFx_Update_0055(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    s32 amp_xy_packed,
    s32 amp_z_dur_packed
) {
    (void)target_raw;
    (void)source_raw;
    (void)evt_kind;

    RenderFx_ApplyPackedShake(pos_x, pos_y, pos_z, amp_xy_packed, amp_z_dur_packed, 0);
}
