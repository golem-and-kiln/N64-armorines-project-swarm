/* Sound player lifecycle, voice event dispatch, and sound parameter control routines. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "audio/sound_player_lifecycle.h"

/* Computes clamped MIDI pan combining sound-state pan and sample base pan. */
static u8 AudioSynth_ComputePan(const SwarmSndpSoundState *sound_state, const SwarmSndpSound *sound) {
    s16 pan = (s16)((s32)sound_state->pan + (s32)sound->sample_pan - AUDIO_SNDP_PAN_CENTER);

    if (pan < 0) {
        pan = 0;
    } else if (pan >= AUDIO_SNDP_PAN_MAX) {
        pan = AUDIO_SNDP_PAN_MAX;
    }
    return (u8)pan;
}

/* Scales an envelope volume level (0..127) by the sound state's channel volume. */
static s16 AudioSynth_ScaleVolume(u8 env_volume, s16 state_volume) {
    return (s16)(((s32)env_volume * (s32)state_volume) / AUDIO_SNDP_VOL_SCALE_DIV);
}

/* Stops and frees the synthesizer voice, clears pending sound events, and marks it stopped. */
static void AudioSynth_EndSound(SwarmSndPlayer *sndp, SwarmSndpSoundState *sound_state) {
    AudioSynth_Update_0084(sndp->drvr, sound_state->voice);
    AudioSynth_Update_0076(sndp->drvr, sound_state->voice);
    AudioSynth_Update_0064(&sndp->evtq, (s32)(uintptr_t)sound_state);
    sound_state->state = AUDIO_SNDP_STATE_STOPPED;
}

/* Queues an immediate sound event targeting the sound player's active target slot. */
static void AudioSynth_PostTargetEvent(SwarmSndPlayer *sndp, SwarmSndpEvent *evt) {
    evt->state = &sndp->snd_state[sndp->target];
    AudioSynth_Update_0015(&sndp->evtq, evt, 0);
}

s32 AudioSynth_Get_0059(void *player_raw) {
    SwarmSndPlayer *sndp = player_raw;

    return sndp->snd_state[sndp->target].state;
}

/* Split prologue stub preceding AudioSynth_Update_0061 in the original binary. */
void AudioSynth_Step_0060(void) {
}

void AudioSynth_Update_0061(void *player_raw, void *config_raw, s16 unused_event_type) {
    SwarmSndPlayer *sndp = player_raw;
    SwarmSndpConfig *config = config_raw;
    SwarmSndpEvent api_evt = {0};
    void *event_buf;
    u32 i;

    (void)unused_event_type;

    sndp->target = AUDIO_SNDP_TARGET_NONE;
    sndp->frame_time = AUDIO_SNDP_FRAME_TIME_US;
    sndp->max_sounds = (u32)config->max_sounds;

    sndp->snd_state = AudioSynth_Get_0019(0, 0, config->heap, 1,
                                          config->max_sounds * (s32)sizeof(SwarmSndpSoundState));
    for (i = 0; i < (u32)config->max_sounds; i++) {
        sndp->snd_state[i].sound = NULL;
    }

    event_buf = AudioSynth_Get_0019(0, 0, config->heap, 1,
                                    config->max_events * (s32)sizeof(SwarmSndpEventNode));
    AudioSynth_Update_0013(&sndp->evtq, (s32)(uintptr_t)event_buf, config->max_events);

    sndp->next = NULL;
    sndp->client_data = sndp;
    sndp->drvr = gHeapAllocator;
    sndp->handler = AudioSynth_Update_0063;
    AudioSynth_Update_0072(gHeapAllocator, sndp);

    api_evt.type = AUDIO_SNDP_API_EVT;
    AudioSynth_Update_0015(&sndp->evtq, &api_evt, sndp->frame_time);
    sndp->next_delta = AudioSynth_Update_0014(&sndp->evtq, &sndp->cur_event);
}

s32 AudioSynth_Dispatch_0062(void *player_raw, s32 event_addr) {
    SwarmSndPlayer *sndp = player_raw;
    SwarmSndpEvent *evt = (SwarmSndpEvent *)(uintptr_t)event_addr;
    SwarmSndpSoundState *sound_state = evt->state;
    SwarmSndpSound *sound = sound_state->sound;

    switch (evt->type) {
        case AUDIO_SNDP_PLAY_EVT:
            if ((sound_state->state == AUDIO_SNDP_STATE_STOPPED) && (sound != NULL)) {
                SwarmSndpVoiceConfig voice_cfg = {0};
                SwarmSndpEvent decay_evt = {0};
                SwarmSndpEnvelope *env = sound->envelope;
                s16 attack_vol;
                u8 pan;
                f32 pitch;
                s32 decay_delta;

                voice_cfg.priority = sound_state->priority;
                voice_cfg.fx_bus = 0;
                voice_cfg.unity_pitch = 0;
                AudioSynth_Update_0073(sndp->drvr, sound_state->voice, &voice_cfg);

                attack_vol = AudioSynth_ScaleVolume(env->attack_volume, sound_state->vol);
                pan = AudioSynth_ComputePan(sound_state, sound);
                pitch = sound_state->pitch;

                AudioSynth_Update_0082(sndp->drvr, sound_state->voice, (s32)(uintptr_t)sound->wavetable);
                sound_state->state = AUDIO_SNDP_STATE_PLAYING;
                AudioSynth_Update_0078(sndp->drvr, sound_state->voice, (s32)pan);
                AudioSynth_Update_0081(sndp->drvr, sound_state->voice, attack_vol, env->attack_time);
                AudioSynth_Update_0079(sndp->drvr, sound_state->voice, pitch);
                AudioSynth_Update_0077(sndp->drvr, sound_state->voice, (s8)sound_state->fx_mix);

                decay_evt.type = AUDIO_SNDP_DECAY_EVT;
                decay_evt.state = sound_state;
                decay_delta = AudioSynth_Update_0065(sound->envelope->attack_time, sound_state->pitch);
                AudioSynth_Update_0015(&sndp->evtq, &decay_evt, decay_delta);
            }
            break;

        case AUDIO_SNDP_STOP_EVT:
            if ((sound_state->state == AUDIO_SNDP_STATE_PLAYING) && (sound != NULL)) {
                s32 release_delta = AudioSynth_Update_0065(sound->envelope->release_time, sound_state->pitch);

                AudioSynth_Update_0081(sndp->drvr, sound_state->voice, 0, release_delta);
                if (release_delta != 0) {
                    SwarmSndpEvent end_evt = {0};

                    end_evt.type = AUDIO_SNDP_END_EVT;
                    end_evt.state = sound_state;
                    AudioSynth_Update_0015(&sndp->evtq, &end_evt, release_delta);
                    sound_state->state = AUDIO_SNDP_STATE_STOPPING;
                } else {
                    AudioSynth_EndSound(sndp, sound_state);
                }
            }
            break;

        case AUDIO_SNDP_PAN_EVT:
            sound_state->pan = evt->msg.pan;
            if ((sound_state->state == AUDIO_SNDP_STATE_PLAYING) && (sound != NULL)) {
                u8 pan = AudioSynth_ComputePan(sound_state, sound);

                AudioSynth_Update_0078(sndp->drvr, sound_state->voice, (s32)pan);
            }
            break;

        case AUDIO_SNDP_PITCH_EVT: {
            f32 pitch = evt->msg.pitch;

            if (pitch < AUDIO_SNDP_MIN_PITCH) {
                pitch = AUDIO_SNDP_MIN_PITCH;
            }
            sound_state->pitch = pitch;
            if (sound_state->state == AUDIO_SNDP_STATE_PLAYING) {
                AudioSynth_Update_0079(sndp->drvr, sound_state->voice, sound_state->pitch);
            }
            break;
        }

        case AUDIO_SNDP_FXMIX_EVT:
            sound_state->fx_mix = evt->msg.fx_mix;
            if (sound_state->state == AUDIO_SNDP_STATE_PLAYING) {
                AudioSynth_Update_0077(sndp->drvr, sound_state->voice, (s8)sound_state->fx_mix);
            }
            break;

        case AUDIO_SNDP_VOL_EVT:
            sound_state->vol = evt->msg.vol;
            if ((sound_state->state == AUDIO_SNDP_STATE_PLAYING) && (sound != NULL)) {
                s16 decay_vol = AudioSynth_ScaleVolume(sound->envelope->decay_volume, sound_state->vol);

                AudioSynth_Update_0081(sndp->drvr, sound_state->voice, decay_vol, AUDIO_SNDP_VOL_UPDATE_US);
            }
            break;

        case AUDIO_SNDP_DECAY_EVT: {
            SwarmSndpEnvelope *env = sound->envelope;

            if (env->decay_time != AUDIO_SNDP_NO_DECAY) {
                SwarmSndpEvent stop_evt = {0};
                s16 decay_vol = AudioSynth_ScaleVolume(env->decay_volume, sound_state->vol);
                s32 decay_delta = AudioSynth_Update_0065(env->decay_time, sound_state->pitch);

                AudioSynth_Update_0081(sndp->drvr, sound_state->voice, decay_vol, decay_delta);
                stop_evt.type = AUDIO_SNDP_STOP_EVT;
                stop_evt.state = sound_state;
                AudioSynth_Update_0015(&sndp->evtq, &stop_evt, decay_delta);
            }
            break;
        }

        case AUDIO_SNDP_END_EVT:
            AudioSynth_EndSound(sndp, sound_state);
            break;

        case AUDIO_SNDP_API_EVT:
        default:
            break;
    }

    return 0;
}

void AudioSynth_Update_0063(void *player_raw) {
    SwarmSndPlayer *sndp = player_raw;
    s32 delta;

    do {
        if (sndp->cur_event.type == AUDIO_SNDP_API_EVT) {
            SwarmSndpEvent api_evt = {0};

            api_evt.type = AUDIO_SNDP_API_EVT;
            AudioSynth_Update_0015(&sndp->evtq, &api_evt, sndp->frame_time);
        } else {
            AudioSynth_Dispatch_0062(sndp, (s32)(uintptr_t)&sndp->cur_event);
        }
        delta = AudioSynth_Update_0014(&sndp->evtq, &sndp->cur_event);
        sndp->next_delta = delta;
    } while (delta == 0);

    sndp->cur_time += delta;
}

void AudioSynth_Update_0064(void *evtq_raw, s32 state_addr) {
    SwarmSndpQueueView *evtq = evtq_raw;
    s32 saved_mask = __osSdkHelper_103(1);
    void *cur_raw = evtq->alloc_list.next;

    while (cur_raw != NULL) {
        SwarmSndpEventNode *cur = cur_raw;
        void *next_raw = cur->node.next;
        SwarmSndpEventNode *next = next_raw;

        if ((s32)(uintptr_t)cur->evt.state == state_addr) {
            if (next != NULL) {
                next->delta += cur->delta;
            }
            SwarmListNode_Unlink(&cur->node);
            SwarmListNode_InsertAfter(&cur->node, &evtq->free_list);
        }
        cur_raw = next_raw;
    }

    __osSdkHelper_103(saved_mask);
}

s32 AudioSynth_Update_0065(s32 time_us, f32 pitch) {
    f64 scaled;

    if (pitch == 0.0f) {
        __osSdkHelper_069("EX", "audio/sndplayer.c", 0x11D);
    }

    scaled = (f64)((f32)time_us / pitch);
    if (scaled > AUDIO_SNDP_MAX_TIME_F64) {
        return AUDIO_SNDP_MAX_TIME_US;
    }
    return (s32)scaled;
}

void AudioSynth_Update_0066(void *player_raw) {
    SwarmSndPlayer *sndp = player_raw;
    SwarmSndpSoundState *sound_state = &sndp->snd_state[sndp->target];

    if (sound_state->state == AUDIO_SNDP_STATE_STOPPED) {
        SwarmSndpEvent evt = {0};

        evt.type = AUDIO_SNDP_PLAY_EVT;
        evt.state = sound_state;
        AudioSynth_Update_0015(&sndp->evtq, &evt, 0);
    }
}

void AudioSynth_Update_0067(void *player_raw, s8 fx_mix) {
    SwarmSndPlayer *sndp = player_raw;
    SwarmSndpEvent evt = {0};

    evt.type = AUDIO_SNDP_FXMIX_EVT;
    evt.msg.fx_mix = (u8)fx_mix;
    AudioSynth_PostTargetEvent(sndp, &evt);
}

void AudioSynth_Update_0068(void *player_raw, s8 pan) {
    SwarmSndPlayer *sndp = player_raw;
    SwarmSndpEvent evt = {0};

    evt.type = AUDIO_SNDP_PAN_EVT;
    evt.msg.pan = (u8)pan;
    AudioSynth_PostTargetEvent(sndp, &evt);
}

void AudioSynth_Update_0069(void *player_raw, s32 pitch_bits) {
    SwarmSndPlayer *sndp = player_raw;
    SwarmSndpEvent evt = {0};

    evt.type = AUDIO_SNDP_PITCH_EVT;
    evt.msg.pitch_bits = pitch_bits;
    AudioSynth_PostTargetEvent(sndp, &evt);
}

void AudioSynth_Get_0070(void *player_raw, s16 sound_id, s32 priority) {
    SwarmSndPlayer *sndp = player_raw;

    sndp->snd_state[sound_id].priority = (s16)(priority & 0xFF);
}

void SwarmTaskControl_SetStateCode(SwarmTaskControl *task, s16 state_code) {
    task->state_code = state_code;
}

void AudioSynth_Update_0071(void *player_raw, s16 vol) {
    SwarmSndPlayer *sndp = player_raw;
    SwarmSndpEvent evt = {0};

    evt.type = AUDIO_SNDP_VOL_EVT;
    evt.msg.vol = vol;
    AudioSynth_PostTargetEvent(sndp, &evt);
}

s32 SwarmTaskRunner_DispatchStateEvent(SwarmTaskRunner *runner) {
    SwarmTaskEvent event;

    event.event_type = 1;
    event.entry = &runner->entries[runner->state_index];
    return AudioSynth_Update_0015(runner->target_data, &event, 0);
}

void AudioSynth_Update_0072(void *drvr_raw, void *client_raw) {
    SwarmSynthDriverView *drvr = drvr_raw;
    SwarmSndPlayer *client = client_raw;
    s32 saved_mask = __osSdkHelper_103(1);

    client->samples_left = drvr->cur_samples;
    client->next = drvr->head;
    drvr->head = client;
    __osSdkHelper_103(saved_mask);
}
