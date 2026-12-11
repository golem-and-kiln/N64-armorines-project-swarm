#ifndef CORE_OFFSET_TABLE_PART02_H
#define CORE_OFFSET_TABLE_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

/* Single-word view for 32-bit globals declared as byte arrays in swarm_globals.h. */
typedef struct CoreWordSlot {
    s32 value;
} CoreWordSlot;

/* Single-byte view for converting integer DRAM addresses to void * without casts. */
typedef struct CoreDmaByte {
    u8 byte;
} CoreDmaByte;

/* N64 OS message queue layout (0x18 bytes). */
typedef struct CoreMesgQueue {
    u32 mt_queue_addr;   /* 0x00: threads waiting to receive */
    u32 full_queue_addr; /* 0x04: threads waiting to send */
    s32 valid_count;     /* 0x08: number of queued messages */
    s32 first;           /* 0x0C: index of oldest queued message */
    s32 msg_count;       /* 0x10: maximum queue capacity */
    u32 msgs_addr;       /* 0x14: message buffer address */
} CoreMesgQueue;

STATIC_ASSERT(sizeof(CoreMesgQueue) == 0x18, "CoreMesgQueue size mismatch");
STATIC_ASSERT(offsetof(CoreMesgQueue, valid_count) == 0x08, "CoreMesgQueue valid_count mismatch");

typedef void (*CoreTaskCallback)(void *user_arg, void *task_msg);

/* Asynchronous task message dispatched to the core worker thread. */
typedef struct CoreTaskMsg {
    u32 reserved_00[5];        /* TODO: verify task header fields 0x00..0x10 */
    CoreTaskCallback callback; /* 0x14: worker callback routine */
    void *user_arg;            /* 0x18: context pointer passed to callback */
    u32 reserved_1c;           /* TODO: verify task word at 0x1C */
    void *reply_queue;         /* 0x20: completion message queue */
} CoreTaskMsg;

/* Worker thread and message queue container for background task execution. */
typedef struct CoreTaskScheduler {
    u32 thread_state[0x8C];  /* 0x000..0x22C: OSThread state */
    CoreMesgQueue cmd_queue; /* 0x230..0x244: incoming task queue */
    u32 reserved_248[0x480]; /* 0x248..0x1444: queue ring buffer and stack */
    s32 saved_flag;          /* 0x1448: latched status word per task */
} CoreTaskScheduler;

STATIC_ASSERT(offsetof(CoreTaskScheduler, cmd_queue) == 0x230, "CoreTaskScheduler cmd_queue mismatch");
STATIC_ASSERT(offsetof(CoreTaskScheduler, saved_flag) == 0x1448, "CoreTaskScheduler saved_flag mismatch");

/* Queued ROM-to-RDRAM PI DMA request node (0x20 bytes). */
typedef struct CoreDmaRequest {
    s32 dev_addr;         /* 0x00: cartridge ROM address */
    s32 dram_addr;        /* 0x04: destination RDRAM address */
    u32 size;             /* 0x08: transfer length in bytes */
    u32 reply_queue_addr; /* 0x0C: optional completion queue address */
    u32 reply_msg_val;    /* 0x10: completion message payload */
    s32 in_use;           /* 0x14: 1 when active, 0 when free */
    u32 next_addr;        /* 0x18: intrusive list next link */
    u32 prev_addr;        /* 0x1C: intrusive list prev link */
} CoreDmaRequest;

STATIC_ASSERT(sizeof(CoreDmaRequest) == 0x20, "CoreDmaRequest size mismatch");
STATIC_ASSERT(offsetof(CoreDmaRequest, in_use) == 0x14, "CoreDmaRequest in_use mismatch");
STATIC_ASSERT(offsetof(CoreDmaRequest, next_addr) == 0x18, "CoreDmaRequest next_addr mismatch");
STATIC_ASSERT(offsetof(CoreDmaRequest, prev_addr) == 0x1C, "CoreDmaRequest prev_addr mismatch");

#define CORE_DMA_QUEUE_CAPACITY 0x200
#define CORE_DMA_POOL_COUNT     0x210
#define CORE_DMA_STACK_SIZE     0x400

/* Background PI DMA scheduler owning thread, queues, stack, and 0x210 request nodes. */
typedef struct CoreDmaManager {
    u32 thread_state[0x8C];                      /* 0x0000..0x022C: OSThread state */
    CoreMesgQueue cmd_queue;                     /* 0x0230..0x0244: DMA request queue */
    u32 cmd_msgs[CORE_DMA_QUEUE_CAPACITY];       /* 0x0248..0x0A44: request queue buffer */
    CoreMesgQueue dma_event_queue;               /* 0x0A48..0x0A5C: OS_EVENT_PI queue */
    u32 dma_event_msgs[2];                       /* 0x0A60..0x0A64: PI event message slot */
    u8 stack[CORE_DMA_STACK_SIZE];               /* 0x0A68..0x0E64: worker thread stack */
    CoreDmaRequest requests[CORE_DMA_POOL_COUNT];/* 0x0E68..0x5064: request node pool */
    SwarmListHeader free_list;                   /* 0x5068..0x5078: available requests */
    SwarmListHeader active_list;                 /* 0x507C..0x508C: in-flight requests */
} CoreDmaManager;

STATIC_ASSERT(offsetof(CoreDmaManager, cmd_queue) == 0x0230, "CoreDmaManager cmd_queue mismatch");
STATIC_ASSERT(offsetof(CoreDmaManager, dma_event_queue) == 0x0A48, "CoreDmaManager dma_event_queue mismatch");
STATIC_ASSERT(offsetof(CoreDmaManager, stack) == 0x0A68, "CoreDmaManager stack mismatch");
STATIC_ASSERT(offsetof(CoreDmaManager, requests) == 0x0E68, "CoreDmaManager requests mismatch");
STATIC_ASSERT(offsetof(CoreDmaManager, free_list) == 0x5068, "CoreDmaManager free_list mismatch");
STATIC_ASSERT(offsetof(CoreDmaManager, active_list) == 0x507C, "CoreDmaManager active_list mismatch");

/* Custom heap block header (0x20 bytes, 16-byte aligned payload follows). */
typedef struct CoreHeapBlock {
    u32 prev_free_addr;  /* 0x00: previous block in free list */
    u32 next_free_addr;  /* 0x04: next block in free list */
    u32 prev_block_addr; /* 0x08: previous physical block */
    u32 next_block_addr; /* 0x0C: next physical block */
    u32 alloc_size;      /* 0x10: allocated bytes including 0x20 header */
    u32 free_size;       /* 0x14: trailing free bytes after this block */
    u32 reserved_18;     /* 0x18: TODO: verify header alignment padding */
    u32 reserved_1c;     /* 0x1C: TODO: verify header alignment padding */
} CoreHeapBlock;

STATIC_ASSERT(sizeof(CoreHeapBlock) == 0x20, "CoreHeapBlock size mismatch");

/* Heap allocator descriptor tracking arena bounds, free list, and root block. */
typedef struct CoreHeapHeader {
    u32 start_addr;       /* 0x00: arena start address */
    u32 end_addr;         /* 0x04: arena end address */
    u32 free_head_addr;   /* 0x08: first block with free space */
    u32 free_tail_addr;   /* 0x0C: last block with free space */
    u32 first_block_addr; /* 0x10: lowest-address physical block */
} CoreHeapHeader;

STATIC_ASSERT(sizeof(CoreHeapHeader) == 0x14, "CoreHeapHeader size mismatch");

#endif /* CORE_OFFSET_TABLE_PART02_H */
