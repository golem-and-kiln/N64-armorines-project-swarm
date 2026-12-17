#ifndef BOOT_ROM_CACHE_PIN_MEMMAP_H
#define BOOT_ROM_CACHE_PIN_MEMMAP_H

#include "common.h"

#define BOOT_CACHE_FLAG_ACTIVE         0x0002U
#define BOOT_CACHE_FLAG_PINNED         0x0100U
#define BOOT_CACHE_FLAG_SLOT0          0x0200U
#define BOOT_CACHE_FLAG_SLOT1          0x0400U
#define BOOT_CACHE_FLAG_ASYNC_MASK     0x0600U
#define BOOT_CACHE_FLAG_KEEP_MASK      0x0702U
#define BOOT_CACHE_FLAG_INIT_PAIR      0x0003U

#define BOOT_CACHE_RECENT_AGE_LIMIT    5U
#define BOOT_KSEG0_BASE                0x80000000U
#define BOOT_HEAP_HEADER_SIZE          0x20U

/* Byte view for converting integer addresses to void * without plain pointer casts. */
typedef struct BootByteView {
    u8 byte;
} BootByteView;

/* Unsigned 32-bit word slot for scalar globals declared as byte buffers. */
typedef struct BootWordSlot {
    u32 value;
} BootWordSlot;

/* Signed 32-bit word slot for signed scalar globals declared as byte buffers. */
typedef struct BootSignedWordSlot {
    s32 value;
} BootSignedWordSlot;

/* Two-slot status/flag array indexed by active async buffer slot (0 or 1). */
typedef struct BootSlotPair {
    u32 slots[2];
} BootSlotPair;

/* Paired 64-bit RDP display-list command words. */
typedef struct BootRdpCommand {
    u32 w0;
    u32 w1;
} BootRdpCommand;

STATIC_ASSERT(sizeof(BootRdpCommand) == 0x08, "BootRdpCommand size mismatch");

/* Heap block header linked in physical address order (0x20 bytes). */
typedef struct BootHeapBlock {
    u32 prev_free_addr;  /* 0x00: previous block in free list */
    u32 next_free_addr;  /* 0x04: next block in free list */
    u32 prev_block_addr; /* 0x08: previous physical block */
    u32 next_block_addr; /* 0x0C: next physical block */
    u32 alloc_size;      /* 0x10: allocated bytes including header */
    u32 free_size;       /* 0x14: trailing free bytes after this block */
    u32 reserved_18;     /* 0x18: alignment padding word */
    u32 reserved_1c;     /* 0x1C: alignment padding word */
} BootHeapBlock;

STATIC_ASSERT(sizeof(BootHeapBlock) == 0x20, "BootHeapBlock size mismatch");
STATIC_ASSERT(offsetof(BootHeapBlock, next_block_addr) == 0x0C, "BootHeapBlock next_block_addr mismatch");
STATIC_ASSERT(offsetof(BootHeapBlock, alloc_size) == 0x10, "BootHeapBlock alloc_size mismatch");
STATIC_ASSERT(offsetof(BootHeapBlock, free_size) == 0x14, "BootHeapBlock free_size mismatch");

/* Resident cache descriptor entry (0x28 bytes). */
typedef struct BootCacheEntry {
    u32 data_ptr;         /* 0x00: cached heap block payload address */
    u32 size_or_id;       /* 0x04: payload size or resource identifier */
    u32 ref_count;        /* 0x08: active reference/pin count */
    u32 flags;            /* 0x0C: allocation, pin, and async slot flags */
    s32 timestamp;        /* 0x10: last-used tick from gCoreState_0060 */
    u32 sub_node_addr;    /* 0x14: optional sub-resource node address */
    u32 prev_main_addr;   /* 0x18: intrusive MRU list prev link */
    u32 next_main_addr;   /* 0x1C: intrusive MRU list next link */
    u32 prev_sorted_addr; /* 0x20: intrusive address-sorted list prev link */
    u32 next_sorted_addr; /* 0x24: intrusive address-sorted list next link */
} BootCacheEntry;

STATIC_ASSERT(sizeof(BootCacheEntry) == 0x28, "BootCacheEntry size mismatch");
STATIC_ASSERT(offsetof(BootCacheEntry, size_or_id) == 0x04, "BootCacheEntry size_or_id mismatch");
STATIC_ASSERT(offsetof(BootCacheEntry, ref_count) == 0x08, "BootCacheEntry ref_count mismatch");
STATIC_ASSERT(offsetof(BootCacheEntry, flags) == 0x0C, "BootCacheEntry flags mismatch");
STATIC_ASSERT(offsetof(BootCacheEntry, timestamp) == 0x10, "BootCacheEntry timestamp mismatch");
STATIC_ASSERT(offsetof(BootCacheEntry, next_sorted_addr) == 0x24, "BootCacheEntry next_sorted_addr mismatch");

#endif /* BOOT_ROM_CACHE_PIN_MEMMAP_H */
