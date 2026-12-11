#ifndef VEC_MATRIX_PART04_H
#define VEC_MATRIX_PART04_H

#include "common.h"

/* Frame timing table exposing the per-tick frame step for math interpolation. */
typedef struct MathFrameTiming {
    u32 reserved_00; /* TODO: inspect offset 0x00 usage in core/camera modules */
    f32 frame_step;
} MathFrameTiming;

STATIC_ASSERT(offsetof(MathFrameTiming, frame_step) == 0x04U, "MathFrameTiming frame_step offset mismatch");

/* Boot table seed word read when the active subsystem overrides PRNG state. */
typedef struct MathBootRngState {
    u32 seed;
} MathBootRngState;

STATIC_ASSERT(offsetof(MathBootRngState, seed) == 0x00U, "MathBootRngState seed offset mismatch");

#endif /* VEC_MATRIX_PART04_H */
