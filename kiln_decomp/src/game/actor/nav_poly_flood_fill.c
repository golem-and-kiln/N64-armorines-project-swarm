/* Scene surface flag helpers and recursive navigation-polygon flood-fill and centroid utilities. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/nav_poly_flood_fill.h"

#define ACTOR_FX_EDGE_MIDPOINT_SCALE 0.5f
#define ACTOR_FX_CENTROID_SCALE      0.33333334f

static void ActorFx_SetSceneEntryFlag44(s32 entry_ref, u32 flag_mask, s32 enable) {
    ActorFxIndexRef *index_ref = (ActorFxIndexRef *)(uintptr_t)(u32)entry_ref;
    void *entry_raw = RenderSet_Update_0012(&gSceneRegistry, index_ref);
    ActorFxSceneEntry *entry = entry_raw;

    if (entry != NULL) {
        if (enable != 0) {
            entry->flags_44 |= flag_mask;
        } else {
            entry->flags_44 &= ~flag_mask;
        }
    }
}

static void *ActorFx_QuerySceneEntryFlags54(s32 entry_ref, u16 flag_mask) {
    ActorFxIndexRef *index_ref = (ActorFxIndexRef *)(uintptr_t)(u32)entry_ref;
    void *entry_raw = RenderSet_Update_0012(&gSceneRegistry, index_ref);
    const ActorFxSceneEntry *entry = entry_raw;
    ActorFxFlagResult *result = (ActorFxFlagResult *)(uintptr_t)(u32)(entry->flags_54 & flag_mask);

    return result;
}

static void *ActorFx_QuerySceneEntryFlags44(s32 entry_ref, u32 flag_mask) {
    ActorFxIndexRef *index_ref = (ActorFxIndexRef *)(uintptr_t)(u32)entry_ref;
    void *entry_raw = RenderSet_Update_0012(&gSceneRegistry, index_ref);
    const ActorFxSceneEntry *entry = entry_raw;
    ActorFxFlagResult *result = (ActorFxFlagResult *)(uintptr_t)(entry->flags_44 & flag_mask);

    return result;
}

static void ActorFx_FloodUpdatePolyFlag(ActorFxNavPoly *poly, u16 material_id, u16 flag_mask, s32 set_flag) {
    u16 poly_material = poly->material_id;
    s32 i;

    if (poly_material != material_id) {
        return;
    }

    if (set_flag != 0) {
        if ((poly->flags & flag_mask) != 0U) {
            return;
        }
        poly->flags |= flag_mask;
    } else {
        if ((poly->flags & flag_mask) == 0U) {
            return;
        }
        poly->flags &= (u16)~flag_mask;
    }

    for (i = 0; i < ACTOR_FX_POLY_EDGE_COUNT; i++) {
        if (poly->neighbors[i] != NULL) {
            ActorFx_FloodUpdatePolyFlag(poly->neighbors[i], poly_material, flag_mask, set_flag);
        }
    }
}

void ActorFx_Update_0042(s32 entry_ref) {
    ActorFx_SetSceneEntryFlag44(entry_ref, ACTOR_FX_SCENE_FLAG44_00040000, 1);
}

void ActorFx_Update_0043(s32 entry_ref) {
    ActorFx_SetSceneEntryFlag44(entry_ref, ACTOR_FX_SCENE_FLAG44_00040000, 0);
}

f32 ActorFx_Update_0044(void *poly_raw, f32 height) {
    const ActorFxNavPoly *poly = poly_raw;

    if (poly != NULL) {
        ActorFx_Update_0048(poly_raw, height, (s32)poly->material_id);
    }

    return height;
}

void ActorFx_Update_0045(void *poly_raw, u16 material_id) {
    ActorFxNavPoly *poly = poly_raw;

    ActorFx_FloodUpdatePolyFlag(poly, material_id, ACTOR_FX_POLY_FLAG_0004, 1);
}

void ActorFx_Update_0046(void *poly_raw, u16 material_id) {
    ActorFxNavPoly *poly = poly_raw;

    ActorFx_FloodUpdatePolyFlag(poly, material_id, ACTOR_FX_POLY_FLAG_0004, 0);
}

void ActorFx_Update_0047(void *poly_raw, u16 material_id) {
    ActorFxNavPoly *poly = poly_raw;

    ActorFx_FloodUpdatePolyFlag(poly, material_id, ACTOR_FX_POLY_FLAG_4000, 1);
}

void ActorFx_Update_0048(void *poly_raw, f32 height, s32 material_id) {
    ActorFxNavPoly *poly = poly_raw;
    u16 target_material = (u16)((u32)material_id & 0xFFFFU);
    s32 i;

    if (poly->material_id != target_material) {
        return;
    }

    if ((poly->verts[0]->y == height) &&
        (poly->verts[1]->y == height) &&
        (poly->verts[2]->y == height)) {
        return;
    }

    for (i = 0; i < ACTOR_FX_POLY_EDGE_COUNT; i++) {
        poly->verts[i]->y = height;
    }

    for (i = 0; i < ACTOR_FX_POLY_EDGE_COUNT; i++) {
        if (poly->neighbors[i] != NULL) {
            ActorFx_Update_0048(poly->neighbors[i], height, (s32)target_material);
        }
    }
}

void ActorFx_Update_0049(void *poly_raw, void *out_center) {
    const ActorFxNavPoly *poly = poly_raw;
    Vec3f edge_mid_01;
    Vec3f edge_mid_12;
    Vec3f edge_mid_20;

    Math_Calc_0006(&edge_mid_01, poly->verts[0], poly->verts[1]);
    Math_Calc_0008(&edge_mid_01, &edge_mid_01, ACTOR_FX_EDGE_MIDPOINT_SCALE);

    Math_Calc_0006(&edge_mid_12, poly->verts[1], poly->verts[2]);
    Math_Calc_0008(&edge_mid_12, &edge_mid_12, ACTOR_FX_EDGE_MIDPOINT_SCALE);

    Math_Calc_0006(&edge_mid_20, poly->verts[2], poly->verts[0]);
    Math_Calc_0008(&edge_mid_20, &edge_mid_20, ACTOR_FX_EDGE_MIDPOINT_SCALE);

    Math_Calc_0006(out_center, &edge_mid_01, &edge_mid_12);
    Math_Calc_0006(out_center, out_center, &edge_mid_20);
    Math_Calc_0008(out_center, out_center, ACTOR_FX_CENTROID_SCALE);
}

void ActorFx_Update_0050(void *poly_raw) {
    ActorFxNavPoly *poly = poly_raw;
    s32 i;

    poly->flags &= (u16)~ACTOR_FX_POLY_FLAG_VISITED;
    for (i = 0; i < ACTOR_FX_POLY_EDGE_COUNT; i++) {
        ActorFxNavPoly *neighbor = poly->neighbors[i];

        if ((neighbor != NULL) && ((neighbor->flags & ACTOR_FX_POLY_FLAG_VISITED) != 0U)) {
            ActorFx_Update_0050(neighbor);
        }
    }
}

void *ActorFx_Update_0051(s32 entry_ref) {
    return ActorFx_QuerySceneEntryFlags54(entry_ref, ACTOR_FX_SCENE_FLAG54_0080);
}

void *ActorFx_Update_0052(s32 entry_ref) {
    return ActorFx_QuerySceneEntryFlags54(entry_ref, ACTOR_FX_SCENE_FLAG54_0200);
}

void *ActorFx_Update_0053(s32 entry_ref) {
    return ActorFx_QuerySceneEntryFlags54(entry_ref, ACTOR_FX_SCENE_FLAG54_1000);
}

void *ActorFx_Update_0054(s32 entry_ref) {
    return ActorFx_QuerySceneEntryFlags54(entry_ref, ACTOR_FX_SCENE_FLAG54_0400);
}

void *ActorFx_Update_0055(s32 entry_ref) {
    return ActorFx_QuerySceneEntryFlags54(entry_ref, ACTOR_FX_SCENE_FLAG54_0800);
}

void *ActorFx_Update_0056(s32 entry_ref) {
    return ActorFx_QuerySceneEntryFlags44(entry_ref, ACTOR_FX_SCENE_FLAG44_00080000);
}

void *ActorFx_Update_0057(s32 entry_ref) {
    return ActorFx_QuerySceneEntryFlags44(entry_ref, ACTOR_FX_SCENE_FLAG44_00400000);
}
