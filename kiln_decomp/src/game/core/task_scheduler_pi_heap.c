/* Background task scheduler, PI DMA request manager, and custom heap allocator routines. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/task_scheduler_pi_heap.h"

#define OS_MESG_NOBLOCK_FLAG  0
#define OS_MESG_BLOCK_FLAG    1
#define OS_EVENT_PI_ID        8U
#define DMA_EVENT_TOKEN       0x7D1U
#define DMA_MAX_CHUNK_SIZE    0x2000U
#define HEAP_BLOCK_ALIGN_MASK 0xFU
#define N64_KSEG0_BASE        0x80000000U
#define N64_BASE_MEM_SIZE     0x00400000U
#define N64_EXP_RESERVE_SIZE  0x00080000U

static s32 CoreReadWordGlobal(void *global_buf) {
    CoreWordSlot *slot = global_buf;
    return slot->value;
}

static void CoreWriteWordGlobal(void *global_buf, s32 value) {
    CoreWordSlot *slot = global_buf;
    slot->value = value;
}

static CoreHeapBlock *HeapBlockFromAddr(u32 addr) {
    return (CoreHeapBlock *)(uintptr_t)addr;
}

static void Heap_UnlinkFreeBlock(CoreHeapHeader *heap, CoreHeapBlock *block) {
    u32 block_addr = (u32)(uintptr_t)block;

    if (block->prev_free_addr != 0U) {
        HeapBlockFromAddr(block->prev_free_addr)->next_free_addr = block->next_free_addr;
    }
    if (block->next_free_addr != 0U) {
        HeapBlockFromAddr(block->next_free_addr)->prev_free_addr = block->prev_free_addr;
    }
    if (heap->free_head_addr == block_addr) {
        heap->free_head_addr = block->next_free_addr;
    }
    if (heap->free_tail_addr == block_addr) {
        heap->free_tail_addr = (block->next_free_addr != 0U) ? block->next_free_addr : block->prev_free_addr;
    }
    block->prev_free_addr = 0U;
    block->next_free_addr = 0U;
}

static void Heap_InsertFreeAfter(CoreHeapHeader *heap, CoreHeapBlock *anchor, CoreHeapBlock *new_block) {
    u32 anchor_addr = (u32)(uintptr_t)anchor;
    u32 new_addr = (u32)(uintptr_t)new_block;

    new_block->prev_free_addr = anchor_addr;
    new_block->next_free_addr = anchor->next_free_addr;
    if (anchor->next_free_addr != 0U) {
        HeapBlockFromAddr(anchor->next_free_addr)->prev_free_addr = new_addr;
    }
    anchor->next_free_addr = new_addr;
    if (heap->free_tail_addr == anchor_addr) {
        heap->free_tail_addr = new_addr;
    }
}

static void Heap_InsertPhysicalAfter(CoreHeapBlock *anchor, CoreHeapBlock *new_block) {
    u32 anchor_addr = (u32)(uintptr_t)anchor;
    u32 new_addr = (u32)(uintptr_t)new_block;

    new_block->prev_block_addr = anchor_addr;
    new_block->next_block_addr = anchor->next_block_addr;
    if (anchor->next_block_addr != 0U) {
        HeapBlockFromAddr(anchor->next_block_addr)->prev_block_addr = new_addr;
    }
    anchor->next_block_addr = new_addr;
}

s32 CoreTable_Update_0014(void *scheduler_ptr, void *task_ptr) {
    CoreTaskScheduler *scheduler = scheduler_ptr;
    CoreTaskMsg *task = task_ptr;
    CoreMesgQueue reply_queue;
    void *reply_msg_buf;
    void *done_msg;

    __osSdkHelper_070(&reply_queue, &reply_msg_buf, 1);
    task->reply_queue = &reply_queue;
    CoreWriteWordGlobal(kCoreTable_0019, 2);
    __osSdkHelper_077((s32)(uintptr_t)scheduler, CoreReadWordGlobal(kCoreTable_0024));
    osCreateMesgQueue(&scheduler->cmd_queue, task, OS_MESG_BLOCK_FLAG);
    osRecvMesg(&reply_queue, &done_msg, OS_MESG_BLOCK_FLAG);
    return 1;
}

s32 CoreTable_Update_0015(s32 scheduler_addr, void *task_ptr, s32 reply_queue_addr) {
    CoreTaskScheduler *scheduler = (CoreTaskScheduler *)(uintptr_t)(u32)scheduler_addr;
    CoreTaskMsg *task = task_ptr;
    s32 status;

    task->reply_queue = (CoreMesgQueue *)(uintptr_t)(u32)reply_queue_addr;
    status = osSendMesg(&scheduler->cmd_queue, task, OS_MESG_NOBLOCK_FLAG);
    return (~(u32)status != 0U) ? 1 : 0;
}

void CoreTable_Update_0016(void *scheduler_ptr) {
    CoreTaskScheduler *scheduler = scheduler_ptr;

    while (scheduler->cmd_queue.valid_count != 0) {
        __osSdkHelper_077((s32)(uintptr_t)scheduler, CoreReadWordGlobal(kCoreTable_0024));
    }
    __osSdkHelper_077((s32)(uintptr_t)scheduler, CoreReadWordGlobal(kCoreTable_0022));
}

void CoreTable_Update_0017(void *scheduler_ptr) {
    CoreTaskScheduler *scheduler = scheduler_ptr;
    void *task_raw = NULL;

    for (;;) {
        CoreTaskMsg *task;

        osRecvMesg(&scheduler->cmd_queue, &task_raw, OS_MESG_BLOCK_FLAG);
        task = task_raw;
        scheduler->saved_flag = CoreReadWordGlobal(kCoreTable_0017);
        task->callback(task->user_arg, task);
        osSendMesg(task->reply_queue, task, OS_MESG_BLOCK_FLAG);
    }
}

void CoreTable_Update_0018(void *manager_ptr, s32 thread_id) {
    CoreDmaManager *manager = manager_ptr;
    CoreDmaByte *event_token = (CoreDmaByte *)(uintptr_t)DMA_EVENT_TOKEN;
    s32 i;

    __osSdkHelper_070(&manager->cmd_queue, manager->cmd_msgs, CORE_DMA_QUEUE_CAPACITY);
    __osSdkHelper_070(&manager->dma_event_queue, manager->dma_event_msgs, 1);
    osSetEventMesg(OS_EVENT_PI_ID, &manager->dma_event_queue, event_token);
    ListHead_Init(&manager->free_list, (u32)offsetof(CoreDmaRequest, next_addr), (u32)offsetof(CoreDmaRequest, prev_addr));
    ListHead_Init(&manager->active_list, (u32)offsetof(CoreDmaRequest, next_addr), (u32)offsetof(CoreDmaRequest, prev_addr));

    for (i = 0; i < CORE_DMA_POOL_COUNT; i++) {
        manager->requests[i].in_use = 0;
        CoreList_Get_0002(&manager->free_list, (s32)(uintptr_t)&manager->requests[i]);
    }

    AnimPose_Get_0096(manager->stack, (s8)(thread_id & 0xFF), CORE_DMA_STACK_SIZE);
    __osSdkHelper_071(
        manager,
        thread_id,
        CoreTable_Update_0021,
        (s32)(uintptr_t)manager,
        manager->requests,
        CoreReadWordGlobal(kCoreTable_0026)
    );
    osStartThread(manager);
}

void CoreTable_Update_0019(void *manager_ptr, s32 dev_addr, u32 size, s32 dram_addr) {
    CoreDmaManager *manager = manager_ptr;
    CoreMesgQueue reply_queue;
    void *reply_msg_buf;
    void *done_msg;
    u32 remaining = size;

    __osSdkHelper_070(&reply_queue, &reply_msg_buf, 1);

    do {
        CoreDmaRequest *req = (CoreDmaRequest *)(uintptr_t)(u32)CoreTable_Update_0022((s32)(uintptr_t)manager);
        u32 chunk = DMA_MAX_CHUNK_SIZE;
        u32 offset;

        if (req == NULL) {
            break;
        }

        offset = size - remaining;
        req->dram_addr = dram_addr + (s32)offset;
        req->dev_addr = dev_addr + (s32)offset;
        if (remaining <= DMA_MAX_CHUNK_SIZE) {
            chunk = remaining;
        }
        req->size = chunk;
        req->reply_queue_addr = (u32)(uintptr_t)&reply_queue;
        osCreateMesgQueue(&manager->cmd_queue, req, OS_MESG_BLOCK_FLAG);
        osRecvMesg(&reply_queue, &done_msg, OS_MESG_BLOCK_FLAG);
        remaining -= chunk;
    } while (remaining != 0U);
}

void CoreTable_Update_0020(
    void *manager_ptr,
    s32 dev_addr,
    u32 size,
    s32 dram_addr,
    s32 reply_queue_addr,
    s32 reply_msg_val,
    s32 jam_single
) {
    CoreDmaManager *manager = manager_ptr;

    if (jam_single != 0) {
        CoreDmaRequest *req = (CoreDmaRequest *)(uintptr_t)(u32)CoreTable_Update_0022((s32)(uintptr_t)manager);

        if (req != NULL) {
            req->dev_addr = dev_addr;
            req->dram_addr = dram_addr;
            req->size = size;
            req->reply_queue_addr = (u32)reply_queue_addr;
            req->reply_msg_val = (u32)reply_msg_val;
            osCreateMesgQueue(&manager->cmd_queue, req, OS_MESG_BLOCK_FLAG);
        }
    } else {
        u32 remaining = size;

        do {
            CoreDmaRequest *req = (CoreDmaRequest *)(uintptr_t)(u32)CoreTable_Update_0022((s32)(uintptr_t)manager);
            u32 chunk = DMA_MAX_CHUNK_SIZE;
            u32 offset;

            if (req == NULL) {
                break;
            }

            offset = size - remaining;
            req->dram_addr = dram_addr + (s32)offset;
            req->dev_addr = dev_addr + (s32)offset;
            if (remaining <= DMA_MAX_CHUNK_SIZE) {
                chunk = remaining;
            }
            remaining -= chunk;
            req->size = chunk;
            if (remaining != 0U) {
                req->reply_queue_addr = 0U;
                req->reply_msg_val = 0U;
            } else {
                req->reply_queue_addr = (u32)reply_queue_addr;
                req->reply_msg_val = (u32)reply_msg_val;
            }
            osSendMesg(&manager->cmd_queue, req, OS_MESG_BLOCK_FLAG);
        } while (remaining != 0U);
    }
}

void CoreTable_Update_0021(void *manager_ptr) {
    CoreDmaManager *manager = manager_ptr;
    void *req_raw = NULL;
    void *event_msg = NULL;

    for (;;) {
        CoreDmaRequest *req;
        CoreDmaByte *dram_buf;

        osRecvMesg(&manager->cmd_queue, &req_raw, OS_MESG_BLOCK_FLAG);
        req = req_raw;
        dram_buf = (CoreDmaByte *)(uintptr_t)(u32)req->dram_addr;
        osWritebackDCache(dram_buf, (s32)req->size);
        osEPiRawStartDma(0, (u32)req->dev_addr, dram_buf, req->size);
        osRecvMesg(&manager->dma_event_queue, &event_msg, OS_MESG_BLOCK_FLAG);
        osInvalICache(dram_buf, (s32)req->size);
        if (req->reply_queue_addr != 0U) {
            CoreMesgQueue *reply_queue = (CoreMesgQueue *)(uintptr_t)req->reply_queue_addr;
            CoreDmaByte *reply_msg = (CoreDmaByte *)(uintptr_t)req->reply_msg_val;

            osSendMesg(reply_queue, reply_msg, OS_MESG_BLOCK_FLAG);
        }
        CoreTable_Update_0023((s32)(uintptr_t)manager, req);
    }
}

s32 CoreTable_Update_0022(s32 manager_addr) {
    CoreDmaManager *manager = (CoreDmaManager *)(uintptr_t)(u32)manager_addr;
    u32 int_mask = __osDisableInt();
    CoreDmaRequest *req = (CoreDmaRequest *)(uintptr_t)manager->free_list.head;

    if (req != NULL) {
        ListHead_Remove(&manager->free_list, req);
        req->in_use = 1;
        CoreList_Get_0001(&manager->active_list, (s32)(uintptr_t)req);
    }
    __osRestoreInt(int_mask);
    return (s32)(uintptr_t)req;
}

void CoreTable_Update_0023(s32 manager_addr, void *req_ptr) {
    CoreDmaManager *manager = (CoreDmaManager *)(uintptr_t)(u32)manager_addr;
    CoreDmaRequest *req = req_ptr;
    u32 int_mask = __osDisableInt();

    ListHead_Remove(&manager->active_list, req);
    req->in_use = 0;
    CoreList_Get_0001(&manager->free_list, (s32)(uintptr_t)req);
    __osRestoreInt(int_mask);
}

void CoreTable_Update_0024(void) {
    u32 mem_end = N64_KSEG0_BASE + N64_BASE_MEM_SIZE;
    u32 mem_size = (u32)AnimPose_Get_0094();
    void *heap_mem_raw = &gCoreState_0156;
    uintptr_t heap_start = (uintptr_t)heap_mem_raw;
    s32 heap_size;

    if (mem_size != N64_BASE_MEM_SIZE) {
        mem_end = (N64_KSEG0_BASE | (u32)AnimPose_Get_0094()) - N64_EXP_RESERVE_SIZE;
    }

    heap_size = (s32)((u32)mem_end - (u32)heap_start);
    AnimPose_Get_0096(&gCoreState_0156, 0, heap_size);
    CoreTable_Get_0027(gCoreState_0038, &gCoreState_0156, heap_size);
    CoreTable_Update_0013((s32)(uintptr_t)&gCoreState_0040, 3);
    CoreTable_Update_0018(&gCoreState_0039, 4);
    SysInit_Update_0023();
    CoreTable_Update_0037(5);
}

u32 CoreTable_Get_0025(void *heap_ptr, void *req_ptr, s32 size) {
    CoreHeapHeader *heap = heap_ptr;
    u32 aligned_size = ((u32)size + (u32)sizeof(CoreHeapBlock) + HEAP_BLOCK_ALIGN_MASK) & ~HEAP_BLOCK_ALIGN_MASK;
    CoreHeapBlock *block = HeapBlockFromAddr(heap->free_head_addr);
    CoreHeapBlock *target_payload = req_ptr;
    CoreHeapBlock *new_block;
    void *block_raw;
    u8 *block_bytes;
    u8 *free_start;
    u8 *free_end;
    void *new_raw;
    u8 *new_bytes;
    u8 *alloc_end;

    if (block == NULL) {
        return 0U;
    }

    while (block->next_free_addr != 0U && block->next_free_addr < (u32)(uintptr_t)req_ptr) {
        block = HeapBlockFromAddr(block->next_free_addr);
    }

    block_raw = block;
    block_bytes = block_raw;
    free_start = block_bytes + block->alloc_size;
    free_end = free_start + block->free_size;

    new_block = target_payload - 1;
    new_raw = new_block;
    new_bytes = new_raw;
    alloc_end = new_bytes + aligned_size;

    if ((uintptr_t)new_bytes < (uintptr_t)free_start || (uintptr_t)free_end < (uintptr_t)alloc_end) {
        return 0U;
    }

    new_block->alloc_size = aligned_size;
    new_block->free_size = (u32)((uintptr_t)free_end - (uintptr_t)alloc_end);
    if (new_block->free_size != 0U) {
        Heap_InsertFreeAfter(heap, block, new_block);
    } else {
        new_block->prev_free_addr = 0U;
        new_block->next_free_addr = 0U;
    }

    block->free_size = (u32)((uintptr_t)new_bytes - (uintptr_t)free_start);
    if (block->free_size == 0U) {
        Heap_UnlinkFreeBlock(heap, block);
    }

    Heap_InsertPhysicalAfter(block, new_block);
    return (u32)(uintptr_t)req_ptr;
}

void CoreTable_Get_0026(void *heap_ptr) {
    CoreHeapHeader *heap = heap_ptr;

    while (HeapBlockFromAddr(heap->first_block_addr)->next_block_addr != 0U) {
        CoreHeapBlock *block = HeapBlockFromAddr(HeapBlockFromAddr(heap->first_block_addr)->next_block_addr);
        CoreHeapBlock *prev = HeapBlockFromAddr(block->prev_block_addr);
        u32 prev_addr = (u32)(uintptr_t)prev;

        if (prev->free_size == 0U) {
            u32 free_prev_addr = block->prev_free_addr;

            if (free_prev_addr == 0U) {
                CoreHeapBlock *cur = prev;

                while (cur != NULL && cur->free_size == 0U) {
                    cur = HeapBlockFromAddr(cur->prev_block_addr);
                }
                free_prev_addr = (u32)(uintptr_t)cur;
            }

            if (free_prev_addr != 0U) {
                Heap_InsertFreeAfter(heap, HeapBlockFromAddr(free_prev_addr), prev);
            } else {
                prev->next_free_addr = heap->free_head_addr;
                if (heap->free_head_addr != 0U) {
                    HeapBlockFromAddr(heap->free_head_addr)->prev_free_addr = prev_addr;
                } else {
                    heap->free_tail_addr = prev_addr;
                }
                heap->free_head_addr = prev_addr;
            }
        }

        prev->free_size += block->alloc_size + block->free_size;
        if (block->next_block_addr != 0U) {
            HeapBlockFromAddr(block->next_block_addr)->prev_block_addr = prev_addr;
        }
        prev->next_block_addr = block->next_block_addr;

        if (block->free_size != 0U) {
            if (block->prev_free_addr != 0U) {
                HeapBlockFromAddr(block->prev_free_addr)->next_free_addr = block->next_free_addr;
            }
            if (block->next_free_addr != 0U) {
                HeapBlockFromAddr(block->next_free_addr)->prev_free_addr = block->prev_free_addr;
            }
            if (heap->free_tail_addr == (u32)(uintptr_t)block) {
                heap->free_tail_addr = block->prev_free_addr;
            }
        }
    }
}

void CoreTable_Get_0027(void *heap_ptr, void *mem_start, s32 size) {
    CoreHeapHeader *heap = heap_ptr;
    uintptr_t start_addr = (uintptr_t)mem_start;
    uintptr_t aligned_addr = (start_addr + HEAP_BLOCK_ALIGN_MASK) & ~(uintptr_t)HEAP_BLOCK_ALIGN_MASK;
    CoreHeapBlock *first_block = (CoreHeapBlock *)aligned_addr;
    u32 first_addr = (u32)aligned_addr;
    u32 header_align_loss = (u32)(aligned_addr - start_addr);
    u32 usable_bytes = ((u32)size - header_align_loss) & ~HEAP_BLOCK_ALIGN_MASK;

    heap->start_addr = (u32)start_addr;
    heap->end_addr = (u32)start_addr + (u32)size;

    first_block->prev_free_addr = 0U;
    first_block->next_free_addr = 0U;
    first_block->prev_block_addr = 0U;
    first_block->next_block_addr = 0U;
    first_block->alloc_size = (u32)sizeof(CoreHeapBlock);
    first_block->free_size = usable_bytes - (u32)sizeof(CoreHeapBlock);

    heap->first_block_addr = first_addr;
    if (first_block->free_size == 0U) {
        heap->free_head_addr = 0U;
        heap->free_tail_addr = 0U;
    } else {
        heap->free_head_addr = first_addr;
        heap->free_tail_addr = first_addr;
    }
}

u32 CoreTable_Get_0028(void *heap_ptr, s32 size) {
    CoreHeapHeader *heap = heap_ptr;
    u32 aligned_size = ((u32)size + (u32)sizeof(CoreHeapBlock) + HEAP_BLOCK_ALIGN_MASK) & ~HEAP_BLOCK_ALIGN_MASK;
    CoreHeapBlock *cur = HeapBlockFromAddr(heap->free_head_addr);

    while (cur != NULL) {
        if (cur->free_size >= aligned_size) {
            void *cur_raw = cur;
            u8 *cur_bytes = cur_raw;
            void *new_raw = cur_bytes + cur->alloc_size;
            CoreHeapBlock *new_block = new_raw;
            u32 remaining = cur->free_size - aligned_size;

            new_block->alloc_size = aligned_size;
            new_block->free_size = remaining;
            if (remaining != 0U) {
                Heap_InsertFreeAfter(heap, cur, new_block);
            } else {
                new_block->prev_free_addr = 0U;
                new_block->next_free_addr = 0U;
            }

            cur->free_size = 0U;
            Heap_UnlinkFreeBlock(heap, cur);
            Heap_InsertPhysicalAfter(cur, new_block);
            return (u32)(uintptr_t)(new_block + 1);
        }
        cur = HeapBlockFromAddr(cur->next_free_addr);
    }
    return 0U;
}

s32 CoreTable_Get_0029(void *heap_ptr, u32 size) {
    CoreHeapHeader *heap = heap_ptr;
    u32 aligned_size = (size + (u32)sizeof(CoreHeapBlock) + HEAP_BLOCK_ALIGN_MASK) & ~HEAP_BLOCK_ALIGN_MASK;
    CoreHeapBlock *cur = HeapBlockFromAddr(heap->free_tail_addr);

    while (cur != NULL) {
        if (cur->free_size >= aligned_size) {
            void *cur_raw = cur;
            u8 *cur_bytes = cur_raw;
            void *new_raw = (cur_bytes + cur->alloc_size + cur->free_size) - aligned_size;
            CoreHeapBlock *new_block = new_raw;

            new_block->alloc_size = aligned_size;
            new_block->free_size = 0U;
            cur->free_size -= aligned_size;
            new_block->next_free_addr = 0U;
            new_block->prev_free_addr = 0U;

            if (cur->free_size == 0U) {
                Heap_UnlinkFreeBlock(heap, cur);
            }

            Heap_InsertPhysicalAfter(cur, new_block);
            return (s32)(uintptr_t)(new_block + 1);
        }
        cur = HeapBlockFromAddr(cur->prev_free_addr);
    }
    return 0;
}
