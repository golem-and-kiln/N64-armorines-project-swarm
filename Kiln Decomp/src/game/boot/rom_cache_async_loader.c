/* ROM asset cache compaction, hash lookup, sync/async resource loading, worker thread, and commit helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "boot/rom_cache_async_loader.h"

static void Boot_LockCache(void) {
    u32 int_mask = __osDisableInt();
    s32 lock_count = gCoreState_0058 + 1;

    gCoreState_0058 = lock_count;
    if (lock_count != 1) {
        __osRestoreInt(int_mask);
        osRecvMesg(&gCoreState_0057, NULL, BOOT_OS_MESG_BLOCK_FLAG);
    } else {
        __osRestoreInt(int_mask);
    }
}

static void Boot_UnlockCache(void) {
    u32 int_mask = __osDisableInt();
    s32 lock_count = gCoreState_0058 - 1;

    gCoreState_0058 = lock_count;
    if (lock_count != 0) {
        __osRestoreInt(int_mask);
        osSendMesg(&gCoreState_0057, NULL, BOOT_OS_MESG_BLOCK_FLAG);
    } else {
        __osRestoreInt(int_mask);
    }
}

static void Boot_PinEntry(BootLoaderCacheEntry *entry) {
    entry->ref_count++;
    entry->flags |= BOOT_CACHE_FLAG_PINNED;
}

static void Boot_ReleaseEntryPin(BootLoaderCacheEntry *entry) {
    if (entry != NULL) {
        entry->ref_count--;
        if (entry->ref_count == 0U) {
            entry->flags &= ~BOOT_CACHE_FLAG_PINNED;
        }
    }
}

static void Boot_TouchAndPinEntry(BootLoaderCacheEntry *entry) {
    void *main_list_raw = gCoreState_0047;

    Boot_PinEntry(entry);
    entry->timestamp = gCoreState_0060;
    CoreList_Get_0008(main_list_raw, (s32)(uintptr_t)entry);
}

static BootLoaderSubNode *Boot_HashLookup(u32 key) {
    u32 hash_idx = ((key << 5) ^ (key >> 1) ^ (key >> 9) ^ (key >> 17)) & (u32)gCoreState_0041;
    BootLoaderHashNode *buckets = (BootLoaderHashNode *)(uintptr_t)(u32)gCoreState_0042;
    BootLoaderHashNode *node = &buckets[hash_idx];

    while (node != NULL) {
        if (node->key == key) {
            return (BootLoaderSubNode *)(uintptr_t)node->sub_node_addr;
        }
        node = (BootLoaderHashNode *)(uintptr_t)node->next_addr;
    }
    return NULL;
}

static void Boot_FreeHeapData(u32 data_addr) {
    BootLoaderByteView *data_view = (BootLoaderByteView *)(uintptr_t)data_addr;

    CoreTable_Get_0030(gCoreState_0038, data_view);
}

static void Boot_EvictEntryDirect(BootLoaderCacheEntry *entry) {
    void *main_list_raw = gCoreState_0047;
    SwarmListHeader *main_list = main_list_raw;
    void *sorted_list_raw = &gCoreState_0049;
    SwarmListHeader *sorted_list = sorted_list_raw;
    void *cursor_raw = gCoreState_0046;
    BootLoaderWordSlot *cursor = cursor_raw;
    void *free_count_raw = gCoreState_0056;
    BootLoaderWordSlot *free_count = free_count_raw;
    BootLoaderEntryPtrTable *free_stack = (BootLoaderEntryPtrTable *)(uintptr_t)(u32)gCoreState_0045;

    Boot_FreeHeapData(entry->data_ptr);
    ListHead_Remove(main_list, entry);
    if ((entry->flags & BOOT_CACHE_FLAG_SORTED) != 0U) {
        ListHead_Remove(sorted_list, entry);
    }
    if (cursor->value == (u32)(uintptr_t)entry) {
        cursor->value = 0U;
    }
    entry->flags = 0U;
    free_stack->entries[free_count->value] = (u32)(uintptr_t)entry;
    free_count->value++;
}

static BootLoaderCacheEntry *Boot_LookupAndPinByKey(u32 key) {
    BootLoaderSubNode *sub_node;
    BootLoaderCacheEntry *entry = NULL;

    Boot_LockCache();
    sub_node = Boot_HashLookup(key);
    if (sub_node != NULL) {
        entry = (BootLoaderCacheEntry *)(uintptr_t)sub_node->entry_addr;
        Boot_TouchAndPinEntry(entry);
    }
    Boot_UnlockCache();
    return entry;
}

void *Boot_Update_0001(s32 compact_all) {
    SwarmListHeader relocated_list;
    void *cursor_raw = gCoreState_0046;
    BootLoaderWordSlot *cursor = cursor_raw;
    void *sorted_list_raw = &gCoreState_0049;
    SwarmListHeader *sorted_list = sorted_list_raw;
    void *heap_raw = gCoreState_0038;
    const BootLoaderHeapHeader *heap = heap_raw;
    BootLoaderCacheEntry *relocated;

    ListHead_Init(
        &relocated_list,
        (u32)offsetof(BootLoaderCacheEntry, prev_sorted_addr),
        (u32)offsetof(BootLoaderCacheEntry, next_sorted_addr)
    );

    if (compact_all != 0 || cursor->value == 0U) {
        cursor->value = sorted_list->head;
    }

    while (cursor->value != 0U) {
        BootLoaderCacheEntry *entry = (BootLoaderCacheEntry *)(uintptr_t)cursor->value;

        cursor->value = entry->next_sorted_addr;
        if ((entry->flags & BOOT_CACHE_FLAG_NO_MOVE) == 0U &&
            (heap->free_head_addr + (u32)sizeof(BootLoaderHeapBlock)) < entry->data_ptr) {
            u32 new_addr;

            Boot_FreeHeapData(entry->data_ptr);
            new_addr = CoreTable_Get_0028(heap_raw, (s32)entry->size);
            if (new_addr < entry->data_ptr) {
                AnimPose_Get_0095(new_addr, entry->data_ptr, (s32)entry->size);
                entry->data_ptr = new_addr;
                ListHead_Remove(sorted_list, entry);
                CoreList_Get_0002(&relocated_list, (s32)(uintptr_t)entry);
            }
            if (compact_all == 0) {
                break;
            }
        }
    }

    relocated = (BootLoaderCacheEntry *)(uintptr_t)relocated_list.head;
    while (relocated != NULL) {
        BootLoaderCacheEntry *next_relocated = (BootLoaderCacheEntry *)(uintptr_t)relocated->next_sorted_addr;
        BootLoaderCacheEntry *scan = (BootLoaderCacheEntry *)(uintptr_t)sorted_list->head;

        CoreList_Get_0005(&relocated_list);
        while (scan != NULL) {
            if (relocated->data_ptr < scan->data_ptr) {
                CoreList_Get_0003(sorted_list, (s32)(uintptr_t)scan, (s32)(uintptr_t)relocated);
                break;
            }
            scan = (BootLoaderCacheEntry *)(uintptr_t)scan->next_sorted_addr;
        }
        if (scan == NULL) {
            CoreList_Get_0002(sorted_list, (s32)(uintptr_t)relocated);
        }
        relocated->flags |= BOOT_CACHE_FLAG_SORTED;
        relocated = next_relocated;
    }

    return NULL;
}

s32 Boot_Update_0002(void) {
    /*
     * Assembly reads $a1 as a u32 lookup key (with unused $a0 stripped);
     * game_api.h declares (void) with no callers in the binary.
     */
    return (s32)(uintptr_t)Boot_LookupAndPinByKey(0U);
}

s32 Boot_Update_0003(
    s32 unused_ctx,
    s32 rom_addr,
    s32 size,
    s32 alloc_flags,
    s32 callback_arg,
    s32 callback_fn,
    void *debug_name,
    s32 sync_load
) {
    BootLoaderSubNode *sub_node;
    void *force_sync_raw = gBootState_0039;
    const BootLoaderWordSlot *force_sync = force_sync_raw;
    void *active_list_raw = gBootState_0037;
    SwarmListHeader *active_list = active_list_raw;
    void *pending_list_raw = &gBootState_0038;
    SwarmListHeader *pending_list = pending_list_raw;
    s32 do_sync;
    u32 effective_flags;
    BootLoaderCacheEntry *entry;
    u32 req_size = (u32)size;

    (void)unused_ctx;
    (void)debug_name;

    Boot_LockCache();

    sub_node = Boot_HashLookup((u32)rom_addr);
    if (sub_node != NULL && req_size >= sub_node->size) {
        entry = (BootLoaderCacheEntry *)(uintptr_t)sub_node->entry_addr;
        Boot_TouchAndPinEntry(entry);
        Boot_UnlockCache();
        return (s32)(uintptr_t)entry;
    }

    do_sync = sync_load | (s32)force_sync->value;
    if (do_sync == 0) {
        BootLoaderSubNode *pending = (BootLoaderSubNode *)(uintptr_t)pending_list->head;

        while (pending != NULL) {
            if (pending->key_id == (u32)rom_addr && pending->size >= req_size) {
                Boot_UnlockCache();
                return 0;
            }
            pending = (BootLoaderSubNode *)(uintptr_t)pending->prev_addr;
        }
    }

    sub_node = (BootLoaderSubNode *)(uintptr_t)(u32)Boot_Update_0050(alloc_flags);
    if (sub_node == NULL) {
        Boot_UnlockCache();
        return 0;
    }

    effective_flags = (callback_fn != 0)
        ? (((u32)alloc_flags & 0x1CU) | BOOT_CACHE_FLAG_RNC)
        : (u32)alloc_flags;

    sub_node->alt_entry_addr = 0U;
    entry = (BootLoaderCacheEntry *)(uintptr_t)(u32)CoreTable_Update_0040((s32)effective_flags);
    if (entry != NULL) {
        u32 data_addr;

        Boot_PinEntry(entry);
        data_addr = (u32)Boot_Update_0042(req_size, (s32)((effective_flags >> 5) & 1U), (s32)effective_flags);
        entry->data_ptr = data_addr;
        if (data_addr != 0U) {
            entry->size = req_size;
            entry->flags |= effective_flags;
            Boot_Update_0043(entry);
        } else {
            Boot_ReleaseEntryPin(entry);
            Boot_Update_0040(entry);
            entry = NULL;
        }
    }

    sub_node->entry_addr = (u32)(uintptr_t)entry;
    if (entry == NULL) {
        Boot_Update_0049(sub_node);
        Boot_UnlockCache();
        return 0;
    }

    if ((req_size & 1U) != 0U) {
        req_size++;
    }
    sub_node->key_id = (u32)rom_addr;
    sub_node->size = req_size;
    sub_node->callback_fn_addr = (u32)callback_fn;
    sub_node->alloc_flags = (u32)alloc_flags;
    sub_node->callback_arg = (u32)callback_arg;

    ListHead_Remove(active_list, sub_node);
    CoreList_Get_0002(pending_list, (s32)(uintptr_t)sub_node);

    if (do_sync != 0) {
        BootLoaderSubNode *resolved;

        if (callback_fn != 0) {
            sub_node->flags |= BOOT_SUBNODE_FLAG_SYNC_TASK;
        }
        Boot_UnlockCache();

        CoreTable_Update_0019(&gCoreState_0039, rom_addr, req_size, (s32)entry->data_ptr);
        if (callback_fn != 0) {
            CoreTable_Update_0014(&gCoreState_0040, sub_node);
        }

        Boot_LockCache();
        if (callback_fn != 0) {
            sub_node->flags &= ~BOOT_SUBNODE_FLAG_SYNC_TASK;
        }
        resolved = (BootLoaderSubNode *)(uintptr_t)(u32)Boot_Update_0006((s32)(uintptr_t)sub_node, 0);
        if (resolved != NULL && resolved != sub_node) {
            Boot_PinEntry((BootLoaderCacheEntry *)(uintptr_t)resolved->entry_addr);
        }
        Boot_UnlockCache();
        return (resolved != NULL) ? (s32)resolved->entry_addr : 0;
    }

    sub_node->flags |= BOOT_SUBNODE_FLAG_DMA_WAIT;
    if (callback_fn != 0) {
        sub_node->flags |= BOOT_SUBNODE_FLAG_ASYNC_CB;
    }
    Boot_UnlockCache();

    CoreTable_Update_0020(
        &gCoreState_0039,
        rom_addr,
        req_size,
        (s32)entry->data_ptr,
        (s32)(uintptr_t)&gCoreState_0053,
        (s32)(uintptr_t)sub_node,
        0
    );
    return 0;
}

s32 Boot_Update_0004(
    s32 unused_ctx,
    s32 key,
    s32 entry1_addr,
    s32 entry2_addr,
    s32 alloc_flags,
    void *callback_arg,
    void *callback_fn,
    void *debug_name,
    s32 sync_run
) {
    BootLoaderSubNode *sub_node;
    void *force_sync_raw = gBootState_0039;
    const BootLoaderWordSlot *force_sync = force_sync_raw;
    void *active_list_raw = gBootState_0037;
    SwarmListHeader *active_list = active_list_raw;
    void *pending_list_raw = &gBootState_0038;
    SwarmListHeader *pending_list = pending_list_raw;
    BootLoaderSubNode *pending;
    s32 do_sync;
    s32 already_pending = 0;
    BootLoaderCacheEntry *entry1 = (BootLoaderCacheEntry *)(uintptr_t)(u32)entry1_addr;
    BootLoaderCacheEntry *entry2 = (BootLoaderCacheEntry *)(uintptr_t)(u32)entry2_addr;

    (void)unused_ctx;
    (void)debug_name;

    Boot_LockCache();

    sub_node = Boot_HashLookup((u32)key);
    if (sub_node != NULL) {
        BootLoaderCacheEntry *entry = (BootLoaderCacheEntry *)(uintptr_t)sub_node->entry_addr;

        Boot_TouchAndPinEntry(entry);
        Boot_UnlockCache();
        return (s32)(uintptr_t)entry;
    }

    do_sync = sync_run | (s32)force_sync->value;
    pending = (BootLoaderSubNode *)(uintptr_t)pending_list->head;
    while (pending != NULL) {
        if (pending->key_id == (u32)key) {
            already_pending = 1;
            break;
        }
        pending = (BootLoaderSubNode *)(uintptr_t)pending->prev_addr;
    }

    if (already_pending == 0) {
        sub_node = (BootLoaderSubNode *)(uintptr_t)(u32)Boot_Update_0050(alloc_flags);
        if (sub_node != NULL) {
            sub_node->key_id = (u32)key;
            sub_node->size = 0U;
            sub_node->callback_arg = (u32)(uintptr_t)callback_arg;
            sub_node->alloc_flags = (u32)alloc_flags;
            sub_node->entry_addr = (u32)entry1_addr;
            sub_node->alt_entry_addr = (u32)entry2_addr;
            sub_node->callback_fn_addr = (u32)(uintptr_t)callback_fn;

            if (entry1 != NULL) {
                Boot_PinEntry(entry1);
            }
            if (entry2 != NULL) {
                Boot_PinEntry(entry2);
            }

            ListHead_Remove(active_list, sub_node);
            CoreList_Get_0002(pending_list, (s32)(uintptr_t)sub_node);
            Boot_UnlockCache();

            if (do_sync != 0) {
                BootLoaderSubNode *resolved;

                sub_node->flags &= ~BOOT_SUBNODE_FLAG_ASYNC_CB;
                CoreTable_Update_0014(&gCoreState_0040, sub_node);

                Boot_LockCache();
                resolved = (BootLoaderSubNode *)(uintptr_t)(u32)Boot_Update_0006((s32)(uintptr_t)sub_node, 0);
                Boot_UnlockCache();
                return (resolved != NULL) ? (s32)resolved->entry_addr : 0;
            }

            if (CoreTable_Update_0015(
                    (s32)(uintptr_t)&gCoreState_0040,
                    sub_node,
                    (s32)(uintptr_t)&gCoreState_0053) == 0) {
                Boot_LockCache();
                Boot_ReleaseEntryPin(entry1);
                Boot_ReleaseEntryPin(entry2);
                ListHead_Remove(pending_list, sub_node);
                CoreList_Get_0001(active_list, (s32)(uintptr_t)sub_node);
                Boot_Update_0049(sub_node);
                Boot_UnlockCache();
                return 0;
            }
            return 0;
        }
    }

    Boot_UnlockCache();
    return 0;
}

void Boot_Update_0005(void) {
    void *active_list_raw = gBootState_0037;
    void *pending_list_raw = &gBootState_0038;
    SwarmListHeader *pending_list = pending_list_raw;

    for (;;) {
        void *msg_raw = NULL;
        uintptr_t msg_val;
        BootLoaderSubNode *sub_node;
        s32 flags;

        osRecvMesg(&gCoreState_0053, &msg_raw, BOOT_OS_MESG_BLOCK_FLAG);
        msg_val = (uintptr_t)msg_raw;
        if (msg_val < 2U) {
            Boot_LockCache();
            Boot_Update_0051((s32)msg_val);
            Boot_UnlockCache();
            continue;
        }

        sub_node = msg_raw;
        flags = sub_node->flags & ~BOOT_SUBNODE_FLAG_DMA_WAIT;
        sub_node->flags = flags;

        if ((flags & BOOT_SUBNODE_FLAG_POST_TASK) != 0) {
            sub_node->flags = flags & ~BOOT_SUBNODE_FLAG_POST_TASK;
            if (CoreTable_Update_0015(
                    (s32)(uintptr_t)&gCoreState_0040,
                    sub_node,
                    (s32)(uintptr_t)&gCoreState_0053) == 0) {
                BootLoaderCacheEntry *entry;

                Boot_LockCache();
                ListHead_Remove(pending_list, sub_node);
                CoreList_Get_0001(active_list_raw, (s32)(uintptr_t)sub_node);

                entry = (BootLoaderCacheEntry *)(uintptr_t)sub_node->entry_addr;
                entry->flags &= ~BOOT_CACHE_FLAG_ACTIVE;
                while (entry->ref_count != 0U) {
                    Boot_ReleaseEntryPin(entry);
                }
                if ((entry->flags & BOOT_CACHE_FLAG_KEEP_MASK) == 0U) {
                    Boot_Update_0047(entry);
                    Boot_FreeHeapData(entry->data_ptr);
                    Boot_Update_0040(entry);
                }
                Boot_Update_0049(sub_node);
                Boot_UnlockCache();
            }
            continue;
        }

        sub_node->flags = flags & ~BOOT_SUBNODE_FLAG_SYNC_TASK;
        Boot_LockCache();
        Boot_Update_0006((s32)(uintptr_t)sub_node, 1);
        Boot_UnlockCache();
    }
}

s32 Boot_Update_0006(s32 sub_node_addr, s32 release_pin) {
    BootLoaderSubNode *sub_node = (BootLoaderSubNode *)(uintptr_t)(u32)sub_node_addr;
    void *active_list_raw = gBootState_0037;
    void *pending_list_raw = &gBootState_0038;
    SwarmListHeader *pending_list = pending_list_raw;
    BootLoaderSubNode *existing;
    BootLoaderCacheEntry *entry;

    ListHead_Remove(pending_list, sub_node);
    CoreList_Get_0001(active_list_raw, (s32)(uintptr_t)sub_node);

    if (sub_node->entry_addr == 0U) {
        Boot_Update_0049(sub_node);
        return 0;
    }

    existing = Boot_HashLookup(sub_node->key_id);
    if (existing != NULL) {
        if ((s32)existing->size < (s32)sub_node->size) {
            BootLoaderCacheEntry *old_entry = (BootLoaderCacheEntry *)(uintptr_t)existing->entry_addr;

            CoreTable_Get_0034(existing->key_id);
            old_entry->sub_node_addr = 0U;
            if ((old_entry->flags & BOOT_CACHE_FLAG_KEEP_MASK) == 0U) {
                Boot_EvictEntryDirect(old_entry);
            }
            Boot_Update_0049(existing);
        } else {
            Boot_EvictEntryDirect((BootLoaderCacheEntry *)(uintptr_t)sub_node->entry_addr);
            Boot_Update_0049(sub_node);
            return (s32)(uintptr_t)existing;
        }
    }

    CoreTable_Get_0033(sub_node->key_id, (s32)(uintptr_t)sub_node);
    entry = (BootLoaderCacheEntry *)(uintptr_t)sub_node->entry_addr;
    entry->sub_node_addr = (u32)(uintptr_t)sub_node;
    if (release_pin != 0) {
        Boot_ReleaseEntryPin(entry);
    }
    return (s32)(uintptr_t)sub_node;
}
