/* Player movement state helpers, target yaw tracking, height smoothing, and ammo refill. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/movement_yaw_height_ammo.h"
#include <string.h>

static void PlayerMove_ResetSubsystemStatus(PlayerMoveActor *actor) {
    actor->subsystem_8c8.header_word = 0U;
    actor->subsystem_8c8.primary_active = 0U;
    actor->subsystem_8c8.active_value = (u32)-1;
    actor->subsystem_8c8.secondary_active = 0U;
    actor->slot_c80 = 0;
}

static void PlayerMove_StepSlotAndCheckTransition(
    void *actor_raw,
    s32 vel_target_addr,
    s32 transition_when_zero,
    s32 next_state
) {
    PlayerMoveActor *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;
    PlayerMoveVelTarget *vel_target = (PlayerMoveVelTarget *)(uintptr_t)(u32)vel_target_addr;
    s32 is_zero;

    ActorSlot_Update_0013(actor_raw, vel_target);
    is_zero = (actor->move_speed_x_680 == 0.0f) ? 1 : 0;
    if (is_zero == transition_when_zero) {
        SwarmActor_SetState(actor_base, vel_target_addr, next_state);
    }
}

void PlayerMove_Update_0033(void *actor_raw) {
    PlayerMove_Update_0012(actor_raw);
}

void PlayerMove_Update_0034(void *actor_raw, void *target_raw) {
    PlayerMoveActor *actor = actor_raw;
    const PlayerMoveTargetEntity *target = target_raw;
    void *res_raw = SwarmAnimHandle_QueryResource(target_raw);
    const PlayerMoveSectorResource *res = res_raw;
    Vec3f res_pos;
    Vec3f delta;

    actor->slot_7ac = 0;
    actor->resource_7b4 = res_raw;
    actor->target_pos_7b8 = target->pos;

    res_pos = res->center_34;
    Math_Calc_0007(&delta, &res_pos, &actor->target_pos_7b8);
    delta.y = 0.0f;
    actor->target_yaw_7b0 = Math_Update_0005(&delta);
}

void PlayerMove_Get_0035(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;

    PlayerMove_ResetSubsystemStatus(actor);
}

void PlayerMove_Update_0036(void *actor_raw, s32 vel_target_addr) {
    PlayerMove_StepSlotAndCheckTransition(actor_raw, vel_target_addr, 0, PLAYER_MOVE_STATE_1E);
}

void PlayerMove_Get_0037(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;

    PlayerMove_ResetSubsystemStatus(actor);
}

void PlayerMove_Update_0038(void *actor_raw, s32 vel_target_addr) {
    PlayerMove_StepSlotAndCheckTransition(actor_raw, vel_target_addr, 1, PLAYER_MOVE_STATE_1D);
}

f32 PlayerMove_Calc_0039(f32 progress) {
    f32 inv = PLAYER_MOVE_EASE_ONE - progress;

    return PLAYER_MOVE_EASE_ONE - (inv * inv * inv);
}

void PlayerMove_Calc_0040(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;

    actor->slot_6c4 = 0.0f;
    actor->slot_6bc = actor->slot_6b8;
    actor->slot_6c0 = PLAYER_MOVE_TILT_ANGLE_RAD;
}

void PlayerMove_Calc_0041(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;

    actor->slot_6c0 = 0.0f;
    actor->slot_6c4 = 0.0f;
    actor->slot_6bc = actor->slot_6b8;
}

void PlayerMove_Stub_0042(void) {
}

void PlayerMove_Update_0043(
    void *actor_raw,
    void *unused_ctx,
    void *input_flags_raw,
    void *output_flags_raw
) {
    PlayerMoveActor *actor = actor_raw;
    const u32 *input_flags = input_flags_raw;
    u32 *output_flags = output_flags_raw;
    f32 delta;
    f32 next_height;

    (void)unused_ctx;

    if (((*input_flags & PLAYER_MOVE_INPUT_BLOCK_MASK) == 0U) &&
        (ActorFx_Update_0057((s32)(uintptr_t)actor->sector_10) == NULL) &&
        ((actor->state_id_610 == PLAYER_MOVE_STATE_2) || (actor->state_id_610 == PLAYER_MOVE_STATE_3)) &&
        ((actor->flags_670 & PLAYER_MOVE_ACTOR_TOGGLE_MASK) != 0U)) {
        switch (actor->slot_6cc) {
        case 1:
            actor->slot_6cc = 0;
            break;
        case 0:
        case 2:
            actor->slot_6cc = 1;
            break;
        default:
            break;
        }
    }

    switch (actor->slot_6cc) {
    case 1:
        delta = PLAYER_MOVE_HEIGHT_STAGE_1 - actor->slot_6c8;
        break;
    case 2:
        delta = PLAYER_MOVE_HEIGHT_STAGE_2 - actor->slot_6c8;
        break;
    default:
        delta = -actor->slot_6c8;
        break;
    }

    next_height = actor->slot_6c8 + (delta * PLAYER_MOVE_SMOOTH_RATE * (gActorFloat_0050 * PLAYER_MOVE_TIME_SCALE));
    actor->slot_6c8 = next_height;

    if ((PLAYER_MOVE_HEIGHT_STAGE_1 - next_height) <= PLAYER_MOVE_HEIGHT_DONE_MARGIN) {
        *output_flags |= PLAYER_MOVE_OUT_HEIGHT_READY;
    } else {
        *output_flags &= ~PLAYER_MOVE_OUT_HEIGHT_READY;
    }
}

void PlayerMove_Update_0044(void *matrix_raw, void *render_node_raw) {
    const PlayerMoveRenderNode *render_node = render_node_raw;
    const PlayerMoveRenderDesc *desc = render_node->desc_14;
    s32 step = render_node->step_90;

    if ((step >= (s32)desc->min_step_18) && (step <= (s32)desc->max_step_19)) {
        const PlayerMoveActor *sub_actor = render_node->owner_00->sub_actor_1bc;
        f32 angle = -sub_actor->slot_6d0;
        s32 angle_bits;

        if (sub_actor->state_id_610 == PLAYER_MOVE_STATE_0E) {
            angle += PLAYER_MOVE_HALF_PI_RAD;
        }

        angle /= (f32)desc->divisor_1a;
        memcpy(&angle_bits, &angle, sizeof(angle_bits));
        Math_Update_0043(matrix_raw, angle_bits);
    }
}

s32 PlayerMove_Update_0045(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;
    void *sector_res_raw;
    const PlayerMoveSectorResource *sector_res;

    if (actor->sector_10 == NULL) {
        return 0;
    }

    sector_res_raw = RenderSet_Update_0012(&gSceneRegistry, actor->sector_10);
    if (sector_res_raw == NULL) {
        return 0;
    }

    sector_res = sector_res_raw;
    return ((sector_res->flags_52 & PLAYER_MOVE_SECTOR_FLAG_ACTIVE) != 0U) ? 1 : 0;
}

void PlayerMove_Update_0046(void *actor_raw, s32 context_a, s32 context_b) {
    const PlayerMoveOuterActor *actor = actor_raw;

    (void)context_a;
    (void)context_b;
    ActorSlot_Update_0052(actor->sub_actor_1bc);
}

void PlayerMove_Update_0047(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;
    void *slots_raw = &gActorState_0074;
    const PlayerMoveControllerSlot *controller_slots = slots_raw;
    f32 zero_val;

    WorldEvt_Step_0055(actor->event_state_648, (s32)(uintptr_t)&controller_slots[actor->port_index_56c]);

    actor->move_speed_x_680 = 0.0f;
    actor->move_speed_z_684 = 0.0f;
    actor->horiz_speed_688 = 0.0f;
    actor->prev_vel_y_68c = 0.0f;
    actor->slot_690 = 1;
    actor->boost_fwd_694 = 0;
    actor->boost_strafe_698 = 0;
    actor->impulse_cooldown_69c = 0;
    actor->jump_cooldown_6a4 = 0;
    actor->bob_amp_704 = 0;
    actor->bob_freq_708 = 0;
    actor->slot_c80 = 0;

    actor->slot_6b8 = 0.0f;
    actor->slot_6bc = 0.0f;
    actor->slot_6c0 = 0.0f;
    actor->slot_6c4 = 0.0f;

    actor->slot_6d0 = 0.0f;
    actor->tilt_angle_6d4 = 0.0f;
    actor->lean_angle_6d8 = 0.0f;
    actor->view_rot_x_6dc = 0.0f;
    actor->view_rot_y_6e0 = 0.0f;
    actor->view_rot_z_6e4 = 0.0f;
    actor->eye_offset_x_6e8 = 0.0f;

    actor->slot_6ec = ActorSlot_Calc_0064(actor_raw);
    actor->eye_offset_z_6f0 = 0.0f;
    zero_val = actor->eye_offset_z_6f0;

    actor->slot_vec_6f4.x = zero_val;
    actor->slot_vec_6f4.y = zero_val;
    actor->slot_vec_6f4.z = zero_val;
    actor->slot_700 = PLAYER_MOVE_UNIT_SCALE;
    actor->slot_72c = zero_val;
    actor->slot_730 = PLAYER_MOVE_UNIT_SCALE;
    actor->saved_pos_6a8 = actor->pos;
}

s32 PlayerMove_Get_0048(s32 actor_addr) {
    PlayerMoveActor *actor = (PlayerMoveActor *)(uintptr_t)(u32)actor_addr;
    void *item_table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = item_table_raw;
    s32 refilled = 0;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < PLAYER_MOVE_WEAPON_SLOT_COUNT; slot_idx++) {
        const PlayerMoveAmmoCapDesc *ammo_cap;
        s16 ammo_idx;
        s16 max_ammo;
        s16 cur_ammo;

        if (actor->weapon_unlocked_5ae[slot_idx] == 0) {
            continue;
        }

        ammo_cap = item_table[slot_idx]->ammo_cap_20;
        if (ammo_cap == NULL) {
            break;
        }

        ammo_idx = ammo_cap->ammo_index;
        max_ammo = ammo_cap->max_ammo;
        cur_ammo = actor->ammo_counts_590[ammo_idx];

        if (cur_ammo < max_ammo) {
            actor->ammo_counts_590[ammo_idx] = max_ammo;
            refilled = 1;
        }
    }

    return refilled;
}
