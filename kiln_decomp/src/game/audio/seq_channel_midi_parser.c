/* Audio sequence player channel/voice management, event scheduling, and MIDI track parser. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "audio/seq_channel_midi_parser.h"

void *AudioSynth_Update_0029(void *player_raw, s32 key, s32 vel, s32 chan) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqChanState *chan_entry = &player->chan_state[chan & 0xFF];
    AudioSeqInstrument *inst = chan_entry->instrument;
    s32 low = 1;
    s32 high;
    u32 key_u;
    u32 vel_u;

    if (inst == NULL) {
        __osSdkHelper_069("EX", "audio/seqplayer.c", 0x376, chan_entry);
        return NULL;
    }

    high = inst->sound_count;
    if (high <= 0) {
        return NULL;
    }

    key_u = (u32)key & 0xFFU;
    vel_u = (u32)vel & 0xFFU;

    while (low <= high) {
        s32 mid = (low + high) / 2;
        AudioSeqSound *sound = inst->sound_array[mid - 1];
        AudioSeqKeyMap *key_map = sound->key_map;

        if ((key_u >= key_map->key_min) && (key_u <= key_map->key_max) &&
            (vel_u >= key_map->velocity_min) && (vel_u <= key_map->velocity_max)) {
            return sound;
        }

        if ((key_u >= key_map->key_min) &&
            ((vel_u >= key_map->velocity_min) || (key_u > key_map->key_max))) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return NULL;
}

s16 AudioSynth_Get_0030(void *voice_state_raw, void *player_raw) {
    AudioSeqVoiceState *voice_state = voice_state_raw;
    AudioSeqPlayer *player = player_raw;
    s32 voice_gain = ((s32)voice_state->tremolo * (s32)voice_state->velocity *
                      (s32)voice_state->env_gain) >> 6;
    s32 channel_gain = ((s32)voice_state->sound->sample_volume * (s32)player->vol *
                        (s32)player->chan_state[voice_state->channel].vol) >> 14;

    return (s16)(((voice_gain * channel_gain) * 2) >> 16);
}

s32 AudioSynth_Get_0031(void *voice_state_raw, s32 cur_time) {
    AudioSeqVoiceState *voice_state = voice_state_raw;
    s32 time_left = voice_state->env_end_time - cur_time;

    if (time_left < 0) {
        return AUDIO_SEQ_DEFAULT_TIME_LEFT;
    }
    return time_left;
}

s32 AudioSynth_Get_0032(void *voice_state_raw, void *player_raw) {
    AudioSeqVoiceState *voice_state = voice_state_raw;
    AudioSeqPlayer *player = player_raw;
    s32 pan = (s32)player->chan_state[voice_state->channel].pan +
              ((s32)voice_state->sound->sample_pan - (s32)AUDIO_SEQ_DEFAULT_PAN);

    if (pan < 0) {
        pan = 0;
    }
    if (pan > AUDIO_SEQ_MAX_PAN) {
        pan = AUDIO_SEQ_MAX_PAN;
    }
    return pan & 0xFF;
}

void AudioSynth_Update_0033(void *player_raw, void *bank_raw) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqBank *bank = bank_raw;
    AudioSeqInstrument *default_inst;
    s32 inst_idx = 0;
    s32 channel;

    do {
        default_inst = bank->inst_array[inst_idx++];
    } while (default_inst == NULL);

    for (channel = 0; channel < (s32)player->max_channels; channel++) {
        AudioSynth_Calc_0035(player, channel);
        AudioSynth_Get_0036(player, default_inst, channel);
    }

    if (bank->percussion != NULL) {
        AudioSynth_Calc_0035(player, channel);
        AudioSynth_Get_0036(player, bank->percussion, AUDIO_MIDI_PERCUSSION_CHAN);
    }
}

void AudioSynth_Calc_0034(void *player_raw) {
    AudioSeqPlayer *player = player_raw;
    s32 channel;

    for (channel = 0; channel < (s32)player->max_channels; channel++) {
        AudioSeqChanState *chan = &player->chan_state[channel];

        chan->instrument = NULL;
        chan->reserved_06 = 0;
        chan->fx_mix = 0;
        chan->pan = AUDIO_SEQ_DEFAULT_PAN;
        chan->vol = AUDIO_SEQ_DEFAULT_VOL;
        chan->priority = AUDIO_SEQ_DEFAULT_PRIORITY;
        chan->sustain = 0;
        chan->bend_range = AUDIO_SEQ_DEFAULT_BEND_RANGE;
        chan->pitch_bend = 1.0f;
    }
}

void AudioSynth_Calc_0035(void *player_raw, s32 channel) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqChanState *chan = &player->chan_state[channel];

    chan->reserved_06 = 0;
    chan->fx_mix = 0;
    chan->pan = AUDIO_SEQ_DEFAULT_PAN;
    chan->vol = AUDIO_SEQ_DEFAULT_VOL;
    chan->priority = AUDIO_SEQ_DEFAULT_PRIORITY;
    chan->sustain = 0;
    chan->bend_range = AUDIO_SEQ_DEFAULT_BEND_RANGE;
    chan->pitch_bend = 1.0f;
}

void AudioSynth_Get_0036(void *player_raw, void *inst_raw, s32 channel) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqInstrument *inst = inst_raw;
    AudioSeqChanState *chan = &player->chan_state[channel];

    chan->instrument = inst;
    chan->pan = inst->pan;
    chan->vol = inst->volume;
    chan->priority = inst->priority;
    chan->bend_range = inst->bend_range;
}

void AudioSynth_Update_0037(void *player_raw, void *voice_raw, s32 release_time) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqSynthVoice *voice = voice_raw;
    AudioSeqVoiceState *voice_state = voice->client_data;
    AudioSeqPlayerEvent note_end_evt = {0};

    if (voice_state->env_phase == AUDIO_SEQ_ENV_ATTACK) {
        void *cur_raw = player->evtq.alloc_list.next;

        while (cur_raw != NULL) {
            AudioSeqEventNode *cur = cur_raw;
            void *next_raw = cur->node.next;
            AudioSeqEventNode *next = next_raw;

            if ((cur->evt.type == AUDIO_SEQ_EVT_ENV) &&
                (cur->evt.msg.note_end.voice == voice)) {
                if (next != NULL) {
                    next->delta += cur->delta;
                }
                SwarmListNode_Unlink(&cur->node);
                SwarmListNode_InsertAfter(&cur->node, &player->evtq.free_list);
            }
            cur_raw = next_raw;
        }
    }

    voice_state->velocity = 0;
    voice_state->env_phase = AUDIO_SEQ_ENV_RELEASE;
    voice_state->env_gain = 0;
    voice_state->env_end_time = player->cur_time + release_time;

    AudioSynth_Step_0080(player->drvr, voice, 0);
    AudioSynth_Update_0081(player->drvr, voice, 0, release_time);

    note_end_evt.type = AUDIO_SEQ_EVT_NOTE_END;
    note_end_evt.msg.note_end.voice = voice;
    AudioSynth_Update_0015(&player->evtq, &note_end_evt, release_time);
}

void AudioSynth_Update_0038(void *player_raw, void *voice_state_raw) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqVoiceState *voice_state = voice_state_raw;
    void *cur_raw = player->evtq.alloc_list.next;

    while (cur_raw != NULL) {
        AudioSeqEventNode *cur = cur_raw;
        void *next_raw = cur->node.next;
        s16 evt_type = cur->evt.type;

        if (((evt_type == AUDIO_SEQ_EVT_OSC_TREMOLO) || (evt_type == AUDIO_SEQ_EVT_OSC_VIBRATO)) &&
            (cur->evt.msg.osc.voice_state == voice_state)) {
            AudioSeqEventNode *next = next_raw;

            player->stop_osc(cur->evt.msg.osc.osc_state);
            SwarmListNode_Unlink(&cur->node);
            if (next != NULL) {
                next->delta += cur->delta;
            }
            SwarmListNode_InsertAfter(&cur->node, &player->evtq.free_list);

            if (evt_type == AUDIO_SEQ_EVT_OSC_TREMOLO) {
                voice_state->flags &= (u8)~AUDIO_SEQ_OSC_FLAG_TREMOLO;
            } else {
                voice_state->flags &= (u8)~AUDIO_SEQ_OSC_FLAG_VIBRATO;
            }

            if (voice_state->flags == 0) {
                break;
            }
        }
        cur_raw = next_raw;
    }
}

void AudioSynth_Update_0039(void *player_raw) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqMidiFile *seq = player->target;
    s32 delta_ticks;

    if ((player->state == AUDIO_SEQ_STATE_PLAYING) && (seq != NULL) &&
        (AudioSynth_Update_0050(seq, &delta_ticks) & 0xFF)) {
        if ((player->loop_count != 0) &&
            ((AudioSynth_Stub_0044(seq) + delta_ticks) >= player->loop_end->end_ticks)) {
            AudioSynth_Get_0048(seq, player->loop_start);
            if (player->loop_count != -1) {
                player->loop_count--;
            }
        }

        {
            AudioSeqPlayerEvent clock_evt = {0};

            clock_evt.type = AUDIO_SEQ_EVT_CLOCK;
            AudioSynth_Update_0015(&player->evtq, &clock_evt, delta_ticks * player->uspt);
        }
    }
}

void AudioSynth_Update_0040(void *player_raw, void *evt_raw) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqPlayerEvent *evt = evt_raw;

    if ((evt->msg.tempo.status == AUDIO_MIDI_META_STATUS) &&
        (evt->msg.tempo.meta_type == AUDIO_MIDI_META_TEMPO)) {
        u32 tempo_us = ((u32)evt->msg.tempo.byte1 << 16) |
                       ((u32)evt->msg.tempo.byte2 << 8) |
                       (u32)evt->msg.tempo.byte3;

        AudioSynth_Calc_0041(player, (f32)tempo_us);
    }
}

void AudioSynth_Calc_0041(void *player_raw, f32 tempo) {
    AudioSeqPlayer *player = player_raw;
    AudioSeqMidiFile *seq = player->target;

    if (seq == NULL) {
        player->uspt = AUDIO_SEQ_DEFAULT_USPT;
        return;
    }
    player->uspt = (s32)(tempo * seq->qnpt_recip);
}

void AudioSynth_Update_0042(void *seq_raw, void *event_raw) {
    AudioSeqMidiFile *seq = seq_raw;
    AudioSeqMidiEvent *event = event_raw;
    s32 delta_ticks = (s32)AudioSynth_Get_0051(seq);
    u8 status;
    u8 cmd;

    seq->cur_ticks += delta_ticks;
    status = AudioSynth_Get_0052(seq);

    if (status == AUDIO_MIDI_META_STATUS) {
        u8 meta_type = AudioSynth_Get_0052(seq);

        if (meta_type == AUDIO_MIDI_META_TEMPO) {
            event->type = AUDIO_MIDI_EVT_TEMPO;
            event->ticks = delta_ticks;
            event->msg.tempo.status = status;
            event->msg.tempo.type = meta_type;
            event->msg.tempo.len = AudioSynth_Get_0052(seq);
            event->msg.tempo.byte1 = AudioSynth_Get_0052(seq);
            event->msg.tempo.byte2 = AudioSynth_Get_0052(seq);
            event->msg.tempo.byte3 = AudioSynth_Get_0052(seq);
        } else if (meta_type == AUDIO_MIDI_META_END) {
            event->type = AUDIO_MIDI_EVT_END;
            event->ticks = delta_ticks;
            event->msg.end.status = status;
            event->msg.end.type = meta_type;
            event->msg.end.len = AudioSynth_Get_0052(seq);
        }
        seq->last_status = 0;
        return;
    }

    event->type = AUDIO_MIDI_EVT_MIDI;
    event->ticks = delta_ticks;

    if ((status & AUDIO_MIDI_RUNNING_STATUS) != 0U) {
        event->msg.midi.status = status;
        event->msg.midi.byte1 = AudioSynth_Get_0052(seq);
        seq->last_status = (u16)status;
    } else {
        event->msg.midi.byte1 = status;
        event->msg.midi.status = (u8)seq->last_status;
    }

    cmd = event->msg.midi.status & AUDIO_MIDI_CMD_MASK;
    if ((cmd == AUDIO_MIDI_PROG_CHANGE) || (cmd == AUDIO_MIDI_CHAN_PRESSURE)) {
        event->msg.midi.byte2 = 0U;
    } else {
        event->msg.midi.byte2 = AudioSynth_Get_0052(seq);
    }
}

void AudioSynth_Update_0043(void *seq_raw, void *data_raw, s32 len) {
    AudioSeqMidiFile *seq = seq_raw;
    u8 *base_ptr = data_raw;

    seq->base = base_ptr;
    seq->len = (u32)len;
    seq->last_status = 0;
    seq->cur_ticks = 0;
    seq->cur_loc = base_ptr;

    if (AudioSynth_Get_0054(seq) != AUDIO_MIDI_HEADER_ID) {
        return;
    }

    AudioSynth_Get_0054(seq);
    if (AudioSynth_Get_0053(seq) != 0) {
        return;
    }
    if (AudioSynth_Get_0053(seq) != 1) {
        return;
    }

    seq->qnpt = AudioSynth_Get_0053(seq);
    if ((seq->qnpt & AUDIO_MIDI_SMPTE_BIT) != 0) {
        return;
    }

    seq->qnpt_recip = 1.0f / (f32)seq->qnpt;
    if (AudioSynth_Get_0054(seq) == AUDIO_MIDI_TRACK_ID) {
        AudioSynth_Get_0054(seq);
        seq->track_start = seq->cur_loc;
    }
}

s32 AudioSynth_Stub_0044(void *seq_raw) {
    AudioSeqMidiFile *seq = seq_raw;

    return seq->cur_ticks;
}
