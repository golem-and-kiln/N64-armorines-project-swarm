/* Ray-vs-AABB, ray-vs-cylinder, and plane collision response helpers for actor/particle sweeps. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/ray_aabb_cylinder_response.h"

#define RENDER_FX_MIN_T_CLAMP          (-0.20000000298023224f)
#define RENDER_FX_BOUNCE_DIST_SQ_LIMIT 16.777217864990234f
#define RENDER_FX_BOUNCE_HORIZ_LIMIT   1.0485761165618896f
#define RENDER_FX_SLIDE_BLEND_ALPHA    0.25f
#define RENDER_FX_SURFACE_NUDGE_DIST   0.20479999482631683f

/* Compute normalized slab entry parameter for a single axis, returning 1 if t < best_t. */
static s32 RenderFx_ComputeSlabEntryT(f32 start, f32 end, f32 bound_min, f32 bound_max,
                                      f32 best_t, f32 *out_t) {
    f32 num;
    f32 den;
    f32 t;

    if (start == end) {
        return 0;
    }
    if (start < end) {
        num = bound_min - start;
        den = end - start;
    } else {
        num = start - bound_max;
        den = start - end;
    }
    t = num / den;
    if (!(t < best_t)) {
        return 0;
    }
    *out_t = t;
    return 1;
}

/* Normalize src into out_unit; returns 0 if src has zero length. */
static s32 RenderFx_NormalizeVec3(Vec3f *out_unit, Vec3f *src) {
    f32 len = sqrtf((src->x * src->x) + (src->y * src->y) + (src->z * src->z));

    if (len == 0.0f) {
        return 0;
    }
    Math_Calc_0008(out_unit, src, 1.0f / len);
    return 1;
}

/* Compute post-collision slide vector for velocity or remaining displacement. */
static void RenderFx_ComputeSlideVec(Vec3f *out_vec, Vec3f *in_vec, Vec3f *unit_normal,
                                     s32 response_type, f32 offset_dist) {
    if (response_type == RENDER_FX_RESP_SLIDE) {
        Math_Calc_0013(out_vec, in_vec, unit_normal);
        Math_Calc_0008(out_vec, out_vec, 1.0f - offset_dist);
    } else if (response_type == RENDER_FX_RESP_SLIDE_CONST) {
        Math_Update_0015(out_vec, in_vec, unit_normal);
    } else {
        Vec3f proj_vec;
        Vec3f preserve_vec;

        Math_Calc_0013(&proj_vec, in_vec, unit_normal);
        Math_Update_0015(&preserve_vec, in_vec, unit_normal);
        Math_Calc_0009(out_vec, RENDER_FX_SLIDE_BLEND_ALPHA, &proj_vec, &preserve_vec);
        Math_Calc_0008(out_vec, out_vec, 1.0f - offset_dist);
    }
}

s32 RenderFx_Calc_0079(void *sweep_raw, void *box_raw, void *out_t_raw) {
    const RenderFxSweepContext *sweep = sweep_raw;
    const BBox3f *box = box_raw;
    f32 *out_t = out_t_raw;
    const Vec3f *start = &sweep->actor->pos;
    const Vec3f *end = &sweep->target_pos;
    f32 t;

    if ((start->x <= box->max.x) && (start->y <= box->max.y) && (start->z <= box->max.z) &&
        (box->min.x <= start->x) && (box->min.y <= start->y) && (box->min.z <= start->z)) {
        *out_t = 0.0f;
        return 1;
    }

    if (RenderFx_ComputeSlabEntryT(start->x, end->x, box->min.x, box->max.x, sweep->best_t, &t) != 0) {
        f32 hit_y = start->y + (t * sweep->delta.y);
        f32 hit_z = start->z + (t * sweep->delta.z);

        if ((box->min.y <= hit_y) && (hit_y <= box->max.y) &&
            (box->min.z <= hit_z) && (hit_z <= box->max.z)) {
            *out_t = t;
            return 1;
        }
    }

    if (RenderFx_ComputeSlabEntryT(start->y, end->y, box->min.y, box->max.y, sweep->best_t, &t) != 0) {
        f32 hit_x = start->x + (t * sweep->delta.x);
        f32 hit_z = start->z + (t * sweep->delta.z);

        if ((box->min.x <= hit_x) && (hit_x <= box->max.x) &&
            (box->min.z <= hit_z) && (hit_z <= box->max.z)) {
            *out_t = t;
            return 1;
        }
    }

    if (RenderFx_ComputeSlabEntryT(start->z, end->z, box->min.z, box->max.z, sweep->best_t, &t) != 0) {
        f32 hit_x = start->x + (t * sweep->delta.x);
        f32 hit_y = start->y + (t * sweep->delta.y);

        if ((box->min.x <= hit_x) && (hit_x <= box->max.x) &&
            (box->min.y <= hit_y) && (hit_y <= box->max.y)) {
            *out_t = t;
            return 1;
        }
    }

    return 0;
}

s32 RenderFx_Calc_0080(void *sweep_raw, void *bounds_raw, void *out_t_raw) {
    const RenderFxSweepContext *sweep = sweep_raw;
    const RenderFxBounds2D *bounds = bounds_raw;
    f32 *out_t = out_t_raw;
    const Vec3f *start = &sweep->actor->pos;
    const Vec3f *end = &sweep->target_pos;
    f32 t;

    if ((start->x <= bounds->max_x) && (start->z <= bounds->max_z) &&
        (bounds->min_x <= start->x) && (bounds->min_z <= start->z)) {
        *out_t = 0.0f;
        return 1;
    }

    if (RenderFx_ComputeSlabEntryT(start->x, end->x, bounds->min_x, bounds->max_x, sweep->best_t, &t) != 0) {
        f32 hit_z = start->z + (t * sweep->delta.z);

        if ((bounds->min_z <= hit_z) && (hit_z <= bounds->max_z)) {
            *out_t = t;
            return 1;
        }
    }

    if (RenderFx_ComputeSlabEntryT(start->z, end->z, bounds->min_z, bounds->max_z, sweep->best_t, &t) != 0) {
        f32 hit_x = start->x + (t * sweep->delta.x);

        if ((bounds->min_x <= hit_x) && (hit_x <= bounds->max_x)) {
            *out_t = t;
            return 1;
        }
    }

    return 0;
}

s32 RenderFx_Dispatch_0081(void *sweep_raw, void *normal_raw, void *plane_point_raw,
                           s32 front_face_only, s32 response_type, f32 offset_dist,
                           s32 allow_negative_t) {
    RenderFxSweepContext *sweep = sweep_raw;
    Vec3f *plane_normal = normal_raw;
    Vec3f *plane_point = plane_point_raw;
    RenderFxAnimScratch *anim_scratch;
    uintptr_t anim_addr;
    Vec3f diff;
    Vec3f unit_normal;
    f32 denom;
    f32 numer;
    f32 t;

    if (response_type == 0) {
        return 0;
    }

    if ((sweep->cache_mode == RENDER_FX_SWEEP_CACHE_PLANE) &&
        (sweep->cached_source.x == plane_normal->x) &&
        (sweep->cached_source.y == plane_normal->y) &&
        (sweep->cached_source.z == plane_normal->z)) {
        return 0;
    }

    denom = (plane_normal->x * sweep->delta.x) +
            (plane_normal->y * sweep->delta.y) +
            (plane_normal->z * sweep->delta.z);
    if (denom == 0.0f) {
        return 0;
    }
    if ((front_face_only != 0) && (0.0f < denom)) {
        return 0;
    }

    Math_Calc_0007(&diff, plane_point, &sweep->actor->pos);
    numer = (plane_normal->x * diff.x) + (plane_normal->y * diff.y) + (plane_normal->z * diff.z);
    t = numer / denom;

    if (sweep->best_t <= t) {
        return 0;
    }
    if ((t < 0.0f) && (allow_negative_t == 0)) {
        return 0;
    }
    if (t < RENDER_FX_MIN_T_CLAMP) {
        t = RENDER_FX_MIN_T_CLAMP;
    }

    anim_addr = (u32)gAnimState_0031;
    anim_scratch = (RenderFxAnimScratch *)anim_addr;
    anim_scratch->hit_normal = *plane_normal;

    sweep->best_t = t;
    Math_Calc_0009(&sweep->hit_pos, t, &sweep->actor->pos, &sweep->target_pos);

    if (response_type == RENDER_FX_RESP_AUTO_STOP_SLIDE) {
        response_type = (sweep->slide_on_stop != 0) ? RENDER_FX_RESP_SLIDE : RENDER_FX_RESP_BOUNCE;
    }

    if (response_type == RENDER_FX_RESP_BOUNCE) {
        if (sweep->config->restitution < 1.0f) {
            f32 dx2 = sweep->delta.x * sweep->delta.x;
            f32 dy2 = sweep->delta.y * sweep->delta.y;
            f32 dz2 = sweep->delta.z * sweep->delta.z;

            if ((dx2 + dy2 + dz2) < RENDER_FX_BOUNCE_DIST_SQ_LIMIT) {
                response_type = ((dx2 + dz2) < RENDER_FX_BOUNCE_HORIZ_LIMIT)
                                    ? RENDER_FX_RESP_STOP
                                    : RENDER_FX_RESP_SLIDE;
            }
        }
    }

    switch (response_type) {
        case RENDER_FX_RESP_PASSTHROUGH:
            sweep->hit_kind = RENDER_FX_HIT_KIND_SURFACE;
            sweep->response_mode = 1;
            if (sweep->update_vel != 0) {
                sweep->out_vel = sweep->actor->vel;
            }
            sweep->out_pos = sweep->target_pos;
            return 1;

        case RENDER_FX_RESP_STOP:
            sweep->hit_kind = RENDER_FX_HIT_KIND_SURFACE;
            sweep->response_mode = 2;
            if (sweep->update_vel != 0) {
                sweep->out_vel.x = 0.0f;
                sweep->out_vel.y = 0.0f;
                sweep->out_vel.z = 0.0f;
            }
            return 1;

        case RENDER_FX_RESP_BOUNCE:
            sweep->hit_kind = RENDER_FX_HIT_KIND_SURFACE;
            if (((sweep->update_vel != 0) || (sweep->update_pos != 0)) &&
                (RenderFx_NormalizeVec3(&unit_normal, plane_normal) == 0)) {
                return 0;
            }
            if (sweep->update_vel != 0) {
                Vec3f bounce_vel;

                Math_Calc_0012(&bounce_vel, &sweep->actor->vel, &unit_normal, sweep->config->restitution);
                sweep->out_vel = bounce_vel;
                Math_Calc_0008(&sweep->out_vel, &sweep->out_vel, (f32)(1.0 - (f64)offset_dist));
            }
            if (sweep->update_pos != 0) {
                Vec3f rem_delta;
                Vec3f bounce_delta;

                sweep->response_mode = 3;
                Math_Calc_0008(&rem_delta, &sweep->delta, 1.0f - t);
                Math_Calc_0012(&bounce_delta, &rem_delta, &unit_normal, sweep->config->restitution);
                Math_Calc_0008(&bounce_delta, &bounce_delta, 1.0f - offset_dist);
                Math_Calc_0006(&sweep->out_pos, &sweep->hit_pos, &bounce_delta);
            } else {
                sweep->response_mode = 2;
            }
            return 1;

        case RENDER_FX_RESP_SLIDE:
        case RENDER_FX_RESP_SLIDE_CONST:
        case RENDER_FX_RESP_SLIDE_BLEND:
            sweep->hit_kind = RENDER_FX_HIT_KIND_PLANE;
            sweep->hit_source = *plane_normal;
            if (((sweep->update_vel != 0) || (sweep->update_pos != 0)) &&
                (RenderFx_NormalizeVec3(&unit_normal, plane_normal) == 0)) {
                return 0;
            }
            if (sweep->update_vel != 0) {
                RenderFx_ComputeSlideVec(&sweep->out_vel, &sweep->actor->vel, &unit_normal,
                                         response_type, offset_dist);
            }
            if (sweep->update_pos != 0) {
                Vec3f rem_delta;
                Vec3f slide_delta;
                Vec3f nudge;

                sweep->response_mode = 3;
                Math_Calc_0008(&rem_delta, &sweep->delta, 1.0f - t);
                RenderFx_ComputeSlideVec(&slide_delta, &rem_delta, &unit_normal,
                                         response_type, offset_dist);
                Math_Calc_0006(&sweep->out_pos, &sweep->hit_pos, &slide_delta);
                Math_Calc_0008(&nudge, &unit_normal, RENDER_FX_SURFACE_NUDGE_DIST);
                Math_Calc_0006(&sweep->out_pos, &sweep->out_pos, &nudge);
            } else {
                sweep->response_mode = 2;
            }
            return 1;

        default:
            return 1;
    }
}

s32 RenderFx_Update_0082(void *sweep_raw, void *center_raw, f32 radius, s32 check_height,
                         f32 max_y, f32 min_y, s32 require_toward, s32 response_type,
                         f32 offset_dist, s32 allow_negative_t) {
    RenderFxSweepContext *sweep = sweep_raw;
    const Vec3f *center = center_raw;
    f32 offset_x;
    f32 offset_z;
    f32 horiz_len;
    f32 inv_horiz_len;
    f32 dir_x;
    f32 dir_z;
    f32 proj;
    f32 perp_x;
    f32 perp_z;
    f32 discriminant;
    f32 t;
    Vec3f hit_pos;
    Vec3f normal;

    if ((sweep->cache_mode == RENDER_FX_SWEEP_CACHE_CYLINDER) &&
        (sweep->cached_radius == radius) &&
        (sweep->cached_source.x == center->x) &&
        (sweep->cached_source.y == center->y) &&
        (sweep->cached_source.z == center->z)) {
        return 0;
    }

    offset_x = center->x - sweep->actor->pos.x;
    offset_z = center->z - sweep->actor->pos.z;
    if ((require_toward != 0) &&
        (((offset_x * sweep->delta.x) + (offset_z * sweep->delta.z)) < 0.0f)) {
        return 0;
    }

    horiz_len = sqrtf((sweep->delta.x * sweep->delta.x) + (sweep->delta.z * sweep->delta.z));
    if (horiz_len == 0.0f) {
        return 0;
    }

    inv_horiz_len = 1.0f / horiz_len;
    dir_x = sweep->delta.x * inv_horiz_len;
    dir_z = sweep->delta.z * inv_horiz_len;
    proj = (offset_x * dir_x) + (offset_z * dir_z);
    perp_x = offset_x - (dir_x * proj);
    perp_z = offset_z - (dir_z * proj);
    discriminant = (radius * radius) - ((perp_x * perp_x) + (perp_z * perp_z));
    if (!(discriminant > 0.0f)) {
        return 0;
    }

    t = (proj - sqrtf(discriminant)) * inv_horiz_len;
    if ((t < 0.0f) && (allow_negative_t == 0)) {
        return 0;
    }
    if (!(t < sweep->best_t)) {
        return 0;
    }

    Math_Calc_0009(&hit_pos, t, &sweep->actor->pos, &sweep->target_pos);
    if ((check_height != 0) && ((max_y < hit_pos.y) || (hit_pos.y < min_y))) {
        return 0;
    }

    normal.x = hit_pos.x - center->x;
    normal.y = 0.0f;
    normal.z = hit_pos.z - center->z;
    if (RenderFx_Dispatch_0081(sweep, &normal, &hit_pos, 0, response_type, offset_dist, 1) != 0) {
        sweep->hit_kind = RENDER_FX_HIT_KIND_CYLINDER;
        sweep->hit_source = *center;
        sweep->hit_radius = radius;
        return 1;
    }

    return 0;
}
