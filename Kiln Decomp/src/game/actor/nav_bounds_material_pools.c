/* 2D XZ bounds accumulation, nav-poly flood traversal, material descriptor init, bfloat16/RNG helpers, list/pool management, and weighted selection. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/nav_bounds_material_pools.h"

static u32 ActorFx_FloatToBits(f32 value) {
    u32 bits = 0U;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static f32 ActorFx_BitsToFloat(u32 bits) {
    f32 value = 0.0f;

    memcpy(&value, &bits, sizeof(value));
    return value;
}

void ActorFx_Update_0058(void *bounds_raw, s32 count, void *points_raw) {
    ActorFxBounds2D *bounds = bounds_raw;
    Vec3f *points = points_raw;

    if (count != 0) {
        bounds->max_x = points[0].x;
        bounds->min_x = points[0].x;
        bounds->max_z = points[0].z;
        bounds->min_z = points[0].z;
        ActorFx_Calc_0059(bounds, count - 1, &points[1]);
    }
}

void ActorFx_Calc_0059(void *bounds_raw, s32 count, void *points_raw) {
    ActorFxBounds2D *bounds = bounds_raw;
    const Vec3f *points = points_raw;
    s32 i;

    for (i = 0; i < count; i++) {
        if (points[i].x < bounds->min_x) {
            bounds->min_x = points[i].x;
        }
        if (points[i].z < bounds->min_z) {
            bounds->min_z = points[i].z;
        }
        if (points[i].x > bounds->max_x) {
            bounds->max_x = points[i].x;
        }
        if (points[i].z > bounds->max_z) {
            bounds->max_z = points[i].z;
        }
    }
}

void ActorFx_Update_0060(void *poly_raw, u16 material_id) {
    ActorFxPolyNode *poly = poly_raw;
    u16 poly_material = poly->material_id;
    s32 i;

    if ((poly_material != material_id) || ((poly->flags & ACTOR_FX_POLY_FLAG_ACTIVE) != 0U)) {
        return;
    }

    poly->flags |= ACTOR_FX_POLY_FLAG_ACTIVE;
    for (i = 0; i < ACTOR_FX_POLY_EDGE_COUNT; i++) {
        if (poly->neighbors[i] != NULL) {
            ActorFx_Update_0060(poly->neighbors[i], poly_material);
        }
    }
}

void ActorFx_Update_0061(void *poly_raw) {
    ActorFxPolyNode *poly = poly_raw;
    s32 i;

    if ((poly->flags & ACTOR_FX_POLY_FLAG_ACTIVE) == 0U) {
        return;
    }

    poly->flags &= (u16)~ACTOR_FX_POLY_FLAG_ACTIVE;
    for (i = 0; i < ACTOR_FX_POLY_EDGE_COUNT; i++) {
        if (poly->neighbors[i] != NULL) {
            ActorFx_Update_0061(poly->neighbors[i]);
        }
    }
}

s32 ActorFx_Update_0062(void *poly_raw) {
    ActorFxPolyNode *poly = poly_raw;
    s32 result = 0;
    s32 i;

    if ((uintptr_t)&poly_raw < (uintptr_t)&gRenderState_0020) {
        return 0;
    }

    if (gActorState_0072 != 0U) {
        ActorFxPolyVisitFn visit_cb = (ActorFxPolyVisitFn)(uintptr_t)gActorState_0072;

        result = visit_cb(poly_raw);
    }

    poly->flags |= ACTOR_FX_POLY_FLAG_VISITED;
    if (result != 0) {
        return result;
    }

    for (i = 0; (i < ACTOR_FX_POLY_EDGE_COUNT) && (result == 0); i++) {
        ActorFxPolyNode *neighbor = poly->neighbors[i];

        if ((neighbor != NULL) && ((neighbor->flags & ACTOR_FX_POLY_FLAG_VISITED) == 0U)) {
            s32 should_visit = 1;

            if (gActorState_0071 != 0U) {
                ActorFxPolyFilterFn filter_cb = (ActorFxPolyFilterFn)(uintptr_t)gActorState_0071;

                should_visit = filter_cb(neighbor);
            }

            if (should_visit != 0) {
                result = ActorFx_Update_0062(neighbor);
            }
        }
    }

    return result;
}

void ActorFx_Update_0063(void *dst_raw, void *src_raw) {
    ActorFxMaterialDesc *dst = dst_raw;
    const ActorFxMaterialSource *src = src_raw;
    u32 shifted_sort = src->sort_key << 1;
    s32 i;

    dst->flags = src->flags;
    for (i = 0; i < ACTOR_FX_MAT_ATTR_BYTE_COUNT; i++) {
        dst->attr_bytes[i] = src->attr_bytes[i];
    }
    dst->tex_s = src->tex_s;
    dst->tex_t = src->tex_t;

    if ((src->flags & ACTOR_FX_MAT_FLAG_LOW_SORT) != 0U) {
        shifted_sort |= 1U;
    }
    dst->sort_id = shifted_sort;

    if (src->scene_entry_id == -1) {
        dst->tex_data_slot = 0U;
        return;
    }

    Boot_Update_0057(&dst->tex_data_slot, src->scene_entry_id);
}

f32 ActorFx_Update_0064(s32 packed_range) {
    u32 base_half = ((u32)packed_range >> 16) & 0xFFFFU;
    u32 span_half = (u32)packed_range & 0xFFFFU;
    f32 base_val = ActorFx_BitsToFloat(base_half << 16);
    f32 span_val;
    u32 seed_val;
    u32 next_state;
    u32 sample;

    if (span_half == 0U) {
        return base_val;
    }

    span_val = ActorFx_BitsToFloat(span_half << 16);
    if (SwarmSubsystem_GetActiveValue() != 0U) {
        void *seed_raw = kBootTable_0028;
        const ActorFxRngSeedSlot *seed_slot = seed_raw;

        seed_val = seed_slot->value;
    } else {
        seed_val = gMathState_0001;
    }

    next_state = (seed_val * ACTOR_FX_RNG_LCG_MULT) + ACTOR_FX_RNG_LCG_ADD;
    gMathState_0001 = next_state;
    sample = (next_state >> 16) & 0x7FFFU;

    return base_val + ((f32)sample * span_val * ACTOR_FX_RNG_INV_MAX_S16);
}

u16 ActorFx_Get_0065(f32 value) {
    return (u16)(ActorFx_FloatToBits(value) >> 16);
}

f32 ActorFx_Calc_0066(s32 packed_half) {
    return ActorFx_BitsToFloat((u32)packed_half << 16);
}

void ActorFx_Get_0067(void *list_raw) {
    ActorFxList *list = list_raw;

    list->head = NULL;
    list->tail = NULL;
    list->count = 0;
}

void ActorFx_Get_0068(void *list_raw, void *node_raw) {
    ActorFxList *list = list_raw;
    ActorFxListNode *node = node_raw;

    if (list->count == 0) {
        list->head = node;
        list->tail = node;
        node->prev = NULL;
        node->next = NULL;
    } else {
        node->next = NULL;
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
    }

    list->count++;
}

void ActorFx_Get_0069(void *list_raw, void *node_raw) {
    ActorFxList *list = list_raw;
    ActorFxListNode *node = node_raw;

    if (node->next != NULL) {
        node->next->prev = node->prev;
    }
    if (node->prev != NULL) {
        node->prev->next = node->next;
    }
    if (list->head == node) {
        list->head = node->next;
    }
    if (list->tail == node) {
        list->tail = node->prev;
    }

    list->count--;
}

void ActorFx_Get_0070(void *pool_raw, void *items_raw, s32 stride, s32 count) {
    ActorFxPool *pool = pool_raw;
    u8 *cursor = items_raw;
    s32 i;

    ActorFx_Get_0067(&pool->free_list);
    ActorFx_Get_0067(&pool->active_list);

    for (i = 0; i < count; i++) {
        void *node_raw = cursor;
        ActorFxListNode *node = node_raw;

        ActorFx_Get_0068(&pool->free_list, node);
        cursor += stride;
    }
}

s32 ActorFx_Get_0071(s32 pool_addr) {
    ActorFxPool *pool = (ActorFxPool *)(uintptr_t)(u32)pool_addr;
    ActorFxListNode *node = pool->free_list.head;

    if (node != NULL) {
        ActorFx_Get_0069(&pool->free_list, node);
        ActorFx_Get_0068(&pool->active_list, node);
    }

    return (s32)(uintptr_t)node;
}

void ActorFx_Get_0072(void *pool_raw, void *node_raw) {
    ActorFxPool *pool = pool_raw;
    ActorFxListNode *node = node_raw;

    ActorFx_Get_0069(&pool->active_list, node);
    ActorFx_Get_0068(&pool->free_list, node);
}

s16 ActorFx_Update_0073(void *table_raw, s32 unused_param) {
    const ActorFxWeightedEntry *entries = table_raw;
    const ActorFxWeightedEntry *cur = entries;
    s32 total_weight = 0;
    s32 roll;
    s32 accum = 0;

    (void)unused_param;

    while (cur->id != -1) {
        total_weight += cur->weight;
        cur++;
    }

    roll = Math_Update_0056() % total_weight;
    cur = entries;
    while (cur->id != -1) {
        accum += cur->weight;
        if (accum >= roll) {
            break;
        }
        cur++;
    }

    return cur->id;
}
