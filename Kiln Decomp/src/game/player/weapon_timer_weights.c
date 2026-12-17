/* Player weapon state timers, saturated timer weights, event transitions, and descriptor getters. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/weapon_timer_weights.h"

static u8 PlayerWep_AddSaturatedWeight(PlayerWepState *state, s32 delta) {
    s32 next_weight = state->weight_d0 + delta;

    if (next_weight >= PLAYER_WEP_WEIGHT_LIMIT) {
        next_weight = PLAYER_WEP_WEIGHT_MAX;
    }
    state->weight_d0 = (u8)next_weight;
    return (u8)next_weight;
}

static s32 PlayerWep_StepCountdown(PlayerWepState *state, f32 max_time, f32 frame_step) {
    if (max_time < state->timer_64) {
        state->timer_64 = max_time;
    }
    state->timer_64 -= frame_step;
    return state->timer_64 <= 0.0f;
}

void PlayerWep_Get_0065(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;

    (void)actor_raw;
    PlayerWep_AddSaturatedWeight(state, PLAYER_WEP_WEIGHT_STEP_19);
}

void PlayerWep_Update_0066(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;

    if (state->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_1F);
    }
}

void PlayerWep_Calc_0067(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;
    u8 weight;

    (void)actor_raw;
    weight = PlayerWep_AddSaturatedWeight(state, PLAYER_WEP_WEIGHT_STEP_0A);
    state->timer_64 = ((f32)((f64)weight * PLAYER_WEP_BYTE_NORM) * PLAYER_WEP_CALC67_SCALE) +
                      PLAYER_WEP_CALC67_OFFSET;
}

void PlayerWep_Update_0068(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;

    if (PlayerWep_StepCountdown(state, PLAYER_WEP_TIMER_MAX_240, timing->frame_step) != 0) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_1F);
    }
}

void PlayerWep_Update_0069(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;

    if (state->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_0A);
    }
}

void PlayerWep_Calc_0070(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;
    u8 weight;

    (void)actor_raw;
    weight = PlayerWep_AddSaturatedWeight(state, PLAYER_WEP_WEIGHT_STEP_0A);
    state->timer_64 += ((f32)((f64)weight * PLAYER_WEP_BYTE_NORM) * PLAYER_WEP_CALC70_SCALE) +
                       PLAYER_WEP_CALC70_OFFSET;
}

void PlayerWep_Update_0071(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;

    if (PlayerWep_StepCountdown(state, PLAYER_WEP_TIMER_MAX_105, timing->frame_step) != 0) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_0A);
    }
}

void PlayerWep_Update_0072(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;
    PlayerWepWorldEvent event_data;

    if (PLAYER_WEP_TIMER_MAX_300 < state->timer_64) {
        state->timer_64 = PLAYER_WEP_TIMER_MAX_300;
    }

    WorldEvt_Get_0026(
        &event_data,
        0,
        (s32)(timing->frame_step * PLAYER_WEP_TIMESTEP_TO_FIXED),
        PLAYER_WEP_EVT_PARAM_FLOAT_BIT,
        PLAYER_WEP_EVT_FLAG_MASK,
        0
    );
    WorldEvt_Get_0044(actor_raw, state_raw, &event_data);

    state->timer_64 -= timing->frame_step;
    if (state->timer_64 <= 0.0f) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_0A);
    }
}

void PlayerWep_Update_0073(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;

    if (PlayerWep_StepCountdown(state, PLAYER_WEP_TIMER_MAX_75, timing->frame_step) != 0) {
        u8 next_event = PLAYER_WEP_EVT_35;

        state->slot_04 = 0;
        if (actor->desc->sub_14.evt_mode_61 != -1) {
            next_event = PLAYER_WEP_EVT_39;
        }
        WorldEvt_Update_0016(actor_raw, state_raw, next_event);
    }
}

void PlayerWep_Update_0074(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;

    if (state->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_0A);
    }
}

void PlayerWep_Update_0075(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;

    if (state->anim_done_flag != 0) {
        PlayerMove_Dispatch_0206(actor_raw, state_raw);
    }
}

void PlayerWep_Stub_0076(void) {
}

void PlayerWep_Update_0077(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;

    if (state->anim_done_flag != 0) {
        u8 next_event = PLAYER_WEP_EVT_3D;

        if (state->slot_04 != 0) {
            next_event = PLAYER_WEP_EVT_1F;
        }
        WorldEvt_Update_0016(actor_raw, state_raw, next_event);
    }
}

s32 PlayerWep_Stub_0078(void) {
    return PLAYER_WEP_STUB_RET_1C20;
}

s16 PlayerWep_Get_0079(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;

    return actor->desc->slot_7c;
}

s16 PlayerWep_Get_0080(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;

    return actor->desc->slot_7e;
}
