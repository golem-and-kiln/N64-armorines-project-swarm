#ifndef AUDIO_SEQ_EVENT_TEMPO_QUEUE_H
#define AUDIO_SEQ_EVENT_TEMPO_QUEUE_H

#include "common.h"
#include "types/swarm_structs.h"

#define AUDIO_MIDI_META_STATUS    0xFFU
#define AUDIO_MIDI_META_TEMPO     0x51U
#define AUDIO_MIDI_CC_STATUS_BASE 0xB0U
#define AUDIO_MIDI_CC_REVERB      0x5BU

#define AUDIO_EVT_TYPE_CLOCK      0
#define AUDIO_EVT_TYPE_MIDI       0x02
#define AUDIO_EVT_TYPE_TEMPO_VAL  0x0A
#define AUDIO_EVT_TYPE_SEQ_SET    0x0D
#define AUDIO_EVT_TYPE_VOL        0x0E
#define AUDIO_EVT_TYPE_STOP       0x0F
#define AUDIO_EVT_TYPE_FLUSH      0x11
#define AUDIO_EVT_TYPE_TEMPO_EVT  0x15
#define AUDIO_EVT_TYPE_NONE       (-1)

#define AUDIO_DEFAULT_USPT        488
#define AUDIO_SEQ_STATE_PLAYING   1
#define AUDIO_DELTA_APPEND_END    0x7FFFFFFF

typedef struct SwarmAudioMidiMsg {
    s32 ticks;
    u8 status;
    u8 byte1;
    u8 byte2;
    u8 reserved_07;
    s32 duration;
} SwarmAudioMidiMsg;

typedef struct SwarmAudioTempoMsg {
    s32 ticks;
    u8 status;
    u8 meta_type;
    u8 len;
    u8 byte1;
    u8 byte2;
    u8 byte3;
    u8 reserved_0a[2];
} SwarmAudioTempoMsg;

typedef union SwarmAudioEventMsg {
    SwarmAudioMidiMsg midi;
    SwarmAudioTempoMsg tempo;
    s32 value_s32;
    s16 value_s16;
    u8 raw_bytes[12];
} SwarmAudioEventMsg;

typedef struct SwarmAudioEvent {
    s16 type;
    u16 reserved_02;
    SwarmAudioEventMsg msg;
} SwarmAudioEvent;

STATIC_ASSERT(sizeof(SwarmAudioEvent) == 0x10, "SwarmAudioEvent size mismatch");

typedef struct SwarmAudioEventNode {
    SwarmListNode node;
    s32 delta;
    SwarmAudioEvent evt;
} SwarmAudioEventNode;

typedef struct SwarmAudioEventQueue {
    SwarmListNode free_list;
    SwarmListNode alloc_list;
    s32 event_count;
} SwarmAudioEventQueue;

typedef struct SwarmSeqTarget {
    u32 pad_00[2]; /* 0x00: unreferenced padding */
    f32 qnpt_recip;
} SwarmSeqTarget;

STATIC_ASSERT(offsetof(SwarmSeqTarget, qnpt_recip) == 0x08, "SwarmSeqTarget qnpt_recip mismatch");

typedef struct SwarmSeqPlayer {
    u32 pad_00[6]; /* 0x00: unreferenced padding */
    SwarmSeqTarget *target;
    u32 pad_1c[2]; /* 0x1C: unreferenced padding */
    s32 uspt;
    u32 pad_28;    /* 0x28: unreferenced padding */
    s32 state;
    u32 pad_30[6]; /* 0x30: unreferenced padding */
    SwarmAudioEventQueue evtq;
} SwarmSeqPlayer;

#endif /* AUDIO_SEQ_EVENT_TEMPO_QUEUE_H */
