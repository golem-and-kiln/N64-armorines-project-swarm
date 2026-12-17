/* MIDI sequence reader/marker utilities, intrusive list helpers, and synth voice allocation. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "audio/midi_marker_voice_alloc.h"

#define MIDI_EVENT_END_OF_TRACK 4
#define MIDI_VLQ_CONTINUE_MASK  0x80U
#define MIDI_VLQ_DATA_MASK      0x7FU
#define VOICE_DEFAULT_PRIORITY  5
#define VOICE_DEFAULT_PAN       0x40U
#define VOICE_VOLUME_MAX        0x7FFF

f32 AudioSynth_Calc_0045(void *seq_ptr, s32 ticks, s32 tempo) {
    SwarmMidiSequence *seq = seq_ptr;
    f64 tempo_f = (f64)tempo;

    if (tempo < 0) {
        tempo_f += 4294967296.0;
    }
    return ((f32)ticks * (f32)tempo_f) / ((f32)seq->qnpt * 1000000.0f);
}

s32 AudioSynth_Calc_0046(void *seq_ptr, f32 seconds, s32 tempo) {
    SwarmMidiSequence *seq = seq_ptr;
    f64 tempo_f = (f64)tempo;
    f32 ticks_f;

    if (tempo < 0) {
        tempo_f += 4294967296.0;
    }
    ticks_f = (seconds * ((f32)seq->qnpt * 1000000.0f)) / (f32)tempo_f;
    if (ticks_f >= 2147483648.0f) {
        return (s32)((u32)(s32)(ticks_f - 2147483648.0f) | 0x80000000U);
    }
    return (s32)ticks_f;
}

void AudioSynth_Update_0047(void *seq_ptr, void *marker_ptr, u32 target_ticks) {
    SwarmMidiSequence *seq = seq_ptr;
    SwarmMidiMarker *marker = marker_ptr;
    SwarmMidiEvent event;
    u8 *saved_loc;
    u16 saved_status;
    u32 saved_ticks;
    u8 *event_loc;
    u16 event_status;
    u32 event_ticks;
    s32 searching = 1;

    if (target_ticks == 0) {
        marker->last_status = 0;
        marker->start_ticks = 0;
        marker->end_ticks = 0;
        marker->cur_loc = seq->track_start;
        return;
    }

    saved_loc = seq->cur_loc;
    saved_status = seq->last_status;
    saved_ticks = seq->cur_ticks;
    seq->last_status = 0;
    seq->cur_ticks = 0;
    seq->cur_loc = seq->track_start;

    while (searching) {
        event_loc = seq->cur_loc;
        event_status = seq->last_status;
        event_ticks = seq->cur_ticks;
        AudioSynth_Update_0042(seq, &event);
        if (event.type == MIDI_EVENT_END_OF_TRACK) {
            event_status = seq->last_status;
            event_ticks = seq->cur_ticks;
            marker->cur_loc = seq->cur_loc;
            searching = 0;
        } else if (seq->cur_ticks >= target_ticks) {
            marker->cur_loc = event_loc;
            searching = 0;
        }
    }

    marker->last_status = event_status;
    marker->start_ticks = event_ticks;
    marker->end_ticks = seq->cur_ticks;
    seq->cur_loc = saved_loc;
    seq->last_status = saved_status;
    seq->cur_ticks = saved_ticks;
}

void AudioSynth_Get_0048(void *seq_ptr, void *marker_ptr) {
    SwarmMidiSequence *seq = seq_ptr;
    SwarmMidiMarker *marker = marker_ptr;

    seq->cur_loc = marker->cur_loc;
    seq->last_status = marker->last_status;
    seq->cur_ticks = marker->start_ticks;
}

void AudioSynth_Get_0049(void *seq_ptr, void *marker_ptr) {
    SwarmMidiSequence *seq = seq_ptr;
    SwarmMidiMarker *marker = marker_ptr;

    marker->cur_loc = seq->cur_loc;
    marker->last_status = seq->last_status;
    marker->start_ticks = seq->cur_ticks;
}

s32 AudioSynth_Update_0050(void *seq_ptr, void *out_delta_ptr) {
    SwarmMidiSequence *seq = seq_ptr;
    u32 *out_delta = out_delta_ptr;
    u8 *saved_loc = seq->cur_loc;

    if (saved_loc < seq->base + seq->len) {
        *out_delta = AudioSynth_Get_0051(seq);
        seq->cur_loc = saved_loc;
        return 1;
    }
    return 0;
}

u32 AudioSynth_Get_0051(void *seq_ptr) {
    SwarmMidiSequence *seq = seq_ptr;
    u32 value = *seq->cur_loc++;
    u8 next_byte;

    if (value & MIDI_VLQ_CONTINUE_MASK) {
        value &= MIDI_VLQ_DATA_MASK;
        do {
            next_byte = *seq->cur_loc++;
            value = (value << 7) + (next_byte & MIDI_VLQ_DATA_MASK);
        } while (next_byte & MIDI_VLQ_CONTINUE_MASK);
    }
    return value;
}

u8 AudioSynth_Get_0052(void *seq_ptr) {
    SwarmMidiSequence *seq = seq_ptr;

    return *seq->cur_loc++;
}

s16 AudioSynth_Get_0053(void *seq_ptr) {
    SwarmMidiSequence *seq = seq_ptr;
    u8 high_byte = *seq->cur_loc++;
    u8 low_byte = *seq->cur_loc++;

    return (s16)((high_byte << 8) | low_byte);
}

s32 AudioSynth_Get_0054(void *seq_ptr) {
    SwarmMidiSequence *seq = seq_ptr;
    u32 b0 = *seq->cur_loc++;
    u32 b1 = *seq->cur_loc++;
    u32 b2 = *seq->cur_loc++;
    u32 b3 = *seq->cur_loc++;

    return (s32)((b0 << 24) | (b1 << 16) | (b2 << 8) | b3);
}

void SwarmListNode_Unlink(SwarmListNode *node) {
    if (node->next != NULL) {
        node->next->prev = node->prev;
    }
    if (node->prev != NULL) {
        node->prev->next = node->next;
    }
}

void SwarmListNode_InsertAfter(SwarmListNode *node, SwarmListNode *prev_node) {
    node->prev = prev_node;
    node->next = prev_node->next;
    if (prev_node->next != NULL) {
        prev_node->next->prev = node;
    }
    prev_node->next = node;
}

void AudioSynth_Update_0055(void *globals, void *config) {
    if (gHeapAllocator == NULL) {
        gHeapAllocator = globals;
        AudioSynth_Update_0085(globals, config);
    }
}

void AudioSynth_Update_0056(void *globals) {
    if (gHeapAllocator != NULL) {
        AudioSynth_Step_0075(globals);
        gHeapAllocator = NULL;
    }
}

s32 AudioSynth_Calc_0057(void *pool_ptr, void *sound_ptr) {
    SwarmVoicePool *pool = pool_ptr;
    SwarmSoundDef *sound = sound_ptr;
    s16 i;

    for (i = 0; i < pool->voice_count; i++) {
        SwarmSynthVoice *voice = &pool->voices[i];

        if (voice->sound == NULL) {
            voice->sound = sound;
            voice->priority = VOICE_DEFAULT_PRIORITY;
            voice->state = 0;
            voice->pitch = 1.0f;
            voice->pan = VOICE_DEFAULT_PAN;
            voice->fx_mix = 0;
            voice->volume = (s16)(((s32)sound->volume * VOICE_VOLUME_MAX) / 127);
            return i;
        }
    }
    return -1;
}

void AudioSynth_Get_0058(void *pool_ptr, s16 voice_index) {
    SwarmVoicePool *pool = pool_ptr;
    SwarmSynthVoice *voice = &pool->voices[voice_index];

    if (voice->state == 0) {
        voice->sound = NULL;
        if (pool->active_voice == voice_index) {
            pool->active_voice = -1;
        }
    }
}
