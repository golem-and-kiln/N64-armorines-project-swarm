/* Floor/ceiling polygon normals, ground height queries, edge angles, and scene surface flag toggles. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/floor_ceiling_normals.h"

static s32 ActorFx_FloatToBits(f32 value) {
    s32 bits = 0;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static ActorFxSceneEntry *ActorFx_LookupSceneEntry(void *poly_raw) {
    void *entry_raw = RenderSet_Update_0012(&gSceneRegistry, poly_raw);
    ActorFxSceneEntry *entry = entry_raw;

    return entry;
}

static void ActorFx_SetSceneFlag44(void *poly_raw, u32 flag_mask, s32 enable) {
    ActorFxSceneEntry *entry = ActorFx_LookupSceneEntry(poly_raw);

    if (entry != NULL) {
        if (enable != 0) {
            entry->flags_44 |= flag_mask;
        } else {
            entry->flags_44 &= ~flag_mask;
        }
    }
}

static void ActorFx_EnsureFloorNormalCached(const ActorFxSurfacePoly *poly) {
    void *cache_raw = kActorTable_0044;
    ActorFxPolyCache *cached_poly = cache_raw;
    void *normal_raw = gActorState_0065;
    Vec3f *cached_normal = normal_raw;

    if (poly != cached_poly->poly) {
        Vec3f edge_a;
        Vec3f edge_b;

        Math_Calc_0007(&edge_a, poly->verts[1], poly->verts[0]);
        Math_Calc_0007(&edge_b, poly->verts[2], poly->verts[1]);
        Math_Calc_0010(cached_normal, &edge_a, &edge_b);
        cached_poly->poly = poly;
    }
}

static f32 ActorFx_ComputeEdgeAngleXZ(const ActorFxSurfacePoly *poly, s32 edge_idx) {
    const ActorFxSurfaceVertex *v_curr = poly->verts[edge_idx];
    const ActorFxSurfaceVertex *v_next = poly->verts[(edge_idx + 1) % ACTOR_FX_POLY_EDGE_COUNT];
    f32 dx = v_next->x - v_curr->x;
    f32 dz = v_next->z - v_curr->z;
    f32 len = sqrtf((dx * dx) + (dz * dz));
    f32 angle;

    if (len == 0.0f) {
        return 0.0f;
    }

    angle = Math_Calc_0059(dx / len);
    if (dz >= 0.0f) {
        angle = -angle;
    }
    return angle;
}

s32 ActorFx_Update_0026(void * p1, s32 p2) {
    Vec3f *out_normal = p1;
    const ActorFxSurfacePoly *poly = (const ActorFxSurfacePoly *)(uintptr_t)(u32)p2;
    void *cache_raw = kActorTable_0045;
    ActorFxPolyCache *cached_poly = cache_raw;
    void *unit_normal_raw = gActorState_0068;
    Vec3f *cached_unit_normal = unit_normal_raw;
    void *raw_normal_raw = gActorState_0065;
    const Vec3f *cached_raw_normal = raw_normal_raw;

    if (poly == NULL) {
        cached_unit_normal->x = 0.0f;
        cached_unit_normal->y = 1.0f;
        cached_unit_normal->z = 0.0f;
    } else if (poly != cached_poly->poly) {
        ActorFx_EnsureFloorNormalCached(poly);
        *cached_unit_normal = *cached_raw_normal;
        Math_Update_0011(cached_unit_normal);
    }

    *out_normal = *cached_unit_normal;
    cached_poly->poly = poly;
    return (s32)(uintptr_t)out_normal;
}

f32 ActorFx_Update_0027(void * p1, f32 p2, f32 p3) {
    const ActorFxSurfacePoly *poly = p1;
    void *raw_normal_raw = gActorState_0065;
    const Vec3f *cached_normal = raw_normal_raw;
    Vec3f normal;

    if (poly == NULL) {
        return ACTOR_FX_FALLBACK_FLOOR_Y;
    }

    ActorFx_EnsureFloorNormalCached(poly);
    normal = *cached_normal;

    if (normal.y != 0.0f) {
        const ActorFxSurfaceVertex *v0 = poly->verts[0];

        return (((v0->z - p3) * normal.z) + ((v0->x - p2) * normal.x) + (v0->y * normal.y)) / normal.y;
    }

    return (poly->verts[0]->y + poly->verts[1]->y + poly->verts[2]->y) * ACTOR_FX_THIRD;
}

void * ActorFx_Update_0028(void * p1, void * p2) {
    Vec3f *out_normal = p1;
    const ActorFxSurfacePoly *poly = p2;
    void *cache_raw = kActorTable_0042;
    ActorFxPolyCache *cached_poly = cache_raw;
    void *normal_raw = gActorState_0061;
    Vec3f *cached_normal = normal_raw;

    if (poly == NULL) {
        cached_normal->x = 0.0f;
        cached_normal->y = -1.0f;
        cached_normal->z = 0.0f;
    } else if (poly != cached_poly->poly) {
        const ActorFxSurfaceVertex *v0 = poly->verts[0];
        const ActorFxSurfaceVertex *v1 = poly->verts[1];
        const ActorFxSurfaceVertex *v2 = poly->verts[2];
        Vec3f edge_a;
        Vec3f edge_b;

        edge_a.x = v1->x - v0->x;
        edge_a.y = v1->ceil_y - v0->ceil_y;
        edge_a.z = v1->z - v0->z;

        edge_b.x = v2->x - v1->x;
        edge_b.y = v2->ceil_y - v1->ceil_y;
        edge_b.z = v2->z - v1->z;

        Math_Calc_0010(cached_normal, &edge_b, &edge_a);
    }

    *out_normal = *cached_normal;
    cached_poly->poly = poly;
    return p1;
}

void * ActorFx_Update_0029(void * p1) {
    const ActorFxSceneEntry *entry = ActorFx_LookupSceneEntry(p1);
    u32 prop_byte = (entry != NULL) ? (u32)entry->surface_prop_58 : 0U;
    ActorFxFlagResult *result = (ActorFxFlagResult *)(uintptr_t)prop_byte;

    return result;
}

void * ActorFx_Update_0030(void * p1) {
    const ActorFxSceneEntry *entry = ActorFx_LookupSceneEntry(p1);
    u32 prop_byte = (entry != NULL) ? (u32)entry->alt_surface_prop_59 : 0U;
    ActorFxFlagResult *result = (ActorFxFlagResult *)(uintptr_t)prop_byte;

    return result;
}

s32 ActorFx_Update_0031(void * p1, void * p2, void * p3, void * p4) {
    const ActorFxSurfacePoly *poly = p1;
    const Vec3f *start_pos = p2;
    const Vec3f *end_pos = p3;
    f32 *out_t = p4;
    void *poly_cache_raw = kActorTable_0046;
    ActorFxPolyCache *cached_poly = poly_cache_raw;
    void *entry_cache_raw = kActorTable_0047;
    ActorFxSceneCache *cached_entry = entry_cache_raw;
    const ActorFxSceneEntry *entry;
    f32 start_y;
    f32 dy;
    f32 t;

    if ((poly == NULL) || ((poly->flags & ACTOR_FX_POLY_FLAG_WALL) == 0U)) {
        return 0;
    }

    if (poly != cached_poly->poly) {
        cached_entry->entry = ActorFx_LookupSceneEntry(p1);
        cached_poly->poly = poly;
    }

    entry = cached_entry->entry;
    if (entry == NULL) {
        return 0;
    }

    start_y = start_pos->y;
    dy = end_pos->y - start_y;
    if (dy == 0.0f) {
        return 0;
    }

    t = (entry->plane_y - start_y) / dy;
    *out_t = t;
    if ((t > 0.0f) && (t < 1.0f)) {
        return 1;
    }
    return 0;
}

f32 ActorFx_Update_0032(void * p1, s32 p2) {
    const ActorFxSurfacePoly *poly = p1;

    return ActorFx_ComputeEdgeAngleXZ(poly, p2);
}

s32 ActorFx_Update_0033(s32 p1, s32 p2, s32 p3) {
    Vec3f *out_dir = (Vec3f *)(uintptr_t)(u32)p1;
    const ActorFxSurfacePoly *poly = (const ActorFxSurfacePoly *)(uintptr_t)(u32)p2;
    f32 angle = ActorFx_ComputeEdgeAngleXZ(poly, p3);
    Matrix4f rot_mtx;
    Vec3f forward;
    Vec3f rotated;

    Math_Update_0040(&rot_mtx, ActorFx_FloatToBits(angle));
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 1.0f;
    Math_Calc_0022(&rot_mtx, &forward, &rotated);
    *out_dir = rotated;
    return p1;
}

f32 ActorFx_Update_0034(void * p1) {
    const ActorFxSurfacePoly *poly = p1;
    void *cache_raw = kActorTable_0044;
    ActorFxPolyCache *cached_poly = cache_raw;
    void *normal_raw = gActorState_0065;
    Vec3f *cached_normal = normal_raw;
    Vec3f normal;
    f32 horiz_len;
    f32 angle;

    if (ActorFx_Update_0016(p1) == 0) {
        return 0.0f;
    }

    if (poly == NULL) {
        cached_normal->x = 0.0f;
        cached_normal->y = 1.0f;
        cached_normal->z = 0.0f;
        gActorState_0066 = 1.0f;
        gActorState_0067 = 0;
        cached_poly->poly = NULL;
    } else {
        ActorFx_EnsureFloorNormalCached(poly);
    }

    normal = *cached_normal;
    horiz_len = sqrtf((normal.x * normal.x) + (normal.z * normal.z));
    if (horiz_len == 0.0f) {
        return 0.0f;
    }

    angle = Math_Calc_0059(normal.z / horiz_len);
    if (normal.x <= 0.0f) {
        angle = -angle;
    }
    return angle;
}

void ActorFx_Update_0035(void * p1) {
    const ActorFxSurfacePoly *poly = p1;

    if ((poly != NULL) && ((poly->flags & ACTOR_FX_POLY_FLAG_TRIGGER) != 0U)) {
        ActorFx_Update_0045(p1, poly->material_id);
    }
}

void ActorFx_Update_0036(void * p1) {
    const ActorFxSurfacePoly *poly = p1;

    if ((poly != NULL) && ((poly->flags & ACTOR_FX_POLY_FLAG_TRIGGER) != 0U)) {
        ActorFx_Update_0046(p1, poly->material_id);
    }
}

void ActorFx_Update_0037(void * p1) {
    ActorFxSurfacePoly *poly = p1;
    ActorFxSceneEntry *entry;
    s32 i;

    if (poly == NULL) {
        return;
    }

    if ((poly->flags & ACTOR_FX_POLY_FLAG_WALL) == 0U) {
        u16 material_id = poly->material_id;

        poly->flags |= ACTOR_FX_POLY_FLAG_WALL;
        for (i = 0; i < ACTOR_FX_POLY_EDGE_COUNT; i++) {
            if (poly->neighbors[i] != NULL) {
                ActorFx_Update_0060(poly->neighbors[i], material_id);
            }
        }
    }

    entry = ActorFx_LookupSceneEntry(p1);
    if (entry != NULL) {
        entry->flags_44 |= ACTOR_FX_SCENE_FLAG44_ACTIVE;
    }
}

void ActorFx_Update_0038(void * p1) {
    ActorFxSurfacePoly *poly = p1;
    ActorFxSceneEntry *entry;
    s32 i;

    if (poly == NULL) {
        return;
    }

    if ((poly->flags & ACTOR_FX_POLY_FLAG_WALL) != 0U) {
        poly->flags &= (u16)~ACTOR_FX_POLY_FLAG_WALL;
        for (i = 0; i < ACTOR_FX_POLY_EDGE_COUNT; i++) {
            if (poly->neighbors[i] != NULL) {
                ActorFx_Update_0061(poly->neighbors[i]);
            }
        }
    }

    entry = ActorFx_LookupSceneEntry(p1);
    if (entry != NULL) {
        entry->surface_prop_58 = 0U;
        entry->flags_44 &= ~ACTOR_FX_SCENE_FLAG44_ACTIVE;
    }
}

void ActorFx_Update_0039(void * p1) {
    ActorFx_SetSceneFlag44(p1, ACTOR_FX_SCENE_FLAG44_00080000, 1);
}

void ActorFx_Update_0040(void * p1) {
    ActorFx_SetSceneFlag44(p1, ACTOR_FX_SCENE_FLAG44_00080000, 0);
}

void ActorFx_Update_0041(void * p1) {
    const ActorFxSurfacePoly *poly = p1;

    ActorFx_SetSceneFlag44(p1, ACTOR_FX_SCENE_FLAG44_00004000, 1);
    if (poly != NULL) {
        ActorFx_Update_0047(p1, poly->material_id);
    }
}
