/* Player movement state setup, freeze/script handling, and state transition callbacks. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/movement_freeze_state.h"

static void PlayerMove_ClearVelocity(Vec3f *vel) {
    vel->x = 0.0f;
    vel->y = 0.0f;
    vel->z = 0.0f;
}

static void PlayerMove_ResetTransitionFlags(PlayerMoveActor *actor) {
    actor->slot_c90 = 0;
    actor->status_flags = (actor->status_flags & ~PLAYER_MOVE_FLAG_BIT_23) | PLAYER_MOVE_FLAG_BIT_24;
}

void PlayerMove_Calc_0001(void *actor_raw, void *vel_target_raw) {
    PlayerMoveActor *actor = actor_raw;
    PlayerMoveVelTarget *vel_target = vel_target_raw;

    actor->move_speed_x_680 = 0.0f;
    actor->move_speed_z_684 = 0.0f;
    actor->slot_6a0 = PLAYER_MOVE_DEFAULT_6A0;
    PlayerMove_ClearVelocity(&vel_target->vel);
}

void PlayerMove_Update_0002(void *actor_raw, void *vel_target_raw) {
    PlayerMoveActor *actor = actor_raw;
    PlayerMoveVelTarget *vel_target = vel_target_raw;
    u8 freeze_flag;

    PlayerMove_ClearVelocity(&vel_target->vel);
    LevelLoad_Update_0067(actor_raw);

    freeze_flag = gActorFreezeFlag;
    if (freeze_flag == PLAYER_MOVE_FREEZE_MODE_1) {
        MissionScript_Update_0025(
            &actor->script_ctx->script_slot_554,
            &gPlayerState_0001,
            (s32)(uintptr_t)actor_raw,
            actor->slot_658,
            0
        );
        return;
    }

    actor->active_flag_57c = 0;
    if (freeze_flag == PLAYER_MOVE_FREEZE_MODE_2) {
        actor->slot_568 = PLAYER_MOVE_SLOT_568_VAL;
        if (ActorSlot_Get_0045(gRenderState_0108) == 0) {
            return;
        }
    }

    ActorSlot_Update_0037(gRenderState_0108, PLAYER_MOVE_EVENT_1F48, 2, 0);
}

void PlayerMove_Stub_0003(void) {
}

void PlayerMove_Update_0004(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;

    PlayerMove_ResetTransitionFlags(actor);
    LevelLoad_Update_0067(actor_raw);
}

void PlayerMove_Stub_0005(void) {
}

void PlayerMove_Update_0006(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;
    void *active_slot_raw = gAnimState_0048;
    void *const *active_player_slot = active_slot_raw;

    PlayerMove_ResetTransitionFlags(actor);
    if (actor_raw == *active_player_slot) {
        MissionScript_Update_0025(
            gActorState_0083,
            kPlayerTable_0101,
            (s32)(uintptr_t)actor_raw,
            actor->slot_658,
            0
        );
    }
}

void PlayerMove_Stub_0007(void) {
}

void PlayerMove_Update_0008(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;

    actor->timer_7f8 = 0.0f;
    LevelLoad_Update_0067(actor_raw);
    actor->action_code_7fc = 1;
    PlayerMove_ClearVelocity(&actor->vel);
    PlayerMove_ResetTransitionFlags(actor);
}

void PlayerMove_Update_0009(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerMoveFrameTiming *timing = timing_raw;
    void *world_raw = gWorldState_0099;
    const PlayerMoveWorldState *world_state = world_raw;

    actor->action_code_7fc = 1;
    PlayerMove_ClearVelocity(&actor->vel);
    PlayerMove_ResetTransitionFlags(actor);
    actor->timer_7f8 += timing->frame_step;

    if ((PLAYER_MOVE_TIMER_LIMIT_75 < (f64)actor->timer_7f8) ||
        ((world_state->match_status_28 != 0) && (world_state->completion_gate_1c != 0))) {
        s32 next_state = ((world_state->match_status_28 != 0) && (world_state->completion_gate_1c == 0))
            ? PLAYER_MOVE_STATE_11
            : PLAYER_MOVE_STATE_10;

        SwarmActor_SetState(actor_base, (s32)(uintptr_t)actor_raw, next_state);
    }
}

void PlayerMove_Step_0010(s32 player_state) {
    gPlayerState_0102 = player_state;
}

void PlayerMove_Stub_0011(void) {
}

void PlayerMove_Update_0012(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;

    if ((actor->state_id_610 == PLAYER_MOVE_STATE_13) &&
        (PLAYER_MOVE_ANIM_TIME_185 <= actor->anim_time_e4)) {
        actor->status_flags &= ~PLAYER_MOVE_FLAG_BIT_13;
    }

    if (actor->state_id_610 == PLAYER_MOVE_STATE_17) {
        actor->vel.y = PLAYER_MOVE_FALL_VEL_Y;
    }

    if (actor->slot_7ec == 0) {
        if ((actor->flags_624 & PLAYER_MOVE_FLAG_BIT_15) == 0U) {
            Math_Calc_0063(&actor->slot_6d8, PLAYER_MOVE_ANGLE_TARGET_RAD, PLAYER_MOVE_SMOOTH_RATE_025);
        }

        if ((PLAYER_MOVE_STATE_TIMER_LIMIT < actor->state_timer_618) &&
            ((gActorFreezeFlag != PLAYER_MOVE_FREEZE_MODE_1) ||
             (actor->slot_ee != 0) ||
             (actor->sub_info->special_role_40 != 0U))) {
            SwarmActor_SetState(actor_base, (s32)(uintptr_t)actor_raw, PLAYER_MOVE_STATE_0F);
        }
    }
}

void PlayerMove_Update_0013(void *actor_raw, s32 transition_param) {
    (void)transition_param;
    ActorSlot_Update_0011(actor_raw, PLAYER_MOVE_SLOT_MODE_0A);
}

void PlayerMove_Update_0014(void *actor_raw, s32 transition_param) {
    (void)transition_param;
    ActorSlot_Update_0011(actor_raw, PLAYER_MOVE_SLOT_MODE_0A);
}

void PlayerMove_Update_0015(void *actor_raw, s32 transition_param) {
    (void)transition_param;
    ActorSlot_Update_0011(actor_raw, PLAYER_MOVE_SLOT_MODE_0A);
}

void PlayerMove_Update_0016(void *actor_raw, s32 transition_param) {
    (void)transition_param;
    ActorSlot_Update_0011(actor_raw, PLAYER_MOVE_SLOT_MODE_0A);
}
