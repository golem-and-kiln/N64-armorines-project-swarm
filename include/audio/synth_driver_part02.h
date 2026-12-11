#ifndef AUDIO_SYNTH_DRIVER_PART02_H
#define AUDIO_SYNTH_DRIVER_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

#define AUDIO_HEAP_ALIGN_BYTES          0x10U
#define AUDIO_HEAP_ALIGN_MASK           0x0FU

#define AUDIO_SEQ_DEFAULT_USPT          488
#define AUDIO_SEQ_DEFAULT_FRAME_US      0x3E80
#define AUDIO_SEQ_DEFAULT_TEMPO_US      500000.0f
#define AUDIO_SEQ_STOP_RELEASE_US       50000
#define AUDIO_SEQ_DELTA_APPEND_END      0x7FFFFFFF

#define AUDIO_SEQ_STATE_STOPPED         0
#define AUDIO_SEQ_STATE_PLAYING         1
#define AUDIO_SEQ_STATE_STOPPING        2

#define AUDIO_SEQ_ENV_ATTACK            0U
#define AUDIO_SEQ_ENV_DECAY             1U
#define AUDIO_SEQ_ENV_RELEASE           3U

#define AUDIO_SEQ_VOICE_ACTIVE          0U
#define AUDIO_SEQ_VOICE_SUSTAINED       2U
#define AUDIO_SEQ_VOICE_RELEASING       3U
#define AUDIO_SEQ_VOICE_RELEASE_PENDING 4U

#define AUDIO_SEQ_OSC_FLAG_TREMOLO      0x01U
#define AUDIO_SEQ_OSC_FLAG_VIBRATO      0x02U

#define AUDIO_SEQ_EVT_CLOCK             0
#define AUDIO_SEQ_EVT_MIDI              2
#define AUDIO_SEQ_EVT_NOTE_END          5
#define AUDIO_SEQ_EVT_ENV               6
#define AUDIO_SEQ_EVT_TEMPO             7
#define AUDIO_SEQ_EVT_NOP               8
#define AUDIO_SEQ_EVT_API               9
#define AUDIO_SEQ_EVT_VOL               10
#define AUDIO_SEQ_EVT_LOOP              11
#define AUDIO_SEQ_EVT_PRIORITY          12
#define AUDIO_SEQ_EVT_SEQ               13
#define AUDIO_SEQ_EVT_BANK              14
#define AUDIO_SEQ_EVT_PLAY              15
#define AUDIO_SEQ_EVT_STOP              16
#define AUDIO_SEQ_EVT_STOPPING          17
#define AUDIO_SEQ_EVT_RESERVED_12       18
#define AUDIO_SEQ_EVT_RESERVED_13       19
#define AUDIO_SEQ_EVT_RESERVED_14       20
#define AUDIO_SEQ_EVT_RESERVED_15       21
#define AUDIO_SEQ_EVT_OSC_TREMOLO       22
#define AUDIO_SEQ_EVT_OSC_VIBRATO       23

#define AUDIO_MIDI_EVT_MIDI             1
#define AUDIO_MIDI_EVT_TEMPO            3
#define AUDIO_MIDI_EVT_END              4

#define AUDIO_MIDI_CMD_MASK             0xF0U
#define AUDIO_MIDI_CHAN_MASK            0x0FU
#define AUDIO_MIDI_CMD_NOTE_OFF         0x80U
#define AUDIO_MIDI_CMD_NOTE_ON          0x90U
#define AUDIO_MIDI_CMD_POLY_PRESSURE    0xA0U
#define AUDIO_MIDI_CMD_CTRL_CHANGE      0xB0U
#define AUDIO_MIDI_CMD_PROG_CHANGE      0xC0U
#define AUDIO_MIDI_CMD_CHAN_PRESSURE    0xD0U
#define AUDIO_MIDI_CMD_PITCH_BEND       0xE0U

#define AUDIO_MIDI_CC_VOL               7U
#define AUDIO_MIDI_CC_PAN               10U
#define AUDIO_MIDI_CC_PRIORITY          16U
#define AUDIO_MIDI_CC_SUSTAIN           0x40U
#define AUDIO_MIDI_CC_FXMIX             0x5BU

#define AUDIO_MIDI_SUSTAIN_THRESH       0x40U
#define AUDIO_MIDI_BEND_CENTER          0x2000
#define AUDIO_MIDI_TREMOLO_INIT         127.0f
#define AUDIO_MIDI_VIBRATO_INIT         1.0f

typedef s32 (*AudioSeqInitOscFn)(void *osc_state, f32 *init_val, s32 osc_type, s32 osc_rate,
                                 s32 osc_depth, s32 osc_delay);
typedef s32 (*AudioSeqUpdateOscFn)(void *osc_state, f32 *update_val);
typedef void (*AudioSeqStopOscFn)(void *osc_state);
typedef s32 (*AudioSeqHandlerFn)(s32 player_addr);

typedef struct AudioHeap {
    u32 base;
    u32 cur;
    s32 len;
    s32 count;
} AudioHeap;

typedef struct AudioHeapBlock {
    u8 data[1];
} AudioHeapBlock;

STATIC_ASSERT(sizeof(AudioHeap) == 0x10, "AudioHeap size mismatch");

typedef struct AudioSeqConfig {
    s32 max_voices;
    s32 max_events;
    u8 max_channels;
    u8 debug_flags;
    u8 reserved_0a[2]; /* TODO: verify alignment padding bytes 0x0A..0x0B */
    s32 heap;
    AudioSeqInitOscFn init_osc;
    AudioSeqUpdateOscFn update_osc;
    AudioSeqStopOscFn stop_osc;
} AudioSeqConfig;

typedef struct AudioSeqKeyMap {
    u8 velocity_min;
    u8 velocity_max;
    u8 key_min;
    u8 key_max;
    u8 key_base;
    s8 detune;
    u16 reserved_06; /* TODO: verify trailing keymap padding bytes 0x06..0x07 */
} AudioSeqKeyMap;

STATIC_ASSERT(sizeof(AudioSeqKeyMap) == 0x08, "AudioSeqKeyMap size mismatch");

typedef struct AudioSeqEnvelope {
    s32 attack_time;
    s32 decay_time;
    s32 release_time;
    u8 attack_volume;
    u8 decay_volume;
    u16 reserved_0e; /* TODO: verify trailing envelope padding bytes 0x0E..0x0F */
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
    u8 reserved_03; /* TODO: verify bank header padding byte 0x03 */
    s32 sample_rate;
    AudioSeqInstrument *percussion;
    AudioSeqInstrument *inst_array[1];
} AudioSeqBank;

typedef struct AudioSeqChanState {
    AudioSeqInstrument *instrument;
    s16 bend_range;
    u8 reserved_06; /* TODO: verify channel state byte 0x06 */
    u8 pan;
    u8 priority;
    u8 vol;
    u8 fx_mix;
    u8 sustain;
    f32 pitch_bend;
} AudioSeqChanState;

typedef struct AudioSeqVoiceConfig {
    s16 priority;
    s16 fx_bus;
    u8 unity_pitch;
    u8 reserved_05[3]; /* TODO: verify trailing voice config padding 0x05..0x07 */
} AudioSeqVoiceConfig;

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
    u16 reserved_0e; /* TODO: verify trailing marker padding 0x0E..0x0F */
} AudioSeqMarker;

typedef struct AudioSeqMidiMsg {
    s32 ticks;
    u8 status;
    u8 byte1;
    u8 byte2;
    u8 reserved_07; /* TODO: verify MIDI message padding byte 0x07 */
    s32 duration;
} AudioSeqMidiMsg;

typedef struct AudioSeqNoteEndMsg {
    AudioSeqSynthVoice *voice;
} AudioSeqNoteEndMsg;

typedef struct AudioSeqEnvMsg {
    AudioSeqSynthVoice *voice;
    s32 time;
    u8 gain;
    u8 reserved_09[3]; /* TODO: verify envelope event padding bytes 0x09..0x0B */
} AudioSeqEnvMsg;

typedef struct AudioSeqOscMsg {
    void *voice_state;
    void *osc_state;
    u8 chan;
    u8 reserved_09[3]; /* TODO: verify oscillator event padding bytes 0x09..0x0B */
} AudioSeqOscMsg;

typedef struct AudioSeqLoopMsg {
    AudioSeqMarker *start;
    AudioSeqMarker *end;
    s32 count;
} AudioSeqLoopMsg;

typedef struct AudioSeqPrioMsg {
    u8 chan;
    u8 priority;
    u8 reserved_02[10]; /* TODO: verify trailing priority message bytes */
} AudioSeqPrioMsg;

typedef union AudioSeqPlayerEventMsg {
    AudioSeqMidiMsg midi;
    AudioSeqNoteEndMsg note_end;
    AudioSeqEnvMsg env;
    AudioSeqOscMsg osc;
    AudioSeqLoopMsg loop;
    AudioSeqPrioMsg prio;
    AudioSeqMidiFile *seq;
    AudioSeqBank *bank;
    s16 vol;
    u8 raw_bytes[12];
} AudioSeqPlayerEventMsg;

typedef struct AudioSeqPlayerEvent {
    s16 type;
    u16 reserved_02; /* TODO: verify event padding bytes 0x02..0x03 */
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
    struct AudioSeqPlayer *next;
    void *client_data;
    AudioSeqHandlerFn handler;
    s32 call_time;
    s32 samples_left;
    void *drvr;
    AudioSeqMidiFile *target;
    s32 cur_time;
    AudioSeqBank *bank;
    s32 uspt;
    s32 next_delta;
    s32 state;
    u16 chan_mask;
    s16 vol;
    u8 max_channels;
    u8 debug_flags;
    u8 reserved_36[2]; /* TODO: verify player header padding bytes 0x36..0x37 */
    AudioSeqPlayerEvent cur_event;
    AudioSeqEventQueue evtq;
    s32 frame_time;
    AudioSeqChanState *chan_state;
    AudioSeqVoiceState *valloc_list;
    AudioSeqVoiceState *valloc_tail;
    AudioSeqVoiceState *vfree_list;
    AudioSeqInitOscFn init_osc;
    AudioSeqUpdateOscFn update_osc;
    AudioSeqStopOscFn stop_osc;
    AudioSeqMarker *loop_start;
    AudioSeqMarker *loop_end;
    s32 loop_count;
} AudioSeqPlayer;

#endif /* AUDIO_SYNTH_DRIVER_PART02_H */
