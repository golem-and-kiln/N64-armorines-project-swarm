/* Target acquisition with line-of-sight/FOV filtering and navigation/sight goal dispatch. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/target_los_fov_acquisition.h"

/* Converts an IEEE-754 float value into its raw 32-bit integer bit pattern. */
static s32 WorldEvt_FloatToBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

/* Populates a 0x44-byte resolved target info block from a computed goal and yaw delta. */
static void WorldEvt_FillTargetInfo(WorldEvtTargetInfo *out_info, WorldEvtActor *actor,
                                    s32 nav_mode, WorldEvtActor *target,
                                    f32 yaw_delta, Vec3f goal_pos) {
    Vec3f delta;

    Math_Calc_0007(&delta, &goal_pos, &actor->pos);
    out_info->nav_mode_00 = nav_mode;
    out_info->target_04 = target;
    out_info->yaw_delta_08 = yaw_delta;
    out_info->goal_pos_0c = goal_pos;
    out_info->delta_3d_18 = delta;
    out_info->dist_3d_24 = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));

    delta.y = 0.0f;
    goal_pos.y = 0.0f;
    out_info->flat_goal_pos_28 = goal_pos;
    out_info->delta_xz_34 = delta;
    out_info->dist_xz_40 = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
}

s32 WorldEvt_Update_0020(s32 actor_addr, s32 pose_addr, s32 check_sight, s32 check_nav) {
    WorldEvtActor *actor = (WorldEvtActor *)(uintptr_t)(u32)actor_addr;
    WorldEvtPoseState *pose = (WorldEvtPoseState *)(uintptr_t)(u32)pose_addr;
    void *actor_raw = actor;
    void *pose_raw = pose;
    WorldEvtActor *candidates[WORLD_EVT_MAX_CANDIDATES];
    s32 candidate_count = 0;
    WorldEvtActor *best_target = NULL;
    const WorldEvtActorDesc *actor_desc;
    f32 sight_range;
    f32 horiz_fov;
    f32 vert_fov;
    s32 can_search;

    if (pose->forced_target_7c != NULL) {
        if (check_nav != 0) {
            WorldEvt_Dispatch_0019(actor_raw, pose_raw, pose->forced_target_7c);
        }
        return (s32)(uintptr_t)pose->forced_target_7c;
    }

    actor_desc = actor->desc_14;
    if (actor_desc->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) {
        if (actor->sight_override_187 == 0) {
            sight_range = actor_desc->sight_range_40;
            horiz_fov = actor_desc->horiz_fov_44;
            vert_fov = actor_desc->vert_fov_48;
        } else {
            horiz_fov = WORLD_EVT_OVERRIDE_FOV;
            sight_range = WORLD_EVT_DEFAULT_SIGHT_RANGE;
            vert_fov = horiz_fov;
        }
    } else if (actor_desc->kind_00 == WORLD_EVT_ACTOR_KIND_ALT) {
        sight_range = actor_desc->sight_range_40;
        horiz_fov = actor_desc->horiz_fov_44;
        vert_fov = actor_desc->vert_fov_48;
    } else {
        sight_range = WORLD_EVT_DEFAULT_SIGHT_RANGE;
        horiz_fov = WORLD_EVT_DEFAULT_HORIZ_FOV;
        vert_fov = WORLD_EVT_DEFAULT_VERT_FOV;
    }

    can_search = 1;
    if (CoreCmd_Calc_0019() != 0) {
        can_search = 0;
        if (CoreCmd_Get_0036() >= WORLD_EVT_CORECMD_MIN_ALLOW) {
            can_search = (CoreCmd_Get_0036() < WORLD_EVT_CORECMD_MAX_ALLOW) ? 1 : 0;
        }
    }

    if ((actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_SKIP_SEARCH) ||
        ((actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) &&
         (actor->mode_slots_290[(s32)actor->mode_index_293] == WORLD_EVT_MODE_SLOT_CMD_LOCK) &&
         (pose->requested_state_34 == WORLD_EVT_STATE_ID_CMD_LOCK))) {
        can_search = 0;
    }

    if (can_search != 0) {
        WorldEvtActor *slot_actor;
        f32 best_dist_sq;
        s32 idx;

        if (check_nav != 0) {
            if (actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) {
                s8 target_tier = pose->target_tier_143;

                if (((pose->ref_actor_84 != NULL) ||
                     ((AnimPose_Get_0133(actor_raw) != NULL) && (actor->target_block_274 == 0))) &&
                    (((target_tier == WORLD_EVT_TIER_GROUND) &&
                      ((actor->desc_14->tier_flags_54 & WORLD_EVT_TIER_FLAG_0) != 0U)) ||
                     ((target_tier == WORLD_EVT_TIER_AIR) &&
                      ((actor->desc_14->tier_flags_54 & WORLD_EVT_TIER_FLAG_1) != 0U)) ||
                     ((target_tier == WORLD_EVT_TIER_WATER) &&
                      ((actor->desc_14->tier_flags_54 & WORLD_EVT_TIER_FLAG_2) != 0U)))) {
                    s32 found_addr = RenderSet_Update_0048(gSceneRegistry, actor_raw);

                    if (found_addr != 0) {
                        candidates[candidate_count++] =
                            (WorldEvtActor *)(uintptr_t)(u32)found_addr;
                    }
                }

                if ((pose->ref_actor_84 != NULL) &&
                    (((target_tier == WORLD_EVT_TIER_GROUND) &&
                      ((actor->desc_14->tier_mask_a4 & WORLD_EVT_TIER_MASK_0) != 0U)) ||
                     ((target_tier == WORLD_EVT_TIER_AIR) &&
                      ((actor->desc_14->tier_mask_a4 & WORLD_EVT_TIER_MASK_1) != 0U)) ||
                     ((target_tier == WORLD_EVT_TIER_WATER) &&
                      ((actor->desc_14->tier_mask_a4 & WORLD_EVT_TIER_MASK_2) != 0U)))) {
                    s32 found_addr = RenderSet_Calc_0049(gSceneRegistry, actor_raw);

                    if (found_addr != 0) {
                        candidates[candidate_count++] =
                            (WorldEvtActor *)(uintptr_t)(u32)found_addr;
                    }
                }
            }

            if (pose->primary_target_6c != NULL) {
                candidates[candidate_count++] = pose->primary_target_6c;
            }
        }

        if (actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) {
            s32 fallback_addr;

            if (actor->alert_val_150 < 0) {
                WorldEvtActor *alert_cand =
                    RenderSet_Calc_0047(gSceneRegistry, actor_raw, -1, 1, 1);

                if (alert_cand != NULL) {
                    candidates[candidate_count++] = alert_cand;
                }
            }

            if (AnimPose_Get_0126(actor_raw) != 0) {
                WorldEvtActor *special_cand =
                    RenderSet_Calc_0047(gSceneRegistry, actor_raw, -1, 1, 1);

                if ((special_cand != NULL) &&
                    ((special_cand->flags_e0 & WORLD_EVT_ACTOR_FLAG_SPECIAL_MASK) ==
                     WORLD_EVT_ACTOR_FLAG_SPECIAL_MASK) &&
                    (special_cand->desc_14->sub_kind_70 == WORLD_EVT_ACTOR_SUBKIND_SPECIAL)) {
                    candidates[candidate_count++] = special_cand;
                }
            }

            fallback_addr = RenderSet_Calc_0050(gSceneRegistry, actor_raw);
            if (fallback_addr != 0) {
                candidates[candidate_count++] = (WorldEvtActor *)(uintptr_t)(u32)fallback_addr;
            }
        }

        if ((actor->flags_e0 & WORLD_EVT_ACTOR_FLAG_SLOT_OWNER) != 0U) {
            slot_actor = ActorSlot_Calc_0032(gRenderState_0108, actor->pos.x, actor->pos.y,
                                             actor->pos.z, actor->owner_1bc);
        } else {
            slot_actor = ActorSlot_Calc_0031(gRenderState_0108, actor->pos.x, actor->pos.y,
                                             actor->pos.z);
        }

        if ((slot_actor != NULL) && (slot_actor->slot_state_610 != WORLD_EVT_SLOT_STATE_IGNORE)) {
            s32 include_slot = 1;

            if (actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) {
                if ((AnimPose_Get_0131(actor_raw) != NULL) &&
                    (pose->requested_state_34 != WORLD_EVT_STATE_ID_FLEE)) {
                    include_slot = 0;
                } else if ((actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) &&
                           (pose->alert_flag_37 == 0)) {
                    const void *mode_table_raw = kWorldTable_0022;
                    const WorldEvtSlotModeEntry *mode_table = mode_table_raw;
                    const u32 *mode_flags = mode_table[slot_actor->slot_state_610].flags_ptr_00;

                    if ((*mode_flags & WORLD_EVT_SLOT_FLAG_STEALTH) != 0U) {
                        horiz_fov *= WORLD_EVT_STEALTH_FOV_SCALE;
                        vert_fov *= WORLD_EVT_STEALTH_FOV_SCALE;
                        sight_range *= WORLD_EVT_STEALTH_RANGE_SCALE;
                    }
                }
            }

            if (include_slot != 0) {
                candidates[candidate_count++] = slot_actor;
            }
        }

        best_dist_sq = WORLD_EVT_DIST_MAX_SQ;
        best_target = NULL;

        for (idx = 0; idx < candidate_count; idx++) {
            WorldEvtActor *candidate = candidates[idx];
            s32 candidate_valid = 0;
            f32 dist_sq = WorldEvt_Update_0045(candidate, actor->pos.x, actor->pos.y,
                                               actor->pos.z);

            if (!(dist_sq < best_dist_sq)) {
                continue;
            }

            if (check_nav != 0) {
                if ((actor->desc_14->kind_00 != WORLD_EVT_ACTOR_KIND_PLAYER) ||
                    (pose->alert_flag_37 != 0)) {
                    s32 within_leash = 1;

                    if (AnimPose_Get_0139(actor_raw) != NULL) {
                        f32 home_dist_sq = WorldEvt_Calc_0046(
                            candidate,
                            pose->home_pos_b4.x,
                            WorldEvt_FloatToBits(pose->home_pos_b4.y),
                            pose->home_pos_b4.z
                        );
                        f32 leash_a = AnimPose_Calc_0163(actor_raw);
                        f32 leash_b = AnimPose_Calc_0163(actor_raw);

                        if (!(home_dist_sq < (leash_a * leash_b))) {
                            within_leash = 0;
                        }
                    }

                    if (within_leash != 0) {
                        candidate_valid = WorldEvt_Dispatch_0019(actor_raw, pose_raw, candidate);
                    }
                }

                if (candidate->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_DIRECT) {
                    candidate_valid = WorldEvt_Dispatch_0019(actor_raw, pose_raw, candidate);
                }
            }

            if (check_sight != 0) {
                s32 los_blocked = 0;

                if (AnimPose_Get_0127(actor_raw) == 0) {
                    WorldEvtActorHeader saved_header;
                    const void *ray_hit_raw = gRenderState_0085;
                    const WorldEvtRaycastHit *ray_hit = ray_hit_raw;
                    Vec3f eye_pos;
                    s32 hit;

                    memcpy(&saved_header, candidate, sizeof(saved_header));
                    candidate->pos.y += (AnimPose_Dispatch_0119(candidate) *
                                         WORLD_EVT_LOS_HEIGHT_RATIO);
                    candidate->pos.y += candidate->offset_y_60;

                    eye_pos = actor->pos;
                    eye_pos.y += (AnimPose_Dispatch_0119(actor_raw) * WORLD_EVT_LOS_HEIGHT_RATIO);
                    eye_pos.y += actor->offset_y_60;

                    hit = RenderFx_Update_0078(candidate, eye_pos.x, eye_pos.y, eye_pos.z,
                                               &gRenderState_0081);
                    if (ray_hit->hit_actor_00 == actor_raw) {
                        hit = 0;
                    }

                    memcpy(candidate, &saved_header, sizeof(saved_header));
                    if (hit != 0) {
                        los_blocked = 1;
                    }
                }

                if (los_blocked != 0) {
                    continue;
                }

                if ((actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) ||
                    (actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_ALT)) {
                    if (WorldEvt_Update_0017(actor_raw, candidate,
                                             WorldEvt_FloatToBits(sight_range),
                                             horiz_fov, vert_fov) != 0) {
                        PlayerWep_Update_0006((s32)(uintptr_t)actor_raw, pose_raw,
                                              &candidate->pos, WORLD_EVT_ALERT_NOTIFY_KIND);
                        candidate_valid = 1;
                    }
                } else {
                    candidate_valid = 1;
                }
            }

            if (candidate_valid != 0) {
                best_dist_sq = dist_sq;
                best_target = candidate;
            }
        }
    }

    if ((check_nav != 0) && (best_target == NULL) &&
        (WorldEvt_Dispatch_0019(actor_raw, pose_raw, NULL) == 0)) {
        pose->home_pos_b4 = actor->pos;
        pose->home_surface_c0 = actor->surface_10;
    }

    return (s32)(uintptr_t)best_target;
}

s32 WorldEvt_Dispatch_0021(void *actor_raw, void *pose_raw, s32 unused_target_id,
                           s32 out_info_addr) {
    WorldEvtActor *actor = actor_raw;
    WorldEvtPoseState *pose = pose_raw;
    WorldEvtTargetInfo *out_info = (WorldEvtTargetInfo *)(uintptr_t)(u32)out_info_addr;
    WorldEvtActor *target;
    Vec3f goal_pos = {0.0f, 0.0f, 0.0f};
    s32 goal_surface = 0;
    s32 use_steer = 0;
    s32 target_tier = -1;
    s32 nav_mode;
    f32 standoff_dist;
    f32 yaw_delta;

    (void)unused_target_id;

    if (actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) {
        target_tier = (s32)pose->target_tier_143;
    }

    if ((s32)pose->update_slot_d2 == (s32)gWorldState_0085) {
        if (((pose->flags_00 & WORLD_EVT_POSE_FLAG_HOLD_NAV_TGT) != 0U) &&
            (pose->forced_target_7c == NULL)) {
            if (WorldEvt_Dispatch_0019(actor_raw, pose_raw, pose->nav_target_8c) == 0) {
                pose->fallback_surface_f8 = 0;
                pose->flags_00 &= ~WORLD_EVT_POSE_FLAG_HOLD_NAV_TGT;
            }
        } else {
            s32 next_target_addr = WorldEvt_Update_0020(
                (s32)(uintptr_t)actor_raw,
                (s32)(uintptr_t)pose_raw,
                0,
                1
            );

            pose->nav_target_8c = (WorldEvtActor *)(uintptr_t)(u32)next_target_addr;
        }
    }

    target = pose->nav_target_8c;
    nav_mode = WorldEvt_Update_0018(actor_raw, pose_raw, target);

    if (target != NULL) {
        switch (nav_mode) {
        case WORLD_EVT_NAV_TARGET_STANDOFF: {
            Vec3f offset_dir;
            Vec3f stand_pos;
            f32 stand_len;

            if (pose->ref_actor_84 != NULL) {
                Math_Calc_0007(&offset_dir, &target->pos, &pose->ref_actor_84->pos);
                offset_dir.y = 0.0f;
                Math_Update_0011(&offset_dir);
            } else {
                offset_dir.x = 0.0f;
                offset_dir.y = 0.0f;
                offset_dir.z = 0.0f;
            }

            stand_len = AnimPose_Dispatch_0120(target) +
                        AnimPose_Dispatch_0120(actor_raw) +
                        WORLD_EVT_STANDOFF_MARGIN;
            Math_Calc_0008(&offset_dir, &offset_dir, stand_len);
            Math_Calc_0006(&stand_pos, &target->pos, &offset_dir);
            AnimPose_Update_0171(target, stand_pos.x, stand_pos.y, stand_pos.z,
                                 &goal_pos, &goal_surface, 0, 0);
            break;
        }

        case WORLD_EVT_NAV_TARGET_FALLBACK:
            goal_pos = pose->fallback_pos_ec;
            goal_surface = pose->fallback_surface_f8;
            break;

        case WORLD_EVT_NAV_TARGET_LOCKED:
            goal_pos = pose->locked_pos_dc;
            goal_surface = pose->locked_surface_e8;
            break;

        case WORLD_EVT_NAV_TARGET_GLOBAL: {
            const void *global_pos_raw = &gWorldState_0086;
            const Vec3f *global_pos = global_pos_raw;

            goal_pos = *global_pos;
            goal_surface = (s32)gWorldState_0087;
            break;
        }

        default:
            goal_pos = target->pos;
            goal_surface = target->surface_10;

            if ((actor->type_c4 == WORLD_EVT_ACTOR_TYPE_ANCHOR_A) ||
                (actor->type_c4 == WORLD_EVT_ACTOR_TYPE_ANCHOR_B) ||
                (actor->type_c4 == WORLD_EVT_ACTOR_TYPE_ANCHOR_C)) {
                pose->fallback_pos_ec = pose->anchor_pos_a4;
                pose->fallback_surface_f8 = 0;
            } else {
                pose->fallback_pos_ec = target->pos;
                pose->fallback_surface_f8 = target->surface_10;
            }

            if (target_tier == WORLD_EVT_TIER_AIR) {
                f64 eye_offset = ((f64)AnimPose_Dispatch_0119(target) *
                                  WORLD_EVT_EYE_HEIGHT_RATIO) +
                                 (f64)target->offset_y_60;

                goal_pos.y = (f32)((f64)goal_pos.y + eye_offset);
            }
            break;
        }

        standoff_dist = AnimPose_Dispatch_0120(target) + AnimPose_Dispatch_0120(actor_raw);
        if ((nav_mode == WORLD_EVT_NAV_TARGET_DIRECT) ||
            (nav_mode == WORLD_EVT_NAV_TARGET_STANDOFF)) {
            standoff_dist = 0.0f;
        } else if (nav_mode == WORLD_EVT_NAV_TARGET_PRIMARY) {
            standoff_dist += WORLD_EVT_PRIMARY_STANDOFF_PAD;
        }

        use_steer = 1;
        if (pose->cmd_98.opcode == WORLD_EVT_CMD_OP_PENDING_A) {
            pose->cmd_98.opcode = WORLD_EVT_CMD_OP_ACTIVE_A;
        } else if (pose->cmd_98.opcode == WORLD_EVT_CMD_OP_PENDING_B) {
            pose->cmd_98.opcode = WORLD_EVT_CMD_OP_ACTIVE_B;
        }
    } else {
        standoff_dist = 0.0f;

        switch (nav_mode) {
        case WORLD_EVT_NAV_TARGET_HOME:
            goal_pos = pose->home_pos_b4;
            goal_surface = pose->home_surface_c0;
            use_steer = 1;
            break;

        case WORLD_EVT_NAV_TARGET_COMMAND: {
            const WorldEvtCommandWaypoint *waypoint = SwarmCommand_Dispatch(&pose->cmd_98);

            goal_pos = waypoint->pos;
            goal_surface = waypoint->surface_0c;
            if ((pose->cmd_98.opcode == WORLD_EVT_CMD_OP_ACTIVE_A) ||
                (pose->cmd_98.opcode == WORLD_EVT_CMD_OP_ACTIVE_B)) {
                use_steer = 1;
            }
            break;
        }

        case WORLD_EVT_NAV_TARGET_SELF:
            goal_pos = actor->pos;
            goal_surface = actor->surface_10;
            if (target_tier == WORLD_EVT_TIER_WATER) {
                goal_pos.y = AnimPose_Update_0172(actor_raw);
            }
            break;

        case WORLD_EVT_NAV_TARGET_LOCKED:
            goal_pos = pose->locked_pos_dc;
            goal_surface = pose->locked_surface_e8;
            use_steer = 1;
            break;

        case WORLD_EVT_NAV_TARGET_GLOBAL: {
            const void *global_pos_raw = &gWorldState_0086;
            const Vec3f *global_pos = global_pos_raw;

            goal_pos = *global_pos;
            goal_surface = (s32)gWorldState_0087;
            use_steer = 1;
            break;
        }

        case WORLD_EVT_NAV_TARGET_FALLBACK:
            goal_pos = pose->fallback_pos_ec;
            goal_surface = pose->fallback_surface_f8;
            use_steer = 1;
            break;

        default:
            break;
        }
    }

    (void)goal_surface;

    if ((actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) &&
        (pose->target_tier_143 == WORLD_EVT_TIER_AIR)) {
        WorldEvtActor *slot_actor = ActorSlot_Calc_0031(gRenderState_0108, actor->pos.x,
                                                        actor->pos.y, actor->pos.z);

        if (slot_actor != NULL) {
            goal_pos.y = (f32)((f64)slot_actor->pos.y +
                               ((f64)AnimPose_Dispatch_0119(slot_actor) *
                                WORLD_EVT_EYE_HEIGHT_RATIO));
        }
    }

    Math_Calc_0006(&goal_pos, &goal_pos, &pose->goal_offset_70);

    if (0.0f < standoff_dist) {
        Vec3f away_vec;
        f32 away_yaw;

        Math_Calc_0007(&away_vec, &actor->pos, &goal_pos);
        away_yaw = Math_Update_0005(&away_vec);
        goal_pos.x -= standoff_dist * sinf(away_yaw);
        goal_pos.z -= standoff_dist * cosf(away_yaw);
    }

    if (target_tier == WORLD_EVT_TIER_WATER) {
        if (!(goal_pos.y < AnimPose_Update_0172(actor_raw))) {
            goal_pos.y = AnimPose_Update_0172(actor_raw);
        }
    }

    if (use_steer != 0) {
        f32 step_dist = AnimPose_Update_0162(actor_raw);
        Vec3f steer_pos;

        steer_pos.x = actor->pos.x + (step_dist * sinf(pose->goal_yaw_90));
        steer_pos.y = pose->goal_y_94;
        steer_pos.z = actor->pos.z + (step_dist * cosf(pose->goal_yaw_90));

        yaw_delta = WorldEvt_Update_0023(
            actor_raw,
            steer_pos.x,
            WorldEvt_FloatToBits(steer_pos.y),
            steer_pos.z,
            (s32)(uintptr_t)target,
            WORLD_EVT_STEER_LOOKAHEAD_SCALE
        );
        goal_pos.y = pose->goal_y_94;
    } else {
        yaw_delta = WorldEvt_Update_0039(actor_raw, goal_pos.x, goal_pos.y, goal_pos.z);
    }

    WorldEvt_FillTargetInfo(out_info, actor, nav_mode, target, yaw_delta, goal_pos);
    return 0;
}

s32 WorldEvt_Dispatch_0022(void *actor_raw, void *pose_raw, s32 unused_target_id,
                           void *out_info_raw) {
    WorldEvtActor *actor = actor_raw;
    WorldEvtPoseState *pose = pose_raw;
    WorldEvtTargetInfo *out_info = out_info_raw;
    WorldEvtActor *target = NULL;
    Vec3f goal_pos = {0.0f, 0.0f, 0.0f};
    f32 yaw_delta = 0.0f;
    s32 use_nav_override = 0;
    s32 nav_mode = WORLD_EVT_NAV_TARGET_DEFAULT;

    (void)unused_target_id;

    if ((s32)pose->update_slot_d2 == (s32)gWorldState_0085) {
        if (((pose->flags_00 & WORLD_EVT_POSE_FLAG_HOLD_SIGHT_TGT) == 0U) ||
            (pose->forced_target_7c != NULL)) {
            s32 next_target_addr = WorldEvt_Update_0020(
                (s32)(uintptr_t)actor_raw,
                (s32)(uintptr_t)pose_raw,
                1,
                0
            );

            pose->ref_actor_84 = (WorldEvtActor *)(uintptr_t)(u32)next_target_addr;
        }
    }

    if ((actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) &&
        (pose->requested_state_34 == WORLD_EVT_STATE_ID_CMD_OVERRIDE)) {
        if (WorldEvt_Update_0018(actor_raw, pose_raw, pose->nav_target_8c) ==
            WORLD_EVT_NAV_TARGET_COMMAND) {
            nav_mode = WORLD_EVT_NAV_TARGET_COMMAND;
            target = pose->nav_target_8c;
            use_nav_override = 1;
        }
    }

    if (use_nav_override == 0) {
        target = pose->ref_actor_84;
        nav_mode = WorldEvt_Update_0018(actor_raw, pose_raw, target);
    }

    if (target != NULL) {
        goal_pos = target->pos;
        yaw_delta = WorldEvt_Update_0039(actor_raw, goal_pos.x, goal_pos.y, goal_pos.z);
    } else {
        switch (nav_mode) {
        case WORLD_EVT_NAV_TARGET_HOME:
            goal_pos = pose->home_pos_b4;
            yaw_delta = pose->home_yaw_a0 - actor->yaw_5c;
            break;

        case WORLD_EVT_NAV_TARGET_COMMAND: {
            const WorldEvtCommandWaypoint *waypoint = SwarmCommand_Dispatch(&pose->cmd_98);

            goal_pos = waypoint->pos;
            if ((waypoint->flags_14 & WORLD_EVT_WAYPOINT_FLAG_HAS_YAW) != 0U) {
                yaw_delta = waypoint->facing_yaw_10 - actor->yaw_5c;
            } else {
                yaw_delta = WorldEvt_Update_0039(actor_raw, goal_pos.x, goal_pos.y, goal_pos.z);
            }
            break;
        }

        case WORLD_EVT_NAV_TARGET_SELF:
            goal_pos = actor->pos;
            yaw_delta = 0.0f;
            break;

        case WORLD_EVT_NAV_TARGET_LOCKED:
            goal_pos = pose->locked_pos_dc;
            break;

        case WORLD_EVT_NAV_TARGET_GLOBAL: {
            const void *global_pos_raw = &gWorldState_0086;
            const Vec3f *global_pos = global_pos_raw;

            goal_pos = *global_pos;
            break;
        }

        case WORLD_EVT_NAV_TARGET_FALLBACK:
            goal_pos = pose->fallback_pos_ec;
            break;

        default:
            break;
        }
    }

    Math_Calc_0051(&yaw_delta);
    WorldEvt_FillTargetInfo(out_info, actor, nav_mode, target, yaw_delta, goal_pos);
    return 0;
}
