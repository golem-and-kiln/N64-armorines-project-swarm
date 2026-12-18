/* 3D audio voice Doppler/pitch updates, voice allocation and stealing, pool lifecycle, and emitter setters. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/audio_voice_doppler_steal.h"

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

/* Resets all runtime fields of a voice channel slot to default idle values. */
static void Hud_ResetChannelSlot(HudAudioChannelSlot *slot, HudAudioDriver *driver, s32 channel_index) {
    slot->handle_id = HUD_AUDIO_INVALID_ID;
    slot->active_id = HUD_AUDIO_INVALID_ID;
    slot->sound_id = HUD_AUDIO_INVALID_ID;
    slot->instance_id = HUD_AUDIO_INVALID_ID;
    slot->tag_id = HUD_AUDIO_INVALID_ID;
    slot->driver = driver;
    slot->channel_index = channel_index;
    slot->priority = 0;
    slot->delay_frames = 0;
    slot->curr_dist_sq = 0.0f;
    slot->prev_dist_sq = 0.0f;
    slot->channel_flags = 0;
    slot->stop_requested = 0;
    slot->group_locked_bc = 0;
    slot->pan_locked_c0 = 0;
    slot->active_flag_c4 = 1;
    slot->volume_env_scale_2c = 1.0f;
    slot->doppler_pitch_scale = 1.0f;
    slot->pitch_multiplier = 1.0f;
}

void Hud_Calc_0062(void *channel_raw) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioListener *listener;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist_sq;
    f32 prev_dist_sq;

    if (channel->pan_locked_c0 != 0) {
        channel->doppler_pitch_scale = 1.0f;
    }

    listener = channel->driver->listener_2d30;
    dx = channel->position.x - listener->position.x;
    dy = channel->position.y - listener->position.y;
    dz = channel->position.z - listener->position.z;
    dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

    prev_dist_sq = channel->prev_dist_sq;
    channel->curr_dist_sq = dist_sq;

    if (prev_dist_sq < dist_sq) {
        channel->doppler_pitch_scale -= HUD_AUDIO_DOPPLER_STEP;
        if (channel->doppler_pitch_scale > HUD_AUDIO_DOPPLER_MAX_SCALE) {
            channel->doppler_pitch_scale = HUD_AUDIO_DOPPLER_MAX_SCALE;
        } else if (channel->doppler_pitch_scale < HUD_AUDIO_DOPPLER_MIN_SCALE) {
            channel->doppler_pitch_scale = HUD_AUDIO_DOPPLER_MIN_SCALE;
        }
        channel->prev_dist_sq = channel->curr_dist_sq;
    } else if (dist_sq < prev_dist_sq) {
        channel->doppler_pitch_scale += HUD_AUDIO_DOPPLER_STEP;
        if (channel->doppler_pitch_scale > HUD_AUDIO_DOPPLER_MAX_SCALE) {
            channel->doppler_pitch_scale = HUD_AUDIO_DOPPLER_MAX_SCALE;
        } else if (channel->doppler_pitch_scale < HUD_AUDIO_DOPPLER_MIN_SCALE) {
            channel->doppler_pitch_scale = HUD_AUDIO_DOPPLER_MIN_SCALE;
        }
        channel->prev_dist_sq = channel->curr_dist_sq;
    } else {
        f32 scale = channel->doppler_pitch_scale;

        if (scale > 1.0f) {
            scale -= HUD_AUDIO_DOPPLER_STEP;
            if (scale < 1.0f) {
                scale = 1.0f;
            }
            channel->doppler_pitch_scale = scale;
        } else if (scale < 1.0f) {
            scale += HUD_AUDIO_DOPPLER_STEP;
            if (scale > 1.0f) {
                scale = 1.0f;
            }
            channel->doppler_pitch_scale = scale;
        }
    }
}

void Hud_Update_0063(void *channel_raw) {
    HudAudioChannelSlot *channel = channel_raw;
    s32 pitch_dirty = 0;

    if (((channel->channel_flags & HUD_AUDIO_FLAG_DOPPLER_ENABLED) != 0) &&
        ((channel->driver->frame_counter & 3) == 0)) {
        pitch_dirty = 1;
        Hud_Calc_0062(channel);
    }

    if ((channel->channel_flags & HUD_AUDIO_FLAG_PITCH_ENV_MASK) == HUD_AUDIO_FLAG_PITCH_ENV_MASK) {
        if (channel->pitch_env.delay_counter > 0) {
            channel->pitch_env.delay_counter = (s16)((u16)channel->pitch_env.delay_counter - 1);
        } else {
            s32 rising = (channel->pitch_env_delta < 0.0f) ? 1 : 0;
            f32 target_cents = ActorFx_Calc_0066(channel->pitch_env.end_code);
            s32 should_step = rising ? (channel->pitch_env_current < target_cents)
                                     : (target_cents < channel->pitch_env_current);

            if (should_step) {
                s32 overshot;

                channel->pitch_env_current -= channel->pitch_env_delta;
                target_cents = ActorFx_Calc_0066(channel->pitch_env.end_code);
                overshot = rising ? (target_cents < channel->pitch_env_current)
                                  : (channel->pitch_env_current < target_cents);
                if (overshot) {
                    channel->pitch_env_current = ActorFx_Calc_0066(channel->pitch_env.end_code);
                }

                channel->pitch_ratio = Hud_LookupPitchRatio(channel->pitch_env_current);
                pitch_dirty = 1;
            }
        }
    }

    if (pitch_dirty != 0) {
        HudAudioDriver *driver = channel->driver;
        void *player_raw = driver->synth_player;
        SwarmTaskControl *task_ctrl = player_raw;
        HudAudioFloatBits pitch_bits;

        SwarmTaskControl_SetStateCode(task_ctrl, driver->voice_ids[channel->channel_index]);
        pitch_bits.value = (channel->pitch_ratio * channel->doppler_pitch_scale) * channel->pitch_multiplier;
        AudioSynth_Update_0069(player_raw, pitch_bits.bits);
    }
}

void Hud_Update_0064(void *channel_raw) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioDriver *driver;
    void *player_raw;
    SwarmTaskControl *task_ctrl;
    s32 voice_active;

    channel->driver->listener_2d30 = (HudAudioListener *)(uintptr_t)Camera_Update_0034(
        &gWorldState_0088, (s32)(uintptr_t)&channel->position);

    driver = channel->driver;
    player_raw = driver->synth_player;
    task_ctrl = player_raw;
    SwarmTaskControl_SetStateCode(task_ctrl, driver->voice_ids[channel->channel_index]);
    voice_active = AudioSynth_Get_0059(player_raw);

    if ((channel->group_locked_bc != 0) && (channel->driver->active_group_134 != channel->owner_id)) {
        channel->stop_requested = 1;
    }

    if (voice_active != 0) {
        if (channel->stop_requested != 0) {
            Hud_StopAudioChannel(channel);
            return;
        }
    } else if (channel->start_delay_a0 > 0) {
        channel->start_delay_a0--;
        channel->channel_flags |= HUD_AUDIO_FLAG_DELAY_PENDING;
        return;
    }

    if ((channel->channel_flags & HUD_AUDIO_FLAG_START_STATE_MASK) == HUD_AUDIO_FLAG_DELAY_PENDING) {
        AudioSynth_Update_0066(channel->driver->synth_player);
        return;
    }

    if (voice_active == 0) {
        driver = channel->driver;
        AudioSynth_Get_0058(driver->synth_player, driver->voice_ids[channel->channel_index]);
        driver->voice_ids[channel->channel_index] = HUD_AUDIO_INVALID_ID;
        channel->priority = 0;
        channel->handle_id = HUD_AUDIO_INVALID_ID;
        channel->active_id = HUD_AUDIO_INVALID_ID;
        channel->owner_id = HUD_AUDIO_INVALID_ID;
        channel->sound_id = HUD_AUDIO_INVALID_ID;
        channel->tag_id = HUD_AUDIO_INVALID_ID;
        return;
    }

    if (channel->follow_position != NULL) {
        channel->position = *channel->follow_position;
    }
    Hud_Update_0060(channel);
    Hud_Update_0061(channel);
}

s32 Hud_Update_0065(void *pool_raw, s16 category_id, s16 sound_id, s16 priority, s32 sound_flags) {
    HudAudioChannelPool *pool = pool_raw;
    HudAudioDriver *driver = pool->driver;
    s16 lowest_priority = priority;
    s16 victim_idx = HUD_AUDIO_INVALID_ID;
    s16 idx;

    (void)category_id;
    (void)sound_id;
    (void)sound_flags;

    for (idx = 0; idx < HUD_AUDIO_ACTIVE_CHANNEL_COUNT; idx++) {
        s16 slot_priority;

        if (driver->voice_ids[idx] == HUD_AUDIO_INVALID_ID) {
            return idx;
        }

        slot_priority = pool->slots[idx].priority;
        if ((slot_priority < priority) && (slot_priority <= lowest_priority) &&
            (slot_priority != HUD_AUDIO_UNSTEALABLE_PRIORITY)) {
            lowest_priority = slot_priority;
            victim_idx = idx;
        }
    }

    if (victim_idx == HUD_AUDIO_INVALID_ID) {
        return HUD_AUDIO_INVALID_ID;
    }

    if (driver->voice_ids[victim_idx] == HUD_AUDIO_INVALID_ID) {
        void *sentinel_raw = &driver->mix_active_head;
        void *head_raw = driver->mix_active_head.prev;

        if (head_raw != sentinel_raw) {
            HudAudioQueueEntry *head_entry = head_raw;

            if (priority < head_entry->priority) {
                return HUD_AUDIO_INVALID_ID;
            }
        }
        return victim_idx;
    }

    Hud_StopAudioChannel(&pool->slots[victim_idx]);
    if (pool->slots[HUD_AUDIO_OVERFLOW_SLOT_INDEX].handle_id == HUD_AUDIO_INVALID_ID) {
        return HUD_AUDIO_OVERFLOW_SLOT_INDEX;
    }
    return HUD_AUDIO_INVALID_ID;
}

void *Hud_Update_0066(void *pool_raw, void *sound_desc_raw, s32 category_id, s32 handle_arg) {
    HudAudioChannelPool *pool = pool_raw;
    HudAudioSoundDesc *sound_desc = sound_desc_raw;
    HudAudioDriver *driver;
    s16 sound_id = AudioMix_Stub_0015(sound_desc_raw);
    s16 priority = (s16)AudioMix_Stub_0017(sound_desc_raw);
    s8 play_chance;

    driver = pool->driver;
    if (driver->sound_bank->sound_table->sound_count < sound_id) {
        return NULL;
    }

    Hud_Update_0021((s32)(uintptr_t)driver);
    play_chance = AudioMix_Stub_0018(sound_desc_raw);
    if ((play_chance == HUD_AUDIO_PROBABILITY_ALWAYS) ||
        ((Math_Update_0057() % HUD_AUDIO_PROBABILITY_ALWAYS) < AudioMix_Stub_0018(sound_desc_raw))) {
        s32 sound_flags = (s16)AudioMix_Stub_0025(sound_desc_raw);
        s16 slot_idx = (s16)Hud_Update_0065(pool_raw, (s16)category_id, sound_id, priority, sound_flags);

        if (slot_idx != HUD_AUDIO_INVALID_ID) {
            HudAudioChannelSlot *slot = &pool->slots[slot_idx];

            if (slot_idx == HUD_AUDIO_OVERFLOW_SLOT_INDEX) {
                slot->category_id = handle_arg;
                driver = pool->driver;
                slot->handle_id = driver->next_handle_id;
                driver->next_handle_id++;
                slot->active_id = HUD_AUDIO_OVERFLOW_ACTIVE_ID;
            } else {
                s16 voice_id;
                u32 synth_priority;

                pool->driver->skipped_channel_index = slot_idx;
                driver = pool->driver;
                voice_id = (s16)AudioSynth_Calc_0057(
                    driver->synth_player, driver->sound_bank->sound_table->sounds[sound_id]);
                driver->voice_ids[slot_idx] = voice_id;
                if (voice_id == HUD_AUDIO_INVALID_ID) {
                    slot->handle_id = HUD_AUDIO_INVALID_ID;
                    slot->active_id = HUD_AUDIO_INVALID_ID;
                    slot->priority = 0;
                    pool->driver->skipped_channel_index = HUD_AUDIO_INVALID_ID;
                    Hud_Update_0022((s32)(uintptr_t)pool->driver);
                    return NULL;
                }

                driver->voice_alloc_count = (u16)(driver->voice_alloc_count + 1);
                slot->category_id = handle_arg;
                driver = pool->driver;
                slot->handle_id = driver->next_handle_id;
                driver->next_handle_id++;
                slot->active_id = driver->voice_ids[slot_idx];
                slot->start_delay_a0 = sound_desc->delay_frames;

                synth_priority = (u32)((f64)(f32)priority * HUD_AUDIO_PRIORITY_SYNTH_SCALE);
                AudioSynth_Get_0070(
                    driver->synth_player, driver->voice_ids[slot_idx], (s32)(synth_priority & 0xFFU));
            }

            slot->owner_id = pool->driver->current_group_id;
            slot->group_locked_bc = 0;
            slot->active_flag_c4 = 1;
            slot->pan_locked_c0 = pool->driver->default_user_tag;
            slot->stop_requested = 0;
            slot->callback_arg_cc = 0;
            slot->callback_enabled_c8 = 0;
            slot->tag_id = pool->driver->default_tag_2d28;
            slot->pitch_multiplier = pool->driver->default_pitch_2d50;
            slot->priority = priority;
            slot->sample_rate_b = HUD_AUDIO_DEFAULT_SAMPLE_RATE;
            slot->sample_rate_a = HUD_AUDIO_DEFAULT_SAMPLE_RATE;
            slot->pitch_ratio = 0.0f;
            slot->pan = HUD_AUDIO_PAN_CENTER;
            slot->sound_id = sound_id;
            slot->category_short = (s16)category_id;
            slot->reverb_mix_20 = (s16)sound_desc->reverb_mix_0e;
            slot->start_frame = pool->driver->frame_counter;
            slot->doppler_pitch_scale = 1.0f;
            slot->falloff_mode = (s8)AudioMix_Stub_0021(sound_desc_raw);
            slot->channel_flags = (s16)AudioMix_Stub_0025(sound_desc_raw);
            slot->follow_position = NULL;

            Hud_Update_0022((s32)(uintptr_t)pool->driver);
            return slot;
        }
    }

    Hud_Update_0022((s32)(uintptr_t)pool->driver);
    return NULL;
}

void Hud_Update_0067(void *pool_raw, s32 excluded_owner_id) {
    HudAudioChannelPool *pool = pool_raw;
    s32 idx;

    for (idx = 0; idx < HUD_AUDIO_ACTIVE_CHANNEL_COUNT; idx++) {
        HudAudioChannelSlot *slot = &pool->slots[idx];

        if ((slot->active_id != HUD_AUDIO_INVALID_ID) &&
            (pool->driver->skipped_channel_index != idx) &&
            ((excluded_owner_id == HUD_AUDIO_INVALID_ID) || (slot->owner_id != excluded_owner_id))) {
            Hud_StopAudioChannel(slot);
        }
    }
}

void Hud_Calc_0068(void *slot_raw, s32 driver_addr, s32 channel_index) {
    HudAudioChannelSlot *slot = slot_raw;
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;

    Hud_ResetChannelSlot(slot, driver, channel_index);
}

void Hud_Calc_0069(void *pool_raw, s32 driver_addr) {
    HudAudioChannelPool *pool = pool_raw;
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;
    void *curve_raw = gMenuState_0071;
    HudAudioVolumeCurveTable *curve = curve_raw;
    s32 step;
    s32 idx;

    pool->driver = driver;
    for (step = 0; step < HUD_AUDIO_VOLUME_CURVE_LEN; step++) {
        f32 norm = (f32)step * HUD_AUDIO_CURVE_INV_STEPS;
        f32 gain = norm * norm * norm * norm * norm * HUD_AUDIO_CURVE_MAX_GAIN;

        curve->entries[HUD_AUDIO_VOLUME_CURVE_MAX_INDEX - step] = (s16)(s32)gain;
    }

    for (idx = 0; idx < HUD_AUDIO_TOTAL_CHANNEL_COUNT; idx++) {
        Hud_ResetChannelSlot(&pool->slots[idx], driver, idx);
    }
}

s32 Hud_Update_0070(s32 pool_addr, s16 channel_index) {
    HudAudioChannelPool *pool = (HudAudioChannelPool *)(uintptr_t)pool_addr;
    HudAudioChannelSlot *slot = &pool->slots[channel_index];
    HudAudioDriver *driver = slot->driver;
    void *player_raw = driver->synth_player;
    SwarmTaskControl *task_ctrl = player_raw;

    SwarmTaskControl_SetStateCode(task_ctrl, driver->voice_ids[slot->channel_index]);
    return AudioSynth_Get_0059(player_raw);
}

void Hud_Update_0071(s32 pool_addr, s16 channel_index) {
    HudAudioChannelPool *pool = (HudAudioChannelPool *)(uintptr_t)pool_addr;
    HudAudioChannelSlot *slot = &pool->slots[channel_index];

    AudioSynth_Update_0066(slot->driver->synth_player);
    slot->channel_flags |= HUD_AUDIO_FLAG_PLAY_STARTED;
}

s32 Hud_Update_0072(void *pool_raw, s16 owner_id, s16 sound_id) {
    HudAudioChannelPool *pool = pool_raw;
    s16 idx;

    for (idx = 0; idx < HUD_AUDIO_ACTIVE_CHANNEL_COUNT; idx++) {
        HudAudioChannelSlot *slot = &pool->slots[idx];

        if ((slot->active_id != HUD_AUDIO_INVALID_ID) &&
            (pool->driver->skipped_channel_index != idx) &&
            (slot->owner_id == (s32)owner_id) &&
            ((slot->channel_flags & HUD_AUDIO_FLAG_EXCLUSIVE) != 0) &&
            (slot->sound_id == sound_id)) {
            Hud_StopAudioChannel(slot);
            return idx;
        }
    }

    return HUD_AUDIO_INVALID_ID;
}

s32 Hud_Get_0073(void *pool_raw, s32 owner_id) {
    HudAudioChannelPool *pool = pool_raw;
    s32 idx;

    for (idx = 0; idx < HUD_AUDIO_ACTIVE_CHANNEL_COUNT; idx++) {
        HudAudioChannelSlot *slot = &pool->slots[idx];

        if ((slot->active_id != HUD_AUDIO_INVALID_ID) &&
            (pool->driver->skipped_channel_index != idx) &&
            (slot->owner_id == owner_id)) {
            return 1;
        }
    }

    return 0;
}

void Hud_Update_0074(s32 pool_addr, s16 channel_index) {
    HudAudioChannelPool *pool = (HudAudioChannelPool *)(uintptr_t)pool_addr;
    HudAudioChannelSlot *slot = &pool->slots[channel_index];

    Hud_StopAudioChannel(slot);
}

void Hud_Get_0075(s32 pool_addr) {
    HudAudioChannelPool *pool = (HudAudioChannelPool *)(uintptr_t)pool_addr;
    s32 idx;

    for (idx = 0; idx < HUD_AUDIO_TOTAL_CHANNEL_COUNT; idx++) {
        pool->slots[idx].follow_position = NULL;
    }
}

void Hud_Get_0076(void *channel_raw, void *pos_raw, s32 follow_pos_addr) {
    HudAudioChannelSlot *channel = channel_raw;
    const Vec3f *pos = pos_raw;

    channel->position = *pos;
    channel->follow_position = (Vec3f *)(uintptr_t)follow_pos_addr;
}

void Hud_Stub_0077(void *channel_raw, s32 owner_id) {
    HudAudioChannelSlot *channel = channel_raw;

    channel->owner_id = owner_id;
}
