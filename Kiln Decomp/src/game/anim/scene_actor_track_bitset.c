/* Scene actor queries, screen fade dispatch, track/waypoint lookups, level name loading, pose range queries, and scene bitset accessors. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/scene_actor_track_bitset.h"

#define ANIM_ACTOR_STRIDE         0x2B0U
#define ANIM_ACTOR_FLAG_INACTIVE  0x80000U
#define ANIM_FADE_MODE_MAX        4
#define ANIM_FADE_ALPHA_SCALE     255.0
#define ANIM_POSE_ENTRY_STRIDE    0x18
#define ANIM_BITSET_GROUP_ENTRY   0
#define ANIM_BITSET_DATA_ENTRY    1
#define ANIM_LEVEL_NAME_ENTRY_IDX 8

static u8 *Anim_GetSceneBitsetBytes(void *scene_raw, s32 use_primary, s32 sub_index, s32 group_index) {
    AnimSceneState *scene = scene_raw;
    SwarmOffsetTable *base_table = (use_primary != 0) ? scene->table_6c : scene->table_70;
    SwarmOffsetTable *root_table = SwarmOffsetTable_GetEntry(base_table, 0);
    SwarmOffsetTable *group_table = SwarmOffsetTable_GetEntry(root_table, group_index);
    SwarmOffsetTable *entry_table = SwarmOffsetTable_GetEntry(group_table, sub_index);

    (void)SwarmOffsetTable_GetEntry(entry_table, ANIM_BITSET_GROUP_ENTRY);
    (void)SwarmOffsetTable_GetEntrySize(entry_table, ANIM_BITSET_DATA_ENTRY);
    return SwarmOffsetTable_GetEntry(entry_table, ANIM_BITSET_DATA_ENTRY);
}

s32 Anim_Get_0001(void *scene_raw, s32 subtype_filter, s32 kind_filter, s32 tag_filter, void *out_actors_raw, s32 max_actors) {
    AnimSceneState *scene = scene_raw;
    void **out_actors = out_actors_raw;
    s32 idx = scene->actor_start_e4;
    s32 end_idx = scene->actor_end_e8;
    s32 match_count = 0;

    if (idx < end_idx) {
        AnimSceneActor *actor = &scene->actors_e0[idx];

        while (match_count < max_actors && idx < end_idx) {
            if ((subtype_filter == -1 || (s32)actor->subtype_c4 == subtype_filter) &&
                (kind_filter == -1 || actor->desc->kind == kind_filter) &&
                (tag_filter == -1 || (s32)actor->desc->tag_0c == tag_filter)) {
                out_actors[match_count] = actor;
                match_count += 1;
            }
            idx += 1;
            actor += 1;
        }
    }
    return match_count;
}

void Anim_Update_0002(void *scene_raw) {
    AnimSceneState *scene = scene_raw;
    s32 fade_mode = scene->fade_mode_123e8;

    if (fade_mode > 0 && fade_mode < ANIM_FADE_MODE_MAX) {
        void *fade_table_raw = kRenderTable_0003;
        const AnimFadeEntry *fade_table = fade_table_raw;
        const AnimFadeEntry *entry = &fade_table[scene->fade_index_123e4];

        if (entry->duration != 0.0f) {
            void *width_raw = kAnimTable_0016;
            void *height_raw = kAnimTable_0017;
            const AnimWordBox *width_box = width_raw;
            const AnimWordBox *height_box = height_raw;
            f64 scaled_alpha = ((f64)scene->fade_alpha_123ec * ANIM_FADE_ALPHA_SCALE) / (f64)entry->duration;
            u8 rgba[4];

            rgba[0] = entry->r;
            rgba[1] = entry->g;
            rgba[2] = entry->b;
            rgba[3] = (u8)(u32)scaled_alpha;
            CoreCmd_Update_0109(gWorldState_0081, rgba, 0, 0, width_box->value, height_box->value);
        }
    }
}

void *Anim_Update_0003(void *scene_raw, u8 track_index) {
    AnimSceneState *scene = scene_raw;
    SwarmOffsetTable *track_table = SwarmOffsetTable_GetEntry(scene->table_68, (s32)track_index);

    return SwarmOffsetTable_GetEntry(track_table, 0);
}

void *Anim_Update_0004(void *scene_raw, u8 track_index, s16 frame_index) {
    AnimSceneState *scene = scene_raw;
    SwarmOffsetTable *track_table = SwarmOffsetTable_GetEntry(scene->table_68, (s32)track_index);
    AnimTrackFrameBlock *frames = SwarmOffsetTable_GetEntry(track_table, 1);

    return &frames->data[(s32)frame_index * frames->stride];
}

s32 Anim_Update_0005(void *scene_raw, s32 track_index, void *target_pos) {
    AnimSceneState *scene = scene_raw;
    SwarmOffsetTable *track_table = SwarmOffsetTable_GetEntry(scene->table_68, track_index);
    AnimTrackWaypointBlock *block = SwarmOffsetTable_GetEntry(track_table, 1);
    s32 best_idx = -1;
    f32 best_dist_sq = 0.0f;
    s32 i;

    for (i = 0; i < block->count; i++) {
        Vec3f delta;
        f32 dist_sq;

        Math_Calc_0007(&delta, target_pos, &block->waypoints[i]);
        dist_sq = (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z);
        if (best_idx < 0 || dist_sq < best_dist_sq) {
            best_idx = i;
            best_dist_sq = dist_sq;
        }
    }
    return best_idx;
}

void Anim_Update_0006(void *scene_raw, s32 level_index, s32 out_name_addr, s32 max_bytes) {
    AnimSceneState *scene = scene_raw;
    s32 rom_addr = (s32)(uintptr_t)CoreTable_Get_0004(scene->table_38, scene->base_0c, level_index);
    void *sub_table = NULL;
    void *index_entry = Boot_Update_0025(0, &sub_table, rom_addr, "level index");
    s32 name_entry_addr = Boot_Update_0026(
        0, sub_table, ANIM_LEVEL_NAME_ENTRY_IDX, rom_addr, (s32)(uintptr_t)scene, 0, "level name"
    );
    AnimCacheDataEntry *name_entry = (AnimCacheDataEntry *)(uintptr_t)(u32)name_entry_addr;
    AnimLevelNameBuf *out_buf = (AnimLevelNameBuf *)(uintptr_t)(u32)out_name_addr;
    s32 copy_len = name_entry->size;

    if (max_bytes < copy_len) {
        copy_len = max_bytes;
    }
    memcpy(out_buf, name_entry->data, (size_t)copy_len);
    Boot_Update_0016(0, name_entry);
    if (scene->current_level_123e0 != level_index) {
        Boot_Update_0016(0, index_entry);
    }
}

void Anim_Step_0007(void *scene_raw) {
    AnimSceneState *scene = scene_raw;

    scene->count_8ec = 0;
    scene->count_af0 = 0;
    scene->obj_count_bf4 = 0;
    scene->count_df8 = 0;
    scene->count_efc = 0;
    scene->count_f84 = 0;
    scene->count_1008 = 0;
    scene->count_104c = 0;
    scene->count_1090 = 0;
    scene->count_1114 = 0;
    scene->count_1198 = 0;
    scene->count_119c = 0;
    scene->region_count_15e0 = 0;
}

void Anim_Update_0008(void *scene_raw) {
    AnimSceneState *scene = scene_raw;
    void *cam_raw = kCameraTable_0008;
    const AnimCameraTick *cam_tick = cam_raw;
    f32 accum = scene->tick_accum_122f0 + cam_tick->delta_time;
    s32 step_flag = (accum > 0.0f) ? 1 : 0;
    s32 i;

    scene->tick_accum_122f0 = accum;
    if (step_flag != 0) {
        scene->tick_accum_122f0 = accum - (f32)((s32)accum + 1);
    }

    for (i = 0; i < scene->obj_count_bf4; i++) {
        WorldObj_Update_0012(scene->obj_list_af4[i], step_flag);
    }
}

s32 Anim_Get_0009(void *scene_raw, void *actor_raw) {
    AnimSceneState *scene = scene_raw;
    AnimSceneActor *actor = actor_raw;
    uintptr_t actor_addr = (uintptr_t)actor_raw;
    uintptr_t base_addr = (uintptr_t)scene->actors_e0;

    if ((actor->flags_e0 & ANIM_ACTOR_FLAG_INACTIVE) != 0U || scene->actor_end_e8 <= 0) {
        return -1;
    }

    if (actor_addr < base_addr) {
        return -1;
    }

    {
        uintptr_t last_addr = base_addr + ((uintptr_t)(scene->actor_end_e8 - 1) * ANIM_ACTOR_STRIDE);

        if (actor_addr > last_addr) {
            return -1;
        }
    }

    return (s32)((actor_addr - base_addr) / ANIM_ACTOR_STRIDE);
}

void Anim_Update_0010(void *scene_raw, s32 use_alt, u32 target_key, void *out_ptr_raw, void *out_count_raw) {
    AnimSceneState *scene = scene_raw;
    s32 *out_ptr = out_ptr_raw;
    s32 *out_count = out_count_raw;
    s32 table_addr;
    s32 entry_count;
    s32 first_idx;
    s32 last_idx;
    s32 base_addr;

    if (use_alt != 0) {
        table_addr = scene->pose_table_alt_12ac;
        entry_count = scene->pose_count_alt_12a4;
    } else {
        table_addr = scene->pose_table_main_12a8;
        entry_count = scene->pose_count_main_12a0;
    }

    if (AnimPose_Get_0099(table_addr, entry_count, target_key, &first_idx, &last_idx) == 0) {
        *out_ptr = 0;
        *out_count = 0;
        return;
    }

    base_addr = (use_alt != 0) ? scene->pose_data_alt_12b4 : scene->pose_data_main_12b0;
    *out_ptr = base_addr + (first_idx * ANIM_POSE_ENTRY_STRIDE);
    *out_count = (last_idx - first_idx) + 1;
}

void Anim_Update_0011(void *scene_raw) {
    AnimSceneState *scene = scene_raw;
    s32 i;

    for (i = 0; i < scene->region_count_15e0; i++) {
        Boot_Update_0015(0, scene->regions[i].table_handle);
    }

    scene->count_8ec = 0;
    scene->obj_count_bf4 = 0;
    scene->count_119c = 0;
    scene->region_count_15e0 = 0;
}

void Anim_Update_0012(void *scene_raw) {
    AnimSceneState *scene = scene_raw;
    Vec3f accum;
    s32 match_count = 0;
    s32 i;

    accum.x = 0.0f;
    accum.y = 0.0f;
    accum.z = 0.0f;

    for (i = 0; i < scene->count_df8; i++) {
        AnimSceneActor *actor = scene->actors_bf8[i];

        if (actor->desc->kind == 1 && AnimPose_Get_0130(actor) != NULL) {
            match_count += 1;
            Math_Calc_0006(&accum, &accum, &actor->pos);
        }
    }

    if (match_count >= 2) {
        f32 denom = (f32)match_count;

        accum.x /= denom;
        accum.z /= denom;
        accum.y /= denom;
    }

    scene->avg_pos_124b8 = accum;
    scene->avg_sector_124c4 = WorldGrid_Update_0018(gSceneRegistry, &accum);
}

void Anim_Update_0013(void *scene_raw, s32 use_primary, s32 sub_index, s32 group_index) {
    (void)Anim_GetSceneBitsetBytes(scene_raw, use_primary, sub_index, group_index);
}

void Anim_Update_0014(void *scene_raw, s32 use_primary, s32 sub_index, s32 group_index, s32 bit_index, s32 set_bit) {
    u8 *bitset = Anim_GetSceneBitsetBytes(scene_raw, use_primary, sub_index, group_index);
    u32 bit_mask = 1U << ((u32)bit_index & 7U);
    s32 byte_index = bit_index / 8;

    if (set_bit != 0) {
        bitset[byte_index] |= (u8)bit_mask;
    } else {
        bitset[byte_index] &= (u8)~bit_mask;
    }
}

s32 Anim_Update_0015(void *scene_raw, s32 use_primary, s32 sub_index, s32 group_index, s32 bit_index) {
    const u8 *bitset = Anim_GetSceneBitsetBytes(scene_raw, use_primary, sub_index, group_index);
    u32 bit_mask = 1U << ((u32)bit_index & 7U);
    s32 byte_index = bit_index / 8;

    return ((bitset[byte_index] & bit_mask) != 0U) ? 1 : 0;
}

s32 Anim_Update_0016(void *scene_raw, s32 group_index, s32 bit_index) {
    const u8 *bitset = Anim_GetSceneBitsetBytes(scene_raw, 0, 0, group_index);
    u32 bit_mask = 1U << ((u32)bit_index & 7U);
    s32 byte_index = bit_index / 8;

    return ((bitset[byte_index] & bit_mask) != 0U) ? 1 : 0;
}
