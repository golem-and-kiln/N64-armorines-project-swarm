#ifndef CORE_FIXED_FLOAT_MTX_SLERP_H
#define CORE_FIXED_FLOAT_MTX_SLERP_H

#include "common.h"

/* N64 RSP 16.16 fixed-point matrix: 8 words of integer parts followed by 8 words of fractional parts. */
typedef struct CoreFixedMtx {
    u32 int_part[8];
    u32 frac_part[8];
} CoreFixedMtx;

STATIC_ASSERT(sizeof(CoreFixedMtx) == 0x40, "CoreFixedMtx size mismatch");
STATIC_ASSERT(offsetof(CoreFixedMtx, frac_part) == 0x20, "CoreFixedMtx frac_part mismatch");

#endif /* CORE_FIXED_FLOAT_MTX_SLERP_H */
