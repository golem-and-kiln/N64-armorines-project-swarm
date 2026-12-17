/* Scene spatial region query collecting bounding-box matching entries. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "math/spatial_region_bbox_query.h"

#define SCENE_QUERY_MAX_REGIONS 128
#define SCENE_QUERY_MAX_RESULTS 64
#define SCENE_SPATIAL_TABLE_INDEX 2
#define SCENE_ENTRY_KEY_WORD_COUNT 16

static s32 Math_BBox3fOverlaps(const BBox3f *query_bounds, const BBox3f *entry_bounds) {
    return (entry_bounds->min.x < query_bounds->max.x) &&
           (query_bounds->min.x < entry_bounds->max.x) &&
           (entry_bounds->min.z < query_bounds->max.z) &&
           (query_bounds->min.z < entry_bounds->max.z) &&
           (entry_bounds->min.y < query_bounds->max.y) &&
           (query_bounds->min.y < entry_bounds->max.y);
}

static u32 Math_ComputeEntryKeySum(const SceneSpatialEntry *entry) {
    u32 sum = 0U;
    s32 i;

    for (i = 0; i < SCENE_ENTRY_KEY_WORD_COUNT; i++) {
        sum += entry->key_words[i];
    }
    return sum;
}

s32 Math_Update_0076(void *p1, s32 p2, void *p3) {
    const BBox3f *query_bounds = p1;
    void *out_entries_raw = (SceneSpatialEntry **)(uintptr_t)(u32)p2;
    SceneSpatialEntry **out_entries = out_entries_raw;
    s32 *out_count = p3;
    void *registry_raw = gSceneRegistry;
    SceneRegistryData *registry = registry_raw;
    SceneRegionSlot *matched_regions[SCENE_QUERY_MAX_REGIONS];
    s32 match_count = 0;
    s32 matched_region_count = 0;
    s32 has_flagged_entry = 0;
    s32 region_idx;

    for (region_idx = 0; region_idx < registry->region_count; region_idx++) {
        SceneRegionSlot *slot = &registry->regions[region_idx];
        const SceneRegionBounds2f *region_bounds = slot->bounds;

        if ((query_bounds->min.x < region_bounds->max_x) &&
            (region_bounds->min_x < query_bounds->max.x) &&
            (query_bounds->min.z < region_bounds->max_z) &&
            (region_bounds->min_z < query_bounds->max.z)) {
            matched_regions[matched_region_count++] = slot;
        }
    }

    if (matched_region_count == 1) {
        void *table_raw = SwarmOffsetTable_GetEntry(*matched_regions[0]->table_handle, SCENE_SPATIAL_TABLE_INDEX);
        SceneSpatialTable *table = table_raw;
        u32 entry_idx;

        for (entry_idx = 0U; entry_idx < table->entry_count; entry_idx++) {
            SceneSpatialEntry *entry = &table->entries[entry_idx];

            if (Math_BBox3fOverlaps(query_bounds, &entry->bounds)) {
                out_entries[match_count] = entry;
                match_count++;
                if (entry->flicker_mode != 0U) {
                    has_flagged_entry = 1;
                }
                if (match_count == SCENE_QUERY_MAX_RESULTS) {
                    *out_count = match_count;
                    return has_flagged_entry;
                }
            }
        }
    } else if (matched_region_count >= 2) {
        u32 entry_hashes[SCENE_QUERY_MAX_RESULTS];

        for (region_idx = 0; region_idx < matched_region_count; region_idx++) {
            void *table_raw = SwarmOffsetTable_GetEntry(*matched_regions[region_idx]->table_handle, SCENE_SPATIAL_TABLE_INDEX);
            SceneSpatialTable *table = table_raw;
            u32 entry_idx;

            for (entry_idx = 0U; entry_idx < table->entry_count; entry_idx++) {
                SceneSpatialEntry *entry = &table->entries[entry_idx];

                if (Math_BBox3fOverlaps(query_bounds, &entry->bounds)) {
                    u32 key_sum = Math_ComputeEntryKeySum(entry);
                    s32 is_duplicate = FALSE;

                    if (region_idx != 0) {
                        s32 prev_idx;

                        for (prev_idx = 0; prev_idx < match_count; prev_idx++) {
                            if (entry_hashes[prev_idx] == key_sum) {
                                is_duplicate = TRUE;
                                break;
                            }
                        }
                    }

                    if (!is_duplicate) {
                        out_entries[match_count] = entry;
                        entry_hashes[match_count] = key_sum;
                        match_count++;
                        if (entry->flicker_mode != 0U) {
                            has_flagged_entry = 1;
                        }
                        if (match_count == SCENE_QUERY_MAX_RESULTS) {
                            *out_count = match_count;
                            return has_flagged_entry;
                        }
                    }
                }
            }
        }
    }

    *out_count = match_count;
    return has_flagged_entry;
}
