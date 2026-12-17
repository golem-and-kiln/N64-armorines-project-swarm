/* Compressed MIDI sequence reader, time conversion utilities, and sequence player event dispatcher. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "boot/compressed_midi_reader.h"

/* Converts an unsigned 32-bit integer to f32 matching MIPS cvt.d.w + 2^32 adjustment. */
static f32 SysInit_U32ToF32(u32 value) {
    f64 wide = (f64)(s32)value;

    if ((s32)value < 0) {
        wide += CSEQ_U32_TO_F64_OFFSET;
    }
    return (f32)wide;
}

/* Converts a non-negative f32 value to signed 32-bit integer with full 32-bit range handling. */
static s32 SysInit_F32ToU32Bits(f32 value) {
    if (value >= CSEQ_SIGN_BOUNDARY_F32) {
        return (s32)((u32)(s32)(value - CSEQ_SIGN_BOUNDARY_F32) | CSEQ_SIGN_BIT_U32);
    }
    return (s32)value;
}

/* Stops and frees a synthesizer voice and cancels any active oscillator updates on it. */
static void SysInit_StopAndFreeVoice(SysInitCSeqPlayer *player, SysInitCSeqVoiceState *vstate) {
    void *voice = &vstate->voice;

    AudioSynth_Update_0084(player->drvr, voice);
    AudioSynth_Update_0076(player->drvr, voice);
    if (vstate->flags != 0U) {
        AudioSynth_Update_0038(player, vstate);
    }
    AudioSynth_Get_0026(player, (s32)(uintptr_t)voice);
}

/* Schedules the next compressed sequence clock event when playback is active. */
static void SysInit_ScheduleNextSeqEvent(SysInitCSeqPlayer *player) {
    u32 delta_ticks;

    if ((player->state == CSP_STATE_PLAYING) && (player->target != NULL) &&
        ((SysInit_Get_0056(player->target, &delta_ticks) & 0xFF) != 0)) {
        SysInitCSeqPlayerEvent clock_evt = {0};

        clock_evt.type = CSP_EVT_CLOCK;
        AudioSynth_Update_0015(&player->evtq, &clock_evt, (s32)delta_ticks * player->uspt);
    }
}

void SysInit_Update_0049(void * seq_raw, void * data_raw) {
    SysInitCSeq *seq = seq_raw;
    SysInitCSeqData *base = data_raw;
    u8 *base_bytes = data_raw;
    u32 track;

    seq->base = base;
    seq->valid_tracks = 0U;
    seq->last_delta_ticks = 0U;
    seq->cur_ticks = 0U;
    seq->delta_flag = 1;

    for (track = 0U; track < CSEQ_MAX_TRACKS; track++) {
        u32 offset = base->track_offset[track];

        seq->evt_sc[track] = 0U;
        seq->evt_b[track] = NULL;
        seq->evt_n[track] = 0U;

        if (offset != 0U) {
            seq->valid_tracks |= (1U << track);
            seq->cur_loc[track] = base_bytes + offset;
            seq->last_ticks[track] = (u32)SysInit_Update_0057((s32)(uintptr_t)seq, (s32)track);
        } else {
            seq->cur_loc[track] = NULL;
        }
    }

    seq->qnpt = 1.0f / SysInit_U32ToF32(seq->base->division);
}

void SysInit_Update_0050(void * seq_raw, void * evt_raw) {
    SysInitCSeq *seq = seq_raw;
    SysInitCSeqMidiEvent *evt = evt_raw;
    u32 first_time = 0xFFFFFFFFU;
    u32 first_track = 0U;
    u32 last_delta = seq->last_delta_ticks;
    u32 track;

    for (track = 0U; track < CSEQ_MAX_TRACKS; track++) {
        if (((seq->valid_tracks >> track) & 1U) != 0U) {
            if (seq->delta_flag != 0) {
                seq->last_ticks[track] -= last_delta;
            }
            if (seq->last_ticks[track] < first_time) {
                first_time = seq->last_ticks[track];
                first_track = track;
            }
        }
    }

    SysInit_Update_0046(seq, (s32)first_track, evt);
    evt->ticks = (s32)first_time;
    seq->last_delta_ticks = first_time;
    seq->cur_ticks += first_time;

    if (evt->type != CSEQ_EVT_TRACK_END) {
        seq->last_ticks[first_track] += (u32)SysInit_Update_0057((s32)(uintptr_t)seq, (s32)first_track);
    }

    seq->delta_flag = 1;
}

void * SysInit_Stub_0051(void * seq_raw) {
    SysInitCSeq *seq = seq_raw;

    return (SysInitOpaqueWord *)(uintptr_t)seq->cur_ticks;
}

f32 SysInit_Calc_0052(void * seq_raw, s32 ticks, s32 tempo_bits) {
    SysInitCSeq *seq = seq_raw;
    f32 ticks_f = (f32)ticks;
    f32 tempo_f = SysInit_U32ToF32((u32)tempo_bits);
    f32 division_f = SysInit_U32ToF32(seq->base->division);

    return (ticks_f * tempo_f) / (division_f * CSEQ_US_PER_SECOND_F32);
}

s32 SysInit_Calc_0053(void * seq_raw, s32 sec_bits, s32 tempo_bits) {
    SysInitCSeq *seq = seq_raw;
    union {
        s32 bits;
        f32 value;
    } sec_conv;
    f32 division_f;
    f32 tempo_f;
    f32 raw_ticks;

    sec_conv.bits = sec_bits;
    division_f = SysInit_U32ToF32(seq->base->division) * CSEQ_US_PER_SECOND_F32;
    tempo_f = SysInit_U32ToF32((u32)tempo_bits);
    raw_ticks = (sec_conv.value * division_f) / tempo_f;

    return SysInit_F32ToU32Bits(raw_ticks);
}

void SysInit_Get_0054(void * seq_raw, void * marker_raw) {
    SysInitCSeq *seq = seq_raw;
    const SysInitCSeqMarker *marker = marker_raw;
    s32 track;

    seq->valid_tracks = marker->valid_tracks;
    seq->cur_ticks = marker->cur_ticks;
    seq->last_delta_ticks = marker->last_delta_ticks;

    for (track = 0; track < (s32)CSEQ_MAX_TRACKS; track++) {
        seq->cur_loc[track] = marker->cur_loc[track];
        seq->evt_b[track] = marker->evt_b[track];
        seq->evt_n[track] = marker->evt_n[track];
        seq->evt_sc[track] = marker->evt_sc[track];
        seq->last_ticks[track] = marker->last_ticks[track];
    }
}

void SysInit_Get_0055(void * seq_raw, void * marker_raw) {
    const SysInitCSeq *seq = seq_raw;
    SysInitCSeqMarker *marker = marker_raw;
    s32 track;

    marker->valid_tracks = seq->valid_tracks;
    marker->cur_ticks = seq->cur_ticks;
    marker->last_delta_ticks = seq->last_delta_ticks;

    for (track = 0; track < (s32)CSEQ_MAX_TRACKS; track++) {
        marker->cur_loc[track] = seq->cur_loc[track];
        marker->evt_b[track] = seq->evt_b[track];
        marker->evt_n[track] = seq->evt_n[track];
        marker->evt_sc[track] = seq->evt_sc[track];
        marker->last_ticks[track] = seq->last_ticks[track];
    }
}

s32 SysInit_Get_0056(void * seq_raw, void * out_ticks_raw) {
    SysInitCSeq *seq = seq_raw;
    u32 *out_ticks = out_ticks_raw;
    u32 first_time = 0xFFFFFFFFU;
    u32 last_delta = seq->last_delta_ticks;
    u32 track;

    if (seq->valid_tracks == 0U) {
        return 0;
    }

    for (track = 0U; track < CSEQ_MAX_TRACKS; track++) {
        if (((seq->valid_tracks >> track) & 1U) != 0U) {
            if (seq->delta_flag != 0) {
                seq->last_ticks[track] -= last_delta;
            }
            if (seq->last_ticks[track] < first_time) {
                first_time = seq->last_ticks[track];
            }
        }
    }

    seq->delta_flag = 0;
    *out_ticks = first_time;
    return 1;
}

s32 SysInit_Update_0057(s32 seq_addr, s32 track) {
    s32 value = (s32)SysInit_Get_0048(seq_addr, track);

    if ((value & 0x80) != 0) {
        u8 next_byte;

        value &= 0x7F;
        do {
            next_byte = SysInit_Get_0048(seq_addr, track);
            value = (value << 7) + (s32)(next_byte & 0x7FU);
        } while ((next_byte & 0x80U) != 0U);
    }

    return value;
}

void * SysInit_Stub_0058(void * player_raw) {
    SysInitCSeqPlayer *player = player_raw;

    return (SysInitOpaqueWord *)(uintptr_t)player->state;
}

void SysInit_Update_0059(void * player_raw, void * config_raw) {
    SysInitCSeqPlayer *player = player_raw;
    SysInitCSeqConfig *config = config_raw;
    s32 heap = config->heap;
    SysInitCSeqVoiceState *voice_pool;
    void *event_pool;
    s32 i;

    player->chan_mask = CSP_DEFAULT_CHAN_MASK;
    player->uspt = CSP_DEFAULT_USPT;
    player->vol = CSP_DEFAULT_VOL;
    player->bank = NULL;
    player->target = NULL;
    player->next_delta = 0;
    player->state = CSP_STATE_STOPPED;
    player->frame_time = CSP_DEFAULT_FRAME_TIME;
    player->cur_time = 0;
    player->drvr = gHeapAllocator;
    player->init_osc = config->init_osc;
    player->update_osc = config->update_osc;
    player->cur_event.type = CSP_EVT_API;
    player->stop_osc = config->stop_osc;
    player->max_channels = config->max_channels;
    player->chan_state = AudioSynth_Get_0019(
        0, 0, heap, (s32)config->max_channels, CSP_CHAN_STATE_SIZE);
    AudioSynth_Calc_0034(player);

    voice_pool = AudioSynth_Get_0019(
        0, 0, heap, config->max_voices, CSP_VOICE_STATE_SIZE);
    player->vfree_list = NULL;
    for (i = 0; i < config->max_voices; i++) {
        voice_pool[i].next = player->vfree_list;
        player->vfree_list = &voice_pool[i];
    }

    player->valloc_list = NULL;
    player->valloc_tail = NULL;
    event_pool = AudioSynth_Get_0019(0, 0, heap, config->max_events, CSP_EVENT_NODE_SIZE);
    AudioSynth_Update_0013(&player->evtq, (s32)(uintptr_t)event_pool, config->max_events);

    player->next = NULL;
    player->handler = SysInit_Dispatch_0060;
    player->client_data = player;
    AudioSynth_Update_0072(gHeapAllocator, player);
}

s32 SysInit_Dispatch_0060(s32 player_addr) {
    SysInitCSeqPlayer *player = (SysInitCSeqPlayer *)(uintptr_t)player_addr;
    s32 next_delta;

    do {
        switch (player->cur_event.type) {
            case CSP_EVT_CLOCK:
                SysInit_Dispatch_0061((s32)(uintptr_t)player);
                break;

            case CSP_EVT_API: {
                SysInitCSeqPlayerEvent api_evt = {0};

                api_evt.type = CSP_EVT_API;
                AudioSynth_Update_0015(&player->evtq, &api_evt, player->frame_time);
                break;
            }

            case 5: {
                SysInitCSeqSynthVoice *voice = player->cur_event.msg.note_end.voice;
                SysInitCSeqVoiceState *vstate = voice->client_data;

                SysInit_StopAndFreeVoice(player, vstate);
                break;
            }

            case 6: {
                SysInitCSeqSynthVoice *voice = player->cur_event.msg.env.voice;
                SysInitCSeqVoiceState *vstate = voice->client_data;
                s32 decay_time = player->cur_event.msg.env.decay_time;
                s16 vol;

                if (vstate->env_phase == 0U) {
                    vstate->env_phase = 1U;
                }
                vstate->env_end_time = player->cur_time + decay_time;
                vstate->env_gain = player->cur_event.msg.env.decay_volume;
                vol = AudioSynth_Get_0030(vstate, player);
                AudioSynth_Update_0081(player->drvr, voice, vol, decay_time);
                break;
            }

            case CSP_EVT_OSC_TREMOLO: {
                SysInitCSeqVoiceState *vstate = player->cur_event.msg.osc.voice_state;
                void *osc_state = player->cur_event.msg.osc.osc_state;
                f32 osc_val;
                s32 osc_delta = player->update_osc(osc_state, &osc_val);
                s16 vol;
                s32 time_left;
                SysInitCSeqPlayerEvent osc_evt = {0};

                vstate->tremolo = (u8)SysInit_F32ToU32Bits(osc_val);
                vol = AudioSynth_Get_0030(vstate, player);
                time_left = AudioSynth_Get_0031(vstate, player->cur_time);
                AudioSynth_Update_0081(player->drvr, &vstate->voice, vol, time_left);

                osc_evt.type = CSP_EVT_OSC_TREMOLO;
                osc_evt.msg.osc.voice_state = vstate;
                osc_evt.msg.osc.osc_state = osc_state;
                AudioSynth_Update_0015(&player->evtq, &osc_evt, osc_delta);
                break;
            }

            case CSP_EVT_OSC_VIBRATO: {
                SysInitCSeqVoiceState *vstate = player->cur_event.msg.osc.voice_state;
                void *osc_state = player->cur_event.msg.osc.osc_state;
                u8 chan = player->cur_event.msg.osc.chan;
                f32 osc_val;
                s32 osc_delta = player->update_osc(osc_state, &osc_val);
                f32 pitch;
                SysInitCSeqPlayerEvent osc_evt = {0};

                vstate->vibrato = osc_val;
                pitch = vstate->pitch * osc_val * player->chan_state[chan].pitch_bend;
                AudioSynth_Update_0079(player->drvr, &vstate->voice, pitch);

                osc_evt.type = CSP_EVT_OSC_VIBRATO;
                osc_evt.msg.osc.voice_state = vstate;
                osc_evt.msg.osc.osc_state = osc_state;
                osc_evt.msg.osc.chan = chan;
                AudioSynth_Update_0015(&player->evtq, &osc_evt, osc_delta);
                break;
            }

            case CSP_EVT_MIDI:
            case CSP_EVT_NOTEOFF:
                SysInit_Update_0062(player, &player->cur_event);
                break;

            case CSP_EVT_TEMPO_META:
                AudioSynth_Update_0001(player, &player->cur_event);
                break;

            case 0x0A: {
                SysInitCSeqVoiceState *vstate;

                player->vol = player->cur_event.msg.vol;
                for (vstate = player->valloc_list; vstate != NULL; vstate = vstate->next) {
                    s16 vol = AudioSynth_Get_0030(vstate, player);
                    s32 time_left = AudioSynth_Get_0031(vstate, player->cur_time);

                    AudioSynth_Update_0081(player->drvr, &vstate->voice, vol, time_left);
                }
                break;
            }

            case 0x0F:
                if (player->state != CSP_STATE_PLAYING) {
                    player->state = CSP_STATE_PLAYING;
                    AudioSynth_Update_0002(player);
                }
                break;

            case CSP_EVT_STOP:
                if (player->state == CSP_STATE_STOPPING) {
                    while (player->valloc_list != NULL) {
                        SysInit_StopAndFreeVoice(player, player->valloc_list);
                    }
                    player->state = CSP_STATE_STOPPED;
                }
                break;

            case 0x11:
                if (player->state == CSP_STATE_PLAYING) {
                    SysInitCSeqVoiceState *vstate;
                    SysInitCSeqPlayerEvent stop_evt = {0};

                    AudioSynth_Update_0017(&player->evtq, CSP_EVT_CLOCK);
                    AudioSynth_Update_0017(&player->evtq, CSP_EVT_NOTEOFF);
                    AudioSynth_Update_0017(&player->evtq, CSP_EVT_MIDI);

                    for (vstate = player->valloc_list; vstate != NULL; vstate = vstate->next) {
                        s32 voice_addr = (s32)(uintptr_t)&vstate->voice;

                        if ((AudioSynth_Update_0027(player, voice_addr, CSP_STOP_FADE_US) & 0xFF) != 0) {
                            AudioSynth_Update_0037(player, &vstate->voice, CSP_STOP_FADE_US);
                        }
                    }

                    player->state = CSP_STATE_STOPPING;
                    stop_evt.type = CSP_EVT_STOP;
                    AudioSynth_Update_0015(&player->evtq, &stop_evt, CSP_MAX_EVENT_DELTA);
                }
                break;

            case 0x0C:
                player->chan_state[player->cur_event.msg.priority.chan].priority =
                    player->cur_event.msg.priority.priority;
                break;

            case 0x0D:
                if (player->state == CSP_STATE_PLAYING) {
                    __osSdkHelper_069("EX", "audio/csplayer.c", 0x127, NULL);
                }
                player->target = player->cur_event.msg.target;
                AudioSynth_Calc_0004(player, CSP_DEFAULT_TEMPO_US);
                if (player->bank != NULL) {
                    AudioSynth_Update_0033(player, player->bank);
                }
                break;

            case 0x0E:
                if (player->state != CSP_STATE_STOPPED) {
                    __osSdkHelper_069("EX", "audio/csplayer.c", 0x130, NULL);
                }
                player->bank = player->cur_event.msg.bank;
                AudioSynth_Update_0033(player, player->bank);
                break;

            case 1:
            case 3:
            case 4:
                __osSdkHelper_069("EX", "audio/csplayer.c", 0x13A, NULL);
                break;

            case 8:
            case 0x0B:
            case 0x12:
            case 0x13:
            case 0x14:
            default:
                break;
        }

        next_delta = AudioSynth_Update_0014(&player->evtq, &player->cur_event);
        player->next_delta = next_delta;
    } while (next_delta == 0);

    player->cur_time += next_delta;
    return next_delta;
}

s32 SysInit_Dispatch_0061(s32 player_addr) {
    SysInitCSeqPlayer *player = (SysInitCSeqPlayer *)(uintptr_t)player_addr;
    SysInitCSeqMidiEvent seq_evt = {0};

    if (player->target == NULL) {
        return 0;
    }

    SysInit_Update_0050(player->target, &seq_evt);

    switch (seq_evt.type) {
        case CSP_SEQ_EVT_MIDI:
            SysInit_Update_0062(player, &seq_evt);
            SysInit_ScheduleNextSeqEvent(player);
            break;

        case CSP_SEQ_EVT_TEMPO:
            AudioSynth_Update_0001(player, &seq_evt);
            SysInit_ScheduleNextSeqEvent(player);
            break;

        case CSP_SEQ_EVT_END: {
            SysInitCSeqPlayerEvent stop_evt = {0};

            player->state = CSP_STATE_STOPPING;
            stop_evt.type = CSP_EVT_STOP;
            AudioSynth_Update_0015(&player->evtq, &stop_evt, CSP_MAX_EVENT_DELTA);
            break;
        }

        case CSP_SEQ_EVT_TRACK_END:
        case CSP_SEQ_EVT_LOOP_START:
        case CSP_SEQ_EVT_LOOP_END:
            SysInit_ScheduleNextSeqEvent(player);
            break;

        default:
            __osSdkHelper_069("EX", "audio/csplayer.c", 0x190, NULL);
            break;
    }

    return 0;
}
