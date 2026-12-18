/* Scene registry world-entry updates, packed table lookups, and effect range dispatch. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/scene_reg_world_updates.h"

#define RENDER_SET_WORLD_TYPE_A  3
#define RENDER_SET_WORLD_TYPE_B  0xD
#define RENDER_SET_INVALID_INDEX 0xFFFFU

void RenderSet_Update_0056(void *registry_raw) {
    RenderSetRegistry *registry = registry_raw;
    s32 entry_count = registry->world_entry_count;
    s32 i;

    for (i = 0; i < entry_count; i++) {
        RenderSetWorldEntry *entry = &registry->world_entries[i];
        s32 entry_type = entry->desc->entry_type;

        /* Entry types 3 and 0x0D clear their grid bit via WorldGrid_Update_0013. */
        if (entry_type == RENDER_SET_WORLD_TYPE_A || entry_type == RENDER_SET_WORLD_TYPE_B) {
            WorldGrid_Update_0013(registry, entry, 0U);
        }
    }
}

void RenderSet_Update_0057(void *registry_raw) {
    RenderSetRegistry *registry = registry_raw;
    s32 i;

    for (i = 0; i < registry->pose_entry_count; i++) {
        AnimPose_Update_0071(registry->pose_entries[i]);
    }
}

s32 RenderSet_Get_0058(void *registry_raw, s16 index) {
    RenderSetRegistry *registry = registry_raw;
    RenderSetPackedTable *table = registry->packed_table_84;
    void *entry = &table->data[(s32)index * table->stride];

    return (s32)(uintptr_t)entry;
}

void RenderSet_Update_0059(
    void *registry_raw,
    s32 fx_pool,
    u32 lookup_key,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    f32 param_a,
    f32 param_b
) {
    RenderSetRegistry *registry = registry_raw;
    RenderSetKeyTable *key_table = registry->key_table_88;
    s32 start_idx;
    s32 end_idx;

    if (AnimPose_Get_0099((s32)(uintptr_t)key_table->keys, key_table->count, lookup_key, &start_idx, &end_idx) != 0) {
        s32 idx;

        for (idx = start_idx; idx <= end_idx; idx++) {
            RenderSetPackedTable *table = registry->packed_table_8c;
            void *entry = &table->data[idx * table->stride];

            ActorFx_Update_0102(fx_pool, entry, pos_x, pos_y, pos_z, param_a, param_b, 0);
        }
    }
}

s32 RenderSet_Update_0060(void *registry_raw, u16 index) {
    RenderSetRegistry *registry = registry_raw;
    void *entry;

    if (index == RENDER_SET_INVALID_INDEX) {
        return 0;
    }

    entry = SwarmOffsetTable_GetEntry(registry->offset_table_64, (s32)index);
    return (s32)(uintptr_t)entry;
}

s32 RenderSet_Update_0061(void *registry_raw, s32 filter_id, s32 filter_type) {
    RenderSetRegistry *registry = registry_raw;
    SwarmOffsetTable *table = registry->offset_table_64;
    s32 count = (s32)table->count;
    s32 i;

    for (i = 0; i < count; i++) {
        RenderSetTableEntry *entry = SwarmOffsetTable_GetEntry(table, i);

        if (filter_id != -1 && entry->object_id_00 != filter_id) {
            continue;
        }
        if (filter_type == -1 || (s32)entry->variant_id_0c == filter_type) {
            return (s32)(uintptr_t)entry;
        }
    }

    return 0;
}
