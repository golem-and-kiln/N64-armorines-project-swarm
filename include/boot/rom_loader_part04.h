#ifndef BOOT_ROM_LOADER_PART04_H
#define BOOT_ROM_LOADER_PART04_H

#include "common.h"

/* Single 32-bit word slot for scalar globals exposed as byte buffers. */
typedef struct BootWordSlot {
    u32 value;
} BootWordSlot;

/* Single signed 32-bit word slot for signed scalar globals exposed as byte buffers. */
typedef struct BootSignedWordSlot {
    s32 value;
} BootSignedWordSlot;

/* Two-slot status/flag array indexed by active async buffer slot (0 or 1). */
typedef struct BootSlotPair {
    u32 slots[2];
} BootSlotPair;

/* Array of 32-bit addresses pointing to BootCacheEntry nodes on the free stack. */
typedef struct BootCachePtrTable {
    u32 entries[1];
} BootCachePtrTable;

/* Sub-node tracked on the active/free sub-resource lists (0x14+ bytes). */
typedef struct BootSubNode {
    u32 reserved_00; /* TODO: verify intrusive list prev link at 0x00 */
    u32 reserved_04; /* TODO: verify intrusive list next link at 0x04 */
    u32 key_id;      /* 0x08: hash/table key passed to CoreTable_Get_0034 */
    u32 reserved_0c; /* TODO: verify field at 0x0C */
    s32 in_use;      /* 0x10: 1 while queued on active list, 0 when free */
} BootSubNode;

STATIC_ASSERT(offsetof(BootSubNode, key_id) == 0x08, "BootSubNode key_id mismatch");
STATIC_ASSERT(offsetof(BootSubNode, in_use) == 0x10, "BootSubNode in_use mismatch");

/* Resident cache descriptor entry (0x28 bytes per entry in gCoreState_0044 pool). */
typedef struct BootCacheEntry {
    u32 data_ptr;         /* 0x00: cached heap block address */
    u32 resource_id;      /* 0x04: associated resource identifier */
    u32 ref_count;        /* 0x08: active reference/pin count */
    u32 flags;            /* 0x0C: allocation, lock, and slot bitflags */
    s32 timestamp;        /* 0x10: last-used tick from gCoreState_0060 */
    u32 sub_node_addr;    /* 0x14: optional BootSubNode address */
    u32 prev_main_addr;   /* 0x18: intrusive MRU list prev link */
    u32 next_main_addr;   /* 0x1C: intrusive MRU list next link */
    u32 prev_sorted_addr; /* 0x20: intrusive address-sorted list prev link */
    u32 next_sorted_addr; /* 0x24: intrusive address-sorted list next link */
} BootCacheEntry;

STATIC_ASSERT(sizeof(BootCacheEntry) == 0x28, "BootCacheEntry size mismatch");
STATIC_ASSERT(offsetof(BootCacheEntry, ref_count) == 0x08, "BootCacheEntry ref_count mismatch");
STATIC_ASSERT(offsetof(BootCacheEntry, flags) == 0x0C, "BootCacheEntry flags mismatch");
STATIC_ASSERT(offsetof(BootCacheEntry, timestamp) == 0x10, "BootCacheEntry timestamp mismatch");
STATIC_ASSERT(offsetof(BootCacheEntry, sub_node_addr) == 0x14, "BootCacheEntry sub_node_addr mismatch");
STATIC_ASSERT(offsetof(BootCacheEntry, prev_main_addr) == 0x18, "BootCacheEntry prev_main_addr mismatch");
STATIC_ASSERT(offsetof(BootCacheEntry, prev_sorted_addr) == 0x20, "BootCacheEntry prev_sorted_addr mismatch");
STATIC_ASSERT(offsetof(BootCacheEntry, next_sorted_addr) == 0x24, "BootCacheEntry next_sorted_addr mismatch");

/* Output slot storing a fallback candidate entry address during cache eviction scans. */
typedef struct BootFallbackSlot {
    u32 entry_addr;
} BootFallbackSlot;

/* Fixed 64-byte (0x40) block unit managed by BootRingAllocator. */
typedef struct BootAllocBlock {
    u8 bytes[0x40];
} BootAllocBlock;

STATIC_ASSERT(sizeof(BootAllocBlock) == 0x40, "BootAllocBlock size mismatch");

/* Per-frame linear block ring allocator (0x10 bytes). */
typedef struct BootRingAllocator {
    u32 base_addr;   /* 0x00: base address of BootAllocBlock ring buffer */
    s32 capacity;    /* 0x04: number of 0x40-byte blocks per frame slot */
    s32 remaining;   /* 0x08: remaining free blocks in current frame slot */
    u32 cursor_addr; /* 0x0C: current allocation cursor address */
} BootRingAllocator;

STATIC_ASSERT(sizeof(BootRingAllocator) == 0x10, "BootRingAllocator size mismatch");
STATIC_ASSERT(offsetof(BootRingAllocator, capacity) == 0x04, "BootRingAllocator capacity mismatch");
STATIC_ASSERT(offsetof(BootRingAllocator, remaining) == 0x08, "BootRingAllocator remaining mismatch");
STATIC_ASSERT(offsetof(BootRingAllocator, cursor_addr) == 0x0C, "BootRingAllocator cursor_addr mismatch");

#endif /* BOOT_ROM_LOADER_PART04_H */
