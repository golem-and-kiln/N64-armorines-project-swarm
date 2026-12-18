/* Surface polygon orientation quaternions, slope/containment queries, floor lookup, flood traversal, and mesh unpacking. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/surface_poly_orientation.h"

static void *ActorFx_AddrToPtr(u32 addr) {
    void *ptr = NULL;
    uintptr_t raw_addr = (uintptr_t)addr;

    memcpy(&ptr, &raw_addr, sizeof(ptr));
    return ptr;
}

static ActorFxPolyCallback ActorFx_AddrToCallback(u32 addr) {
    ActorFxPolyCallback callback = NULL;
    uintptr_t raw_addr = (uintptr_t)addr;

    memcpy(&callback, &raw_addr, sizeof(callback));
    return callback;
}

static f32 ActorFx_Min3f(f32 a, f32 b, f32 c) {
    f32 best = (b <= a) ? b : a;

    return (c <= best) ? c : best;
}

static f32 ActorFx_Max3f(f32 a, f32 b, f32 c) {
    f32 best = (a <= b) ? b : a;

    return (best <= c) ? c : best;
}

static void ActorFx_UpdateRawFloorNormal(const ActorFxSurfacePoly *poly) {
    void *cache_raw = kActorTable_0044;
    ActorFxPolyCache *raw_cache = cache_raw;
    void *normal_raw = gActorState_0065;
    Vec3f *cached_raw_normal = normal_raw;

    if (poly == NULL) {
        cached_raw_normal->x = 0.0f;
        cached_raw_normal->y = 1.0f;
        cached_raw_normal->z = 0.0f;
    } else if (poly != raw_cache->poly) {
        Vec3f edge_a;
        Vec3f edge_b;

        Math_Calc_0007(&edge_a, poly->verts[1], poly->verts[0]);
        Math_Calc_0007(&edge_b, poly->verts[2], poly->verts[1]);
        Math_Calc_0010(cached_raw_normal, &edge_a, &edge_b);
    }

    raw_cache->poly = poly;
}

static void ActorFx_UpdateUnitFloorNormal(const ActorFxSurfacePoly *poly) {
    void *unit_cache_raw = kActorTable_0045;
    ActorFxPolyCache *unit_cache = unit_cache_raw;
    void *unit_normal_raw = gActorState_0068;
    Vec3f *cached_unit_normal = unit_normal_raw;
    void *raw_normal_raw = gActorState_0065;
    const Vec3f *cached_raw_normal = raw_normal_raw;

    if (poly == NULL) {
        cached_unit_normal->x = 0.0f;
        cached_unit_normal->y = 1.0f;
        cached_unit_normal->z = 0.0f;
    } else if (poly != unit_cache->poly) {
        ActorFx_UpdateRawFloorNormal(poly);
        *cached_unit_normal = *cached_raw_normal;
        Math_Update_0011(cached_unit_normal);
    }

    unit_cache->poly = poly;
}

static void ActorFx_BuildQuatFromUpToNormal(Quat4f *out_quat, const Vec3f *target_normal) {
    Vec3f normal = *target_normal;
    Vec3f world_up;
    Vec3f axis;
    Quat4f result;
    f32 axis_len;

    world_up.x = 0.0f;
    world_up.y = 1.0f;
    world_up.z = 0.0f;

    Math_Calc_0010(&axis, &world_up, &normal);
    axis_len = sqrtf((axis.x * axis.x) + (axis.y * axis.y) + (axis.z * axis.z));

    if (axis_len == 0.0f) {
        result.x = 0.0f;
        result.y = 0.0f;
        result.z = 0.0f;
        result.w = 1.0f;
    } else {
        f32 dot;
        f32 half_angle;
        f32 sin_half;

        Math_Calc_0008(&axis, &axis, 1.0f / axis_len);
        dot = (world_up.x * normal.x) + (world_up.y * normal.y) + (world_up.z * normal.z);
        half_angle = Math_Calc_0059(dot) * 0.5f;
        sin_half = sinf(half_angle);
        gMathFloat_0003 = sin_half;

        result.x = axis.x * sin_half;
        result.y = axis.y * sin_half;
        result.z = axis.z * sin_half;
        result.w = cosf(half_angle);
    }

    *out_quat = result;
}

static f32 ActorFx_ComputeEdgeAngleXZ(const ActorFxSurfacePoly *poly, s32 edge_idx) {
    const ActorFxSurfaceVertex *vert_curr = poly->verts[edge_idx];
    const ActorFxSurfaceVertex *vert_next = poly->verts[(edge_idx + 1) % ACTOR_FX_POLY_VERT_COUNT];
    f32 delta_x = vert_next->x - vert_curr->x;
    f32 delta_z = vert_next->z - vert_curr->z;
    f32 edge_len = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
    f32 angle;

    if (edge_len == 0.0f) {
        return 0.0f;
    }

    angle = Math_Calc_0059(delta_x / edge_len);
    if (delta_z >= 0.0f) {
        angle = -angle;
    }
    return angle;
}

static void ActorFx_ComputePolyBoundsXZ(ActorFxBounds2D *out_bounds, const ActorFxSurfacePoly *poly) {
    const ActorFxSurfaceVertex *v0 = poly->verts[0];
    const ActorFxSurfaceVertex *v1 = poly->verts[1];
    const ActorFxSurfaceVertex *v2 = poly->verts[2];

    out_bounds->min_x = ActorFx_Min3f(v0->x, v1->x, v2->x);
    out_bounds->max_x = ActorFx_Max3f(v0->x, v1->x, v2->x);
    out_bounds->min_z = ActorFx_Min3f(v0->z, v1->z, v2->z);
    out_bounds->max_z = ActorFx_Max3f(v0->z, v1->z, v2->z);
}

static void ActorFx_ComputePolyCentroid(Vec3f *out_centroid, const ActorFxSurfacePoly *poly) {
    Vec3f mid_01;
    Vec3f mid_12;
    Vec3f mid_20;
    Vec3f sum;

    Math_Calc_0006(&mid_01, poly->verts[0], poly->verts[1]);
    Math_Calc_0008(&mid_01, &mid_01, 0.5f);

    Math_Calc_0006(&mid_12, poly->verts[1], poly->verts[2]);
    Math_Calc_0008(&mid_12, &mid_12, 0.5f);

    Math_Calc_0006(&mid_20, poly->verts[2], poly->verts[0]);
    Math_Calc_0008(&mid_20, &mid_20, 0.5f);

    Math_Calc_0006(&sum, &mid_01, &mid_12);
    Math_Calc_0006(&sum, &sum, &mid_20);
    Math_Calc_0008(out_centroid, &sum, ACTOR_FX_THIRD);
}

static s32 ActorFx_IsPointInsidePolyXZ(const ActorFxSurfacePoly *poly, f32 pos_x, f32 pos_z) {
    s32 edge_idx;

    if (poly == NULL) {
        return 1;
    }

    for (edge_idx = 0; edge_idx < ACTOR_FX_POLY_VERT_COUNT; edge_idx++) {
        const ActorFxSurfaceVertex *vert_curr = poly->verts[edge_idx];
        const ActorFxSurfaceVertex *vert_next = poly->verts[(edge_idx + 1) % ACTOR_FX_POLY_VERT_COUNT];
        f32 cross = ((vert_next->z - vert_curr->z) * (pos_x - vert_curr->x)) +
                    ((vert_curr->x - vert_next->x) * (pos_z - vert_curr->z));

        if (cross < 0.0f) {
            return 0;
        }
    }

    return 1;
}

s32 ActorFx_Update_0013(void *out_quat_raw, s32 poly_addr) {
    Quat4f *out_quat = out_quat_raw;
    void *poly_raw = ActorFx_AddrToPtr((u32)poly_addr);
    const ActorFxSurfacePoly *poly = poly_raw;
    void *unit_normal_raw = gActorState_0068;
    const Vec3f *cached_unit_normal = unit_normal_raw;

    ActorFx_UpdateUnitFloorNormal(poly);
    ActorFx_BuildQuatFromUpToNormal(out_quat, cached_unit_normal);
    return (s32)(uintptr_t)out_quat;
}

s32 ActorFx_Update_0014(void *out_quat_raw, s32 poly_addr) {
    Quat4f *out_quat = out_quat_raw;
    void *poly_raw = ActorFx_AddrToPtr((u32)poly_addr);
    Vec3f ceiling_normal;

    ActorFx_Update_0006(&ceiling_normal, poly_raw);
    ActorFx_BuildQuatFromUpToNormal(out_quat, &ceiling_normal);
    return (s32)(uintptr_t)out_quat;
}

s32 ActorFx_Update_0015(s32 out_quat_addr, s32 poly_addr, s32 edge_idx) {
    void *out_quat_raw = ActorFx_AddrToPtr((u32)out_quat_addr);
    Quat4f *out_quat = out_quat_raw;
    void *poly_raw = ActorFx_AddrToPtr((u32)poly_addr);
    const ActorFxSurfacePoly *poly = poly_raw;
    Quat4f yaw_quat;
    Quat4f pitch_quat;
    Quat4f combined_quat;
    f32 edge_yaw;
    f32 sin_yaw;
    f32 sin_pitch;

    edge_yaw = ActorFx_ComputeEdgeAngleXZ(poly, edge_idx);
    sin_yaw = sinf(edge_yaw * 0.5f);
    gMathFloat_0003 = sin_yaw;

    yaw_quat.x = 0.0f;
    yaw_quat.y = sin_yaw;
    yaw_quat.z = 0.0f;
    yaw_quat.w = cosf(edge_yaw * 0.5f);

    sin_pitch = sinf(ACTOR_FX_EDGE_HALF_ANGLE_X);
    gMathFloat_0003 = sin_pitch;

    pitch_quat.x = sin_pitch;
    pitch_quat.y = 0.0f;
    pitch_quat.z = 0.0f;
    pitch_quat.w = cosf(ACTOR_FX_EDGE_HALF_ANGLE_X);

    Math_Calc_0052(&combined_quat, &pitch_quat, &yaw_quat);
    *out_quat = combined_quat;
    return (s32)(uintptr_t)out_quat;
}

s32 ActorFx_Update_0016(void *poly_raw) {
    const ActorFxSurfacePoly *poly = poly_raw;
    void *unit_normal_raw = gActorState_0068;
    const Vec3f *cached_unit_normal = unit_normal_raw;
    u16 flags;

    if (poly == NULL) {
        return 0;
    }

    flags = poly->flags;
    if ((flags & ACTOR_FX_POLY_FLAG_SLOPE_CHECK) == 0U) {
        return (s32)(flags & ACTOR_FX_POLY_FLAG_STEEP_BASE);
    }

    ActorFx_UpdateUnitFloorNormal(poly);
    return (cached_unit_normal->y <= ACTOR_FX_SLOPE_DOT_THRESHOLD) ? 1 : 0;
}

f32 ActorFx_Update_0017(void *poly_raw) {
    const ActorFxSurfacePoly *poly = poly_raw;
    ActorFxBounds2D padded_bounds;
    f32 max_floor_y;
    s32 edge_idx;

    max_floor_y = ActorFx_Max3f(poly->verts[0]->y, poly->verts[1]->y, poly->verts[2]->y);
    ActorFx_ComputePolyBoundsXZ(&padded_bounds, poly);

    padded_bounds.min_x = (f32)((f64)padded_bounds.min_x - ACTOR_FX_NEIGHBOR_BOUNDS_PAD);
    padded_bounds.max_x = (f32)((f64)padded_bounds.max_x + ACTOR_FX_NEIGHBOR_BOUNDS_PAD);
    padded_bounds.min_z = (f32)((f64)padded_bounds.min_z - ACTOR_FX_NEIGHBOR_BOUNDS_PAD);
    padded_bounds.max_z = (f32)((f64)padded_bounds.max_z + ACTOR_FX_NEIGHBOR_BOUNDS_PAD);

    for (edge_idx = 0; edge_idx < ACTOR_FX_POLY_VERT_COUNT; edge_idx++) {
        ActorFxSurfacePoly *neighbor = poly->neighbors[edge_idx];

        if ((neighbor != NULL) && (ActorFx_Update_0016(neighbor) != 0)) {
            ActorFxBounds2D neighbor_bounds;

            ActorFx_ComputePolyBoundsXZ(&neighbor_bounds, neighbor);
            if ((neighbor_bounds.max_x < padded_bounds.max_x) &&
                (padded_bounds.min_x < neighbor_bounds.min_x) &&
                (neighbor_bounds.max_z < padded_bounds.max_z) &&
                (padded_bounds.min_z < neighbor_bounds.min_z)) {
                f32 neighbor_max_y = ActorFx_Max3f(
                    neighbor->verts[0]->y,
                    neighbor->verts[1]->y,
                    neighbor->verts[2]->y);

                if (neighbor_max_y >= max_floor_y) {
                    max_floor_y = neighbor_max_y;
                }
            }
        }
    }

    return max_floor_y;
}

void *ActorFx_Update_0018(void *exclude_poly_raw, f32 pos_x, f32 pos_y, f32 pos_z) {
    const ActorFxSurfacePoly *exclude_poly = exclude_poly_raw;
    void *world_flag_raw = kWorldTable_0030;
    const ActorFxWorldFlag *world_flag = world_flag_raw;
    void *registry_raw = gSceneRegistry;
    const ActorFxSceneRegistry *registry = registry_raw;
    void *poly_sec_raw;
    ActorFxPolySection *poly_sec;
    void *cell_sec_raw;
    const ActorFxCellSection *cell_sec;
    ActorFxSurfacePoly *best_poly = NULL;
    f32 best_drop = 0.0f;
    u32 poly_cursor = 0U;
    s32 cell_idx;

    if (world_flag->active == 0) {
        return NULL;
    }

    poly_sec_raw = SwarmOffsetTable_GetEntry(registry->collision_table, ACTOR_FX_COLLISION_POLYS_IDX);
    poly_sec = poly_sec_raw;
    cell_sec_raw = SwarmOffsetTable_GetEntry(registry->collision_table, ACTOR_FX_COLLISION_CELLS_IDX);
    cell_sec = cell_sec_raw;

    for (cell_idx = 0; cell_idx < cell_sec->count; cell_idx++) {
        const ActorFxSectorCell *cell = &cell_sec->cells[cell_idx];

        if ((cell->min_x <= pos_x) && (pos_x <= cell->max_x) &&
            (cell->min_z <= pos_z) && (pos_z <= cell->max_z)) {
            u32 local_idx;

            for (local_idx = 0U; local_idx < cell->poly_count; local_idx++, poly_cursor++) {
                ActorFxSurfacePoly *candidate = &poly_sec->polys[poly_cursor];

                if ((ActorFx_IsPointInsidePolyXZ(candidate, pos_x, pos_z) != 0) &&
                    (candidate != exclude_poly)) {
                    f32 floor_y;

                    if (candidate == NULL) {
                        floor_y = ACTOR_FX_FALLBACK_FLOOR_Y;
                    } else {
                        void *raw_normal_raw = gActorState_0065;
                        const Vec3f *cached_raw_normal = raw_normal_raw;
                        Vec3f normal;

                        ActorFx_UpdateRawFloorNormal(candidate);
                        normal = *cached_raw_normal;

                        if (normal.y == 0.0f) {
                            floor_y = (candidate->verts[0]->y +
                                       candidate->verts[1]->y +
                                       candidate->verts[2]->y) * ACTOR_FX_THIRD;
                        } else {
                            const ActorFxSurfaceVertex *v0 = candidate->verts[0];

                            floor_y = (((v0->z - pos_z) * normal.z) +
                                       ((v0->x - pos_x) * normal.x) +
                                       (v0->y * normal.y)) / normal.y;
                        }
                    }

                    if (floor_y <= pos_y) {
                        f32 drop = pos_y - floor_y;

                        if ((best_poly == NULL) || (drop < best_drop)) {
                            best_poly = candidate;
                            best_drop = drop;
                        }
                    }
                }
            }
        } else {
            poly_cursor += cell->poly_count;
        }
    }

    return best_poly;
}

f32 ActorFx_Update_0019(void *poly_a_raw, void *poly_b_raw) {
    const ActorFxSurfacePoly *poly_a = poly_a_raw;
    const ActorFxSurfacePoly *poly_b = poly_b_raw;
    Vec3f centroid_a;
    Vec3f centroid_b;
    Vec3f delta;

    ActorFx_ComputePolyCentroid(&centroid_a, poly_a);
    ActorFx_ComputePolyCentroid(&centroid_b, poly_b);
    Math_Calc_0007(&delta, &centroid_a, &centroid_b);

    return sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
}

s32 ActorFx_Update_0020(s32 start_poly_addr, s32 predicate_addr, s32 visitor_addr) {
    void *start_poly_raw = ActorFx_AddrToPtr((u32)start_poly_addr);
    ActorFxSurfacePoly *start_poly = start_poly_raw;
    ActorFxPolyCallback predicate_fn = ActorFx_AddrToCallback((u32)predicate_addr);
    s32 result = 0;
    s32 edge_idx;

    gActorState_0071 = (u32)predicate_addr;
    gActorState_0072 = (u32)visitor_addr;

    if ((predicate_fn != NULL) && (predicate_fn(start_poly) != 0)) {
        ActorFxSurfacePoly *active_poly = start_poly;

        if ((uintptr_t)&active_poly >= (uintptr_t)&gRenderState_0020) {
            ActorFxPolyCallback visitor_fn = ActorFx_AddrToCallback(gActorState_0072);
            s32 visit_status = 0;

            if (visitor_fn != NULL) {
                visit_status = visitor_fn(start_poly);
            }

            active_poly->flags = (u16)(active_poly->flags | ACTOR_FX_POLY_FLAG_VISITED);

            if (visit_status == 0) {
                for (edge_idx = 0; (edge_idx < ACTOR_FX_POLY_VERT_COUNT) && (visit_status == 0); edge_idx++) {
                    ActorFxSurfacePoly *neighbor = active_poly->neighbors[edge_idx];

                    if ((neighbor != NULL) && ((neighbor->flags & ACTOR_FX_POLY_FLAG_VISITED) == 0U)) {
                        ActorFxPolyCallback active_pred = ActorFx_AddrToCallback(gActorState_0071);
                        s32 pass = (active_pred != NULL) ? active_pred(neighbor) : 1;

                        if (pass != 0) {
                            visit_status = ActorFx_Update_0062(neighbor);
                        }
                    }
                }
            }

            result = visit_status;
        }
    }

    start_poly->flags = (u16)(start_poly->flags & (u16)~ACTOR_FX_POLY_FLAG_VISITED);

    for (edge_idx = 0; edge_idx < ACTOR_FX_POLY_VERT_COUNT; edge_idx++) {
        ActorFxSurfacePoly *neighbor = start_poly->neighbors[edge_idx];

        if ((neighbor != NULL) && ((neighbor->flags & ACTOR_FX_POLY_FLAG_VISITED) != 0U)) {
            ActorFx_Update_0050(neighbor);
        }
    }

    return result;
}

void ActorFx_Calc_0021(void *out_bounds_raw, s32 point_count, void *points_raw) {
    BBox3f *out_bounds = out_bounds_raw;
    const Vec3f *points = points_raw;
    s32 point_idx;

    if (point_count == 0) {
        return;
    }

    out_bounds->min = points[0];
    out_bounds->max = points[0];

    for (point_idx = 1; point_idx < point_count; point_idx++) {
        const Vec3f *point = &points[point_idx];

        if (point->x < out_bounds->min.x) {
            out_bounds->min.x = point->x;
        }
        if (point->y < out_bounds->min.y) {
            out_bounds->min.y = point->y;
        }
        if (point->z < out_bounds->min.z) {
            out_bounds->min.z = point->z;
        }
        if (point->x > out_bounds->max.x) {
            out_bounds->max.x = point->x;
        }
        if (point->y > out_bounds->max.y) {
            out_bounds->max.y = point->y;
        }
        if (point->z > out_bounds->max.z) {
            out_bounds->max.z = point->z;
        }
    }
}

void ActorFx_Calc_0022(void *vertex_raw) {
    ActorFxRawSurfaceVertex *vertex = vertex_raw;
    f32 x = (f32)vertex->coords[0].raw_int * ACTOR_FX_WORLD_UNIT_SCALE;
    f32 y = (f32)vertex->coords[1].raw_int * ACTOR_FX_WORLD_UNIT_SCALE;
    f32 z = (f32)vertex->coords[2].raw_int * ACTOR_FX_WORLD_UNIT_SCALE;
    f32 ceil_y = (f32)vertex->coords[3].raw_int * ACTOR_FX_WORLD_UNIT_SCALE;

    vertex->coords[0].coord = x;
    vertex->coords[1].coord = y;
    vertex->coords[2].coord = z;
    vertex->coords[3].coord = ceil_y;
}

void ActorFx_Get_0023(void *dst_poly_raw, void *src_poly_raw, void *verts_base_raw, s32 vert_count, void *polys_base_raw, s32 poly_count) {
    ActorFxSurfacePoly *dst_poly = dst_poly_raw;
    const ActorFxPackedPoly *src_poly = src_poly_raw;
    ActorFxSurfaceVertex *verts_base = verts_base_raw;
    ActorFxSurfacePoly *polys_base = polys_base_raw;
    s32 edge_idx;

    (void)vert_count;
    (void)poly_count;

    dst_poly->material_id = src_poly->material_id;
    dst_poly->flags = src_poly->flags;
    dst_poly->mask_1c = src_poly->mask_10;

    for (edge_idx = 0; edge_idx < ACTOR_FX_POLY_VERT_COUNT; edge_idx++) {
        u16 neighbor_idx = src_poly->neighbor_indices[edge_idx];

        dst_poly->verts[edge_idx] = &verts_base[src_poly->vert_indices[edge_idx]];
        if ((neighbor_idx == ACTOR_FX_POLY_NEIGHBOR_NONE) || (polys_base == NULL)) {
            dst_poly->neighbors[edge_idx] = NULL;
        } else {
            dst_poly->neighbors[edge_idx] = &polys_base[neighbor_idx];
        }
    }
}

s32 ActorFx_Calc_0024(void *poly_raw, f32 pos_x, f32 pos_z) {
    const ActorFxSurfacePoly *poly = poly_raw;

    return ActorFx_IsPointInsidePolyXZ(poly, pos_x, pos_z);
}

s32 ActorFx_Update_0025(void *out_normal_raw, void *poly_raw) {
    Vec3f *out_normal = out_normal_raw;
    const ActorFxSurfacePoly *poly = poly_raw;
    void *raw_normal_raw = gActorState_0065;
    const Vec3f *cached_raw_normal = raw_normal_raw;

    ActorFx_UpdateRawFloorNormal(poly);
    *out_normal = *cached_raw_normal;
    return (s32)(uintptr_t)out_normal;
}
