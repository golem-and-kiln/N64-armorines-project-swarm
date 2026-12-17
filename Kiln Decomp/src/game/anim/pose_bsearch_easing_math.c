/* Low-level memory compare, binary search, cosine easing, pointer range checks, and scalar math helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/pose_bsearch_easing_math.h"

static s32 AnimPose_IsAddrInRange(u32 addr, const void *start_ptr, u32 size) {
    u32 start = (u32)(uintptr_t)start_ptr;

    return (addr >= start && addr < (start + size)) ? 1 : 0;
}

static s32 AnimPose_IsAddrBetween(u32 addr, const void *start_ptr, const void *end_ptr) {
    u32 start = (u32)(uintptr_t)start_ptr;
    u32 end = (u32)(uintptr_t)end_ptr;

    return (addr >= start && addr < end) ? 1 : 0;
}

s32 AnimPose_Get_0097(u32 lhs_addr, s32 rhs_addr, s32 size) {
    u32 cur_lhs = lhs_addr;
    u32 cur_rhs = (u32)rhs_addr;
    u32 end_addr = cur_lhs + (u32)size;

    if (size >= 4 && (cur_lhs & 3U) == 0U && (cur_rhs & 3U) == 0U) {
        u32 word_limit = end_addr - 4U;

        while (cur_lhs <= word_limit) {
            const AnimWordSlot *lhs_word = (const AnimWordSlot *)(uintptr_t)cur_lhs;
            const AnimWordSlot *rhs_word = (const AnimWordSlot *)(uintptr_t)cur_rhs;

            if (lhs_word->word != rhs_word->word) {
                break;
            }
            cur_lhs += 4U;
            cur_rhs += 4U;
        }
    }

    while (cur_lhs < end_addr) {
        const AnimByteSlot *lhs_byte = (const AnimByteSlot *)(uintptr_t)cur_lhs;
        const AnimByteSlot *rhs_byte = (const AnimByteSlot *)(uintptr_t)cur_rhs;

        if (lhs_byte->byte != rhs_byte->byte) {
            return (lhs_byte->byte < rhs_byte->byte) ? -1 : 1;
        }
        cur_lhs += 1U;
        cur_rhs += 1U;
    }

    return 0;
}

u32 AnimPose_Get_0098(s32 table_addr, s32 count, u32 target_key) {
    const AnimWordSlot *entries = (const AnimWordSlot *)(uintptr_t)(u32)table_addr;
    u32 lo;
    u32 hi;

    if (count == 0) {
        return 0xFFFFFFFFU;
    }

    lo = 0U;
    hi = (u32)count - 1U;
    while (lo < hi) {
        u32 mid = (lo + hi) >> 1;

        if (entries[mid].word >= target_key) {
            hi = mid;
        } else {
            lo = mid + 1U;
        }
    }

    if (entries[lo].word != target_key) {
        return 0xFFFFFFFFU;
    }
    return lo;
}

/* Note: in the original binary, four unreferenced bit-array helpers follow this function's return. */
s32 AnimPose_Get_0099(s32 table_addr, s32 count, u32 target_key, void *out_first, void *out_last) {
    const AnimWordSlot *entries = (const AnimWordSlot *)(uintptr_t)(u32)table_addr;
    s32 *first_idx_out = out_first;
    s32 *last_idx_out = out_last;
    u32 match_idx = AnimPose_Get_0098(table_addr, count, target_key);
    s32 left;
    s32 right;

    if (match_idx == 0xFFFFFFFFU) {
        return 0;
    }

    left = (s32)match_idx - 1;
    while (left >= 0 && entries[left].word == target_key) {
        left -= 1;
    }
    *first_idx_out = left + 1;

    right = (s32)match_idx + 1;
    while (right < count && entries[right].word == target_key) {
        right += 1;
    }
    *last_idx_out = right - 1;

    return 1;
}

f32 AnimPose_Update_0100(f32 t) {
    f32 clamped = t;

    if (clamped < 0.0f) {
        clamped = 0.0f;
    } else if (clamped > ANIM_EASE_ONE) {
        clamped = ANIM_EASE_ONE;
    }

    return (ANIM_EASE_ONE - cosf(clamped * ANIM_EASE_PI)) * ANIM_EASE_HALF;
}

/* Note: in the original binary, an unreferenced BSS range check follows this function's return. */
s32 AnimPose_Get_0101(u32 addr) {
    void *ext_data_start = LevelLoad_Update_0023;

    if (AnimPose_IsAddrInRange(addr, kCoreTable_0004, ANIM_MAIN_DATA_SIZE) != 0 ||
        (addr >= ANIM_MAIN_RODATA_START_ADDR &&
         addr < (ANIM_MAIN_RODATA_START_ADDR + ANIM_MAIN_RODATA_SIZE)) ||
        AnimPose_IsAddrInRange(addr, kAnimTable_0015, ANIM_TABLE_0015_SIZE) != 0 ||
        AnimPose_IsAddrBetween(addr, &gAnimState_0003, &gAnimState_0004) != 0 ||
        AnimPose_IsAddrBetween(addr, ext_data_start, &gAnimState_0002) != 0) {
        return 1;
    }

    return 0;
}

s32 AnimPose_Get_0102(u32 addr) {
    void *ext_code_start = MissionCore_Update_0001;

    if (AnimPose_IsAddrInRange(addr, gAnimState_0001, ANIM_MAIN_CODE_SIZE) != 0 ||
        AnimPose_IsAddrInRange(addr, ext_code_start, ANIM_EXT1_CODE_SIZE) != 0) {
        return 1;
    }

    return 0;
}

/* Pass-through sprintf debug wrappers with register parameters omitted in game_api.h; no callers in ROM. */
void AnimPose_Update_0103(void) {
}

void AnimPose_Update_0104(void) {
}

void AnimPose_Update_0105(s32 extra_arg0) {
    (void)extra_arg0;
}

void AnimPose_Update_0106(s32 extra_arg0, s32 extra_arg1) {
    (void)extra_arg0;
    (void)extra_arg1;
}

/* Note: in the original binary, unreferenced overflow and min_u8 helpers follow this function's return. */
s32 AnimPose_Calc_0107(f32 value) {
    if ((value < ANIM_SUB_EPSILON_POS) && (ANIM_SUB_EPSILON_NEG < value) && (value != 0.0f)) {
        return 1;
    }
    return 0;
}

/* Note: in the original binary, unreferenced u8/u16/u32/s8/s16 math helpers follow this function's return. */
s32 AnimPose_Get_0108(s32 a, s32 b) {
    u32 byte_a = (u32)a & 0xFFU;
    u32 byte_b = (u32)b & 0xFFU;

    return (s32)((byte_a < byte_b) ? byte_a : byte_b);
}

/* Note: in the original binary, unreferenced min_s32 and clamp_s32 helpers follow this function's return. */
s32 AnimPose_Get_0109(s32 a, s32 b) {
    return (a > b) ? a : b;
}

s32 AnimPose_Get_0110(s32 value) {
    return (value < 0) ? -value : value;
}

f32 AnimPose_Step_0111(f32 a, f32 b) {
    return (a <= b) ? b : a;
}

/* Note: in the original binary, unreferenced clamp_f32/abs_f32/f64 math helpers follow this function's return. */
f32 AnimPose_Get_0112(f32 a, f32 b) {
    return (b <= a) ? b : a;
}
