#ifndef AUDIO_SYNTH_DRIVER_PART06_H
#define AUDIO_SYNTH_DRIVER_PART06_H

#include "common.h"
#include "types/swarm_structs.h"

#define SYNTH_FILTER_ADD_UPDATE       3
#define SYNTH_FILTER_SET_DRAM         6

#define SYNTH_FILTER_STOP_VOICE       0
#define SYNTH_FILTER_SET_PITCH        7
#define SYNTH_FILTER_SET_VOLUME       0x0B
#define SYNTH_FILTER_SET_PAN          0x0C
#define SYNTH_FILTER_START_VOICE_ALT  0x0D
#define SYNTH_FILTER_START_VOICE      0x0E
#define SYNTH_FILTER_RESET            0x0F
#define SYNTH_FILTER_SET_FXAMT        0x10

#define SYNTH_STEAL_OFFSET            0x200
#define SYNTH_STEAL_RAMP_MARGIN       0x40
#define SYNTH_MAX_OUT_SAMPLES         0xA0
#define SYNTH_ACMD_SEGMENT_OP         0x07000000U

#define SYNTH_PTR_SIZE                4
#define SYNTH_SAVE_SIZE               0x1C
#define SYNTH_PARAM_SIZE              0x1C
#define SYNTH_AUX_BUS_SIZE            0x20
#define SYNTH_MAIN_BUS_SIZE           0x4C
#define SYNTH_PVOICE_SIZE             0xDC
#define SYNTH_LOAD_FILTER_BYTES       0x48
#define SYNTH_RESAMPLE_FILTER_BYTES   0x34
#define SYNTH_ENV_MIXER_BYTES         0x4C

typedef struct SwarmAudioCmd {
    u32 w0;
    u32 w1;
} SwarmAudioCmd;

STATIC_ASSERT(sizeof(SwarmAudioCmd) == 0x08, "SwarmAudioCmd size mismatch");

typedef struct SwarmSynthFilter {
    struct SwarmSynthFilter *next;
    SwarmAudioCmd *(*handler)(void *filter, s16 *out_count, s32 samples, s32 cur_samples,
                              SwarmAudioCmd *cmd_list);
    void (*set_param)(void *filter, s32 param_id, void *param);
} SwarmSynthFilter;

typedef struct SwarmSaveFilter {
    SwarmSynthFilter *next;
    SwarmAudioCmd *(*handler)(void *filter, s16 *out_count, s32 samples, s32 cur_samples,
                              SwarmAudioCmd *cmd_list);
    void (*set_param)(void *filter, s32 param_id, s32 value);
} SwarmSaveFilter;

typedef struct SwarmSynthPlayer {
    struct SwarmSynthPlayer *next;
    void *client_data;
    s32 (*handler)(void *player);
    s32 call_time;
    s32 samples_left;
} SwarmSynthPlayer;

typedef struct SwarmSynthVoiceConfig {
    s16 priority;
    s16 fx_bus;
    u8 unity_pitch;
    u8 reserved_05[3]; /* TODO: verify trailing padding bytes 0x05..0x07 */
} SwarmSynthVoiceConfig;

STATIC_ASSERT(offsetof(SwarmSynthVoiceConfig, priority) == 0x00, "SwarmSynthVoiceConfig priority mismatch");
STATIC_ASSERT(offsetof(SwarmSynthVoiceConfig, fx_bus) == 0x02, "SwarmSynthVoiceConfig fx_bus mismatch");
STATIC_ASSERT(offsetof(SwarmSynthVoiceConfig, unity_pitch) == 0x04, "SwarmSynthVoiceConfig unity_pitch mismatch");

typedef struct SwarmSynthVoice SwarmSynthVoice;

typedef struct SwarmSynthPVoice {
    SwarmListNode node;
    SwarmSynthVoice *vvoice;
    SwarmSynthFilter *channel_knob;
    u8 decoder[SYNTH_LOAD_FILTER_BYTES];
    u8 resampler[SYNTH_RESAMPLE_FILTER_BYTES];
    u8 env_mixer[SYNTH_ENV_MIXER_BYTES];
    s32 offset;
} SwarmSynthPVoice;

struct SwarmSynthVoice {
    SwarmListNode node;
    SwarmSynthPVoice *pvoice;
    f32 unity_pitch;
    u32 reserved_10; /* TODO: verify ALVoice field at 0x10 */
    s16 samples;
    s16 priority;
    s16 fx_bus;
    s16 unity_pitch_bus;
};

typedef struct SwarmSynthParam {
    struct SwarmSynthParam *next;
    s32 delta;
    s16 type;
    s16 samples;
    union {
        f32 pitch;
        s32 value;
        void *ptr;
    } data;
    union {
        s32 samples;
        struct {
            s16 volume;
            u8 pan;
            u8 fx_mix;
        } start;
    } more;
    s32 duration_samples;
    s32 wavetable;
} SwarmSynthParam;

typedef struct SwarmSynthConfig {
    s32 max_vvoices;
    s32 max_pvoices;
    s32 max_updates;
    s32 reserved_0c; /* TODO: verify ALSynConfig field at 0x0C */
    s32 dmaproc;
    s32 heap;
    s32 output_rate;
    u8 fx_type;
    u8 reserved_1d[3]; /* TODO: verify trailing padding bytes 0x1D..0x1F */
} SwarmSynthConfig;

STATIC_ASSERT(offsetof(SwarmSynthConfig, max_pvoices) == 0x04, "SwarmSynthConfig max_pvoices mismatch");
STATIC_ASSERT(offsetof(SwarmSynthConfig, max_updates) == 0x08, "SwarmSynthConfig max_updates mismatch");
STATIC_ASSERT(offsetof(SwarmSynthConfig, dmaproc) == 0x10, "SwarmSynthConfig dmaproc mismatch");
STATIC_ASSERT(offsetof(SwarmSynthConfig, heap) == 0x14, "SwarmSynthConfig heap mismatch");
STATIC_ASSERT(offsetof(SwarmSynthConfig, output_rate) == 0x18, "SwarmSynthConfig output_rate mismatch");
STATIC_ASSERT(offsetof(SwarmSynthConfig, fx_type) == 0x1C, "SwarmSynthConfig fx_type mismatch");

typedef struct SwarmSynthDriver {
    SwarmSynthPlayer *head;
    SwarmListNode p_free_list;
    SwarmListNode p_alloc_list;
    SwarmListNode p_pending_list;
    s32 cur_samples;
    s32 param_samples;
    s32 dma;
    s32 heap;
    SwarmSynthParam *param_list;
    void *aux_bus;
    void *main_bus;
    SwarmSaveFilter *save;
    s32 num_pvoices;
    s32 max_bus;
    s32 output_rate;
    s32 max_out_samples;
} SwarmSynthDriver;

#endif /* AUDIO_SYNTH_DRIVER_PART06_H */
