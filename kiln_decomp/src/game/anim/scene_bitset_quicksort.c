/* Scene bitset queries, nibble-image scaling, level-transition commit, actor range checks, and hybrid quicksort/selection sort. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/scene_bitset_quicksort.h"

#define ANIM_NIBBLE_SLOT_COUNT 0x100
#define ANIM_NIBBLE_MAX        0x0F

#define ANIM_ACTOR_ACTIVE_TYPE 1U
#define ANIM_ACTOR_KIND_1      1
#define ANIM_ACTOR_KIND_7      7
#define ANIM_ACTOR_KIND_13     0x0D

#define ANIM_SUBTYPE_CB        0xCBU
#define ANIM_SUBTYPE_D5        0xD5U
#define ANIM_SUBTYPE_D6        0xD6U
#define ANIM_SUBTYPE_DF        0xDFU
#define ANIM_SUBTYPE_E9        0xE9U
#define ANIM_SUBTYPE_F3        0xF3U
#define ANIM_STATE_SUPPRESS    0x3E

#define ANIM_DIST_SQ_FAR_LIMIT 6553600.0f
#define ANIM_DIST_SQ_XZ_LIMIT  262144.0f

#define ANIM_QSORT_STACK_DEPTH  30
#define ANIM_QSORT_SMALL_CUTOFF 9U

static s32 Anim_QuerySceneBitset(void *scene_raw, s32 group_index, s32 sub_index, s32 bit_index) {
    AnimSceneRegistry *scene = scene_raw;
    SwarmOffsetTable *root_table;
    SwarmOffsetTable *group_table;
    SwarmOffsetTable *entry_table;
    const u8 *bitset_bytes;
    s32 byte_index;
    u32 bit_mask;

    root_table = SwarmOffsetTable_GetEntry(scene->table_6c, 0);
    group_table = SwarmOffsetTable_GetEntry(root_table, group_index);
    entry_table = SwarmOffsetTable_GetEntry(group_table, sub_index);
    (void)SwarmOffsetTable_GetEntry(entry_table, 0);
    (void)SwarmOffsetTable_GetEntrySize(entry_table, 1);
    bitset_bytes = SwarmOffsetTable_GetEntry(entry_table, 1);

    bit_mask = 1U << ((u32)bit_index & 7U);
    byte_index = bit_index / 8;
    return (((u32)bitset_bytes[byte_index] & bit_mask) != 0U) ? 1 : 0;
}

s32 Anim_Update_0017(void *scene_raw, s32 group_index, s32 bit_index) {
    return Anim_QuerySceneBitset(scene_raw, group_index, 0, bit_index);
}

s32 Anim_Update_0018(void *scene_raw, s32 group_index, s32 bit_index) {
    return Anim_QuerySceneBitset(scene_raw, group_index, 1, bit_index);
}

s32 Anim_Update_0019(void *scene_raw, s32 group_index, s32 bit_index) {
    return Anim_QuerySceneBitset(scene_raw, group_index, 2, bit_index);
}

s32 Anim_Update_0020(void *scene_raw, s32 byte_offset) {
    AnimSceneRegistry *scene = scene_raw;
    SwarmOffsetTable *entry_table;
    u8 *data_bytes;

    entry_table = SwarmOffsetTable_GetEntry(scene->table_6c, 1);
    (void)SwarmOffsetTable_GetEntry(entry_table, 0);
    data_bytes = SwarmOffsetTable_GetEntry(entry_table, 1);
    return (s32)(uintptr_t)(data_bytes + byte_offset);
}

void Anim_Get_0021(void *lhs_raw, void *rhs_raw) {
    AnimSortEntry *lhs = lhs_raw;
    AnimSortEntry *rhs = rhs_raw;
    AnimSortEntry saved = *lhs;

    *lhs = *rhs;
    *rhs = saved;
}

s32 Anim_Calc_0022(void *lhs_raw, void *rhs_raw) {
    const AnimSortEntry *lhs = lhs_raw;
    const AnimSortEntry *rhs = rhs_raw;

    if (lhs->key < rhs->key) {
        return -1;
    }
    return 1;
}

s32 Anim_Calc_0023(void *lhs_raw, void *rhs_raw) {
    const AnimSortEntry *lhs = lhs_raw;
    const AnimSortEntry *rhs = rhs_raw;

    if (rhs->key < lhs->key) {
        return -1;
    }
    return 1;
}

void Anim_Update_0024(void *unused_ctx, void *palette_table, f32 scale) {
    s32 slot_idx;

    (void)unused_ctx;

    for (slot_idx = 0; slot_idx < ANIM_NIBBLE_SLOT_COUNT; slot_idx++) {
        void *block_raw = NULL;
        u8 slot_flag = 0;
        AnimNibbleImageBlock *block;
        u16 group_idx;

        Ai_Get_0024(palette_table, slot_idx, &block_raw, &slot_flag);
        if (block_raw == NULL) {
            continue;
        }

        block = block_raw;
        {
            void *sub_raw = block->first_sub;

            for (group_idx = 0; group_idx < block->group_count; group_idx++) {
                u16 sub_idx;

                for (sub_idx = 0; sub_idx < block->sub_count; sub_idx++) {
                    AnimNibbleImageSubBlock *sub = sub_raw;
                    u32 nibble_bytes = ((u32)(sub->width * sub->height)) >> 1;
                    u32 byte_idx;

                    for (byte_idx = 0; byte_idx < nibble_bytes; byte_idx++) {
                        u8 packed = sub->packed_nibbles[byte_idx];
                        s32 hi = (s32)((f32)(packed >> 4) * scale);
                        s32 lo = (s32)((f32)(packed & ANIM_NIBBLE_MAX) * scale);

                        if (hi > ANIM_NIBBLE_MAX) {
                            hi = ANIM_NIBBLE_MAX;
                        }
                        if (lo > ANIM_NIBBLE_MAX) {
                            lo = ANIM_NIBBLE_MAX;
                        }
                        sub->packed_nibbles[byte_idx] = (u8)((hi << 4) | lo);
                    }

                    sub_raw = &sub->packed_nibbles[nibble_bytes];
                }
            }
        }
    }
}

/* Note: In the original binary, Anim_Get_0025 is the loop-tail and epilogue block of Anim_Update_0024. */
s32 Anim_Get_0025(void) {
    return 0;
}

s32 Anim_Update_0026(void *scene_raw) {
    const AnimSceneRegistry *scene = scene_raw;
    s32 region_idx;

    for (region_idx = 0; region_idx < scene->region_count; region_idx++) {
        const AnimSceneSpatialTable *spatial =
            SwarmOffsetTable_GetEntry(*scene->regions[region_idx].table_handle, 2);

        if (spatial->entry_count != 0) {
            return 1;
        }
    }
    return 0;
}

void *Anim_Get_0027(void *scene_raw, s32 index) {
    AnimSceneRegistry *scene = scene_raw;
    AnimPackedTable *table = scene->packed_table_8c;

    return &table->data[index * table->stride];
}

void Anim_Update_0028(void *scene_raw) {
    AnimSceneLevelState *scene = scene_raw;
    s32 pending_id = scene->pending_level_id_1240c;
    s32 resolved_id = 0;

    if (pending_id < 0) {
        resolved_id = ~pending_id;
        scene->pending_level_id_1240c = resolved_id;
        scene->load_active_123f0 = 0;
    } else {
        s32 loaded = LevelLoad_Update_0031(scene_raw, -1, pending_id, &scene->load_entry, 1);

        scene->load_active_123f0 = loaded;
        if (loaded != 0) {
            resolved_id = (s32)scene->load_entry.entry_id_10;
        }
    }

    scene->prev_level_id_12408 = scene->pending_level_id_1240c;
    if (SwarmContext_GetActiveMode() != 0U) {
        CoreCmd_Update_0015();
    }
    LevelLoad_Update_0026(scene_raw, (s32)(s16)resolved_id, scene->load_active_123f0);
}

s32 Anim_Update_0029(void *actor_raw, s32 target_pos_addr) {
    AnimActorInstance *actor = actor_raw;
    void *target_pos_raw = (Vec3f *)(uintptr_t)(u32)target_pos_addr;
    Vec3f delta;
    f32 dist_sq;
    u16 subtype;

    Math_Calc_0007(&delta, &actor->pos, target_pos_raw);
    dist_sq = (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z);

    if (actor->desc->kind != ANIM_ACTOR_KIND_1) {
        return 0;
    }

    subtype = actor->subtype_c4;
    if (subtype == ANIM_SUBTYPE_CB || subtype == ANIM_SUBTYPE_D5 || subtype == ANIM_SUBTYPE_D6 ||
        subtype == ANIM_SUBTYPE_DF || subtype == ANIM_SUBTYPE_E9 || subtype == ANIM_SUBTYPE_F3) {
        return 0;
    }

    if (actor->timer_154 == 0 || actor->state_184 == ANIM_STATE_SUPPRESS) {
        return 0;
    }

    if (dist_sq <= ANIM_DIST_SQ_FAR_LIMIT) {
        return 0;
    }

    return 1;
}

s32 Anim_Update_0030(void *actor_raw, s32 target_pos_addr) {
    AnimActorInstance *actor = actor_raw;
    void *target_pos_raw = (Vec3f *)(uintptr_t)(u32)target_pos_addr;
    s32 desc_kind = actor->desc->kind;

    if (actor->active_type == ANIM_ACTOR_ACTIVE_TYPE &&
        (desc_kind == ANIM_ACTOR_KIND_7 || desc_kind == ANIM_ACTOR_KIND_13)) {
        Vec3f delta;
        f32 dist_xz_sq;

        Math_Calc_0007(&delta, &actor->pos, target_pos_raw);
        dist_xz_sq = (delta.x * delta.x) + (delta.z * delta.z);
        if (ANIM_DIST_SQ_XZ_LIMIT < dist_xz_sq) {
            return 0;
        }
        return 0xFF;
    }

    if (desc_kind == ANIM_ACTOR_KIND_1 && actor->subtype_c4 == ANIM_SUBTYPE_CB) {
        return 0xFF;
    }
    return 0;
}

s32 Anim_Update_0031(void *base_raw, s32 count, s32 elem_size, void *cmp_raw, void *swap_raw) {
    u8 *left_stack[ANIM_QSORT_STACK_DEPTH];
    u8 *right_stack[ANIM_QSORT_STACK_DEPTH];
    AnimSortCompareFn cmp_fn = cmp_raw;
    AnimSortSwapFn swap_fn = swap_raw;
    u8 *left;
    u8 *right;
    s32 stack_top;

    if ((u32)count < 2U || elem_size == 0) {
        return 0;
    }

    stack_top = 0;
    left = base_raw;
    right = left + ((u32)elem_size * ((u32)count - 1U));

    while (stack_top >= 0) {
        u32 span_elems = ((u32)(right - left) / (u32)elem_size) + 1U;
        s32 need_pop = 0;

        if (span_elems < ANIM_QSORT_SMALL_CUTOFF) {
            Anim_Get_0032(left, right, elem_size, cmp_raw, swap_raw);
            need_pop = 1;
        } else {
            u8 *scan_left;
            u8 *scan_right;

            swap_fn(left + ((span_elems >> 1) * (u32)elem_size), left);
            scan_left = left + elem_size;
            scan_right = right + elem_size;

            for (;;) {
                while (scan_left <= right && cmp_fn(scan_left, left) <= 0) {
                    scan_left += elem_size;
                }
                do {
                    scan_right -= elem_size;
                } while (scan_right > left && cmp_fn(scan_right, left) >= 0);

                if (scan_right < scan_left) {
                    break;
                }
                swap_fn(scan_left, scan_right);
                scan_left += elem_size;
            }
            swap_fn(left, scan_right);

            if ((scan_right - (left + 1)) >= (right - scan_left)) {
                if ((left + elem_size) < scan_right) {
                    left_stack[stack_top] = left;
                    right_stack[stack_top] = scan_right - elem_size;
                    stack_top++;
                }
                if (scan_left < right) {
                    left = scan_left;
                } else {
                    need_pop = 1;
                }
            } else {
                if (scan_left < right) {
                    left_stack[stack_top] = scan_left;
                    right_stack[stack_top] = right;
                    stack_top++;
                }
                if ((left + elem_size) < scan_right) {
                    right = scan_right - elem_size;
                } else {
                    need_pop = 1;
                }
            }
        }

        if (need_pop != 0) {
            stack_top--;
            if (stack_top >= 0) {
                left = left_stack[stack_top];
                right = right_stack[stack_top];
            }
        }
    }

    return 0;
}

void Anim_Get_0032(void *left_raw, void *right_raw, s32 elem_size, void *cmp_raw, void *swap_raw) {
    u8 *left = left_raw;
    u8 *right = right_raw;
    AnimSortCompareFn cmp_fn = cmp_raw;
    AnimSortSwapFn swap_fn = swap_raw;

    while (left < right) {
        u8 *max_elem = left;
        u8 *cur = left + elem_size;

        while (cur <= right) {
            if (cmp_fn(cur, max_elem) > 0) {
                max_elem = cur;
            }
            cur += elem_size;
        }
        swap_fn(max_elem, right);
        right -= elem_size;
    }
}
