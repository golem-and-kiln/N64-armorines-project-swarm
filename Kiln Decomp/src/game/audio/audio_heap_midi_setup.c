/* Audio heap allocator, sequence player setup, event dispatch, and MIDI message handler. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "audio/audio_heap_midi_setup.h"

/* Retires a voice immediately by stopping, freeing, detaching oscillators, and recycling state. */
static void AudioSynth_RetireVoice(AudioSeqPlayer *player, AudioSeqVoiceState *vs) {
    AudioSynth_Update_0084(player->drvr, &vs->voice);
    AudioSynth_Update_0076(player->drvr, &vs->voice);
    if (vs->flags != 0U) {
        AudioSynth_Update_0038(player, vs);
    }
    AudioSynth_Get_0026(player, (s32)(uintptr_t)&vs->voice);
}

/* Schedules the next sequence clock tick if the player is active and more events remain. */
static void AudioSynth_ScheduleNextTick(AudioSeqPlayer *player) {
    AudioSeqMidiFile *seq = player->target;
    s32 delta_ticks;

    if ((player->state == AUDIO_SEQ_STATE_PLAYING) && (seq != NULL) &&
        (AudioSynth_Update_0050(seq, &delta_ticks) & 0xFF)) {
        AudioSeqPlayerEvent clock_evt = {0};

        if ((player->loop_count != 0) &&
            ((AudioSynth_Stub_0044(seq) + delta_ticks) >= player->loop_end->end_ticks)) {
            AudioSynth_Get_0048(seq, player->loop_start);
            if (player->loop_count != -1) {
                player->loop_count--;
            }
        }
        clock_evt.type = AUDIO_SEQ_EVT_CLOCK;
        AudioSynth_Update_0015(&player->evtq, &clock_evt, delta_ticks * player->uspt);
    }
}

/* Updates volume and remaining envelope time on a synthesizer voice. */
static void AudioSynth_ApplyVoiceVolume(AudioSeqPlayer *player, AudioSeqVoiceState *vs) {
    s16 vol = AudioSynth_Get_0030(vs, player);
    s32 time_left = AudioSynth_Get_0031(vs, player->cur_time);

    AudioSynth_Update_0081(player->drvr, &vs->voice, vol, time_left);
}

/* Releases a voice if not already sustained, or marks it pending release while sustained. */
static void AudioSynth_ReleaseVoiceOrDefer(AudioSeqPlayer *player, AudioSeqVoiceState *vs) {
    if (vs->phase == AUDIO_SEQ_VOICE_SUSTAINED) {
        vs->phase = AUDIO_SEQ_VOICE_RELEASE_PENDING;
        return;
    }
    vs->phase = AUDIO_SEQ_VOICE_RELEASING;
    AudioSynth_Update_0037(player, &vs->voice, vs->sound->envelope->release_time);
}

/* Handles MIDI Control Change messages (volume, pan, priority, sustain, FX mix). */
static void AudioSynth_HandleControlChange(AudioSeqPlayer *player, u8 chan, u8 controller, u8 value) {
    AudioSeqChanState *chan_entry = &player->chan_state[chan];
    AudioSeqVoiceState *vs;

    switch (controller) {
        case AUDIO_MIDI_CC_VOL:
            chan_entry->vol = value;
            for (vs = player->valloc_list; vs != NULL; vs = vs->next) {
                if ((vs->channel == chan) && (vs->env_phase != AUDIO_SEQ_ENV_RELEASE)) {
                    AudioSynth_ApplyVoiceVolume(player, vs);
                }
            }
            break;

        case AUDIO_MIDI_CC_PAN:
            chan_entry->pan = value;
            for (vs = player->valloc_list; vs != NULL; vs = vs->next) {
                if (vs->channel == chan) {
                    AudioSynth_Update_0078(player->drvr, &vs->voice,
                                           AudioSynth_Get_0032(vs, player) & 0xFF);
                }
            }
            break;

        case AUDIO_MIDI_CC_PRIORITY:
            chan_entry->priority = value;
            break;

        case AUDIO_MIDI_CC_SUSTAIN:
            chan_entry->sustain = value;
            for (vs = player->valloc_list; vs != NULL; vs = vs->next) {
                if ((vs->channel == chan) && (vs->phase != AUDIO_SEQ_VOICE_RELEASING)) {
                    if (value >= AUDIO_MIDI_SUSTAIN_THRESH) {
                        if (vs->phase == AUDIO_SEQ_VOICE_ACTIVE) {
                            vs->phase = AUDIO_SEQ_VOICE_SUSTAINED;
                        }
                    } else if (vs->phase == AUDIO_SEQ_VOICE_SUSTAINED) {
                        vs->phase = AUDIO_SEQ_VOICE_ACTIVE;
                    } else if (vs->phase == AUDIO_SEQ_VOICE_RELEASE_PENDING) {
                        vs->phase = AUDIO_SEQ_VOICE_RELEASING;
                        AudioSynth_Update_0037(player, &vs->voice,
                                               vs->sound->envelope->release_time);
                    }
                }
            }
            break;

        case AUDIO_MIDI_CC_FXMIX:
            chan_entry->fx_mix = value;
            for (vs = player->valloc_list; vs != NULL; vs = vs->next) {
                if (vs->channel == chan) {
                    AudioSynth_Update_0077(player->drvr, &vs->voice, (s8)value);
                }
            }
            break;

        default:
            break;
    }
}

void AudioSynth_Update_0017(void *evtq_raw, s16 event_type) {
    AudioSeqEventQueue *evtq = evtq_raw;
    s32 saved_mask = __osSdkHelper_103(1);
    void *cur_raw = evtq->alloc_list.next;

    while (cur_raw != NULL) {
        AudioSeqEventNode *cur = cur_raw;
        void *next_raw = cur->node.next;
        AudioSeqEventNode *next = next_raw;

        if (cur->evt.type == event_type) {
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

void AudioSynth_Get_0018(void *src_raw, void *dst_raw, s32 len) {
    const u8 *src = src_raw;
    u8 *dst = dst_raw;
    s32 i;

    for (i = 0; i < len; i++) {
        dst[i] = src[i];
    }
}

void *AudioSynth_Get_0019(s32 file, s32 line, s32 heap_addr, s32 count, s32 size) {
    AudioHeap *heap = (AudioHeap *)(uintptr_t)heap_addr;
    s32 aligned_bytes;
    u32 next_cur;
    u32 alloc_addr = 0U;

    (void)file;
    (void)line;

    aligned_bytes = ((count * size) + (s32)AUDIO_HEAP_ALIGN_MASK) & ~(s32)AUDIO_HEAP_ALIGN_MASK;
    next_cur = heap->cur + (u32)aligned_bytes;
    if (next_cur <= (heap->base + (u32)heap->len)) {
        alloc_addr = heap->cur;
        heap->cur = next_cur;
    }
    return (AudioHeapBlock *)(uintptr_t)alloc_addr;
}

s32 AudioSynth_Update_0020(s32 heap_addr, s32 base_addr, s32 len) {
    AudioHeap *heap = (AudioHeap *)(uintptr_t)heap_addr;
    u32 align_pad = AUDIO_HEAP_ALIGN_BYTES - ((u32)base_addr & AUDIO_HEAP_ALIGN_MASK);

    if (align_pad != AUDIO_HEAP_ALIGN_BYTES) {
        heap->base = (u32)base_addr + align_pad;
    } else {
        heap->base = (u32)base_addr;
    }

    heap->len = len;
    heap->cur = heap->base;
    heap->count = 0;
    return (s32)heap->base;
}

void AudioSynth_Update_0021(void *player_raw, void *config_raw) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqConfig *config = config_raw;
    s32 heap = config->heap;
    void *events_ptr;
    AudioSeqVoiceState *voices;
    s32 i;

    player->chan_mask = 0xFFU;
    player->uspt = AUDIO_SEQ_DEFAULT_USPT;
    player->bank = NULL;
    player->target = NULL;
    player->next_delta = 0;
    player->state = AUDIO_SEQ_STATE_STOPPED;
    player->vol = 0x7FFF;
    player->drvr = gHeapAllocator;
    player->frame_time = AUDIO_SEQ_DEFAULT_FRAME_US;
    player->cur_time = 0;
    player->debug_flags = config->debug_flags;
    player->init_osc = config->init_osc;
    player->update_osc = config->update_osc;
    player->loop_start = NULL;
    player->loop_end = NULL;
    player->loop_count = 0;
    player->cur_event.type = AUDIO_SEQ_EVT_API;
    player->stop_osc = config->stop_osc;
    player->max_channels = config->max_channels;

    player->chan_state = AudioSynth_Get_0019(0, 0, heap, (s32)config->max_channels,
                                             (s32)sizeof(AudioSeqChanState));
    AudioSynth_Calc_0034(player);

    voices = AudioSynth_Get_0019(0, 0, heap, config->max_voices,
                                 (s32)sizeof(AudioSeqVoiceState));
    player->vfree_list = NULL;
    for (i = 0; i < config->max_voices; i++) {
        voices[i].next = player->vfree_list;
        player->vfree_list = &voices[i];
    }

    player->valloc_list = NULL;
    player->valloc_tail = NULL;

    events_ptr = AudioSynth_Get_0019(0, 0, heap, config->max_events,
                                     (s32)sizeof(AudioSeqEventNode));
    AudioSynth_Update_0013(&player->evtq, (s32)(uintptr_t)events_ptr, config->max_events);

    player->next = NULL;
    player->handler = AudioSynth_Dispatch_0022;
    player->client_data = player;
    AudioSynth_Update_0072(gHeapAllocator, player);
}

s32 AudioSynth_Dispatch_0022(s32 player_addr) {
    AudioSeqPlayer *player = (AudioSeqPlayer *)(uintptr_t)player_addr;
    s32 next_delta;

    do {
        switch (player->cur_event.type) {
            case AUDIO_SEQ_EVT_CLOCK:
                AudioSynth_Update_0023(player);
                break;

            case AUDIO_SEQ_EVT_MIDI:
                AudioSynth_Update_0024(player, &player->cur_event);
                break;

            case AUDIO_SEQ_EVT_NOTE_END: {
                AudioSeqSynthVoice *voice = player->cur_event.msg.note_end.voice;
                AudioSeqVoiceState *vs = voice->client_data;

                AudioSynth_RetireVoice(player, vs);
                break;
            }

            case AUDIO_SEQ_EVT_ENV: {
                AudioSeqSynthVoice *voice = player->cur_event.msg.env.voice;
                AudioSeqVoiceState *vs = voice->client_data;
                s32 env_time = player->cur_event.msg.env.time;

                if (vs->env_phase == AUDIO_SEQ_ENV_ATTACK) {
                    vs->env_phase = AUDIO_SEQ_ENV_DECAY;
                }
                vs->env_gain = player->cur_event.msg.env.gain;
                vs->env_end_time = player->cur_time + env_time;
                AudioSynth_Update_0081(player->drvr, voice,
                                       AudioSynth_Get_0030(vs, player), env_time);
                break;
            }

            case AUDIO_SEQ_EVT_TEMPO:
                AudioSynth_Update_0040(player, &player->cur_event);
                break;

            case AUDIO_SEQ_EVT_API: {
                AudioSeqPlayerEvent api_evt = {0};

                api_evt.type = AUDIO_SEQ_EVT_API;
                AudioSynth_Update_0015(&player->evtq, &api_evt, player->frame_time);
                break;
            }

            case AUDIO_SEQ_EVT_VOL: {
                AudioSeqVoiceState *vs;

                player->vol = player->cur_event.msg.vol;
                for (vs = player->valloc_list; vs != NULL; vs = vs->next) {
                    AudioSynth_ApplyVoiceVolume(player, vs);
                }
                break;
            }

            case AUDIO_SEQ_EVT_LOOP:
                player->loop_start = player->cur_event.msg.loop.start;
                player->loop_end = player->cur_event.msg.loop.end;
                player->loop_count = player->cur_event.msg.loop.count;
                break;

            case AUDIO_SEQ_EVT_PRIORITY: {
                u8 chan = player->cur_event.msg.prio.chan;

                player->chan_state[chan].priority = player->cur_event.msg.prio.priority;
                break;
            }

            case AUDIO_SEQ_EVT_SEQ:
                if (player->state == AUDIO_SEQ_STATE_PLAYING) {
                    __osSdkHelper_069("EX", "audio/seqplayer.c", 0x128, NULL);
                }
                player->target = player->cur_event.msg.seq;
                AudioSynth_Calc_0041(player, AUDIO_SEQ_DEFAULT_TEMPO_US);
                if (player->bank != NULL) {
                    AudioSynth_Update_0033(player, player->bank);
                }
                break;

            case AUDIO_SEQ_EVT_BANK:
                if (player->state != AUDIO_SEQ_STATE_STOPPED) {
                    __osSdkHelper_069("EX", "audio/seqplayer.c", 0x131, NULL);
                }
                player->bank = player->cur_event.msg.bank;
                AudioSynth_Update_0033(player, player->bank);
                break;

            case AUDIO_SEQ_EVT_PLAY:
                if (player->state != AUDIO_SEQ_STATE_PLAYING) {
                    player->state = AUDIO_SEQ_STATE_PLAYING;
                    AudioSynth_Update_0039(player);
                }
                break;

            case AUDIO_SEQ_EVT_STOP:
                if (player->state == AUDIO_SEQ_STATE_STOPPING) {
                    while (player->valloc_list != NULL) {
                        AudioSynth_RetireVoice(player, player->valloc_list);
                    }
                    player->cur_time = 0;
                    player->state = AUDIO_SEQ_STATE_STOPPED;
                }
                break;

            case AUDIO_SEQ_EVT_STOPPING:
                if (player->state == AUDIO_SEQ_STATE_PLAYING) {
                    AudioSeqVoiceState *vs;
                    AudioSeqPlayerEvent stop_evt = {0};

                    AudioSynth_Update_0017(&player->evtq, AUDIO_SEQ_EVT_CLOCK);
                    AudioSynth_Update_0017(&player->evtq, AUDIO_SEQ_EVT_MIDI);

                    for (vs = player->valloc_list; vs != NULL; vs = vs->next) {
                        if (AudioSynth_Update_0027(player, (s32)(uintptr_t)&vs->voice,
                                                   AUDIO_SEQ_STOP_RELEASE_US) & 0xFF) {
                            AudioSynth_Update_0037(player, &vs->voice, AUDIO_SEQ_STOP_RELEASE_US);
                        }
                    }

                    player->state = AUDIO_SEQ_STATE_STOPPING;
                    stop_evt.type = AUDIO_SEQ_EVT_STOP;
                    AudioSynth_Update_0015(&player->evtq, &stop_evt, AUDIO_SEQ_DELTA_APPEND_END);
                }
                break;

            case AUDIO_SEQ_EVT_OSC_TREMOLO: {
                AudioSeqVoiceState *vs = player->cur_event.msg.osc.voice_state;
                void *osc_state = player->cur_event.msg.osc.osc_state;
                f32 trem_val;
                s32 osc_delta;
                AudioSeqPlayerEvent osc_evt = {0};

                osc_delta = player->update_osc(osc_state, &trem_val);
                vs->tremolo = (u8)(u32)trem_val;
                AudioSynth_ApplyVoiceVolume(player, vs);

                osc_evt.type = AUDIO_SEQ_EVT_OSC_TREMOLO;
                osc_evt.msg.osc.voice_state = vs;
                osc_evt.msg.osc.osc_state = osc_state;
                AudioSynth_Update_0015(&player->evtq, &osc_evt, osc_delta);
                break;
            }

            case AUDIO_SEQ_EVT_OSC_VIBRATO: {
                AudioSeqVoiceState *vs = player->cur_event.msg.osc.voice_state;
                void *osc_state = player->cur_event.msg.osc.osc_state;
                u8 chan = player->cur_event.msg.osc.chan;
                f32 vib_val;
                s32 osc_delta;
                AudioSeqPlayerEvent osc_evt = {0};

                osc_delta = player->update_osc(osc_state, &vib_val);
                vs->vibrato = vib_val;
                AudioSynth_Update_0079(player->drvr, &vs->voice,
                                       vs->pitch * vib_val * player->chan_state[chan].pitch_bend);

                osc_evt.type = AUDIO_SEQ_EVT_OSC_VIBRATO;
                osc_evt.msg.osc.voice_state = vs;
                osc_evt.msg.osc.osc_state = osc_state;
                osc_evt.msg.osc.chan = chan;
                AudioSynth_Update_0015(&player->evtq, &osc_evt, osc_delta);
                break;
            }

            case AUDIO_SEQ_EVT_NOP:
            case AUDIO_SEQ_EVT_RESERVED_12:
            case AUDIO_SEQ_EVT_RESERVED_13:
            case AUDIO_SEQ_EVT_RESERVED_14:
            case AUDIO_SEQ_EVT_RESERVED_15:
                break;

            default:
                __osSdkHelper_069("EX", "audio/seqplayer.c", 0x13B, NULL);
                break;
        }

        next_delta = AudioSynth_Update_0014(&player->evtq, &player->cur_event);
        player->next_delta = next_delta;
    } while (next_delta == 0);

    player->cur_time += next_delta;
    return next_delta;
}

void AudioSynth_Update_0023(void *player_raw) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqPlayerEvent seq_evt = {0};

    if (player->target == NULL) {
        return;
    }

    AudioSynth_Update_0042(player->target, &seq_evt);

    switch (seq_evt.type) {
        case AUDIO_MIDI_EVT_MIDI:
            AudioSynth_Update_0024(player, &seq_evt);
            if (player->state == AUDIO_SEQ_STATE_PLAYING) {
                AudioSynth_ScheduleNextTick(player);
            }
            break;

        case AUDIO_MIDI_EVT_TEMPO:
            AudioSynth_Update_0040(player, &seq_evt);
            AudioSynth_ScheduleNextTick(player);
            break;

        case AUDIO_MIDI_EVT_END: {
            AudioSeqPlayerEvent stop_evt = {0};

            player->state = AUDIO_SEQ_STATE_STOPPING;
            stop_evt.type = AUDIO_SEQ_EVT_STOP;
            AudioSynth_Update_0015(&player->evtq, &stop_evt, AUDIO_SEQ_DELTA_APPEND_END);
            break;
        }

        default:
            __osSdkHelper_069("EX", "audio/seqplayer.c", 0x19C, NULL);
            break;
    }
}

void AudioSynth_Update_0024(void *player_raw, void *evt_raw) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqPlayerEvent *evt = evt_raw;
    u8 status;
    u8 byte1;
    u8 byte2;
    u8 chan;
    u8 cmd;
    AudioSeqVoiceState *vs;

    if ((u32)(evt->type - 1) >= 2U) {
        __osSdkHelper_069("EX", "audio/seqplayer.c", 0x1B4, NULL);
    }

    status = evt->msg.midi.status;
    byte1 = evt->msg.midi.byte1;
    byte2 = evt->msg.midi.byte2;
    chan = status & AUDIO_MIDI_CHAN_MASK;
    cmd = status & AUDIO_MIDI_CMD_MASK;

    switch (cmd) {
        case AUDIO_MIDI_CMD_NOTE_ON:
            if (byte2 != 0U) {
                AudioSeqSound *sound;
                AudioSeqVoiceConfig voice_cfg = {0};
                AudioSeqKeyMap *key_map;
                AudioSeqEnvelope *env;
                AudioSeqInstrument *inst;
                AudioSeqChanState *chan_entry;
                AudioSeqPlayerEvent env_evt = {0};
                void *osc_state;
                f32 osc_val;
                s32 osc_delta;
                s16 cents;
                s16 vol;
                s32 pan;

                if (player->state != AUDIO_SEQ_STATE_PLAYING) {
                    break;
                }

                sound = AudioSynth_Update_0029(player, (s32)byte1, (s32)byte2, (s32)chan);
                if (sound == NULL) {
                    break;
                }

                voice_cfg.priority = (s16)player->chan_state[chan].priority;
                voice_cfg.fx_bus = 0;
                voice_cfg.unity_pitch = 0;

                vs = AudioSynth_Get_0025(player, (s32)byte1, (s32)byte2, (s32)chan);
                if (vs == NULL) {
                    break;
                }

                AudioSynth_Update_0073(player->drvr, &vs->voice, &voice_cfg);
                vs->sound = sound;
                vs->env_phase = AUDIO_SEQ_ENV_ATTACK;
                vs->phase = (player->chan_state[chan].sustain < AUDIO_MIDI_SUSTAIN_THRESH)
                                ? AUDIO_SEQ_VOICE_ACTIVE
                                : AUDIO_SEQ_VOICE_SUSTAINED;

                key_map = sound->key_map;
                cents = (s16)((s32)key_map->detune +
                              (((s32)byte1 - (s32)key_map->key_base) * 100));
                vs->pitch = AudioSynth_Calc_0005((s32)cents);

                env = sound->envelope;
                vs->env_gain = env->attack_volume;
                vs->flags = 0U;
                vs->env_end_time = player->cur_time + env->attack_time;

                chan_entry = &player->chan_state[chan];
                inst = chan_entry->instrument;

                osc_val = AUDIO_MIDI_TREMOLO_INIT;
                if ((inst->trem_type != 0U) && (player->init_osc != NULL)) {
                    osc_delta = player->init_osc(&osc_state, &osc_val, (s32)inst->trem_type,
                                                 (s32)inst->trem_rate, (s32)inst->trem_depth,
                                                 (s32)inst->trem_delay);
                    if (osc_delta != 0) {
                        AudioSeqPlayerEvent osc_evt = {0};

                        osc_evt.type = AUDIO_SEQ_EVT_OSC_TREMOLO;
                        osc_evt.msg.osc.voice_state = vs;
                        osc_evt.msg.osc.osc_state = osc_state;
                        AudioSynth_Update_0015(&player->evtq, &osc_evt, osc_delta);
                        vs->flags |= AUDIO_SEQ_OSC_FLAG_TREMOLO;
                    }
                }
                vs->tremolo = (u8)(u32)osc_val;

                osc_val = AUDIO_MIDI_VIBRATO_INIT;
                if ((inst->vib_type != 0U) && (player->init_osc != NULL)) {
                    osc_delta = player->init_osc(&osc_state, &osc_val, (s32)inst->vib_type,
                                                 (s32)inst->vib_rate, (s32)inst->vib_depth,
                                                 (s32)inst->vib_delay);
                    if (osc_delta != 0) {
                        AudioSeqPlayerEvent osc_evt = {0};

                        osc_evt.type = AUDIO_SEQ_EVT_OSC_VIBRATO;
                        osc_evt.msg.osc.voice_state = vs;
                        osc_evt.msg.osc.osc_state = osc_state;
                        osc_evt.msg.osc.chan = chan;
                        AudioSynth_Update_0015(&player->evtq, &osc_evt, osc_delta);
                        vs->flags |= AUDIO_SEQ_OSC_FLAG_VIBRATO;
                    }
                }
                vs->vibrato = osc_val;

                pan = AudioSynth_Get_0032(vs, player);
                vol = AudioSynth_Get_0030(vs, player);
                AudioSynth_Update_0083(player->drvr, &vs->voice,
                                       (s32)(uintptr_t)sound->wavetable,
                                       vs->pitch * chan_entry->pitch_bend * osc_val, (s32)vol,
                                       pan & 0xFF, (s32)chan_entry->fx_mix, env->attack_time);

                env_evt.type = AUDIO_SEQ_EVT_ENV;
                env_evt.msg.env.voice = &vs->voice;
                env_evt.msg.env.time = env->decay_time;
                env_evt.msg.env.gain = env->decay_volume;
                AudioSynth_Update_0015(&player->evtq, &env_evt, env->attack_time);
            } else {
                vs = AudioSynth_Get_0028(player, (s32)byte1, (s32)chan);
                if (vs != NULL) {
                    AudioSynth_ReleaseVoiceOrDefer(player, vs);
                }
            }
            break;

        case AUDIO_MIDI_CMD_NOTE_OFF:
            vs = AudioSynth_Get_0028(player, (s32)byte1, (s32)chan);
            if (vs != NULL) {
                AudioSynth_ReleaseVoiceOrDefer(player, vs);
            }
            break;

        case AUDIO_MIDI_CMD_POLY_PRESSURE:
            vs = AudioSynth_Get_0028(player, (s32)byte1, (s32)chan);
            if (vs != NULL) {
                vs->velocity = byte2;
                AudioSynth_ApplyVoiceVolume(player, vs);
            }
            break;

        case AUDIO_MIDI_CMD_CHAN_PRESSURE:
            for (vs = player->valloc_list; vs != NULL; vs = vs->next) {
                if (vs->channel == chan) {
                    vs->velocity = byte1;
                    AudioSynth_ApplyVoiceVolume(player, vs);
                }
            }
            break;

        case AUDIO_MIDI_CMD_CTRL_CHANGE:
            AudioSynth_HandleControlChange(player, chan, byte1, byte2);
            break;

        case AUDIO_MIDI_CMD_PROG_CHANGE:
            if (player->bank == NULL) {
                __osSdkHelper_069("EX", "audio/seqplayer.c", 0x2CA, NULL);
            }
            if ((s32)byte1 < (s32)player->bank->inst_count) {
                AudioSynth_Get_0036(player, player->bank->inst_array[byte1], (s32)chan);
            }
            break;

        case AUDIO_MIDI_CMD_PITCH_BEND: {
            s32 bend_cents = (s32)player->chan_state[chan].bend_range *
                             ((((s32)byte2 << 7) + (s32)byte1) - AUDIO_MIDI_BEND_CENTER);
            f32 pitch_bend = AudioSynth_Calc_0005((s32)(s16)(bend_cents / AUDIO_MIDI_BEND_CENTER));

            player->chan_state[chan].pitch_bend = pitch_bend;
            for (vs = player->valloc_list; vs != NULL; vs = vs->next) {
                if (vs->channel == chan) {
                    AudioSynth_Update_0079(player->drvr, &vs->voice,
                                           vs->pitch * pitch_bend * vs->vibrato);
                }
            }
            break;
        }

        default:
            break;
    }
}

void *AudioSynth_Get_0025(void *player_raw, s32 key, s32 vel, s32 chan) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqVoiceState *vs = player->vfree_list;

    if (vs != NULL) {
        player->vfree_list = vs->next;
        vs->next = NULL;
        if (player->valloc_list == NULL) {
            player->valloc_list = vs;
        } else {
            player->valloc_tail->next = vs;
        }
        player->valloc_tail = vs;
        vs->channel = (u8)chan;
        vs->key = (u8)key;
        vs->velocity = (u8)vel;
        vs->voice.client_data = vs;
    }
    return vs;
}

void AudioSynth_Get_0026(void *player_raw, s32 voice_addr) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqSynthVoice *target_voice = (AudioSeqSynthVoice *)(uintptr_t)voice_addr;
    AudioSeqVoiceState *cur = player->valloc_list;
    AudioSeqVoiceState *prev = NULL;

    while (cur != NULL) {
        if (&cur->voice == target_voice) {
            if (prev != NULL) {
                prev->next = cur->next;
            } else {
                player->valloc_list = cur->next;
            }
            if (cur == player->valloc_tail) {
                player->valloc_tail = prev;
            }
            cur->next = player->vfree_list;
            player->vfree_list = cur;
            break;
        }
        prev = cur;
        cur = cur->next;
    }
}

s32 AudioSynth_Update_0027(void *player_raw, s32 voice_addr, s32 max_time) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqSynthVoice *target_voice = (AudioSeqSynthVoice *)(uintptr_t)voice_addr;
    s32 total_time = 0;
    void *cur_raw = player->evtq.alloc_list.next;

    while (cur_raw != NULL) {
        AudioSeqEventNode *cur = cur_raw;
        void *next_raw = cur->node.next;
        AudioSeqEventNode *next = next_raw;

        total_time += cur->delta;
        if ((cur->evt.type == AUDIO_SEQ_EVT_NOTE_END) &&
            (cur->evt.msg.note_end.voice == target_voice)) {
            if (total_time <= max_time) {
                return 0;
            }
            if (next != NULL) {
                next->delta += cur->delta;
            }
            SwarmListNode_Unlink(&cur->node);
            SwarmListNode_InsertAfter(&cur->node, &player->evtq.free_list);
            return 1;
        }
        cur_raw = next_raw;
    }

    return 1;
}

void *AudioSynth_Get_0028(void *player_raw, s32 key, s32 chan) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqVoiceState *cur = player->valloc_list;
    u8 target_key = (u8)(key & 0xFF);
    u8 target_chan = (u8)(chan & 0xFF);

    while (cur != NULL) {
        if ((cur->key == target_key) && (cur->channel == target_chan) &&
            (cur->phase != AUDIO_SEQ_VOICE_RELEASING) &&
            (cur->phase != AUDIO_SEQ_VOICE_RELEASE_PENDING)) {
            return cur;
        }
        cur = cur->next;
    }

    return NULL;
}
