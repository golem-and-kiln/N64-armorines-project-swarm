/* Light/shadow projection queries and planar quad geometry tests (containment, ray intersection, height). */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/light_shadow_planar_quads.h"

static f32 RenderLight_DotVec3f(const Vec3f *lhs, const Vec3f *rhs) {
    return (lhs->x * rhs->x) + (lhs->y * rhs->y) + (lhs->z * rhs->z);
}

static f32 RenderLight_BitsToF32(s32 bits) {
    union {
        s32 i;
        f32 f;
    } converter;

    converter.i = bits;
    return converter.f;
}

static void RenderLight_ComputeQuadNormal(RenderLightQuad *quad) {
    Vec3f edge_a;
    Vec3f edge_b;

    Math_Calc_0007(&edge_a, &quad->verts[1], &quad->verts[0]);
    Math_Calc_0007(&edge_b, &quad->verts[2], &quad->verts[1]);
    Math_Calc_0010(&quad->normal, &edge_a, &edge_b);
}

static void RenderLight_SetQuadFromBox(
    RenderLightQuad *quad,
    const RenderLightBoxCorners *box,
    s32 i0,
    s32 i1,
    s32 i2,
    s32 i3
) {
    quad->verts[0] = box->corners[i0];
    quad->verts[1] = box->corners[i1];
    quad->verts[2] = box->corners[i2];
    quad->verts[3] = box->corners[i3];
    RenderLight_ComputeQuadNormal(quad);
}

static s32 RenderLight_IsPointBehindPlane(RenderLightQuad *quad, void *point_raw) {
    Vec3f diff;

    Math_Calc_0007(&diff, point_raw, &quad->verts[0]);
    if (RenderLight_DotVec3f(&quad->normal, &diff) < 0.0f) {
        return 1;
    }
    return 0;
}

static s32 RenderLight_IntersectRayPlane(
    RenderLightQuad *quad,
    void *start_raw,
    void *end_raw,
    f32 *out_t
) {
    Vec3f ray_dir;
    f32 denom;

    Math_Calc_0007(&ray_dir, end_raw, start_raw);
    denom = RenderLight_DotVec3f(&quad->normal, &ray_dir);
    if (denom < 0.0f) {
        Vec3f to_start;

        Math_Calc_0007(&to_start, start_raw, &quad->verts[0]);
        *out_t = -RenderLight_DotVec3f(&quad->normal, &to_start) / denom;
        return 1;
    }

    *out_t = 1.0f;
    return 0;
}

static s8 RenderLight_ResolveActiveFlag(const RenderLightParams *params, void *surface_raw) {
    void *entry_raw = RenderSet_Update_0012(&gSceneRegistry, surface_raw);
    const RenderLightSceneEntry *entry = entry_raw;

    if ((entry != NULL) && ((entry->flags_44 & RENDER_LIGHT_SCENE_NO_SHADOW) != 0U)) {
        return 0;
    }
    return params->active_06;
}

void RenderLight_Update_0001(void *query_raw) {
    RenderLightQuery *query = query_raw;
    const RenderLightParams *params = query->params;
    const RenderLightActor *actor;
    const RenderLightSurface *surface;
    Vec3f normal;
    Vec3f rel_pos;
    f32 actor_floor_y;
    f32 target_floor_y;
    f32 dot;
    s32 is_valid;
    s8 layer_active;

    if ((params->flags_00 & RENDER_LIGHT_FLAG_HIDDEN) != 0U) {
        query->active_flag = 0;
        return;
    }

    actor = query->actor;
    if (query->check_scene != 0) {
        layer_active = RenderLight_ResolveActiveFlag(query->params, actor->surface);
    } else {
        layer_active = params->active_06;
    }

    if (((query->params->flags_00 & RENDER_LIGHT_FLAG_ENABLED) == 0U) || (layer_active == 0)) {
        query->active_flag = 0;
        return;
    }

    ActorFx_Update_0025(&normal, actor->surface);
    if (ActorFx_Update_0016(actor->surface) != 0) {
        if (AnimPose_Get_0140(query->actor) != NULL) {
            if ((actor->surface->flags_02 & RENDER_LIGHT_SURFACE_PROJECT) == 0U) {
                query->active_flag = 0;
                return;
            }
            if (actor->kind_00 == RENDER_LIGHT_ACTOR_KIND_BIPED) {
                f32 sin_yaw = sinf(actor->yaw);
                f32 cos_yaw = cosf(actor->yaw);

                if (((normal.x * -sin_yaw) + (normal.z * -cos_yaw)) >= 0.0f) {
                    query->active_flag = 0;
                    return;
                }
            }
        } else if (((query->params->flags_00 & RENDER_LIGHT_FLAG_SURFACE_ALLOW) == 0U) &&
                   (AnimPose_Get_0141(query->actor) == NULL)) {
            query->active_flag = 0;
            return;
        }
    }

    actor_floor_y = ActorFx_Update_0027(actor->surface, actor->pos.x, actor->pos.z);
    surface = actor->surface;
    target_floor_y = ActorFx_Update_0027(actor->surface, query->target_pos.x, query->target_pos.z);
    if (surface != NULL) {
        Math_Calc_0007(&rel_pos, &query->target_pos, surface->v0);
    } else {
        rel_pos = query->target_pos;
    }

    dot = RenderLight_DotVec3f(&normal, &rel_pos);
    is_valid = (dot <= 0.0f) ? 1 : 0;
    query->active_flag = is_valid;
    if (is_valid != 0) {
        f32 dy = target_floor_y - actor_floor_y;
        f32 dx = query->target_pos.x - actor->pos.x;
        f32 dz = query->target_pos.z - actor->pos.z;
        f32 horiz_dist_sq = (dx * dx) + (dz * dz);
        f32 total_dist_sq = horiz_dist_sq + (dy * dy);
        f32 scale;

        if (total_dist_sq == 0.0f) {
            query->target_pos.y = actor_floor_y;
            return;
        }

        scale = sqrtf(horiz_dist_sq / total_dist_sq);
        query->target_pos.y = actor_floor_y + (scale * dy);
        query->target_pos.x = actor->pos.x + (scale * (query->target_pos.x - actor->pos.x));
        query->target_pos.z = actor->pos.z + (scale * (query->target_pos.z - actor->pos.z));
    }
}

void RenderLight_Calc_0002(void *hit_raw) {
    RenderLightHitResult *hit = hit_raw;

    hit->hit_count = 0;
    hit->out_pos = NULL;
    hit->out_surface = NULL;
    hit->out_flag_34 = NULL;
    hit->out_flag_3c = NULL;
    hit->hit_t = 1.0f;
}

void RenderLight_Get_0003(void *hit_raw, void *src_raw) {
    RenderLightHitResult *hit = hit_raw;
    const RenderLightHitSource *src = src_raw;

    if (hit->out_pos != NULL) {
        *hit->out_pos = src->pos;
    }
    if (hit->out_surface != NULL) {
        *hit->out_surface = src->surface_word;
    }
    if (hit->out_flag_34 != NULL) {
        *hit->out_flag_34 = hit->aux_hit_val_a_38;
    }
    if (hit->out_flag_3c != NULL) {
        *hit->out_flag_3c = hit->aux_hit_val_b_40;
    }
}

s8 RenderLight_Update_0004(void *query_raw, void *surface_raw) {
    const RenderLightQuery *query = query_raw;

    return RenderLight_ResolveActiveFlag(query->params, surface_raw);
}

void RenderLight_Update_0005(void *quad_raw) {
    RenderLightQuad *quad = quad_raw;

    RenderLight_ComputeQuadNormal(quad);
}

s32 RenderLight_Update_0006(void *quad_raw, void *point_raw) {
    RenderLightQuad *quad = quad_raw;

    return RenderLight_IsPointBehindPlane(quad, point_raw);
}

s32 RenderLight_Update_0007(void *quad_raw, void *point_a_raw, void *point_b_raw) {
    RenderLightQuad *quad = quad_raw;

    return RenderLight_IsPointBehindPlane(quad, point_a_raw) ^
           RenderLight_IsPointBehindPlane(quad, point_b_raw);
}

s32 RenderLight_Update_0008(void *quad_raw, void *start_raw, void *end_raw, void *out_t_raw) {
    RenderLightQuad *quad = quad_raw;
    f32 *out_t = out_t_raw;

    return RenderLight_IntersectRayPlane(quad, start_raw, end_raw, out_t);
}

s32 RenderLight_Update_0009(void *quad_raw, void *start_raw, void *end_raw, s32 out_pos_addr) {
    RenderLightQuad *quad = quad_raw;
    Vec3f *out_pos = (Vec3f *)(uintptr_t)(u32)out_pos_addr;
    f32 hit_t;

    if (RenderLight_IntersectRayPlane(quad, start_raw, end_raw, &hit_t) == 0) {
        return 0;
    }

    Math_Calc_0009(out_pos, hit_t, start_raw, end_raw);
    return 1;
}

/* Note: in the original binary, an unreferenced YZ-plane point-in-quad helper follows this function's return. */
s32 RenderLight_Update_0010(void *quad_raw, s32 px_bits, s32 py_bits, s32 pz_bits) {
    RenderLightQuad *quad = quad_raw;
    Vec3f point;
    s32 idx;

    point.x = RenderLight_BitsToF32(px_bits);
    point.y = RenderLight_BitsToF32(py_bits);
    point.z = RenderLight_BitsToF32(pz_bits);

    for (idx = 0; idx < 4; idx++) {
        s32 next_idx = (idx == 3) ? 0 : (idx + 1);
        Vec3f edge;
        Vec3f to_point;

        Math_Calc_0007(&edge, &quad->verts[next_idx], &quad->verts[idx]);
        Math_Calc_0007(&to_point, &point, &quad->verts[idx]);
        if (RenderLight_DotVec3f(&edge, &to_point) < 0.0f) {
            return 0;
        }
    }

    return 1;
}

/* Note: in the original binary, an unreferenced XY-plane point-in-quad helper follows this function's return. */
s32 RenderLight_Calc_0011(void *quad_raw, f32 px, f32 pz) {
    const RenderLightQuad *quad = quad_raw;
    s32 idx;

    for (idx = 0; idx < 4; idx++) {
        s32 next_idx = (idx + 1) & 3;
        const Vec3f *va;
        const Vec3f *vb;
        f32 cross_2d;

        if (quad->normal.y < 0.0f) {
            va = &quad->verts[next_idx];
            vb = &quad->verts[idx];
        } else {
            va = &quad->verts[idx];
            vb = &quad->verts[next_idx];
        }

        cross_2d = ((vb->z - va->z) * (px - va->x)) + ((va->x - vb->x) * (pz - va->z));
        if (cross_2d <= 0.0f) {
            return 0;
        }
    }

    return 1;
}

f32 RenderLight_Calc_0012(void *quad_raw, f32 px, f32 pz) {
    const RenderLightQuad *quad = quad_raw;
    Vec3f normal = quad->normal;

    if (normal.y != 0.0f) {
        Vec3f v0 = quad->verts[0];

        return (((v0.z - pz) * normal.z) + ((v0.x - px) * normal.x) + (v0.y * normal.y)) / normal.y;
    }

    return (quad->verts[0].y + quad->verts[1].y + quad->verts[2].y + quad->verts[3].y) * 0.25f;
}

void RenderLight_Update_0013(s32 quad_addr, s32 offset_addr) {
    RenderLightQuad *quad = (RenderLightQuad *)(uintptr_t)(u32)quad_addr;
    Vec3f *offset = (Vec3f *)(uintptr_t)(u32)offset_addr;
    s32 idx;

    for (idx = 0; idx < 4; idx++) {
        Math_Calc_0006(&quad->verts[idx], &quad->verts[idx], offset);
    }
}

void RenderLight_Update_0014(void *quad_raw, void *box_raw) {
    RenderLightQuad *quad = quad_raw;
    const RenderLightBoxCorners *box = box_raw;

    RenderLight_SetQuadFromBox(quad, box, 0, 1, 2, 3);
}

void RenderLight_Update_0015(void *quad_raw, void *box_raw) {
    RenderLightQuad *quad = quad_raw;
    const RenderLightBoxCorners *box = box_raw;

    RenderLight_SetQuadFromBox(quad, box, 0, 3, 7, 4);
}

void RenderLight_Update_0016(void *quad_raw, void *box_raw) {
    RenderLightQuad *quad = quad_raw;
    const RenderLightBoxCorners *box = box_raw;

    RenderLight_SetQuadFromBox(quad, box, 2, 1, 5, 6);
}
