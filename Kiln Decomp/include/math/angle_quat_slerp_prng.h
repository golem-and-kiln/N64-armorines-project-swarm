#ifndef MATH_ANGLE_QUAT_SLERP_PRNG_H
#define MATH_ANGLE_QUAT_SLERP_PRNG_H

#include "common.h"

/* Frame timing table exposing the per-tick frame step for math interpolation. */
typedef struct MathFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;
} MathFrameTiming;

STATIC_ASSERT(offsetof(MathFrameTiming, frame_step) == 0x04U, "MathFrameTiming frame_step offset mismatch");

/* Boot table seed word read when the active subsystem overrides PRNG state. */
typedef struct MathBootRngState {
    u32 seed;
} MathBootRngState;

STATIC_ASSERT(offsetof(MathBootRngState, seed) == 0x00U, "MathBootRngState seed offset mismatch");

#endif /* MATH_ANGLE_QUAT_SLERP_PRNG_H */
