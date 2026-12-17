#ifndef BOOT_COMPRESSED_MIDI_EVENTS_H
#define BOOT_COMPRESSED_MIDI_EVENTS_H

#include "common.h"

/* Oscillator initialization callback invoked on Note On when vibrato or tremolo is configured. */
typedef s32 (*SysInitOscInitFn)(void **osc_state, f32 *init_val, u8 osc_type, u8 osc_rate, u8 osc_depth, u8 osc_delay);

/* ADSR envelope definition attached to a sound entry. */
typedef struct SysInitEnvelope {
    s32 attack_time;
    s32 decay_time;
    s32 release_time;
    u8 attack_volume;
    u8 decay_volume;
    u16 reserved_0e;
} SysInitEnvelope;

STATIC_ASSERT(sizeof(SysInitEnvelope) == 0x10, "SysInitEnvelope size mismatch");

/* Key and velocity mapping range for a sound entry. */
typedef struct SysInitKeyMap {
    u8 velocity_min;
    u8 velocity_max;
    u8 key_min;
    u8 key_max;
    u8 key_base;
    s8 detune;
    u16 reserved_06;
} SysInitKeyMap;

STATIC_ASSERT(sizeof(SysInitKeyMap) == 0x08, "SysInitKeyMap size mismatch");

/* Instrument sound entry referencing envelope, key map, and wavetable. */
typedef struct SysInitSound {
    SysInitEnvelope *envelope;
    SysInitKeyMap *key_map;
    s32 wavetable;
    u8 sample_pan;
    u8 sample_volume;
    s16 flags;
} SysInitSound;

/* Instrument definition with tremolo/vibrato oscillator settings and sound list. */
typedef struct SysInitInstrument {
    u8 volume;
    u8 pan;
    u8 priority;
    u8 flags;
    u8 trem_type;
    u8 trem_rate;
    u8 trem_depth;
    u8 trem_delay;
    u8 vib_type;
    u8 vib_rate;
    u8 vib_depth;
    u8 vib_delay;
    s16 bend_range;
    s16 sound_count;
    SysInitSound *sound_array[1];
} SysInitInstrument;

/* Instrument bank header and table of instrument pointers. */
typedef struct SysInitBank {
    s16 inst_count;
    u8 flags;
    u8 reserved_03;
    s32 sample_rate;
    SysInitInstrument *percussion;
    SysInitInstrument *inst_array[1];
} SysInitBank;

/* Per-MIDI-channel state tracked by the compressed sequence player. */
typedef struct SysInitChanState {
    SysInitInstrument *instrument;
    s16 bend_range;
    u8 reserved_06;
    u8 pan;
    u8 priority;
    u8 vol;
    u8 fx_mix;
    u8 sustain;
    f32 pitch_bend;
} SysInitChanState;

/* Active voice state node in the compressed sequence player's allocated list. */
typedef struct SysInitVoiceState {
    struct SysInitVoiceState *next;
    u8 voice[0x1C];
    SysInitSound *sound;
    s32 env_end_time;
    f32 pitch;
    f32 vibrato;
    u8 env_gain;
    u8 channel;
    u8 key;
    u8 velocity;
    u8 env_phase;
    u8 phase;
    u8 tremolo;
    u8 flags;
} SysInitVoiceState;

/* Compressed sequence player state passed to the MIDI message handler. */
typedef struct SysInitSeqPlayer {
    u8 reserved_00[0x14];
    void *drvr;
    u32 reserved_18;
    s32 cur_time;
    SysInitBank *bank;
    s32 uspt;
    s32 reserved_28;
    s32 state;
    u8 reserved_30[0x18];
    u8 evtq[0x18];
    SysInitChanState *chan_state;
    SysInitVoiceState *valloc_list;
    SysInitVoiceState *valloc_tail;
    SysInitVoiceState *vfree_list;
    SysInitOscInitFn init_osc;
} SysInitSeqPlayer;

/* Incoming compressed MIDI event payload. */
typedef struct SysInitMidiEvent {
    s16 type;
    u16 reserved_02;
    s32 ticks;
    u8 status;
    u8 data1;
    u8 data2;
    u8 reserved_0b;
    s32 duration;
} SysInitMidiEvent;

STATIC_ASSERT(sizeof(SysInitMidiEvent) == 0x10, "SysInitMidiEvent size mismatch");

/* Synth voice initialization descriptor passed to AudioSynth_Update_0073. */
typedef struct SysInitVoiceInit {
    s16 priority;
    s16 fx_bus;
    s8 unity_pitch;
    u8 reserved_05[3];
} SysInitVoiceInit;

STATIC_ASSERT(sizeof(SysInitVoiceInit) == 0x08, "SysInitVoiceInit size mismatch");

/* Oscillator update event queued on Note On for tremolo or vibrato. */
typedef struct SysInitOscEvent {
    s16 type;
    u16 reserved_02;
    SysInitVoiceState *voice_state;
    void *osc_state;
    u8 chan;
    u8 reserved_0d[3];
} SysInitOscEvent;

/* Envelope decay event queued on Note On. */
typedef struct SysInitEnvEvent {
    s16 type;
    u16 reserved_02;
    void *voice;
    s32 decay_time;
    u8 decay_volume;
    u8 reserved_0d[3];
} SysInitEnvEvent;

/* Delayed Note Off event queued when a compressed MIDI note specifies duration. */
typedef struct SysInitNoteOffEvent {
    s16 type;
    u16 reserved_02;
    u32 reserved_04;
    u8 status;
    u8 key;
    u8 velocity;
    u8 reserved_0b;
} SysInitNoteOffEvent;

STATIC_ASSERT(sizeof(SysInitNoteOffEvent) == 0x0C, "SysInitNoteOffEvent size mismatch");

#endif /* BOOT_COMPRESSED_MIDI_EVENTS_H */
