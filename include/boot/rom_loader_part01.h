#ifndef BOOT_ROM_LOADER_PART01_H
#define BOOT_ROM_LOADER_PART01_H

#include "common.h"

#define BOOT_CACHE_FLAG_LOCKED      0x0001U
#define BOOT_CACHE_FLAG_ACTIVE      0x0002U
#define BOOT_CACHE_FLAG_RNC         0x0022U
#define BOOT_CACHE_FLAG_PINNED      0x0100U
#define BOOT_CACHE_FLAG_ASYNC_MASK  0x0600U
#define BOOT_CACHE_FLAG_NO_MOVE     0x0701U
#define BOOT_CACHE_FLAG_KEEP_MASK   0x0702U
#define BOOT_CACHE_FLAG_SORTED      0x1000U

#define BOOT_SUBNODE_FLAG_DMA_WAIT  0x0002
#define BOOT_SUBNODE_FLAG_SYNC_TASK 0x0004
#define BOOT_SUBNODE_FLAG_POST_TASK 0x0008
#define BOOT_SUBNODE_FLAG_ASYNC_CB  0x000E

#define BOOT_OS_MESG_BLOCK_FLAG     1

/* Single-byte view for converting integer addresses to void * without plain pointer casts. */
typedef struct BootLoaderByteView {
    u8 byte;
} BootLoaderByteView;

/* Single unsigned 32-bit word slot for scalar globals exposed as byte buffers. */
typedef struct BootLoaderWordSlot {
    u32 value;
} BootLoaderWordSlot;

/* Array of 32-bit addresses pointing to free BootLoaderCacheEntry descriptors. */
typedef struct BootLoaderEntryPtrTable {
    u32 entries[1];
} BootLoaderEntryPtrTable;

/* Heap block header linked in free and physical block chains (0x20 bytes). */
typedef struct BootLoaderHeapBlock {
    u32 prev_free_addr;  /* 0x00: previous free block */
    u32 next_free_addr;  /* 0x04: next free block */
    u32 prev_block_addr; /* 0x08: previous physical block */
    u32 next_block_addr; /* 0x0C: next physical block */
    u32 alloc_size;      /* 0x10: allocated bytes including 0x20 header */
    u32 free_size;       /* 0x14: trailing free bytes */
    u32 reserved_18;     /* 0x18: TODO: verify alignment padding word */
    u32 reserved_1c;     /* 0x1C: TODO: verify alignment padding word */
} BootLoaderHeapBlock;

STATIC_ASSERT(sizeof(BootLoaderHeapBlock) == 0x20, "BootLoaderHeapBlock size mismatch");

/* Heap allocator header anchored at gCoreState_0038. */
typedef struct BootLoaderHeapHeader {
    u32 start_addr;       /* 0x00: arena start address */
    u32 end_addr;         /* 0x04: arena end address */
    u32 free_head_addr;   /* 0x08: first block with free space (gBootState_0032) */
    u32 free_tail_addr;   /* 0x0C: last block with free space */
    u32 first_block_addr; /* 0x10: lowest physical block */
} BootLoaderHeapHeader;

STATIC_ASSERT(sizeof(BootLoaderHeapHeader) == 0x14, "BootLoaderHeapHeader size mismatch");
STATIC_ASSERT(offsetof(BootLoaderHeapHeader, free_head_addr) == 0x08, "BootLoaderHeapHeader free_head_addr mismatch");

/* Open-addressed/chained hash bucket node in gCoreState_0042 (0x10 bytes). */
typedef struct BootLoaderHashNode {
    u32 key;           /* 0x00: 32-bit lookup key */
    u32 sub_node_addr; /* 0x04: bound BootLoaderSubNode address */
    u32 bucket_index;  /* 0x08: bucket index in hash array */
    u32 next_addr;     /* 0x0C: next collision node address */
} BootLoaderHashNode;

STATIC_ASSERT(sizeof(BootLoaderHashNode) == 0x10, "BootLoaderHashNode size mismatch");
STATIC_ASSERT(offsetof(BootLoaderHashNode, sub_node_addr) == 0x04, "BootLoaderHashNode sub_node_addr mismatch");
STATIC_ASSERT(offsetof(BootLoaderHashNode, next_addr) == 0x0C, "BootLoaderHashNode next_addr mismatch");

/* Resident cache descriptor entry (0x28 bytes). */
typedef struct BootLoaderCacheEntry {
    u32 data_ptr;         /* 0x00: cached heap payload address */
    u32 size;             /* 0x04: payload byte size */
    u32 ref_count;        /* 0x08: active pin count */
    u32 flags;            /* 0x0C: allocation, lock, and list status bitflags */
    s32 timestamp;        /* 0x10: last-used tick from gCoreState_0060 */
    u32 sub_node_addr;    /* 0x14: bound BootLoaderSubNode address */
    u32 prev_main_addr;   /* 0x18: intrusive MRU list prev link */
    u32 next_main_addr;   /* 0x1C: intrusive MRU list next link */
    u32 prev_sorted_addr; /* 0x20: intrusive address-sorted list prev link */
    u32 next_sorted_addr; /* 0x24: intrusive address-sorted list next link */
} BootLoaderCacheEntry;

STATIC_ASSERT(sizeof(BootLoaderCacheEntry) == 0x28, "BootLoaderCacheEntry size mismatch");
STATIC_ASSERT(offsetof(BootLoaderCacheEntry, size) == 0x04, "BootLoaderCacheEntry size mismatch");
STATIC_ASSERT(offsetof(BootLoaderCacheEntry, ref_count) == 0x08, "BootLoaderCacheEntry ref_count mismatch");
STATIC_ASSERT(offsetof(BootLoaderCacheEntry, flags) == 0x0C, "BootLoaderCacheEntry flags mismatch");
STATIC_ASSERT(offsetof(BootLoaderCacheEntry, timestamp) == 0x10, "BootLoaderCacheEntry timestamp mismatch");
STATIC_ASSERT(offsetof(BootLoaderCacheEntry, sub_node_addr) == 0x14, "BootLoaderCacheEntry sub_node_addr mismatch");
STATIC_ASSERT(offsetof(BootLoaderCacheEntry, prev_sorted_addr) == 0x20, "BootLoaderCacheEntry prev_sorted_addr mismatch");
STATIC_ASSERT(offsetof(BootLoaderCacheEntry, next_sorted_addr) == 0x24, "BootLoaderCacheEntry next_sorted_addr mismatch");

/* Async/sync load request sub-node (0x2C bytes). */
typedef struct BootLoaderSubNode {
    u32 entry_addr;       /* 0x00: primary BootLoaderCacheEntry address */
    u32 alt_entry_addr;   /* 0x04: secondary BootLoaderCacheEntry address */
    u32 key_id;           /* 0x08: ROM address or hash lookup key */
    u32 size;             /* 0x0C: requested payload byte size */
    s32 flags;            /* 0x10: active/DMA/callback state bitflags */
    u32 callback_fn_addr; /* 0x14: optional post-load callback function address */
    u32 callback_arg;     /* 0x18: optional callback user argument */
    u32 alloc_flags;      /* 0x1C: original allocation flags */
    u32 reserved_20;      /* 0x20: TODO: verify unused slot at 0x20 */
    u32 prev_addr;        /* 0x24: intrusive list prev link */
    u32 next_addr;        /* 0x28: intrusive list next link */
} BootLoaderSubNode;

STATIC_ASSERT(sizeof(BootLoaderSubNode) == 0x2C, "BootLoaderSubNode size mismatch");
STATIC_ASSERT(offsetof(BootLoaderSubNode, alt_entry_addr) == 0x04, "BootLoaderSubNode alt_entry_addr mismatch");
STATIC_ASSERT(offsetof(BootLoaderSubNode, key_id) == 0x08, "BootLoaderSubNode key_id mismatch");
STATIC_ASSERT(offsetof(BootLoaderSubNode, size) == 0x0C, "BootLoaderSubNode size mismatch");
STATIC_ASSERT(offsetof(BootLoaderSubNode, flags) == 0x10, "BootLoaderSubNode flags mismatch");
STATIC_ASSERT(offsetof(BootLoaderSubNode, callback_fn_addr) == 0x14, "BootLoaderSubNode callback_fn_addr mismatch");
STATIC_ASSERT(offsetof(BootLoaderSubNode, callback_arg) == 0x18, "BootLoaderSubNode callback_arg mismatch");
STATIC_ASSERT(offsetof(BootLoaderSubNode, alloc_flags) == 0x1C, "BootLoaderSubNode alloc_flags mismatch");
STATIC_ASSERT(offsetof(BootLoaderSubNode, prev_addr) == 0x24, "BootLoaderSubNode prev_addr mismatch");
STATIC_ASSERT(offsetof(BootLoaderSubNode, next_addr) == 0x28, "BootLoaderSubNode next_addr mismatch");

#endif /* BOOT_ROM_LOADER_PART01_H */
