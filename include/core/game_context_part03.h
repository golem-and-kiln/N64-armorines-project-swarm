#ifndef CORE_GAME_CONTEXT_PART03_H
#define CORE_GAME_CONTEXT_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

/* Wrapper handle whose first word points to the root offset table. */
typedef struct CoreOffsetTableHandle {
    SwarmOffsetTable *root_table; /* 0x00: root offset table pointer */
} CoreOffsetTableHandle;

STATIC_ASSERT(offsetof(CoreOffsetTableHandle, root_table) == 0x00, "CoreOffsetTableHandle root_table mismatch");

/* Header at index 0 of each nested resource entry table. */
typedef struct CoreCacheEntryHeader {
    u32 reserved_words[2]; /* 0x00: TODO: verify entry header words 0..1 */
    u32 cache_key;         /* 0x08: ROM cache lookup key */
} CoreCacheEntryHeader;

STATIC_ASSERT(offsetof(CoreCacheEntryHeader, cache_key) == 0x08, "CoreCacheEntryHeader cache_key mismatch");

/* N64 RSP 16.16 fixed-point 4x4 matrix: 8 words of integer parts followed by 8 words of fractional parts. */
typedef struct CoreRspFixedMtx {
    u32 int_part[8];  /* 0x00: upper 16-bit integer parts packed in column pairs */
    u32 frac_part[8]; /* 0x20: lower 16-bit fractional parts packed in column pairs */
} CoreRspFixedMtx;

STATIC_ASSERT(sizeof(CoreRspFixedMtx) == 0x40, "CoreRspFixedMtx size mismatch");
STATIC_ASSERT(offsetof(CoreRspFixedMtx, frac_part) == 0x20, "CoreRspFixedMtx frac_part mismatch");

#endif /* CORE_GAME_CONTEXT_PART03_H */
