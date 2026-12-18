/* Heap block free/stats helpers, cache key hash table, and ROM asset cache lifecycle. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/heap_free_cache_hash.h"

#define CORE_OS_MESG_BLOCK_FLAG         1
#define CORE_N64_BASE_MEM_SIZE          0x00400000U
#define CORE_CACHE_BASE_POOL_COUNT      0x400U
#define CORE_CACHE_FLAG_KEEP_MASK       0x0702U
#define CORE_CACHE_FLAG_ACTIVE          0x0800U
#define CORE_CACHE_FLAG_SORTED          0x1000U
#define CORE_CACHE_RECENT_AGE_THRESHOLD 5U
#define CORE_CACHE_WORKER_QUEUE_CAP     0x40

static void *sCacheSyncMesgSlot = NULL;

static CoreCacheHeapBlock *CoreHeap_BlockFromAddr(u32 addr) {
    return (CoreCacheHeapBlock *)(uintptr_t)addr;
}

static CoreHashNode *CoreHash_NodeFromAddr(u32 addr) {
    return (CoreHashNode *)(uintptr_t)addr;
}

static u32 CoreHash_Index(u32 key) {
    return ((key << 5) ^ (key >> 1) ^ (key >> 9) ^ (key >> 17)) & (u32)gCoreState_0041;
}

static s32 CoreHash_NextPow2Shift(u32 value) {
    s32 set_bits = 0;
    s32 high_bit = 0;
    s32 bit;

    for (bit = 0; bit < 32; bit++) {
        if ((value & (1U << (u32)bit)) != 0U) {
            set_bits++;
            high_bit = bit;
        }
    }
    if (set_bits != 1) {
        high_bit++;
    }
    return high_bit;
}

static void CoreCache_Lock(void) {
    u32 int_mask = __osDisableInt();
    s32 lock_count = gCoreState_0058 + 1;

    gCoreState_0058 = lock_count;
    if (lock_count != 1) {
        __osRestoreInt(int_mask);
        osRecvMesg(&gCoreState_0057, NULL, CORE_OS_MESG_BLOCK_FLAG);
    } else {
        __osRestoreInt(int_mask);
    }
}

static void CoreCache_Unlock(void) {
    u32 int_mask = __osDisableInt();
    s32 lock_count = gCoreState_0058 - 1;

    gCoreState_0058 = lock_count;
    if (lock_count != 0) {
        __osRestoreInt(int_mask);
        osSendMesg(&gCoreState_0057, NULL, CORE_OS_MESG_BLOCK_FLAG);
    } else {
        __osRestoreInt(int_mask);
    }
}

static CoreCacheEntry *CoreCache_PopFreeEntry(s32 alloc_flags) {
    void *free_count_raw = gCoreState_0056;
    CoreCacheWordSlot *free_count = free_count_raw;
    CoreCachePtrTable *free_stack;
    CoreCacheEntry *entry;
    void *main_list_raw = gCoreState_0047;

    if (free_count->value == 0U) {
        return NULL;
    }

    free_count->value--;
    free_stack = (CoreCachePtrTable *)(uintptr_t)(u32)gCoreState_0045;
    entry = (CoreCacheEntry *)(uintptr_t)free_stack->entries[free_count->value];
    entry->flags = CORE_CACHE_FLAG_ACTIVE;
    entry->ref_count = 0U;
    entry->data_ptr = 0U;
    entry->next_sorted_addr = 0U;
    entry->prev_sorted_addr = 0U;
    entry->sub_node_addr = 0U;
    entry->timestamp = gCoreState_0060;
    CoreList_Get_0001(main_list_raw, (s32)(uintptr_t)entry);
    entry->flags |= (u32)alloc_flags & 0xCU;
    return entry;
}

void *CoreTable_Get_0030(void *heap_ptr, void *payload_ptr) {
    CoreCacheHeapHeader *heap = heap_ptr;
    CoreCacheHeapBlock *payload_view = payload_ptr;
    CoreCacheHeapBlock *block = payload_view - 1;
    u32 block_addr = (u32)(uintptr_t)block;
    CoreCacheHeapBlock *prev_phys = CoreHeap_BlockFromAddr(block->prev_block_addr);
    u32 prev_phys_addr = (u32)(uintptr_t)prev_phys;
    CoreCacheByteView *result_view;
    void *result;

    if (prev_phys->free_size == 0U) {
        CoreCacheHeapBlock *anchor = CoreHeap_BlockFromAddr(block->prev_free_addr);

        if (anchor != NULL) {
            prev_phys->prev_free_addr = (u32)(uintptr_t)anchor;
        } else {
            anchor = prev_phys;
            while (anchor != NULL && anchor->free_size == 0U) {
                anchor = CoreHeap_BlockFromAddr(anchor->prev_block_addr);
            }
            if (anchor != NULL) {
                prev_phys->prev_free_addr = (u32)(uintptr_t)anchor;
            }
        }

        if (anchor != NULL) {
            CoreCacheHeapBlock *next_free = CoreHeap_BlockFromAddr(anchor->next_free_addr);

            prev_phys->next_free_addr = anchor->next_free_addr;
            if (next_free != NULL) {
                next_free->prev_free_addr = prev_phys_addr;
            }
            anchor->next_free_addr = prev_phys_addr;
            if (heap->free_tail_addr == (u32)(uintptr_t)anchor) {
                heap->free_tail_addr = prev_phys_addr;
            }
        } else {
            prev_phys->next_free_addr = heap->free_head_addr;
            if (heap->free_head_addr == 0U) {
                heap->free_tail_addr = prev_phys_addr;
            } else {
                CoreHeap_BlockFromAddr(heap->free_head_addr)->prev_free_addr = prev_phys_addr;
            }
            heap->free_head_addr = prev_phys_addr;
        }
    }

    prev_phys->free_size += block->alloc_size + block->free_size;
    if (block->next_block_addr != 0U) {
        CoreHeap_BlockFromAddr(block->next_block_addr)->prev_block_addr = prev_phys_addr;
    }
    prev_phys->next_block_addr = block->next_block_addr;

    if (block->free_size != 0U) {
        if (block->prev_free_addr != 0U) {
            CoreHeap_BlockFromAddr(block->prev_free_addr)->next_free_addr = block->next_free_addr;
        }
        if (block->next_free_addr != 0U) {
            CoreHeap_BlockFromAddr(block->next_free_addr)->prev_free_addr = block->prev_free_addr;
        }
        if (heap->free_tail_addr == block_addr) {
            heap->free_tail_addr = block->prev_free_addr;
        }
    }

    result_view = (CoreCacheByteView *)(uintptr_t)(prev_phys->free_size - (u32)sizeof(CoreCacheHeapBlock));
    result = result_view;
    return result;
}

s32 CoreTable_Get_0031(void *heap_ptr, void *out_total_free, void *out_max_free) {
    const CoreCacheHeapHeader *heap = heap_ptr;
    u32 *total_free = out_total_free;
    u32 *max_free = out_max_free;
    const CoreCacheHeapBlock *block = CoreHeap_BlockFromAddr(heap->free_head_addr);

    *total_free = 0U;
    *max_free = 0U;
    while (block != NULL) {
        *total_free += block->free_size;
        if (block->free_size > *max_free) {
            *max_free = block->free_size;
        }
        block = CoreHeap_BlockFromAddr(block->next_free_addr);
    }
    return 0;
}

void CoreTable_Update_0032(s32 entry_count) {
    s32 shift = CoreHash_NextPow2Shift((u32)entry_count);
    u32 table_cap = 1U << (u32)shift;
    u32 bucket_count = table_cap * 2U;
    void *cap_raw = kCoreTable_0004;
    CoreCacheWordSlot *cap_slot = cap_raw;
    void *meta_raw = kCoreTable_0005;
    CoreHashTableMeta *meta = meta_raw;
    u32 buckets_addr;
    CoreHashNode *nodes;
    u32 i;

    meta->bucket_count = bucket_count;
    cap_slot->value = table_cap;
    gCoreState_0041 = (s32)(bucket_count - 2U);
    gCoreState_0043 = (s32)(bucket_count - 1U);

    buckets_addr = CoreTable_Get_0028(gCoreState_0038, (s32)(table_cap << 5));
    gCoreState_0042 = (s32)buckets_addr;
    nodes = (CoreHashNode *)(uintptr_t)buckets_addr;

    for (i = 0U; i < meta->bucket_count; i++) {
        nodes[i].value_addr = 0U;
        nodes[i].key = 0U;
        nodes[i].next_addr = 0U;
        nodes[i].index = i;
    }
}

void *CoreTable_Get_0033(u32 key, s32 value) {
    CoreHashNode *buckets = (CoreHashNode *)(uintptr_t)(u32)gCoreState_0042;
    CoreHashNode *node = &buckets[CoreHash_Index(key)];
    CoreHashNode *prev;
    u32 probe_idx;

    if (node->value_addr == 0U) {
        node->key = key;
        node->value_addr = (u32)value;
        return NULL;
    }

    while (node->key != key) {
        prev = node;
        node = CoreHash_NodeFromAddr(prev->next_addr);
        if (node == NULL) {
            probe_idx = prev->index | 1U;
            while (buckets[probe_idx].value_addr != 0U) {
                probe_idx = (probe_idx + 2U) & (u32)gCoreState_0043;
            }
            node = &buckets[probe_idx];
            node->key = key;
            node->value_addr = (u32)value;
            prev->next_addr = (u32)(uintptr_t)node;
            return node;
        }
    }

    node->value_addr = (u32)value;
    return NULL;
}

void CoreTable_Get_0034(u32 key) {
    CoreHashNode *buckets = (CoreHashNode *)(uintptr_t)(u32)gCoreState_0042;
    CoreHashNode *node = &buckets[CoreHash_Index(key)];
    CoreHashNode *prev = NULL;

    while (node != NULL && node->key != key) {
        prev = node;
        node = CoreHash_NodeFromAddr(node->next_addr);
    }

    if (node != NULL) {
        CoreHashNode *next_node = CoreHash_NodeFromAddr(node->next_addr);

        if (next_node != NULL) {
            node->value_addr = next_node->value_addr;
            node->key = next_node->key;
            node->next_addr = next_node->next_addr;
            if (prev != NULL) {
                prev->next_addr = (u32)(uintptr_t)node;
            }
            next_node->value_addr = 0U;
            next_node->key = 0U;
            next_node->next_addr = 0U;
        } else {
            if (prev != NULL) {
                prev->next_addr = 0U;
            }
            node->value_addr = 0U;
            node->key = 0U;
            node->next_addr = 0U;
        }
    }
}

s32 CoreTable_Get_0035(s32 value) {
    return (s32)(1U << (u32)CoreHash_NextPow2Shift((u32)value));
}

s32 CoreTable_Get_0036(void) {
    void *cap_raw = kCoreTable_0004;
    const CoreCacheWordSlot *cap_slot = cap_raw;
    void *meta_raw = kCoreTable_0005;
    CoreHashTableMeta *meta = meta_raw;
    u32 cap = cap_slot->value;
    s32 max_chain = 0;
    s32 overflow_flag;

    if (cap != 0U) {
        CoreHashNode *buckets = (CoreHashNode *)(uintptr_t)(u32)gCoreState_0042;
        u32 i;

        for (i = 0U; i < cap; i++) {
            CoreHashNode *node = &buckets[i];
            s32 chain_len = 0;

            while (node->next_addr != 0U) {
                node = CoreHash_NodeFromAddr(node->next_addr);
                chain_len++;
            }
            if (chain_len > max_chain) {
                max_chain = chain_len;
            }
        }
    }

    (void)max_chain;
    overflow_flag = meta->overflow_flag;
    if (overflow_flag != 0) {
        meta->overflow_flag = 0;
    }
    return overflow_flag;
}

void CoreTable_Update_0037(s32 thread_id) {
    void *pool_count_raw = kCoreTable_0006;
    CoreCacheWordSlot *pool_count_slot = pool_count_raw;
    void *pool_state_raw = gCoreState_0044;
    CoreCachePoolState *pool_state = pool_state_raw;
    void *pending_51_raw = gCoreState_0051;
    CoreCacheSlotPair *pending_51 = pending_51_raw;
    void *pending_50_raw = gCoreState_0050;
    CoreCacheSlotPair *pending_50 = pending_50_raw;
    void *active_flags_raw = gCoreState_0055;
    CoreCacheSlotPair *active_flags = active_flags_raw;
    void *last_entry_raw = gCoreState_0046;
    CoreCacheWordSlot *last_entry = last_entry_raw;
    void *boot_flag_raw = gBootState_0039;
    CoreCacheWordSlot *boot_flag = boot_flag_raw;
    void *free_count_raw = gCoreState_0056;
    CoreCacheWordSlot *free_count = free_count_raw;
    void *main_list_raw = gCoreState_0047;
    void *sorted_list_raw = &gCoreState_0049;
    void *sub_free_raw = gBootState_0035;
    void *sub_active_raw = gBootState_0037;
    void *sub_pending_raw = &gBootState_0038;
    void *queue_block_raw = gCoreState_0053;
    CoreCacheQueueBlock *queue_block = queue_block_raw;
    void *thread_block_raw = gCoreState_0052;
    CoreCacheThreadBlock *thread_block = thread_block_raw;
    void *stack_raw = gCoreState_0054;
    CoreCacheThreadStack *stack = stack_raw;
    void *pri_raw = kCoreTable_0025;
    const CoreCacheSignedWordSlot *priority_slot = pri_raw;
    CoreCacheEntry *entries;
    CoreCachePtrTable *free_stack;
    CoreCacheSubNode *sub_nodes;
    u32 pool_count;
    u32 i;

    CoreTable_Update_0012(&gCoreState_0057);
    CoreCache_Lock();

    pool_count = CORE_CACHE_BASE_POOL_COUNT;
    if ((u32)AnimPose_Get_0094() > CORE_N64_BASE_MEM_SIZE) {
        pool_count *= 2U;
    }
    pool_count_slot->value = pool_count;

    pool_state->entries_addr = CoreTable_Get_0028(gCoreState_0038, (s32)(pool_count * (u32)sizeof(CoreCacheEntry)));
    gCoreState_0045 = (s32)CoreTable_Get_0028(gCoreState_0038, (s32)(pool_count * 4U));
    pool_state->sub_nodes_addr = CoreTable_Get_0028(gCoreState_0038, (s32)(pool_count * (u32)sizeof(CoreCacheSubNode)));

    __osSdkHelper_070(&gCoreState_0059, &sCacheSyncMesgSlot, 1);
    pending_51->slots[0] = 0U;
    pending_51->slots[1] = 0U;
    ListHead_Init(main_list_raw, (u32)offsetof(CoreCacheEntry, prev_main_addr), (u32)offsetof(CoreCacheEntry, next_main_addr));
    ListHead_Init(sorted_list_raw, (u32)offsetof(CoreCacheEntry, prev_sorted_addr), (u32)offsetof(CoreCacheEntry, next_sorted_addr));

    entries = (CoreCacheEntry *)(uintptr_t)pool_state->entries_addr;
    free_stack = (CoreCachePtrTable *)(uintptr_t)(u32)gCoreState_0045;
    free_count->value = 0U;
    for (i = 0U; i < pool_count; i++) {
        entries[i].flags = 0U;
        free_stack->entries[i] = (u32)(uintptr_t)&entries[i];
        free_count->value++;
    }

    pending_50->slots[0] = 1U;
    pending_50->slots[1] = 1U;
    thread_block->active_slot = -1;
    active_flags->slots[0] = 0U;
    active_flags->slots[1] = 0U;
    last_entry->value = 0U;
    boot_flag->value = 0U;
    gCoreState_0060 = 0;

    ListHead_Init(sub_free_raw, (u32)offsetof(CoreCacheSubNode, next_addr), (u32)offsetof(CoreCacheSubNode, prev_addr));
    ListHead_Init(sub_active_raw, (u32)offsetof(CoreCacheSubNode, next_addr), (u32)offsetof(CoreCacheSubNode, prev_addr));
    ListHead_Init(sub_pending_raw, (u32)offsetof(CoreCacheSubNode, next_addr), (u32)offsetof(CoreCacheSubNode, prev_addr));

    sub_nodes = (CoreCacheSubNode *)(uintptr_t)pool_state->sub_nodes_addr;
    for (i = 0U; i < pool_count; i++) {
        sub_nodes[i].in_use = 0;
        CoreList_Get_0002(sub_free_raw, (s32)(uintptr_t)&sub_nodes[i]);
    }

    CoreTable_Update_0032((s32)pool_count);
    __osSdkHelper_070(&queue_block->queue, queue_block->msgs, CORE_CACHE_WORKER_QUEUE_CAP);
    CoreCache_Unlock();

    AnimPose_Get_0096(stack->bytes, (s8)(thread_id & 0xFF), CORE_CACHE_THREAD_STACK_SIZE);
    __osSdkHelper_071(
        thread_block->thread_state,
        thread_id,
        Boot_Update_0005,
        0,
        &stack->stack_top,
        priority_slot->value
    );
    osStartThread(thread_block->thread_state);
}

void CoreTable_Update_0038(void) {
    void *active_flags_raw = gCoreState_0055;
    const CoreCacheSlotPair *active_flags = active_flags_raw;
    void *active_slot_raw = gCoreState_0052;
    const CoreCacheSignedWordSlot *active_slot = active_slot_raw;
    void *slot_pending_raw = gCoreState_0050;
    CoreCacheSlotPair *slot_pending = slot_pending_raw;
    void *wait_flags_raw = gCoreState_0051;
    CoreCacheSlotPair *wait_flags = wait_flags_raw;
    s32 pending_count = 0;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < 2; slot_idx++) {
        if (active_flags->slots[slot_idx] != 0U) {
            if (active_slot->value != slot_idx) {
                pending_count++;
                wait_flags->slots[slot_idx] = 1U;
            } else {
                slot_pending->slots[slot_idx] = 0U;
                Boot_Get_0045(slot_idx);
            }
        }
    }

    if (pending_count != 0) {
        s32 i;

        CoreCache_Unlock();
        for (i = 0; i < pending_count; i++) {
            osRecvMesg(&gCoreState_0059, NULL, CORE_OS_MESG_BLOCK_FLAG);
        }
        CoreCache_Lock();
    }
}

s32 CoreTable_Update_0039(s32 skip_recent) {
    CoreCacheEntry *cur = (CoreCacheEntry *)(uintptr_t)gCoreState_0048;
    CoreCacheEntry *recent_candidate = NULL;
    CoreCacheEntry *victim = NULL;
    void *main_list_raw = gCoreState_0047;
    void *last_entry_raw = gCoreState_0046;
    CoreCacheWordSlot *last_entry = last_entry_raw;
    void *free_count_raw = gCoreState_0056;
    CoreCacheWordSlot *free_count = free_count_raw;
    CoreCachePtrTable *free_stack = (CoreCachePtrTable *)(uintptr_t)(u32)gCoreState_0045;
    CoreCacheByteView *data_view;
    void *freed_raw;
    s32 freed_size;

    while (cur != NULL) {
        if ((cur->flags & CORE_CACHE_FLAG_KEEP_MASK) == 0U) {
            if ((u32)(gCoreState_0060 - cur->timestamp) >= CORE_CACHE_RECENT_AGE_THRESHOLD) {
                victim = cur;
                break;
            }
            if (recent_candidate == NULL) {
                recent_candidate = cur;
            }
        }
        cur = (CoreCacheEntry *)(uintptr_t)cur->prev_main_addr;
    }

    if (victim == NULL && skip_recent == 0) {
        victim = recent_candidate;
    }
    if (victim == NULL) {
        return 0;
    }

    Boot_Update_0047(victim);
    data_view = (CoreCacheByteView *)(uintptr_t)victim->data_ptr;
    freed_raw = CoreTable_Get_0030(gCoreState_0038, data_view);
    freed_size = (s32)(uintptr_t)freed_raw;

    ListHead_Remove(main_list_raw, victim);
    if ((victim->flags & CORE_CACHE_FLAG_SORTED) != 0U) {
        void *sorted_list_raw = &gCoreState_0049;

        ListHead_Remove(sorted_list_raw, victim);
    }
    if (last_entry->value == (u32)(uintptr_t)victim) {
        last_entry->value = 0U;
    }

    victim->flags = 0U;
    free_stack->entries[free_count->value] = (u32)(uintptr_t)victim;
    free_count->value++;
    return freed_size;
}

s32 CoreTable_Update_0040(s32 alloc_flags) {
    CoreCacheEntry *entry = CoreCache_PopFreeEntry(alloc_flags);

    if (entry == NULL) {
        s32 skip_recent = ((alloc_flags & 0x10) == 0) ? 1 : 0;

        if (CoreTable_Update_0039(skip_recent) != 0) {
            entry = CoreCache_PopFreeEntry(alloc_flags);
        }
    }

    return (s32)(uintptr_t)entry;
}
