/* Scene registry bitset masks, reference counts, asset table lookups, and effect range queries. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/scene_reg_refcount_assets.h"

#define RENDER_SET_SECTION_ITEM_BITS    2
#define RENDER_SET_SECTION_ACTOR_BITS   3
#define RENDER_SET_MODE_SKIP_ACTOR_BITS 2
#define RENDER_SET_INVALID_REF_COUNT    0xFFU
#define RENDER_SET_NOT_FOUND_INDEX      0xFFFFFFFFU
#define RENDER_SET_KEY_WORLD_A          5
#define RENDER_SET_KEY_WORLD_B          7
#define RENDER_SET_ALLOC_FLAG_GRAPHICS  4
#define RENDER_SET_ACTOR_SKIP_FX        0x00080000U
#define RENDER_SET_FX_FLAG_DONE         0x0040U

static u8 *RenderSet_GetSectionBitset(const RenderSetRegistry *registry, s32 group_index, s32 section_index) {
    SwarmOffsetTable *root_table = SwarmOffsetTable_GetEntry(registry->offset_table_6c, 0);
    SwarmOffsetTable *group_table = SwarmOffsetTable_GetEntry(root_table, group_index);
    SwarmOffsetTable *bitset_table = SwarmOffsetTable_GetEntry(group_table, section_index);

    (void)SwarmOffsetTable_GetEntry(bitset_table, 0);
    (void)SwarmOffsetTable_GetEntrySize(bitset_table, 1);
    return SwarmOffsetTable_GetEntry(bitset_table, 1);
}

static void RenderSet_SetBit(u8 *bit_bytes, s32 bit_index, s32 enable) {
    u8 mask = (u8)(1U << (u32)(bit_index & 7));
    s32 byte_index = bit_index / 8;

    if (enable != 0) {
        bit_bytes[byte_index] |= mask;
    } else {
        bit_bytes[byte_index] &= (u8)(~mask);
    }
}

static s32 RenderSet_TestBit(const u8 *bit_bytes, s32 bit_index) {
    u8 mask = (u8)(1U << (u32)(bit_index & 7));
    s32 byte_index = bit_index / 8;

    return ((bit_bytes[byte_index] & mask) != 0U) ? 1 : 0;
}

static u8 *RenderSet_GetRefCountTable(const RenderSetRegistry *registry) {
    SwarmOffsetTable *ref_table = SwarmOffsetTable_GetEntry(registry->offset_table_6c, 1);

    (void)SwarmOffsetTable_GetEntry(ref_table, 0);
    return SwarmOffsetTable_GetEntry(ref_table, 1);
}

static void RenderSet_LookupFxRange(
    const u32 *keys,
    s32 key_count,
    RenderSetFxEntry *entries,
    u32 lookup_key,
    void **out_entries,
    u32 *out_count
) {
    s32 start_idx = 0;
    s32 end_idx = 0;

    if (AnimPose_Get_0099((s32)(uintptr_t)keys, key_count, lookup_key, &start_idx, &end_idx) == 0) {
        *out_entries = NULL;
        *out_count = 0U;
        return;
    }

    *out_entries = &entries[start_idx];
    *out_count = (u32)((end_idx - start_idx) + 1);
}

static void RenderSet_TriggerGroupFx(RenderSetFxEntry *entries, s32 count, s32 group_id) {
    s32 i;

    for (i = 0; i < count; i++) {
        if ((s32)entries[i].group_id_10 == group_id) {
            ActorFx_Update_0079(&entries[i]);
        }
    }
}

static s32 RenderSet_AreGroupFxDone(const RenderSetFxEntry *entries, s32 count, s32 group_id) {
    s32 i;

    for (i = 0; i < count; i++) {
        if ((s32)entries[i].group_id_10 == group_id && (entries[i].flags_0e & RENDER_SET_FX_FLAG_DONE) == 0U) {
            return 0;
        }
    }

    return 1;
}

void RenderSet_Update_0024(void *registry_raw, s32 group_index, s32 bit_index, s32 enable) {
    const RenderSetRegistry *registry = registry_raw;
    u8 *bit_bytes = RenderSet_GetSectionBitset(registry, group_index, RENDER_SET_SECTION_ITEM_BITS);

    RenderSet_SetBit(bit_bytes, bit_index, enable);
}

void RenderSet_Update_0025(void *registry_raw, void *entry_raw, s32 enable) {
    const RenderSetRegistry *registry = registry_raw;
    const RenderSetFxEntry *entry = entry_raw;
    u8 *bit_bytes = RenderSet_GetSectionBitset(registry, registry->active_group_123e0, RENDER_SET_SECTION_ITEM_BITS);

    RenderSet_SetBit(bit_bytes, (s32)entry->bit_index_17, enable);
}

s32 RenderSet_Update_0026(void *registry_raw, void *entry_raw) {
    const RenderSetRegistry *registry = registry_raw;
    const RenderSetFxEntry *entry = entry_raw;
    const u8 *bit_bytes = RenderSet_GetSectionBitset(registry, registry->active_group_123e0, RENDER_SET_SECTION_ITEM_BITS);

    return RenderSet_TestBit(bit_bytes, (s32)entry->bit_index_17);
}

u8 RenderSet_Update_0027(void *registry_raw, s32 key_id) {
    const RenderSetRegistry *registry = registry_raw;
    const RenderSetKeyTable *key_table = registry->key_table_90;
    s32 count = key_table->count;
    s32 i;

    for (i = 0; i < count; i++) {
        if ((s32)key_table->keys[i] == key_id) {
            const u8 *ref_counts = RenderSet_GetRefCountTable(registry);

            return ref_counts[i];
        }
    }

    return RENDER_SET_INVALID_REF_COUNT;
}

void RenderSet_Update_0028(void *registry_raw, s32 slot_index) {
    const RenderSetRegistry *registry = registry_raw;
    u8 *ref_counts = RenderSet_GetRefCountTable(registry);

    ref_counts[slot_index]--;
}

s32 RenderSet_Update_0029(void *registry_raw, s32 slot_index) {
    const RenderSetRegistry *registry = registry_raw;
    const u8 *ref_counts = RenderSet_GetRefCountTable(registry);

    return (ref_counts[slot_index] == 0U) ? 1 : 0;
}

void RenderSet_Update_0030(void *registry_raw, void *actor_raw, s32 enable) {
    const RenderSetRegistry *registry = registry_raw;
    const RenderSetWorldActor *actor = actor_raw;
    u8 *bit_bytes;

    if (registry->mode == RENDER_SET_MODE_SKIP_ACTOR_BITS) {
        return;
    }

    bit_bytes = RenderSet_GetSectionBitset(registry, registry->active_group_123e0, RENDER_SET_SECTION_ACTOR_BITS);
    RenderSet_SetBit(bit_bytes, actor->bit_index_294, enable);
}

s32 RenderSet_Update_0031(void *registry_raw, void *actor_raw) {
    const RenderSetRegistry *registry = registry_raw;
    const RenderSetWorldActor *actor = actor_raw;
    const u8 *bit_bytes = RenderSet_GetSectionBitset(registry, registry->active_group_123e0, RENDER_SET_SECTION_ACTOR_BITS);

    return RenderSet_TestBit(bit_bytes, actor->bit_index_294);
}

s32 RenderSet_Update_0032(void *registry_raw, s32 key_id, s32 alloc_flags, s32 sync_load) {
    const RenderSetRegistry *registry = registry_raw;
    const RenderSetKeyTable *key_table = registry->key_table_78;
    u32 entry_index = AnimPose_Get_0098((s32)(uintptr_t)key_table->keys, key_table->count, (u32)key_id);
    u32 entry_size = 0U;
    void *entry_ptr;

    if (entry_index == RENDER_SET_NOT_FOUND_INDEX) {
        return 0;
    }

    entry_ptr = SwarmOffsetTable_GetEntryWithSize(
        registry->offset_table_44,
        registry->base_data_18,
        (s32)entry_index,
        &entry_size
    );

    return Boot_Update_0003(
        0,
        (s32)(uintptr_t)entry_ptr,
        (s32)entry_size,
        alloc_flags,
        0,
        (s32)(uintptr_t)&CoreList_Update_0014,
        "binary block",
        sync_load
    );
}

void *RenderSet_Update_0033(void *registry_raw, s32 key_id, s32 alloc_flags, s32 sync_load) {
    const RenderSetRegistry *registry = registry_raw;
    const RenderSetKeyTable *key_table;
    u32 entry_index;
    uintptr_t callback_addr;
    u32 entry_size = 0U;
    void *entry_ptr;
    s32 handle_addr;
    RenderSetResultHandle *handle;

    if (key_id == 0) {
        return NULL;
    }

    key_table = registry->key_table_7c;
    entry_index = AnimPose_Get_0098((s32)(uintptr_t)key_table->keys, key_table->count, (u32)key_id);
    if (entry_index == RENDER_SET_NOT_FOUND_INDEX) {
        return NULL;
    }

    if (key_id == RENDER_SET_KEY_WORLD_A) {
        callback_addr = (uintptr_t)&WorldGrid_Update_0020;
    } else if (key_id == RENDER_SET_KEY_WORLD_B) {
        callback_addr = (uintptr_t)&WorldGrid_Update_0021;
    } else {
        callback_addr = (uintptr_t)&CoreList_Update_0014;
    }

    entry_ptr = SwarmOffsetTable_GetEntryWithSize(
        registry->offset_table_48,
        registry->base_data_1c,
        (s32)entry_index,
        &entry_size
    );

    handle_addr = Boot_Update_0003(
        0,
        (s32)(uintptr_t)entry_ptr,
        (s32)entry_size,
        alloc_flags | RENDER_SET_ALLOC_FLAG_GRAPHICS,
        (s32)(uintptr_t)registry_raw,
        (s32)callback_addr,
        "graphicset",
        sync_load
    );
    handle = (RenderSetResultHandle *)(uintptr_t)(u32)handle_addr;
    return handle;
}

void RenderSet_Update_0034(void *registry_raw, s32 entry_index, void *out_data_raw, void *out_size_raw) {
    const RenderSetRegistry *registry = registry_raw;
    void **out_data = out_data_raw;
    u32 *out_size = out_size_raw;

    *out_data = SwarmOffsetTable_GetEntryWithSize(
        registry->offset_table_3c,
        registry->base_data_10,
        entry_index,
        out_size
    );
}

s32 RenderSet_Update_0035(void *registry_raw, s32 entry_index) {
    const RenderSetRegistry *registry = registry_raw;
    const SwarmOffsetTable *table = registry->offset_table_40;

    if (entry_index < (s32)table->count) {
        void *entry = CoreTable_Get_0004((s32)(uintptr_t)table, (s32)(uintptr_t)registry->base_data_14, entry_index);

        return (s32)(uintptr_t)entry;
    }

    return 0;
}

void RenderSet_Update_0036(void *registry_raw, void *target_key_raw, void *out_entries_raw, void *out_count_raw) {
    const RenderSetRegistry *registry = registry_raw;
    const u16 *target_key = target_key_raw;
    void **out_entries = out_entries_raw;
    u32 *out_count = out_count_raw;

    RenderSet_LookupFxRange(
        registry->secondary_fx_keys,
        registry->secondary_fx_count,
        registry->secondary_fx_entries,
        (u32)(*target_key),
        out_entries,
        out_count
    );
}

void RenderSet_Update_0037(void *registry_raw, const void *actor_raw, void *out_entries_raw, void *out_count_raw) {
    const RenderSetRegistry *registry = registry_raw;
    const RenderSetWorldActor *actor = actor_raw;
    void **out_entries = out_entries_raw;
    u32 *out_count = out_count_raw;
    s32 entry_index = -1;

    if ((actor->status_flags & RENDER_SET_ACTOR_SKIP_FX) == 0U && registry->world_entry_count > 0) {
        const RenderSetWorldActor *base_entries = registry->world_entries;
        const RenderSetWorldActor *last_entry = &base_entries[registry->world_entry_count - 1];

        if ((uintptr_t)actor >= (uintptr_t)base_entries && (uintptr_t)actor <= (uintptr_t)last_entry) {
            entry_index = (s32)(actor - base_entries);
        }
    }

    if (entry_index == -1) {
        *out_count = 0U;
        return;
    }

    RenderSet_LookupFxRange(
        registry->primary_fx_keys,
        registry->primary_fx_count,
        registry->primary_fx_entries,
        (u32)entry_index,
        out_entries,
        out_count
    );
}

void RenderSet_Update_0038(void *registry_raw, s32 group_id) {
    const RenderSetRegistry *registry = registry_raw;

    RenderSet_TriggerGroupFx(registry->primary_fx_entries, registry->primary_fx_count, group_id);
    RenderSet_TriggerGroupFx(registry->secondary_fx_entries, registry->secondary_fx_count, group_id);
}

s32 RenderSet_Get_0039(void *registry_raw, s32 group_id) {
    const RenderSetRegistry *registry = registry_raw;

    if (RenderSet_AreGroupFxDone(registry->primary_fx_entries, registry->primary_fx_count, group_id) == 0) {
        return 0;
    }

    return RenderSet_AreGroupFxDone(registry->secondary_fx_entries, registry->secondary_fx_count, group_id);
}
