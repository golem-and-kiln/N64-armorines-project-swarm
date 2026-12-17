#ifndef AUDIO_MIDI_MARKER_VOICE_ALLOC_H
#define AUDIO_MIDI_MARKER_VOICE_ALLOC_H

#include "common.h"

typedef struct SwarmMidiSequence {
    u8 *base;
    u8 *track_start;
    u8 *cur_loc;
    u32 cur_ticks;
    u32 len;
    f32 qnpt_recip;
    s16 qnpt;
    u16 last_status;
} SwarmMidiSequence;

typedef struct SwarmMidiMarker {
    u8 *cur_loc;
    u32 start_ticks;
    u32 end_ticks;
    u16 last_status;
    u16 reserved_0e;
} SwarmMidiMarker;

typedef struct SwarmMidiEvent {
    s16 type;
    u16 reserved_02;
    s32 ticks;
    u8 data[8];
} SwarmMidiEvent;

STATIC_ASSERT(sizeof(SwarmMidiEvent) == 0x10, "SwarmMidiEvent size mismatch");

typedef struct SwarmSoundDef {
    u8 pad_00[0x0D]; /* 0x00: unreferenced padding */
    u8 volume;
    u8 reserved_0e[2];
} SwarmSoundDef;

STATIC_ASSERT(offsetof(SwarmSoundDef, volume) == 0x0D, "SwarmSoundDef volume mismatch");

typedef struct SwarmSynthVoice {
    u32 pad_00[7]; /* 0x00: unreferenced padding */
    SwarmSoundDef *sound;
    s16 priority;
    u16 reserved_22;
    f32 pitch;
    s32 state;
    s16 volume;
    u8 pan;
    u8 fx_mix;
} SwarmSynthVoice;

typedef struct SwarmVoicePool {
    u32 pad_00[15]; /* 0x00: unreferenced padding */
    s32 active_voice;
    SwarmSynthVoice *voices;
    s32 voice_count;
} SwarmVoicePool;

#endif /* AUDIO_MIDI_MARKER_VOICE_ALLOC_H */
