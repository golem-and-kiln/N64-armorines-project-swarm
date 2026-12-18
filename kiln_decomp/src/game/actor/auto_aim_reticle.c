/* Actor auto-aim cone target search, lock-on reticle spring update, and HUD reticle rendering. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/auto_aim_reticle.h"

static s32 ActorState_FloatBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static f32 ActorState_ClampVelComponent(f32 velocity, f32 limit) {
    if (limit < velocity) {
        return limit;
    }
    if (velocity < -limit) {
        return -limit;
    }
    return velocity;
}

static s32 ActorState_IsPointInFront(const ActorAimCamera *camera, const Vec3f *point) {
    f32 plane_dot = (camera->frustum_normal_330.x * point->x) +
                    (camera->frustum_normal_330.y * point->y) +
                    (camera->frustum_normal_330.z * point->z);

    return (plane_dot <= camera->frustum_dist_33c) ? 1 : 0;
}

void *ActorState_Update_0016(void *out_quat_raw, void *actor_raw, void *out_target_raw, void *out_pos_raw) {
    Quat4f *out_quat = out_quat_raw;
    ActorAimEntity *actor = actor_raw;
    ActorAimTargetSlot *out_target_slot = out_target_raw;
    Vec3f *out_pos = out_pos_raw;
    void *weapon_table_raw = kRenderTable_0017;
    const ActorAimWeaponTable *weapon_table = weapon_table_raw;
    Vec3f best_pos;
    Vec3f best_dir;
    Vec3f aim_dir;
    Vec3f eye_pos;
    Vec3f cand_pos;
    Vec3f cand_dir;
    Vec3f rot_axis;
    Quat4f delta_quat;
    Quat4f actor_quat;
    Quat4f result_quat;
    void *best_target;
    f32 cone_angle;
    f32 best_dot;
    s16 weapon_id;

    best_pos.x = 0.0f;
    best_pos.y = 0.0f;
    best_pos.z = 0.0f;

    best_dir.x = 0.0f;
    best_dir.y = 0.0f;
    best_dir.z = 0.0f;

    result_quat.x = 0.0f;
    result_quat.y = 0.0f;
    result_quat.z = 0.0f;
    result_quat.w = ACTOR_AIM_UNIT_F;

    best_target = NULL;
    weapon_id = actor->weapon_id_5c0;
    if (weapon_id != ACTOR_AIM_NONE_WEAPON) {
        cone_angle = weapon_table->entries[weapon_id]->auto_aim_cone_1c;
    } else {
        cone_angle = 0.0f;
    }

    best_dot = cosf((f32)((f64)cone_angle * ACTOR_AIM_HALF_D));
    if (cone_angle != 0.0f) {
        s32 target_count;
        s32 target_idx;
        void *target_table_raw = gRenderState_0102;
        const ActorAimTargetTable *target_table = target_table_raw;

        RenderMesh_Update_0057(&aim_dir,
                               actor,
                               ActorState_FloatBits(0.0f),
                               ActorState_FloatBits(0.0f),
                               ActorState_FloatBits(ACTOR_AIM_UNIT_F));

        eye_pos = actor->pos;
        if (actor->target_type_7c8 == 0) {
            eye_pos.y -= actor->eye_height_offset_6c8;
            Math_Calc_0006(&eye_pos, &eye_pos, &actor->aim_offset_6e8);
        }

        if (gActorFreezeFlag == 1U) {
            void *player_head_raw = gAnimState_0048;
            const ActorAimPlayerListHead *player_list = player_head_raw;
            ActorAimEntity *candidate = player_list->head;

            while (candidate != NULL) {
                if ((ActorState_Dispatch_0015(actor, candidate) != 0) && (candidate != actor)) {
                    f32 align_dot;

                    cand_pos = candidate->pos;
                    cand_pos.y += candidate->center_y_offset_60;
                    cand_pos.y += AnimPose_Dispatch_0119(candidate) * ACTOR_AIM_HALF_F;
                    Math_Calc_0007(&cand_dir, &cand_pos, &eye_pos);
                    Math_Update_0011(&cand_dir);
                    align_dot = (aim_dir.x * cand_dir.x) +
                                (aim_dir.y * cand_dir.y) +
                                (aim_dir.z * cand_dir.z);
                    if (best_dot < align_dot) {
                        best_dot = align_dot;
                        best_pos = cand_pos;
                        best_target = candidate;
                    }
                }
                candidate = candidate->next_d10;
            }
        }

        target_count = gRenderState_0103;
        for (target_idx = 0; target_idx < target_count; target_idx++) {
            ActorAimTarget *candidate = target_table->entries[target_idx];
            f32 dist;

            if (ActorState_Dispatch_0015(actor, candidate) == 0) {
                continue;
            }

            cand_pos = candidate->aim_pos_30;
            Math_Calc_0007(&cand_dir, &cand_pos, &eye_pos);
            dist = sqrtf((cand_dir.x * cand_dir.x) +
                         (cand_dir.y * cand_dir.y) +
                         (cand_dir.z * cand_dir.z));
            if (dist < ACTOR_AIM_MAX_TARGET_DIST_F) {
                f32 align_dot;

                Math_Update_0011(&cand_dir);
                align_dot = (aim_dir.x * cand_dir.x) +
                            (aim_dir.y * cand_dir.y) +
                            (aim_dir.z * cand_dir.z);
                if (best_dot < align_dot) {
                    best_dot = align_dot;
                    best_target = candidate;
                    best_pos = cand_pos;
                    best_dir = cand_dir;
                }
            }
        }
    }

    out_target_slot->target = best_target;
    *out_pos = best_pos;

    if (best_target != NULL) {
        f32 half_angle;
        f32 sin_half;

        Math_Calc_0010(&rot_axis, &aim_dir, &best_dir);
        Math_Update_0011(&rot_axis);
        half_angle = Math_Calc_0059(best_dot) * ACTOR_AIM_HALF_F;
        sin_half = sinf(half_angle);
        gMathFloat_0003 = sin_half;
        delta_quat.x = rot_axis.x * sin_half;
        delta_quat.y = rot_axis.y * sin_half;
        delta_quat.z = rot_axis.z * sin_half;
        delta_quat.w = cosf(half_angle);
        RenderMesh_Update_0028(&actor_quat, actor);
        Math_Calc_0052(&result_quat, &actor_quat, &delta_quat);
        Math_Update_0053(&result_quat);
    }

    *out_quat = result_quat;
    return out_quat;
}

void ActorState_Update_0017(void *actor_raw) {
    ActorAimEntity *actor = actor_raw;
    void *weapon_table_raw = kRenderTable_0017;
    const ActorAimWeaponTable *weapon_table = weapon_table_raw;
    void *timing_raw = kCameraTable_0008;
    const ActorAimFrameTiming *frame_timing = timing_raw;
    const ActorAimWeaponDesc *weapon_desc;
    Vec3f aim_pos;
    Vec3f forward_vec;
    Vec3f spring_delta;
    Vec3f vel_limit;
    Vec3f pos_err;
    Vec3f default_aim_pos;
    Matrix4f rot_mtx;
    Quat4f aim_quat;
    Quat4f actor_quat;
    void *locked_target;
    f32 screen_x;
    f32 screen_y;
    f32 spring_stiffness;
    f32 spring_damping;
    s16 reticle_icon;
    s32 auto_aim_allowed;

    weapon_desc = weapon_table->entries[actor->weapon_id_5c0];
    locked_target = NULL;
    reticle_icon = weapon_desc->reticle_icon_0e;
    auto_aim_allowed = (weapon_desc->auto_aim_cone_1c > 0.0f) ? 1 : 0;
    if (actor->flags_7a0 != 0U) {
        auto_aim_allowed = 0;
    }

    if (actor->weapon_id_5c0 == ACTOR_AIM_SPECIAL_WEAPON_578) {
        spring_stiffness = ACTOR_AIM_SPRING_578_STIFF_F;
        spring_damping = ACTOR_AIM_SPRING_578_DAMP_F;
        actor->aux_reticle_icon_764 = ACTOR_AIM_NONE_ICON;
    } else {
        spring_damping = ACTOR_AIM_SPRING_DEF_COEFF_F;
        spring_stiffness = spring_damping;
        actor->aux_reticle_icon_764 = ACTOR_AIM_NONE_ICON;
    }

    locked_target = NULL;
    forward_vec.x = 0.0f;
    forward_vec.y = 0.0f;
    forward_vec.z = ACTOR_AIM_AIM_RANGE_F;

    RenderMesh_Update_0028(&actor_quat, actor);
    Math_Update_0053(&actor_quat);
    Math_Calc_0054(&actor_quat, &rot_mtx);
    Math_Calc_0022(&rot_mtx, &forward_vec, &default_aim_pos);
    if (actor->target_type_7c8 == 0) {
        Math_Calc_0006(&default_aim_pos, &default_aim_pos, &actor->aim_offset_6e8);
        default_aim_pos.y -= actor->eye_height_offset_6c8;
    }
    Math_Calc_0006(&default_aim_pos, &default_aim_pos, &actor->pos);

    if ((actor->desc_570->auto_aim_enabled_30 != 0U) && (auto_aim_allowed != 0)) {
        ActorState_Update_0016(&aim_quat, actor, &locked_target, &aim_pos);
    }

    if (locked_target == NULL) {
        aim_pos = default_aim_pos;
    } else {
        Math_Calc_0054(&aim_quat, &rot_mtx);
        Math_Calc_0022(&rot_mtx, &forward_vec, &aim_pos);
        Math_Calc_0006(&aim_pos, &aim_pos, &actor->pos);
        if (actor->target_type_7c8 == 0) {
            Math_Calc_0006(&aim_pos, &aim_pos, &actor->aim_offset_6e8);
            aim_pos.y -= actor->eye_height_offset_6c8;
        }
    }

    if (reticle_icon == ACTOR_AIM_NONE_ICON) {
        actor->reticle_state_734 = ACTOR_AIM_STATE_OFF;
    } else if (actor->reticle_state_734 == ACTOR_AIM_STATE_OFF) {
        actor->reticle_state_734 = ACTOR_AIM_STATE_SEARCHING;
        actor->reticle_vel_754.x = 0.0f;
        actor->reticle_vel_754.y = 0.0f;
        actor->reticle_vel_754.z = 0.0f;
        actor->aux_reticle_pos_770 = default_aim_pos;
        actor->aux_reticle_vel_77c.x = 0.0f;
        actor->aux_reticle_vel_77c.y = 0.0f;
        actor->aux_reticle_vel_77c.z = 0.0f;
    }

    if (actor->aux_reticle_icon_764 != ACTOR_AIM_NONE_ICON) {
        Math_Calc_0007(&spring_delta, &aim_pos, &actor->aux_reticle_pos_770);
        Math_Calc_0008(&spring_delta, &spring_delta, ACTOR_AIM_AUX_SPRING_STIFF_F);
        Math_Calc_0006(&actor->aux_reticle_vel_77c, &actor->aux_reticle_vel_77c, &spring_delta);
        Math_Calc_0006(&actor->aux_reticle_pos_770, &actor->aux_reticle_pos_770, &actor->aux_reticle_vel_77c);
        Math_Calc_0008(&actor->aux_reticle_vel_77c, &actor->aux_reticle_vel_77c, ACTOR_AIM_AUX_SPRING_DAMP_F);
    }

    switch (actor->reticle_state_734) {
    case ACTOR_AIM_STATE_OFF:
        aim_pos = default_aim_pos;
        actor->aim_quat_788 = actor_quat;
        break;
    case ACTOR_AIM_STATE_SEARCHING:
        if ((locked_target == NULL) || (actor->lock_target_740 != locked_target)) {
            actor->lock_target_740 = locked_target;
            actor->lock_timer_738 = 0.0f;
        } else {
            actor->lock_timer_738 += frame_timing->frame_dt;
        }
        if (actor->lock_timer_738 > 0.0f) {
            actor->reticle_state_734 = ACTOR_AIM_STATE_LOCKED;
            actor->lock_timer_738 = 0.0f;
        }
        aim_pos = default_aim_pos;
        actor->aim_quat_788 = actor_quat;
        break;
    case ACTOR_AIM_STATE_LOCKED:
        if (actor->pending_target_760 != locked_target) {
            actor->pending_target_760 = locked_target;
            actor->lock_timer_738 = 0.0f;
        } else {
            actor->lock_timer_738 += frame_timing->frame_dt;
        }
        if (locked_target == NULL) {
            actor->reticle_state_734 = ACTOR_AIM_STATE_SEARCHING;
            actor->lock_timer_738 = 0.0f;
        }
        if ((actor->lock_target_740 != locked_target) && (actor->lock_timer_738 >= 0.0f)) {
            actor->lock_target_740 = locked_target;
            actor->lock_timer_738 = 0.0f;
        }
        locked_target = actor->lock_target_740;
        if (locked_target != NULL) {
            if (ActorState_Dispatch_0015(actor, locked_target) == 0) {
                actor->reticle_state_734 = ACTOR_AIM_STATE_SEARCHING;
                actor->lock_timer_738 = 0.0f;
            }
            actor->aim_quat_788 = aim_quat;
            reticle_icon = weapon_table->entries[actor->weapon_id_5c0]->locked_reticle_icon_10;
        } else {
            aim_pos = default_aim_pos;
            actor->aim_quat_788 = actor_quat;
        }
        break;
    default:
        break;
    }

    if (actor->lock_target_740 != NULL) {
        if (actor->reticle_screen_mode_76c != 0) {
            actor->reticle_screen_mode_76c = 0;
            actor->reticle_pos_748 = default_aim_pos;
            actor->reticle_vel_754.x = 0.0f;
            actor->reticle_vel_754.y = 0.0f;
            actor->reticle_vel_754.z = 0.0f;
        }
        Math_Calc_0007(&pos_err, &aim_pos, &actor->reticle_pos_748);
        Math_Calc_0008(&spring_delta, &pos_err, spring_stiffness);
        Math_Calc_0006(&actor->reticle_vel_754, &actor->reticle_vel_754, &spring_delta);
        Math_Calc_0006(&actor->reticle_pos_748, &actor->reticle_pos_748, &actor->reticle_vel_754);
        Math_Calc_0007(&pos_err, &pos_err, &actor->reticle_vel_754);
        Math_Calc_0008(&vel_limit, &pos_err, spring_damping);
        actor->reticle_vel_754.x = ActorState_ClampVelComponent(actor->reticle_vel_754.x, vel_limit.x);
        actor->reticle_vel_754.y = ActorState_ClampVelComponent(actor->reticle_vel_754.y, vel_limit.y);
        actor->reticle_vel_754.z = ActorState_ClampVelComponent(actor->reticle_vel_754.z, vel_limit.z);
        Math_Calc_0008(&actor->reticle_vel_754, &actor->reticle_vel_754, spring_damping);
        actor->reticle_icon_744 = (s32)reticle_icon;
        return;
    }

    if (actor->reticle_screen_mode_76c == 0) {
        actor->reticle_screen_mode_76c = 1;
        Camera_Update_0021(actor->camera_574, &actor->reticle_pos_748, &screen_x, &screen_y);
        actor->reticle_pos_748.x = screen_x;
        actor->reticle_pos_748.y = screen_y;
    }

    screen_x = actor->camera_574->viewport_x_294 + (actor->camera_574->viewport_w_28c * ACTOR_AIM_HALF_F);
    screen_y = actor->camera_574->viewport_y_298 + (actor->camera_574->viewport_h_290 * ACTOR_AIM_HALF_F);
    actor->reticle_pos_748.x = (f32)((f64)actor->reticle_pos_748.x +
                                     ((f64)(screen_x - actor->reticle_pos_748.x) * ACTOR_AIM_SCREEN_LERP_D));
    actor->reticle_pos_748.y = (f32)((f64)actor->reticle_pos_748.y +
                                     ((f64)(screen_y - actor->reticle_pos_748.y) * ACTOR_AIM_SCREEN_LERP_D));
    actor->reticle_icon_744 = (s32)reticle_icon;
}

void ActorState_Update_0018(void *actor_raw, void *camera_raw) {
    ActorAimEntity *actor = actor_raw;
    ActorAimCamera *camera = camera_raw;
    void *timing_raw = kCameraTable_0008;
    const ActorAimFrameTiming *frame_timing = timing_raw;
    void *gate_raw = gWorldState_0098;
    const ActorAimWorldGate *world_gate = gate_raw;
    void *screen_w_raw = kAnimTable_0016;
    const ActorAimScreenDim *screen_w = screen_w_raw;
    void *screen_h_raw = kAnimTable_0017;
    const ActorAimScreenDim *screen_h = screen_h_raw;
    s32 sprite_w;
    s32 sprite_h;
    s32 draw_allowed;
    s32 aux_icon;
    s32 main_icon;
    f32 half_w;
    f32 half_h;

    actor->reticle_anim_time_768 += frame_timing->frame_dt;
    if ((actor->reticle_state_734 == ACTOR_AIM_STATE_OFF) || (actor->desc_570->hide_reticle_40 == 1U)) {
        return;
    }

    Ai_Update_0006(ACTOR_AIM_HUD_FULL_ALPHA);
    if (world_gate->suppressed_00 != 0) {
        return;
    }

    draw_allowed = 1;
    aux_icon = actor->aux_reticle_icon_764;
    if (gActorFreezeFlag == 1U) {
        draw_allowed = ((u32)actor->split_hide_7f4 < 1U) ? 1 : 0;
    }

    if (aux_icon != ACTOR_AIM_NONE_ICON) {
        Ai_Update_0025(aux_icon,
                       (s32)actor->reticle_anim_time_768,
                       &sprite_w,
                       &sprite_h);
        half_w = (f32)(sprite_w / 2);
        half_h = (f32)(sprite_h / 2);
        if ((draw_allowed != 0) && (ActorState_IsPointInFront(camera, &actor->aux_reticle_pos_770) != 0)) {
            f32 anim_time = actor->reticle_anim_time_768;
            f32 proj_x;
            f32 proj_y;

            Camera_Update_0021(camera, &actor->aux_reticle_pos_770, &proj_x, &proj_y);
            if ((proj_x >= ACTOR_AIM_SCREEN_CLIP_MIN_F) &&
                (proj_x <= (f32)(screen_w->pixels_00 + ACTOR_AIM_SCREEN_MARGIN_PX)) &&
                (proj_y >= ACTOR_AIM_SCREEN_CLIP_MIN_F) &&
                (proj_y <= (f32)(screen_h->pixels_00 + ACTOR_AIM_SCREEN_MARGIN_PX))) {
                if (gActorFreezeFlag != 0U) {
                    proj_x = camera->viewport_x_294 +
                             ((proj_x / (f32)screen_w->pixels_00) * camera->viewport_w_28c);
                    proj_y = camera->viewport_y_298 +
                             ((proj_y / (f32)screen_h->pixels_00) * camera->viewport_h_290);
                }
                Ai_Update_0034(aux_icon,
                               (s32)anim_time,
                               (s16)(s32)(proj_x - (half_w - ACTOR_AIM_UNIT_F)),
                               (s16)(s32)(proj_y - (half_h - ACTOR_AIM_UNIT_F)),
                               ACTOR_AIM_UNIT_F,
                               ACTOR_AIM_UNIT_F,
                               1);
            }
        }
    }

    draw_allowed = 1;
    main_icon = actor->reticle_icon_744;
    if (gActorFreezeFlag == 1U) {
        draw_allowed = ((u32)actor->split_hide_7f4 < 1U) ? 1 : 0;
    }
    if (main_icon == ACTOR_AIM_NONE_ICON) {
        return;
    }

    if ((main_icon == ACTOR_AIM_CROSSHAIR_ICON_2C0) && (actor->reticle_screen_mode_76c == 0)) {
        if (ActorState_IsPointInFront(camera, &actor->reticle_pos_748) != 0) {
            f32 anim_time = actor->reticle_anim_time_768;
            f32 bar_x;
            f32 bar_y;

            Camera_Update_0021(camera, &actor->reticle_pos_748, &bar_x, &bar_y);
            bar_x = 0.0f;
            if ((bar_x <= (f32)(screen_w->pixels_00 + ACTOR_AIM_SCREEN_MARGIN_PX)) &&
                (bar_y >= ACTOR_AIM_SCREEN_CLIP_MIN_F) &&
                (bar_y <= (f32)(screen_h->pixels_00 + ACTOR_AIM_SCREEN_MARGIN_PX))) {
                if (gActorFreezeFlag != 0U) {
                    bar_x = camera->viewport_x_294;
                    bar_y = camera->viewport_y_298 +
                            ((bar_y / (f32)screen_h->pixels_00) * camera->viewport_h_290);
                }
                Ai_Update_0034(ACTOR_AIM_EDGE_BAR_LEFT_ICON,
                               (s32)anim_time,
                               (s16)(s32)(bar_x - ACTOR_AIM_EDGE_BAR_LEFT_PAD_F),
                               (s16)(s32)(bar_y - ACTOR_AIM_EDGE_BAR_SCALE_F),
                               ACTOR_AIM_EDGE_BAR_SCALE_F,
                               ACTOR_AIM_UNIT_F,
                               1);
            }
        }

        if (ActorState_IsPointInFront(camera, &actor->reticle_pos_748) != 0) {
            f32 anim_time = actor->reticle_anim_time_768;
            f32 bar_x;
            f32 bar_y;

            Camera_Update_0021(camera, &actor->reticle_pos_748, &bar_x, &bar_y);
            bar_y = 0.0f;
            if ((bar_x >= ACTOR_AIM_SCREEN_CLIP_MIN_F) &&
                (bar_x <= (f32)(screen_w->pixels_00 + ACTOR_AIM_SCREEN_MARGIN_PX)) &&
                (bar_y <= (f32)(screen_h->pixels_00 + ACTOR_AIM_SCREEN_MARGIN_PX))) {
                if (gActorFreezeFlag != 0U) {
                    bar_x = camera->viewport_x_294 +
                            ((bar_x / (f32)screen_w->pixels_00) * camera->viewport_w_28c);
                    bar_y = camera->viewport_y_298;
                }
                Ai_Update_0034(ACTOR_AIM_EDGE_BAR_TOP_ICON,
                               (s32)anim_time,
                               (s16)(s32)(bar_x - (ACTOR_AIM_EDGE_BAR_OFFSET_F - ACTOR_AIM_UNIT_F)),
                               (s16)(s32)(bar_y - ((2.0f * ACTOR_AIM_EDGE_BAR_OFFSET_F) - ACTOR_AIM_UNIT_F)),
                               ACTOR_AIM_UNIT_F,
                               ACTOR_AIM_EDGE_BAR_SCALE_F,
                               1);
            }
        }
    }

    Ai_Update_0025(main_icon,
                   (s32)actor->reticle_anim_time_768,
                   &sprite_w,
                   &sprite_h);
    half_w = (f32)(sprite_w / 2);
    half_h = (f32)(sprite_h / 2);
    if (draw_allowed == 0) {
        return;
    }

    if (actor->reticle_screen_mode_76c != 0) {
        if (main_icon != ACTOR_AIM_CROSSHAIR_ICON_2C0) {
            Ai_Update_0034(main_icon,
                           (s32)actor->reticle_anim_time_768,
                           (s16)(s32)(actor->reticle_pos_748.x - half_w),
                           (s16)(s32)(actor->reticle_pos_748.y - half_h),
                           ACTOR_AIM_UNIT_F,
                           ACTOR_AIM_UNIT_F,
                           0);
        }
        return;
    }

    if (ActorState_IsPointInFront(camera, &actor->reticle_pos_748) != 0) {
        f32 anim_time = actor->reticle_anim_time_768;
        f32 proj_x;
        f32 proj_y;

        Camera_Update_0021(camera, &actor->reticle_pos_748, &proj_x, &proj_y);
        if ((proj_x >= ACTOR_AIM_SCREEN_CLIP_MIN_F) &&
            (proj_x <= (f32)(screen_w->pixels_00 + ACTOR_AIM_SCREEN_MARGIN_PX)) &&
            (proj_y >= ACTOR_AIM_SCREEN_CLIP_MIN_F) &&
            (proj_y <= (f32)(screen_h->pixels_00 + ACTOR_AIM_SCREEN_MARGIN_PX))) {
            if (gActorFreezeFlag != 0U) {
                proj_x = camera->viewport_x_294 +
                         ((proj_x / (f32)screen_w->pixels_00) * camera->viewport_w_28c);
                proj_y = camera->viewport_y_298 +
                         ((proj_y / (f32)screen_h->pixels_00) * camera->viewport_h_290);
            }
            Ai_Update_0034(main_icon,
                           (s32)anim_time,
                           (s16)(s32)(proj_x - (half_w - ACTOR_AIM_UNIT_F)),
                           (s16)(s32)(proj_y - (half_h - ACTOR_AIM_UNIT_F)),
                           ACTOR_AIM_UNIT_F,
                           ACTOR_AIM_UNIT_F,
                           1);
        }
    }
}
