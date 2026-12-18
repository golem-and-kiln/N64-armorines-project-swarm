/* World event input processing, button remapping, decal dispatch, and visor state updates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/world_event_input_visor.h"

/* Signed square response curve preserving input sign. */
static f32 WorldEvt_SignedSquare(f32 value) {
    if (value < 0.0f) {
        return value * (-value);
    }
    return value * value;
}

/* Clamps a double-precision candidate value into [-1.0f, 1.0f]. */
static f32 WorldEvt_ClampUnit(f64 value) {
    if (value > 1.0) {
        return 1.0f;
    }
    if (value < -1.0) {
        return -1.0f;
    }
    return (f32)value;
}

void WorldEvt_Update_0053(void *actor_raw, s32 unused_param, u32 event_mask,
                          const void *entries_raw) {
    const WorldEvtActorPos *actor = actor_raw;
    const WorldEvtDecalEntry *entries = entries_raw;

    (void)unused_param;
    if (entries == NULL) {
        return;
    }

    while (entries->mask != 0U) {
        if ((event_mask & entries->mask) != 0U) {
            f32 scale = Math_Update_0064(WORLD_EVT_DECAL_SCALE_MIN, WORLD_EVT_DECAL_SCALE_MAX);
            AnimPose_Update_0177(actor_raw, actor->pos_x_bits, actor->pos_y_bits,
                                 actor->pos_z_bits, entries->decal_id, scale);
        }
        entries++;
    }
}

void WorldEvt_Calc_0054(void *input_state_raw, void *actor_raw) {
    WorldEvtInputState *state = input_state_raw;
    const WorldEvtActor *actor = actor_raw;
    const WorldEvtControlProfile *profile = actor->profile_570;
    const WorldEvtControllerState *controller = state->controller_10;
    const void *cam_timing_raw = kCameraTable_0008;
    const WorldEvtCameraTiming *cam_timing = cam_timing_raw;
    const void *map_table_raw = NULL;
    const WorldEvtButtonMapEntry *map_table;
    f32 sensitivity;
    f32 step_scale;
    u32 idx;
    u32 btns;

    sensitivity = ((f32)profile->sensitivity_2c * WORLD_EVT_SENSITIVITY_SCALE) - 1.0f;
    {
        f32 sens_factor = (f32)(((f64)sensitivity * WORLD_EVT_SENSITIVITY_WEIGHT) + 1.0);
        f32 damp_factor = 1.0f - (actor->slot_7a4 * WORLD_EVT_DAMPING_FACTOR);
        f64 dt_scaled = (f64)cam_timing->delta_time * ((f64)damp_factor * WORLD_EVT_STEP_GAIN);

        step_scale = (f32)((f64)sens_factor * dt_scaled);
    }

    switch (profile->scheme_2d) {
    case 1:
        map_table_raw = kWorldTable_0014;
        break;
    case 3:
        map_table_raw = kWorldTable_0015;
        break;
    case 4:
        map_table_raw = kWorldTable_0016;
        break;
    case 0:
    case 2:
    default:
        break;
    }

    map_table = map_table_raw;
    if (map_table != NULL) {
        for (idx = 0U; idx < WORLD_EVT_BTN_COUNT; idx++) {
            state->mapped_buttons_24[idx] = 0U;
        }
        while (map_table->src_mask != 0U) {
            u32 src_mask = map_table->src_mask;
            u32 dst_mask = map_table->dst_mask;

            for (idx = 0U; idx < WORLD_EVT_BTN_COUNT; idx++) {
                if ((controller->latched_buttons[idx] & src_mask) != 0U) {
                    state->mapped_buttons_24[idx] |= dst_mask;
                }
            }
            map_table++;
        }
    } else {
        for (idx = 0U; idx < WORLD_EVT_BTN_COUNT; idx++) {
            state->mapped_buttons_24[idx] = controller->latched_buttons[idx];
        }
    }

    btns = state->mapped_buttons_24[0];
    switch (profile->scheme_2d) {
    case 2:
    case 4:
        if ((btns & WORLD_EVT_BTN_RIGHT) != 0U) {
            f32 next_yaw = state->look_yaw_00 + step_scale;
            state->look_yaw_00 = ((f64)next_yaw > 1.0) ? 1.0f : next_yaw;
        } else if ((btns & WORLD_EVT_BTN_LEFT) != 0U) {
            f32 next_yaw = state->look_yaw_00 - step_scale;
            state->look_yaw_00 = ((f64)next_yaw < -1.0) ? -1.0f : next_yaw;
        } else {
            state->look_yaw_00 = 0.0f;
        }

        if ((btns & WORLD_EVT_BTN_HOLD_PITCH) == 0U) {
            if ((btns & WORLD_EVT_BTN_UP) != 0U) {
                f64 next_pitch = (f64)state->look_pitch_04 +
                                 ((f64)step_scale * WORLD_EVT_PITCH_STEP_WEIGHT);
                state->look_pitch_04 = (next_pitch > 1.0) ? 1.0f : (f32)next_pitch;
            } else if ((btns & WORLD_EVT_BTN_DOWN) != 0U) {
                f64 next_pitch = (f64)state->look_pitch_04 -
                                 ((f64)step_scale * WORLD_EVT_PITCH_STEP_WEIGHT);
                state->look_pitch_04 = (next_pitch < -1.0) ? -1.0f : (f32)next_pitch;
            } else if (profile->auto_center_2f != 0U) {
                f32 pitch = state->look_pitch_04;
                state->look_pitch_04 = pitch - (pitch * WORLD_EVT_PITCH_DECAY_RATE);
            }
        }

        state->move_x_08 = (f32)controller->latched_stick_x * WORLD_EVT_STICK_SCALE;
        state->move_y_0c = (f32)controller->latched_stick_y * WORLD_EVT_STICK_SCALE;
        break;

    case 0:
    case 1:
    case 3:
        if ((btns & WORLD_EVT_BTN_RIGHT) != 0U) {
            state->move_x_08 = 1.0f;
        } else if ((btns & WORLD_EVT_BTN_LEFT) != 0U) {
            state->move_x_08 = -1.0f;
        } else {
            state->move_x_08 = 0.0f;
        }

        if ((btns & WORLD_EVT_BTN_UP) != 0U) {
            state->move_y_0c = 1.0f;
        } else if ((btns & WORLD_EVT_BTN_DOWN) != 0U) {
            state->move_y_0c = -1.0f;
        } else {
            state->move_y_0c = 0.0f;
        }

        state->look_yaw_00 = (f32)controller->latched_stick_x * WORLD_EVT_STICK_SCALE;
        if (profile->auto_center_2f != 0U) {
            state->look_pitch_04 = (f32)controller->latched_stick_y * WORLD_EVT_STICK_SCALE;
        } else if (actor->lock_pitch_c80 == 0) {
            if (controller->latched_stick_y != 0) {
                state->look_pitch_04 += (step_scale * WORLD_EVT_STICK_SCALE) *
                                        (f32)controller->latched_stick_y;
            }
            state->look_pitch_04 = WorldEvt_ClampUnit((f64)state->look_pitch_04);
        }
        break;

    default:
        break;
    }

    if ((state->mapped_buttons_24[0] & WORLD_EVT_BTN_RESET_LOOK) != 0U) {
        state->look_yaw_00 = 0.0f;
        state->look_pitch_04 = 0.0f;
    }

    state->curved_move_x_1c = WorldEvt_SignedSquare(state->move_x_08);
    state->curved_yaw_14 = WorldEvt_SignedSquare(state->look_yaw_00);
    state->curved_move_y_20 = state->move_y_0c;
    state->curved_pitch_18 = state->look_pitch_04;
}

void WorldEvt_Step_0055(void *input_state_raw, s32 controller_addr) {
    WorldEvtInputState *state = input_state_raw;
    WorldEvtControllerState *controller = (WorldEvtControllerState *)(uintptr_t)(u32)controller_addr;
    u32 idx;

    state->look_yaw_00 = 0.0f;
    state->look_pitch_04 = 0.0f;
    state->move_x_08 = 0.0f;
    state->move_y_0c = 0.0f;
    state->controller_10 = controller;
    state->curved_yaw_14 = 0.0f;
    state->curved_pitch_18 = 0.0f;
    state->curved_move_x_1c = 0.0f;
    state->curved_move_y_20 = 0.0f;

    for (idx = 0U; idx < WORLD_EVT_BTN_COUNT; idx++) {
        state->mapped_buttons_24[idx] = 0U;
    }
}

s32 WorldEvt_Get_0056(s32 raw_buttons) {
    u32 buttons = (u32)raw_buttons;
    u32 remapped = buttons & ~WORLD_EVT_SWAP_MASK;

    if ((buttons & WORLD_EVT_SWAP_BIT_B_HI) != 0U) {
        remapped |= WORLD_EVT_SWAP_BIT_B_LO;
    }
    if ((buttons & WORLD_EVT_SWAP_BIT_B_LO) != 0U) {
        remapped |= WORLD_EVT_SWAP_BIT_B_HI;
    }
    if ((buttons & WORLD_EVT_SWAP_BIT_A_HI) != 0U) {
        remapped |= WORLD_EVT_SWAP_BIT_A_LO;
    }
    if ((buttons & WORLD_EVT_SWAP_BIT_A_LO) != 0U) {
        remapped |= WORLD_EVT_SWAP_BIT_A_HI;
    }

    return (s32)remapped;
}

void WorldEvt_Update_0057(void *visor_raw, void *actor_raw) {
    WorldEvtVisorState *visor = visor_raw;
    const WorldEvtActor *actor = actor_raw;
    const void *cam_timing_raw = kCameraTable_0008;
    const WorldEvtCameraTiming *cam_timing = cam_timing_raw;
    s32 target_id = visor->target_id_04;

    visor->slot_a8 = 0;
    visor->pos_x_ac = WORLD_EVT_VISOR_POS_X;
    visor->pos_y_b0 = WORLD_EVT_VISOR_POS_Y;
    visor->scale_x_90 = WORLD_EVT_VISOR_SCALE_X;
    visor->scale_y_94 = WORLD_EVT_VISOR_SCALE_Y;
    visor->alpha_98 = WORLD_EVT_VISOR_ALPHA;
    visor->angle_a0 = WORLD_EVT_VISOR_ANGLE_PI;

    if ((target_id != visor->active_id_00) && (visor->state_b4 == 0)) {
        s32 entry_index = RenderSet_Get_0010(gSceneRegistry, target_id);

        if (entry_index == -1) {
            visor->res_handle_08 = 0;
        } else {
            visor->res_handle_08 = RenderSet_Update_0035(gSceneRegistry, entry_index);
            visor->state_b4 = 1;
            visor->active_id_00 = visor->target_id_04;
            Hud_Update_0114(WORLD_EVT_VISOR_HUD_ID);
        }
    }

    switch (visor->state_b4) {
    case 0:
        gWorldState_0100 = 0;
        break;

    case 1:
        visor->timer_b8 += cam_timing->delta_time;
        if (WORLD_EVT_VISOR_FADE_DURATION_D <= (f64)visor->timer_b8) {
            visor->state_b4 = 2;
            visor->timer_b8 = WORLD_EVT_VISOR_FADE_DURATION;
        }
        visor->rot_9c = (f32)((1.0 - ((f64)visor->timer_b8 * WORLD_EVT_VISOR_INV_DURATION)) *
                              WORLD_EVT_VISOR_HALF_PI);
        break;

    case 2: {
        void *slot_raw = gRenderState_0108;
        const SwarmEntitySlot *slot = slot_raw;
        const WorldEvtActor *node = SwarmEntitySlot_GetFirstEntity(slot);

        while ((node != NULL) && (node->flags_7a0 != 0U) && (node->mode_8bc == 2)) {
            node = node->next_d10;
        }

        if ((node != NULL) || ((actor->flags_7a0 & WORLD_EVT_ACTOR_FLAG_VISOR_READY) == 0U) ||
            (SwarmContext_GetActiveMode() != 0U)) {
            gWorldState_0100 = 0;
        } else {
            gWorldState_0100 = 1;
        }
        break;
    }

    case 3:
        gWorldState_0100 = 0;
        if (actor->slot_7a4 == 0.0f) {
            visor->timer_b8 -= cam_timing->delta_time;
            if (visor->timer_b8 <= 0.0f) {
                visor->state_b4 = 0;
                visor->timer_b8 = 0.0f;
            }
        }
        visor->rot_9c = (f32)((1.0 - ((f64)visor->timer_b8 * WORLD_EVT_VISOR_INV_DURATION)) *
                              WORLD_EVT_VISOR_HALF_PI);
        break;

    default:
        break;
    }
}
