/* Actor slot state transition checks, view config initialization, and jump/climb step updates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/slot_transition_view_cfg.h"

static s32 ActorSlot_FloatBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static s32 ActorSlot_IsLockedState(const ActorSlotEntity *actor) {
    s16 state_id = actor->state_id;

    if (state_id == ACTOR_SLOT_STATE_12 ||
        state_id == ACTOR_SLOT_STATE_10 ||
        state_id == ACTOR_SLOT_STATE_11) {
        return 1;
    }

    return 0;
}

static void ActorSlot_CheckLandedTransition(ActorSlotPose *pose, void *actor_raw) {
    void *pose_raw = pose;
    SwarmActorInstance *actor_base = actor_raw;

    if (pose->vel.y <= 0.0f && AnimPose_Update_0165(pose_raw) != 0) {
        AnimPose_Update_0165(pose_raw);
        Hud_Update_0112(
            ACTOR_SLOT_HUD_EVENT_015E,
            ActorSlot_FloatBits(pose->pos.x),
            ActorSlot_FloatBits(pose->pos.y),
            ActorSlot_FloatBits(pose->pos.z),
            0,
            -1
        );
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_IDLE_2);
    }
}

void ActorSlot_Calc_0119(void *view_raw) {
    ActorSlotViewConfig *view = view_raw;

    view->init_word_b4 = 0;
    view->init_word_08 = 0;
    view->init_word_b8 = 0;
    view->init_idx_04 = -1;
    view->init_idx_00 = -1;
    view->init_word_a8 = 0;
    view->init_word_9c = 0;
    view->init_word_a4 = 0;
    view->bound_pos_ac = ACTOR_SLOT_VIEW_BOUND_POS;
    view->bound_neg_b0 = ACTOR_SLOT_VIEW_BOUND_NEG;
    view->view_scale_90 = ACTOR_SLOT_VIEW_VAL_025;
    view->view_scale_94 = ACTOR_SLOT_VIEW_VAL_01875;
    view->view_scale_98 = ACTOR_SLOT_VIEW_VAL_025;
    view->view_angle_a0 = ACTOR_SLOT_VIEW_HALF_PI;
}

s32 ActorSlot_Update_0120(void *actor_raw, void *pose_raw) {
    const ActorSlotEntity *actor = actor_raw;
    const ActorSlotPose *pose = pose_raw;
    SwarmActorInstance *actor_base = actor_raw;

    if (ActorSlot_IsLockedState(actor) != 0) {
        return 0;
    }

    if ((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_800) != 0U) {
        if (actor->state_id != ACTOR_SLOT_STATE_0C && actor->state_id != ACTOR_SLOT_STATE_0D) {
            SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_0C);
            return 1;
        }
    }

    return 0;
}

s32 ActorSlot_Update_0121(void *actor_raw, void *pose_raw) {
    const ActorSlotEntity *actor = actor_raw;
    const ActorSlotPose *pose = pose_raw;
    SwarmActorInstance *actor_base = actor_raw;
    s16 state_id;

    if (ActorSlot_IsLockedState(actor) != 0) {
        return 0;
    }

    if ((pose->desc->flags_14 & ACTOR_SLOT_POSE_DESC_FLAG_1) == 0U) {
        return 0;
    }

    state_id = actor->state_id;
    if (state_id == ACTOR_SLOT_STATE_20 ||
        (actor->flags_624 & ACTOR_SLOT_ENTITY_FLAG_624_8000) != 0U ||
        (pose->flags_150 & ACTOR_SLOT_POSE_FLAG_80) != 0U) {
        return 0;
    }

    if (state_id != ACTOR_SLOT_STATE_0E &&
        (pose->flags_150 & ACTOR_SLOT_POSE_FLAG_1000) != 0U) {
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_0E);
        return 1;
    }

    return 0;
}

s32 ActorSlot_Update_0122(void *actor_raw, void *pose_raw) {
    const ActorSlotEntity *actor = actor_raw;
    const ActorSlotPose *pose = pose_raw;
    SwarmActorInstance *actor_base = actor_raw;

    if ((actor->flags_7a0 & ACTOR_SLOT_ENTITY_FLAG_7A0_1) != 0U) {
        return 0;
    }

    if (ACTOR_SLOT_TIMER_LIMIT_11_25 < (f64)actor->jump_timer_6a4) {
        return 0;
    }

    if ((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_6000) != 0U) {
        return 0;
    }

    if ((pose->desc->flags_14 & ACTOR_SLOT_POSE_DESC_FLAG_2) == 0U) {
        return 0;
    }

    if (actor->stance_mode_6cc != 0 || (actor->flags_670 & ACTOR_SLOT_ENTITY_FLAG_670_10) == 0U) {
        return 0;
    }

    SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_4);
    return 1;
}

s32 ActorSlot_Update_0123(void *actor_raw, s32 pose_handle) {
    const ActorSlotEntity *actor = actor_raw;

    if (!(0.0f < actor->jump_timer_6a4) && ActorSlot_IsLockedState(actor) == 0) {
        const SwarmAnimHandle *handle = (const SwarmAnimHandle *)(uintptr_t)(u32)pose_handle;

        SwarmAnimHandle_QueryResource(handle);
    }

    return 0;
}

s32 ActorSlot_Get_0124(void) {
    return 0;
}

void ActorSlot_Stub_0125(void *actor_raw) {
    ActorSlotEntity *actor = actor_raw;

    actor->transition_gate_7f4 = 1;
}

void ActorSlot_Update_0126(void *actor_raw) {
    const ActorSlotEntity *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;

    if (ACTOR_SLOT_STATE_TIMEOUT_75S < actor->state_timer) {
        if (gActorFreezeFlag != 1U ||
            actor->action_lock_ee != 0 ||
            actor->profile_570->alt_model_flag_40 != 0U) {
            SwarmActor_SetState(actor_base, (s32)(uintptr_t)actor_raw, ACTOR_SLOT_STATE_0F);
        }
    }
}

void ActorSlot_Step_0127(void *actor_raw, void *pose_raw) {
    ActorSlotPose *pose = pose_raw;

    (void)actor_raw;
    pose->vel.x = 0.0f;
    pose->vel.y = 0.0f;
    pose->vel.z = 0.0f;
}

void ActorSlot_Update_0128(void *actor_raw, void *pose_raw) {
    const ActorSlotEntity *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;

    if ((f64)actor->move_speed_x_680 != 0.0 || (f64)actor->move_speed_z_684 != 0.0) {
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_3);
    }
}

void ActorSlot_Stub_0129(void) {
}

void ActorSlot_Update_0130(void *actor_raw, void *pose_raw) {
    const ActorSlotEntity *actor = actor_raw;
    ActorSlotPose *pose = pose_raw;
    SwarmActorInstance *actor_base = actor_raw;

    if ((actor->flags_66c & ACTOR_SLOT_ENTITY_FLAG_66C_10) == 0U ||
        ACTOR_SLOT_TIMER_LIMIT_3_0 <= (f64)actor->state_timer) {
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_5);
    } else {
        pose->vel.y = pose->desc->scale_20 * ACTOR_SLOT_VEL_SCALE_389;
    }

    ActorSlot_Update_0131(actor_raw, pose_raw);
}

void ActorSlot_Update_0131(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    ActorSlotPose *pose = pose_raw;

    Math_Calc_0063(&actor->lean_angle_6d8, 0.0f, ACTOR_SLOT_SMOOTH_RATE_025);
    ActorState_Update_0035(actor_raw, pose_raw, kActorTable_0022);

    if ((actor->flags_620 & ACTOR_SLOT_ENTITY_FLAG_620_8000) == 0U) {
        ActorState_Update_0036(actor_raw, pose_raw, kActorTable_0016);
    }

    ActorSlot_CheckLandedTransition(pose, actor_raw);

    if (pose->vel.y <= 0.0f) {
        f32 ground_y = AnimPose_Update_0123(pose_raw);

        if (ground_y < 0.0f) {
            if (-AnimPose_Update_0123(pose_raw) < ACTOR_SLOT_GROUND_CLEARANCE_61) {
                actor->action_code_7fc = ACTOR_SLOT_ACTION_CODE_07F8;
            }
        } else if (AnimPose_Update_0123(pose_raw) < ACTOR_SLOT_GROUND_CLEARANCE_61) {
            actor->action_code_7fc = ACTOR_SLOT_ACTION_CODE_07F8;
        }
    }
}

void ActorSlot_Calc_0132(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    ActorSlotPose *pose = pose_raw;

    if (actor->strafe_input_664 < 0.0f) {
        actor->move_speed_z_684 = ACTOR_SLOT_AXIS_SPEED_NEG_30;
    } else {
        actor->move_speed_z_684 = ACTOR_SLOT_AXIS_SPEED_POS_30;
    }

    pose->vel.y = ACTOR_SLOT_JUMP_VEL_Y_307;
}

void ActorSlot_Update_0133(void *actor_raw, void *pose_raw) {
    const ActorSlotEntity *actor = actor_raw;
    ActorSlotPose *pose = pose_raw;
    SwarmActorInstance *actor_base = actor_raw;
    f32 speed_y = actor->move_speed_z_684;

    if ((speed_y < 0.0f && 0.0f <= actor->strafe_input_664) ||
        (0.0f < speed_y && actor->strafe_input_664 <= 0.0f) ||
        ACTOR_SLOT_TIMER_LIMIT_1_5 <= (f64)actor->state_timer) {
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_7);
    } else {
        pose->vel.y = ACTOR_SLOT_JUMP_VEL_Y_307;
    }

    ActorSlot_Update_0134(actor_raw, pose_raw);
}

void ActorSlot_Update_0134(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    ActorSlotPose *pose = pose_raw;

    Math_Calc_0063(&actor->lean_angle_6d8, 0.0f, ACTOR_SLOT_SMOOTH_RATE_025);
    ActorState_Update_0035(actor_raw, pose_raw, kActorTable_0022);
    ActorState_Update_0036(actor_raw, pose_raw, kActorTable_0019);
    ActorSlot_CheckLandedTransition(pose, actor_raw);
}
