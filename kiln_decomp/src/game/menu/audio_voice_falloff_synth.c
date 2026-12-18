/* Audio voice channel pool updates, filtering/stopping, spatial falloff, pitch lookup, and synth wrappers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/audio_voice_falloff_synth.h"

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

static void Hud_StopAudioChannel(HudAudioChannelSlot *slot) {
    HudAudioDriver *driver = slot->driver;

    slot->stop_requested = 1;
    slot->active_state_50 = 0;
    if (slot->sound_id != driver->protected_sound_id) {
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

void Hud_Update_0078(void *channel_raw, void *desc_raw, s32 init_flags) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioSoundDesc *desc = desc_raw;
    s16 pan_env_id;

    Hud_Update_0058(channel_raw, desc_raw, init_flags);
    Hud_Update_0059(channel_raw, desc_raw);
    channel->pan = HUD_AUDIO_PAN_CENTER;

    pan_env_id = desc->pan_env_id;
    if (pan_env_id != HUD_AUDIO_INVALID_ID) {
        void *env_raw = Hud_Get_0033(channel->driver, pan_env_id);
        HudAudioPanEnv *env_src = env_raw;
        f32 start_pan;
        f32 end_pan;

        channel->pan_env = *env_src;
        start_pan = ActorFx_Calc_0066(channel->pan_env.start_code);
        end_pan = ActorFx_Calc_0066(channel->pan_env.end_code);
        channel->pan_env_delta = (start_pan - end_pan) / (f32)channel->pan_env.step_count;
        channel->pan_env_current = ActorFx_Calc_0066(channel->pan_env.start_code);
        channel->pan = (s16)(s32)ActorFx_Calc_0066(channel->pan_env.start_code);
        channel->pan_env_active = 1;
        return;
    }

    channel->pan_env_active = 0;
    if (channel->owner_id < HUD_AUDIO_SPATIAL_OWNER_THRESHOLD) {
        if ((channel->pan_locked_c0 == 0) && (Hud_Stub_0040(channel->driver) != NULL)) {
            channel->pan = (s16)channel->driver->default_pan_2d2c;
        }
    } else if ((channel->pan_locked_c0 == 0) && (Hud_Stub_0040(channel->driver) != NULL)) {
        channel->pan = Hud_Update_0057(channel->spatial_state_44, channel->driver->listener_2d30);
    }
}

void Hud_Update_0079(void *pool_raw) {
    HudAudioChannelPool *pool = pool_raw;
    void *stats_raw = gMenuFloat_0011;
    HudAudioStatsBlock *stats = stats_raw;
    void *peak_raw = kMenuTable_0012;
    HudAudioPeakRecord *peak = peak_raw;
    s32 active_count = 0;
    s32 idx;

    for (idx = 0; idx < HUD_AUDIO_ACTIVE_CHANNEL_COUNT; idx++) {
        HudAudioChannelSlot *slot = &pool->slots[idx];

        if ((slot->active_id != HUD_AUDIO_INVALID_ID) && (pool->driver->skipped_channel_index != idx)) {
            Hud_Update_0064(slot);
            if (slot->callback_enabled_c8 != 0) {
                AnimPose_Calc_0072(slot->callback_arg_cc, slot);
            }
            active_count++;
        }
    }

    stats->active_channel_count = active_count;
    if (peak->peak_channel_count < active_count) {
        peak->peak_channel_count = active_count;
    }
}

void Hud_Update_0080(void *channel_raw, s32 volume) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioDriver *driver = channel->driver;
    void *player_raw = driver->synth_player;
    SwarmTaskControl *task_ctrl = player_raw;

    SwarmTaskControl_SetStateCode(task_ctrl, driver->voice_ids[channel->channel_index]);
    AudioSynth_Update_0071(player_raw, (s16)(s32)((f32)volume * channel->volume_scale));
}

s32 Hud_Get_0081(void *pool_raw, s32 owner_id, s32 tag_id) {
    HudAudioChannelPool *pool = pool_raw;
    s32 idx;

    for (idx = 0; idx < HUD_AUDIO_ACTIVE_CHANNEL_COUNT; idx++) {
        HudAudioChannelSlot *slot = &pool->slots[idx];

        if (slot->active_id == HUD_AUDIO_INVALID_ID) {
            continue;
        }
        if (pool->driver->skipped_channel_index == idx) {
            continue;
        }
        if (slot->owner_id != owner_id) {
            continue;
        }
        if (slot->tag_id != tag_id) {
            continue;
        }
        return idx;
    }

    return HUD_AUDIO_INVALID_ID;
}

void Hud_Update_0082(void *pool_raw, s32 owner_id) {
    HudAudioChannelPool *pool = pool_raw;
    s32 idx;

    for (idx = 0; idx < HUD_AUDIO_TOTAL_CHANNEL_COUNT; idx++) {
        HudAudioChannelSlot *slot = &pool->slots[idx];

        if ((slot->active_id != HUD_AUDIO_INVALID_ID)
            && (pool->driver->skipped_channel_index != idx)
            && (slot->owner_id == owner_id)) {
            Hud_StopAudioChannel(slot);
        }
    }
}

void Hud_Update_0083(void *pool_raw, s32 tag_id) {
    HudAudioChannelPool *pool = pool_raw;
    s32 idx;

    for (idx = 0; idx < HUD_AUDIO_TOTAL_CHANNEL_COUNT; idx++) {
        HudAudioChannelSlot *slot = &pool->slots[idx];

        if ((slot->active_id != HUD_AUDIO_INVALID_ID)
            && (pool->driver->skipped_channel_index != idx)
            && (slot->tag_id == tag_id)) {
            Hud_StopAudioChannel(slot);
        }
    }
}

void Hud_Update_0084(void *pool_raw, s32 flag_mask) {
    HudAudioChannelPool *pool = pool_raw;
    s32 idx;

    for (idx = 0; idx < HUD_AUDIO_TOTAL_CHANNEL_COUNT; idx++) {
        HudAudioChannelSlot *slot = &pool->slots[idx];

        if ((slot->active_id != HUD_AUDIO_INVALID_ID)
            && (pool->driver->skipped_channel_index != idx)
            && ((slot->channel_flags & flag_mask) != 0)) {
            Hud_StopAudioChannel(slot);
        }
    }
}

f32 Hud_Calc_0085(void *pos_a_raw, void *pos_b_raw) {
    Vec3f *pos_a = pos_a_raw;
    Vec3f *pos_b = pos_b_raw;
    void *stats_raw = gMenuFloat_0011;
    HudAudioStatsBlock *stats = stats_raw;
    f32 dx = pos_a->x - pos_b->x;
    f32 dy = pos_a->y - pos_b->y;
    f32 dz = pos_a->z - pos_b->z;
    f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
    f32 max_dist_sq = stats->max_distance_sq;

    if (max_dist_sq <= dist_sq) {
        return 0.0f;
    }
    return (f32)(1.0 - (f64)(dist_sq / max_dist_sq));
}

f32 Hud_Calc_0086(f32 pitch_cents) {
    f32 scaled = (pitch_cents + HUD_AUDIO_PITCH_CENTS_OFFSET) * HUD_AUDIO_PITCH_CENTS_INV_STEP;
    s16 index = (s16)(s32)scaled;
    f32 index_f = (f32)index;
    f32 base_ratio;
    s16 next_index;

    if (index_f == scaled) {
        return kHudPitchRatioTable[index];
    }

    base_ratio = kHudPitchRatioTable[index];
    next_index = (s16)(index + 1);
    return base_ratio + ((scaled - index_f) * (kHudPitchRatioTable[next_index] - base_ratio));
}

s16 Hud_Update_0087(s16 base_val, s16 range_val) {
    f32 base_f = (f32)base_val;
    f32 range_f = (f32)range_val;
    f32 adjusted;

    if (Math_Update_0064(range_f, base_f) < 0.0f) {
        adjusted = base_f - Math_Update_0064(range_f, base_f);
    } else {
        adjusted = base_f + Math_Update_0064(range_f, base_f);
    }
    return (s16)(s32)adjusted;
}

f32 Hud_Update_0088(s32 min_percent, s32 max_percent) {
    f32 min_scale = (f32)(min_percent & 0xFF) * HUD_AUDIO_PERCENT_SCALE;
    f32 max_scale = (f32)(max_percent & 0xFF) * HUD_AUDIO_PERCENT_SCALE;

    if (min_scale == 1.0f) {
        return 1.0f;
    }
    if (max_scale == min_scale) {
        return min_scale;
    }
    return min_scale + Math_Update_0058(max_scale - min_scale);
}

f32 Hud_Calc_0089(void *emitter_raw, void *listener_raw) {
    HudAudioEmitter *emitter = emitter_raw;
    HudAudioListener *listener = listener_raw;
    void *stats_raw = gMenuFloat_0011;
    HudAudioStatsBlock *stats = stats_raw;
    f32 dx = emitter->position.x - listener->position.x;
    f32 dy = emitter->position.y - listener->position.y;
    f32 dz = emitter->position.z - listener->position.z;
    f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
    f32 max_dist_sq = stats->max_distance_sq;
    f32 atten;

    if (max_dist_sq <= dist_sq) {
        atten = 0.0f;
    } else {
        atten = (f32)(1.0 - (f64)(dist_sq / max_dist_sq));
    }

    switch (emitter->falloff_mode) {
    case HUD_AUDIO_FALLOFF_LINEAR:
        return atten;
    case HUD_AUDIO_FALLOFF_QUADRATIC:
        return atten * atten;
    case HUD_AUDIO_FALLOFF_OCTIC: {
        f32 atten_sq = atten * atten;
        f32 atten_p4 = atten_sq * atten_sq;
        return atten_p4 * atten_p4;
    }
    default:
        return 0.0f;
    }
}

void Hud_Update_0090(void *channel_raw, f32 pitch_ratio) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioDriver *driver = channel->driver;
    void *player_raw = driver->synth_player;
    SwarmTaskControl *task_ctrl = player_raw;
    HudAudioFloatBits pitch_bits;

    SwarmTaskControl_SetStateCode(task_ctrl, driver->voice_ids[channel->channel_index]);
    pitch_bits.value = (pitch_ratio * channel->base_pitch_scale) * channel->pitch_multiplier;
    AudioSynth_Update_0069(player_raw, pitch_bits.bits);
}

void Hud_Update_0091(void *channel_raw, s32 pan) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioDriver *driver = channel->driver;
    void *player_raw = driver->synth_player;
    SwarmTaskControl *task_ctrl = player_raw;

    SwarmTaskControl_SetStateCode(task_ctrl, driver->voice_ids[channel->channel_index]);
    AudioSynth_Update_0068(player_raw, (s8)(pan & 0xFF));
}

void Hud_Update_0092(void *channel_raw) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioDriver *driver = channel->driver;
    void *player_raw = driver->synth_player;
    SwarmTaskControl *task_ctrl = player_raw;

    SwarmTaskControl_SetStateCode(task_ctrl, driver->voice_ids[channel->channel_index]);
    (void)AudioSynth_Get_0059(player_raw);
}

void Hud_Update_0093(void *channel_raw) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioDriver *driver = channel->driver;

    AudioSynth_Update_0066(driver->synth_player);
}
