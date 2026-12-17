/* ROM asset cache locking, lookup, offset-table loading, entry allocation, and release helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "boot/rom_cache_offset_alloc.h"

static void Boot_LockCache(void) {
    u32 int_mask = __osDisableInt();
    s32 lock_count = gCoreState_0058 + 1;

    gCoreState_0058 = lock_count;
    if (lock_count != 1) {
        __osRestoreInt(int_mask);
        osRecvMesg(&gCoreState_0057, NULL, 1);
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
        osSendMesg(&gCoreState_0057, NULL, 1);
    } else {
        __osRestoreInt(int_mask);
    }
}

static void Boot_ReleaseEntryPin(RomCacheEntry *entry) {
    if (entry != NULL) {
        entry->ref_count--;
        if (entry->ref_count == 0) {
            entry->flags &= ~ROM_CACHE_FLAG_PINNED;
        }
    }
}

static RomCacheEntry *Boot_AllocCacheEntry(s32 alloc_size, u32 alloc_flags) {
    s32 entry_addr = CoreTable_Update_0040((s32)alloc_flags);
    RomCacheEntry *entry = (RomCacheEntry *)(uintptr_t)(u32)entry_addr;

    if (entry != NULL) {
        s32 data_addr;

        entry->ref_count++;
        entry->flags |= ROM_CACHE_FLAG_PINNED;
        data_addr = Boot_Update_0042((u32)alloc_size, (s32)((alloc_flags >> 5) & 1U), (s32)alloc_flags);
        if (data_addr != 0) {
            RomCacheDataBlock *data_block = (RomCacheDataBlock *)(uintptr_t)(u32)data_addr;

            entry->data = data_block;
            entry->rom_addr = alloc_size;
            entry->flags |= alloc_flags;
            Boot_Update_0043(entry);
        } else {
            entry->data = NULL;
            Boot_ReleaseEntryPin(entry);
            Boot_Update_0040(entry);
            entry = NULL;
        }
    }
    return entry;
}

void Boot_Update_0023(void *slot_ptr, void *new_entry) {
    RomCacheSlot *slot = slot_ptr;
    RomCacheEntry *replacement = new_entry;

    Boot_LockCache();
    Boot_ReleaseEntryPin(slot->entry);
    Boot_ReleaseEntryPin(slot->alt_entry);
    slot->entry = replacement;
    Boot_UnlockCache();
}

void Boot_Update_0024(u32 key) {
    u32 hash_index;
    RomCacheHashNode *buckets;
    RomCacheHashNode *node;
    RomCacheSlot *matched_slot = NULL;

    Boot_LockCache();
    hash_index = ((key << 5) ^ (key >> 1) ^ (key >> 9) ^ (key >> 17)) & (u32)gCoreState_0041;
    buckets = (RomCacheHashNode *)(uintptr_t)(u32)gCoreState_0042;
    for (node = &buckets[hash_index]; node != NULL; node = node->next) {
        if (node->key == key) {
            matched_slot = node->slot;
            break;
        }
    }
    if (matched_slot != NULL) {
        RomCacheEntry *entry = matched_slot->entry;

        entry->last_used_tick = gCoreState_0060;
        CoreList_Get_0008(gCoreState_0047, (s32)(uintptr_t)entry);
    }
    Boot_UnlockCache();
}

void *Boot_Update_0025(s32 unused_p1, void *out_table, s32 rom_addr, void *debug_name) {
    s32 header_addr = Boot_Update_0003(0, rom_addr, 4, ROM_CACHE_LOAD_TAG, 0, 0, "header", 1);
    RomCacheEntry *header_entry = (RomCacheEntry *)(uintptr_t)(u32)header_addr;
    const RomCacheWordSlot *count_word = header_entry->data;
    s32 entry_count = count_word->value;
    s32 table_bytes;
    s32 table_addr;
    RomCacheEntry *table_entry;
    void **table_out = out_table;

    (void)unused_p1;
    Boot_LockCache();
    Boot_Update_0038(header_entry);
    Boot_UnlockCache();

    table_bytes = ((entry_count * 4) + 0xF) & ~7;
    table_addr = Boot_Update_0003(0, rom_addr, table_bytes, ROM_CACHE_LOAD_TAG, 0, 0, debug_name, 1);
    table_entry = (RomCacheEntry *)(uintptr_t)(u32)table_addr;
    *table_out = table_entry->data;
    return table_entry;
}

s32 Boot_Update_0026(s32 unused_p1, void *table, s32 entry_index, s32 base_addr, s32 callback_arg, s32 callback_fn, void *debug_name) {
    const SwarmOffsetTable *offset_table = table;
    RomCacheDataBlock *base_block = (RomCacheDataBlock *)(uintptr_t)(u32)base_addr;
    u32 entry_size = 0U;
    void *entry_addr = SwarmOffsetTable_GetEntryWithSize(offset_table, base_block, entry_index, &entry_size);

    (void)unused_p1;
    return Boot_Update_0003(
        0,
        (s32)(uintptr_t)entry_addr,
        (s32)entry_size,
        ROM_CACHE_LOAD_TAG,
        callback_arg,
        callback_fn,
        debug_name,
        1
    );
}

void *Boot_Update_0027(void *unused_ctx, void *template_ptr, s32 alloc_size) {
    const RomCacheEntry *template_entry = template_ptr;
    RomCacheEntry *entry;

    (void)unused_ctx;
    Boot_LockCache();
    entry = Boot_AllocCacheEntry(alloc_size, template_entry->alloc_flags);
    Boot_UnlockCache();
    return entry;
}

void *Boot_Update_0028(void *unused_ctx, void *unused_req, u32 alloc_size) {
    RomCacheEntry *entry;

    (void)unused_ctx;
    (void)unused_req;
    Boot_LockCache();
    entry = Boot_AllocCacheEntry((s32)alloc_size, ROM_CACHE_RNC_FLAGS);
    Boot_UnlockCache();
    return entry;
}

void Boot_Step_0029(s32 value) {
    void *raw = gBootState_0039;
    RomCacheWordSlot *slot = raw;

    slot->value = value;
}

s32 Boot_Get_0030(void) {
    void *raw = gBootState_0039;
    const RomCacheWordSlot *slot = raw;

    return slot->value;
}

s32 Boot_Get_0031(void) {
    return gBootState_0036;
}

s32 Boot_Get_0032(void) {
    void *raw = gCoreState_0056;
    const RomCacheWordSlot *slot = raw;

    return slot->value;
}

s32 Boot_Get_0033(void) {
    return gBootState_0034;
}

s32 Boot_Get_0034(void) {
    return gBootState_0034;
}

s32 Boot_Get_0035(void) {
    return gBootState_0034;
}

s32 Boot_Stub_0036(void) {
    return 0;
}

s32 Boot_Update_0037(s32 unused_ctx, s32 rom_addr, s32 alloc_flags, s32 unused_param) {
    (void)unused_ctx;
    (void)unused_param;
    return (s32)(uintptr_t)Boot_AllocCacheEntry(rom_addr, (u32)alloc_flags);
}

void Boot_Update_0038(void *entry_ptr) {
    RomCacheEntry *entry = entry_ptr;

    entry->flags &= ~ROM_CACHE_FLAG_ACTIVE;
    while (entry->ref_count != 0) {
        Boot_ReleaseEntryPin(entry);
    }
    if ((entry->flags & ROM_CACHE_FLAG_KEEP_MASK) == 0U) {
        Boot_Update_0047(entry);
        CoreTable_Get_0030(gCoreState_0038, entry->data);
        Boot_Update_0040(entry);
    }
}
