/* Flying-unit steering/banking controllers, rail-turret aim/movement updates, and state dispatchers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/flying_unit_rail_turret.h"

#define PLAYER_WEP_ACTOR_FLAG_0100      0x00000100U
#define PLAYER_WEP_ACTOR_FLAG_2000      0x00002000U
#define PLAYER_WEP_DESC_FLAG_1000       0x00001000U

#define PLAYER_WEP_STATE_04             0x04
#define PLAYER_WEP_STATE_0E             0x0E

#define PLAYER_WEP_EVT_00               0x00U
#define PLAYER_WEP_EVT_01               0x01U
#define PLAYER_WEP_EVT_04               0x04U
#define PLAYER_WEP_EVT_3F               0x3FU
#define PLAYER_WEP_EVT_40               0x40U
#define PLAYER_WEP_EVT_41               0x41U

#define PLAYER_WEP_RAIL_MODE_PATROL     1
#define PLAYER_WEP_RAIL_MODE_TRACK      2

#define PLAYER_WEP_HIT_EVT_AMOUNT       0x500
#define PLAYER_WEP_HIT_EVT_PARAM_BITS   0x41CCCCCC
#define PLAYER_WEP_HIT_EVT_FLAGS        0x100000
#define PLAYER_WEP_DEFAULT_DESC_ID      0x2F44

#define PLAYER_WEP_TURN_BASE_RAD        0.13962635397911072f
#define PLAYER_WEP_VERT_ACCEL_SCALE     8.0f
#define PLAYER_WEP_VERT_VEL_LIMIT       102.39999389648438f
#define PLAYER_WEP_PITCH_SCALE          0.00872664712369442
#define PLAYER_WEP_ROLL_SCALE           0.75
#define PLAYER_WEP_BANK_LIMIT_RAD       0.4363323450088501f
#define PLAYER_WEP_RATE_5_DEG           0.0872664749622345f
#define PLAYER_WEP_RATE_10_DEG          0.174532949924469f
#define PLAYER_WEP_RATE_20_DEG          0.349065899848938f
#define PLAYER_WEP_JITTER_RANGE         40.959999084472656f
#define PLAYER_WEP_BOOST_TIMER_MIN      90.0f
#define PLAYER_WEP_BOOST_TIMER_MAX      30.0f
#define PLAYER_WEP_HALF_PI_RAD          1.5707964897155762f
#define PLAYER_WEP_TWO_PI_RAD           6.283185958862305f
#define PLAYER_WEP_MIN_APPROACH_DIST    1024.0f
#define PLAYER_WEP_INV_1024             0.0009765625f
#define PLAYER_WEP_APPROACH_SLOPE       3.0f
#define PLAYER_WEP_APPROACH_BASE        6.0f
#define PLAYER_WEP_APPROACH_TURN_SCALE  2.0f
#define PLAYER_WEP_HEIGHT_FINISH_DIST   51.19999694824219f
#define PLAYER_WEP_TIMEOUT_90           90.0f
#define PLAYER_WEP_RAIL_VEL_STEP        0.25f

static s32 PlayerWep_FloatToBits(f32 value) {
    union {
        f32 f;
        s32 i;
    } bits;

    bits.f = value;
    return bits.i;
}

static f32 PlayerWep_StepBankAngle(f32 current_angle, f32 target_angle,
                                   f32 same_dir_rate, f32 reverse_dir_rate) {
    f32 target_sign;
    f32 step_rate;

    if (target_angle > PLAYER_WEP_BANK_LIMIT_RAD) {
        target_angle = PLAYER_WEP_BANK_LIMIT_RAD;
    } else if (target_angle < -PLAYER_WEP_BANK_LIMIT_RAD) {
        target_angle = -PLAYER_WEP_BANK_LIMIT_RAD;
    }

    target_sign = (target_angle < 0.0f) ? -1.0f : 1.0f;
    if (current_angle < 0.0f) {
        step_rate = (target_sign == -1.0f) ? same_dir_rate : reverse_dir_rate;
    } else {
        step_rate = (target_sign == 1.0f) ? same_dir_rate : reverse_dir_rate;
    }

    return Math_Calc_0062(current_angle, target_angle, step_rate);
}

void PlayerWep_Update_0097(void *actor_raw, void *state_raw, void *sense_raw,
                           void *delta_raw, f32 speed_scale, f32 turn_scale) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    const PlayerWepSensePair *sense_pair = sense_raw;
    const PlayerWepTargetDelta *target_delta = delta_raw;

    WorldEvt_Update_0031(
        actor_raw,
        state_raw,
        turn_scale * PLAYER_WEP_TURN_BASE_RAD,
        sense_pair->secondary.angle
    );

    if (state->flight_mode_143 == 1) {
        f32 vert_vel = Math_Calc_0060(
            actor->vel_y_1c,
            sense_pair->secondary.delta_18.y,
            target_delta->dist_18 * (speed_scale * PLAYER_WEP_VERT_ACCEL_SCALE)
        );
        f32 max_vert_vel = speed_scale * PLAYER_WEP_VERT_VEL_LIMIT;
        f32 target_pitch;
        f32 target_roll;

        if (max_vert_vel < vert_vel) {
            vert_vel = max_vert_vel;
        } else if (vert_vel < -max_vert_vel) {
            vert_vel = -max_vert_vel;
        }
        actor->vel_y_1c = vert_vel;

        target_pitch = (f32)((f64)actor->vel_y_1c * PLAYER_WEP_PITCH_SCALE);
        state->pitch_11c = PlayerWep_StepBankAngle(
            state->pitch_11c,
            target_pitch,
            PLAYER_WEP_RATE_5_DEG,
            PLAYER_WEP_RATE_10_DEG
        );

        target_roll = (f32)((f64)sense_pair->secondary.angle * PLAYER_WEP_ROLL_SCALE);
        state->roll_120 = PlayerWep_StepBankAngle(
            state->roll_120,
            target_roll,
            PLAYER_WEP_RATE_10_DEG,
            PLAYER_WEP_RATE_20_DEG
        );
    }
}

void PlayerWep_Update_0098(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;
    void *hit_callback = PlayerWep_Update_0103;

    (void)actor_raw;
    state->on_hit_fn_10c = hit_callback;
    state->jitter_70.x = Math_Update_0064(-PLAYER_WEP_JITTER_RANGE, PLAYER_WEP_JITTER_RANGE);
    state->jitter_70.y = Math_Update_0064(-PLAYER_WEP_JITTER_RANGE, PLAYER_WEP_JITTER_RANGE);
    state->jitter_70.z = Math_Update_0064(-PLAYER_WEP_JITTER_RANGE, PLAYER_WEP_JITTER_RANGE);
}

void PlayerWep_Update_0099(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;

    (void)actor_raw;
    state->base_y_b8 = state->home_pos_a4.y;

    if (state->flight_mode_143 != 1 ||
        (state->state_34 != PLAYER_WEP_STATE_04 && state->state_34 != PLAYER_WEP_STATE_0E)) {
        state->roll_120 = Math_Calc_0061(state->roll_120, PLAYER_WEP_RATE_10_DEG);
        state->pitch_11c = Math_Calc_0061(state->pitch_11c, PLAYER_WEP_RATE_10_DEG);
    }

    if (state->sub_flag_37 == 0) {
        void *timing_raw = kCameraTable_0008;
        const PlayerWepFrameTiming *timing = timing_raw;

        state->timer_44 -= timing->frame_step;
        if (state->timer_44 < 0.0f) {
            state->sub_flag_37 = 1;
        }
    }
}

void PlayerWep_Update_0100(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;

    state->sub_flag_37 = 0;
    state->timer_44 = PlayerWep_Calc_0021(
        actor_raw,
        state_raw,
        PLAYER_WEP_BOOST_TIMER_MIN,
        PLAYER_WEP_BOOST_TIMER_MAX
    );
}

void PlayerWep_Update_0101(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    PlayerWepSensePair sense_pair;
    PlayerWepTargetDelta target_delta;
    f32 height_delta;
    f32 move_scale;

    WorldEvt_Update_0036(actor_raw, state_raw, &sense_pair, 1, 1);
    WorldEvt_Update_0029(actor_raw, state_raw, &target_delta);

    height_delta = state->base_y_b8 - actor->pos.y;
    sense_pair.primary.delta_18.y = height_delta;
    sense_pair.secondary.delta_18.y = height_delta;

    move_scale = (state->sub_flag_37 == 1) ? 2.0f : 1.0f;
    PlayerWep_Update_0097(actor_raw, state_raw, &sense_pair, &target_delta, move_scale, move_scale);

    if (sense_pair.primary.entity != NULL) {
        f32 angle = sense_pair.primary.angle;
        f32 abs_angle = (angle < 0.0f) ? -angle : angle;

        if (abs_angle <= PLAYER_WEP_HALF_PI_RAD) {
            s16 next_event = PlayerMove_Update_0205(actor_raw, state_raw, &sense_pair);

            if (next_event != 0) {
                state->slot_35 = -1;
                WorldEvt_Update_0016(actor_raw, state_raw, (u8)next_event);
            }
        }
    }
}

void PlayerWep_Update_0102(void *actor_raw, void *state_raw) {
    const PlayerWepState *state = state_raw;
    PlayerWepSensePair sense_pair;
    PlayerWepTargetDelta target_delta;
    f32 approach_dist;
    f32 speed_scale;
    s32 should_finish = 0;

    WorldEvt_Update_0036(actor_raw, state_raw, &sense_pair, 1, 1);
    WorldEvt_Update_0029(actor_raw, state_raw, &target_delta);

    approach_dist = sense_pair.secondary.dist_2d_40;
    if (approach_dist < PLAYER_WEP_MIN_APPROACH_DIST) {
        approach_dist = PLAYER_WEP_MIN_APPROACH_DIST;
    }

    speed_scale = PLAYER_WEP_APPROACH_BASE -
                  ((approach_dist * PLAYER_WEP_INV_1024) * PLAYER_WEP_APPROACH_SLOPE);
    PlayerWep_Update_0097(
        actor_raw,
        state_raw,
        &sense_pair,
        &target_delta,
        speed_scale,
        PLAYER_WEP_APPROACH_TURN_SCALE
    );

    if (sense_pair.primary.entity != NULL) {
        f32 dy = sense_pair.primary.delta_18.y;
        f32 abs_dy = (dy < 0.0f) ? -dy : dy;

        if (abs_dy < PLAYER_WEP_HEIGHT_FINISH_DIST) {
            should_finish = 1;
        }
    }

    if (should_finish != 0 || PLAYER_WEP_TIMEOUT_90 < state->timer_40) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_04);
    }
}

void PlayerWep_Update_0103(void *actor_raw, void *state_raw) {
    const PlayerWepState *state = state_raw;

    if (state->slot_04 != 0 && state->state_34 == PLAYER_WEP_STATE_0E) {
        void *slot_raw = gRenderState_0085;
        const PlayerWepActorPtrSlot *slot = slot_raw;
        PlayerWepActor *render_target = slot->actor;

        if (render_target != NULL &&
            (render_target == state->target_entity_84 ||
             render_target == state->secondary_entity_8c)) {
            PlayerWepWorldEvent event_data;

            WorldEvt_Get_0026(
                &event_data,
                (s32)(uintptr_t)actor_raw,
                PLAYER_WEP_HIT_EVT_AMOUNT,
                PLAYER_WEP_HIT_EVT_PARAM_BITS,
                PLAYER_WEP_HIT_EVT_FLAGS,
                0
            );
            WorldEvt_Get_0044(render_target, render_target->inline_state_150, &event_data);
            WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_04);
        }
    }
}

void PlayerWep_Update_0104(void *actor_raw, void *state_raw, s8 rail_mode, void *target_raw) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    const PlayerWepActor *target_actor = target_raw;
    const PlayerWepDescSub *sub = &actor->desc->sub_14;
    f32 track_pos = state->track_pos_64;
    f32 step_rate;
    Vec3f end_pos;

    if (sub->rail_len_60 == 0.0f && sub->rail_height_5c == 0.0f) {
        step_rate = 0.0f;
    } else {
        f32 rail_dist = sqrtf(
            (sub->rail_len_60 * sub->rail_len_60) + (sub->rail_height_5c * sub->rail_height_5c)
        );
        step_rate = sub->rail_speed_68 / rail_dist;
    }

    switch (rail_mode) {
    case PLAYER_WEP_RAIL_MODE_PATROL: {
        f32 target_vel = (state->sub_flag_37 == PLAYER_WEP_RAIL_MODE_PATROL) ? -step_rate : step_rate;
        f32 rail_vel = Math_Calc_0062(state->roll_120, target_vel, PLAYER_WEP_RAIL_VEL_STEP);

        track_pos += rail_vel;
        state->roll_120 = rail_vel;
        if (state->sub_flag_37 == 0) {
            if (1.0f < track_pos) {
                state->roll_120 = 0.0f;
                state->sub_flag_37 = PLAYER_WEP_RAIL_MODE_PATROL;
            }
        } else if (track_pos < 0.0f) {
            state->roll_120 = 0.0f;
            state->sub_flag_37 = 0;
        }
        break;
    }
    case PLAYER_WEP_RAIL_MODE_TRACK:
        if (target_actor != NULL) {
            f32 desired_pos = 0.0f;
            f32 delta_pos;
            f32 rail_vel;

            if (sub->rail_yaw_64 != 0.0f && sub->rail_len_60 != 0.0f) {
                Vec3f rel_pos;
                Vec3f local_pos;
                Matrix4f rot_mtx;
                Vec3f target_pos = target_actor->pos;

                Math_Calc_0007(&rel_pos, &target_pos, &state->home_pos_a4);
                Math_Update_0040(&rot_mtx, PlayerWep_FloatToBits(-sub->rail_yaw_64));
                Math_Calc_0022(&rot_mtx, &rel_pos, &local_pos);
                desired_pos = local_pos.z / sub->rail_len_60;
            }

            delta_pos = desired_pos - track_pos;
            if (step_rate < delta_pos) {
                delta_pos = step_rate;
            } else if (delta_pos < -step_rate) {
                delta_pos = -step_rate;
            }

            rail_vel = Math_Calc_0062(state->roll_120, delta_pos, PLAYER_WEP_RAIL_VEL_STEP);
            track_pos += rail_vel;
            state->roll_120 = rail_vel;
        }
        break;
    default:
        break;
    }

    if (1.0f < track_pos) {
        track_pos = 1.0f;
    } else if (track_pos < 0.0f) {
        track_pos = 0.0f;
    }
    state->track_pos_64 = track_pos;

    end_pos = state->home_pos_a4;
    end_pos.x += sub->rail_len_60 * sinf(sub->rail_yaw_64);
    end_pos.y += sub->rail_height_5c;
    end_pos.z += sub->rail_len_60 * cosf(sub->rail_yaw_64);
    Math_Calc_0009(&state->rail_world_pos_54, track_pos, &state->home_pos_a4, &end_pos);
}

s32 PlayerWep_Update_0105(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    const PlayerWepDescSub *sub = &actor->desc->sub_14;
    PlayerWepSensePair sense_pair;
    f32 yaw_from_home = actor->yaw_5c - state->home_yaw_a0;
    void *target_raw;
    void *rail_target;
    f32 target_pitch;
    f32 target_yaw_delta;
    s8 rail_mode;
    s32 target_in_arc = 0;

    Math_Calc_0051(&yaw_from_home);
    WorldEvt_Update_0036(actor_raw, state_raw, &sense_pair, 0, 1);

    target_raw = state->target_entity_84;
    if (target_raw != NULL) {
        const PlayerWepActor *target_actor = target_raw;
        Vec3f self_mid = actor->pos;
        Vec3f target_mid = target_actor->pos;
        Vec3f aim_delta;

        if (sense_pair.primary.dist_2d_40 <= sub->fire_range_54) {
            f32 abs_yaw = sense_pair.primary.angle;

            if (abs_yaw < 0.0f) {
                abs_yaw = -abs_yaw;
            }
            if ((f64)abs_yaw < ((f64)sub->fire_arc_58 * 0.5)) {
                target_in_arc = 1;
            }
        }

        self_mid.y = (f32)((f64)self_mid.y + ((f64)AnimPose_Dispatch_0119(actor_raw) * 0.5));
        target_mid.y = (f32)((f64)target_mid.y + ((f64)AnimPose_Dispatch_0119(target_raw) * 0.5));
        Math_Calc_0007(&aim_delta, &target_mid, &self_mid);
        target_pitch = Math_Update_0017(&aim_delta);

        target_yaw_delta = sense_pair.primary.angle;
        if (sub->yaw_arc_limit_50 < PLAYER_WEP_TWO_PI_RAD) {
            f32 half_arc = (f32)((f64)sub->yaw_arc_limit_50 * 0.5);
            f32 rel_target_yaw = yaw_from_home + target_yaw_delta;

            if (half_arc < rel_target_yaw) {
                target_yaw_delta = half_arc - yaw_from_home;
            } else if (rel_target_yaw < -half_arc) {
                target_yaw_delta = -half_arc - yaw_from_home;
            }
        }

        rail_mode = (s8)sub->active_rail_mode_70;
        rail_target = target_raw;
    } else {
        rail_target = NULL;
        target_pitch = 0.0f;
        rail_mode = (s8)sub->idle_rail_mode_71;
        target_yaw_delta = -yaw_from_home;
    }

    PlayerWep_Update_0104(actor_raw, state_raw, rail_mode, rail_target);
    WorldEvt_Update_0031(actor_raw, state_raw, sub->turn_rate_4c, target_yaw_delta);
    state->pitch_11c = Math_Calc_0062(state->pitch_11c, target_pitch, sub->turn_rate_4c);
    return target_in_arc;
}

void PlayerWep_Get_0106(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;
    void *tick_fn = PlayerWep_Get_0108;
    void *event_fn = PlayerWep_Update_0118;
    void *aux_fn_a = PlayerWep_Update_0116;
    void *aux_fn_b = PlayerWep_Update_0117;

    (void)actor_raw;
    state->state_table_2c = kPlayerTable_0089;
    state->fn_100 = tick_fn;
    state->on_event_108 = event_fn;
    state->fn_114 = aux_fn_a;
    state->fn_118 = aux_fn_b;
}

void PlayerWep_Update_0107(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    const PlayerWepDescSub *sub = &actor->desc->sub_14;
    u8 next_event;

    state->pitch_11c = 0.0f;
    state->roll_120 = 0.0f;
    state->track_pos_64 = sub->init_track_pos_6c;

    if (WorldGrid_Update_0014(gSceneRegistry, actor_raw) == 0) {
        if ((sub->flags_14 & PLAYER_WEP_DESC_FLAG_1000) != 0U) {
            actor->status_flags &= ~(PLAYER_WEP_ACTOR_FLAG_2000 | PLAYER_WEP_ACTOR_FLAG_0100);
        }
        if (AnimPose_Get_0134(actor_raw) != NULL) {
            next_event = PLAYER_WEP_EVT_00;
            actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_0100;
        } else {
            next_event = PLAYER_WEP_EVT_01;
        }
    } else {
        next_event = PLAYER_WEP_EVT_41;
    }

    WorldEvt_Update_0016(actor_raw, state_raw, next_event);
    state->sub_flag_37 = 0;
}

void PlayerWep_Get_0108(void *actor_raw, void *state_raw) {
    const PlayerWepState *state = state_raw;
    const PlayerWepStateEntry *entry = state->cur_state_30;

    if (entry != NULL && entry->on_tick_08 != NULL) {
        entry->on_tick_08(actor_raw, state_raw);
    }
}

s32 PlayerWep_Get_0109(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;
    s32 desc_id = actor->desc->sub_14.slot_08;

    if (desc_id == 0) {
        desc_id = PLAYER_WEP_DEFAULT_DESC_ID;
    }
    return desc_id;
}

void PlayerWep_Update_0110(void *actor_raw, void *state_raw) {
    const PlayerWepState *state = state_raw;

    if (state->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_3F);
    }
}

void PlayerWep_Update_0111(void *actor_raw, void *state_raw) {
    if (PlayerWep_Update_0105(actor_raw, state_raw) != 0) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_40);
    }
}

void PlayerWep_Update_0112(void *actor_raw, void *state_raw) {
    if (PlayerWep_Update_0105(actor_raw, state_raw) == 0) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_3F);
    }
}
