/* Spawner dispatch wrappers and moving/dropping platform state, bobbing, pathing, and transform routines. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/moving_platform_pathing.h"

#define PLAYER_WEP_INVALID_ID            (-1)

#define PLAYER_WEP_ACTOR_FLAG_0100       0x00000100U
#define PLAYER_WEP_ACTOR_FLAG_2000       0x00002000U
#define PLAYER_WEP_ACTOR_FLAG_10000      0x00010000U

#define PLAYER_WEP_BASE_FLAG_CLEAR_2K    0x00000004U

#define PLAYER_WEP_STATE_FLAG_10000      0x00010000U
#define PLAYER_WEP_STATE_FLAG_20000      0x00020000U
#define PLAYER_WEP_RUNTIME_FLAG_PAUSE    0x00000400U

#define PLAYER_WEP_CFG_FLAG_4000         0x00004000U
#define PLAYER_WEP_CFG_FLAG_10000        0x00010000U
#define PLAYER_WEP_CFG_FLAG_SINK         0x00400000U
#define PLAYER_WEP_CFG_FLAG_DROP         0x00800000U
#define PLAYER_WEP_CFG_FLAG_DROP_ANY     0x00C00000U
#define PLAYER_WEP_CFG_FLAG_SHAKE        0x01000000U
#define PLAYER_WEP_CFG_FLAG_CLEAR_2K     0x02000000U
#define PLAYER_WEP_CFG_FLAG_HOLD_ACTIVE  0x04000000U
#define PLAYER_WEP_CFG_FLAG_HOLD_DOWN    0x08000000U
#define PLAYER_WEP_CFG_FLAG_RISE_UNSET   0x10000000U

#define PLAYER_WEP_NODE_FLAG_BLEND       0x0002U
#define PLAYER_WEP_NODE_FLAG_PITCH       0x0004U
#define PLAYER_WEP_NODE_FLAG_YAW         0x0008U
#define PLAYER_WEP_NODE_FLAG_ROLL        0x0010U

#define PLAYER_WEP_SUBSTATE_IDLE         0
#define PLAYER_WEP_SUBSTATE_SINK         1
#define PLAYER_WEP_SUBSTATE_RISE         2
#define PLAYER_WEP_SUBSTATE_SHAKE        3
#define PLAYER_WEP_SUBSTATE_DROP         4

#define PLAYER_WEP_STATE_PATH_FOLLOW     4

#define PLAYER_WEP_BOB_MODE_SINE         0U
#define PLAYER_WEP_BOB_MODE_HARMONIC     1U

#define PLAYER_WEP_ROT_MODE_LERP         0U
#define PLAYER_WEP_ROT_MODE_SPIN_GATED   1U
#define PLAYER_WEP_ROT_MODE_SPIN_ALWAYS  2U

#define PLAYER_WEP_ANIM_ID_DEFAULT       0x526C
#define PLAYER_WEP_ANIM_ID_ACTIVE        0x5276
#define PLAYER_WEP_ANIM_ID_SHAKE         0x5280
#define PLAYER_WEP_ANIM_ID_DROP          0x528A
#define PLAYER_WEP_ANIM_ID_SINK_RISE     0x5294

#define PLAYER_WEP_SHAKE_MIN             (-0.5119999647140503f)
#define PLAYER_WEP_SHAKE_MAX             0.5119999647140503f
#define PLAYER_WEP_SHAKE_DURATION        45.0f
#define PLAYER_WEP_PROGRESS_MAX          1.0f
#define PLAYER_WEP_HARMONIC_WEIGHT       0.25
#define PLAYER_WEP_HARMONIC_FREQ_1       1.1
#define PLAYER_WEP_HARMONIC_FREQ_2       1.2
#define PLAYER_WEP_HARMONIC_FREQ_3       1.3
#define PLAYER_WEP_SPIN_STEP             0.06666666666666667
#define PLAYER_WEP_MIN_RADIUS_SCALE      0.5f
#define PLAYER_WEP_ARRIVE_RADIUS_SCALE   10.239999771118164f
#define PLAYER_WEP_BLEND_MAX             1.0f
#define PLAYER_WEP_TURN_YAW_RATE         10.0f
#define PLAYER_WEP_DEG_TO_RAD            0.01745329424738884f
#define PLAYER_WEP_ANGLE_LERP            0.10000000149011612f
#define PLAYER_WEP_TWO_PI                6.283185958862305f
#define PLAYER_WEP_WORLD_POS_CLAMP       20000.0f

static void *PlayerWep_AddrToPtr(u32 addr) {
    union {
        uintptr_t raw;
        void *ptr;
    } cvt;

    cvt.raw = (uintptr_t)addr;
    return cvt.ptr;
}

static s32 PlayerWep_FloatToBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void PlayerWep_UpdateDropOffset(
    const PlayerWepActionConfig *config,
    PlayerWepPlatformState *state
) {
    if (config->drop_duration_5c > 0.0f) {
        f32 eased = AnimPose_Update_0100(state->sub_timer_44 / config->drop_duration_5c);

        state->shake_offset_120.y = -config->drop_depth_58 * eased;
    } else {
        state->shake_offset_120.y = -config->drop_depth_58;
    }
}

void PlayerWep_Update_0129(void *render_slot_raw) {
    const PlayerWepRenderSlot *render_slot = render_slot_raw;

    RenderSet_Update_0020(gSceneRegistry, (s32)render_slot->group_index, (s32)render_slot->bit_index, 1);
}

void PlayerWep_Update_0130(s32 actor_addr) {
    void *actor_raw = PlayerWep_AddrToPtr((u32)actor_addr);

    WorldGrid_Update_0013(gSceneRegistry, actor_raw, 0U);
}

void PlayerWep_Update_0131(void *render_slot_raw) {
    const PlayerWepRenderSlot *render_slot = render_slot_raw;

    RenderSet_Update_0020(gSceneRegistry, (s32)render_slot->group_index, (s32)render_slot->bit_index, 0);
}

void PlayerWep_Update_0132(
    void *actor_raw,
    void *state_raw,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 sector_addr,
    s32 item_id
) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepSpawnerState *state = state_raw;
    s32 spawned = Anim_Update_0033(
        &gPlayerState_0106,
        (s32)(uintptr_t)&state->active_count_11c,
        item_id,
        actor->vel_18.x,
        PlayerWep_FloatToBits(actor->vel_18.y),
        PlayerWep_FloatToBits(actor->vel_18.z),
        pos_x_bits,
        pos_y_bits,
        pos_z_bits,
        sector_addr,
        0.0f
    );

    if (spawned != 0) {
        state->remaining_120 -= 1;
    }
}

void PlayerWep_Update_0133(
    void *actor_raw,
    void *state_raw,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 scale_x_bits,
    s32 scale_y_bits,
    s32 scale_z_bits,
    s32 sector_addr,
    s32 span_id,
    s32 table_entry_addr
) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepSpawnerState *state = state_raw;
    s32 spawned = Anim_Update_0045(
        &gRenderState_0105,
        span_id,
        0,
        table_entry_addr,
        (s32)actor->life_param_1e9,
        sector_addr,
        pos_x_bits,
        pos_y_bits,
        pos_z_bits,
        actor->yaw_5c,
        PlayerWep_FloatToBits(actor->vel_18.x),
        PlayerWep_FloatToBits(actor->vel_18.y),
        PlayerWep_FloatToBits(actor->vel_18.z),
        scale_x_bits,
        scale_y_bits,
        scale_z_bits,
        &state->active_count_11c
    );

    if (spawned != 0) {
        state->remaining_120 -= 1;
    }
}

/* Note: the binary appends an unsplit leaf pickup-ID predicate right after this function's return. */
void PlayerWep_Update_0134(
    void *actor_raw,
    void *state_raw,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 sector_addr,
    s32 fx_group_id
) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepSpawnerState *state = state_raw;
    s32 spawned_count = RenderDl_Dispatch_0014(
        &gAnimState_0040,
        actor_raw,
        (s32)(uintptr_t)actor_raw,
        (s32)(uintptr_t)&state->active_count_11c,
        0,
        fx_group_id,
        PlayerWep_FloatToBits(actor->vel_18.x),
        PlayerWep_FloatToBits(actor->vel_18.y),
        PlayerWep_FloatToBits(actor->vel_18.z),
        PlayerWep_FloatToBits(actor->orient_4c.x),
        PlayerWep_FloatToBits(actor->orient_4c.y),
        PlayerWep_FloatToBits(actor->orient_4c.z),
        PlayerWep_FloatToBits(actor->orient_4c.w),
        pos_x_bits,
        pos_y_bits,
        pos_z_bits,
        sector_addr,
        PLAYER_WEP_INVALID_ID,
        0
    );

    state->remaining_120 -= spawned_count;
}

s32 PlayerWep_Dispatch_0135(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepPlatformState *state = state_raw;
    const PlayerWepActionConfig *config = &actor->desc->config;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;
    s8 prev_sub_state = state->sub_state_37;

    switch (prev_sub_state) {
    case PLAYER_WEP_SUBSTATE_IDLE: {
        u32 flags = config->flags_24;

        if ((flags & PLAYER_WEP_CFG_FLAG_DROP_ANY) == 0U) {
            break;
        }
        if ((flags & PLAYER_WEP_CFG_FLAG_HOLD_ACTIVE) != 0U) {
            if ((state->state_flags & PLAYER_WEP_STATE_FLAG_20000) == 0U) {
                state->drop_timer_11c = 0.0f;
                break;
            }
            state->drop_timer_11c += timing->frame_step;
        } else if (state->drop_timer_11c > 0.0f ||
                   (state->state_flags & PLAYER_WEP_STATE_FLAG_10000) != 0U) {
            state->drop_timer_11c += timing->frame_step;
        }

        if (config->drop_delay_54 <= state->drop_timer_11c) {
            state->sub_timer_44 = 0.0f;
            flags = config->flags_24;
            if ((flags & PLAYER_WEP_CFG_FLAG_SHAKE) != 0U) {
                state->sub_state_37 = PLAYER_WEP_SUBSTATE_SHAKE;
            } else if ((flags & PLAYER_WEP_CFG_FLAG_SINK) != 0U) {
                state->sub_state_37 = PLAYER_WEP_SUBSTATE_SINK;
            } else if ((flags & PLAYER_WEP_CFG_FLAG_DROP) != 0U) {
                state->sub_state_37 = PLAYER_WEP_SUBSTATE_DROP;
            }
        }
        break;
    }

    case PLAYER_WEP_SUBSTATE_SHAKE: {
        state->shake_offset_120.x = Math_Update_0064(PLAYER_WEP_SHAKE_MIN, PLAYER_WEP_SHAKE_MAX);
        state->shake_offset_120.y = Math_Update_0064(PLAYER_WEP_SHAKE_MIN, PLAYER_WEP_SHAKE_MAX);
        state->shake_offset_120.z = Math_Update_0064(PLAYER_WEP_SHAKE_MIN, PLAYER_WEP_SHAKE_MAX);
        state->sub_timer_44 += timing->frame_step;
        if (state->sub_timer_44 > PLAYER_WEP_SHAKE_DURATION) {
            u32 flags = config->flags_24;

            state->sub_timer_44 = 0.0f;
            if ((flags & PLAYER_WEP_CFG_FLAG_SINK) != 0U) {
                state->sub_state_37 = PLAYER_WEP_SUBSTATE_SINK;
            } else if ((flags & PLAYER_WEP_CFG_FLAG_DROP) != 0U) {
                state->sub_state_37 = PLAYER_WEP_SUBSTATE_DROP;
            }
        }
        break;
    }

    case PLAYER_WEP_SUBSTATE_SINK: {
        if (state->sub_timer_44 < config->drop_duration_5c) {
            state->sub_timer_44 += timing->frame_step;
        } else if ((config->flags_24 & PLAYER_WEP_CFG_FLAG_CLEAR_2K) != 0U) {
            actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_2000;
        } else {
            s32 can_return = 1;

            state->sub_timer_44 = config->drop_duration_5c;
            if ((config->flags_24 & PLAYER_WEP_CFG_FLAG_HOLD_DOWN) != 0U &&
                (state->state_flags & PLAYER_WEP_STATE_FLAG_20000) == 0U) {
                can_return = 0;
            } else if ((config->flags_24 & PLAYER_WEP_CFG_FLAG_RISE_UNSET) != 0U) {
                can_return = ((state->state_flags & PLAYER_WEP_STATE_FLAG_20000) == 0U) ? 1 : 0;
            }

            if (can_return != 0) {
                state->sub_state_37 = PLAYER_WEP_SUBSTATE_RISE;
            }
        }
        PlayerWep_UpdateDropOffset(config, state);
        break;
    }

    case PLAYER_WEP_SUBSTATE_RISE: {
        if (state->sub_timer_44 > 0.0f) {
            state->sub_timer_44 -= timing->frame_step;
        } else {
            state->sub_state_37 = PLAYER_WEP_SUBSTATE_IDLE;
            state->drop_timer_11c = 0.0f;
        }
        PlayerWep_UpdateDropOffset(config, state);
        break;
    }

    case PLAYER_WEP_SUBSTATE_DROP: {
        if (state->sub_timer_44 < config->drop_duration_5c) {
            state->sub_timer_44 += timing->frame_step;
        }
        PlayerWep_UpdateDropOffset(config, state);
        if ((config->flags_24 & PLAYER_WEP_CFG_FLAG_CLEAR_2K) != 0U) {
            actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_2000;
        }
        break;
    }

    default:
        break;
    }

    if (prev_sub_state != state->sub_state_37) {
        state->anim_dirty_35 = -1;
    }
    return (s32)state->sub_state_37;
}

f32 PlayerWep_Update_0136(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepPlatformState *state = state_raw;
    const PlayerWepActionConfig *config = &actor->desc->config;
    f32 progress = state->progress_64;
    Vec3f end_pos;
    f32 result = 0.0f;

    if (progress < 0.0f) {
        progress = 0.0f;
    } else if (progress > PLAYER_WEP_PROGRESS_MAX) {
        progress = PLAYER_WEP_PROGRESS_MAX;
    }

    if (config->linear_flag_29 == 0U) {
        progress = AnimPose_Update_0100(progress);
    }

    end_pos = state->origin_pos_a4;
    end_pos.y += config->height_offset_2c;
    if (config->mode_04 != 0U) {
        end_pos.x += config->horiz_dist_30 * sinf(config->horiz_angle_34);
        end_pos.z += config->horiz_dist_30 * cosf(config->horiz_angle_34);
    }

    Math_Calc_0009(&state->target_pos_54, progress, &state->origin_pos_a4, &end_pos);

    switch (config->bob_mode_28) {
    case PLAYER_WEP_BOB_MODE_SINE:
        state->target_pos_54.y += config->bob_amp_44 * sinf(state->bob_phase_134);
        break;

    case PLAYER_WEP_BOB_MODE_HARMONIC: {
        f32 phase = state->bob_phase_134;
        f64 phase_d = (f64)phase;
        f64 amp_d = (f64)config->bob_amp_44;
        f64 y_pos = (f64)state->target_pos_54.y;

        y_pos = (f64)(f32)(y_pos + amp_d * ((f64)sinf(phase) * PLAYER_WEP_HARMONIC_WEIGHT));
        y_pos = (f64)(f32)(y_pos + amp_d * ((f64)sinf((f32)(phase_d * PLAYER_WEP_HARMONIC_FREQ_1)) * PLAYER_WEP_HARMONIC_WEIGHT));
        y_pos = (f64)(f32)(y_pos + amp_d * ((f64)sinf((f32)(phase_d * PLAYER_WEP_HARMONIC_FREQ_2)) * PLAYER_WEP_HARMONIC_WEIGHT));
        state->target_pos_54.y = (f32)(y_pos + amp_d * ((f64)sinf((f32)(phase_d * PLAYER_WEP_HARMONIC_FREQ_3)) * PLAYER_WEP_HARMONIC_WEIGHT));
        break;
    }

    default:
        break;
    }

    state->target_pos_54.x += state->shake_offset_120.x;
    state->target_pos_54.y += state->shake_offset_120.y;
    state->target_pos_54.z += state->shake_offset_120.z;

    switch (config->rot_mode_2a) {
    case PLAYER_WEP_ROT_MODE_LERP: {
        f32 base_yaw = state->base_yaw_a0;

        actor->yaw_5c = base_yaw + (progress * ((base_yaw + config->yaw_delta_3c) - base_yaw));
        break;
    }

    case PLAYER_WEP_ROT_MODE_SPIN_GATED:
        if ((state->flags_3c & PLAYER_WEP_RUNTIME_FLAG_PAUSE) != 0U) {
            break;
        }
        actor->yaw_5c = (f32)((f64)actor->yaw_5c + ((f64)config->yaw_delta_3c * PLAYER_WEP_SPIN_STEP));
        break;

    case PLAYER_WEP_ROT_MODE_SPIN_ALWAYS:
        actor->yaw_5c = (f32)((f64)actor->yaw_5c + ((f64)config->yaw_delta_3c * PLAYER_WEP_SPIN_STEP));
        break;

    default:
        break;
    }

    if (config->mode_04 == 0U) {
        f32 floor_y = ActorFx_Update_0027(actor->sector_10, actor->pos_04.x, actor->pos_04.z);

        result = ActorFx_Update_0044(actor->sector_10, (floor_y + state->target_pos_54.y) - actor->pos_04.y);
    }

    return result;
}

void PlayerWep_Update_0137(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepPlatformState *state = state_raw;
    u32 config_flags = actor->desc->config.flags_24;
    s32 can_move = 1;
    void *node_raw;
    const PlayerWepPathNode *node;
    Vec3f node_pos;
    Vec3f to_node;
    Vec3f steer_dir;
    f32 dist;
    f32 move_speed;
    f32 arrive_radius;
    f32 min_radius;
    f32 turn_rate;

    if ((config_flags & PLAYER_WEP_CFG_FLAG_10000) != 0U) {
        can_move = ((state->state_flags & PLAYER_WEP_STATE_FLAG_20000) == 0U) ? 1 : 0;
    }
    if ((config_flags & PLAYER_WEP_CFG_FLAG_4000) != 0U &&
        (state->state_flags & PLAYER_WEP_STATE_FLAG_20000) == 0U) {
        can_move = 0;
    }
    if (can_move == 0) {
        return;
    }

    node_raw = SwarmCommand_Dispatch(&state->path_cmd_98);
    node = node_raw;
    node_pos = node->pos_00;
    Math_Calc_0007(&to_node, &node_pos, &actor->pos_04);

    move_speed = node->speed_24;
    min_radius = move_speed * PLAYER_WEP_MIN_RADIUS_SCALE;
    arrive_radius = node->radius_1c;
    turn_rate = node->turn_rate_20;
    dist = sqrtf((to_node.x * to_node.x) + (to_node.y * to_node.y) + (to_node.z * to_node.z));
    if (arrive_radius < min_radius) {
        arrive_radius = min_radius;
    }

    CoreCmd_Update_0044(&state->path_cmd_98);
    if (dist <= arrive_radius * PLAYER_WEP_ARRIVE_RADIUS_SCALE) {
        state->blend_t_144 = 0.0f;
        CoreCmd_Update_0042(&state->path_cmd_98);
        state->move_dir_138 = state->blend_dir_148;
        return;
    }

    if ((node->flags_14 & PLAYER_WEP_NODE_FLAG_BLEND) != 0U) {
        if (state->blend_t_144 <= 0.0f) {
            state->blend_t_144 = turn_rate;
        } else {
            f32 next_blend = state->blend_t_144 + turn_rate;

            if (next_blend > PLAYER_WEP_BLEND_MAX) {
                next_blend = PLAYER_WEP_BLEND_MAX;
            }
            state->blend_t_144 = next_blend;
        }

        Math_Calc_0007(&steer_dir, node_raw, &actor->pos_04);
        Math_Update_0011(&steer_dir);
        steer_dir.x = state->move_dir_138.x + (state->blend_t_144 * (steer_dir.x - state->move_dir_138.x));
        steer_dir.y = state->move_dir_138.y + (state->blend_t_144 * (steer_dir.y - state->move_dir_138.y));
        steer_dir.z = state->move_dir_138.z + (state->blend_t_144 * (steer_dir.z - state->move_dir_138.z));
        Math_Update_0011(&steer_dir);

        if (PLAYER_WEP_BLEND_MAX <= state->blend_t_144) {
            state->move_dir_138 = steer_dir;
        }
        state->blend_dir_148 = steer_dir;
    } else {
        Math_Update_0011(&to_node);
        steer_dir.x = state->move_dir_138.x + (turn_rate * (to_node.x - state->move_dir_138.x));
        steer_dir.y = state->move_dir_138.y + (turn_rate * (to_node.y - state->move_dir_138.y));
        steer_dir.z = state->move_dir_138.z + (turn_rate * (to_node.z - state->move_dir_138.z));
        Math_Update_0011(&steer_dir);
        state->move_dir_138 = steer_dir;
    }

    state->target_pos_54.x = actor->pos_04.x + (steer_dir.x * move_speed);
    state->target_pos_54.y = actor->pos_04.y + (steer_dir.y * move_speed);
    state->target_pos_54.z = actor->pos_04.z + (steer_dir.z * move_speed);

    if ((node->flags_14 & PLAYER_WEP_NODE_FLAG_YAW) != 0U) {
        actor->yaw_5c += ((node->target_yaw_deg_10 * PLAYER_WEP_DEG_TO_RAD) - actor->yaw_5c) * PLAYER_WEP_ANGLE_LERP;
    } else {
        f32 target_yaw = WorldEvt_Update_0039(
            actor_raw,
            state->target_pos_54.x,
            state->target_pos_54.y,
            state->target_pos_54.z
        );

        WorldEvt_Update_0031(actor_raw, state_raw, PLAYER_WEP_TURN_YAW_RATE, target_yaw);
    }

    if ((node->flags_14 & PLAYER_WEP_NODE_FLAG_PITCH) != 0U) {
        state->pitch_12c += ((node->target_pitch_deg_28 * PLAYER_WEP_DEG_TO_RAD) - state->pitch_12c) * PLAYER_WEP_ANGLE_LERP;
    }
    if ((node->flags_14 & PLAYER_WEP_NODE_FLAG_ROLL) != 0U) {
        state->roll_130 += ((node->target_roll_deg_2c * PLAYER_WEP_DEG_TO_RAD) - state->roll_130) * PLAYER_WEP_ANGLE_LERP;
    }
}

void PlayerWep_Stub_0138(void) {
}

s32 PlayerWep_Get_0139(void *actor_raw, void *state_raw) {
    const PlayerWepPlatformState *state = state_raw;

    (void)actor_raw;

    switch (state->sub_state_37) {
    case PLAYER_WEP_SUBSTATE_IDLE:
        if (state->state_34 == 1 || state->state_34 == 3) {
            return PLAYER_WEP_ANIM_ID_ACTIVE;
        }
        return PLAYER_WEP_ANIM_ID_DEFAULT;

    case PLAYER_WEP_SUBSTATE_SINK:
    case PLAYER_WEP_SUBSTATE_RISE:
        return PLAYER_WEP_ANIM_ID_SINK_RISE;

    case PLAYER_WEP_SUBSTATE_SHAKE:
        return PLAYER_WEP_ANIM_ID_SHAKE;

    case PLAYER_WEP_SUBSTATE_DROP:
        return PLAYER_WEP_ANIM_ID_DROP;

    default:
        return PLAYER_WEP_ANIM_ID_DEFAULT;
    }
}

void PlayerWep_Update_0140(s32 actor_addr) {
    void *actor_raw = PlayerWep_AddrToPtr((u32)actor_addr);

    WorldGrid_Update_0014(gSceneRegistry, actor_raw);
}

void PlayerWep_Calc_0141(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepPlatformState *state = state_raw;
    const PlayerWepActionConfig *config = &actor->desc->config;

    state->state_table_2c = kPlayerTable_0098;
    state->update_fn_100 = PlayerWep_Update_0144;
    state->xform_fn_114 = PlayerWep_Update_0143;
    state->pitch_12c = 0.0f;
    state->roll_130 = 0.0f;
    state->drop_timer_11c = 0.0f;
    state->shake_offset_120.x = 0.0f;
    state->shake_offset_120.y = 0.0f;
    state->shake_offset_120.z = 0.0f;
    state->progress_64 = config->init_phase_40;
    state->move_dir_138.x = 0.0f;
    state->move_dir_138.y = 0.0f;
    state->move_dir_138.z = 0.0f;
    state->blend_t_144 = 0.0f;
    state->bob_phase_134 = config->init_phase_40 * PLAYER_WEP_TWO_PI;
    if ((config->flags_00 & PLAYER_WEP_BASE_FLAG_CLEAR_2K) != 0U) {
        actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_2000;
    }
}

void PlayerWep_Update_0142(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepPlatformState *state = state_raw;

    state->sub_state_37 = PLAYER_WEP_SUBSTATE_IDLE;
    WorldEvt_Update_0016(actor_raw, state_raw, 0U);
    if (WorldGrid_Update_0014(gSceneRegistry, actor_raw) == 0) {
        actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_0100;
    }
}

void PlayerWep_Update_0143(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    const PlayerWepPlatformState *state = state_raw;
    Matrix4f rot_mtx;

    Math_Update_0041(&rot_mtx, PlayerWep_FloatToBits(state->roll_130));
    Math_Update_0043(&rot_mtx, PlayerWep_FloatToBits(state->pitch_12c));
    Math_Update_0045(&rot_mtx, PlayerWep_FloatToBits(actor->yaw_5c));
    Math_Calc_0031(&actor->world_mtx_64, &rot_mtx);
    Math_Calc_0037(&actor->world_mtx_64, actor->scale_40.x, actor->scale_40.y, actor->scale_40.z);
    Math_Update_0016(&actor->pos_04, PLAYER_WEP_WORLD_POS_CLAMP);
    Math_Calc_0036(&actor->world_mtx_64, actor->pos_04.x, actor->pos_04.y, actor->pos_04.z);
    Math_Calc_0048(&actor->world_mtx_64);
}

void PlayerWep_Update_0144(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepPlatformState *state = state_raw;
    const PlayerWepActionConfig *config = &actor->desc->config;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;

    if (WorldGrid_Update_0014(gSceneRegistry, actor_raw) == 0) {
        actor->status_flags &= ~(PLAYER_WEP_ACTOR_FLAG_10000 | PLAYER_WEP_ACTOR_FLAG_0100);
        return;
    }

    actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_10000;
    if (state->cur_state_30 != NULL && state->cur_state_30->on_update != NULL) {
        state->cur_state_30->on_update(actor_raw, state_raw);
    }

    state->bob_phase_134 += config->bob_freq_48 * timing->frame_step;
    PlayerWep_Dispatch_0135(actor_raw, state_raw);
    if (state->state_34 != PLAYER_WEP_STATE_PATH_FOLLOW) {
        PlayerWep_Update_0136(actor_raw, state_raw);
    }
}
