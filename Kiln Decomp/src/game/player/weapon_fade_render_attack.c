/* Player weapon descriptor getters, partner/fade render callbacks, and turn/attack updates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/weapon_fade_render_attack.h"

#define PLAYER_WEP_ACTOR_FLAG_0100      0x00000100U
#define PLAYER_WEP_ACTOR_FLAG_2000      0x00002000U
#define PLAYER_WEP_ACTOR_FLAG_10000     0x00010000U
#define PLAYER_WEP_ACTOR_FLAG_20000     0x00020000U
#define PLAYER_WEP_ACTOR_FLAG_80000     0x00080000U
#define PLAYER_WEP_DESC_FLAG_NO_GRID    0x00000020U

#define PLAYER_WEP_STATE_19             0x19
#define PLAYER_WEP_STATE_21             0x21
#define PLAYER_WEP_STATE_2F             0x2F

#define PLAYER_WEP_PARTNER_KIND_1D      0x1D
#define PLAYER_WEP_PARTNER_KIND_1E      0x1E

#define PLAYER_WEP_EVT_0A               0x0AU
#define PLAYER_WEP_EVT_2D               0x2DU
#define PLAYER_WEP_EVT_2E               0x2EU
#define PLAYER_WEP_EVT_32               0x32U
#define PLAYER_WEP_EVT_33               0x33U

#define PLAYER_WEP_ALPHA_MAX            0xFFU
#define PLAYER_WEP_ALPHA_BASE_F5        0xF5
#define PLAYER_WEP_ALPHA_STEP_F0        0xF0

#define PLAYER_WEP_TIMER_INIT_75        75.0f
#define PLAYER_WEP_TIMER_THRESH_150     150.0f
#define PLAYER_WEP_FADE_RATE_60         60.0f
#define PLAYER_WEP_FADE_THRESH_30       30.0f
#define PLAYER_WEP_FADE_RATE_8          8.0f
#define PLAYER_WEP_FADE_RATE_34         34.0f
#define PLAYER_WEP_FADE_ALPHA_255       255.0f
#define PLAYER_WEP_TURN_JITTER_RAD      0.12217305600643158f

static void PlayerWep_EnsureActiveGridEffect(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;
    const SwarmActorInstance *swarm_actor = actor_raw;

    if ((actor->status_flags & PLAYER_WEP_ACTOR_FLAG_80000) == 0U) {
        if ((actor->desc->flags_14 & PLAYER_WEP_DESC_FLAG_NO_GRID) == 0U) {
            WorldGrid_Update_0013(gSceneRegistry, actor_raw, 1U);
        }
        SwarmActor_DispatchEffectPrimary(swarm_actor, 1U, (u32)(uintptr_t)actor_raw);
    }
}

static f32 PlayerWep_ComputeTurnRate(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;
    f32 turn_rate = actor->desc->turn_rate_6c;

    if (AnimPose_Get_0130(actor_raw) != NULL) {
        turn_rate += Math_Update_0064(0.0f, PLAYER_WEP_TURN_JITTER_RAD);
    }
    return turn_rate;
}

s16 PlayerWep_Get_0081(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;

    return actor->desc->slot_80;
}

s16 PlayerWep_Get_0082(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;

    return actor->desc->slot_82;
}

s16 PlayerWep_Get_0083(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;

    return actor->desc->slot_84;
}

void PlayerWep_Update_0084(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;

    actor->status_flags &= ~(PLAYER_WEP_ACTOR_FLAG_10000 | PLAYER_WEP_ACTOR_FLAG_20000);
    state->update_fn_104 = NULL;

    if (state->state_34 != PLAYER_WEP_STATE_2F || state->anim_done_flag != 0) {
        s16 partner_kind = state->partner_actor_124->data_1bc->kind_610;

        if (partner_kind == PLAYER_WEP_PARTNER_KIND_1D) {
            WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_2D);
        } else if (partner_kind == PLAYER_WEP_PARTNER_KIND_1E) {
            WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_2E);
        }
    }
}

void PlayerWep_Update_0085(void *actor_raw, void *state_raw) {
    void *input_raw = gPlayerState_0105;
    const PlayerWepInputState *input = input_raw;

    if (input->slot_00 != 0U || input->slot_06 != 0U || input->slot_0c != 0U) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_33);
    }
}

void PlayerWep_Update_0086(void *actor_raw, void *state_raw) {
    const PlayerWepState *state = state_raw;

    if (state->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_32);
    }
}

void PlayerWep_Calc_0087(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;
    void *update_fn = PlayerWep_Update_0027;

    (void)actor_raw;
    state->update_fn_104 = update_fn;
    state->timer_d8 = PLAYER_WEP_TIMER_INIT_75;
}

void PlayerWep_Update_0088(void *actor_raw, void *state_raw) {
    const PlayerWepState *state = state_raw;

    if (state->timer_d8 <= 0.0f) {
        WorldEvt_Update_0050(actor_raw, state_raw);
    }
    if (PLAYER_WEP_TIMER_THRESH_150 <= state->timer_40) {
        PlayerWep_Update_0089(actor_raw, state_raw);
    }
}

void PlayerWep_Update_0089(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;

    PlayerWep_EnsureActiveGridEffect(actor_raw);
    actor->status_flags &= ~(PLAYER_WEP_ACTOR_FLAG_0100 | PLAYER_WEP_ACTOR_FLAG_2000);
    WorldEvt_Update_0050(actor_raw, state_raw);
    if ((actor->status_flags & PLAYER_WEP_ACTOR_FLAG_80000) != 0U) {
        Anim_Update_0044(actor_raw);
    }
}

void PlayerWep_Update_0090(void *actor_raw, void *state_raw, void *render_arg_raw) {
    PlayerWepActor *actor = actor_raw;
    const PlayerWepState *state = state_raw;
    s8 state_code = state->state_34;
    f32 fade_timer;

    if (state_code == PLAYER_WEP_STATE_21) {
        return;
    }

    fade_timer = state->timer_144;
    if (fade_timer > 0.0f) {
        void *fog_raw = kBootTable_0018;
        PlayerWepWordSlot *fog_mode = fog_raw;
        void *fade_raw = kBootTable_0020;
        PlayerWepScalarF32 *fade_alpha = fade_raw;
        s32 alpha_step;

        if (state_code == PLAYER_WEP_STATE_19) {
            alpha_step = (s32)(u32)((f32)state->anim_done_flag * PLAYER_WEP_FADE_RATE_60);
        } else if (fade_timer < PLAYER_WEP_FADE_THRESH_30) {
            alpha_step = (s32)(u32)(PLAYER_WEP_FADE_RATE_8 * fade_timer);
        } else {
            alpha_step = PLAYER_WEP_ALPHA_STEP_F0;
        }

        fog_mode->value = 1U;
        fade_alpha->value = (f32)((u32)(~alpha_step) & PLAYER_WEP_ALPHA_MAX);
        actor->alpha_11a = (u8)(PLAYER_WEP_ALPHA_BASE_F5 - alpha_step);
        RenderMesh_Update_0052(actor_raw, state_raw, render_arg_raw);
        fog_mode->value = 0U;
        return;
    }

    actor->alpha_11a = (u8)PLAYER_WEP_ALPHA_MAX;
    RenderMesh_Update_0051(actor_raw, state_raw, render_arg_raw);
}

void PlayerWep_Update_0091(void *actor_raw, void *state_raw) {
    const PlayerWepState *state = state_raw;

    if (state->target_entity_84 != NULL) {
        PlayerWepSensePair sense_info;
        f32 turn_rate;

        WorldEvt_Update_0036(actor_raw, state_raw, &sense_info, 0, 1);
        turn_rate = PlayerWep_ComputeTurnRate(actor_raw);
        WorldEvt_Update_0031(actor_raw, state_raw, turn_rate, sense_info.primary.angle);
    }
}

void PlayerWep_Update_0092(void *actor_raw, void *state_raw) {
    void *origin_raw = kPlayerTable_0080;
    const Vec3f *origin = origin_raw;
    f32 turn_rate = PlayerWep_ComputeTurnRate(actor_raw);
    f32 turn_angle = WorldEvt_Update_0039(actor_raw, origin->x, origin->y, origin->z);

    WorldEvt_Update_0031(actor_raw, state_raw, turn_rate, turn_angle);
}

void PlayerWep_Update_0093(void *actor_raw) {
    PlayerWep_EnsureActiveGridEffect(actor_raw);
}

void PlayerWep_Update_0094(void *actor_raw, void *state_raw, void *render_arg_raw) {
    const PlayerWepState *state = state_raw;
    void *fog_raw = kBootTable_0018;
    PlayerWepWordSlot *fog_mode = fog_raw;
    void *fade_raw = kBootTable_0020;
    PlayerWepScalarF32 *fade_alpha = fade_raw;
    f32 alpha = PLAYER_WEP_FADE_ALPHA_255 - (state->timer_40 * PLAYER_WEP_FADE_RATE_34);

    fog_mode->value = 1U;
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    fade_alpha->value = alpha;
    RenderMesh_Update_0052(actor_raw, state_raw, render_arg_raw);
}

void PlayerWep_Get_0095(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;

    state->slot_70 = 0U;
    state->slot_74 = 0U;
    state->slot_78 = 0U;
    actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_20000;
}

void PlayerWep_Update_0096(void *actor_raw, void *state_raw) {
    PlayerWepState *state = state_raw;
    PlayerWepSensePair sense_info;
    PlayerWepTargetDelta target_delta;
    f32 turn_rate;
    f32 max_angle;
    s32 in_range;

    WorldEvt_Update_0036(actor_raw, state_raw, &sense_info, 1, 1);
    WorldEvt_Update_0029(actor_raw, state_raw, &target_delta);
    turn_rate = PlayerWep_Update_0019(actor_raw);
    WorldEvt_Update_0031(actor_raw, state_raw, turn_rate, sense_info.primary.angle);
    max_angle = PlayerWep_Calc_0018();

    if (sense_info.primary.angle < 0.0f) {
        in_range = (-sense_info.primary.angle <= max_angle);
    } else {
        in_range = (sense_info.primary.angle <= max_angle);
    }

    if (in_range) {
        s16 next_event = PlayerMove_Update_0205(actor_raw, state_raw, &sense_info);

        if (next_event != 0) {
            state->slot_35 = -1;
        } else {
            next_event = (s16)PLAYER_WEP_EVT_0A;
        }
        WorldEvt_Update_0016(actor_raw, state_raw, (u8)next_event);
    }
}
