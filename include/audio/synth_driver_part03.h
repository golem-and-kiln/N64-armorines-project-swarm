#ifndef AUDIO_SYNTH_DRIVER_PART03_H
#define AUDIO_SYNTH_DRIVER_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

#define AUDIO_SEQ_DEFAULT_BEND_RANGE 200
#define AUDIO_SEQ_DEFAULT_PAN        0x40U
#define AUDIO_SEQ_DEFAULT_VOL        0x7FU
#define AUDIO_SEQ_DEFAULT_PRIORITY   5U
#define AUDIO_SEQ_MAX_PAN            0x7F
#define AUDIO_SEQ_DEFAULT_USPT       488
#define AUDIO_SEQ_DEFAULT_TIME_LEFT  1000
#define AUDIO_SEQ_STATE_PLAYING      1

#define AUDIO_SEQ_ENV_ATTACK         0U
#define AUDIO_SEQ_ENV_RELEASE        3U

#define AUDIO_SEQ_EVT_CLOCK          0
#define AUDIO_SEQ_EVT_NOTE_END       5
#define AUDIO_SEQ_EVT_ENV            6
#define AUDIO_SEQ_EVT_OSC_TREMOLO    0x16
#define AUDIO_SEQ_EVT_OSC_VIBRATO    0x17

#define AUDIO_SEQ_OSC_FLAG_TREMOLO   0x01U
#define AUDIO_SEQ_OSC_FLAG_VIBRATO   0x02U

#define AUDIO_MIDI_EVT_MIDI          1
#define AUDIO_MIDI_EVT_TEMPO         3
#define AUDIO_MIDI_EVT_END           4

#define AUDIO_MIDI_META_STATUS       0xFFU
#define AUDIO_MIDI_META_END          0x2FU
#define AUDIO_MIDI_META_TEMPO        0x51U
#define AUDIO_MIDI_RUNNING_STATUS    0x80U
#define AUDIO_MIDI_CMD_MASK          0xF0U
#define AUDIO_MIDI_PROG_CHANGE       0xC0U
#define AUDIO_MIDI_CHAN_PRESSURE     0xD0U

#define AUDIO_MIDI_HEADER_ID         0x4D546864
#define AUDIO_MIDI_TRACK_ID          0x4D54726B
#define AUDIO_MIDI_PERCUSSION_CHAN   9
#define AUDIO_MIDI_SMPTE_BIT         0x8000

typedef void (*AudioSeqStopOscFn)(void *osc_state);

typedef struct AudioSeqKeyMap {
    u8 velocity_min;
    u8 velocity_max;
    u8 key_min;
    u8 key_max;
    u8 key_base;
    s8 detune;
    u16 reserved_06;
} AudioSeqKeyMap;

STATIC_ASSERT(sizeof(AudioSeqKeyMap) == 0x08, "AudioSeqKeyMap size mismatch");

typedef struct AudioSeqEnvelope {
    s32 attack_time;
    s32 decay_time;
    s32 release_time;
    u8 attack_volume;
    u8 decay_volume;
    u16 reserved_0e;
} AudioSeqEnvelope;

STATIC_ASSERT(sizeof(AudioSeqEnvelope) == 0x10, "AudioSeqEnvelope size mismatch");

typedef struct AudioSeqSound {
    AudioSeqEnvelope *envelope;
    AudioSeqKeyMap *key_map;
    void *wavetable;
    u8 sample_pan;
    u8 sample_volume;
    s16 flags;
} AudioSeqSound;

typedef struct AudioSeqInstrument {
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
    AudioSeqSound *sound_array[1];
} AudioSeqInstrument;

typedef struct AudioSeqBank {
    s16 inst_count;
    u8 flags;
    u8 reserved_03;
    s32 sample_rate;
    AudioSeqInstrument *percussion;
    AudioSeqInstrument *inst_array[1];
} AudioSeqBank;

typedef struct AudioSeqChanState {
    AudioSeqInstrument *instrument;
    s16 bend_range;
    u8 reserved_06;
    u8 pan;
    u8 priority;
    u8 vol;
    u8 fx_mix;
    u8 sustain;
    f32 pitch_bend;
} AudioSeqChanState;

typedef struct AudioSeqSynthVoice {
    SwarmListNode node;
    void *pvoice;
    void *wavetable;
    void *client_data;
    s16 state;
    s16 priority;
    s16 fx_bus;
    s16 unity_pitch;
} AudioSeqSynthVoice;

typedef struct AudioSeqVoiceState {
    struct AudioSeqVoiceState *next;
    AudioSeqSynthVoice voice;
    AudioSeqSound *sound;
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
} AudioSeqVoiceState;

typedef struct AudioSeqMidiFile {
    u8 *base;
    u8 *track_start;
    u8 *cur_loc;
    s32 cur_ticks;
    u32 len;
    f32 qnpt_recip;
    s16 qnpt;
    u16 last_status;
} AudioSeqMidiFile;

typedef struct AudioSeqMarker {
    u8 *cur_loc;
    s32 start_ticks;
    s32 end_ticks;
    u16 last_status;
    u16 reserved_0e;
} AudioSeqMarker;

typedef struct AudioSeqMidiMsg {
    u8 status;
    u8 byte1;
    u8 byte2;
    u8 reserved_03;
    s32 duration;
} AudioSeqMidiMsg;

typedef struct AudioSeqMetaTempoMsg {
    u8 status;
    u8 type;
    u8 len;
    u8 byte1;
    u8 byte2;
    u8 byte3;
    u8 reserved_06[2];
} AudioSeqMetaTempoMsg;

typedef struct AudioSeqMetaEndMsg {
    u8 status;
    u8 type;
    u8 len;
    u8 reserved_03[5];
} AudioSeqMetaEndMsg;

typedef union AudioSeqMidiEventMsg {
    AudioSeqMidiMsg midi;
    AudioSeqMetaTempoMsg tempo;
    AudioSeqMetaEndMsg end;
    u8 raw_bytes[8];
} AudioSeqMidiEventMsg;

typedef struct AudioSeqMidiEvent {
    s16 type;
    u16 reserved_02;
    s32 ticks;
    AudioSeqMidiEventMsg msg;
} AudioSeqMidiEvent;

STATIC_ASSERT(sizeof(AudioSeqMidiEvent) == 0x10, "AudioSeqMidiEvent size mismatch");

typedef struct AudioSeqNoteEndMsg {
    void *voice;
} AudioSeqNoteEndMsg;

typedef struct AudioSeqOscMsg {
    AudioSeqVoiceState *voice_state;
    void *osc_state;
    u8 chan;
    u8 reserved_09[3];
} AudioSeqOscMsg;

typedef struct AudioSeqTempoEvtMsg {
    s32 ticks;
    u8 status;
    u8 meta_type;
    u8 len;
    u8 byte1;
    u8 byte2;
    u8 byte3;
    u8 reserved_0a[2];
} AudioSeqTempoEvtMsg;

typedef union AudioSeqPlayerEventMsg {
    AudioSeqNoteEndMsg note_end;
    AudioSeqOscMsg osc;
    AudioSeqTempoEvtMsg tempo;
    u8 raw_bytes[12];
} AudioSeqPlayerEventMsg;

typedef struct AudioSeqPlayerEvent {
    s16 type;
    u16 reserved_02;
    AudioSeqPlayerEventMsg msg;
} AudioSeqPlayerEvent;

typedef struct AudioSeqEventNode {
    SwarmListNode node;
    s32 delta;
    AudioSeqPlayerEvent evt;
} AudioSeqEventNode;

typedef struct AudioSeqEventQueue {
    SwarmListNode free_list;
    SwarmListNode alloc_list;
    s32 event_count;
} AudioSeqEventQueue;

typedef struct AudioSeqPlayer {
    u32 reserved_00[5]; /* TODO: verify player header fields 0x00..0x13 */
    void *drvr;
    AudioSeqMidiFile *target;
    s32 cur_time;
    AudioSeqBank *bank;
    s32 uspt;
    s32 reserved_28;    /* TODO: verify field at 0x28 */
    s32 state;
    u16 reserved_30;    /* TODO: verify field at 0x30 */
    s16 vol;
    u8 max_channels;
    u8 reserved_35[0x13]; /* TODO: verify fields 0x35..0x47 */
    AudioSeqEventQueue evtq;
    AudioSeqChanState *chan_state;
    AudioSeqVoiceState *valloc_list;
    AudioSeqVoiceState *valloc_tail;
    AudioSeqVoiceState *vfree_list;
    void *init_osc;
    void *update_osc;
    AudioSeqStopOscFn stop_osc;
    AudioSeqMarker *loop_start;
    AudioSeqMarker *loop_end;
    s32 loop_count;
} AudioSeqPlayer;

#endif /* AUDIO_SYNTH_DRIVER_PART03_H */
