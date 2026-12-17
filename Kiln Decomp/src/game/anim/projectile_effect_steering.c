/* Animated projectile/effect steering, actor effect dispatch, scale/rotation integration, and collision response. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/projectile_effect_steering.h"

#define ANIM_DEG_TO_RAD              0.01745329424738884f
#define ANIM_HALF_HEIGHT_WEIGHT      0.5f
#define ANIM_UNIT_SCALE              1.0f
#define ANIM_RATE_TO_PHASE_SCALE     32.0f
#define ANIM_ALPHA_DECAY_RATE        6.0f
#define ANIM_PLAYER_Y_MARGIN         20.479999542236328f
#define ANIM_PLAYER_XZ_MARGIN        51.19999694824219f
#define ANIM_TIMER_STEP_SCALE        0.06666667014360428f
#define ANIM_SCALE_RATE_FACTOR       10.239999771118164f
#define ANIM_SCALE_XY_MAX            4096.0f
#define ANIM_SCALE_Z_MAX             400.0f
#define ANIM_MIN_SPEED_SQ            0.0010000000474974513f
#define ANIM_RANDOM_ANGLE_MOD        360
#define ANIM_INSTANCE_TRIGGER_C      0x000CU
#define ANIM_INSTANCE_TRIGGER_D      0x000DU
#define ANIM_INSTANCE_GUARD_A0       0x00A0U
#define ANIM_INSTANCE_TRIGGER_A4     0x00A4U
#define ANIM_INSTANCE_GUARD_190      0x0190U
#define ANIM_INSTANCE_GUARD_192      0x0192U
#define ANIM_PLAYER_STATE_INACTIVE   2

void Anim_Update_0065(void *p1) {
    AnimEntity *entity = p1;
    AnimTargetActor *target = entity->target_11c;

    if (target != NULL) {
        const AnimObjectType *type_desc = entity->type_desc;

        if ((type_desc->flags & ANIM_TYPE_FLAG_HOMING) != 0U && type_desc->turn_rate_deg != 0) {
            Vec3f aim_pos;
            Vec3f to_target;
            Vec3f cur_dir;
            Vec3f forward;
            Quat4f target_quat;
            Quat4f cur_quat;
            Quat4f slerp_quat;
            Matrix4f rot_mtx;
            f32 speed;
            f32 dot;
            f32 angle;
            f32 max_turn;
            f32 blend;

            aim_pos = target->pos;
            aim_pos.y += AnimPose_Calc_0161(target);
            aim_pos.y += AnimPose_Dispatch_0119(target) * ANIM_HALF_HEIGHT_WEIGHT;

            Math_Calc_0007(&to_target, &aim_pos, &entity->pos);
            Math_Update_0011(&to_target);
            Math_Update_0004(&target_quat, &to_target);

            Math_Update_0004(&cur_quat, &entity->dir);
            cur_dir = entity->dir;
            Math_Update_0011(&cur_dir);

            speed = sqrtf(
                (entity->vel.x * entity->vel.x) +
                (entity->vel.y * entity->vel.y) +
                (entity->vel.z * entity->vel.z)
            );
            dot = (cur_dir.x * to_target.x) + (cur_dir.y * to_target.y) + (cur_dir.z * to_target.z);
            angle = Math_Calc_0059(dot);
            max_turn = (f32)entity->type_desc->turn_rate_deg * ANIM_DEG_TO_RAD;
            blend = ANIM_UNIT_SCALE;
            if (max_turn < angle) {
                blend = max_turn / angle;
            }

            CoreCtx_Update_0030(&slerp_quat, blend, &cur_quat, &target_quat);
            Math_Calc_0054(&slerp_quat, &rot_mtx);

            forward.x = 0.0f;
            forward.y = 0.0f;
            forward.z = ANIM_UNIT_SCALE;
            Math_Calc_0022(&rot_mtx, &forward, &entity->dir);
            Math_Calc_0008(&entity->vel, &entity->dir, speed);
        }
    }

    if ((entity->flags & ANIM_ENTITY_FLAG_SKIP_ACCEL_MASK) == 0U) {
        const AnimAccelConfig *accel_cfg = entity->type_desc->accel_cfg;
        f32 accel = ActorFx_Calc_0066((s32)accel_cfg->accel_fx_id);

        if (accel != 0.0f) {
            Vec3f dir_copy = entity->dir;
            Vec3f accel_delta;
            f32 speed;
            f32 speed_limit;
            s32 limit_exceeded;

            Math_Calc_0008(&accel_delta, &dir_copy, accel);
            Math_Calc_0006(&entity->vel, &entity->vel, &accel_delta);

            speed = sqrtf(
                (entity->vel.x * entity->vel.x) +
                (entity->vel.y * entity->vel.y) +
                (entity->vel.z * entity->vel.z)
            );
            speed_limit = ActorFx_Calc_0066((s32)entity->type_desc->accel_cfg->max_speed_fx_id);
            limit_exceeded = (accel > 0.0f) ? (speed_limit < speed) : (speed < speed_limit);
            if (limit_exceeded != 0) {
                Math_Calc_0008(&entity->vel, &dir_copy, speed_limit);
            }
        }
    }

    if ((entity->flags & ANIM_ENTITY_FLAG_SKIP_ANIM_MASK) == 0U) {
        Anim_Update_0064(entity, ANIM_UNIT_SCALE);
    }
}

void Anim_Update_0066(void *p1) {
    const AnimEntity *entity = p1;
    void *render_state_raw = gRenderState_0085;
    const AnimRenderCollisionState *render_state = render_state_raw;

    if (gAnimState_0034 != 0) {
        const AnimTargetActor *owner = entity->owner_114;

        if (owner != NULL &&
            owner->active_type == 1U &&
            (owner->status_flags & ANIM_ACTOR_FLAG_PLAYER_GROUP) != 0U) {
            AnimTargetActor *secondary_target = (AnimTargetActor *)(uintptr_t)(u32)gAnimState_0034;

            SwarmActor_DispatchEffectSecondary(
                secondary_target,
                ANIM_FX_SECONDARY_FLAG_ACTOR,
                (u32)(uintptr_t)entity
            );
        }
    }

    if (render_state->primary_actor != NULL) {
        const SwarmActorInstance *primary_actor = render_state->primary_actor;
        void *actor_raw = render_state->primary_actor;
        const u8 *actor_tag = actor_raw;

        if (*actor_tag == 1U) {
            const AnimTargetActor *owner = entity->owner_114;
            u32 dispatch_flags = 0U;

            if (owner != NULL &&
                owner->active_type == *actor_tag &&
                (owner->status_flags & ANIM_ACTOR_FLAG_PLAYER_GROUP) != 0U) {
                dispatch_flags = ANIM_FX_PRIMARY_FLAG_ACTOR;
            } else {
                s32 desc_kind = entity->desc->kind;

                if (desc_kind == 1 || desc_kind == 4) {
                    dispatch_flags = ANIM_FX_PRIMARY_FLAG_KIND;
                }
            }

            if (dispatch_flags != 0U) {
                SwarmActor_DispatchEffectPrimary(
                    primary_actor,
                    dispatch_flags,
                    (u32)(uintptr_t)entity
                );
            }
        }
    }
}

void Anim_Update_0067(void *p1) {
    AnimEntity *entity = p1;
    void *cam_raw = kCameraTable_0008;
    const AnimCameraTick *cam_tick = cam_raw;
    f32 dt = cam_tick->delta_time;

    if (entity->lifetime_124 < 0.0f) {
        return;
    }

    if ((entity->flags & ANIM_ENTITY_FLAG_MODE_20000) != 0U) {
        s32 next_alpha;

        entity->lifetime_124 = 0.0f;
        entity->phase_130 = (s16)(s32)(entity->rate_12c * ANIM_RATE_TO_PHASE_SCALE);
        next_alpha = (s32)((f32)entity->alpha_1b5 - (dt * ANIM_ALPHA_DECAY_RATE));
        if (((s8)next_alpha) < 0) {
            next_alpha = 0;
        }
        entity->alpha_1b5 = (s8)next_alpha;

        if (entity->instance_id == ANIM_INSTANCE_TRIGGER_D) {
            entity->phase_130 = 1;
            entity->flags &= ~ANIM_ENTITY_FLAG_SKIP_ANIM_MASK;
        }
    }

    if ((entity->flags & ANIM_ENTITY_FLAG_MODE_10000) != 0U) {
        u16 id = entity->instance_id;
        AnimTargetActor *target = entity->target_11c;
        s32 trigger_hit = 0;

        if (id != ANIM_INSTANCE_GUARD_A0 &&
            (id < ANIM_INSTANCE_GUARD_190 || id >= ANIM_INSTANCE_GUARD_192)) {
            entity->lifetime_124 = 0.0f;
            entity->phase_130 = (s16)(s32)(entity->rate_12c * ANIM_RATE_TO_PHASE_SCALE);
        }

        if (id == ANIM_INSTANCE_GUARD_A0 ||
            (id >= ANIM_INSTANCE_GUARD_190 && id < ANIM_INSTANCE_GUARD_192)) {
            trigger_hit = (s32)(((target->status_flags >> 8) ^ 1U) & 1U);
        } else if (id == ANIM_INSTANCE_TRIGGER_C ||
                   id == ANIM_INSTANCE_TRIGGER_D ||
                   id == ANIM_INSTANCE_TRIGGER_A4) {
            trigger_hit = 1;
        }

        if (trigger_hit != 0) {
            entity->anim_mode = ANIM_MODE_BOUNCE_START;
            entity->lifetime_124 = 0.0f;
            entity->flags = (entity->flags & ~ANIM_ENTITY_FLAG_SKIP_ANIM_MASK) | ANIM_ENTITY_FLAG_FALLING;
            entity->vel.y = 0.0f;
            entity->ang_rot.z = (f32)(Math_Update_0056() % ANIM_RANDOM_ANGLE_MOD) * ANIM_DEG_TO_RAD;

            if ((entity->flags & ANIM_ENTITY_FLAG_REVERSE_BOUNCE) != 0U) {
                entity->vel.x = -entity->dir.x;
                entity->vel.z = -entity->dir.z;
            } else {
                entity->vel.x = 0.0f;
                entity->vel.z = 0.0f;
            }

            entity->surface = target->sector;
            entity->hit_flags_198 &= ~ANIM_HIT_FLAG_PRIMARY_ALT_DL;
            entity->phase_130 = 1;
        }
    }

    if ((entity->flags & ANIM_ENTITY_FLAG_FALLING) != 0U &&
        RenderFx_Update_0078(entity, entity->pos.x, entity->pos.y, entity->pos.z, &entity->hit_flags_198) != 0 &&
        gAnimState_0036 != 0) {
        entity->anim_mode = ANIM_MODE_GROUNDED;
    }

    if ((entity->flags & (ANIM_ENTITY_FLAG_MODE_10000 | ANIM_ENTITY_FLAG_MODE_20000)) != 0U) {
        void *player_head_raw = gAnimState_0048;
        AnimPlayerNode *const *player_head_slot = player_head_raw;
        AnimPlayerNode *player = *player_head_slot;

        while (player != NULL) {
            if (player->active_flag != 0 && player->state_id != ANIM_PLAYER_STATE_INACTIVE) {
                f32 base_y = player->pos.y + player->y_offset;

                if ((base_y - ANIM_PLAYER_Y_MARGIN) <= entity->pos.y &&
                    entity->pos.y <= (base_y + AnimPose_Dispatch_0119(player) + ANIM_PLAYER_Y_MARGIN)) {
                    f32 dx = player->pos.x - entity->pos.x;
                    f32 dz = player->pos.z - entity->pos.z;
                    f32 xz_dist = sqrtf((dx * dx) + (dz * dz));

                    if (xz_dist < (AnimPose_Dispatch_0120(player) + ANIM_PLAYER_XZ_MARGIN)) {
                        void *table_raw = kAnimTable_0006;
                        AnimCollisionHookEntry *hook_table = table_raw;
                        s32 i;

                        for (i = 0; i < ANIM_TABLE_0006_ENTRY_COUNT; i++) {
                            if (hook_table[i].instance_id == (s16)entity->instance_id &&
                                hook_table[i].on_collide(player, &hook_table[i]) != 0) {
                                entity->flags |= ANIM_ENTITY_FLAG_COLLIDED;
                                return;
                            }
                        }
                    }
                }
            }
            player = player->next;
        }
    }

    entity->prev_pos = entity->pos;
    entity->anim_timer_128 += dt * entity->rate_12c * (gAnimFloat_0013 * ANIM_TIMER_STEP_SCALE);

    if ((entity->type_desc->flags & ANIM_TYPE_FLAG_LINEAR_SCALE) != 0U) {
        f32 xy_step = dt * ANIM_SCALE_RATE_FACTOR;
        f32 next_x = entity->scale_x_134 + (xy_step * entity->scale_rate_x_140);
        f32 next_y = entity->scale_y_138 + (xy_step * entity->scale_rate_y_144);
        f32 next_z = entity->scale_z_13c + (dt * entity->scale_rate_z_148);

        if (next_x > ANIM_SCALE_XY_MAX) {
            next_x = ANIM_SCALE_XY_MAX;
        }
        if (next_y > ANIM_SCALE_XY_MAX) {
            next_y = ANIM_SCALE_XY_MAX;
        }
        if (next_z > ANIM_SCALE_Z_MAX) {
            next_z = ANIM_SCALE_Z_MAX;
        }

        entity->scale_x_134 = next_x;
        entity->scale_y_138 = next_y;
        entity->scale_z_13c = next_z;
    } else {
        f32 target_x = entity->scale_x_134 * entity->scale_rate_x_140;
        f32 target_y = entity->scale_y_138 * entity->scale_rate_y_144;
        f32 target_z = entity->scale_z_13c * entity->scale_rate_z_148;
        f32 next_x;
        f32 next_y;
        f32 next_z;

        if (target_x > ANIM_SCALE_XY_MAX) {
            target_x = ANIM_SCALE_XY_MAX;
        }
        next_x = entity->scale_x_134 + ((target_x - entity->scale_x_134) * dt);
        entity->scale_x_134 = next_x;

        if (target_y > ANIM_SCALE_XY_MAX) {
            target_y = ANIM_SCALE_XY_MAX;
        }
        next_y = entity->scale_y_138 + ((target_y - entity->scale_y_138) * dt);
        entity->scale_y_138 = next_y;

        if (target_z > ANIM_SCALE_Z_MAX) {
            target_z = ANIM_SCALE_Z_MAX;
        }
        next_z = entity->scale_z_13c + ((target_z - entity->scale_z_13c) * dt);
        entity->scale_z_13c = next_z;

        if (next_x < 0.0f || next_y < 0.0f || next_z < 0.0f) {
            RenderDl_Update_0033(entity);
            RenderDl_Update_0013(&gAnimState_0040, entity);
            RenderDl_Update_0040(entity);
            return;
        }
    }

    entity->ang_rot.x += entity->ang_vel.x * dt;
    entity->ang_rot.y += entity->ang_vel.y * dt;
    entity->ang_rot.z += entity->ang_vel.z * dt;

    {
        AnimState31Ctx *state31 = (AnimState31Ctx *)(uintptr_t)(u32)gAnimState_0031;

        state31->vel = entity->vel;
    }

    RenderDl_Update_0032(entity);
    Anim_Update_0065(entity);

    {
        f32 speed_sq =
            (entity->vel.x * entity->vel.x) +
            (entity->vel.y * entity->vel.y) +
            (entity->vel.z * entity->vel.z);
        s32 contact_active =
            (entity->contact_val_1a0 != 0.0f) &&
            ((entity->pos.y != 0.0f) || !(entity->contact_val_1a0 < 0.0f));

        if (!contact_active && (speed_sq < ANIM_MIN_SPEED_SQ)) {
            return;
        }
    }

    if ((entity->flags & ANIM_ENTITY_FLAG_SKIP_FX_MASK) == 0U) {
        void *render_raw = gRenderState_0085;
        AnimRenderCollisionState *render_state = render_raw;
        void *flag37_raw = gAnimState_0037;
        const AnimFlagBox *flag37 = flag37_raw;

        if (RenderFx_Update_0078(entity, entity->pos.x, entity->pos.y, entity->pos.z, &entity->hit_flags_198) != 0) {
            if (render_state->primary_actor != NULL) {
                Math_Calc_0007(&entity->dir, &entity->pos, &render_state->primary_pos);
            } else if (render_state->slot_88_active != 0) {
                Math_Calc_0007(&entity->dir, &entity->pos, &render_state->slot_90_pos);
            } else if (render_state->slot_9c_active != 0) {
                Math_Calc_0007(&entity->dir, &entity->pos, &render_state->slot_a0_pos);
            } else if (render_state->slot_b4_active != 0) {
                Math_Calc_0007(&entity->dir, &entity->pos, &render_state->slot_b8_pos);
                if (entity->anim_mode == ANIM_MODE_BOUNCE_START) {
                    entity->anim_mode = ANIM_MODE_GROUNDED;
                }
            } else if (render_state->slot_c4_active != 0) {
                Math_Calc_0007(&entity->dir, &entity->pos, &render_state->slot_c8_pos);
            }

            Math_Update_0011(&entity->dir);
        }

        Anim_Update_0066(entity);

        if (flag37->active != 0) {
            RenderDl_Update_0002(entity);
        }

        if ((entity->flags & ANIM_ENTITY_FLAG_ACTIVE_DL) != 0U) {
            if (gAnimState_0034 != 0) {
                if ((entity->type_desc->flags & ANIM_TYPE_FLAG_SKIP_PRIMARY_DL) == 0U) {
                    RenderDl_Update_0001(entity);
                }
                if ((entity->type_desc->flags & ANIM_TYPE_FLAG_MARK_HIT) != 0U) {
                    entity->hit_flag_19d = 1U;
                }
            }

            if ((entity->flags & ANIM_ENTITY_FLAG_ACTIVE_DL) != 0U) {
                if (render_state->primary_actor != NULL) {
                    void *actor_raw = render_state->primary_actor;
                    const u8 *actor_tag = actor_raw;

                    if ((entity->hit_flags_198 & ANIM_HIT_FLAG_PRIMARY_ALT_DL) != 0U && *actor_tag == 0U) {
                        RenderDl_Update_0006(entity);
                    } else {
                        RenderDl_Update_0005(entity);
                    }
                }

                if ((entity->flags & ANIM_ENTITY_FLAG_ACTIVE_DL) != 0U &&
                    gAnimState_0035 != 0 &&
                    (entity->type_desc->flags & ANIM_TYPE_FLAG_SKIP_ALT_DL) == 0U) {
                    if (gAnimState_0035 == 1) {
                        RenderDl_Update_0003(entity);
                    } else {
                        RenderDl_Update_0004(entity);
                    }
                }
            }
        }
    }

    if ((entity->flags & (ANIM_ENTITY_FLAG_NO_TRAIL | ANIM_ENTITY_FLAG_ACTIVE_DL)) == ANIM_ENTITY_FLAG_ACTIVE_DL) {
        RenderDl_Update_0038(entity);
    }
}
