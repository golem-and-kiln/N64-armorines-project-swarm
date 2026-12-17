#ifndef ANIM_POSE_BSEARCH_EASING_MATH_H
#define ANIM_POSE_BSEARCH_EASING_MATH_H

#include "common.h"

/* Segment base/size bounds used by pointer validation helpers. */
#define ANIM_MAIN_RODATA_START_ADDR 0x800AAAA0U
#define ANIM_MAIN_RODATA_SIZE       0x6494U
#define ANIM_MAIN_DATA_SIZE         0xC4A3U
#define ANIM_TABLE_0015_SIZE        0xBA0U
#define ANIM_MAIN_CODE_SIZE         0xA9F14U
#define ANIM_EXT1_CODE_SIZE         0x26108U

/* Cosine ease-in-out interpolation constants. */
#define ANIM_EASE_ONE               1.0f
#define ANIM_EASE_HALF              0.5f
#define ANIM_EASE_PI                3.1415929794311523f

/* Near-zero float denormal flush thresholds. */
#define ANIM_SUB_EPSILON_POS        1.000000013351432e-10f
#define ANIM_SUB_EPSILON_NEG        -1.000000013351432e-10f

/* Typed 32-bit word view for aligned memory comparison and sorted key search. */
typedef struct AnimWordSlot {
    u32 word;
} AnimWordSlot;

STATIC_ASSERT(sizeof(AnimWordSlot) == 4U, "AnimWordSlot size mismatch");

/* Typed 8-bit byte view for unaligned/tail memory comparison. */
typedef struct AnimByteSlot {
    u8 byte;
} AnimByteSlot;

STATIC_ASSERT(sizeof(AnimByteSlot) == 1U, "AnimByteSlot size mismatch");

#endif /* ANIM_POSE_BSEARCH_EASING_MATH_H */
