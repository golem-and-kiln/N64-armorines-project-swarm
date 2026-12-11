#ifndef BOOT_ROM_LOADER_PART03_H
#define BOOT_ROM_LOADER_PART03_H

#include "common.h"

#define ROM_CACHE_FLAG_ACTIVE    0x0002U
#define ROM_CACHE_FLAG_PINNED    0x0100U
#define ROM_CACHE_FLAG_KEEP_MASK 0x0702U
#define ROM_CACHE_RNC_FLAGS      0x0022U
#define ROM_CACHE_LOAD_TAG       0x1B

/* Byte view for converting integer data addresses to void * without casts. */
typedef struct RomCacheDataBlock {
    u8 bytes[1];
} RomCacheDataBlock;

/* Single-word buffer view used for integer global slots and table headers. */
typedef struct RomCacheWordSlot {
    s32 value;
} RomCacheWordSlot;

/* Cached ROM asset descriptor (40 bytes on N64). */
typedef struct RomCacheEntry {
    void *data;                    /* 0x00: loaded asset payload pointer */
    s32 rom_addr;                  /* 0x04: ROM address or allocation key */
    s32 ref_count;                 /* 0x08: active pin count */
    u32 flags;                     /* 0x0C: cache entry status and allocation flags */
    s32 last_used_tick;            /* 0x10: tick stamp updated on cache hit */
    void *async_req;               /* 0x14: pending async DMA request handle */
    s32 slot_18;                   /* 0x18: TODO: verify request parameter word */
    u32 alloc_flags;               /* 0x1C: allocation flags copied when cloning */
    void *slot_20;                 /* 0x20: TODO: verify auxiliary pointer */
    struct RomCacheEntry *next;    /* 0x24: next entry in active cache list */
} RomCacheEntry;

/* Binding slot holding primary and secondary cache entry handles. */
typedef struct RomCacheSlot {
    RomCacheEntry *entry;          /* 0x00: primary cache entry */
    RomCacheEntry *alt_entry;      /* 0x04: secondary cache entry */
    u32 slot_08;                   /* 0x08: TODO: verify slot word at 0x08 */
    u32 size;                      /* 0x0C: cached payload size in bytes */
} RomCacheSlot;

/* Hash bucket entry mapping a 32-bit key to a RomCacheSlot. */
typedef struct RomCacheHashNode {
    u32 key;                       /* 0x00: resource lookup key */
    RomCacheSlot *slot;            /* 0x04: bound cache slot */
    u32 slot_08;                   /* 0x08: TODO: verify bucket word at 0x08 */
    struct RomCacheHashNode *next; /* 0x0C: collision chain link */
} RomCacheHashNode;

#endif /* BOOT_ROM_LOADER_PART03_H */
