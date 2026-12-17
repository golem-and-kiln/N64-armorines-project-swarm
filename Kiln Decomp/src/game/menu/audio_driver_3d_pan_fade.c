/* Audio driver fade wrappers, channel lookup and weighted sound selection, and 3D pitch, volume, and stereo pan updates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/audio_driver_3d_pan_fade.h"

/* Pitch ratio lookup table mapping [-6000, +1200] cents in 60-cent steps to [0.0313, 2.0]. */
static const f32 kHudPitchRatioTable[121] = {
    0.0313f, 0.0324f, 0.0335f, 0.0347f, 0.0359f,
    0.0372f, 0.0385f, 0.0398f, 0.0412f, 0.0427f,
    0.0442f, 0.0458f, 0.0474f, 0.049f, 0.0508f,
    0.0526f, 0.0544f, 0.0563f, 0.0583f, 0.0604f,
    0.0625f, 0.0647f, 0.067f, 0.0693f, 0.0718f,
    0.0743f, 0.0769f, 0.0797f, 0.0825f, 0.0854f,
    0.0884f, 0.0915f, 0.0947f, 0.0981f, 0.1015f,
    0.1051f, 0.1088f, 0.1127f, 0.1166f, 0.1207f,
    0.125f, 0.129f, 0.134f, 0.139f, 0.144f,
    0.149f, 0.154f, 0.159f, 0.165f, 0.171f,
    0.177f, 0.183f, 0.189f, 0.196f, 0.203f,
    0.21f, 0.218f, 0.225f, 0.233f, 0.241f,
    0.25f, 0.259f, 0.268f, 0.277f, 0.287f,
    0.297f, 0.308f, 0.319f, 0.33f, 0.342f,
    0.354f, 0.366f, 0.379f, 0.392f, 0.41f,
    0.42f, 0.435f, 0.451f, 0.467f, 0.483f,
    0.5f, 0.518f, 0.536f, 0.555f, 0.574f,
    0.595f, 0.616f, 0.637f, 0.66f, 0.683f,
    0.707f, 0.732f, 0.758f, 0.785f, 0.812f,
    0.841f, 0.871f, 0.901f, 0.933f, 0.966f,
    1.0f, 1.04f, 1.07f, 1.11f, 1.15f,
    1.2f, 1.23f, 1.28f, 1.32f, 1.37f,
    1.41f, 1.46f, 1.52f, 1.57f, 1.63f,
    1.68f, 1.74f, 1.8f, 1.87f, 1.93f,
    2.0f,
};

/* Linearly interpolates a pitch ratio from kHudPitchRatioTable given cents in [-6000, +1200]. */
static f32 Hud_LookupPitchRatio(f32 pitch_cents) {
    f32 scaled = (pitch_cents + HUD_AUDIO_PITCH_CENTS_OFFSET) * HUD_AUDIO_PITCH_CENTS_INV_STEP;
    s16 index = (s16)(s32)scaled;
    f32 index_f = (f32)index;

    if (index_f != scaled) {
        f32 base_ratio = kHudPitchRatioTable[index];
        s16 next_index = (s16)(index + 1);

        return base_ratio + ((scaled - index_f) * (kHudPitchRatioTable[next_index] - base_ratio));
    }
    return kHudPitchRatioTable[index];
}

/* Evaluates the 3D distance attenuation curve for a channel relative to the active listener. */
static f32 Hud_EvalDistanceAtten(const HudAudioChannelSlot *channel, f32 max_dist_sq) {
    const HudAudioListener *listener = channel->driver->listener_2d30;
    f32 dx = channel->position.x - listener->position.x;
    f32 dy = channel->position.y - listener->position.y;
    f32 dz = channel->position.z - listener->position.z;
    f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
    f32 atten;

    if (dist_sq < max_dist_sq) {
        atten = (f32)(1.0 - (f64)(dist_sq / max_dist_sq));
    } else {
        atten = 0.0f;
    }

    switch (channel->falloff_mode) {
    case HUD_AUDIO_FALLOFF_LINEAR:
        return atten;
    case HUD_AUDIO_FALLOFF_STEEP:
        atten *= atten;
        atten *= atten;
        return atten * atten;
    case HUD_AUDIO_FALLOFF_QUADRATIC:
        return atten * atten;
    default:
        return 0.0f;
    }
}

/* Marks a channel slot as stopping and dispatches a synth stop event if not started on the current frame. */
static void Hud_StopAudioChannel(HudAudioChannelSlot *slot) {
    HudAudioDriver *driver = slot->driver;

    slot->stop_requested = 1;
    slot->follow_position = NULL;
    if (slot->start_frame != driver->frame_counter) {
        void *player_raw = driver->synth_player;
        SwarmTaskControl *task_ctrl = player_raw;

        SwarmTaskControl_SetStateCode(task_ctrl, driver->voice_ids[slot->channel_index]);
        if (AudioSynth_Get_0059(player_raw) != 0) {
            SwarmTaskRunner *task_runner = player_raw;

            SwarmTaskRunner_DispatchStateEvent(task_runner);
        }
        slot->category_id = HUD_AUDIO_INVALID_ID;
    }
}

void Hud_Calc_0046(void *driver_raw, s32 scale_bits) {
    HudAudioDriver *driver = driver_raw;
    HudAudioFloatBits bits;
    f32 clamped;

    bits.bits = scale_bits;
    clamped = bits.value;
    if ((f64)clamped > 1.0) {
        clamped = 1.0f;
    } else if ((f64)clamped < 0.0) {
        clamped = 0.0f;
    }
    driver->scaled_level_2d34 = (s32)(clamped * HUD_AUDIO_LEVEL_MAX_STEPS);
}

void Hud_Update_0047(s32 driver_addr) {
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;

    Hud_Get_0103(driver->fade_controller);
}

void Hud_Update_0048(s32 driver_addr) {
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;

    Hud_Calc_0104(driver->fade_controller);
}

void Hud_Update_0049(s32 driver_addr) {
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;

    Hud_Get_0075((s32)(uintptr_t)&driver->channel_pool);
}

void Hud_Get_0050(void *table_raw) {
    HudAudioEntryTable *table = table_raw;
    s32 outer;

    for (outer = 0; outer < table->entry_count; outer++) {
        s32 inner;

        for (inner = outer + 1; inner < table->entry_count; inner++) {
            u32 candidate = table->entries[inner];
            u32 current = table->entries[outer];

            if (candidate < current) {
                table->entries[outer] = candidate;
                table->entries[inner] = current;
            }
        }
    }
}

s32 Hud_Get_0051(s32 driver_addr, s32 handle_id) {
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;
    s32 slot_idx;

    if (handle_id == HUD_AUDIO_INVALID_ID) {
        return HUD_AUDIO_INVALID_ID;
    }

    for (slot_idx = 0; slot_idx < HUD_AUDIO_TOTAL_CHANNEL_COUNT; slot_idx++) {
        if (driver->channel_pool.slots[slot_idx].handle_id == handle_id) {
            return slot_idx;
        }
    }
    return HUD_AUDIO_INVALID_ID;
}

s32 Hud_Update_0052(void *driver_raw, s16 group_id, s32 avoid_repeat) {
    HudAudioDriver *driver = driver_raw;
    s32 range_start;
    s32 range_end;
    s32 total_weight;
    s32 roll;
    s32 accum;
    s32 idx;
    s32 selected;

    if (driver->lookup_table_2cec == 0) {
        return HUD_AUDIO_INVALID_ID;
    }

    if (AnimPose_Get_0099(driver->lookup_param_2cf0, driver->lookup_table_2cec,
                          (u32)(s32)group_id, &range_start, &range_end) == 0) {
        return HUD_AUDIO_INVALID_ID;
    }

    if (range_start == range_end) {
        return range_start;
    }

    total_weight = 0;
    for (idx = range_start; idx <= range_end; idx++) {
        total_weight += driver->entry_weights_2cf4[idx] * HUD_AUDIO_WEIGHT_SCALE;
    }

    roll = Math_Update_0056() % total_weight;
    selected = range_start;
    accum = 0;
    while (selected < range_end) {
        accum += driver->entry_weights_2cf4[selected] * HUD_AUDIO_WEIGHT_SCALE;
        if (accum >= roll) {
            break;
        }
        selected++;
    }

    if (((s16)avoid_repeat != 0) && (selected == driver->last_selected_130)) {
        if (selected != range_end) {
            selected++;
        } else {
            selected--;
        }
    }

    return selected;
}

void Hud_Update_0053(void *driver_raw, s16 group_index) {
    HudAudioDriver *driver = driver_raw;
    SwarmOffsetTable *sub_table = SwarmOffsetTable_GetEntry(driver->offset_table_2ce4, group_index);

    (void)SwarmOffsetTable_GetEntry(sub_table, 0);
}

void Hud_Update_0054(void *driver_raw, s16 group_index) {
    HudAudioDriver *driver = driver_raw;
    SwarmOffsetTable *sub_table = SwarmOffsetTable_GetEntry(driver->offset_table_2ce4, group_index);

    (void)SwarmOffsetTable_GetEntry(sub_table, 1);
}

s32 Hud_Update_0055(void *driver_raw, void *sound_desc_raw, void *emitter_pos_raw,
                    s16 category_id, s32 param_a, s32 param_b, s32 param_c) {
    return Hud_Update_0017(driver_raw, sound_desc_raw, emitter_pos_raw,
                           category_id, param_a, param_b, param_c, 0);
}

void *Hud_Get_0056(void *driver_raw) {
    HudAudioDriver *driver = driver_raw;
    u32 is_allocating = (driver->skipped_channel_index != HUD_AUDIO_INVALID_ID) ? 1U : 0U;

    return (HudAudioOpaqueTag *)(uintptr_t)is_allocating;
}

s16 Hud_Update_0057(void *emitter_pos_raw, s32 listener_addr) {
    HudAudioListener *listener = (HudAudioListener *)(uintptr_t)listener_addr;
    Vec3f delta;
    Vec3f local_dir;
    Vec3f ref_forward;
    f32 pan_sin;

    if (listener == NULL) {
        return HUD_AUDIO_PAN_CENTER;
    }

    Math_Calc_0007(&delta, &listener->position, emitter_pos_raw);
    if (((delta.x * delta.x) + (delta.z * delta.z)) < HUD_AUDIO_PAN_MIN_DIST_SQ) {
        return HUD_AUDIO_PAN_CENTER;
    }

    Math_Calc_0026(&listener->orientation, &delta, &local_dir);
    local_dir.y = 0.0f;
    ref_forward.x = 0.0f;
    ref_forward.y = 0.0f;
    ref_forward.z = 1.0f;
    Math_Update_0011(&local_dir);

    pan_sin = sinf(Math_Calc_0059(
        (local_dir.x * ref_forward.x) + (local_dir.y * ref_forward.y) + (local_dir.z * ref_forward.z)));
    if (local_dir.x == 0.0f) {
        return HUD_AUDIO_PAN_CENTER;
    }

    if (local_dir.x <= 0.0f) {
        if (pan_sin > 0.0f) {
            pan_sin = -pan_sin;
        }
    } else if (pan_sin < 0.0f) {
        pan_sin = -pan_sin;
    }

    return (s16)(s32)((pan_sin * HUD_AUDIO_PAN_HALF_RANGE) + HUD_AUDIO_PAN_HALF_RANGE);
}

void Hud_Update_0058(void *channel_raw, void *sound_desc_raw, s32 pitch_flags) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioSoundDesc *sound_desc = sound_desc_raw;
    s16 pitch_env_id;
    f32 pitch_var_a;
    f32 pitch_var_b;
    f32 rand_offset;
    s16 pitch_delta;
    f32 pitch_ratio;

    channel->prev_dist_sq = 0.0f;
    channel->curr_dist_sq = 0.0f;

    pitch_env_id = sound_desc->pitch_env_id;
    if (pitch_env_id != HUD_AUDIO_INVALID_ID) {
        HudAudioEnvBlock *env_src = Hud_Get_0032(channel->driver, pitch_env_id);

        channel->pitch_env = *env_src;
    } else {
        channel->pitch_env.base_code = ActorFx_Get_0065((f32)sound_desc->pitch_cents_10);
    }

    pitch_var_a = (f32)AudioMix_Stub_0026(sound_desc_raw);
    pitch_var_b = (f32)AudioMix_Stub_0027(sound_desc_raw);
    if (Math_Update_0064(pitch_var_b, pitch_var_a) < 0.0f) {
        rand_offset = pitch_var_a - Math_Update_0064(pitch_var_b, pitch_var_a);
    } else {
        rand_offset = pitch_var_a + Math_Update_0064(pitch_var_b, pitch_var_a);
    }

    pitch_delta = (s16)(s32)rand_offset;
    channel->pitch_env.base_code = ActorFx_Get_0065(
        ActorFx_Calc_0066(channel->pitch_env.base_code) + (f32)pitch_delta);

    if ((pitch_flags & HUD_AUDIO_FLAG_PITCH_UP_SHIFT) != 0) {
        f64 shifted = (f64)ActorFx_Calc_0066(channel->pitch_env.base_code) + HUD_AUDIO_PITCH_SHIFT_CENTS;

        channel->pitch_env.base_code = ActorFx_Get_0065((f32)shifted);
    }

    if ((pitch_flags & HUD_AUDIO_FLAG_PITCH_DOWN_SHIFT) != 0) {
        f64 shifted = (f64)ActorFx_Calc_0066(channel->pitch_env.base_code) - HUD_AUDIO_PITCH_SHIFT_CENTS;

        channel->pitch_env.base_code = ActorFx_Get_0065((f32)shifted);
    }

    if ((f64)ActorFx_Calc_0066(channel->pitch_env.base_code) >= HUD_AUDIO_PITCH_MAX_CENTS_D) {
        channel->pitch_env.base_code = ActorFx_Get_0065(HUD_AUDIO_PITCH_MAX_CENTS_F);
    }

    if ((sound_desc->flags & HUD_AUDIO_FLAG_PITCH_ENV) != 0U) {
        f32 start_cents;
        f32 end_cents;
        s16 step_count;

        channel->pitch_ratio = ActorFx_Calc_0066(channel->pitch_env.base_code);
        start_cents = ActorFx_Calc_0066(channel->pitch_env.start_code);
        end_cents = ActorFx_Calc_0066(channel->pitch_env.end_code);
        step_count = channel->pitch_env.step_count;
        if (step_count == 0) {
            channel->pitch_env_delta = 0.0f;
        } else {
            channel->pitch_env_delta = (start_cents - end_cents) / (f32)step_count;
        }
        channel->pitch_env_current = ActorFx_Calc_0066(channel->pitch_env.start_code);
    }

    pitch_ratio = Hud_LookupPitchRatio(ActorFx_Calc_0066(channel->pitch_env.base_code));
    channel->pitch_ratio = pitch_ratio;
    channel->pitch_env.base_code = ActorFx_Get_0065(pitch_ratio);
}

void Hud_Update_0059(void *channel_raw, void *sound_desc_raw) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioSoundDesc *sound_desc = sound_desc_raw;
    HudAudioAttenConfig *atten_cfg = channel->driver->atten_config_2d20;
    void *max_dist_raw = gMenuFloat_0011;
    HudAudioMaxDistSq *max_dist_sq = max_dist_raw;
    void *curve_raw = gMenuState_0071;
    HudAudioVolumeCurveTable *curve = curve_raw;
    s16 vol_env_id;
    f32 vol_mult;

    channel->volume_scale = 1.0f;
    if (CoreCmd_Calc_0019() != 0) {
        channel->volume_scale *= HUD_AUDIO_ALT_MODE_VOLUME_SCALE;
    }

    vol_env_id = sound_desc->vol_env_id;
    if (vol_env_id != HUD_AUDIO_INVALID_ID) {
        HudAudioEnvBlock *env_src = Hud_Get_0031(channel->driver, vol_env_id);

        channel->volume_env = *env_src;
    } else {
        channel->volume_env.base_code = ActorFx_Get_0065((f32)sound_desc->volume_0f);
    }

    if (channel->callback_enabled_c8 != 0) {
        vol_mult = 1.0f;
        channel->distance_atten_curr = 0.0f;
        channel->distance_atten_init = 0.0f;
    } else if (((sound_desc->flags & HUD_AUDIO_FLAG_NO_DISTANCE_ATTEN) == 0U) &&
               (channel->pan_locked_c0 != 1) &&
               (channel->driver->listener_2d30 != NULL)) {
        f32 min_scale = (f32)atten_cfg->min_volume_pct * HUD_AUDIO_PERCENT_TO_SCALE;
        f32 max_scale = (f32)atten_cfg->max_volume_pct * HUD_AUDIO_PERCENT_TO_SCALE;
        f32 atten;

        vol_mult = 1.0f;
        if (min_scale != 1.0f) {
            vol_mult = min_scale;
            if (max_scale != min_scale) {
                vol_mult = min_scale + Math_Update_0058(max_scale - min_scale);
            }
        }

        atten = Hud_EvalDistanceAtten(channel, max_dist_sq->value);
        channel->distance_atten_curr = atten;
        channel->distance_atten_init = atten;
    } else {
        vol_mult = 1.0f;
        channel->distance_atten_curr = vol_mult;
        channel->distance_atten_init = vol_mult;
    }

    if ((sound_desc->flags & HUD_AUDIO_FLAG_VOLUME_ENV) != 0U) {
        f32 start_vol;
        f32 end_vol;
        s16 step_count;
        s32 curve_idx;
        s32 abs_idx;
        s32 env_vol;
        u16 scaled_code;

        channel->current_volume = (s32)ActorFx_Calc_0066(channel->volume_env.base_code);
        start_vol = ActorFx_Calc_0066(channel->volume_env.start_code);
        end_vol = ActorFx_Calc_0066(channel->volume_env.end_code);
        step_count = channel->volume_env.step_count;
        if (step_count == 0) {
            channel->volume_env_delta = 0.0f;
        } else {
            channel->volume_env_delta = (start_vol - end_vol) / (f32)step_count;
        }
        channel->volume_env_current = ActorFx_Calc_0066(channel->volume_env.start_code);

        curve_idx = (s32)ActorFx_Calc_0066(channel->volume_env.base_code);
        abs_idx = ((f32)curve_idx < 0.0f) ? -curve_idx : curve_idx;
        env_vol = (s32)((f32)curve->entries[abs_idx] * channel->volume_env_current);
        channel->current_volume = (s32)((f32)env_vol * vol_mult);

        scaled_code = ActorFx_Get_0065((f32)curve->entries[abs_idx] * vol_mult);
        channel->volume_env.base_code = scaled_code;
        channel->initial_volume = (s32)ActorFx_Calc_0066(scaled_code);
    } else {
        s32 curve_idx = (s32)ActorFx_Calc_0066(channel->volume_env.base_code);
        s32 abs_idx = ((f32)curve_idx < 0.0f) ? -curve_idx : curve_idx;
        s32 scaled_vol = (s32)((f32)curve->entries[abs_idx] * vol_mult);

        channel->current_volume = scaled_vol;
        channel->initial_volume = scaled_vol;
    }
}

void Hud_Update_0060(void *channel_raw) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioDriver *driver;
    void *max_dist_raw = gMenuFloat_0011;
    HudAudioMaxDistSq *max_dist_sq = max_dist_raw;
    f32 listen_range;
    f32 master_vol;
    f32 final_vol;
    s32 scaled_vol;
    void *player_raw;
    SwarmTaskControl *task_ctrl;

    listen_range = channel->driver->listener_2d30->hearing_radius_528;
    if (listen_range < HUD_AUDIO_MIN_HEARING_RADIUS) {
        listen_range = HUD_AUDIO_MIN_HEARING_RADIUS;
    }
    max_dist_sq->value = listen_range * listen_range;

    if (channel->falloff_mode == HUD_AUDIO_FALLOFF_QUADRATIC) {
        f64 base_sq = (f64)max_dist_sq->value;

        max_dist_sq->value = (f32)(base_sq + (base_sq * HUD_AUDIO_FALLOFF_QUAD_BOOST));
    } else if (channel->falloff_mode == HUD_AUDIO_FALLOFF_LINEAR) {
        f64 base_sq = (f64)max_dist_sq->value;

        max_dist_sq->value = (f32)(base_sq + (base_sq * HUD_AUDIO_FALLOFF_LINEAR_BOOST));
    }

    driver = channel->driver;
    master_vol = driver->master_volume_2d38;
    if ((channel->active_flag_c4 != 0) && (driver->ducking_active_2d4c != 0)) {
        master_vol = (f32)((f64)master_vol * HUD_AUDIO_DUCKING_VOLUME_SCALE);
    }

    if (channel->callback_enabled_c8 == 0) {
        if (((channel->channel_flags & HUD_AUDIO_FLAG_3D_ENABLED) != 0) &&
            (channel->pan_locked_c0 == 0) &&
            (((u32)channel->channel_flags & HUD_AUDIO_FLAG_NO_DISTANCE_ATTEN) == 0U)) {
            f32 target_atten = Hud_EvalDistanceAtten(channel, max_dist_sq->value);

            if (SwarmContext_GetActiveMode() == 0U) {
                channel->distance_atten_curr = target_atten;
            } else {
                channel->distance_atten_curr = Math_Calc_0062(
                    channel->distance_atten_curr, target_atten, HUD_AUDIO_ATTEN_SMOOTH_RATE);
            }
        } else {
            channel->distance_atten_curr = 1.0f;
        }
    }

    if (((u32)channel->channel_flags & HUD_AUDIO_FLAG_VOLUME_ENV) != 0U) {
        s32 env_vol;

        if (channel->volume_env.delay_counter > 0) {
            channel->volume_env.delay_counter = (s16)((u16)channel->volume_env.delay_counter - 1);
        } else {
            s32 rising = (channel->volume_env_delta < 0.0f) ? 1 : 0;
            f32 end_vol = ActorFx_Calc_0066(channel->volume_env.end_code);
            s32 should_step = rising ? (channel->volume_env_current < end_vol)
                                     : (end_vol < channel->volume_env_current);

            if (should_step) {
                channel->volume_env_current -= channel->volume_env_delta;
                if (rising) {
                    if (ActorFx_Calc_0066(channel->volume_env.end_code) < channel->volume_env_current) {
                        channel->volume_env_current = ActorFx_Calc_0066(channel->volume_env.end_code);
                    }
                } else if (channel->volume_env_current < ActorFx_Calc_0066(channel->volume_env.end_code)) {
                    f32 clamped_vol = ActorFx_Calc_0066(channel->volume_env.end_code);

                    channel->volume_env_current = clamped_vol;
                    if ((f64)clamped_vol == 0.0) {
                        Hud_StopAudioChannel(channel);
                    }
                }
            }
        }

        env_vol = (s32)(ActorFx_Calc_0066(channel->volume_env.base_code) * channel->volume_env_current);
        channel->current_volume = env_vol;
        final_vol = (f32)env_vol * channel->distance_atten_curr;
    } else {
        f32 atten = ((channel->channel_flags & HUD_AUDIO_FLAG_3D_ENABLED) != 0)
                        ? channel->distance_atten_curr
                        : channel->distance_atten_init;

        final_vol = (f32)channel->current_volume * atten;
    }

    driver = channel->driver;
    player_raw = driver->synth_player;
    task_ctrl = player_raw;
    scaled_vol = (s32)(final_vol * master_vol);
    SwarmTaskControl_SetStateCode(task_ctrl, driver->voice_ids[channel->channel_index]);
    AudioSynth_Update_0071(player_raw, (s16)(s32)((f32)scaled_vol * channel->volume_scale));
}

void Hud_Update_0061(void *channel_raw) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioDriver *driver;
    void *player_raw;
    SwarmTaskControl *task_ctrl;

    if (Hud_Stub_0040(channel->driver) == NULL) {
        driver = channel->driver;
        player_raw = driver->synth_player;
        task_ctrl = player_raw;
        SwarmTaskControl_SetStateCode(task_ctrl, driver->voice_ids[channel->channel_index]);
        AudioSynth_Update_0068(player_raw, HUD_AUDIO_PAN_CENTER);
        return;
    }

    if (channel->pan_env_active != 0) {
        if (channel->pan_env.delay_counter > 0) {
            channel->pan_env.delay_counter = (s16)((u16)channel->pan_env.delay_counter - 1);
        } else {
            s32 rising = (channel->pan_env_delta < 0.0f) ? 1 : 0;
            f32 end_pan = ActorFx_Calc_0066(channel->pan_env.end_code);
            s32 should_step = rising ? (channel->pan_env_current < end_pan)
                                     : (end_pan < channel->pan_env_current);

            if (should_step) {
                s32 overshot;

                channel->pan_env_current -= channel->pan_env_delta;
                end_pan = ActorFx_Calc_0066(channel->pan_env.end_code);
                overshot = rising ? (end_pan < channel->pan_env_current)
                                  : (channel->pan_env_current < end_pan);
                if (overshot) {
                    channel->pan_env_current = ActorFx_Calc_0066(channel->pan_env.end_code);
                }
            }
        }
        channel->pan = (s16)(s32)channel->pan_env_current;
    } else if (((channel->channel_flags & HUD_AUDIO_FLAG_3D_ENABLED) != 0) && (channel->pan_locked_c0 == 0)) {
        channel->pan = Hud_Update_0057(
            &channel->position, (s32)(uintptr_t)channel->driver->listener_2d30);
    } else {
        channel->pan = HUD_AUDIO_PAN_CENTER;
        return;
    }

    driver = channel->driver;
    player_raw = driver->synth_player;
    task_ctrl = player_raw;
    SwarmTaskControl_SetStateCode(task_ctrl, driver->voice_ids[channel->channel_index]);
    AudioSynth_Update_0068(player_raw, (s8)(channel->pan & 0xFF));
}
