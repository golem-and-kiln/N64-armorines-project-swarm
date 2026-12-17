/* Audio voice channel stop/release/pan initialization and music sequence player state machine. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/audio_voice_stop_music_seq.h"

static void *Hud_LoadMusicTrack(HudMusicPlayer *player, s32 track_id) {
    HudAudioDriver *driver = player->driver;
    s32 entry_idx = (s32)AnimPose_Get_0098(
        driver->track_lookup_2cf8,
        driver->track_count_2cfc,
        (u32)track_id
    );

    if (entry_idx != HUD_AUDIO_INVALID_ID) {
        s32 pair_base = entry_idx * 2;
        void *seq_data = SwarmOffsetTable_GetEntry(player->driver->seq_table_2ce8, pair_base | 1);
        void *header_raw = SwarmOffsetTable_GetEntry(player->driver->seq_table_2ce8, pair_base);
        HudMusicTrackHeader *header = header_raw;
        f32 fade_time;

        player->track_vol_percent = header->volume_percent;
        fade_time = ActorFx_Calc_0066(header->fade_code);
        player->fade_duration = fade_time;
        if (fade_time <= 0.0f) {
            player->fade_duration = HUD_MUSIC_MIN_FADE_TIME;
        }
        return seq_data;
    }

    return NULL;
}

static void Hud_ConfigureMusicSequence(HudMusicPlayer *player) {
    s32 seq_player_handle = (s32)(uintptr_t)player->seq_player;
    s32 ch;
    f32 target_vol;

    SysInit_Update_0049(player->seq_handle, player->seq_data);
    AudioSynth_Update_0010(seq_player_handle, (s32)(uintptr_t)player->seq_handle);
    AudioSynth_Update_0007(seq_player_handle, player->bank_header->bank_ptr_word);

    for (ch = 0; ch < HUD_MUSIC_CHANNEL_COUNT; ch++) {
        AudioSynth_Update_0008(seq_player_handle, ch & 0xFF, 0);
    }

    target_vol = (f32)(
        (f64)player->track_vol_percent
        * ((f64)player->driver->music_vol_2d3c * HUD_MUSIC_PERCENT_SCALE)
    );
    AudioSynth_Update_0011(seq_player_handle, (s16)(s32)(target_vol * HUD_MUSIC_MAX_VOL_F));
    player->current_vol = target_vol;
}

static void Hud_SyncMusicVolume(HudMusicPlayer *player) {
    s32 seq_player_handle = (s32)(uintptr_t)player->seq_player;

    if (player->duck_active != 0) {
        f32 target_vol = (f32)(
            (f64)player->track_vol_percent
            * ((f64)player->driver->music_vol_2d3c * HUD_MUSIC_PERCENT_SCALE)
            * (f64)player->duck_current
        );

        AudioSynth_Update_0011(seq_player_handle, (s16)(s32)(target_vol * HUD_MUSIC_MAX_VOL_F));
        player->current_vol = target_vol;
    } else {
        HudAudioDriver *driver = player->driver;
        f32 target_vol = (f32)(
            (f64)player->track_vol_percent
            * ((f64)driver->music_vol_2d3c * HUD_MUSIC_PERCENT_SCALE)
        );

        if (driver->music_attenuate_2d4c != 0) {
            target_vol = (f32)((f64)target_vol * HUD_MUSIC_ATTENUATE_FACTOR);
        }
        if (target_vol != player->current_vol) {
            AudioSynth_Update_0011(seq_player_handle, (s16)(s32)(target_vol * HUD_MUSIC_MAX_VOL_F));
            player->current_vol = target_vol;
        }
    }
}

void Hud_Update_0094(void *channel_raw) {
    HudAudioChannelSlot *slot = channel_raw;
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

void Hud_Update_0095(void *channel_raw) {
    HudAudioChannelSlot *slot = channel_raw;
    HudAudioDriver *driver = slot->driver;

    AudioSynth_Get_0058(driver->synth_player, driver->voice_ids[slot->channel_index]);
    driver->voice_ids[slot->channel_index] = HUD_AUDIO_INVALID_ID;
    slot->state_38 = 0;
    slot->handle_0c = HUD_AUDIO_INVALID_ID;
    slot->active_id = HUD_AUDIO_INVALID_ID;
    slot->owner_id = HUD_AUDIO_INVALID_ID;
    slot->state_3a = HUD_AUDIO_INVALID_ID;
    slot->tag_id = HUD_AUDIO_INVALID_ID;
}

void Hud_Update_0096(void *channel_raw, void *desc_raw) {
    HudAudioChannelSlot *channel = channel_raw;
    HudAudioSoundDesc *desc = desc_raw;
    s16 pan_env_id;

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

s32 Hud_Update_0097(s32 pool_addr, s16 slot_index) {
    HudAudioChannelPool *pool = (HudAudioChannelPool *)(uintptr_t)pool_addr;
    HudAudioChannelSlot *slot = &pool->slots[slot_index];

    Hud_Update_0095(slot);
    return 0;
}

void Hud_Update_0098(void *player_raw) {
    HudMusicPlayer *player = player_raw;
    void *current_track_raw = kMenuTable_0013;
    HudMusicGlobalWord *current_track = current_track_raw;
    void *retry_count_raw = kMenuTable_0014;
    HudMusicGlobalWord *retry_count = retry_count_raw;

    switch (player->state) {
    case HUD_MUSIC_STATE_FADE_OUT:
        if ((player->flags & HUD_MUSIC_FLAG_FADE_DONE) != 0) {
            player->flags = 0;
            current_track->value = HUD_AUDIO_INVALID_ID;
            if (player->target_track_id < 0) {
                player->state = HUD_MUSIC_STATE_IDLE;
            } else {
                player->state = HUD_MUSIC_STATE_LOAD;
            }
        }
        return;

    case HUD_MUSIC_STATE_WAIT:
        if ((player->flags & HUD_MUSIC_FLAG_RETRY_READY) != 0) {
            player->state = HUD_MUSIC_STATE_START;
            player->flags = 0;
            return;
        }
        retry_count->value += 1;
        if (retry_count->value >= HUD_MUSIC_RETRY_LIMIT) {
            current_track->value = HUD_AUDIO_INVALID_ID;
            player->state = HUD_MUSIC_STATE_LOAD;
        }
        return;

    case HUD_MUSIC_STATE_LOAD:
        if (player->target_track_id == 0) {
            player->state = HUD_MUSIC_STATE_IDLE;
            return;
        }
        player->seq_data = Hud_LoadMusicTrack(player, player->target_track_id);
        if (player->seq_data == NULL) {
            player->state = HUD_MUSIC_STATE_WAIT;
            retry_count->value = 0;
            player->flags = 0;
            return;
        }
        player->state = HUD_MUSIC_STATE_START;
        player->track_loaded_04 = 1;
        /* fall through */

    case HUD_MUSIC_STATE_START:
        Hud_ConfigureMusicSequence(player);
        AudioSynth_Update_0006((s32)(uintptr_t)player->seq_player);
        player->flags = 0;
        player->state = HUD_MUSIC_STATE_IDLE;
        current_track->value = player->target_track_id;
        return;

    default:
        if ((current_track->value > 0) && (SysInit_Stub_0058(player->seq_player) == NULL)) {
            current_track->value = 0;
            player->target_track_id = 0;
        } else {
            Hud_SyncMusicVolume(player);
        }

        if (player->target_track_id != current_track->value) {
            if (current_track->value > 0) {
                f32 fade_time = player->fade_duration;

                player->flags = HUD_MUSIC_FLAG_FADING;
                player->state = HUD_MUSIC_STATE_FADE_OUT;
                player->fade_vol = (s32)(player->current_vol * HUD_MUSIC_MAX_VOL_F);
                if (fade_time < HUD_MUSIC_MIN_FADE_TIME) {
                    fade_time = HUD_MUSIC_MIN_FADE_TIME;
                }
                player->fade_duration = fade_time;
                player->fade_step = (f32)player->fade_vol / (fade_time * HUD_MUSIC_TICKS_PER_SEC);
                return;
            }
            player->flags = 0;
            player->state = HUD_MUSIC_STATE_LOAD;
        }
        break;
    }
}

void Hud_Update_0099(void *player_raw, s32 driver_addr) {
    HudMusicPlayer *player = player_raw;
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;
    HudSeqPlayerConfig seq_cfg;
    s32 heap_addr;

    player->driver = driver;
    player->state = HUD_MUSIC_STATE_IDLE;
    player->flags = 0;
    player->target_track_id = 0;

    seq_cfg.max_voices = HUD_MUSIC_MAX_VOICES;
    seq_cfg.max_events = HUD_MUSIC_MAX_EVENTS;
    seq_cfg.max_channels = HUD_MUSIC_CHANNEL_COUNT;
    seq_cfg.heap = driver->audio_heap_1eb8;
    seq_cfg.init_osc = 0;
    seq_cfg.update_osc = 0;
    seq_cfg.stop_osc = 0;

    heap_addr = (s32)(uintptr_t)driver->audio_heap_1eb8;
    player->seq_player = AudioSynth_Get_0019(0, 0, heap_addr, 1, HUD_MUSIC_SEQ_PLAYER_SIZE);
    SysInit_Update_0059(player->seq_player, &seq_cfg);
    player->seq_handle = AudioSynth_Get_0019(0, 0, heap_addr, 1, HUD_MUSIC_SEQ_HANDLE_SIZE);

    player->track_vol_percent = HUD_MUSIC_DEFAULT_VOL_PERCENT;
    player->duck_active = 0;
    player->fade_duration = HUD_MUSIC_DEFAULT_FADE_TIME;
    player->fade_step = HUD_MUSIC_DEFAULT_FADE_STEP;
    player->duck_current = HUD_MUSIC_DEFAULT_FADE_TIME;
    player->duck_target = HUD_MUSIC_DEFAULT_FADE_TIME;
}

void Hud_Update_0100(void *player_raw) {
    HudMusicPlayer *player = player_raw;

    if ((player->flags & HUD_MUSIC_FLAG_FADING) != 0) {
        s32 seq_player_handle = (s32)(uintptr_t)player->seq_player;
        s32 next_vol;

        AudioSynth_Update_0011(seq_player_handle, (s16)player->fade_vol);
        next_vol = (s32)((f32)player->fade_vol - player->fade_step);
        player->fade_vol = next_vol;
        if (next_vol <= 0) {
            player->fade_vol = 0;
            AudioSynth_Update_0012(seq_player_handle);
            player->flags |= HUD_MUSIC_FLAG_FADE_DONE;
        }
    } else if (player->duck_active != 0) {
        f32 current = player->duck_current;
        f32 target = player->duck_target;

        if (target < current) {
            f32 next = current - HUD_MUSIC_DUCK_STEP;

            if (next < target) {
                next = target;
            }
            player->duck_current = next;
        } else if (current < target) {
            f32 next = current + HUD_MUSIC_DUCK_STEP;

            if (next > target) {
                next = target;
            }
            player->duck_current = next;
        }
    }
}

s32 Hud_Update_0101(void *player_raw, s32 track_id) {
    HudMusicPlayer *player = player_raw;
    void *seq_data = Hud_LoadMusicTrack(player, track_id);

    player->seq_data = seq_data;
    return seq_data != NULL;
}

void Hud_Calc_0102(void *player_raw) {
    HudMusicPlayer *player = player_raw;
    f32 fade_time = player->fade_duration;

    player->flags = HUD_MUSIC_FLAG_FADING;
    player->state = HUD_MUSIC_STATE_FADE_OUT;
    player->fade_vol = (s32)(player->current_vol * HUD_MUSIC_MAX_VOL_F);
    if (fade_time < HUD_MUSIC_MIN_FADE_TIME) {
        fade_time = HUD_MUSIC_MIN_FADE_TIME;
    }
    player->fade_duration = fade_time;
    player->target_track_id = 0;
    player->fade_step = (f32)player->fade_vol / (fade_time * HUD_MUSIC_TICKS_PER_SEC);
}

void Hud_Get_0103(void *player_raw) {
    HudMusicPlayer *player = player_raw;

    player->duck_active = 1;
    player->duck_target = 0.0f;
}

void Hud_Calc_0104(void *player_raw) {
    HudMusicPlayer *player = player_raw;

    player->duck_active = 0;
    player->duck_target = HUD_MUSIC_DEFAULT_FADE_TIME;
}

void Hud_Update_0105(void *player_raw) {
    HudMusicPlayer *player = player_raw;

    player->target_track_id = 0;
    AudioSynth_Update_0012((s32)(uintptr_t)player->seq_player);
}

s32 Hud_Update_0106(s32 player_addr, s32 track_id) {
    HudMusicPlayer *player = (HudMusicPlayer *)(uintptr_t)player_addr;
    void *seq_data = Hud_LoadMusicTrack(player, track_id);

    return (s32)(uintptr_t)seq_data;
}

void Hud_Update_0107(void *player_raw, f32 volume) {
    HudMusicPlayer *player = player_raw;

    AudioSynth_Update_0011((s32)(uintptr_t)player->seq_player, (s16)(s32)(volume * HUD_MUSIC_MAX_VOL_F));
    player->current_vol = volume;
}

void Hud_Update_0108(void *player_raw) {
    HudMusicPlayer *player = player_raw;

    Hud_SyncMusicVolume(player);
}

s32 Hud_Update_0109(s32 player_addr) {
    HudMusicPlayer *player = (HudMusicPlayer *)(uintptr_t)player_addr;

    Hud_ConfigureMusicSequence(player);
    return 0;
}
