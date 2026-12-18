/* Actor movement, alert hearing, attack selection, patrol event dispatch, and chase steering updates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/alert_hearing_chase_steer.h"

#define PLAYER_MOVE_ACTOR_FLAG_ACTIVE         0x00002000U
#define PLAYER_MOVE_ACTOR_FLAG_VISIBLE        0x00000100U
#define PLAYER_MOVE_ACTOR_FLAG_GROUNDED       0x00000400U
#define PLAYER_MOVE_ACTOR_FLAG_DONE           0x00020000U
#define PLAYER_MOVE_ACTOR_FLAG_STATE_06       0x00800000U
#define PLAYER_MOVE_ACTOR_FLAG_CHASE_ACTIVE   0x20000000U

#define PLAYER_MOVE_DESC_FLAG_SKIP_WORLD_EVT  0x00000100U

#define PLAYER_MOVE_STATE_FLAG_SUBMODE_2      0x00000080U
#define PLAYER_MOVE_STATE_FLAG_ACTIVE_TAG     0x04000000U
#define PLAYER_MOVE_STATE_FLAG_ENGAGED_20     0x20000000U
#define PLAYER_MOVE_STATE_FLAG_ENGAGED_40     0x40000000U

#define PLAYER_MOVE_FLAGS3C_LOCK_TARGET       0x00000400U
#define PLAYER_MOVE_FLAGS3C_RESET_CHASE       0x00080000U
#define PLAYER_MOVE_FLAGS3C_CHASE_TIMEOUT     0x00100000U

#define PLAYER_MOVE_MODE_MASK_0               0x001FU
#define PLAYER_MOVE_MODE_MASK_1               0x03E0U
#define PLAYER_MOVE_MODE_MASK_2               0x7C00U

#define PLAYER_MOVE_TARGET_KIND_PLAYER        1U
#define PLAYER_MOVE_TARGET_INACTIVE_STATE     0x3D
#define PLAYER_MOVE_SOUND_COOLDOWN_MAX        100
#define PLAYER_MOVE_MODE_KIND_ANCHOR          4

#define PLAYER_MOVE_HEAR_MAX_DIST             4096.0f
#define PLAYER_MOVE_HEAR_DIST_SCALE           0.03662109375f
#define PLAYER_MOVE_RANGE_BAND_HALF           20.479999542236328f
#define PLAYER_MOVE_ATTACK_WEIGHT             100

#define PLAYER_MOVE_CHASE_TIMEOUT_SEC         75.0f
#define PLAYER_MOVE_VERT_SPEED_SWIM           81.91999816894531f
#define PLAYER_MOVE_VERT_SPEED_FLY            163.83999633789062f
#define PLAYER_MOVE_VERT_ACCEL_SCALE          16.0f
#define PLAYER_MOVE_PITCH_FROM_VEL_SCALE      0.03054326493293047
#define PLAYER_MOVE_PITCH_MAX_RAD             0.4363323450088501f
#define PLAYER_MOVE_PITCH_STEP_RAD            0.06981317698955536f

#define PLAYER_MOVE_TURN_JITTER_RAD           0.12217305600643158f
#define PLAYER_MOVE_CLOSE_TURN_DIST           204.79998779296875f
#define PLAYER_MOVE_CLOSE_TURN_MULT           3.0f
#define PLAYER_MOVE_WALK_TURN_SCALE           0.5
#define PLAYER_MOVE_ALIGN_THRESHOLD_RAD       0.2617994248867035f
#define PLAYER_MOVE_SHARP_TURN_RAD            2.3561947345733643f

#define PLAYER_MOVE_RADIUS_SCALE              0.3333333432674408f
#define PLAYER_MOVE_ARRIVAL_MODE_4_WALK       81.91999816894531f
#define PLAYER_MOVE_ARRIVAL_MODE_4_RUN        163.83999633789062f
#define PLAYER_MOVE_ARRIVAL_MODE_5_9          10.239999771118164f
#define PLAYER_MOVE_ARRIVAL_MODE_7            30.719999313354492f
#define PLAYER_MOVE_ARRIVAL_MODE_8            81.91999816894531f
#define PLAYER_MOVE_ARRIVAL_DEFAULT           102.39999389648438f
#define PLAYER_MOVE_STEP_DELTA_SCALE          0.5

#define PLAYER_MOVE_CHANCE_NORM               0.00392156862745098
#define PLAYER_MOVE_CHANCE_SCALE              400.0f
#define PLAYER_MOVE_CHANCE_BASE               100.0f
#define PLAYER_MOVE_CHANCE_MOD                10000
#define PLAYER_MOVE_LOOP_SCALE                5.0f
#define PLAYER_MOVE_LOOP_BASE                 1.0f
#define PLAYER_MOVE_PATROL_ROLL_MOD           1000
#define PLAYER_MOVE_PATROL_ROLL_HALF          501

#define PLAYER_MOVE_TAG_RANGE_START           0x1194U
#define PLAYER_MOVE_TAG_RANGE_LEN             0x37U

#define PLAYER_MOVE_EVT_WALK                  3U
#define PLAYER_MOVE_EVT_CHASE                 4U
#define PLAYER_MOVE_EVT_TURN_BACK             5U
#define PLAYER_MOVE_EVT_SPRINT                6U
#define PLAYER_MOVE_EVT_TURN_LEFT             8U
#define PLAYER_MOVE_EVT_TURN_RIGHT            9U
#define PLAYER_MOVE_EVT_IDLE                  0x0AU
#define PLAYER_MOVE_EVT_PATROL_STOP           0x0BU
#define PLAYER_MOVE_EVT_ARRIVED_0D            0x0DU
#define PLAYER_MOVE_EVT_ATTACK_0E             0x0E
#define PLAYER_MOVE_EVT_ATTACK_0F             0x0F
#define PLAYER_MOVE_EVT_ATTACK_10             0x10
#define PLAYER_MOVE_EVT_ATTACK_11             0x11
#define PLAYER_MOVE_EVT_ATTACK_12             0x12
#define PLAYER_MOVE_EVT_OVERRIDE_13           0x13U
#define PLAYER_MOVE_EVT_ENTER_SUB2_FROM_0     0x28U
#define PLAYER_MOVE_EVT_ENTER_SUB2_FROM_1     0x2AU
#define PLAYER_MOVE_EVT_EXIT_SUB2             0x2BU
#define PLAYER_MOVE_EVT_EXIT_SUB2_ALT         0x2CU

static u16 PlayerMove_SubModeBitMask(s8 sub_mode) {
    switch (sub_mode) {
    case 0:
        return PLAYER_MOVE_MODE_MASK_0;
    case 1:
        return PLAYER_MOVE_MODE_MASK_1;
    case 2:
        return PLAYER_MOVE_MODE_MASK_2;
    default:
        return 0U;
    }
}

static s32 PlayerMove_HasModeMask(u16 mask, s8 sub_mode) {
    return (mask & PlayerMove_SubModeBitMask(sub_mode)) != 0U;
}

static f32 PlayerMove_ComputeTurnRate(void *actor_raw, const PlayerMoveActor *actor) {
    f32 turn_rate = actor->desc->turn_rate_6c;

    if (AnimPose_Get_0130(actor_raw) != NULL) {
        turn_rate += Math_Update_0064(0.0f, PLAYER_MOVE_TURN_JITTER_RAD);
    }
    return turn_rate;
}

static void PlayerMove_TryRandomTurn(void *actor_raw, void *state_raw, const PlayerMoveActor *actor, const PlayerMoveState *state) {
    if (PlayerMove_HasModeMask(actor->desc->mode_mask_8c, state->sub_mode_143)) {
        s32 trigger_chance = (s32)(((f32)((f64)state->chance_weight_d0 * PLAYER_MOVE_CHANCE_NORM) *
                                    PLAYER_MOVE_CHANCE_SCALE) +
                                   PLAYER_MOVE_CHANCE_BASE);

        if ((Math_Update_0056() % PLAYER_MOVE_CHANCE_MOD) < trigger_chance) {
            s32 turn_dir = WorldEvt_Update_0024(
                actor_raw,
                state_raw,
                state->target_entity_84,
                PLAYER_MOVE_ALIGN_THRESHOLD_RAD
            );

            if (turn_dir == -1) {
                WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_TURN_LEFT);
            } else if (turn_dir == 1) {
                WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_TURN_RIGHT);
            }
        }
    }
}

void PlayerMove_Update_0203(void *actor_raw, void *state_raw) {
    PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *state = state_raw;
    void *timing_raw = kCameraTable_0008;
    PlayerMoveFrameTiming *timing = timing_raw;
    void *mode_table_raw = kPlayerTable_0085;
    PlayerMoveModeHandler *const *mode_table = mode_table_raw;
    const PlayerMoveDesc *desc;
    const PlayerMoveActor *target;
    const PlayerMoveModeHandler *mode_handler;
    const PlayerMoveStateDesc *active_state;
    s8 sub_mode;
    s8 mode_kind;
    s8 cur_sub_mode;

    if ((actor->status_flags & PLAYER_MOVE_ACTOR_FLAG_ACTIVE) == 0U) {
        actor->status_flags &= ~PLAYER_MOVE_ACTOR_FLAG_VISIBLE;
        return;
    }

    target = state->target_entity_84;
    if ((target != NULL) &&
        (target->desc->kind_id == PLAYER_MOVE_TARGET_KIND_PLAYER) &&
        ((target->pose_state_184 == PLAYER_MOVE_TARGET_INACTIVE_STATE) ||
         ((target->status_flags & PLAYER_MOVE_ACTOR_FLAG_VISIBLE) == 0U))) {
        state->slot_f8 = 0;
        state->state_flags &= ~(PLAYER_MOVE_STATE_FLAG_ENGAGED_20 | PLAYER_MOVE_STATE_FLAG_ENGAGED_40);
    }

    if (state->sound_cooldown_d3 < PLAYER_MOVE_SOUND_COOLDOWN_MAX) {
        state->sound_cooldown_d3 = (s8)((u8)state->sound_cooldown_d3 + 1U);
    }

    desc = actor->desc;
    timing->frame_step *= gRenderFloat_0019;
    ActorSlot_Calc_0031(gRenderState_0108, actor->pos.x, actor->pos.y, actor->pos.z);

    if ((desc->flags_14 & PLAYER_MOVE_DESC_FLAG_SKIP_WORLD_EVT) == 0U) {
        WorldEvt_Update_0038((s32)(uintptr_t)actor_raw, state_raw);
    }

    sub_mode = state->sub_mode_143;
    mode_kind = state->submode_avail_140[sub_mode];
    mode_handler = mode_table[mode_kind];
    if (mode_handler != NULL) {
        void *dispatch_table = NULL;

        switch (sub_mode) {
        case 0:
            dispatch_table = mode_handler->table_submode_0;
            break;
        case 1:
            dispatch_table = mode_handler->table_submode_1;
            break;
        case 2:
            dispatch_table = mode_handler->table_submode_2;
            break;
        default:
            break;
        }

        if (state->table_2c != dispatch_table) {
            state->table_2c = dispatch_table;
            if (mode_handler->on_enter != NULL) {
                mode_handler->on_enter(actor_raw, state_raw);
            }
        }

        if (mode_handler->on_update != NULL) {
            mode_handler->on_update(actor_raw, state_raw);
        }
    }

    if (((u8)state->state_34 != 0x11U) && ((u8)state->state_34 != 0x12U)) {
        f32 next_cooldown = state->attack_cooldown_130 - timing->frame_step;

        if (next_cooldown < 0.0f) {
            next_cooldown = 0.0f;
        }
        state->attack_cooldown_130 = next_cooldown;
    }

    if (AnimPose_Get_0135(actor_raw) != NULL) {
        PlayerWep_Update_0024(actor_raw, state_raw);
    }
    if (AnimPose_Get_0136(actor_raw) != NULL) {
        PlayerWep_Update_0025(actor_raw, state_raw);
    }
    if (AnimPose_Get_0129(actor_raw) != NULL) {
        PlayerWep_Update_0023(actor_raw, state_raw);
    }

    cur_sub_mode = state->sub_mode_143;
    if (state->health_04 != 0) {
        if ((cur_sub_mode != 2) && ((state->state_flags & PLAYER_MOVE_STATE_FLAG_SUBMODE_2) != 0U)) {
            s8 cur_state = state->state_34;

            if ((cur_state != (s8)PLAYER_MOVE_EVT_ENTER_SUB2_FROM_0) &&
                (cur_state != (s8)PLAYER_MOVE_EVT_ENTER_SUB2_FROM_1) &&
                (state->submode_avail_140[2] != 0)) {
                if (cur_sub_mode == 0) {
                    WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_ENTER_SUB2_FROM_0);
                } else if (cur_sub_mode == 1) {
                    WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_ENTER_SUB2_FROM_1);
                }
            }
        }

        if ((state->health_04 != 0) &&
            (cur_sub_mode == 2) &&
            ((state->state_flags & PLAYER_MOVE_STATE_FLAG_SUBMODE_2) == 0U)) {
            s8 cur_state = state->state_34;

            if ((cur_state != (s8)PLAYER_MOVE_EVT_EXIT_SUB2) &&
                (cur_state != (s8)PLAYER_MOVE_EVT_EXIT_SUB2_ALT) &&
                (state->submode_avail_140[0] != 0)) {
                WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_EXIT_SUB2);
            }
        }
    }

    active_state = state->active_state_30;
    if ((active_state != NULL) && (active_state->on_update != NULL)) {
        active_state->on_update(actor_raw, state_raw);
    }

    if ((state->health_04 != 0) && (mode_kind == PLAYER_MOVE_MODE_KIND_ANCHOR)) {
        state->move_target_x_54 = state->saved_pos_x_a4;
        state->move_target_z_5c = state->saved_pos_z_ac;
        actor->status_flags &= ~PLAYER_MOVE_ACTOR_FLAG_DONE;
    }

    PlayerMove_Update_0197(actor_raw, state_raw, 0.0f);

    if (state->state_34 == (s8)PLAYER_MOVE_EVT_SPRINT) {
        actor->status_flags |= PLAYER_MOVE_ACTOR_FLAG_STATE_06;
    } else {
        actor->status_flags &= ~PLAYER_MOVE_ACTOR_FLAG_STATE_06;
    }
}

void PlayerMove_Update_0204(s32 actor_addr, void *state_raw, void *source_raw) {
    PlayerMoveActor *actor = (PlayerMoveActor *)(uintptr_t)(u32)actor_addr;
    PlayerMoveState *state = state_raw;
    PlayerMoveSourceEntity *source = source_raw;
    Vec3f *source_pos;
    s8 mode_kind;
    f32 dist;

    if (state->health_04 == 0) {
        return;
    }

    if (source->owner_114 != NULL) {
        source_pos = &source->owner_114->pos;
    } else {
        source_pos = &source->pos;
    }

    if (AnimPose_Get_0131(actor) != NULL) {
        return;
    }

    mode_kind = state->submode_avail_140[state->sub_mode_143];
    if ((mode_kind != 0) && (mode_kind != 1) && (mode_kind != PLAYER_MOVE_MODE_KIND_ANCHOR)) {
        return;
    }

    dist = Math_Update_0018(&actor->pos, source_pos);
    if (dist < PLAYER_MOVE_HEAR_MAX_DIST) {
        f32 alert_level = (PLAYER_MOVE_HEAR_MAX_DIST - dist) * PLAYER_MOVE_HEAR_DIST_SCALE;
        f32 cur_alert = state->alert_timer_44;

        if (cur_alert < alert_level) {
            void *alert_origin_raw = kPlayerTable_0083;
            Vec3f *alert_origin = alert_origin_raw;
            f32 next_alert = cur_alert + alert_level;

            if (alert_level < next_alert) {
                next_alert = alert_level;
            }
            state->alert_timer_44 = next_alert;
            *alert_origin = *source_pos;
        }
    }
}

s16 PlayerMove_Update_0205(void *actor_raw, void *state_raw, void *sense_raw) {
    const PlayerMoveActor *actor = actor_raw;
    const PlayerMoveState *state = state_raw;
    const PlayerMoveSensePair *sense = sense_raw;
    const PlayerMoveDesc *desc = actor->desc;
    PlayerMoveWeightedPool pool;
    s32 allow_0e = 0;
    s32 allow_0f = 0;
    s32 allow_10 = 0;
    s32 allow_12 = 0;
    s32 allow_11 = 0;

    if (sense->secondary.mode == 5) {
        return 0;
    }

    if ((u32)sense->primary.mode < 2U) {
        u16 mode_bits = PlayerMove_SubModeBitMask(state->sub_mode_143);

        allow_0e = (desc->attack_mask_8e & mode_bits) != 0U;
        allow_0f = (desc->attack_mask_90 & mode_bits) != 0U;
        allow_10 = (desc->attack_mask_92 & mode_bits) != 0U;
        allow_12 = (desc->attack_mask_94 & mode_bits) != 0U;
        allow_11 = (desc->attack_mask_96 & mode_bits) != 0U;
    }

    ActorFx_Stub_0074(&pool);

    if (sense->secondary.mode != 7) {
        if (allow_0e &&
            (sense->secondary.entity != NULL) &&
            (sense->secondary.distance <= desc->attack_range_58)) {
            ActorFx_Get_0075(&pool, PLAYER_MOVE_EVT_ATTACK_0E, PLAYER_MOVE_ATTACK_WEIGHT);
        }

        if (allow_0f && (sense->secondary.entity != NULL)) {
            f32 range_center = desc->attack_range_5c;
            f32 sec_dist = sense->secondary.distance;

            if (((range_center - PLAYER_MOVE_RANGE_BAND_HALF) <= sec_dist) &&
                (sec_dist <= (range_center + PLAYER_MOVE_RANGE_BAND_HALF))) {
                ActorFx_Get_0075(&pool, PLAYER_MOVE_EVT_ATTACK_0F, PLAYER_MOVE_ATTACK_WEIGHT);
            }
        }

        if (allow_10 && (sense->secondary.entity != NULL)) {
            f32 range_center = desc->attack_range_60;
            f32 sec_dist = sense->secondary.distance;

            if (((range_center - PLAYER_MOVE_RANGE_BAND_HALF) <= sec_dist) &&
                (sec_dist <= (range_center + PLAYER_MOVE_RANGE_BAND_HALF))) {
                ActorFx_Get_0075(&pool, PLAYER_MOVE_EVT_ATTACK_10, PLAYER_MOVE_ATTACK_WEIGHT);
            }
        }
    }

    if (allow_12 &&
        (state->attack_cooldown_130 <= 0.0f) &&
        (sense->primary.distance <= desc->attack_range_64)) {
        ActorFx_Get_0075(&pool, PLAYER_MOVE_EVT_ATTACK_12, PLAYER_MOVE_ATTACK_WEIGHT);
    }

    if (allow_11 &&
        (state->attack_cooldown_130 <= 0.0f) &&
        (sense->primary.distance <= desc->attack_range_68)) {
        ActorFx_Get_0075(&pool, PLAYER_MOVE_EVT_ATTACK_11, PLAYER_MOVE_ATTACK_WEIGHT);
    }

    if (pool.count == 0) {
        return 0;
    }

    return ActorFx_Update_0076(&pool);
}

s32 PlayerMove_Dispatch_0206(void *actor_raw, void *state_raw) {
    PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *state = state_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerMoveFrameTiming *timing = timing_raw;
    PlayerMoveSensePair sense_info;
    PlayerMoveTargetDelta target_delta;
    s32 allow_sharp_turn = 0;
    u8 patrol_move_evt;
    s8 sub_mode;
    f32 arrival_dist;
    s8 cur_state;

    actor->status_flags |= PLAYER_MOVE_ACTOR_FLAG_DONE | PLAYER_MOVE_ACTOR_FLAG_CHASE_ACTIVE;

    state->chase_timer_68 += timing->frame_step;
    if (state->chase_timer_68 > PLAYER_MOVE_CHASE_TIMEOUT_SEC) {
        state->flags_3c |= PLAYER_MOVE_FLAGS3C_CHASE_TIMEOUT;
    }

    if ((state->flags_3c & PLAYER_MOVE_FLAGS3C_RESET_CHASE) != 0U) {
        state->chase_timer_68 = 0.0f;
        state->flags_3c &= ~PLAYER_MOVE_FLAGS3C_CHASE_TIMEOUT;
    }

    WorldEvt_Update_0036(actor_raw, state_raw, &sense_info, 1, 1);

    if (((state->state_flags & PLAYER_MOVE_STATE_FLAG_ENGAGED_40) != 0U) &&
        (state->timer_40 > PLAYER_MOVE_CHASE_TIMEOUT_SEC) &&
        (state->target_entity_84 != NULL) &&
        (state->target_entity_84->desc->kind_id == PLAYER_MOVE_TARGET_KIND_PLAYER)) {
        state->state_flags &= ~(PLAYER_MOVE_STATE_FLAG_ENGAGED_40 | PLAYER_MOVE_STATE_FLAG_ENGAGED_20);
    }

    switch (state->alert_state_37) {
    case 1:
        patrol_move_evt = PLAYER_MOVE_EVT_CHASE;
        break;
    case 2:
        patrol_move_evt = PLAYER_MOVE_EVT_SPRINT;
        break;
    default:
        patrol_move_evt = PLAYER_MOVE_EVT_WALK;
        break;
    }

    WorldEvt_Update_0029(actor_raw, state_raw, &target_delta);

    sub_mode = state->sub_mode_143;
    if ((sub_mode == 1) || (sub_mode == 2)) {
        f32 max_vert_speed = (sub_mode == 1) ? PLAYER_MOVE_VERT_SPEED_FLY : PLAYER_MOVE_VERT_SPEED_SWIM;
        f32 vert_vel;

        if (sense_info.secondary.mode == 4) {
            WorldEvt_Update_0016(actor_raw, state_raw, patrol_move_evt);
        } else {
            WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_CHASE);
        }

        vert_vel = Math_Calc_0060(
            actor->vel_y_1c,
            sense_info.secondary.delta_18.y,
            target_delta.dist_18 * PLAYER_MOVE_VERT_ACCEL_SCALE
        );
        if (vert_vel > max_vert_speed) {
            vert_vel = max_vert_speed;
        } else if (vert_vel < -max_vert_speed) {
            vert_vel = -max_vert_speed;
        }
        actor->vel_y_1c = vert_vel;

        if (sub_mode == 2) {
            f32 target_pitch = (f32)((f64)(-actor->vel_y_1c) * PLAYER_MOVE_PITCH_FROM_VEL_SCALE);

            if (target_pitch > PLAYER_MOVE_PITCH_MAX_RAD) {
                target_pitch = PLAYER_MOVE_PITCH_MAX_RAD;
            } else if (target_pitch < -PLAYER_MOVE_PITCH_MAX_RAD) {
                target_pitch = -PLAYER_MOVE_PITCH_MAX_RAD;
            }
            state->pitch_11c = Math_Calc_0062(state->pitch_11c, target_pitch, PLAYER_MOVE_PITCH_STEP_RAD);
        }
    }

    if ((state->flags_3c & PLAYER_MOVE_FLAGS3C_LOCK_TARGET) == 0U) {
        f32 turn_rate = PlayerMove_ComputeTurnRate(actor_raw, actor);

        if ((sense_info.secondary.distance < PLAYER_MOVE_CLOSE_TURN_DIST) ||
            ((state->flags_3c & PLAYER_MOVE_FLAGS3C_RESET_CHASE) != 0U)) {
            turn_rate *= PLAYER_MOVE_CLOSE_TURN_MULT;
        }
        if (state->state_34 == (s8)PLAYER_MOVE_EVT_WALK) {
            turn_rate = (f32)((f64)turn_rate * PLAYER_MOVE_WALK_TURN_SCALE);
        }
        WorldEvt_Update_0031(actor_raw, state_raw, turn_rate, sense_info.secondary.angle);
    } else if (state->target_entity_84 != NULL) {
        f32 turn_rate = PlayerMove_ComputeTurnRate(actor_raw, actor);

        WorldEvt_Update_0031(actor_raw, state_raw, turn_rate, sense_info.primary.angle);
    }

    if (sense_info.primary.entity != NULL) {
        f32 primary_angle = sense_info.primary.angle;
        f32 abs_angle = (primary_angle < 0.0f) ? -primary_angle : primary_angle;

        if (abs_angle <= PLAYER_MOVE_ALIGN_THRESHOLD_RAD) {
            s16 attack_evt = PlayerMove_Update_0205(actor_raw, state_raw, &sense_info);

            if (attack_evt != 0) {
                state->blend_flag_35 = -1;
                WorldEvt_Update_0016(actor_raw, state_raw, (u8)attack_evt);
                return 0;
            }
        }
    }

    arrival_dist = actor->desc->arrival_radius_28 * PLAYER_MOVE_RADIUS_SCALE;
    switch (sense_info.secondary.mode) {
    case 4:
        if (patrol_move_evt == PLAYER_MOVE_EVT_WALK) {
            arrival_dist += PLAYER_MOVE_ARRIVAL_MODE_4_WALK;
        } else {
            arrival_dist += PLAYER_MOVE_ARRIVAL_MODE_4_RUN;
        }
        break;
    case 5:
    case 9:
        arrival_dist += PLAYER_MOVE_ARRIVAL_MODE_5_9;
        break;
    case 7:
        arrival_dist += PLAYER_MOVE_ARRIVAL_MODE_7;
        break;
    case 8:
        arrival_dist += PLAYER_MOVE_ARRIVAL_MODE_8;
        break;
    default:
        arrival_dist += PLAYER_MOVE_ARRIVAL_DEFAULT;
        break;
    }

    if ((state->flags_3c & PLAYER_MOVE_FLAGS3C_LOCK_TARGET) != 0U) {
        arrival_dist += arrival_dist;
    }

    cur_state = state->state_34;
    if ((cur_state != (s8)PLAYER_MOVE_EVT_TURN_BACK) || (state->anim_done_flag != 0)) {
        if ((sense_info.secondary.distance <= arrival_dist) &&
            (cur_state != (s8)PLAYER_MOVE_EVT_SPRINT)) {
            switch (sense_info.secondary.mode) {
            case 4: {
                const PlayerMovePatrolNode *patrol_node = SwarmCommand_Dispatch(&state->patrol_cmd_98);

                if ((patrol_node->flags_14 & 0x0001U) != 0U) {
                    WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_PATROL_STOP);
                } else {
                    CoreCmd_Update_0042(&state->patrol_cmd_98);
                }
                break;
            }
            case 7:
                WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_ARRIVED_0D);
                if ((actor->status_flags & PLAYER_MOVE_ACTOR_FLAG_GROUNDED) != 0U) {
                    state->move_target_x_54 = (f32)((f64)state->move_target_x_54 +
                                                    ((f64)sense_info.secondary.delta_18.x * PLAYER_MOVE_STEP_DELTA_SCALE));
                    state->move_target_z_5c = (f32)((f64)state->move_target_z_5c +
                                                    ((f64)sense_info.secondary.delta_18.z * PLAYER_MOVE_STEP_DELTA_SCALE));
                }
                break;
            case 8:
                WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_IDLE);
                break;
            case 10:
                state->slot_f8 = 0;
                WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_IDLE);
                break;
            default:
                if (actor->group_id_1d4 != 0) {
                    WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_CHASE);
                } else {
                    WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_IDLE);
                }
                break;
            }
        } else if (sense_info.secondary.mode == 4) {
            WorldEvt_Update_0016(actor_raw, state_raw, patrol_move_evt);
        } else if (allow_sharp_turn != 0) {
            f32 sec_angle = sense_info.secondary.angle;
            f32 abs_sec_angle = (sec_angle < 0.0f) ? -sec_angle : sec_angle;

            if (abs_sec_angle > PLAYER_MOVE_SHARP_TURN_RAD) {
                WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_TURN_BACK);
            } else {
                WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_CHASE);
            }
        } else {
            WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_CHASE);
        }
    }

    PlayerMove_TryRandomTurn(actor_raw, state_raw, actor, state);
    PlayerMove_Update_0201(actor_raw, state_raw, &sense_info);
    return 0;
}

s32 PlayerMove_Update_0207(s32 actor_addr, void *state_raw) {
    PlayerMoveActor *actor = (PlayerMoveActor *)(uintptr_t)(u32)actor_addr;
    PlayerMoveState *state = state_raw;
    const PlayerMovePatrolNode *patrol_node = SwarmCommand_Dispatch(&state->patrol_cmd_98);
    s8 sub_mode = state->sub_mode_143;
    s32 primary_evt = -1;
    s32 secondary_evt = -1;

    if (patrol_node->primary_event_mask_16 != 0U) {
        void *event_table = NULL;

        switch (sub_mode) {
        case 0:
            event_table = kPlayerTable_0006;
            break;
        case 1:
            event_table = kPlayerTable_0007;
            break;
        case 2:
            event_table = kPlayerTable_0008;
            break;
        default:
            break;
        }
        if (event_table != NULL) {
            primary_evt = WorldEvt_Update_0030(actor, state_raw, event_table, (s32)patrol_node->primary_event_mask_16);
        }
    }

    if (patrol_node->secondary_event_mask_18 != 0U) {
        void *event_table = NULL;

        switch (sub_mode) {
        case 0:
            event_table = kPlayerTable_0009;
            break;
        case 1:
            event_table = kPlayerTable_0010;
            break;
        case 2:
            event_table = kPlayerTable_0011;
            break;
        default:
            break;
        }
        if (event_table != NULL) {
            secondary_evt = WorldEvt_Update_0030(actor, state_raw, event_table, (s32)patrol_node->secondary_event_mask_18);
        }
    }

    if ((primary_evt != -1) && (secondary_evt != -1)) {
        if ((Math_Update_0056() % PLAYER_MOVE_PATROL_ROLL_MOD) < PLAYER_MOVE_PATROL_ROLL_HALF) {
            return secondary_evt;
        }
        return primary_evt;
    }

    if (primary_evt != -1) {
        return primary_evt;
    }
    if (secondary_evt != -1) {
        return secondary_evt;
    }
    return 0;
}

void PlayerMove_Update_0208(void *actor_raw, void *state_raw) {
    PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *state = state_raw;
    PlayerMoveSensePair sense_info;
    f32 turn_rate;
    s32 handled_override = 0;

    WorldEvt_Update_0036(actor_raw, state_raw, &sense_info, 0, 1);
    turn_rate = PlayerMove_ComputeTurnRate(actor_raw, actor);
    WorldEvt_Update_0031(actor_raw, state_raw, turn_rate, sense_info.primary.angle);

    if ((state->state_flags & PLAYER_MOVE_STATE_FLAG_ACTIVE_TAG) != 0U) {
        const PlayerMoveDesc *desc = actor->desc;
        s32 can_override =
            ((state->submode_avail_140[0] != 0) && ((desc->override_mask_98 & PLAYER_MOVE_MODE_MASK_0) != 0U)) ||
            ((state->submode_avail_140[1] != 0) && ((desc->override_mask_98 & PLAYER_MOVE_MODE_MASK_1) != 0U)) ||
            ((state->submode_avail_140[2] != 0) && ((desc->override_mask_98 & PLAYER_MOVE_MODE_MASK_2) != 0U));

        if (can_override) {
            WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_OVERRIDE_13);
            state->state_flags |= PLAYER_MOVE_STATE_FLAG_ACTIVE_TAG;
            state->blend_flag_35 = state->state_34;
            state->timer_c8 = state->active_state_30->duration_14;
            handled_override = 1;
        }
    }

    if (!handled_override) {
        if ((state->anim_tag_cc >= PLAYER_MOVE_TAG_RANGE_START) &&
            (state->anim_tag_cc < (PLAYER_MOVE_TAG_RANGE_START + PLAYER_MOVE_TAG_RANGE_LEN))) {
            s32 required_loops = (s32)(((f32)((f64)state->chance_weight_d0 * PLAYER_MOVE_CHANCE_NORM) *
                                        PLAYER_MOVE_LOOP_SCALE) +
                                       PLAYER_MOVE_LOOP_BASE);

            if (state->anim_done_flag >= required_loops) {
                WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_MOVE_EVT_IDLE);
            }
        } else if (state->anim_done_flag != 0) {
            PlayerMove_Dispatch_0206(actor_raw, state_raw);
        }
    }

    PlayerMove_TryRandomTurn(actor_raw, state_raw, actor, state);
}
