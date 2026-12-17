/* World-event triggers, polygon pathfinding, neighbor clearance checks, and physics sweep collision. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/poly_pathfind_sweep_clear.h"

#define RENDER_FX_PATH_SEARCH_MARGIN   5120.0f
#define RENDER_FX_FRAME_DT_SCALE       0.06666666666666667
#define RENDER_FX_HALF_RADIUS_SCALE    0.5
#define RENDER_FX_DRAG_FPS             15.0f
#define RENDER_FX_HALF_STEP            0.5f
#define RENDER_FX_UNIT_SCALE           1.0f
#define RENDER_FX_MIN_REM_SCALE        0.009999999776482582f
#define RENDER_FX_MAX_STEP_DY          204.79998779296875f

static f32 RenderFx_BitsToF32(s32 bits) {
    union {
        s32 i;
        f32 f;
    } converter;

    converter.i = bits;
    return converter.f;
}

static s32 RenderFx_PointInBounds2D(const RenderFxBounds2D *bounds, const Vec3f *point) {
    return (bounds->min_x <= point->x) &&
           (point->x <= bounds->max_x) &&
           (bounds->min_z <= point->z) &&
           (point->z <= bounds->max_z);
}

static s32 RenderFx_PolyOverlapsBounds2D(const RenderFxBounds2D *bounds, const RenderFxNavPoly *poly) {
    return RenderFx_PointInBounds2D(bounds, poly->verts[0]) ||
           RenderFx_PointInBounds2D(bounds, poly->verts[1]) ||
           RenderFx_PointInBounds2D(bounds, poly->verts[2]);
}

static void RenderFx_OrderCandidateEdges(s32 count, RenderFxPathCandidate *candidates, s8 *out_order) {
    out_order[0] = -1;
    out_order[1] = -1;
    out_order[2] = -1;

    switch (count) {
    case 0:
        break;
    case 1:
        out_order[0] = (s8)candidates[0].edge_index;
        break;
    case 2:
        if (candidates[0].dist_sq < candidates[1].dist_sq) {
            out_order[0] = (s8)candidates[0].edge_index;
            out_order[1] = (s8)candidates[1].edge_index;
        } else {
            out_order[0] = (s8)candidates[1].edge_index;
            out_order[1] = (s8)candidates[0].edge_index;
        }
        break;
    case 3:
    default:
        {
            void *sort_raw = gRenderState_0066;
            RenderFxPathCandidate **sorted = sort_raw;
            RenderFxPathCandidate *swap_tmp;

            sorted[0] = &candidates[0];
            sorted[1] = &candidates[1];
            sorted[2] = &candidates[2];

            if (sorted[1]->dist_sq < sorted[0]->dist_sq) {
                swap_tmp = sorted[0];
                sorted[0] = sorted[1];
                sorted[1] = swap_tmp;
            }
            if (sorted[2]->dist_sq < sorted[1]->dist_sq) {
                swap_tmp = sorted[1];
                sorted[1] = sorted[2];
                sorted[2] = swap_tmp;
            }
            if (sorted[1]->dist_sq < sorted[0]->dist_sq) {
                swap_tmp = sorted[0];
                sorted[0] = sorted[1];
                sorted[1] = swap_tmp;
            }

            out_order[0] = (s8)sorted[0]->edge_index;
            out_order[1] = (s8)sorted[1]->edge_index;
            out_order[2] = (s8)sorted[2]->edge_index;
        }
        break;
    }
}

void RenderFx_Update_0072(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    s32 evt_param
) {
    void *world_raw = gWorldState_0098;
    const RenderFxWorldGate *world_gate = world_raw;
    RenderFxActor *source = source_raw;

    (void)target_raw;
    (void)evt_kind;
    (void)pos_x;
    (void)pos_y;
    (void)pos_z;

    if ((world_gate->disabled == 0) && (source != NULL) && (source->kind == RENDER_FX_ACTOR_KIND_ACTIVE)) {
        WorldEvt_Update_0049(source, &source->state_flags_150, evt_param);
    }
}

void RenderFx_Update_0073(void *target_raw, s32 source_addr) {
    RenderFxActor *source = (RenderFxActor *)(uintptr_t)(u32)source_addr;

    (void)target_raw;

    if ((source != NULL) && (source->kind == RENDER_FX_ACTOR_KIND_ACTIVE)) {
        WorldEvt_Update_0050(source, &source->state_flags_150);
    }
}

void RenderFx_Update_0074(void *prev_node_raw, void *poly_raw) {
    RenderFxPathNode *prev_node = prev_node_raw;
    RenderFxNavPoly *poly = poly_raw;
    RenderFxPathContext *path_ctx;
    RenderFxPathNode *node;
    void *cand_raw = gRenderState_0063;
    RenderFxPathCandidate *candidates = cand_raw;
    void *center_raw = gRenderState_0074;
    Vec3f *center_vec = center_raw;
    s8 ordered_edges[3];
    s32 edge_idx;
    s32 i;

    if ((uintptr_t)&prev_node_raw < (uintptr_t)&gRenderState_0020) {
        return;
    }

    path_ctx = (RenderFxPathContext *)(uintptr_t)gRenderState_0078;
    if (path_ctx->node_count >= RENDER_FX_MAX_PATH_NODES) {
        return;
    }

    if (RenderFx_PolyOverlapsBounds2D(&path_ctx->bounds, poly) == 0) {
        return;
    }

    if (prev_node != NULL) {
        f32 total_cost = prev_node->cost + ActorFx_Update_0019(prev_node->poly, poly);

        gRenderState_0072 = prev_node->depth + 1;
        gRenderFloat_0075 = total_cost;
        if ((path_ctx->best_node != NULL) && (path_ctx->best_node->cost <= total_cost)) {
            return;
        }
    } else {
        gRenderFloat_0075 = 0.0f;
        gRenderState_0072 = 0;
    }

    node = path_ctx->next_node;
    path_ctx->next_node = node + 1;
    path_ctx->node_count++;
    node->poly = poly;
    node->parent = prev_node;
    node->depth = gRenderState_0072;
    node->cost = gRenderFloat_0075;

    if (poly == path_ctx->goal_poly) {
        if ((path_ctx->best_node == NULL) || (gRenderFloat_0075 < path_ctx->best_node->cost)) {
            path_ctx->best_node = node;
        }
        return;
    }

    gRenderState_0070 = 0;
    poly->flags |= RENDER_FX_POLY_VISITED_FLAG;

    for (edge_idx = 0; edge_idx < 3; edge_idx++) {
        RenderFxNavPoly *neighbor = poly->neighbors[edge_idx];

        gRenderState_0071 = edge_idx;
        gRenderState_0062 = (u32)(uintptr_t)neighbor;
        if ((neighbor != NULL) && ((neighbor->flags & RENDER_FX_POLY_VISITED_FLAG) == 0U)) {
            s32 back_edge;
            s32 is_mutual = 0;

            for (back_edge = 0; back_edge < 3; back_edge++) {
                gRenderState_0073 = back_edge;
                if (neighbor->neighbors[back_edge] == poly) {
                    is_mutual = 1;
                    break;
                }
            }

            gRenderState_0076 = is_mutual;
            if (is_mutual != 0) {
                void *traverse_result;

                ActorFx_Update_0049(neighbor, center_vec);
                traverse_result = RenderFx_Update_0083(
                    &path_ctx->sweep_ctx,
                    neighbor,
                    gRenderState_0073,
                    center_vec
                );
                gRenderState_0077 = (s32)(uintptr_t)traverse_result;
                if (traverse_result != NULL) {
                    f32 dist_sq;

                    Math_Calc_0007(center_vec, center_vec, &path_ctx->start_pos);
                    dist_sq = (center_vec->x * center_vec->x) +
                              (center_vec->y * center_vec->y) +
                              (center_vec->z * center_vec->z);
                    candidates[gRenderState_0070].edge_index = edge_idx;
                    candidates[gRenderState_0070].dist_sq = dist_sq;
                    gRenderFloat_0075 = dist_sq;
                    gRenderState_0070++;
                }
            }
        }
    }

    RenderFx_OrderCandidateEdges(gRenderState_0070, candidates, ordered_edges);

    for (i = 0; i < 3; i++) {
        if (ordered_edges[i] != -1) {
            RenderFx_Update_0074(node, poly->neighbors[ordered_edges[i]]);
        }
    }
}

s32 RenderFx_Update_0075(
    void *actor_raw,
    s32 target_x_bits,
    s32 target_y_bits,
    s32 target_z_bits,
    s32 target_poly_addr,
    s32 traversal_flags_addr,
    void *out_pos_raw
) {
    RenderFxActor *actor = actor_raw;
    RenderFxNavPoly *target_poly = (RenderFxNavPoly *)(uintptr_t)(u32)target_poly_addr;
    RenderFxMoveConfig *flags_cfg = (RenderFxMoveConfig *)(uintptr_t)(u32)traversal_flags_addr;
    Vec3f *out_pos = out_pos_raw;
    Vec3f target_pos;
    RenderFxNavPoly *actor_poly;
    RenderFxPathContext path_ctx;
    void *boot_raw = kBootTable_0028;
    const RenderFxBootConfig *boot_cfg = boot_raw;
    RenderFxPathNode *best_node;
    s32 vert_idx;

    target_pos.x = RenderFx_BitsToF32(target_x_bits);
    target_pos.y = RenderFx_BitsToF32(target_y_bits);
    target_pos.z = RenderFx_BitsToF32(target_z_bits);
    *out_pos = target_pos;

    if (actor->state_3c != 0) {
        return 1;
    }

    actor_poly = actor->poly;
    if ((actor_poly == NULL) || (target_poly == NULL) || (actor_poly == target_poly)) {
        return 1;
    }

    gRenderState_0078 = (u32)(uintptr_t)&path_ctx;
    path_ctx.actor = actor;
    path_ctx.goal_poly = actor_poly;
    path_ctx.start_pos = actor->pos;
    path_ctx.target_poly = target_poly;
    path_ctx.target_pos = target_pos;
    path_ctx.next_node = path_ctx.nodes;
    path_ctx.node_count = 0;
    path_ctx.best_node = NULL;

    path_ctx.bounds.min_x = actor->pos.x - RENDER_FX_PATH_SEARCH_MARGIN;
    path_ctx.bounds.max_x = actor->pos.x + RENDER_FX_PATH_SEARCH_MARGIN;
    path_ctx.bounds.min_z = actor->pos.z - RENDER_FX_PATH_SEARCH_MARGIN;
    path_ctx.bounds.max_z = actor->pos.z + RENDER_FX_PATH_SEARCH_MARGIN;

    for (vert_idx = 0; vert_idx < 3; vert_idx++) {
        ActorFx_Calc_0059(&path_ctx.bounds, 1, actor_poly->verts[vert_idx]);
    }

    path_ctx.sweep_ctx.actor = actor;
    path_ctx.sweep_ctx.config = flags_cfg;
    path_ctx.sweep_ctx.target_pos = target_pos;
    path_ctx.sweep_ctx.stop_table_loop = 0;
    path_ctx.sweep_ctx.reserved_a0 = 1;

    RenderFx_Update_0074(NULL, path_ctx.target_poly);
    ActorFx_Update_0050(path_ctx.target_poly);

    best_node = path_ctx.best_node;
    if (best_node == NULL) {
        return 0;
    }

    if (best_node->depth >= RENDER_FX_MIN_PATH_DEPTH) {
        s32 steps = (s32)((boot_cfg->flags >> 4) & 1U);

        while (steps != -1) {
            if (best_node->parent != NULL) {
                best_node = best_node->parent;
            }
            steps--;
        }

        ActorFx_Update_0049(best_node->poly, out_pos);
    }

    return 1;
}

s32 RenderFx_Update_0076(
    void *actor_raw,
    s32 excluded_poly_addr,
    s32 target_x_bits,
    s32 target_y_bits,
    s32 target_z_bits,
    s32 fallback_result,
    s32 move_cfg_addr,
    void *out_pos_raw
) {
    RenderFxActor *actor = actor_raw;
    RenderFxNavPoly *excluded_poly = (RenderFxNavPoly *)(uintptr_t)(u32)excluded_poly_addr;
    void *move_cfg = (RenderFxMoveConfig *)(uintptr_t)(u32)move_cfg_addr;
    Vec3f *out_pos = out_pos_raw;
    Vec3f target_pos;
    RenderFxNavPoly *poly;
    RenderFxNavPoly *best_neighbor;
    f32 best_dist_sq;
    void *boot_raw = kBootTable_0028;
    const RenderFxBootConfig *boot_cfg = boot_raw;
    u32 skip_excluded;
    s32 edge_idx;

    target_pos.x = RenderFx_BitsToF32(target_x_bits);
    target_pos.y = RenderFx_BitsToF32(target_y_bits);
    target_pos.z = RenderFx_BitsToF32(target_z_bits);
    *out_pos = target_pos;

    poly = actor->poly;
    if (poly == NULL) {
        return fallback_result;
    }

    best_neighbor = NULL;
    best_dist_sq = 0.0f;
    skip_excluded = (boot_cfg->flags >> 4) & 1U;

    for (edge_idx = 0; edge_idx < 3; edge_idx++) {
        RenderFxNavPoly *neighbor = poly->neighbors[edge_idx];
        Vec3f center;
        Vec3f delta;
        f32 dist_sq;

        if (neighbor == NULL) {
            continue;
        }
        if ((skip_excluded != 0U) && (neighbor == excluded_poly)) {
            continue;
        }

        ActorFx_Update_0049(neighbor, &center);
        Math_Calc_0007(&delta, &center, &target_pos);
        dist_sq = (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z);

        if ((best_dist_sq < dist_sq) &&
            (ActorFx_Update_0004(actor_raw, center.x, center.y, center.z, move_cfg) != 0)) {
            best_dist_sq = dist_sq;
            best_neighbor = neighbor;
            *out_pos = center;
        }
    }

    return (s32)(uintptr_t)best_neighbor;
}

s32 RenderFx_Update_0077(
    void *ctx_raw,
    void *poly_raw,
    void *target_pos_raw,
    void *excluded_poly_a_raw,
    void *excluded_poly_b_raw
) {
    RenderFxSweepContext *ctx = ctx_raw;
    RenderFxNavPoly *poly = poly_raw;
    RenderFxNavPoly *excluded_a = excluded_poly_a_raw;
    RenderFxNavPoly *excluded_b = excluded_poly_b_raw;
    RenderFxCircle2D circle;
    f32 check_radius;
    s32 edge_idx;

    if ((poly == excluded_a) || (poly == excluded_b)) {
        return 1;
    }

    check_radius = (f32)((f64)AnimPose_Update_0162(ctx->actor) * RENDER_FX_HALF_RADIUS_SCALE);
    RenderLight_Calc_0020(&circle, target_pos_raw, check_radius);

    for (edge_idx = 0; edge_idx < 3; edge_idx++) {
        RenderFxNavPoly *neighbor = poly->neighbors[edge_idx];
        Vec3f *v0;
        Vec3f *v1;
        s32 next_idx;

        if ((neighbor == excluded_a) || (neighbor == excluded_b)) {
            continue;
        }
        if (RenderFx_Update_0083(ctx_raw, poly, edge_idx, target_pos_raw) != NULL) {
            continue;
        }

        next_idx = (edge_idx == 2) ? 0 : (edge_idx + 1);
        v0 = poly->verts[edge_idx];
        v1 = poly->verts[next_idx];

        if ((RenderLight_Calc_0021(&circle, v0) != 0) ||
            (RenderLight_Calc_0021(&circle, v1) != 0) ||
            (RenderLight_Update_0022(&circle, v0, v1) != 0)) {
            return 0;
        }
    }

    return 1;
}

s32 RenderFx_Update_0078(void *actor_raw, f32 target_x, f32 target_y, f32 target_z, void *config_raw) {
    RenderFxActor *actor = actor_raw;
    RenderFxMoveConfig *config = config_raw;
    RenderFxSceneEntry *scene_entry = RenderSet_Update_0012(&gSceneRegistry, actor->poly);
    void *timing_raw = kCameraTable_0008;
    const RenderFxFrameTiming *timing = timing_raw;
    RenderFxAnimScratch *anim_scratch = (RenderFxAnimScratch *)(uintptr_t)gAnimState_0031;
    RenderFxSweepContext sweep;
    f32 dt;
    f32 rem_scale;
    f32 start_y;
    s32 max_steps;
    s32 use_physics;
    s32 iter_count;
    s32 hit_count;
    s32 continue_sweep;

    if ((config_raw != &gRenderState_0097) &&
        (config_raw != &gRenderState_0084) &&
        (config_raw != &gRenderState_0080) &&
        (config_raw != &gRenderState_0083)) {
        actor->state_3c = 0;
        if (actor->kind == RENDER_FX_ACTOR_KIND_ACTIVE) {
            actor->state_flags_150 &= ~RENDER_FX_ACTOR_CLEAR_STATE_MASK;
        }
    }

    WorldEvt_Get_0002(config_raw);

    iter_count = 0;
    hit_count = 0;
    rem_scale = RENDER_FX_UNIT_SCALE;
    dt = (f32)((f64)timing->frame_step * RENDER_FX_FRAME_DT_SCALE);

    sweep.actor = actor;
    sweep.config = config;
    sweep.target_pos.x = target_x;
    sweep.target_pos.y = target_y;
    sweep.target_pos.z = target_z;
    sweep.stop_table_loop = 0;
    sweep.reserved_a0 = 0;
    sweep.cache_mode = 0;

    max_steps = 1;
    if ((config->flags_00 & RENDER_FX_CONFIG_SINGLE_STEP) == 0U) {
        max_steps = ((config->flags_00 & RENDER_FX_CONFIG_TRIPLE_STEP) != 0U) ? 3 : 2;
    }

    use_physics = (((config->flags_00 & RENDER_FX_CONFIG_USE_PHYSICS) != 0U) && (dt != 0.0f)) ? 1 : 0;
    sweep.update_vel = use_physics;
    start_y = actor->pos.y;

    if (use_physics != 0) {
        f32 drag = config->drag_14;
        f32 drag_coeff;
        f32 max_drag;
        Vec3f accel;
        f32 half_dt;

        if ((config->alt_drag_18 != drag) &&
            (actor->poly != NULL) &&
            ((actor->poly->flags & RENDER_FX_POLY_FLOOR_FLAG) != 0U) &&
            (scene_entry != NULL) &&
            (start_y < scene_entry->height_20)) {
            drag = config->alt_drag_18;
        }

        drag_coeff = drag * RENDER_FX_DRAG_FPS;
        max_drag = RENDER_FX_UNIT_SCALE / dt;
        if (drag_coeff > max_drag) {
            drag_coeff = max_drag;
        }

        if (drag_coeff == 0.0f) {
            accel.x = 0.0f;
            accel.y = config->gravity_08;
            accel.z = 0.0f;
        } else {
            accel.x = -actor->vel.x * drag_coeff;
            accel.y = (-actor->vel.y * drag_coeff) + config->gravity_08;
            accel.z = -actor->vel.z * drag_coeff;
        }

        half_dt = dt * RENDER_FX_HALF_STEP;
        sweep.target_pos.x += (actor->vel.x + (accel.x * half_dt)) * dt;
        sweep.target_pos.y += (actor->vel.y + (accel.y * half_dt)) * dt;
        sweep.target_pos.z += (actor->vel.z + (accel.z * half_dt)) * dt;

        actor->vel.x += accel.x * dt;
        actor->vel.y += accel.y * dt;
        actor->vel.z += accel.z * dt;
        anim_scratch->vel_d8 = actor->vel;
    }

    if ((actor->pos.x == sweep.target_pos.x) &&
        (actor->pos.y == sweep.target_pos.y) &&
        (actor->pos.z == sweep.target_pos.z)) {
        return 0;
    }

    sweep.check_scene = (scene_entry == NULL) ? 0 : (s32)(scene_entry->flags_44 & RENDER_FX_SCENE_CHECK_FLAG);
    sweep.update_pos = (max_steps > 1) ? 1 : 0;
    RenderLight_Update_0001(&sweep);

    if ((sweep.active_flag != 0) && (use_physics != 0)) {
        f32 scale_factor = 0.0f;

        if (config->scale_10 <= RENDER_FX_UNIT_SCALE) {
            scale_factor = RENDER_FX_UNIT_SCALE - config->scale_10;
        }
        Math_Calc_0008(&actor->vel, &actor->vel, scale_factor);
    }

    do {
        void *table_raw = kRenderTable_0010;
        RenderFxSweepStepFn *step_fns = table_raw;
        s32 fn_idx = 0;

        RenderLight_Calc_0002(&sweep.best_t);
        Math_Calc_0007(&sweep.delta, &sweep.target_pos, &actor->pos);

        if (use_physics != 0) {
            sweep.out_vel = actor->vel;
        }

        while ((step_fns[fn_idx] != NULL) && (sweep.stop_table_loop == 0)) {
            step_fns[fn_idx](&sweep);
            fn_idx++;
        }

        switch (sweep.response_mode) {
        case RENDER_FX_RESP_NONE:
            actor->pos = sweep.target_pos;
            break;
        case RENDER_FX_RESP_HIT_A:
        case RENDER_FX_RESP_HIT_B:
            hit_count++;
            /* fallthrough */
        case RENDER_FX_RESP_ADJUST:
            actor->pos = sweep.hit_pos;
            RenderLight_Get_0003(&sweep.best_t, actor);
            if (use_physics != 0) {
                actor->vel = sweep.out_vel;
            }
            sweep.cache_mode = sweep.hit_kind;
            sweep.cached_source = sweep.hit_source;
            sweep.cached_radius = sweep.hit_radius;
            break;
        default:
            break;
        }

        if (((config->flags_00 & RENDER_FX_CONFIG_STOP_ON_HIT) != 0U) && (anim_scratch->stop_on_hit_flag_9c != 0U)) {
            return hit_count;
        }

        rem_scale -= sweep.best_t * rem_scale;
        if (sweep.active_flag != 0) {
            f32 floor_y = AnimPose_Update_0167(actor, NULL);

            if (actor->pos.y > floor_y) {
                floor_y = actor->pos.y;
            }
            actor->pos.y = floor_y;
        }

        continue_sweep = ((sweep.response_mode == RENDER_FX_RESP_ADJUST) ||
                          (sweep.response_mode == RENDER_FX_RESP_HIT_B));
        if (continue_sweep) {
            sweep.target_pos = sweep.out_pos;
            sweep.update_pos = ((hit_count + 1) < max_steps) ? 1 : 0;
            RenderLight_Update_0001(&sweep);
        }

        iter_count++;
    } while (continue_sweep && (iter_count < RENDER_FX_MAX_SWEEP_ITERS) && (hit_count < max_steps));

    if (((s32)config->slot_05 != 0) &&
        ((config->flags_00 & RENDER_FX_CONFIG_NO_FLOOR_SNAP) == 0U) &&
        (RenderLight_Update_0004(&sweep, actor->poly) != 0)) {
        s32 clamp_to_target_y = 0;
        f32 floor_y;

        if (RENDER_FX_MIN_REM_SCALE < rem_scale) {
            if (sweep.hit_out_pos == &anim_scratch->vec_08) {
                clamp_to_target_y = ((config->slot_04 ^ 1) != 0) ? 1 : 0;
            } else if (sweep.hit_out_pos == &anim_scratch->slot_a0) {
                clamp_to_target_y = ((config->slot_05 ^ 1) != 0) ? 1 : 0;
            }
        }

        floor_y = AnimPose_Update_0167(actor, NULL);
        if (clamp_to_target_y != 0) {
            actor->pos.y = (floor_y < sweep.target_pos.y) ? sweep.target_pos.y : floor_y;
        } else {
            actor->pos.y = (floor_y < actor->pos.y) ? actor->pos.y : floor_y;
        }
    }

    if ((sweep.active_flag != 0) && (use_physics != 0) && (dt != 0.0f) && (config->gravity_08 != 0.0f)) {
        f32 dy = actor->pos.y - start_y;

        if (dy < RENDER_FX_MAX_STEP_DY) {
            actor->vel.y = dy / dt;
        }
    }

    return hit_count;
}
