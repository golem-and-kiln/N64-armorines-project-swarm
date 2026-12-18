/* RNC Method 1/2 decompression routines and CP0 WatchLo debug watchpoint helper. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/rnc_decompression_watch.h"

static Rnc1DecompressState sRnc1State;

static u32 Rnc2_NextBit(Rnc2BitReader *reader) {
    u32 bit;

    reader->bit_buf <<= 1;
    if ((reader->bit_buf & 0xFFU) == 0U) {
        reader->bit_buf = ((u32)(*reader->src++) << 1) | 1U;
    }
    bit = (reader->bit_buf >> 8) & 1U;
    reader->bit_buf &= 0xFFU;
    return bit;
}

static u32 Rnc2_DecodeDistanceHigh(Rnc2BitReader *reader) {
    u32 dist_high = 0U;

    if (Rnc2_NextBit(reader) == 0U) {
        return 0U;
    }

    dist_high = Rnc2_NextBit(reader);
    if (Rnc2_NextBit(reader) != 0U) {
        dist_high = (dist_high << 1) | Rnc2_NextBit(reader) | 4U;
        if (Rnc2_NextBit(reader) == 0U) {
            dist_high = (dist_high << 1) | Rnc2_NextBit(reader);
        }
    } else {
        if (dist_high == 0U) {
            dist_high = 1U;
        }
        dist_high = (dist_high << 1) | Rnc2_NextBit(reader);
    }

    return (dist_high & 0xFFU) << 8;
}

static void Rnc2_Decompress(const u8 *src, u8 *dst) {
    Rnc2BitReader reader;
    u8 *dst_cur = dst;

    reader.src = src + 18;
    reader.bit_buf = 0x80U;
    (void)Rnc2_NextBit(&reader);
    (void)Rnc2_NextBit(&reader);

    for (;;) {
        u32 len;
        u32 dist_high;
        u32 dist;
        const u8 *match_src;
        u32 i;

        while (Rnc2_NextBit(&reader) == 0U) {
            *dst_cur++ = *reader.src++;
        }

        len = 2U;
        dist_high = 0U;

        if (Rnc2_NextBit(&reader) == 0U) {
            len = (len << 1) | Rnc2_NextBit(&reader);
            if (Rnc2_NextBit(&reader) != 0U) {
                len = ((len - 1U) << 1) | Rnc2_NextBit(&reader);
                if (len == 9U) {
                    u32 raw_blocks = 0U;
                    u32 raw_bytes;

                    for (i = 0U; i < 4U; i++) {
                        raw_blocks = (raw_blocks << 1) | Rnc2_NextBit(&reader);
                    }
                    raw_bytes = (raw_blocks + 3U) * 4U;
                    for (i = 0U; i < raw_bytes; i++) {
                        *dst_cur++ = *reader.src++;
                    }
                    continue;
                }
            }
            dist_high = Rnc2_DecodeDistanceHigh(&reader);
        } else if (Rnc2_NextBit(&reader) != 0U) {
            len = 3U;
            if (Rnc2_NextBit(&reader) != 0U) {
                len = (u32)(*reader.src++);
                if (len == 0U) {
                    if (Rnc2_NextBit(&reader) != 0U) {
                        continue;
                    }
                    break;
                }
                len += 8U;
            }
            dist_high = Rnc2_DecodeDistanceHigh(&reader);
        }

        dist = dist_high | (u32)(*reader.src++);
        match_src = dst_cur - dist - 1;
        for (i = 0U; i < len; i++) {
            *dst_cur++ = *match_src++;
        }
    }
}

void CoreList_Update_0016(s32 src_addr, s32 dst_addr, s32 packed_size, s32 unpacked_size) {
    RncByteSlot *src_slot = (RncByteSlot *)(uintptr_t)(u32)src_addr;
    RncByteSlot *dst_slot = (RncByteSlot *)(uintptr_t)(u32)dst_addr;
    void *src_raw = src_slot;
    void *dst_raw = dst_slot;
    const u8 *src = src_raw;
    u8 *dst = dst_raw;

    sRnc1State.src_cur = src;
    sRnc1State.src_end = src + packed_size;
    sRnc1State.dst_cur = dst;
    sRnc1State.dst_end = dst + unpacked_size;

    CoreList_Update_0017(src_addr);
}

void CoreList_Update_0017(s32 src_addr) {
    (void)src_addr;

    sRnc1State.bit_buffer = ((u32)sRnc1State.src_cur[1] << 8) | (u32)sRnc1State.src_cur[0];
    sRnc1State.bit_count = 0;

    sRnc1State.req_mask = 2U;
    sRnc1State.req_bits = 2;
    CoreList_Update_0019();

    while (sRnc1State.src_cur < sRnc1State.src_end) {
        u32 chunk_rem;

        sRnc1State.active_table = &sRnc1State.raw_table;
        CoreList_Update_0021(0, 0, 0, 0U);
        sRnc1State.active_table = &sRnc1State.dist_table;
        CoreList_Update_0021(0, 0, 0, 0U);
        sRnc1State.active_table = &sRnc1State.len_table;
        CoreList_Update_0021(0, 0, 0, 0U);

        sRnc1State.req_mask = 0xFFFFFFFFU;
        sRnc1State.req_bits = 16;
        CoreList_Update_0019();
        chunk_rem = (sRnc1State.last_bits - 1U) & 0xFFFFU;

        for (;;) {
            s32 raw_count;

            sRnc1State.active_table = &sRnc1State.raw_table;
            raw_count = CoreList_Update_0018();
            if (raw_count > 0) {
                s32 idx;
                u32 lookahead;
                u32 keep_mask;

                for (idx = 0; idx < raw_count; idx++) {
                    *sRnc1State.dst_cur++ = *sRnc1State.src_cur++;
                }
                lookahead = ((u32)sRnc1State.src_cur[1] << 8) | (u32)sRnc1State.src_cur[0];
                keep_mask = (1U << (u32)sRnc1State.bit_count) - 1U;
                sRnc1State.bit_buffer = (sRnc1State.bit_buffer & keep_mask) | (lookahead << (u32)sRnc1State.bit_count);
            }

            if (chunk_rem == 0U) {
                break;
            }
            chunk_rem--;

            {
                s32 match_dist;
                s32 match_len_rem;
                const u8 *match_src;

                sRnc1State.active_table = &sRnc1State.dist_table;
                match_dist = CoreList_Update_0018();
                match_src = sRnc1State.dst_cur - match_dist - 1;

                sRnc1State.active_table = &sRnc1State.len_table;
                match_len_rem = CoreList_Update_0018();

                *sRnc1State.dst_cur++ = *match_src++;
                do {
                    *sRnc1State.dst_cur++ = *match_src++;
                } while (match_len_rem-- != 0);
            }
        }
    }
}

s32 CoreList_Update_0018(void) {
    const RncHuffTable *table = sRnc1State.active_table;
    u32 entry_idx = 0U;
    u8 code_len;
    u8 symbol;
    u32 decoded;

    while (entry_idx < 16U &&
           (sRnc1State.bit_buffer & table->codes[entry_idx].mask) != table->codes[entry_idx].code) {
        entry_idx++;
    }
    if (entry_idx >= 16U) {
        return 0;
    }

    code_len = table->entries[entry_idx].code_len;
    sRnc1State.bit_count -= (s32)code_len;
    if (sRnc1State.bit_count < 0) {
        sRnc1State.req_bits = (s32)code_len;
        CoreList_Get_0020();
        sRnc1State.bit_buffer >>= (u32)sRnc1State.req_bits;
    } else {
        sRnc1State.bit_buffer >>= (u32)code_len;
    }

    symbol = table->entries[entry_idx].symbol;
    decoded = (u32)symbol;
    if (symbol >= 2U) {
        u32 extra_bits = (u32)symbol - 1U;
        u32 extra_val = sRnc1State.bit_buffer & table->entries[entry_idx].extra_mask;

        sRnc1State.bit_count -= (s32)extra_bits;
        if (sRnc1State.bit_count < 0) {
            sRnc1State.req_bits = (s32)extra_bits;
            CoreList_Get_0020();
            sRnc1State.bit_buffer >>= (u32)sRnc1State.req_bits;
        } else {
            sRnc1State.bit_buffer >>= extra_bits;
        }
        decoded = (1U << extra_bits) | extra_val;
    }

    return (s32)decoded;
}

void CoreList_Update_0019(void) {
    sRnc1State.last_bits = sRnc1State.bit_buffer & sRnc1State.req_mask;
    sRnc1State.bit_count -= sRnc1State.req_bits;
    if (sRnc1State.bit_count < 0) {
        CoreList_Get_0020();
    }
    sRnc1State.bit_buffer >>= (u32)sRnc1State.req_bits;
}

void CoreList_Get_0020(void) {
    s32 old_bits = sRnc1State.bit_count + sRnc1State.req_bits;
    u32 next_low = (u32)sRnc1State.src_cur[2] << 16;
    u32 next_high = (u32)sRnc1State.src_cur[3] << 24;

    sRnc1State.bit_buffer >>= (u32)old_bits;
    sRnc1State.src_cur += 2;
    sRnc1State.bit_buffer |= next_high | next_low;
    sRnc1State.req_bits -= old_bits;
    sRnc1State.bit_count = 16 - sRnc1State.req_bits;
}

void CoreList_Update_0021(s32 unused_a0, s32 unused_a1, s32 unused_a2, u8 unused_a3) {
    RncHuffTable *table = sRnc1State.active_table;
    u8 lengths[32];
    s32 count;
    s32 sym;
    s32 bit_len;
    u32 step;
    u32 huff_code;
    u32 entry_idx;

    (void)unused_a0;
    (void)unused_a1;
    (void)unused_a2;
    (void)unused_a3;

    sRnc1State.req_mask = 0x1FU;
    sRnc1State.req_bits = 5;
    CoreList_Update_0019();
    count = (s32)sRnc1State.last_bits;
    if (count <= 0) {
        return;
    }

    for (sym = 0; sym < count; sym++) {
        sRnc1State.req_mask = 0xFU;
        sRnc1State.req_bits = 4;
        CoreList_Update_0019();
        lengths[sym] = (u8)sRnc1State.last_bits;
    }

    step = 0x80000000U;
    huff_code = 0U;
    entry_idx = 0U;

    for (bit_len = 1; bit_len <= 16; bit_len++) {
        for (sym = 0; sym < count; sym++) {
            if (lengths[sym] == (u8)bit_len && entry_idx < 16U) {
                u32 swapped = (huff_code >> 16) | (huff_code << 16);
                u32 rev = 0U;
                s32 bit_idx;

                table->codes[entry_idx].mask = (u16)((1U << (u32)bit_len) - 1U);
                for (bit_idx = 0; bit_idx < bit_len; bit_idx++) {
                    u32 top_bit = (swapped & 0x8000U) != 0U ? 0x8000U : 0U;
                    swapped <<= 1;
                    rev = ((rev & 0xFFFFU) >> 1) | top_bit;
                }
                table->codes[entry_idx].code = (u16)(rev >> (u32)(16 - bit_len));
                table->entries[entry_idx].code_len = (u8)bit_len;
                table->entries[entry_idx].symbol = (u8)sym;
                table->entries[entry_idx].extra_mask =
                    (sym > 0) ? (u16)((1U << (u32)(sym - 1)) - 1U) : 0xFFFFU;
                huff_code += step;
                entry_idx++;
            }
        }
        step >>= 1;
    }
}

s32 CoreList_Get_0022(s32 watch_addr, s32 watch_mode) {
    /* Programs R4300i CP0 WatchLo ($18) with aligned physical address and R/W flags, then reads WatchHi ($19). */
    u32 phys_aligned = (((u32)watch_addr << 4) >> 4) & ~0x7U;
    u32 watch_lo = phys_aligned | ((u32)watch_mode & 0x3U);

    (void)watch_lo;
    return -8;
}

void CoreList_Step_0023(
    s32 src_addr, s32 dst_addr, s32 packed_size, s32 unpacked_size,
    s32 saved_t0, s32 saved_t1, s32 saved_t2, s32 saved_t3,
    s32 saved_t4, s32 saved_t5, s32 saved_t6, s32 saved_t7) {
    /* Register-preserving trampoline in N64 binary to the RNC Method 2 unpacker; unpack directly here. */
    RncByteSlot *src_slot = (RncByteSlot *)(uintptr_t)(u32)src_addr;
    RncByteSlot *dst_slot = (RncByteSlot *)(uintptr_t)(u32)dst_addr;
    void *src_raw = src_slot;
    void *dst_raw = dst_slot;
    const u8 *src = src_raw;
    u8 *dst = dst_raw;

    (void)packed_size;
    (void)unpacked_size;
    (void)saved_t0;
    (void)saved_t1;
    (void)saved_t2;
    (void)saved_t3;
    (void)saved_t4;
    (void)saved_t5;
    (void)saved_t6;
    (void)saved_t7;

    Rnc2_Decompress(src, dst);
}
