/*
 * Cutscene/cinema spline interpolation, shot-track sampling, screen fade/FOV
 * timeline evaluation, and anchored cinema camera pose updates.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/cinema_shot_timeline.h"

static f32 SwarmCinema_BitsToF32(s32 bits) {
    union {
        s32 bits;
        f32 value;
    } conv;

    conv.bits = bits;
    return conv.value;
}

static s32 SwarmCinema_F32ToBits(f32 value) {
    union {
        s32 bits;
        f32 value;
    } conv;

    conv.value = value;
    return conv.bits;
}

static Vec3f *SwarmCinema_SampleShotTrack(Vec3f *out_pos, f32 sample_time, s32 channel_index) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    SwarmOffsetTable *shot_list = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_SHOTS);
    SwarmOffsetTable *shot_table;
    const SwarmCinemaShotFlags *shot_flags;
    const SwarmCinemaKeyframe *keyframes = NULL;
    s32 keyframe_count = 0;
    s32 selected_shot = 0;
    s32 shot_idx;
    f32 shot_start = 0.0f;
    f32 shot_end = 0.0f;
    s32 hold_at_start;

    for (shot_idx = 0; shot_idx < (s32)shot_list->count; shot_idx++) {
        const SwarmCinemaTrack *track;

        shot_table = SwarmOffsetTable_GetEntry(shot_list, shot_idx);
        track = SwarmOffsetTable_GetEntry(shot_table, channel_index);
        selected_shot = shot_idx;
        keyframe_count = track->keyframe_count;
        keyframes = track->keyframes;
        shot_start = shot_end;
        shot_end = shot_start + keyframes[keyframe_count - 1].time;

        if ((selected_shot == 0) && (sample_time <= shot_start)) {
            break;
        }
        if ((selected_shot == ((s32)shot_list->count - 1)) && (shot_end < sample_time)) {
            break;
        }
        if ((shot_start <= sample_time) && (sample_time <= shot_end)) {
            break;
        }
    }

    shot_table = SwarmOffsetTable_GetEntry(shot_list, selected_shot);
    shot_flags = SwarmOffsetTable_GetEntry(shot_table, SWARM_CINEMA_CHANNEL_FLAGS);
    hold_at_start = (channel_index == SWARM_CINEMA_CHANNEL_EYE)
        ? shot_flags->hold_eye_at_start
        : shot_flags->hold_target_at_start;
    if (hold_at_start != 0) {
        sample_time = shot_start;
    }

    SwarmAi_Calc_0069(
        out_pos,
        (s32)(uintptr_t)keyframes,
        keyframe_count,
        SwarmCinema_F32ToBits(sample_time - shot_start)
    );
    return out_pos;
}

s32 SwarmAi_Calc_0069(void *out_pos_raw, s32 keyframes_addr, s32 keyframe_count, s32 sample_time_bits) {
    Vec3f *out_pos = out_pos_raw;
    const SwarmCinemaKeyframe *keyframes = (const SwarmCinemaKeyframe *)(uintptr_t)(u32)keyframes_addr;
    f32 sample_time = SwarmCinema_BitsToF32(sample_time_bits);
    Vec3f result;

    if (keyframe_count == 0) {
        result.x = 0.0f;
        result.y = 0.0f;
        result.z = 0.0f;
    } else if ((keyframe_count == 1) || (sample_time <= keyframes[0].time)) {
        result = keyframes[0].pos;
    } else if (keyframes[keyframe_count - 1].time <= sample_time) {
        result = keyframes[keyframe_count - 1].pos;
    } else {
        const SwarmCinemaKeyframe *seg_start = &keyframes[0];
        const SwarmCinemaKeyframe *seg_end = &keyframes[1];
        s32 seg_idx;
        s32 arc_idx;
        f32 prev_span = 0.0f;
        f32 curr_span = 0.0f;
        f32 next_span = 0.0f;
        f32 in_slope;
        f32 out_slope;
        f32 t0;
        f32 t1;
        f32 s0;
        f32 s1;
        f32 ds;
        f32 u;
        f32 u2;
        f32 u3;
        f32 target_arc;
        f32 arc_base;
        f32 arc_step;
        f32 step_sq;
        f32 interp_a;
        f32 interp_b;
        f32 coeff_a;
        f32 coeff_b;

        for (seg_idx = 0; seg_idx < (keyframe_count - 1); seg_idx++) {
            seg_start = &keyframes[seg_idx];
            seg_end = &keyframes[seg_idx + 1];
            if ((seg_start->time <= sample_time) && (sample_time < seg_end->time)) {
                break;
            }
        }

        if (seg_idx > 0) {
            prev_span = keyframes[seg_idx].arc_length - keyframes[seg_idx - 1].arc_length;
        }
        if (seg_idx < (keyframe_count - 1)) {
            curr_span = keyframes[seg_idx + 1].arc_length - keyframes[seg_idx].arc_length;
        }
        if (seg_idx < (keyframe_count - 2)) {
            next_span = keyframes[seg_idx + 2].arc_length - keyframes[seg_idx + 1].arc_length;
        }

        in_slope = (curr_span <= prev_span) ? curr_span : prev_span;
        out_slope = (next_span <= curr_span) ? next_span : curr_span;

        t0 = seg_start->time;
        t1 = seg_end->time;
        s0 = seg_start->arc_length;
        s1 = seg_end->arc_length;
        if (t0 != t1) {
            u = (sample_time - t0) / (t1 - t0);
        } else {
            u = 0.0f;
        }

        u2 = u * u;
        u3 = u2 * u;
        ds = s1 - s0;
        target_arc = (s0 * (1.0f - u)) +
                     (s1 * u) +
                     ((in_slope - ds) * ((u - (2.0f * u * u)) + u3)) +
                     ((out_slope - ds) * (u3 - u2));

        for (arc_idx = 0; arc_idx < (keyframe_count - 1); arc_idx++) {
            seg_start = &keyframes[arc_idx];
            seg_end = &keyframes[arc_idx + 1];
            if ((seg_start->arc_length <= target_arc) && (target_arc < seg_end->arc_length)) {
                break;
            }
        }

        arc_base = seg_start->arc_length;
        arc_step = seg_end->arc_length - arc_base;
        interp_b = 0.0f;
        if (arc_step != 0.0f) {
            interp_b = (target_arc - arc_base) / arc_step;
        }

        step_sq = arc_step * arc_step;
        interp_a = 1.0f - interp_b;
        coeff_b = (interp_b * interp_b * interp_b) - interp_b;
        coeff_a = (interp_a * interp_a * interp_a) - interp_a;

        result.x = (seg_start->pos.x * interp_a) +
                   (seg_end->pos.x * interp_b) +
                   (((seg_start->second_deriv.x * coeff_a) + (seg_end->second_deriv.x * coeff_b)) *
                    step_sq * SWARM_CINEMA_ONE_SIXTH_F);
        result.y = (seg_start->pos.y * interp_a) +
                   (seg_end->pos.y * interp_b) +
                   (((seg_start->second_deriv.y * coeff_a) + (seg_end->second_deriv.y * coeff_b)) *
                    step_sq * SWARM_CINEMA_ONE_SIXTH_F);
        result.z = (seg_start->pos.z * interp_a) +
                   (seg_end->pos.z * interp_b) +
                   (((seg_start->second_deriv.z * coeff_a) + (seg_end->second_deriv.z * coeff_b)) *
                    step_sq * SWARM_CINEMA_ONE_SIXTH_F);
    }

    *out_pos = result;
    return (s32)(uintptr_t)out_pos_raw;
}

void *SwarmAi_Update_0070(void *out_pos_raw, f32 sample_time) {
    Vec3f *out_pos = out_pos_raw;

    return SwarmCinema_SampleShotTrack(out_pos, sample_time, SWARM_CINEMA_CHANNEL_EYE);
}

void *SwarmAi_Update_0071(void *out_pos_raw, f32 sample_time) {
    Vec3f *out_pos = out_pos_raw;

    return SwarmCinema_SampleShotTrack(out_pos, sample_time, SWARM_CINEMA_CHANNEL_TARGET);
}

s32 SwarmAi_Update_0072(void *out_color_raw, s32 sample_time_bits) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    const SwarmCinemaFadeTable *fade_table = SwarmOffsetTable_GetEntry(
        config->track_table,
        SWARM_CINEMA_TABLE_TIMELINE
    );
    const SwarmCinemaFadeKey *keys = fade_table->keys;
    s32 key_count = fade_table->count;
    f32 sample_time = SwarmCinema_BitsToF32(sample_time_bits);
    Vec3f *out_color = out_color_raw;
    Vec3f result;

    if (key_count == 0) {
        result.x = 0.0f;
        result.y = 0.0f;
        result.z = 0.0f;
    } else if (sample_time <= keys[0].time) {
        result = keys[0].color;
    } else if (keys[key_count - 1].time <= sample_time) {
        result = keys[key_count - 1].color;
    } else {
        const SwarmCinemaFadeKey *key = keys;
        const SwarmCinemaFadeKey *prev_key;
        Vec3f prev_color;
        Vec3f next_color;
        f32 alpha;

        while (key->time < sample_time) {
            key++;
        }

        prev_key = key - 1;
        alpha = (sample_time - prev_key->time) / (key->time - prev_key->time);
        prev_color = prev_key->color;
        next_color = key->color;

        Math_Calc_0008(&prev_color, &prev_color, 1.0f - alpha);
        Math_Calc_0008(&next_color, &next_color, alpha);
        Math_Calc_0006(&result, &prev_color, &next_color);
    }

    *out_color = result;
    return (s32)(uintptr_t)out_color_raw;
}

f32 SwarmAi_Update_0073(f32 sample_time) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    const SwarmCinemaFadeTable *fade_table = SwarmOffsetTable_GetEntry(
        config->track_table,
        SWARM_CINEMA_TABLE_TIMELINE
    );
    const SwarmCinemaFadeKey *keys = fade_table->keys;
    s32 key_count = fade_table->count;
    f32 raw_weight;
    f32 remapped;

    if (key_count == 0) {
        raw_weight = 0.0f;
    } else if (sample_time <= keys[0].time) {
        raw_weight = keys[0].weight;
    } else if (keys[key_count - 1].time <= sample_time) {
        raw_weight = keys[key_count - 1].weight;
    } else {
        const SwarmCinemaFadeKey *key = keys;
        const SwarmCinemaFadeKey *prev_key;
        f32 alpha;

        while (key->time < sample_time) {
            key++;
        }

        prev_key = key - 1;
        alpha = (sample_time - prev_key->time) / (key->time - prev_key->time);
        raw_weight = (prev_key->weight * (1.0f - alpha)) + (key->weight * alpha);
    }

    remapped = (raw_weight * ((2.0f * SWARM_CINEMA_FADE_MARGIN_F) + 1.0f)) - SWARM_CINEMA_FADE_MARGIN_F;
    if (remapped > 1.0f) {
        remapped = 1.0f;
    }
    if (remapped < 0.0f) {
        remapped = 0.0f;
    }
    return remapped;
}

f32 SwarmAi_Update_0074(f32 sample_time) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    const SwarmCinemaFovTable *fov_table = SwarmOffsetTable_GetEntry(
        config->track_table,
        SWARM_CINEMA_TABLE_FOV
    );
    const SwarmCinemaFovKey *keys = fov_table->keys;
    s32 key_count = fov_table->count;
    const SwarmCinemaFovKey *key;
    const SwarmCinemaFovKey *prev_key;
    f32 u;
    f32 smooth;

    if (key_count == 0) {
        return SWARM_CINEMA_DEFAULT_FOV_F;
    }
    if (sample_time <= keys[0].time) {
        return keys[0].fov;
    }
    if (keys[key_count - 1].time <= sample_time) {
        return keys[key_count - 1].fov;
    }

    key = keys;
    while (key->time < sample_time) {
        key++;
    }

    prev_key = key - 1;
    u = (sample_time - prev_key->time) / (key->time - prev_key->time);
    smooth = (u * (u * 3.0f)) - (2.0f * u * u * u);
    return (prev_key->fov * (1.0f - smooth)) + (key->fov * smooth);
}

void SwarmAi_Update_0075(void *camera_raw) {
    void *config_raw = gEngineConfig;
    SwarmCinemaConfig *config = config_raw;
    SwarmCinemaCameraTarget *camera = camera_raw;
    f32 current_time;
    Vec3f eye_pos;
    Vec3f target_pos;
    Vec3f look_dir;
    f32 yaw;
    f32 pitch;

    if ((config->active_mode == 0U) || (CoreCmd_Calc_0019() == 0)) {
        return;
    }

    config_raw = gEngineConfig;
    config = config_raw;
    current_time = config->current_time;
    if ((current_time < config->range_min) || (config->range_max < current_time)) {
        return;
    }

    SwarmAi_Update_0070(&eye_pos, current_time);
    config_raw = gEngineConfig;
    config = config_raw;
    SwarmAi_Update_0071(&target_pos, config->current_time);

    Math_Calc_0008(&eye_pos, &eye_pos, SWARM_CINEMA_WORLD_SCALE_F);
    Math_Calc_0008(&target_pos, &target_pos, SWARM_CINEMA_WORLD_SCALE_F);

    camera->yaw_28 = 0.0f;
    Math_Calc_0007(&look_dir, &target_pos, &eye_pos);

    config_raw = gEngineConfig;
    config = config_raw;
    if ((((config->anchor_flags_74 & SWARM_CINEMA_ANCHOR_ACTOR_FLAG) != 0U) &&
         (config->anchor_actor_18 != NULL)) ||
        ((config->anchor_flags_74 & SWARM_CINEMA_ANCHOR_PLAYER_FLAG) != 0U)) {
        Matrix4f rot_mtx;
        Vec3f rotated_pos;

        if (((config->anchor_flags_74 & SWARM_CINEMA_ANCHOR_ACTOR_FLAG) != 0U) &&
            (config->anchor_actor_18 != NULL)) {
            config->anchor_origin_108 = config->anchor_actor_18->pos;
            config->anchor_yaw_114 = (f32)((f64)config->anchor_actor_18->yaw_5c + SWARM_CINEMA_HALF_PI_D);
        }

        if ((config->anchor_flags_74 & SWARM_CINEMA_ANCHOR_PLAYER_FLAG) != 0U) {
            void *player_slot_raw = gAnimState_0048;
            const SwarmCinemaPlayerSlot *player_slot = player_slot_raw;
            const SwarmCinemaAnchorActor *player_actor = player_slot->head;

            if (player_actor == NULL) {
                config->anchor_origin_108.x = 0.0f;
                config->anchor_origin_108.y = 0.0f;
                config->anchor_origin_108.z = 0.0f;
                config->anchor_yaw_114 = 0.0f;
            } else {
                config->anchor_origin_108 = player_actor->pos;
                config->anchor_yaw_114 = player_actor->yaw_5c;
            }
        }

        Math_Calc_0020(&rot_mtx);
        Math_Update_0030(
            &rot_mtx,
            SwarmCinema_F32ToBits(0.0f),
            SwarmCinema_F32ToBits(config->anchor_yaw_114),
            SwarmCinema_F32ToBits(0.0f)
        );
        Math_Calc_0022(&rot_mtx, &target_pos, &rotated_pos);
        target_pos = rotated_pos;
        Math_Calc_0022(&rot_mtx, &eye_pos, &rotated_pos);
        eye_pos = rotated_pos;
        Math_Calc_0006(&target_pos, &target_pos, &config->anchor_origin_108);
        Math_Calc_0006(&eye_pos, &eye_pos, &config->anchor_origin_108);
        Math_Calc_0007(&look_dir, &target_pos, &eye_pos);
    }

    yaw = Math_Update_0005(&look_dir);
    pitch = Math_Update_0017(&look_dir);
    camera->yaw_28 += yaw;
    camera->pitch_2c = -pitch;
    camera->pos_38 = eye_pos;
}
