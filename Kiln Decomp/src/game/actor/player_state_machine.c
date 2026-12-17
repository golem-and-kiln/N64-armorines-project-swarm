/* Player actor frame update, state machine transition, and water-state checks. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/player_state_machine.h"
#include <string.h>

static void *ActorState_AddrToPtr(s32 raw_addr) {
    uintptr_t addr = (uintptr_t)(u32)raw_addr;
    void *ptr = NULL;

    memcpy(&ptr, &addr, sizeof(ptr));
    return ptr;
}

static s32 ActorState_IsLockedState(s16 state_id) {
    return (state_id == ACTOR_STATE_ID_LOCKED_C ||
            state_id == ACTOR_STATE_ID_LOCKED_A ||
            state_id == ACTOR_STATE_ID_LOCKED_B) ? 1 : 0;
}

static s32 ActorState_IsWaterState(s16 state_id) {
    return (state_id == ACTOR_STATE_ID_SWIM_IDLE ||
            state_id == ACTOR_STATE_ID_SWIM_SUBMERGE ||
            state_id == ACTOR_STATE_ID_WATER_ENTER ||
            state_id == ACTOR_STATE_ID_WATER_SURFACE ||
            state_id == ACTOR_STATE_ID_WATER_ALT) ? 1 : 0;
}

static void ActorState_UpdateMatchEvents(ActorStatePlayer *player, void *actor_raw) {
    void *match_raw = gWorldState_0099;
    ActorStateMatchState *match_state = match_raw;

    if (gActorState_0077 != ACTOR_STATE_LEVEL_SPECIAL_A &&
        gActorState_0077 != ACTOR_STATE_LEVEL_SPECIAL_B) {
        CoreCmd_Step_0105(gWorldState_0099);
    }

    if (CoreCmd_Stub_0098(gWorldState_0099) != NULL &&
        CoreCmd_Calc_0099(gWorldState_0099) == NULL) {
        if (ActorFx_Update_0052((s32)(uintptr_t)player->sector_10) == NULL) {
            ActorState_Update_0011(
                actor_raw,
                (s32)(uintptr_t)actor_raw,
                ACTOR_STATE_HIT_FLAG_SECTOR,
                ACTOR_STATE_HIT_EFFECT_SECTOR
            );
        } else {
            s32 required_count = ACTOR_STATE_REQ_COUNT_DEFAULT;
            s32 passed_count = 0;
            s32 all_passed = 0;
            s32 total_count = (s32)(uintptr_t)CoreCmd_Stub_0101(gWorldState_0099);
            s32 idx;

            if (gActorState_0077 == ACTOR_STATE_LEVEL_SPECIAL_A) {
                required_count = ACTOR_STATE_REQ_COUNT_SPECIAL;
            }
            if (total_count >= required_count) {
                for (idx = 0; idx < total_count; idx++) {
                    s32 entry_id = (s32)(uintptr_t)CoreCmd_Get_0102((s32)(uintptr_t)gWorldState_0099, idx);

                    if (ActorFx_Update_0051(entry_id) != NULL) {
                        passed_count++;
                    }
                }
                if (passed_count >= required_count) {
                    all_passed = 1;
                }
            }
            if (all_passed != 0) {
                if (player->sector_10 != NULL) {
                    SwarmActor_DispatchEffectSecondary(
                        player->sector_10,
                        ACTOR_STATE_DISPATCH_SECTOR_CLEAR,
                        (u32)(uintptr_t)actor_raw
                    );
                }
            } else {
                ActorSlot_Update_0044(gRenderState_0108);
            }
        }
        CoreCmd_Step_0105(gWorldState_0099);
    }

    if (gActorFreezeFlag == 1U) {
        u8 freeze_mode;

        if (gWorldState_0096 == ACTOR_STATE_SCORE_MODE_HOLD &&
            ActorFx_Update_0053((s32)(uintptr_t)player->sector_10) != NULL &&
            ((f64)gActorFloat_0087 > 0.0 || gMissionState_0699 == 0U) &&
            player->health_57c > 0) {
            if (player->desc_570->score_08 < ACTOR_STATE_MAX_SCORE) {
                player->desc_570->score_08 = (u16)(player->desc_570->score_08 + 1U);
            } else {
                ActorSlot_Update_0036(gRenderState_0108);
            }
        }

        freeze_mode = gActorFreezeFlag;
        if (freeze_mode == 1U &&
            gWorldState_0096 == ACTOR_STATE_SCORE_MODE_CTF &&
            player->carrying_flag_798 != 0) {
            if (player->team_7f0 == 1) {
                if (ActorFx_Update_0055((s32)(uintptr_t)player->sector_10) != NULL) {
                    match_state->team_a_flag_34 = 0;
                    player->carrying_flag_798 = 0;
                    match_state->team_a_event_40 = (s32)freeze_mode;
                    match_state->team_a_score_30 += 1;
                    player->desc_570->score_08 = (u16)(player->desc_570->score_08 + ACTOR_STATE_CTF_BONUS_SCORE);
                    ActorSlot_Update_0028(gRenderState_0108, kActorTable_0001);
                }
            } else {
                if (ActorFx_Update_0054((s32)(uintptr_t)player->sector_10) != NULL) {
                    match_state->team_b_flag_38 = 0;
                    player->carrying_flag_798 = 0;
                    match_state->team_b_event_3c = (s32)freeze_mode;
                    match_state->team_b_score_2c += 1;
                    player->desc_570->score_08 = (u16)(player->desc_570->score_08 + ACTOR_STATE_CTF_BONUS_SCORE);
                    ActorSlot_Update_0028(gRenderState_0108, kActorTable_0002);
                }
            }
        }
    }
}

static void ActorState_StepPhysics(
    ActorStatePlayer *player,
    void *actor_raw,
    const ActorStateFrameTiming *frame_timing,
    u32 dispatch_flags,
    u32 primary_effect_flags
) {
    const SwarmAnimHandle *anim_handle = actor_raw;
    const void *step_table_raw = kActorTable_0036;
    const ActorStateStepTableEntry *step_table = step_table_raw;
    const void *col_table_raw = kWorldTable_0022;
    const ActorStateCollisionTableEntry *col_table = col_table_raw;
    void *hit_slot_raw = gRenderState_0085;
    const ActorStateHitSlot *hit_slot = hit_slot_raw;
    ActorStateSector *sector;
    void *anim_res_raw;
    f32 horiz_speed;
    s32 on_ground;
    ActorStateSector *prev_sector;
    Vec3f prev_pos;
    void *prev_res_raw;
    const ActorStateAnimResource *prev_res;
    void *cur_res_raw;
    const ActorStateAnimResource *cur_res;
    s32 *collision_profile;
    f32 stance_delta;
    f32 stance_rate;
    f32 next_stance_height;
    s32 hit_result;
    ActorStateSector *cur_sector;
    void *post_res_raw;
    const ActorStateAnimResource *post_res;
    ActorStateHitActor *hit_actor;

    WorldEvt_Update_0014(actor_raw, &player->flags_150);
    player->prev_step_state_614 = player->state_id_610;
    player->prev_step_flags_61c = player->flags_624;

    sector = player->sector_10;
    anim_res_raw = SwarmAnimHandle_QueryResource(anim_handle);
    ActorSlot_Update_0086(actor_raw, actor_raw, anim_res_raw);

    if (gActorFreezeFlag == 0U) {
        f32 hud_depth = 0.0f;

        if (sector != NULL && (sector->flags_02 & ACTOR_STATE_SECTOR_FLAG_WATER) != 0U) {
            f32 surface_y = ActorFx_Update_0007(sector, player->pos.x, player->pos.z);
            f32 floor_y = ActorFx_Update_0027(sector, player->pos.x, player->pos.z);
            f32 depth = (f32)(s32)(surface_y - floor_y);

            if (depth < ACTOR_STATE_WATER_DEPTH_MAX_F) {
                hud_depth = (f32)(1.0 - (f64)(depth * ACTOR_STATE_WATER_DEPTH_INV_F));
            }
        }
        Hud_Update_0136(hud_depth);
    }

    if (anim_res_raw != NULL) {
        player->step_dt_62c = frame_timing->delta_time * player->speed_scale_730;
    } else {
        player->step_dt_62c = frame_timing->delta_time;
    }

    ActorSlot_Update_0085(actor_raw, (s32)(uintptr_t)actor_raw);

    horiz_speed = sqrtf(
        (player->move_speed_x_680 * player->move_speed_x_680) +
        (player->move_speed_z_684 * player->move_speed_z_684)
    );
    player->horiz_speed_688 = horiz_speed;
    player->distance_accum_708 = (f32)((f64)player->distance_accum_708 + ((f64)horiz_speed * ACTOR_STATE_DIST_ACCUM_FAST_D));
    player->distance_accum_704 = (f32)((f64)player->distance_accum_704 + ((f64)horiz_speed * ACTOR_STATE_DIST_ACCUM_SLOW_D));

    player->saved_pos_6a8 = player->pos;
    player->state_timer_618 += frame_timing->delta_time;

    on_ground = AnimPose_Update_0165(actor_raw);
    if (on_ground != 0 &&
        player->was_on_ground_690 == 0 &&
        player->prev_vel_y_68c < ACTOR_STATE_HARD_LAND_VEL_Y_F) {
        ActorFx_Update_0005(actor_raw);
    }
    player->was_on_ground_690 = on_ground;
    player->prev_vel_y_68c = player->vel_18.y;

    if (on_ground == 0 &&
        player->state_id_610 != ACTOR_STATE_ID_LADDER &&
        (player->flags_150 & ACTOR_STATE_FLAG_150_AIRBORNE) == 0U) {
        player->air_time_6a4 += frame_timing->delta_time;
    } else {
        player->air_time_6a4 = 0.0f;
    }

    if ((u16)player->state_id_610 >= 2U && player->health_57c != 0) {
        ActorSlot_Update_0123(actor_raw, (s32)(uintptr_t)actor_raw);
        ActorState_Update_0032(actor_raw, actor_raw);
        ActorSlot_Update_0120(actor_raw, actor_raw);
        ActorSlot_Update_0121(actor_raw, actor_raw);
        ActorState_Update_0002(actor_raw);
    }

    prev_sector = player->sector_10;
    prev_pos = player->pos;
    prev_res_raw = SwarmAnimHandle_QueryResource(anim_handle);
    prev_res = prev_res_raw;

    if (CoreCmd_Calc_0019() == 0 || (u32)((u16)player->state_id_610 - 0x13U) < 7U) {
        ActorStateStepFn step_fn = step_table[player->state_id_610].step_fn;

        if (step_fn != NULL) {
            step_fn(actor_raw, actor_raw);
        }
    }

    cur_res_raw = SwarmAnimHandle_QueryResource(anim_handle);
    cur_res = cur_res_raw;
    if (cur_res != NULL) {
        AnimPose_Update_0180(actor_raw, cur_res_raw, &player->saved_pos_6a8, 1);
        if ((cur_res->flags_44 & ACTOR_STATE_RES_FLAG_HAZARD) != 0U &&
            player->pos.y <= ActorFx_Update_0027(player->sector_10, player->pos.x, player->pos.z)) {
            ActorState_Update_0012(
                actor_raw,
                actor_raw,
                ACTOR_STATE_DAMAGE_HAZARD_AMOUNT,
                0,
                ACTOR_STATE_DAMAGE_HAZARD_TYPE
            );
        }
    }

    collision_profile = col_table[player->state_id_610].collision_flags_ptr;
    if (player->state_id_610 == ACTOR_STATE_ID_LADDER) {
        if (player->move_speed_x_680 >= 0.0f) {
            collision_profile = &gActorState_0058;
        } else {
            collision_profile = &gActorState_0057;
        }
    }

    if ((player->flags_150 & ACTOR_STATE_FLAG_150_LOCK_STANCE) == 0U &&
        ActorFx_Update_0057((s32)(uintptr_t)player->sector_10) == NULL &&
        (u32)((u16)player->state_id_610 - 2U) < 2U &&
        (player->input_block_648.input_flags & ACTOR_STATE_INPUT_STANCE_BTN) != 0U) {
        switch (player->stance_mode_6cc) {
        case 0:
            player->stance_mode_6cc = 1;
            break;
        case 1:
            player->stance_mode_6cc = 0;
            break;
        case 2:
            player->stance_mode_6cc = 1;
            break;
        default:
            break;
        }
    }

    switch (player->stance_mode_6cc) {
    case 1:
        stance_delta = ACTOR_STATE_STANCE_HEIGHT_CROUCH_F - player->stance_height_6c8;
        stance_rate = ACTOR_STATE_STANCE_INTERP_RATE_F;
        break;
    case 2:
        stance_delta = ACTOR_STATE_STANCE_HEIGHT_PRONE_F - player->stance_height_6c8;
        stance_rate = ACTOR_STATE_STANCE_INTERP_RATE_F;
        break;
    default:
        stance_delta = -player->stance_height_6c8;
        stance_rate = ACTOR_STATE_STANCE_INTERP_RATE_F;
        break;
    }

    next_stance_height = player->stance_height_6c8 +
                         ((stance_delta * stance_rate) * (gActorFloat_0050 * ACTOR_STATE_STANCE_SPEED_SCALE_F));
    player->stance_height_6c8 = next_stance_height;
    if ((ACTOR_STATE_STANCE_HEIGHT_CROUCH_F - next_stance_height) <= ACTOR_STATE_STANCE_CROUCH_THRESH_F) {
        *collision_profile = (s32)((u32)(*collision_profile) | ACTOR_STATE_COL_FLAG_CROUCH);
    } else {
        *collision_profile = (s32)((u32)(*collision_profile) & ~ACTOR_STATE_COL_FLAG_CROUCH);
    }

    ActorSlot_Update_0081(actor_raw, actor_raw, cur_res_raw);

    if ((f64)player->timer_638 > 0.0) {
        f32 updated = player->timer_638 - frame_timing->delta_time;

        player->timer_638 = updated;
        if ((f64)updated < 0.0) {
            player->timer_638 = 0.0f;
        }
    }

    ActorState_Update_0019(actor_raw);

    hit_result = 0;
    if ((player->flags_624 & ACTOR_STATE_FLAG_624_MOUNTED) == 0U) {
        hit_result = RenderFx_Update_0078(
            actor_raw,
            player->saved_pos_6a8.x,
            player->saved_pos_6a8.y,
            player->saved_pos_6a8.z,
            collision_profile
        );
        Math_Calc_0007(&player->delta_pos_7cc, &player->pos, &prev_pos);
    }

    cur_sector = player->sector_10;
    post_res_raw = SwarmAnimHandle_QueryResource(anim_handle);
    post_res = post_res_raw;

    if (prev_res != post_res) {
        SwarmActor_DispatchEffectSecondary(prev_sector, dispatch_flags | 2U, (u32)(uintptr_t)actor_raw);
        SwarmActor_DispatchEffectSecondary(cur_sector, dispatch_flags | 1U, (u32)(uintptr_t)actor_raw);
    }

    RenderSet_Update_0004(gSceneRegistry, actor_raw, &prev_pos, &player->pos);
    RenderSet_Update_0057(gSceneRegistry);
    RenderSet_Update_0003(gSceneRegistry);

    if (hit_result != 0) {
        hit_actor = hit_slot->actor;
        if (hit_actor != NULL && hit_actor->kind_00 == ACTOR_STATE_HIT_KIND_ACTOR) {
            void *hit_actor_raw = hit_actor;
            const SwarmActorInstance *hit_instance = hit_actor_raw;

            SwarmActor_DispatchEffectPrimary(
                hit_instance,
                primary_effect_flags | 2U,
                (u32)(uintptr_t)actor_raw
            );
        }
        if (gAnimState_0034 != 0) {
            SwarmActor_DispatchEffectSecondary(
                ActorState_AddrToPtr(gAnimState_0034),
                dispatch_flags | 4U,
                (u32)(uintptr_t)actor_raw
            );
        }
        ActorState_Update_0034(actor_raw, actor_raw);
        if (gAnimState_0035 == 2 && (u32)((u16)player->state_id_610 - 4U) < 2U) {
            if (player->vel_18.y > 0.0f) {
                player->vel_18.y = 0.0f;
            }
            player->state_id_610 = 5;
            player->move_speed_z_684 = (f32)((f64)player->move_speed_z_684 * ACTOR_STATE_IMPACT_DAMP_D);
            player->move_speed_x_680 = (f32)((f64)player->move_speed_x_680 * ACTOR_STATE_IMPACT_DAMP_D);
        }
    }

    hit_actor = hit_slot->actor;
    if (hit_actor != NULL && hit_actor->kind_00 == ACTOR_STATE_HIT_KIND_LIGHT) {
        RenderLight_Update_0040(actor_raw, hit_actor);
    }

    if (prev_res != NULL && post_res != NULL) {
        if ((player->flags_624 & ACTOR_STATE_FLAG_624_MOUNTED) != 0U &&
            (prev_res->subflags_54 & ACTOR_STATE_RES_SUBFLAG_MOUNT_EVT) == 0U &&
            (post_res->subflags_54 & ACTOR_STATE_RES_SUBFLAG_MOUNT_EVT) != 0U) {
            RenderSet_Get_0045(gSceneRegistry, (s32)(uintptr_t)player->target_7c4);
        }
        if ((post_res->flags_44 & ACTOR_STATE_RES_FLAG_ZONE) != 0U) {
            s32 zone_id = (s32)post_res->zone_id_4c;

            if (zone_id != player->zone_id_588) {
                player->zone_id_588 = zone_id;
            }
        }
        if ((post_res->flags_44 & ACTOR_STATE_RES_FLAG_CHECKPOINT) != 0U) {
            player->zone_id_588 = (s32)post_res->zone_id_4c;
            player->checkpoint_zone_58c = (s32)post_res->zone_id_4c;
            gActorState_0078 = (s32)post_res->zone_id_4c;
        }
        if (player->health_57c != 0) {
            if ((post_res->flags_44 & ACTOR_STATE_RES_FLAG_TRIGGER) != 0U) {
                s32 trigger_event;

                if ((post_res->flags_44 & ACTOR_STATE_RES_FLAG_EDGE_TRIGGER) != 0U) {
                    trigger_event = ((prev_res->flags_44 & ACTOR_STATE_RES_FLAG_TRIGGER) == 0U) ? 1 : 0;
                } else {
                    trigger_event = 1;
                    if (ActorFx_Update_0027(cur_sector, player->pos.x, player->pos.z) < player->pos.y) {
                        trigger_event = 0;
                    }
                }
                if (trigger_event != 0) {
                    s32 event_mode = ((post_res->subflags_54 & ACTOR_STATE_RES_SUBFLAG_MODE_ONE) != 0U) ? 1 : 2;

                    ActorSlot_Update_0037(gRenderState_0108, (s32)post_res->trigger_id_48, event_mode, 0);
                }
            }
            if (player->pending_trigger_ca0 != -1) {
                ActorSlot_Update_0037(gRenderState_0108, player->pending_trigger_ca0, 1, 0);
                player->pending_trigger_ca0 = -1;
            }
        }
    }

    player->input_block_648.input_flags = 0U;
    player->input_block_648.input_word_2c = 0U;
    player->input_block_648.input_word_30 = 0U;
    player->input_block_648.input_word_34 = 0U;
}

void ActorState_Update_0031(void *actor_raw) {
    ActorStatePlayer *player = actor_raw;
    const SwarmAnimHandle *anim_handle = actor_raw;
    void *timing_raw = kCameraTable_0008;
    ActorStateFrameTiming *frame_timing = timing_raw;
    void *active_flag_raw = kActorTable_0041;
    ActorStateIntSlot *actor_active_flag = active_flag_raw;
    const void *pause_raw = gActorState_0083;
    const ActorStateIntSlot *pause_state = pause_raw;
    const void *text_slot_raw = kActorTable_0049;
    const ActorStateIntSlot *text_slot = text_slot_raw;
    void *overlay_raw = gWorldState_0088;
    ActorStateOverlayContext *overlay_ctx = overlay_raw;
    const void *session_raw = gWorldState_0093;
    const ActorStateSessionFlags *session_flags = session_raw;
    const void *model_table_raw = kActorTable_0009;
    const s32 *model_table = model_table_raw;
    const void *weapon_table_raw = kRenderTable_0017;
    const ActorStateWeaponModelDesc *const *weapon_table = weapon_table_raw;
    u32 dispatch_flags = 0U;
    u32 primary_effect_flags = 0U;
    f32 saved_dt = frame_timing->delta_time;
    s32 use_third_person = (player->mode_568 == ACTOR_STATE_MODE_ACTIVE_B) ? 1 : 0;
    s32 mode;
    s32 hud_flag;
    ActorStateInputBlock saved_input_block;
    void *final_res_raw;
    const ActorStateAnimResource *final_res;
    ActorStatePosHolder *pos_holder;

    if (gActorFreezeFlag != 0U && player->target_type_7c8 == 0) {
        actor_active_flag->value = 0;
    } else {
        actor_active_flag->value = 1;
    }

    if (gActorFreezeFlag != 0U) {
        use_third_person = 1;
    }

    if (CoreCmd_Calc_0019() != 0) {
        if (gActorFreezeFlag == 2U) {
            use_third_person = (player->desc_570->character_32 == 0) ? 1 : 0;
        } else {
            use_third_person = 1;
        }
    }

    if (gActorFreezeFlag != 0U) {
        Boot_Step_0029(ACTOR_STATE_BOOT_STEP_FREEZE);
    }

    mode = player->mode_568;
    player->self_1bc = player;
    player->self_46c = player;
    if (mode != ACTOR_STATE_MODE_ACTIVE_B && mode != ACTOR_STATE_MODE_ACTIVE_A) {
        return;
    }

    ActorState_UpdateMatchEvents(player, actor_raw);

    hud_flag = 0;
    if ((player->flags_150 & ACTOR_STATE_FLAG_150_UNDERWATER) != 0U && gActorFreezeFlag == 0U) {
        hud_flag = (pause_state->value == 0) ? 1 : 0;
    }
    Hud_Update_0135(hud_flag);

    if (SwarmContext_GetActiveMode() == 0U &&
        (player->input_block_648.input_flags & ACTOR_STATE_INPUT_OVERLAY_BTN) != 0U) {
        Camera_Update_0038(
            overlay_ctx,
            overlay_ctx->secondary_40,
            text_slot->value,
            ACTOR_STATE_OVERLAY_LIMIT,
            ACTOR_STATE_OVERLAY_DURATION_F
        );
    }

    player->flags_e0 &= ~ACTOR_STATE_FLAG_E0_CLEAR_PRE;
    WorldEvt_Update_0014(actor_raw, &player->flags_150);
    if (use_third_person != 0) {
        RenderMesh_Update_0023(actor_raw);
    }
    frame_timing->delta_time = saved_dt;
    WorldEvt_Update_0013(actor_raw, &player->flags_150);

    if (player->desc_570->special_flag_40 == 1U) {
        dispatch_flags |= 0x2000U;
        primary_effect_flags |= 0x00400000U;
    }

    CoreCmd_Calc_0019();

    if (player->timer_6b4 > 0.0f) {
        f32 updated = player->timer_6b4 - frame_timing->delta_time;

        if (updated < 0.0f) {
            updated = 0.0f;
        }
        player->timer_6b4 = updated;
    }

    if (player->timer_630 > 0.0f) {
        player->timer_630 = AnimPose_Step_0111(0.0f, player->timer_630 - frame_timing->delta_time);
    }

    if (player->timer_634 > 0.0f) {
        player->timer_634 = AnimPose_Step_0111(0.0f, player->timer_634 - frame_timing->delta_time);
    }

    saved_input_block = player->input_block_648;

    if (frame_timing->delta_time > 0.0f) {
        ActorState_StepPhysics(player, actor_raw, frame_timing, dispatch_flags, primary_effect_flags);
    }

    player->input_block_648 = saved_input_block;
    frame_timing->delta_time = saved_dt;

    final_res_raw = SwarmAnimHandle_QueryResource(anim_handle);
    final_res = final_res_raw;
    if (final_res != NULL && (final_res->flags_44 & ACTOR_STATE_RES_FLAG_HAZARD) != 0U) {
        f32 x_sq = player->pos.x * player->pos.x;
        f32 z_sq = player->pos.z * player->pos.z;
        f32 y_sq = player->pos.y * player->pos.y;

        if ((x_sq + y_sq + z_sq) > ACTOR_STATE_WORLD_RADIUS_SQ_F) {
            f32 rem_sq = (ACTOR_STATE_WORLD_RADIUS_SQ_F - x_sq) - z_sq;
            f32 clamped_y;

            if (rem_sq < 0.0f) {
                rem_sq = 0.0f;
            }
            clamped_y = sqrtf(rem_sq);
            if (player->pos.y < 0.0f) {
                clamped_y = -clamped_y;
            }
            player->pos.y = clamped_y;
            if ((final_res->flags_44 & ACTOR_STATE_RES_FLAG_HAZARD) != 0U) {
                player->pos.y = (f32)((f64)AnimPose_Update_0167(actor_raw, NULL) - 1.0);
            }
        }
    }

    if (use_third_person != 0) {
        s32 model_id;
        s32 anim_a;
        s32 anim_b;
        s32 min_anim;
        s32 max_anim;

        if (gActorFreezeFlag != 1U) {
            if (player->desc_570->character_32 == 0) {
                model_id = (SwarmContext_GetActiveMode() != 0U)
                    ? ACTOR_STATE_MODEL_ALT_A
                    : ACTOR_STATE_MODEL_SP_A;
            } else {
                model_id = (SwarmContext_GetActiveMode() != 0U)
                    ? ACTOR_STATE_MODEL_ALT_B
                    : ACTOR_STATE_MODEL_SP_B;
            }
        } else if (gActorState_0089 != 0 && player->desc_570->special_flag_40 != 0U) {
            model_id = model_table[0];
        } else {
            model_id = model_table[player->desc_14->model_index_0c];
        }

        RenderSet_Update_0011(gSceneRegistry, actor_raw, (u16)model_id);

        if (player->prev_anim_id_800 != player->anim_id_7fc) {
            if (RenderMesh_Update_0046(actor_raw, player->anim_id_7fc, 0) == 0) {
                if (CoreCmd_Calc_0019() != 0) {
                    RenderMesh_Update_0046(actor_raw, ACTOR_STATE_FALLBACK_ANIM_ID, 0);
                }
            }
        }

        anim_a = (s32)RenderMesh_Update_0021(actor_raw, player->anim_id_7fc, -1);
        anim_b = (s32)RenderMesh_Update_0021(actor_raw, player->anim_id_7fc, anim_a);
        min_anim = (anim_a < anim_b) ? anim_a : anim_b;
        max_anim = (anim_b < anim_a) ? anim_a : anim_b;

        if (player->anim_done_ee != 0) {
            if ((s32)player->cur_anim_e8 != min_anim) {
                RenderMesh_Update_0047(actor_raw, min_anim, 0);
                player->anim_done_ee = 0;
            } else if ((f64)Math_Update_0058(ACTOR_STATE_RAND_SCALE_F) < ACTOR_STATE_ALT_ANIM_CHANCE_D) {
                RenderMesh_Update_0047(actor_raw, max_anim, 0);
                player->anim_done_ee = 0;
            }
        }
    } else {
        RenderMesh_Update_0024(actor_raw);
    }

    player->secondary_pose_2b0.pos = player->pos;
    player->secondary_pose_2b0.yaw_5c = player->yaw_5c;
    player->secondary_pose_2b0.sector_10 = player->sector_10;
    player->secondary_pose_2b0.quat_4c = player->quat_4c;
    player->prev_frame_pos_720 = player->pos;

    if ((session_flags->flags_00 & ACTOR_STATE_SESSION_UNLOCK_ALL) != 0U) {
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < ACTOR_STATE_UNLOCK_SLOT_COUNT; slot_idx++) {
            player->unlocked_items_5ae[slot_idx] = 1U;
        }
        player->unlock_all_79c = 1;
    }

    ActorState_Update_0030(actor_raw);
    ActorState_Update_0023(&player->wheel_state_8c8, actor_raw, (s32)(uintptr_t)&player->weapon_state_400);

    if (player->flash_timer_c90 > 0.0f) {
        f32 remaining = player->flash_timer_c90 - frame_timing->delta_time;

        player->flash_timer_c90 = remaining;
        if (remaining > 0.0f) {
            player->flags_e0 |= ACTOR_STATE_FLAG_E0_FLASH;
        } else {
            player->flags_e0 &= ~ACTOR_STATE_FLAG_E0_FLASH;
        }
    }

    pos_holder = player->input_block_648.pos_holder_10;
    pos_holder->pos = player->pos;

    RenderSet_Update_0011(
        gSceneRegistry,
        &player->secondary_pose_2b0,
        weapon_table[player->weapon_index_5c0]->model_id_04
    );

    if ((player->flags_e0 & ACTOR_STATE_FLAG_E0_HOLD_ANIM) == 0U) {
        player->prev_anim_id_800 = player->anim_id_7fc;
    }
}

s32 SwarmActor_SetState(SwarmActorInstance *actor, s32 transition_param, s32 new_state) {
    s16 prev_state;
    void *prev_update;
    SwarmStateEnterFn enter_fn;
    s16 current_state;

    if (gActorFreezeFlag == 1 && ActorSlot_Get_0091(actor) != 0) {
        if (new_state != 0x12 && new_state != 0x10 && new_state != 0x1A && new_state != 0x11) {
            return 0;
        }
    }

    prev_state = actor->state_id;
    prev_update = actor->update_fn;
    actor->status_flags &= ~0x00800000U;
    actor->state_id = (s16)new_state;
    actor->prev_state_id = prev_state;
    actor->prev_update_fn = prev_update;

    enter_fn = gActorStateTable[new_state].on_enter;
    if (enter_fn != NULL) {
        enter_fn(actor, transition_param);
    }

    current_state = actor->state_id;
    actor->update_fn = gActorStateTable[current_state].on_update;
    if (gActorStateTable[current_state].alt_fn != NULL) {
        actor->alt_update_fn = gActorStateTable[current_state].alt_fn;
    }

    if (actor->state_id != new_state) {
        return 0;
    }

    actor->state_timer = 0;
    return 1;
}

s32 ActorState_Update_0032(void *actor_raw, void *pose_raw) {
    ActorStatePlayer *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;
    const ActorStatePoseView *pose = pose_raw;
    s16 state;

    if ((pose->flags_150 & ACTOR_STATE_FLAG_150_UNDERWATER) != 0U) {
        state = actor->state_id_610;
        if (ActorState_IsWaterState(state) == 0) {
            if (ActorState_IsLockedState(state) != 0) {
                actor->flags_150 |= ACTOR_STATE_FLAG_150_UNDERWATER;
                return 0;
            }
            SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_STATE_ID_SWIM_SUBMERGE);
            return 1;
        }
    }

    state = actor->state_id_610;
    if (ActorState_IsLockedState(state) != 0) {
        return 0;
    }

    if ((pose->flags_150 & ACTOR_STATE_FLAG_150_WATER_MASK) == ACTOR_STATE_FLAG_150_AIRBORNE) {
        f32 vel_y = pose->vel_18.y;

        if (vel_y <= 0.0f && vel_y > ACTOR_STATE_WATER_FALL_LIMIT_F) {
            state = actor->state_id_610;
            if (ActorState_IsWaterState(state) == 0) {
                SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_STATE_ID_WATER_SURFACE);
                return 1;
            }
        }
    }

    return 0;
}
