#ifndef AUDIO_SYNTH_DRIVER_PART07_H
#define AUDIO_SYNTH_DRIVER_PART07_H

#include "common.h"
#include "types/swarm_structs.h"

typedef struct AudioSynthDriver {
    u32 reserved_00;          /* TODO: verify player list head at 0x00 */
    SwarmListNode free_list;  /* 0x04: free physical voice list */
    u32 reserved_0c[2];       /* TODO: verify allocated voice list head at 0x0C */
    SwarmListNode pending_list; /* 0x14: pending/deferred free voice list */
    u32 reserved_1c[10];      /* TODO: verify sample counters and heap fields at 0x1C..0x40 */
    s32 output_rate;          /* 0x44: synthesizer output sample rate (Hz) */
} AudioSynthDriver;

#endif /* AUDIO_SYNTH_DRIVER_PART07_H */
