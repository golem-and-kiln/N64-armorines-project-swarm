#ifndef BOOT_SYSTEM_INIT_PART04_H
#define BOOT_SYSTEM_INIT_PART04_H

#include "common.h"
#include "types/swarm_structs.h"

#define CSEQ_MAX_TRACKS         16U
#define CSEQ_SIGN_BOUNDARY_F32  2147483648.0f
#define CSEQ_SIGN_BIT_U32       (1U << 31)
#define CSEQ_U32_TO_F64_OFFSET  4294967296.0
#define CSEQ_US_PER_SECOND_F32  1000000.0f
#define CSEQ_EVT_TRACK_END      0x12

#define CSP_DEFAULT_TEMPO_US    500000.0f
#define CSP_DEFAULT_USPT        488
#define CSP_DEFAULT_FRAME_TIME  0x3E80
#define CSP_DEFAULT_VOL         0x7FFF
#define CSP_DEFAULT_CHAN_MASK   0xFF
#define CSP_STOP_FADE_US        50000
#define CSP_MAX_EVENT_DELTA     0x7FFFFFFF

#define CSP_CHAN_STATE_SIZE     0x10
#define CSP_VOICE_STATE_SIZE    0x38
#define CSP_EVENT_NODE_SIZE     0x1C

#define CSP_STATE_STOPPED       0
#define CSP_STATE_PLAYING       1
#define CSP_STATE_STOPPING      2

#define CSP_EVT_CLOCK           0
#define CSP_EVT_MIDI            2
#define CSP_EVT_TEMPO_META      7
#define CSP_EVT_API             9
#define CSP_EVT_STOP            0x10
#define CSP_EVT_NOTEOFF         0x15
#define CSP_EVT_OSC_TREMOLO     0x16
#define CSP_EVT_OSC_VIBRATO     0x17

#define CSP_SEQ_EVT_MIDI        1
#define CSP_SEQ_EVT_TEMPO       3
#define CSP_SEQ_EVT_END         4
#define CSP_SEQ_EVT_TRACK_END   0x12
#define CSP_SEQ_EVT_LOOP_START  0x13
#define CSP_SEQ_EVT_LOOP_END    0x14

/* Opaque word wrapper used to return integer handles through void * API prototypes. */
typedef struct SysInitOpaqueWord {
    u32 value;
} SysInitOpaqueWord;

/* Function pointer for per-frame sequence player event processing. */
typedef s32 (*SysInitVoiceHandler)(s32 player_addr);

/* Function pointer for updating a tremolo or vibrato oscillator instance. */
typedef s32 (*SysInitOscUpdateFn)(void *osc_state, f32 *out_val);

/* Compressed MIDI sequence header stored at the start of sequence data. */
typedef struct SysInitCSeqData {
    u32 track_offset[CSEQ_MAX_TRACKS];
    u32 division;
} SysInitCSeqData;

STATIC_ASSERT(offsetof(SysInitCSeqData, division) == 0x40, "SysInitCSeqData division mismatch");

/* Compressed MIDI sequence playback cursor across up to 16 tracks. */
typedef struct SysInitCSeq {
    SysInitCSeqData *base;
    u32 valid_tracks;
    f32 qnpt;
    u32 cur_ticks;
    u32 last_delta_ticks;
    s32 delta_flag;
    u8 *cur_loc[CSEQ_MAX_TRACKS];
    u8 *evt_b[CSEQ_MAX_TRACKS];
    u8 evt_n[CSEQ_MAX_TRACKS];
    u8 evt_sc[CSEQ_MAX_TRACKS];
    u32 last_ticks[CSEQ_MAX_TRACKS];
} SysInitCSeq;

/* Saved compressed MIDI sequence position snapshot for seek/loop markers. */
typedef struct SysInitCSeqMarker {
    u32 valid_tracks;
    u32 cur_ticks;
    u32 last_delta_ticks;
    u8 *cur_loc[CSEQ_MAX_TRACKS];
    u8 *evt_b[CSEQ_MAX_TRACKS];
    u8 evt_n[CSEQ_MAX_TRACKS];
    u8 evt_sc[CSEQ_MAX_TRACKS];
    u32 last_ticks[CSEQ_MAX_TRACKS];
} SysInitCSeqMarker;

/* Compressed MIDI event record decoded from a track stream. */
typedef struct SysInitCSeqMidiEvent {
    s16 type;
    u16 reserved_02; /* TODO: verify alignment padding in compressed MIDI event */
    s32 ticks;
    u8 payload[8];
} SysInitCSeqMidiEvent;

STATIC_ASSERT(sizeof(SysInitCSeqMidiEvent) == 0x10, "SysInitCSeqMidiEvent size mismatch");

/* Configuration passed when initializing a compressed sequence player. */
typedef struct SysInitCSeqConfig {
    s32 max_voices;
    s32 max_events;
    u8 max_channels;
    u8 reserved_09[3]; /* TODO: verify config alignment padding */
    s32 heap;
    void *init_osc;
    SysInitOscUpdateFn update_osc;
    void *stop_osc;
} SysInitCSeqConfig;

/* Per-channel MIDI state maintained by the compressed sequence player. */
typedef struct SysInitCSeqChanState {
    void *instrument;
    s16 bend_range;
    u8 reserved_06; /* TODO: verify channel state alignment byte */
    u8 pan;
    u8 priority;
    u8 vol;
    u8 fx_mix;
    u8 sustain;
    f32 pitch_bend;
} SysInitCSeqChanState;

/* Synthesizer voice descriptor embedded inside each sequence voice state node. */
typedef struct SysInitCSeqSynthVoice {
    SwarmListNode node;
    void *pvoice;
    void *wavetable;
    void *client_data;
    s16 state;
    s16 priority;
    s16 fx_bus;
    s16 unity_pitch;
} SysInitCSeqSynthVoice;

/* Active voice state node tracked on the compressed sequence player's voice lists. */
typedef struct SysInitCSeqVoiceState {
    struct SysInitCSeqVoiceState *next;
    SysInitCSeqSynthVoice voice;
    void *sound;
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
} SysInitCSeqVoiceState;

/* Delta-ordered event queue embedded inside the compressed sequence player. */
typedef struct SysInitCSeqEventQueue {
    SwarmListNode free_list;
    SwarmListNode alloc_list;
    s32 event_count;
} SysInitCSeqEventQueue;

typedef struct SysInitCSeqEndEvtMsg {
    SysInitCSeqSynthVoice *voice;
} SysInitCSeqEndEvtMsg;

typedef struct SysInitCSeqEnvEvtMsg {
    SysInitCSeqSynthVoice *voice;
    s32 decay_time;
    u8 decay_volume;
    u8 reserved_09[3]; /* TODO: verify envelope event padding */
} SysInitCSeqEnvEvtMsg;

typedef struct SysInitCSeqOscEvtMsg {
    SysInitCSeqVoiceState *voice_state;
    void *osc_state;
    u8 chan;
    u8 reserved_09[3]; /* TODO: verify oscillator event padding */
} SysInitCSeqOscEvtMsg;

typedef struct SysInitCSeqPriorityEvtMsg {
    u8 chan;
    u8 priority;
    u8 reserved_02[2]; /* TODO: verify priority event padding */
} SysInitCSeqPriorityEvtMsg;

typedef union SysInitCSeqPlayerEventMsg {
    SysInitCSeqEndEvtMsg note_end;
    SysInitCSeqEnvEvtMsg env;
    SysInitCSeqOscEvtMsg osc;
    SysInitCSeqPriorityEvtMsg priority;
    SysInitCSeq *target;
    void *bank;
    s16 vol;
    u8 raw_bytes[12];
} SysInitCSeqPlayerEventMsg;

/* Event dispatched by the compressed sequence player's voice handler loop. */
typedef struct SysInitCSeqPlayerEvent {
    s16 type;
    u16 reserved_02; /* TODO: verify player event alignment padding */
    SysInitCSeqPlayerEventMsg msg;
} SysInitCSeqPlayerEvent;

/* Compressed MIDI sequence player state registered with the audio synthesizer driver. */
typedef struct SysInitCSeqPlayer {
    struct SysInitCSeqPlayer *next;
    struct SysInitCSeqPlayer *client_data;
    SysInitVoiceHandler handler;
    s32 call_time;
    s32 samples_left;
    void *drvr;
    SysInitCSeq *target;
    s32 cur_time;
    void *bank;
    s32 uspt;
    s32 next_delta;
    s32 state;
    s16 chan_mask;
    s16 vol;
    u8 max_channels;
    u8 reserved_35[3]; /* TODO: verify player alignment bytes 0x35..0x37 */
    SysInitCSeqPlayerEvent cur_event;
    SysInitCSeqEventQueue evtq;
    s32 frame_time;
    SysInitCSeqChanState *chan_state;
    SysInitCSeqVoiceState *valloc_list;
    SysInitCSeqVoiceState *valloc_tail;
    SysInitCSeqVoiceState *vfree_list;
    void *init_osc;
    SysInitOscUpdateFn update_osc;
    void *stop_osc;
} SysInitCSeqPlayer;

#endif /* BOOT_SYSTEM_INIT_PART04_H */
