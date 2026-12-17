#ifndef AUDIO_SYNTH_VOICE_SAMPLE_UTILS_H
#define AUDIO_SYNTH_VOICE_SAMPLE_UTILS_H

#include "common.h"
#include "types/swarm_structs.h"

typedef struct AudioSynthDriver {
    u32 pad_00;          /* 0x00: unreferenced padding */
    SwarmListNode free_list;  /* 0x04: free physical voice list */
    u32 pad_0c[2];       /* 0x0C: unreferenced padding */
    SwarmListNode pending_list; /* 0x14: pending/deferred free voice list */
    u32 pad_1c[10];      /* 0x1C: unreferenced padding */
    s32 output_rate;          /* 0x44: synthesizer output sample rate (Hz) */
} AudioSynthDriver;

#endif /* AUDIO_SYNTH_VOICE_SAMPLE_UTILS_H */
