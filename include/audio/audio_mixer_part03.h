#ifndef AUDIO_MIXER_PART03_H
#define AUDIO_MIXER_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

#define AUDIO_DEBUG_TEXT_BUF_SIZE 256
#define AUDIO_DEBUG_ALPHA_OPAQUE  0xFF
#define AUDIO_FPS_WINDOW_RESET_AT 0x78
#define AUDIO_FPS_WINDOW_HALF     0x3C
#define AUDIO_FPS_MS_PER_SECOND   1000.0f
#define AUDIO_FPS_MIN_RESET       9999.0f
#define AUDIO_FPS_MAX_RESET       (-1.0f)
#define AUDIO_FPS_HALF_SCALE      0.5f
#define AUDIO_FIXED_FRAC_SCALE    100.0f
#define AUDIO_ADJUST_TICK_RATE    15.0f
#define AUDIO_BYTES_TO_KB_SHIFT   10

/* Render target prefix exposing the active display-list buffer address at 0x114. */
typedef struct AudioDebugRenderTarget {
    u32 reserved_00[0x45]; /* TODO: verify render target header fields 0x00..0x113 */
    u32 dl_buffer_addr;    /* 0x114: active display-list buffer address */
} AudioDebugRenderTarget;

STATIC_ASSERT(offsetof(AudioDebugRenderTarget, dl_buffer_addr) == 0x114U,
              "AudioDebugRenderTarget dl_buffer_addr mismatch");

/* Frame counter and minimum FPS tracker stored at kAudioTable_0008. */
typedef struct AudioDebugPerfCounters {
    s32 frame_counter; /* 0x00: total debug overlay updates */
    f32 min_fps;       /* 0x04: minimum observed FPS in current sample window */
} AudioDebugPerfCounters;

STATIC_ASSERT(sizeof(AudioDebugPerfCounters) == 0x08U, "AudioDebugPerfCounters size mismatch");
STATIC_ASSERT(offsetof(AudioDebugPerfCounters, min_fps) == 0x04U,
              "AudioDebugPerfCounters min_fps mismatch");

/* Maximum and accumulated FPS state stored at gAudioFloat_0009. */
typedef struct AudioDebugFpsAccum {
    f32 max_fps; /* 0x00: maximum observed FPS in current sample window */
    f32 fps_sum; /* 0x04: accumulated FPS total over sample window */
} AudioDebugFpsAccum;

STATIC_ASSERT(sizeof(AudioDebugFpsAccum) == 0x08U, "AudioDebugFpsAccum size mismatch");
STATIC_ASSERT(offsetof(AudioDebugFpsAccum, fps_sum) == 0x04U,
              "AudioDebugFpsAccum fps_sum mismatch");

/* Frame timing descriptor prefix at kCameraTable_0008. */
typedef struct AudioDebugFrameTiming {
    u32 reserved_00; /* TODO: verify timing header word at 0x00 */
    f32 frame_step;  /* 0x04: nonzero when frame timing overlay is active */
} AudioDebugFrameTiming;

STATIC_ASSERT(sizeof(AudioDebugFrameTiming) == 0x08U, "AudioDebugFrameTiming size mismatch");
STATIC_ASSERT(offsetof(AudioDebugFrameTiming, frame_step) == 0x04U,
              "AudioDebugFrameTiming frame_step mismatch");

/* Heap bounds prefix at gCoreState_0038. */
typedef struct AudioDebugHeapBounds {
    u32 start_addr; /* 0x00: heap arena start address */
    u32 end_addr;   /* 0x04: heap arena end address */
} AudioDebugHeapBounds;

STATIC_ASSERT(sizeof(AudioDebugHeapBounds) == 0x08U, "AudioDebugHeapBounds size mismatch");
STATIC_ASSERT(offsetof(AudioDebugHeapBounds, end_addr) == 0x04U,
              "AudioDebugHeapBounds end_addr mismatch");

/* Opaque 8-byte display-list entry passed to AudioMix_Update_0030. */
typedef struct AudioDebugDisplayCmd {
    u32 words[2];
} AudioDebugDisplayCmd;

STATIC_ASSERT(sizeof(AudioDebugDisplayCmd) == 0x08U, "AudioDebugDisplayCmd size mismatch");

#endif /* AUDIO_MIXER_PART03_H */
