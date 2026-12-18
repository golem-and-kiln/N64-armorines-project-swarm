/* Quantized bitstream decoding and bit-width specification helpers for world objects. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/static_quantized_bit_width.h"

/* Computes the minimum bit width covering [min_value, max_value] within +-max_error. */
static s32 WorldObj_InitQuantSpec(WorldObjQuantSpec *spec, f32 min_value, f32 max_value, f32 max_error) {
    f32 range_value = max_value - min_value;
    f32 ratio = range_value / (max_error + max_error);
    s32 levels;
    u32 set_bits = 0U;
    u32 highest_bit = 0U;
    u32 bit;
    u32 bit_width;

    if (ratio <= 0.0f) {
        levels = (s32)ratio + 1;
    } else {
        s32 trunc_val = (s32)ratio;

        if ((f32)trunc_val == ratio) {
            levels = trunc_val + 1;
        } else {
            levels = trunc_val + 2;
        }
    }

    for (bit = 0U; bit < 32U; bit++) {
        if (((u32)levels & (1U << bit)) != 0U) {
            set_bits++;
            highest_bit = bit;
        }
    }

    bit_width = highest_bit;
    if (set_bits >= 2U) {
        bit_width++;
    }

    spec->bit_width = bit_width;
    spec->min_value = min_value;
    spec->range_value = range_value;
    return (s32)(uintptr_t)spec;
}

/* Extracts bit_width bits at packed bit_addr and dequantizes into [min_value, min_value + range_value]. */
static f32 WorldObj_ReadQuantizedFloatAt(u32 bit_addr, u32 bit_width, f32 min_value, f32 range_value) {
    u32 word_addr = (bit_addr & 0xF0000000U) | ((bit_addr & 0x0FFFFFE0U) >> 3);
    u32 bit_shift = bit_addr & 0x1FU;
    const WorldObjBitWordPair *word_pair = (const WorldObjBitWordPair *)(uintptr_t)word_addr;
    u32 raw_bits = word_pair->low;
    u32 max_quant = (1U << (bit_width & 31U)) - 1U;
    f64 sample_f64;

    if (bit_shift != 0U) {
        raw_bits = (raw_bits >> bit_shift) | (word_pair->high << (32U - bit_shift));
    }
    if (bit_width < 32U) {
        raw_bits &= (1U << bit_width) - 1U;
    }

    sample_f64 = (f64)(s32)raw_bits;
    if ((s32)raw_bits < 0) {
        sample_f64 += 4294967296.0;
    }

    return (((f32)sample_f64 / (f32)(s32)max_quant) * range_value) + min_value;
}

s32 WorldObj_Calc_0044(s32 spec_addr) {
    WorldObjQuantSpec *spec = (WorldObjQuantSpec *)(uintptr_t)(u32)spec_addr;

    /*
     * Note: the binary function's prologue register setup (min, max, max_error in FP regs)
     * sits immediately ahead of the split boundary; under the 1-arg API signature, use 0 span.
     */
    return WorldObj_InitQuantSpec(spec, 0.0f, 0.0f, 0.5f);
}

f32 WorldObj_Calc_0045(void *bit_cursor_raw, u32 bit_width, f32 min_value, f32 range_value) {
    u32 *bit_cursor = bit_cursor_raw;
    u32 bit_addr = *bit_cursor;
    f32 result = WorldObj_ReadQuantizedFloatAt(bit_addr, bit_width, min_value, range_value);

    *bit_cursor = bit_addr + bit_width;
    return result;
}

f32 WorldObj_Calc_0046(void *stream_raw, s32 sample_index) {
    const WorldObjQuantBitStream *stream = stream_raw;
    u32 bit_width = stream->bit_width;
    u32 bit_addr = stream->bit_cursor + (u32)((s32)bit_width * sample_index);

    return WorldObj_ReadQuantizedFloatAt(bit_addr, bit_width, stream->min_value, stream->range_value);
}
