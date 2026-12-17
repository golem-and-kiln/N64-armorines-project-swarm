/* Recursive 2D polygon sweep collision traversal and 3D multi-plane/edge ray-trace movement. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/poly_sweep_ray_trace.h"

static s32 RenderLight_MatchesPrevHitVertex(const RenderLightCtx *owner, f32 radius, const Vec3f *vert) {
    return (owner->prev_hit_mode == 2) &&
           (owner->hit_radius == radius) &&
           (owner->hit_normal.x == vert->x) &&
           (owner->hit_normal.y == vert->y) &&
           (owner->hit_normal.z == vert->z);
}

static s32 RenderLight_IsMutualNeighbor(const RenderLightPoly *poly, const RenderLightPoly *neighbor) {
    return (neighbor->neighbors[0] == poly) ||
           (neighbor->neighbors[1] == poly) ||
           (neighbor->neighbors[2] == poly);
}

static s32 RenderLight_EdgeOutsideBounds(const RenderLightTraversalCtx *ctx, const Vec3f *v0, const Vec3f *v1) {
    return ((v0->x <= ctx->min_x) && (v1->x <= ctx->min_x)) ||
           ((ctx->max_x <= v0->x) && (ctx->max_x <= v1->x)) ||
           ((v0->z <= ctx->min_z) && (v1->z <= ctx->min_z)) ||
           ((ctx->max_z <= v0->z) && (ctx->max_z <= v1->z));
}

static void RenderLight_ComputeSweptAxisBounds(f32 a, f32 b, f32 radius, f32 *out_min, f32 *out_max) {
    if (a < b) {
        *out_min = a - radius;
        *out_max = b + radius;
    } else {
        *out_min = b - radius;
        *out_max = a + radius;
    }
}

static void RenderLight_RecordEdgeHit(RenderLightCtx *owner, s32 edge_idx) {
    RenderLightAnimScratch *anim_scratch = (RenderLightAnimScratch *)(uintptr_t)gAnimState_0031;

    owner->hit_ref_34 = &anim_scratch->edge_hit_ref_a_a0;
    owner->hit_ref_38 = &anim_scratch->edge_hit_ref_b_9c;
    owner->hit_ref_3c = NULL;
    owner->hit_type_40 = 0;
    owner->hit_flag_44 = 0;
    owner->hit_flag_48 = 0;
    anim_scratch->hit_edge_idx = edge_idx;
}

static void RenderLight_RecordSurfaceHit(RenderLightCtx *owner, s32 hit_type) {
    RenderLightAnimScratch *anim_scratch = (RenderLightAnimScratch *)(uintptr_t)gAnimState_0031;

    owner->hit_type_40 = hit_type;
    owner->hit_flag_44 = 0;
    owner->hit_flag_48 = 0;
    owner->hit_ref_34 = &anim_scratch->surface_hit_ref_a_b8;
    owner->hit_ref_38 = &anim_scratch->surface_hit_ref_b_b4;
    owner->hit_ref_3c = &anim_scratch->surface_hit_ref_c_b0;
}

void RenderLight_Update_0052(void *poly_raw) {
    RenderLightPoly *poly = poly_raw;
    RenderLightTraversalCtx *ctx = (RenderLightTraversalCtx *)(uintptr_t)gRenderState_0079;
    u8 edge_checked[3];
    s32 edge_idx;

    if ((uintptr_t)&poly_raw < (uintptr_t)&gRenderState_0020) {
        return;
    }

    poly->flags |= RENDER_LIGHT_POLY_VISITED_FLAG;
    edge_checked[0] = 0U;
    edge_checked[1] = 0U;
    edge_checked[2] = 0U;

    for (edge_idx = 0; edge_idx < 3; edge_idx++) {
        RenderLightPoly *neighbor = poly->neighbors[edge_idx];
        s32 next_edge_idx;
        Vec3f *v0;
        Vec3f *v1;
        f32 edge_len;

        ctx->neighbor = neighbor;
        if (neighbor != NULL) {
            if ((neighbor->flags & RENDER_LIGHT_POLY_VISITED_FLAG) != 0U) {
                continue;
            }
            if ((poly->flags & RENDER_LIGHT_POLY_MUTUAL_FLAG) == 0U) {
                ctx->neighbor = (RenderLightPoly *)(uintptr_t)RenderFx_Update_0083(
                    ctx->owner,
                    poly,
                    edge_idx,
                    &ctx->owner->actor->pos
                );
            } else if (RenderLight_IsMutualNeighbor(poly, neighbor) == 0) {
                continue;
            }
        }

        next_edge_idx = (edge_idx != 2) ? (edge_idx + 1) : 0;
        v0 = poly->verts[edge_idx];
        v1 = poly->verts[next_edge_idx];
        ctx->edge_v0 = v0;
        ctx->edge_v1 = v1;

        if (RenderLight_EdgeOutsideBounds(ctx, v0, v1) != 0) {
            continue;
        }

        if (ctx->neighbor != NULL) {
            RenderLight_Update_0052(ctx->neighbor);
            continue;
        }

        ctx->edge_normal_2d.x = v1->z - v0->z;
        ctx->edge_normal_2d.z = v0->x - v1->x;
        ctx->to_actor_x = ctx->owner->actor->pos.x - v0->x;
        ctx->to_actor_z = ctx->owner->actor->pos.z - v0->z;
        ctx->edge_side_dot =
            (ctx->edge_normal_2d.x * ctx->to_actor_x) + (ctx->edge_normal_2d.z * ctx->to_actor_z);
        if (ctx->edge_side_dot < 0.0f) {
            continue;
        }

        ctx->dir_perp_x = -ctx->owner->move_dir.z;
        ctx->dir_perp_z = ctx->owner->move_dir.x;
        ctx->edge_dx = v1->x - v0->x;
        ctx->edge_dz = v1->z - v0->z;
        ctx->dir_edge_dot = (ctx->dir_perp_x * ctx->edge_dx) + (ctx->dir_perp_z * ctx->edge_dz);
        if (ctx->dir_edge_dot >= 0.0f) {
            continue;
        }

        ctx->hit_mask = 0;
        if (edge_checked[edge_idx] == 0U) {
            edge_checked[edge_idx] = 1U;
            ctx->hit_mask |= RenderFx_Update_0082(
                ctx->owner,
                ctx->edge_v0,
                ctx->radius,
                0,
                0.0f,
                0.0f,
                1,
                (s32)ctx->owner->sector_mat->edge_mode_05,
                0.0f,
                1
            );
        }
        if (edge_checked[next_edge_idx] == 0U) {
            edge_checked[next_edge_idx] = 1U;
            ctx->hit_mask |= RenderFx_Update_0082(
                ctx->owner,
                ctx->edge_v1,
                ctx->radius,
                0,
                0.0f,
                0.0f,
                1,
                (s32)ctx->owner->sector_mat->edge_mode_05,
                0.0f,
                1
            );
        }

        edge_len = sqrtf(
            (ctx->edge_normal_2d.x * ctx->edge_normal_2d.x) +
            (ctx->edge_normal_2d.z * ctx->edge_normal_2d.z)
        );
        ctx->edge_len_or_inv = edge_len;
        if (edge_len != 0.0f) {
            f32 inv_scale = ctx->radius / edge_len;
            f32 ray_numer;
            f32 ray_t;

            ctx->edge_len_or_inv = inv_scale;
            ctx->proj_point.x = v0->x + (ctx->edge_normal_2d.x * inv_scale);
            ctx->proj_point.z = v0->z + (ctx->edge_normal_2d.z * inv_scale);
            ctx->proj_to_target_x = ctx->owner->target_pos.x - ctx->proj_point.x;
            ctx->proj_to_target_z = ctx->owner->target_pos.z - ctx->proj_point.z;
            ray_numer = (ctx->dir_perp_x * ctx->proj_to_target_x) + (ctx->dir_perp_z * ctx->proj_to_target_z);
            ray_t = ray_numer / ctx->dir_edge_dot;
            ctx->ray_numer = ray_numer;
            ctx->ray_t = ray_t;

            if ((ray_t >= 0.0f) && (ray_t <= 1.0f) &&
                !RenderLight_MatchesPrevHitVertex(ctx->owner, ctx->radius, v0) &&
                !RenderLight_MatchesPrevHitVertex(ctx->owner, ctx->radius, v1)) {
                ctx->hit_mask |= RenderFx_Dispatch_0081(
                    ctx->owner,
                    &ctx->edge_normal_2d,
                    &ctx->proj_point,
                    0,
                    (s32)ctx->owner->sector_mat->edge_mode_05,
                    0.0f,
                    1
                );
            }
        }

        if (ctx->hit_mask != 0) {
            RenderLight_RecordEdgeHit(ctx->owner, edge_idx);
            if ((ctx->owner->sector_mat->flags_00 & RENDER_LIGHT_MAT_STOP_ON_HIT) != 0U) {
                return;
            }
        }
    }
}

s32 RenderLight_Update_0053(s32 light_ctx_addr) {
    RenderLightCtx *light_ctx = (RenderLightCtx *)(uintptr_t)(u32)light_ctx_addr;
    RenderLightActor *actor;
    RenderLightPoly *start_poly;
    RenderLightTraversalCtx ctx;
    f32 radius;

    if (((light_ctx->sector_mat->flags_00 & RENDER_LIGHT_MAT_FLOOR_ACTIVE) == 0U) ||
        (light_ctx->sector_mat->edge_mode_05 == 0)) {
        return 0;
    }

    if (AnimPose_Update_0162(light_ctx->actor) == 0.0f) {
        return 0;
    }

    actor = light_ctx->actor;
    start_poly = actor->poly;
    if (start_poly == NULL) {
        return 0;
    }

    if ((actor->actor_kind == RENDER_LIGHT_ACTOR_KIND_PLAYER) &&
        ((actor->status_flags & RENDER_LIGHT_ACTOR_POSE_MASK) == 0U)) {
        return 0;
    }

    gRenderState_0079 = (u32)(uintptr_t)&ctx;
    radius = AnimPose_Update_0162(light_ctx->actor);
    ctx.radius = radius;
    ctx.owner = light_ctx;
    ctx.edge_normal_2d.y = 0.0f;
    ctx.proj_point.y = 0.0f;

    RenderLight_ComputeSweptAxisBounds(
        actor->pos.x,
        light_ctx->target_pos.x,
        radius,
        &ctx.min_x,
        &ctx.max_x
    );
    RenderLight_ComputeSweptAxisBounds(
        actor->pos.z,
        light_ctx->target_pos.z,
        radius,
        &ctx.min_z,
        &ctx.max_z
    );

    RenderLight_Update_0052(start_poly);
    ActorFx_Update_0050(start_poly);
    return 0;
}

s32 RenderLight_Update_0054(s32 light_ctx_addr) {
    RenderLightCtx *light_ctx = (RenderLightCtx *)(uintptr_t)(u32)light_ctx_addr;
    RenderLightMaterial *sector_mat;
    RenderLightActor *actor;
    Vec3f *actor_pos;
    RenderLightPoly **poly_slot;
    Vec3f up_vec;
    Vec3f down_vec;
    Vec3f step_hit_pos;
    s32 iter;

    up_vec.x = 0.0f;
    up_vec.y = 1.0f;
    up_vec.z = 0.0f;
    down_vec.x = 0.0f;
    down_vec.y = -1.0f;
    down_vec.z = 0.0f;
    AnimPose_Get_0096(&step_hit_pos, 0, (s32)sizeof(step_hit_pos));

    sector_mat = light_ctx->sector_mat;
    if ((sector_mat->flags_00 & RENDER_LIGHT_MAT_SKIP_TRACE) != 0U) {
        return 0;
    }

    actor = light_ctx->actor;
    if ((actor->poly == NULL) || (sector_mat->edge_mode_05 == 0)) {
        return 0;
    }

    actor_pos = &actor->pos;
    poly_slot = &actor->poly;

    for (iter = 0; iter < RENDER_LIGHT_MAX_STEPS; iter++) {
        f32 floor_t = 1.0f;
        f32 ceil_t = 1.0f;
        f32 step_t = 1.0f;
        f32 best_edge_t;
        s32 best_edge_idx;
        s32 edge_idx;
        s32 floor_mode;
        Vec3f floor_normal;
        Vec3f ceil_normal;
        Vec3f ceil_ref_pos;
        Vec3f to_vertex;
        Vec3f best_edge_dir;
        RenderLightMaterial *wall_mat;
        RenderLightAnimScratch *anim_scratch = (RenderLightAnimScratch *)(uintptr_t)gAnimState_0031;

        if (light_ctx->check_floor_flag != 0) {
            floor_mode = (s32)RenderLight_Update_0004(light_ctx, *poly_slot);
        } else {
            floor_mode = (s32)light_ctx->sector_mat->face_mode_06;
        }

        (void)RenderSet_Update_0012(gSceneRegistry, *poly_slot);

        if ((light_ctx->skip_wall_step == 0) && (floor_mode != 0)) {
            f32 denom;

            ActorFx_Update_0025(&floor_normal, *poly_slot);
            denom = (floor_normal.x * light_ctx->move_dir.x) +
                    (floor_normal.y * light_ctx->move_dir.y) +
                    (floor_normal.z * light_ctx->move_dir.z);
            if (denom < 0.0f) {
                f32 numer;

                Math_Calc_0007(&to_vertex, (*poly_slot)->verts[0], actor_pos);
                numer = (floor_normal.x * to_vertex.x) +
                        (floor_normal.y * to_vertex.y) +
                        (floor_normal.z * to_vertex.z);
                floor_t = numer / denom;
                if (floor_t < RENDER_LIGHT_TRACE_NEG_LIMIT) {
                    floor_t = 1.0f;
                }
            }
        }

        if ((light_ctx->sector_mat->face_mode_06 != 0) &&
            (((*poly_slot)->flags & RENDER_LIGHT_POLY_CEIL_FLAG) != 0U)) {
            f32 denom;

            ActorFx_Update_0028(&ceil_normal, *poly_slot);
            denom = (ceil_normal.x * light_ctx->move_dir.x) +
                    (ceil_normal.y * light_ctx->move_dir.y) +
                    (ceil_normal.z * light_ctx->move_dir.z);
            if (denom < 0.0f) {
                Vec3f *ceil_v0 = (*poly_slot)->verts[0];
                f32 numer;

                ceil_ref_pos.x = ceil_v0->x;
                ceil_ref_pos.z = ceil_v0->z;
                ceil_ref_pos.y = ceil_v0->y;
                if ((light_ctx->sector_mat->flags_00 & RENDER_LIGHT_MAT_CEIL_HEIGHT) != 0U) {
                    ceil_ref_pos.y -= AnimPose_Dispatch_0119(light_ctx->actor);
                }
                if ((light_ctx->sector_mat->flags_00 & RENDER_LIGHT_MAT_CEIL_ADJUST) != 0U) {
                    ceil_ref_pos.y += RENDER_LIGHT_CEIL_HEIGHT_BIAS;
                }
                Math_Calc_0007(&to_vertex, &ceil_ref_pos, actor_pos);
                numer = (ceil_normal.x * to_vertex.x) +
                        (ceil_normal.y * to_vertex.y) +
                        (ceil_normal.z * to_vertex.z);
                ceil_t = numer / denom;
                if (ceil_t < RENDER_LIGHT_TRACE_NEG_LIMIT) {
                    ceil_t = 1.0f;
                }
            }
        }

        wall_mat = RenderSet_Update_0012(gSceneRegistry, *poly_slot);
        if ((((*poly_slot)->flags & RENDER_LIGHT_POLY_WALL_FLAG) != 0U) &&
            ((light_ctx->sector_mat->flags_00 & RENDER_LIGHT_MAT_STEP_CHECK) != 0U) &&
            (anim_scratch->step_hit_guard_c4 == 0U) &&
            (wall_mat != NULL) &&
            (light_ctx->move_dir.y != 0.0f)) {
            step_t = (wall_mat->height_20 - actor_pos->y) / light_ctx->move_dir.y;
            if (step_t < RENDER_LIGHT_TRACE_NEG_LIMIT) {
                step_t = 1.0f;
            }
        }

        best_edge_t = light_ctx->step_radius;
        best_edge_idx = 0;

        for (edge_idx = 0; edge_idx < 3; edge_idx++) {
            const Vec3f *v0 = (*poly_slot)->verts[edge_idx];
            const Vec3f *v1 = (*poly_slot)->verts[(edge_idx == 2) ? 0 : (edge_idx + 1)];
            f32 edge_dz = v1->z - v0->z;
            f32 edge_dx = v0->x - v1->x;
            f32 denom = (edge_dz * light_ctx->move_dir.x) + (edge_dx * light_ctx->move_dir.z);
            f32 edge_t;

            if (denom >= 0.0f) {
                continue;
            }

            edge_t = ((edge_dz * (v0->x - actor_pos->x)) + (edge_dx * (v0->z - actor_pos->z))) / denom;
            if (edge_t >= best_edge_t) {
                continue;
            }

            if ((light_ctx->prev_hit_mode == 1) &&
                (light_ctx->hit_normal.x == edge_dz) &&
                (light_ctx->hit_normal.y == 0.0f) &&
                (light_ctx->hit_normal.z == edge_dx)) {
                continue;
            }

            best_edge_t = edge_t;
            best_edge_idx = edge_idx;
            best_edge_dir.x = edge_dz;
            best_edge_dir.z = edge_dx;
        }

        if ((step_t <= best_edge_t) && (step_t < light_ctx->step_radius)) {
            Vec3f *step_normal = (wall_mat->height_20 <= actor_pos->y) ? &up_vec : &down_vec;

            step_hit_pos.y = wall_mat->height_20;
            if (RenderFx_Dispatch_0081(light_ctx, step_normal, &step_hit_pos, 1, 7, 0.0f, 1) != 0) {
                s32 hit_code;

                if ((wall_mat->flags_44 & RENDER_LIGHT_MAT_CEIL_HEIGHT) != 0U) {
                    hit_code = 7;
                } else if ((wall_mat->flags_52 & RENDER_LIGHT_MAT52_HIT_TYPE_8) != 0U) {
                    hit_code = 8;
                } else {
                    hit_code = 1;
                }

                light_ctx->hit_type_40 = hit_code;
                light_ctx->hit_flag_44 = 0;
                light_ctx->hit_flag_48 = 0;
                light_ctx->hit_ref_34 = &anim_scratch->step_hit_ref_a_c8;
                light_ctx->hit_ref_38 = &anim_scratch->step_hit_guard_c4;
                light_ctx->hit_ref_3c = &anim_scratch->step_hit_ref_c_d4;
            }
        }

        if ((floor_t <= best_edge_t) && (floor_t < light_ctx->step_radius)) {
            f32 slope_param = (ActorFx_Update_0016(*poly_slot) == 0) ? light_ctx->sector_mat->param_10 : 0.0f;

            if (RenderFx_Dispatch_0081(
                    light_ctx,
                    &floor_normal,
                    (*poly_slot)->verts[0],
                    0,
                    (s32)light_ctx->sector_mat->face_mode_06,
                    slope_param,
                    1
                ) != 0) {
                RenderLight_RecordSurfaceHit(light_ctx, 1);
                if ((sector_mat->flags_00 & RENDER_LIGHT_MAT_STOP_ON_HIT) != 0U) {
                    return 0;
                }
            }
        }

        if ((ceil_t <= best_edge_t) && (ceil_t < light_ctx->step_radius)) {
            if (RenderFx_Dispatch_0081(
                    light_ctx,
                    &ceil_normal,
                    &ceil_ref_pos,
                    0,
                    (s32)light_ctx->sector_mat->edge_mode_05,
                    0.0f,
                    1
                ) != 0) {
                RenderLight_RecordSurfaceHit(light_ctx, 2);
                if ((sector_mat->flags_00 & RENDER_LIGHT_MAT_STOP_ON_HIT) != 0U) {
                    return 0;
                }
            }
        }

        if (best_edge_t < light_ctx->step_radius) {
            Vec3f next_target_pos;
            RenderLightPoly *next_poly;
            s32 edge_param;

            Math_Calc_0009(&next_target_pos, best_edge_t, actor_pos, &light_ctx->target_pos);
            next_poly = (RenderLightPoly *)(uintptr_t)RenderFx_Update_0083(
                light_ctx,
                *poly_slot,
                best_edge_idx,
                &next_target_pos
            );

            if ((next_poly != NULL) &&
                (light_ctx->skip_wall_step == 0) &&
                (((light_ctx->sector_mat->flags_00 & RENDER_LIGHT_MAT_BLOCK_PORTAL) == 0U) ||
                 ((next_poly->flags & RENDER_LIGHT_POLY_PORTAL_FLAG) == 0U))) {
                *poly_slot = next_poly;
                continue;
            }

            best_edge_dir.y = 0.0f;
            edge_param = (next_poly != NULL) ? 7 : (s32)light_ctx->sector_mat->edge_mode_05;
            if (RenderFx_Dispatch_0081(
                    light_ctx,
                    &best_edge_dir,
                    (*poly_slot)->verts[best_edge_idx],
                    0,
                    edge_param,
                    0.0f,
                    1
                ) != 0) {
                if (next_poly != NULL) {
                    *poly_slot = next_poly;
                    light_ctx->hit_ref_34 = NULL;
                    light_ctx->hit_ref_38 = NULL;
                    light_ctx->hit_ref_3c = NULL;
                    light_ctx->hit_type_40 = 0;
                    light_ctx->hit_flag_44 = 0;
                    light_ctx->hit_flag_48 = 0;
                } else {
                    RenderLight_RecordEdgeHit(light_ctx, best_edge_idx);
                }
            }
            return 0;
        }

        if ((wall_mat != NULL) && ((wall_mat->flags_54 & RENDER_LIGHT_MAT54_FALLBACK_POLY) != 0U)) {
            RenderLightPoly *found_poly = ActorFx_Update_0018(
                NULL,
                actor_pos->x,
                actor_pos->y,
                actor_pos->z
            );

            if (found_poly != NULL) {
                *poly_slot = found_poly;
                continue;
            }
        }

        return 0;
    }

    return 0;
}
