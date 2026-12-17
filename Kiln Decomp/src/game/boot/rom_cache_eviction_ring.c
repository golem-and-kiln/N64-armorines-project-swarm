/* Cache entry allocation/eviction, async slot flag clearing, sub-node pool management, and 64-byte ring block allocation. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "boot/rom_cache_eviction_ring.h"

#define BOOT_CACHE_FLAG_PIN_MASK        0x0702U
#define BOOT_CACHE_FLAG_ACTIVE          0x0800U
#define BOOT_CACHE_FLAG_SORTED          0x1000U
#define BOOT_CACHE_FLAG_SLOT0           0x0200U
#define BOOT_CACHE_FLAG_SLOT1           0x0400U
#define BOOT_CACHE_RECENT_AGE_THRESHOLD 5U

static s32 Boot_TryAllocHeapBlock(u32 size, s32 from_tail) {
    void *heap = gCoreState_0038;

    if (from_tail != 0) {
        return CoreTable_Get_0029(heap, size);
    }
    return (s32)CoreTable_Get_0028(heap, (s32)size);
}

static BootSubNode *Boot_TryAcquireSubNode(void) {
    void *free_list_raw = gBootState_0035;
    SwarmListHeader *free_list = free_list_raw;
    BootSubNode *sub_node = (BootSubNode *)(uintptr_t)free_list->head;

    if (sub_node != NULL) {
        void *active_list_raw = gBootState_0037;

        ListHead_Remove(free_list, sub_node);
        sub_node->in_use = 1;
        CoreList_Get_0001(active_list_raw, (s32)(uintptr_t)sub_node);
    }

    return sub_node;
}

s32 Boot_Update_0039(s32 flags) {
    void *free_count_raw = gCoreState_0056;
    BootWordSlot *free_count = free_count_raw;
    BootCachePtrTable *free_stack;
    BootCacheEntry *entry;
    void *main_list_raw = gCoreState_0047;

    if (free_count->value == 0U) {
        return 0;
    }

    free_count->value--;
    free_stack = (BootCachePtrTable *)(uintptr_t)(u32)gCoreState_0045;
    entry = (BootCacheEntry *)(uintptr_t)free_stack->entries[free_count->value];

    entry->flags = BOOT_CACHE_FLAG_ACTIVE;
    entry->ref_count = 0U;
    entry->data_ptr = 0U;
    entry->next_sorted_addr = 0U;
    entry->prev_sorted_addr = 0U;
    entry->sub_node_addr = 0U;
    entry->timestamp = gCoreState_0060;

    CoreList_Get_0001(main_list_raw, (s32)(uintptr_t)entry);
    entry->flags |= (u32)flags & 0xCU;

    return (s32)(uintptr_t)entry;
}

void Boot_Update_0040(void *entry_ptr) {
    BootCacheEntry *entry = entry_ptr;
    void *main_list_raw = gCoreState_0047;
    SwarmListHeader *main_list = main_list_raw;
    void *last_entry_raw = gCoreState_0046;
    BootWordSlot *last_entry = last_entry_raw;
    void *free_count_raw = gCoreState_0056;
    BootWordSlot *free_count = free_count_raw;
    BootCachePtrTable *free_stack = (BootCachePtrTable *)(uintptr_t)(u32)gCoreState_0045;

    ListHead_Remove(main_list, entry);

    if ((entry->flags & BOOT_CACHE_FLAG_SORTED) != 0U) {
        void *sorted_list_raw = &gCoreState_0049;
        SwarmListHeader *sorted_list = sorted_list_raw;

        ListHead_Remove(sorted_list, entry);
    }

    if (last_entry->value == (u32)(uintptr_t)entry) {
        last_entry->value = 0U;
    }

    entry->flags = 0U;
    free_stack->entries[free_count->value] = (u32)(uintptr_t)entry;
    free_count->value++;
}

s32 Boot_Update_0041(s32 allow_recent_if_unmasked, s32 flags) {
    s32 allow_recent = allow_recent_if_unmasked;

    if ((flags & 0x10) != 0) {
        allow_recent = 0;
    }
    return CoreTable_Update_0039(allow_recent);
}

s32 Boot_Update_0042(u32 size, s32 from_tail, s32 flags) {
    s32 block = Boot_TryAllocHeapBlock(size, from_tail);
    s32 allow_recent;
    u32 freed_size;

    if (block != 0) {
        return block;
    }

    allow_recent = ((flags & 0x10) == 0) ? 1 : 0;
    do {
        freed_size = (u32)CoreTable_Update_0039(allow_recent);
    } while (freed_size != 0U && freed_size < size);

    if (freed_size >= size) {
        block = Boot_TryAllocHeapBlock(size, from_tail);
    }

    return block;
}

void Boot_Update_0043(void *entry_ptr) {
    BootCacheEntry *entry = entry_ptr;
    void *sorted_list_raw = &gCoreState_0049;
    SwarmListHeader *sorted_list = sorted_list_raw;
    BootCacheEntry *cur = (BootCacheEntry *)(uintptr_t)sorted_list->head;

    while (cur != NULL) {
        if (entry->data_ptr < cur->data_ptr) {
            CoreList_Get_0003(sorted_list, (s32)(uintptr_t)cur, (s32)(uintptr_t)entry);
            break;
        }
        cur = (BootCacheEntry *)(uintptr_t)cur->next_sorted_addr;
    }

    if (cur == NULL) {
        CoreList_Get_0002(sorted_list, (s32)(uintptr_t)entry);
    }

    entry->flags |= BOOT_CACHE_FLAG_SORTED;
}

void Boot_Update_0044(void) {
    void *active_slot_raw = gCoreState_0052;
    const BootSignedWordSlot *active_slot = active_slot_raw;
    void *pending_raw = gCoreState_0050;
    BootSlotPair *slot_pending = pending_raw;

    Boot_Get_0045(active_slot->value);
    slot_pending->slots[active_slot->value] = 0U;
}

void Boot_Get_0045(s32 slot_index) {
    u32 clear_mask = (slot_index != 0) ? ~BOOT_CACHE_FLAG_SLOT1 : ~BOOT_CACHE_FLAG_SLOT0;
    void *count_raw = kCoreTable_0006;
    const BootWordSlot *entry_count = count_raw;
    void *entries_addr_raw = gCoreState_0044;
    const BootWordSlot *entries_addr = entries_addr_raw;
    BootCacheEntry *entries = (BootCacheEntry *)(uintptr_t)entries_addr->value;
    void *active_flags_raw = gCoreState_0055;
    BootSlotPair *active_flags = active_flags_raw;
    u32 i;

    for (i = 0U; i < entry_count->value; i++) {
        entries[i].flags &= clear_mask;
    }

    active_flags->slots[slot_index] = 0U;
}

void Boot_Update_0046(void *entry_ptr) {
    BootCacheEntry *entry = entry_ptr;
    void *main_list_raw = gCoreState_0047;

    entry->timestamp = gCoreState_0060;
    CoreList_Get_0008(main_list_raw, (s32)(uintptr_t)entry);
}

void Boot_Update_0047(void *entry_ptr) {
    BootCacheEntry *entry = entry_ptr;
    BootSubNode *sub_node = (BootSubNode *)(uintptr_t)entry->sub_node_addr;

    if (sub_node != NULL) {
        void *active_list_raw = gBootState_0037;
        SwarmListHeader *active_list = active_list_raw;
        void *free_list_raw = gBootState_0035;

        CoreTable_Get_0034(sub_node->key_id);
        sub_node = (BootSubNode *)(uintptr_t)entry->sub_node_addr;
        ListHead_Remove(active_list, sub_node);
        sub_node->in_use = 0;
        CoreList_Get_0001(free_list_raw, (s32)(uintptr_t)sub_node);
    }
}

s32 Boot_Update_0048(void) {
    return (s32)(uintptr_t)Boot_TryAcquireSubNode();
}

void Boot_Update_0049(void *sub_node_ptr) {
    BootSubNode *sub_node = sub_node_ptr;
    void *active_list_raw = gBootState_0037;
    SwarmListHeader *active_list = active_list_raw;
    void *free_list_raw = gBootState_0035;

    ListHead_Remove(active_list, sub_node);
    sub_node->in_use = 0;
    CoreList_Get_0001(free_list_raw, (s32)(uintptr_t)sub_node);
}

s32 Boot_Update_0050(s32 flags) {
    BootSubNode *sub_node = Boot_TryAcquireSubNode();
    s32 allow_recent = ((flags & 0x10) == 0) ? 1 : 0;

    while (sub_node == NULL) {
        if (CoreTable_Update_0039(allow_recent) == 0) {
            break;
        }
        sub_node = Boot_TryAcquireSubNode();
    }

    return (s32)(uintptr_t)sub_node;
}

void Boot_Update_0051(s32 slot_index) {
    void *pending_raw = gCoreState_0051;
    BootSlotPair *pending_flags = pending_raw;

    if (pending_flags->slots[slot_index] != 0U) {
        pending_flags->slots[slot_index] = 0U;
        osSendMesg(&gCoreState_0059, NULL, 1);
    }

    Boot_Get_0045(slot_index);
}

s32 Boot_Get_0052(s32 list_ptr, s32 fallback_ptr) {
    const SwarmListHeader *list = (const SwarmListHeader *)(uintptr_t)list_ptr;
    BootFallbackSlot *fallback_slot = (BootFallbackSlot *)(uintptr_t)fallback_ptr;
    BootCacheEntry *entry = (BootCacheEntry *)(uintptr_t)list->tail;

    if (fallback_slot->entry_addr == 0U) {
        while (entry != NULL) {
            if ((entry->flags & BOOT_CACHE_FLAG_PIN_MASK) == 0U) {
                if ((u32)(gCoreState_0060 - entry->timestamp) < BOOT_CACHE_RECENT_AGE_THRESHOLD) {
                    fallback_slot->entry_addr = (u32)(uintptr_t)entry;
                    entry = (BootCacheEntry *)(uintptr_t)entry->prev_main_addr;
                    break;
                }
                return (s32)(uintptr_t)entry;
            }
            entry = (BootCacheEntry *)(uintptr_t)entry->prev_main_addr;
        }
    }

    while (entry != NULL) {
        if ((entry->flags & BOOT_CACHE_FLAG_PIN_MASK) == 0U &&
            (u32)(gCoreState_0060 - entry->timestamp) >= BOOT_CACHE_RECENT_AGE_THRESHOLD) {
            return (s32)(uintptr_t)entry;
        }
        entry = (BootCacheEntry *)(uintptr_t)entry->prev_main_addr;
    }

    return 0;
}

void Boot_Get_0053(void *allocator_ptr) {
    BootRingAllocator *allocator = allocator_ptr;
    void *frame_raw = kBootTable_0027;
    const BootSignedWordSlot *frame_index = frame_raw;
    BootAllocBlock *base_block = (BootAllocBlock *)(uintptr_t)allocator->base_addr;
    s32 capacity = allocator->capacity;

    allocator->remaining = capacity;
    allocator->cursor_addr = (u32)(uintptr_t)(base_block + (capacity * frame_index->value));
}

s32 Boot_Get_0054(void *allocator_ptr, s32 block_count) {
    BootRingAllocator *allocator = allocator_ptr;

    if (allocator->remaining < block_count) {
        return 0;
    }

    {
        BootAllocBlock *block = (BootAllocBlock *)(uintptr_t)allocator->cursor_addr;

        allocator->cursor_addr = (u32)(uintptr_t)(block + block_count);
        allocator->remaining -= block_count;
        return (s32)(uintptr_t)block;
    }
}
