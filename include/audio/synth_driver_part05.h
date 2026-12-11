#ifndef AUDIO_SYNTH_DRIVER_PART05_H
#define AUDIO_SYNTH_DRIVER_PART05_H

#include "common.h"
#include "types/swarm_structs.h"

#define AUDIO_SNDP_STATE_STOPPED  0
#define AUDIO_SNDP_STATE_PLAYING  1
#define AUDIO_SNDP_STATE_STOPPING 2

#define AUDIO_SNDP_PLAY_EVT       0
#define AUDIO_SNDP_STOP_EVT       1
#define AUDIO_SNDP_PAN_EVT        2
#define AUDIO_SNDP_VOL_EVT        3
#define AUDIO_SNDP_PITCH_EVT      4
#define AUDIO_SNDP_API_EVT        5
#define AUDIO_SNDP_DECAY_EVT      6
#define AUDIO_SNDP_END_EVT        7
#define AUDIO_SNDP_FXMIX_EVT      8

#define AUDIO_SNDP_FRAME_TIME_US  0x3E80
#define AUDIO_SNDP_VOL_UPDATE_US  1000
#define AUDIO_SNDP_PAN_CENTER     64
#define AUDIO_SNDP_PAN_MAX        127
#define AUDIO_SNDP_VOL_SCALE_DIV  127
#define AUDIO_SNDP_MIN_PITCH      9.999999747378752e-05f
#define AUDIO_SNDP_MAX_TIME_US    0x7FFFFFFF
#define AUDIO_SNDP_MAX_TIME_F64   2147483647.0
#define AUDIO_SNDP_NO_DECAY       (-1)
#define AUDIO_SNDP_TARGET_NONE    (-1)

typedef struct SwarmSndpEnvelope {
    s32 attack_time;
    s32 decay_time;
    s32 release_time;
    u8 attack_volume;
    u8 decay_volume;
    u16 reserved_0e; /* TODO: verify envelope trailing alignment bytes 0x0E..0x0F */
} SwarmSndpEnvelope;

STATIC_ASSERT(sizeof(SwarmSndpEnvelope) == 0x10, "SwarmSndpEnvelope size mismatch");

typedef struct SwarmSndpSound {
    SwarmSndpEnvelope *envelope;
    void *key_map;
    void *wavetable;
    u8 sample_pan;
    u8 sample_volume;
    s16 flags;
} SwarmSndpSound;

typedef struct SwarmSndpVoiceConfig {
    s16 priority;
    s16 fx_bus;
    s8 unity_pitch;
    u8 reserved_05[3]; /* TODO: verify voice config alignment bytes 0x05..0x07 */
} SwarmSndpVoiceConfig;

STATIC_ASSERT(sizeof(SwarmSndpVoiceConfig) == 0x08, "SwarmSndpVoiceConfig size mismatch");

typedef struct SwarmSndpSoundState {
    u8 voice[0x1C];
    SwarmSndpSound *sound;
    s16 priority;
    u16 reserved_22; /* TODO: verify alignment bytes 0x22..0x23 */
    f32 pitch;
    s32 state;
    s16 vol;
    u8 pan;
    u8 fx_mix;
} SwarmSndpSoundState;

typedef union SwarmSndpEventMsg {
    f32 pitch;
    s32 pitch_bits;
    s16 vol;
    u8 pan;
    u8 fx_mix;
    u8 raw_bytes[8];
} SwarmSndpEventMsg;

typedef struct SwarmSndpEvent {
    s16 type;
    u16 reserved_02; /* TODO: verify event alignment bytes 0x02..0x03 */
    SwarmSndpSoundState *state;
    SwarmSndpEventMsg msg;
} SwarmSndpEvent;

typedef struct SwarmSndpQueueView {
    SwarmListNode free_list;
    SwarmListNode alloc_list;
    s32 event_count;
} SwarmSndpQueueView;

typedef struct SwarmSndpEventNode {
    SwarmListNode node;
    s32 delta;
    SwarmSndpEvent evt;
} SwarmSndpEventNode;

typedef struct SwarmSndpConfig {
    s32 max_sounds;
    s32 max_events;
    s32 heap;
} SwarmSndpConfig;

typedef struct SwarmSndPlayer {
    struct SwarmSndPlayer *next;
    void *client_data;
    void (*handler)(void *player);
    s32 call_time;
    s32 samples_left;
    SwarmSndpQueueView evtq;
    SwarmSndpEvent cur_event;
    void *drvr;
    s32 target;
    SwarmSndpSoundState *snd_state;
    u32 max_sounds;
    s32 frame_time;
    s32 next_delta;
    s32 cur_time;
} SwarmSndPlayer;

typedef struct SwarmSynthDriverView {
    SwarmSndPlayer *head;
    u32 reserved_04[7]; /* TODO: verify synth driver fields 0x04..0x1F */
    s32 cur_samples;
} SwarmSynthDriverView;

#endif /* AUDIO_SYNTH_DRIVER_PART05_H */
