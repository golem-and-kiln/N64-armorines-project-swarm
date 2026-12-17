/* Box-face quad builders, 2D cylinder checks, world-mesh raycasting, and look-at/box builders. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/box_quad_world_raycast.h"

static void RenderLight_SetQuadFromBox(
    RenderLightQuad *quad,
    const RenderLightBoxCorners *box,
    s32 i0,
    s32 i1,
    s32 i2,
    s32 i3
) {
    Vec3f edge_a;
    Vec3f edge_b;

    quad->verts[0] = box->corners[i0];
    quad->verts[1] = box->corners[i1];
    quad->verts[2] = box->corners[i2];
    quad->verts[3] = box->corners[i3];

    Math_Calc_0007(&edge_a, &quad->verts[1], &quad->verts[0]);
    Math_Calc_0007(&edge_b, &quad->verts[2], &quad->verts[1]);
    Math_Calc_0010(&quad->normal, &edge_a, &edge_b);
}

static u32 RenderLight_ComputeVertOutcode(const Vec3f *view_pos, f32 clip_min_z) {
    u32 outcode = (view_pos->x < 0.0f) ? RENDER_LIGHT_OUTCODE_X_NEG : RENDER_LIGHT_OUTCODE_X_POS;

    if (view_pos->y < 0.0f) {
        outcode |= RENDER_LIGHT_OUTCODE_Y_NEG;
    } else {
        outcode |= RENDER_LIGHT_OUTCODE_Y_POS;
    }

    if (view_pos->z >= 0.0f) {
        outcode |= RENDER_LIGHT_OUTCODE_Z_FRONT;
    } else if (view_pos->z < clip_min_z) {
        outcode |= RENDER_LIGHT_OUTCODE_Z_FAR;
    }

    return outcode;
}

static void RenderLight_TestGbiTri(
    RenderLightMeshQuery *mesh_query,
    RenderLightClipVert *vtx_cache,
    u32 packed_tri,
    s32 double_sided
) {
    u32 idx0 = (packed_tri & 0x00FE0000U) >> 17;
    u32 idx1 = (packed_tri & 0x0000FE00U) >> 9;
    u32 idx2 = (packed_tri & 0x000000FFU) >> 1;
    RenderLightClipVert *tri_verts[3];

    tri_verts[0] = &vtx_cache[idx0];
    tri_verts[1] = &vtx_cache[idx1];
    tri_verts[2] = &vtx_cache[idx2];

    if ((tri_verts[0]->outcode & tri_verts[1]->outcode & tri_verts[2]->outcode) != 0U) {
        return;
    }

    RenderLight_Update_0024(mesh_query, tri_verts);
    if (double_sided != 0) {
        RenderLightClipVert *saved = tri_verts[0];

        tri_verts[0] = tri_verts[2];
        tri_verts[2] = saved;
        RenderLight_Update_0024(mesh_query, tri_verts);
    }
}

void RenderLight_Update_0017(void *quad_raw, void *box_raw) {
    RenderLightQuad *quad = quad_raw;
    const RenderLightBoxCorners *box = box_raw;

    RenderLight_SetQuadFromBox(quad, box, 3, 2, 6, 7);
}

void RenderLight_Update_0018(void *quad_raw, void *box_raw) {
    RenderLightQuad *quad = quad_raw;
    const RenderLightBoxCorners *box = box_raw;

    RenderLight_SetQuadFromBox(quad, box, 4, 5, 1, 0);
}

void RenderLight_Update_0019(void *quad_raw, void *box_raw) {
    RenderLightQuad *quad = quad_raw;
    const RenderLightBoxCorners *box = box_raw;

    RenderLight_SetQuadFromBox(quad, box, 7, 6, 5, 4);
}

void RenderLight_Calc_0020(void *circle_raw, void *pos_raw, f32 radius) {
    RenderLightCircle2D *circle = circle_raw;
    const Vec3f *pos = pos_raw;

    circle->center = *pos;
    circle->radius = radius;
    circle->radius_sq = radius * radius;
}

s32 RenderLight_Calc_0021(void *circle_raw, void *pos_raw) {
    const RenderLightCircle2D *circle = circle_raw;
    const Vec3f *pos = pos_raw;
    f32 dx = circle->center.x - pos->x;
    f32 dz = circle->center.z - pos->z;

    return (((dx * dx) + (dz * dz)) <= circle->radius_sq) ? 1 : 0;
}

s32 RenderLight_Update_0022(void *circle_raw, void *start_raw, void *end_raw) {
    const RenderLightCircle2D *circle = circle_raw;
    const Vec3f *start = start_raw;
    const Vec3f *end = end_raw;
    f32 seg_dx = end->x - start->x;
    f32 seg_dz = end->z - start->z;
    f32 to_center_x = circle->center.x - start->x;
    f32 to_center_z = circle->center.z - start->z;
    f32 seg_len = sqrtf((seg_dx * seg_dx) + (seg_dz * seg_dz));
    f32 inv_len;
    f32 dir_x;
    f32 dir_z;
    f32 proj;
    f32 perp_x;
    f32 perp_z;
    f32 disc;

    if (seg_len == 0.0f) {
        return 0;
    }

    inv_len = 1.0f / seg_len;
    dir_x = seg_dx * inv_len;
    dir_z = seg_dz * inv_len;
    proj = (to_center_x * dir_x) + (to_center_z * dir_z);
    perp_x = to_center_x - (dir_x * proj);
    perp_z = to_center_z - (dir_z * proj);
    disc = circle->radius_sq - ((perp_x * perp_x) + (perp_z * perp_z));

    if (disc > 0.0f) {
        f32 hit_t = (proj - sqrtf(disc)) * inv_len;

        if ((hit_t >= 0.0f) && (hit_t <= 1.0f)) {
            return 1;
        }
    }

    return 0;
}

void RenderLight_Update_0023(void *ray_query_raw) {
    RenderLightRayQuery *ray_query = ray_query_raw;
    void *world_state_raw = gWorldState_0094;
    const RenderLightWorldState94 *world_state = world_state_raw;
    u32 world_mask = world_state->active_mask;
    u32 mode_mask = RENDER_LIGHT_WORLD_MASK_DEFAULT;
    const RenderLightQueryConfig *config = ray_query->config;
    const RenderLightActor *origin_obj;
    const Vec3f *origin_pos;
    RenderLightMeshQuery mesh_query;
    BBox3f ray_bbox;
    RenderLightWorldCandidate candidates[RENDER_LIGHT_MAX_WORLD_CANDS];
    s32 cand_count = 0;
    u8 *region_cursor = gRenderState_0104;
    void *region_count_raw;
    const s32 *region_count_ptr;
    void *regions_raw = gRenderState_0104;
    const RenderLightRegionEntry *regions = regions_raw;
    s32 region_count;
    s32 region_idx;
    s32 cand_idx;
    f32 hit_t;

    if (world_state->mode_11 == RENDER_LIGHT_WORLD_MODE_DIRECT) {
        mode_mask = RENDER_LIGHT_WORLD_MASK_DIRECT;
    } else if (world_state->mode_11 == RENDER_LIGHT_WORLD_MODE_ALT) {
        mode_mask = RENDER_LIGHT_WORLD_MASK_ALT;
    }

    if ((config->flags_00 & RENDER_LIGHT_FLAG_HIDDEN) == 0U) {
        return;
    }

    if (config->mode_05 == 0) {
        return;
    }

    origin_obj = ray_query->origin_obj;
    origin_pos = &origin_obj->pos;
    if ((origin_pos->x == ray_query->end_pos.x) &&
        (origin_pos->y == ray_query->end_pos.y) &&
        (origin_pos->z == ray_query->end_pos.z)) {
        return;
    }

    mesh_query.ray_query = ray_query;
    RenderLight_Update_0029(
        &mesh_query.view_mtx,
        origin_pos->x,
        origin_pos->y,
        origin_pos->z,
        ray_query->end_pos.x,
        ray_query->end_pos.y,
        ray_query->end_pos.z,
        0.0f,
        1.0f,
        0.0f
    );

    mesh_query.ray_neg_len = -sqrtf(
        (ray_query->dir.x * ray_query->dir.x) +
        (ray_query->dir.y * ray_query->dir.y) +
        (ray_query->dir.z * ray_query->dir.z)
    );
    mesh_query.clip_min_z = mesh_query.ray_neg_len * ray_query->min_t;

    ray_bbox.min.x = (ray_query->end_pos.x <= origin_pos->x) ? ray_query->end_pos.x : origin_pos->x;
    ray_bbox.max.x = (origin_pos->x <= ray_query->end_pos.x) ? ray_query->end_pos.x : origin_pos->x;
    ray_bbox.min.y = (ray_query->end_pos.y <= origin_pos->y) ? ray_query->end_pos.y : origin_pos->y;
    ray_bbox.max.y = (origin_pos->y <= ray_query->end_pos.y) ? ray_query->end_pos.y : origin_pos->y;
    ray_bbox.min.z = (ray_query->end_pos.z <= origin_pos->z) ? ray_query->end_pos.z : origin_pos->z;
    ray_bbox.max.z = (origin_pos->z <= ray_query->end_pos.z) ? ray_query->end_pos.z : origin_pos->z;

    /* Region count precedes the gRenderState_0104 entry array by 4 bytes in .bss. */
    region_cursor -= 4;
    region_count_raw = region_cursor;
    region_count_ptr = region_count_raw;
    region_count = *region_count_ptr;

    for (region_idx = 0; (region_idx < region_count) && (ray_query->stop_on_hit == 0); region_idx++) {
        RenderLightRegionBounds *bounds = regions[region_idx].bounds;
        void *obj_table_raw;
        RenderLightWorldObjTable *obj_table;
        s32 obj_idx;

        if (!((ray_bbox.min.x < bounds->max_x) &&
              (bounds->min_x < ray_bbox.max.x) &&
              (ray_bbox.min.z < bounds->max_z) &&
              (bounds->min_z < ray_bbox.max.z))) {
            continue;
        }

        if (RenderFx_Calc_0080(ray_query, bounds, &hit_t) == 0) {
            continue;
        }

        obj_table_raw = SwarmOffsetTable_GetEntry(*regions[region_idx].table_handle, 0);
        obj_table = obj_table_raw;

        for (obj_idx = 0;
             (obj_idx < obj_table->count) &&
             (cand_count < RENDER_LIGHT_MAX_WORLD_CANDS) &&
             (ray_query->stop_on_hit == 0);
             obj_idx++) {
            RenderLightWorldObj *obj = &obj_table->entries[obj_idx];
            u32 obj_flags;

            if ((obj->flags_88 & RENDER_LIGHT_WORLD_OBJ_SKIP_FLAG) != 0U) {
                continue;
            }

            obj_flags = obj->desc->flags_04;
            if (((obj_flags & world_mask) == 0U) || ((obj_flags & mode_mask) == 0U)) {
                continue;
            }

            if (!((obj->bbox.min.x < ray_bbox.max.x) &&
                  (ray_bbox.min.x < obj->bbox.max.x) &&
                  (obj->bbox.min.z < ray_bbox.max.z) &&
                  (ray_bbox.min.z < obj->bbox.max.z) &&
                  (obj->bbox.min.y < ray_bbox.max.y) &&
                  (ray_bbox.min.y < obj->bbox.max.y))) {
                continue;
            }

            if (RenderFx_Calc_0079(ray_query, &obj->bbox, &hit_t) != 0) {
                candidates[cand_count].obj = obj;
                candidates[cand_count].dist = hit_t;
                cand_count++;
            }
        }
    }

    if (cand_count == 0) {
        return;
    }

    Anim_Update_0031(
        candidates,
        cand_count,
        (s32)sizeof(RenderLightWorldCandidate),
        RenderLight_Calc_0027,
        RenderLight_Get_0026
    );

    for (cand_idx = 0; cand_idx < cand_count; cand_idx++) {
        if (!(candidates[cand_idx].dist < ray_query->min_t)) {
            break;
        }

        mesh_query.world_obj = candidates[cand_idx].obj;
        mesh_query.obj_kind = WorldEvt_Update_0025(mesh_query.world_obj);
        mesh_query.allow_all_groups = (mesh_query.obj_kind == RENDER_LIGHT_WORLD_KIND_FORCE) ? 1 : 0;
        RenderLight_Update_0028(&mesh_query);
    }
}

void RenderLight_Update_0024(void *mesh_query_raw, void *tri_verts_raw) {
    RenderLightMeshQuery *mesh_query = mesh_query_raw;
    RenderLightClipVert **tri_verts = tri_verts_raw;
    const RenderLightClipVert *v0 = tri_verts[0];
    const RenderLightClipVert *v1 = tri_verts[1];
    const RenderLightClipVert *v2 = tri_verts[2];
    f32 cross_xy = ((v1->view_pos.x - v0->view_pos.x) * (v2->view_pos.y - v1->view_pos.y)) -
                   ((v1->view_pos.y - v0->view_pos.y) * (v2->view_pos.x - v1->view_pos.x));
    Vec3f world_tri[3];
    Vec3f edge_a;
    Vec3f edge_b;
    Vec3f normal;
    RenderLightRayQuery *ray_query;
    const RenderLightQueryConfig *config;
    RenderLightAnimScratch *anim_scratch = (RenderLightAnimScratch *)(uintptr_t)(u32)gAnimState_0031;
    s32 obj_kind;
    s32 idx;

    if (cross_xy >= 0.0f) {
        return;
    }

    for (idx = 0; idx < 3; idx++) {
        const RenderLightClipVert *curr = tri_verts[idx];
        const RenderLightClipVert *next = tri_verts[(idx == 2) ? 0 : (idx + 1)];
        f32 edge_side = ((curr->view_pos.y - next->view_pos.y) * curr->view_pos.x) +
                        ((next->view_pos.x - curr->view_pos.x) * curr->view_pos.y);

        if (edge_side < 0.0f) {
            return;
        }
    }

    for (idx = 0; idx < 3; idx++) {
        const RenderLightN64Vtx *src = tri_verts[idx]->src_vtx;
        Vec3f local_pos;

        local_pos.x = (f32)src->pos.x;
        local_pos.y = (f32)src->pos.y;
        local_pos.z = (f32)src->pos.z;
        Math_Calc_0022(&mesh_query->obj_mtx, &local_pos, &world_tri[idx]);
    }

    Math_Calc_0007(&edge_a, &world_tri[1], &world_tri[0]);
    Math_Calc_0007(&edge_b, &world_tri[2], &world_tri[1]);
    Math_Calc_0010(&normal, &edge_b, &edge_a);

    ray_query = mesh_query->ray_query;
    config = ray_query->config;
    obj_kind = mesh_query->obj_kind;

    if ((obj_kind == 1) || ((obj_kind >= 7) && (obj_kind < 9))) {
        if (((config->flags_00 & RENDER_LIGHT_FLAG_SPECIAL_MESH) != 0U) &&
            (anim_scratch->special_hit_guard_c4 == 0U) &&
            (RenderFx_Dispatch_0081(ray_query, &normal, &world_tri[0], 1, 7, config->float_18, 0) != 0)) {
            ray_query->hit_flag_38 = 0;
            ray_query->hit_sub_34 = &anim_scratch->special_hit_ref_a_c8;
            ray_query->hit_sub_3c = &anim_scratch->special_hit_ref_c_d4;
            ray_query->hit_state_44 = &anim_scratch->special_hit_guard_c4;
            ray_query->hit_part_40 = obj_kind;
            ray_query->hit_obj_48 = mesh_query->world_obj->owner_10;
        }
    } else if (RenderFx_Dispatch_0081(
                   ray_query,
                   &normal,
                   &world_tri[0],
                   1,
                   (s32)config->mode_05,
                   config->float_10,
                   0) != 0) {
        mesh_query->clip_min_z = mesh_query->ray_neg_len * ray_query->min_t;
        ray_query->hit_sub_34 = &anim_scratch->primary_hit_ref_a_08;
        ray_query->hit_sub_3c = &anim_scratch->primary_hit_ref_b_14;
        ray_query->hit_flag_38 = 0;
        ray_query->hit_part_40 = -1;
        ray_query->hit_state_44 = anim_scratch;
        ray_query->hit_obj_48 = mesh_query->world_obj;
        if ((config->flags_00 & RENDER_LIGHT_FLAG_STOP_ON_HIT) != 0U) {
            ray_query->stop_on_hit = 1;
        }
    }
}

void RenderLight_Update_0025(void *mesh_query_raw, void *dl_table_raw) {
    RenderLightMeshQuery *mesh_query = mesh_query_raw;
    SwarmOffsetTable *dl_table = dl_table_raw;
    void *flags_raw = SwarmOffsetTable_GetEntry(dl_table, 0);
    const u32 *dl_flags = flags_raw;
    RenderLightClipVert vtx_cache[RENDER_LIGHT_DL_VTX_CACHE_SIZE];
    s32 double_sided;
    RenderLightRayQuery *ray_query;
    void *cmds_raw;
    const RenderLightGbiCmd *cmd;

    if ((mesh_query->allow_all_groups == 0) && ((*dl_flags & RENDER_LIGHT_DL_SKIP_GROUP_MASK) != 0U)) {
        return;
    }

    double_sided = ((*dl_flags & RENDER_LIGHT_DL_DOUBLE_SIDED) != 0U) ? 1 : 0;
    ray_query = mesh_query->ray_query;
    cmds_raw = SwarmOffsetTable_GetEntry(dl_table, 1);
    cmd = cmds_raw;

    while (ray_query->stop_on_hit == 0) {
        u8 opcode = (u8)(cmd->w0 >> 24);

        if (opcode == RENDER_LIGHT_GBI_VTX) {
            u32 count = (cmd->w0 >> 12) & 0xFFU;
            u32 start_idx = ((cmd->w0 & 0xFEU) >> 1) - count;
            u32 vtx_offset = cmd->w1 & 0x00FFFFFFU;
            void *src_raw = mesh_query->vtx_data + vtx_offset;
            const RenderLightN64Vtx *src_vtx = src_raw;
            RenderLightClipVert *dst_vert = &vtx_cache[start_idx];
            u32 remaining = count;

            do {
                Vec3f local_pos;

                dst_vert->src_vtx = src_vtx;
                local_pos.x = (f32)src_vtx->pos.x;
                local_pos.y = (f32)src_vtx->pos.y;
                local_pos.z = (f32)src_vtx->pos.z;
                Math_Calc_0022(&mesh_query->view_obj_mtx, &local_pos, &dst_vert->view_pos);
                dst_vert->outcode = RenderLight_ComputeVertOutcode(&dst_vert->view_pos, mesh_query->clip_min_z);

                src_vtx++;
                dst_vert++;
                remaining--;
            } while (remaining != 0U);
        } else if ((opcode == RENDER_LIGHT_GBI_TRI1) || (opcode == RENDER_LIGHT_GBI_TRI2)) {
            RenderLight_TestGbiTri(mesh_query, vtx_cache, cmd->w0, double_sided);
            if (opcode == RENDER_LIGHT_GBI_TRI2) {
                RenderLight_TestGbiTri(mesh_query, vtx_cache, cmd->w1, double_sided);
            }
        }

        if (opcode == RENDER_LIGHT_GBI_ENDDL) {
            break;
        }
        cmd++;
    }
}

void RenderLight_Get_0026(void *entry_a_raw, void *entry_b_raw) {
    RenderLightWorldCandidate *entry_a = entry_a_raw;
    RenderLightWorldCandidate *entry_b = entry_b_raw;
    RenderLightWorldCandidate saved = *entry_a;

    *entry_a = *entry_b;
    *entry_b = saved;
}

s32 RenderLight_Calc_0027(void *entry_a_raw, void *entry_b_raw) {
    const RenderLightWorldCandidate *entry_a = entry_a_raw;
    const RenderLightWorldCandidate *entry_b = entry_b_raw;

    return (entry_a->dist < entry_b->dist) ? -1 : 1;
}

void RenderLight_Update_0028(void *mesh_query_raw) {
    RenderLightMeshQuery *mesh_query = mesh_query_raw;
    RenderLightWorldObj *world_obj = mesh_query->world_obj;
    void *obj_handle_raw = WorldObj_Update_0015(world_obj);
    SwarmOffsetTable **obj_handle = obj_handle_raw;

    if (obj_handle != NULL) {
        SwarmOffsetTable *root_table = *obj_handle;
        SwarmOffsetTable *lod_tables;
        SwarmOffsetTable *group_table;
        s32 group_count;
        s32 group_idx;

        CoreCtx_Calc_0028(&mesh_query->obj_mtx, world_obj->mtx_data_28);
        CoreCtx_Calc_0023(&mesh_query->view_obj_mtx, &mesh_query->obj_mtx, &mesh_query->view_mtx);
        mesh_query->vtx_data = SwarmOffsetTable_GetEntry(root_table, 0);

        lod_tables = SwarmOffsetTable_GetEntry(root_table, 2);
        group_table = SwarmOffsetTable_GetEntry(lod_tables, (s32)world_obj->desc->table_idx_0e);
        group_count = (s32)group_table->count;

        for (group_idx = 0;
             (group_idx < group_count) && (mesh_query->ray_query->stop_on_hit == 0);
             group_idx++) {
            RenderLight_Update_0025(mesh_query, SwarmOffsetTable_GetEntry(group_table, group_idx));
        }

        Boot_Update_0015(0, obj_handle);
    }
}

void RenderLight_Update_0029(
    void *mtx_raw,
    f32 eye_x,
    f32 eye_y,
    f32 eye_z,
    f32 target_x,
    f32 target_y,
    f32 target_z,
    f32 up_x,
    f32 up_y,
    f32 up_z
) {
    Matrix4f *mtx = mtx_raw;
    f32 fwd_x;
    f32 fwd_y;
    f32 fwd_z;
    f32 inv_neg_dist;
    f32 z_x;
    f32 z_y;
    f32 z_z;
    f32 right_x;
    f32 right_y;
    f32 right_z;
    f32 inv_right_len;
    f32 true_up_x;
    f32 true_up_y;
    f32 true_up_z;
    f32 inv_up_len;

    guMtxIdentF(mtx);

    fwd_x = target_x - eye_x;
    fwd_y = target_y - eye_y;
    fwd_z = target_z - eye_z;
    inv_neg_dist = (f32)(-1.0 / (f64)sqrtf((fwd_x * fwd_x) + (fwd_y * fwd_y) + (fwd_z * fwd_z)));

    z_x = fwd_x * inv_neg_dist;
    z_y = fwd_y * inv_neg_dist;
    z_z = fwd_z * inv_neg_dist;

    right_x = (up_y * z_z) - (up_z * z_y);
    right_y = (up_z * z_x) - (up_x * z_z);
    right_z = (up_x * z_y) - (up_y * z_x);
    if ((right_x == 0.0f) && (right_y == 0.0f) && (right_z == 0.0f)) {
        right_x = 1.0f;
    }

    inv_right_len =
        (f32)(1.0 / (f64)sqrtf((right_x * right_x) + (right_y * right_y) + (right_z * right_z)));
    right_x *= inv_right_len;
    right_y *= inv_right_len;
    right_z *= inv_right_len;

    true_up_x = (z_y * right_z) - (z_z * right_y);
    true_up_y = (z_z * right_x) - (z_x * right_z);
    true_up_z = (z_x * right_y) - (z_y * right_x);
    inv_up_len = (f32)(1.0 / (f64)sqrtf(
                                 (true_up_x * true_up_x) +
                                 (true_up_y * true_up_y) +
                                 (true_up_z * true_up_z)));
    true_up_x *= inv_up_len;
    true_up_y *= inv_up_len;
    true_up_z *= inv_up_len;

    mtx->m[0][0] = right_x;
    mtx->m[1][0] = right_y;
    mtx->m[2][0] = right_z;
    mtx->m[0][1] = true_up_x;
    mtx->m[1][1] = true_up_y;
    mtx->m[2][1] = true_up_z;
    mtx->m[0][2] = z_x;
    mtx->m[1][2] = z_y;
    mtx->m[2][2] = z_z;
    mtx->m[0][3] = 0.0f;
    mtx->m[1][3] = 0.0f;
    mtx->m[2][3] = 0.0f;
    mtx->m[3][0] = -((eye_x * right_x) + (eye_y * right_y) + (eye_z * right_z));
    mtx->m[3][1] = -((eye_x * true_up_x) + (eye_y * true_up_y) + (eye_z * true_up_z));
    mtx->m[3][2] = -((eye_x * z_x) + (eye_y * z_y) + (eye_z * z_z));
    mtx->m[3][3] = 1.0f;
}

void RenderLight_Update_0030(void *actor_raw, void *out_corners_raw, void *pose_actor_raw) {
    RenderLightActor *actor = actor_raw;
    RenderLightBoxCorners *out_corners = out_corners_raw;
    RenderLightActor *pose_actor = pose_actor_raw;
    const RenderLightActorBoxDesc *box_desc = actor->desc;
    f32 ext_x = box_desc->half_x * RENDER_LIGHT_BOX_XY_SCALE;
    f32 ext_z = box_desc->half_z * RENDER_LIGHT_BOX_XY_SCALE;
    f32 top_y = box_desc->height_scale * RENDER_LIGHT_BOX_Z_SCALE;
    f32 bottom_y = 0.0f;
    f32 min_x;
    f32 max_x;
    f32 min_y;
    f32 max_y;
    f32 min_z;
    f32 max_z;
    Matrix4f obj_mtx;

    if (pose_actor != NULL) {
        f32 pose_scale = ((pose_actor->status_flags & RENDER_LIGHT_POSE_HALF_MASK) != 0U)
                             ? RENDER_LIGHT_POSE_HALF_SCALE
                             : 1.0f;

        ext_x += AnimPose_Dispatch_0120(pose_actor) * pose_scale;
        bottom_y = -AnimPose_Dispatch_0119(pose_actor);
        ext_z += AnimPose_Dispatch_0120(pose_actor) * pose_scale;
    }

    min_x = box_desc->center.x - ext_x;
    max_x = box_desc->center.x + ext_x;
    min_y = box_desc->center.y + bottom_y;
    max_y = box_desc->center.y + top_y;
    min_z = box_desc->center.z - ext_z;
    max_z = box_desc->center.z + ext_z;

    /* Populate corners in local model space where Y holds depth and Z holds height. */
    out_corners->corners[0].x = min_x;
    out_corners->corners[0].y = max_z;
    out_corners->corners[0].z = max_y;

    out_corners->corners[1].x = max_x;
    out_corners->corners[1].y = max_z;
    out_corners->corners[1].z = max_y;

    out_corners->corners[2].x = max_x;
    out_corners->corners[2].y = min_z;
    out_corners->corners[2].z = max_y;

    out_corners->corners[3].x = min_x;
    out_corners->corners[3].y = min_z;
    out_corners->corners[3].z = max_y;

    out_corners->corners[4].x = min_x;
    out_corners->corners[4].y = max_z;
    out_corners->corners[4].z = min_y;

    out_corners->corners[5].x = max_x;
    out_corners->corners[5].y = max_z;
    out_corners->corners[5].z = min_y;

    out_corners->corners[6].x = max_x;
    out_corners->corners[6].y = min_z;
    out_corners->corners[6].z = min_y;

    out_corners->corners[7].x = min_x;
    out_corners->corners[7].y = min_z;
    out_corners->corners[7].z = min_y;

    CoreCtx_Calc_0027(&obj_mtx, actor->mtx_data_28);
    Math_Calc_0023(&obj_mtx, out_corners, out_corners, RENDER_LIGHT_BOX_CORNER_COUNT);
}
