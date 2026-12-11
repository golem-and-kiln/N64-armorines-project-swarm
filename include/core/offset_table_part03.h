#ifndef CORE_OFFSET_TABLE_PART03_H
#define CORE_OFFSET_TABLE_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

/* Single-byte view for converting integer addresses to void * without plain pointer casts. */
typedef struct CoreCacheByteView {
    u8 byte;
} CoreCacheByteView;

/* Unsigned 32-bit word view for scalar globals declared as byte arrays in swarm_globals.h. */
typedef struct CoreCacheWordSlot {
    u32 value;
} CoreCacheWordSlot;

/* Signed 32-bit word view for signed scalar globals declared as byte arrays. */
typedef struct CoreCacheSignedWordSlot {
    s32 value;
} CoreCacheSignedWordSlot;

/* Two-slot flag/status pair indexed by active async buffer slot (0 or 1). */
typedef struct CoreCacheSlotPair {
    u32 slots[2];
} CoreCacheSlotPair;

/* Hash table metadata block anchored at kCoreTable_0005. */
typedef struct CoreHashTableMeta {
    u32 bucket_count;  /* 0x00: total bucket count (2 * table_cap) */
    s32 overflow_flag; /* 0x04: diagnostic flag cleared by CoreTable_Get_0036 */
} CoreHashTableMeta;

STATIC_ASSERT(sizeof(CoreHashTableMeta) == 0x08, "CoreHashTableMeta size mismatch");

/* Custom heap block header (0x20 bytes, 16-byte aligned payload follows). */
typedef struct CoreCacheHeapBlock {
    u32 prev_free_addr;  /* 0x00: previous block in free list */
    u32 next_free_addr;  /* 0x04: next block in free list */
    u32 prev_block_addr; /* 0x08: previous physical block */
    u32 next_block_addr; /* 0x0C: next physical block */
    u32 alloc_size;      /* 0x10: allocated bytes including 0x20 header */
    u32 free_size;       /* 0x14: trailing free bytes after this block */
    u32 reserved_18;     /* 0x18: TODO: verify header alignment padding */
    u32 reserved_1c;     /* 0x1C: TODO: verify header alignment padding */
} CoreCacheHeapBlock;

STATIC_ASSERT(sizeof(CoreCacheHeapBlock) == 0x20, "CoreCacheHeapBlock size mismatch");

/* Heap allocator descriptor tracking arena bounds, free list, and root block. */
typedef struct CoreCacheHeapHeader {
    u32 start_addr;       /* 0x00: arena start address */
    u32 end_addr;         /* 0x04: arena end address */
    u32 free_head_addr;   /* 0x08: first block with free space */
    u32 free_tail_addr;   /* 0x0C: last block with free space */
    u32 first_block_addr; /* 0x10: lowest-address physical block */
} CoreCacheHeapHeader;

STATIC_ASSERT(sizeof(CoreCacheHeapHeader) == 0x14, "CoreCacheHeapHeader size mismatch");

/* Open-addressed/chained hash bucket node (0x10 bytes). */
typedef struct CoreHashNode {
    u32 key;        /* 0x00: 32-bit lookup key */
    u32 value_addr; /* 0x04: bound sub-node / slot address (0 if empty) */
    u32 index;      /* 0x08: bucket index in table array */
    u32 next_addr;  /* 0x0C: next collision node address */
} CoreHashNode;

STATIC_ASSERT(sizeof(CoreHashNode) == 0x10, "CoreHashNode size mismatch");
STATIC_ASSERT(offsetof(CoreHashNode, value_addr) == 0x04, "CoreHashNode value_addr mismatch");
STATIC_ASSERT(offsetof(CoreHashNode, index) == 0x08, "CoreHashNode index mismatch");
STATIC_ASSERT(offsetof(CoreHashNode, next_addr) == 0x0C, "CoreHashNode next_addr mismatch");

/* Pool pointers anchored at gCoreState_0044. */
typedef struct CoreCachePoolState {
    u32 entries_addr;   /* 0x00: base address of CoreCacheEntry pool */
    u32 reserved_04;    /* 0x04: TODO: mirrors gCoreState_0045 in contiguous BSS */
    u32 reserved_08;    /* 0x08: TODO: mirrors gCoreState_0046 in contiguous BSS */
    u32 sub_nodes_addr; /* 0x0C: base address of CoreCacheSubNode pool */
} CoreCachePoolState;

STATIC_ASSERT(offsetof(CoreCachePoolState, sub_nodes_addr) == 0x0C, "CoreCachePoolState sub_nodes_addr mismatch");

/* Resident cache descriptor entry (0x28 bytes). */
typedef struct CoreCacheEntry {
    u32 data_ptr;         /* 0x00: cached heap block payload address */
    u32 resource_id;      /* 0x04: associated resource identifier */
    u32 ref_count;        /* 0x08: active reference/pin count */
    u32 flags;            /* 0x0C: allocation, lock, and slot bitflags */
    s32 timestamp;        /* 0x10: last-used tick from gCoreState_0060 */
    u32 sub_node_addr;    /* 0x14: optional CoreCacheSubNode address */
    u32 prev_main_addr;   /* 0x18: intrusive MRU list prev link */
    u32 next_main_addr;   /* 0x1C: intrusive MRU list next link */
    u32 prev_sorted_addr; /* 0x20: intrusive address-sorted list prev link */
    u32 next_sorted_addr; /* 0x24: intrusive address-sorted list next link */
} CoreCacheEntry;

STATIC_ASSERT(sizeof(CoreCacheEntry) == 0x28, "CoreCacheEntry size mismatch");
STATIC_ASSERT(offsetof(CoreCacheEntry, flags) == 0x0C, "CoreCacheEntry flags mismatch");
STATIC_ASSERT(offsetof(CoreCacheEntry, timestamp) == 0x10, "CoreCacheEntry timestamp mismatch");
STATIC_ASSERT(offsetof(CoreCacheEntry, prev_main_addr) == 0x18, "CoreCacheEntry prev_main_addr mismatch");

/* Sub-node pool entry (0x2C bytes) for async cache requests. */
typedef struct CoreCacheSubNode {
    u32 reserved_00[4]; /* 0x00..0x0F: TODO: verify request descriptor fields */
    s32 in_use;         /* 0x10: active flag cleared to 0 on pool init */
    u32 reserved_14[4]; /* 0x14..0x23: TODO: verify payload fields */
    u32 prev_addr;      /* 0x24: intrusive list prev link */
    u32 next_addr;      /* 0x28: intrusive list next link */
} CoreCacheSubNode;

STATIC_ASSERT(sizeof(CoreCacheSubNode) == 0x2C, "CoreCacheSubNode size mismatch");
STATIC_ASSERT(offsetof(CoreCacheSubNode, in_use) == 0x10, "CoreCacheSubNode in_use mismatch");
STATIC_ASSERT(offsetof(CoreCacheSubNode, prev_addr) == 0x24, "CoreCacheSubNode prev_addr mismatch");
STATIC_ASSERT(offsetof(CoreCacheSubNode, next_addr) == 0x28, "CoreCacheSubNode next_addr mismatch");

/* Array of 32-bit addresses pointing to free CoreCacheEntry nodes. */
typedef struct CoreCachePtrTable {
    u32 entries[1];
} CoreCachePtrTable;

/* N64 OS message queue layout (0x18 bytes). */
typedef struct CoreCacheMesgQueue {
    u32 mt_queue_addr;   /* 0x00: threads waiting to receive */
    u32 full_queue_addr; /* 0x04: threads waiting to send */
    s32 valid_count;     /* 0x08: number of queued messages */
    s32 first;           /* 0x0C: index of oldest queued message */
    s32 msg_count;       /* 0x10: maximum queue capacity */
    u32 msgs_addr;       /* 0x14: message buffer address */
} CoreCacheMesgQueue;

STATIC_ASSERT(sizeof(CoreCacheMesgQueue) == 0x18, "CoreCacheMesgQueue size mismatch");

/* Cache worker command queue and 64-entry message buffer anchored at gCoreState_0053. */
typedef struct CoreCacheQueueBlock {
    CoreCacheMesgQueue queue; /* 0x000..0x017: command queue */
    u32 msgs[0x40];           /* 0x018..0x117: message ring buffer */
} CoreCacheQueueBlock;

STATIC_ASSERT(offsetof(CoreCacheQueueBlock, msgs) == 0x18, "CoreCacheQueueBlock msgs mismatch");

/* Active async slot index followed by cache worker OSThread storage anchored at gCoreState_0052. */
typedef struct CoreCacheThreadBlock {
    s32 active_slot;        /* 0x000: current async slot (-1 initially) */
    u32 reserved_04;        /* 0x004: TODO: verify alignment padding */
    u32 thread_state[0x8C]; /* 0x008..0x237: OSThread control block */
} CoreCacheThreadBlock;

STATIC_ASSERT(offsetof(CoreCacheThreadBlock, thread_state) == 0x08, "CoreCacheThreadBlock thread_state mismatch");

#define CORE_CACHE_THREAD_STACK_SIZE 0x800

/* Cache worker thread stack storage anchored at gCoreState_0054. */
typedef struct CoreCacheThreadStack {
    u8 bytes[CORE_CACHE_THREAD_STACK_SIZE]; /* 0x000..0x7FF: stack buffer */
    u32 stack_top;                          /* 0x800: initial stack pointer */
} CoreCacheThreadStack;

STATIC_ASSERT(offsetof(CoreCacheThreadStack, stack_top) == 0x800, "CoreCacheThreadStack stack_top mismatch");

#endif /* CORE_OFFSET_TABLE_PART03_H */
