#ifndef CORE_RNC_DECOMPRESSION_WATCH_H
#define CORE_RNC_DECOMPRESSION_WATCH_H

#include "common.h"

typedef struct RncByteSlot {
    u8 byte;
} RncByteSlot;

typedef struct RncHuffCode {
    u16 mask;
    u16 code;
} RncHuffCode;

typedef struct RncHuffEntry {
    u8 code_len;
    u8 symbol;
    u16 extra_mask;
} RncHuffEntry;

typedef struct RncHuffTable {
    RncHuffCode codes[16];
    RncHuffEntry entries[16];
} RncHuffTable;

typedef struct Rnc1DecompressState {
    const u8 *src_cur;
    const u8 *src_end;
    u8 *dst_cur;
    u8 *dst_end;
    u32 bit_buffer;
    s32 bit_count;
    u32 req_mask;
    s32 req_bits;
    u32 last_bits;
    RncHuffTable *active_table;
    RncHuffTable raw_table;
    RncHuffTable dist_table;
    RncHuffTable len_table;
} Rnc1DecompressState;

typedef struct Rnc2BitReader {
    const u8 *src;
    u32 bit_buf;
} Rnc2BitReader;

#endif /* CORE_RNC_DECOMPRESSION_WATCH_H */
