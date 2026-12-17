/* Actor movement collision probes, line-of-sight checks, and floor/ceiling polygon slope and intersection math. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/movement_collision_probes.h"

static s32 ActorFx_FloatToBits(f32 value) {
    s32 bits = 0;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void ActorFx_EnsureCeilingNormalCached(const ActorFxSurfacePoly *poly) {
    void *cache_raw = kActorTable_0042;
    ActorFxPolyCache *cached_poly = cache_raw;
    void *normal_raw = gActorState_0061;
    Vec3f *cached_normal = normal_raw;

    if (poly != cached_poly->poly) {
        const ActorFxSurfaceVertex *v0 = poly->verts[0];
        const ActorFxSurfaceVertex *v1 = poly->verts[1];
        const ActorFxSurfaceVertex *v2 = poly->verts[2];
        Vec3f edge_01;
        Vec3f edge_12;

        edge_01.x = v1->x - v0->x;
        edge_01.y = v1->ceil_y - v0->ceil_y;
        edge_01.z = v1->z - v0->z;

        edge_12.x = v2->x - v1->x;
        edge_12.y = v2->ceil_y - v1->ceil_y;
        edge_12.z = v2->z - v1->z;

        Math_Calc_0010(cached_normal, &edge_12, &edge_01);
    }

    cached_poly->poly = poly;
}

static void ActorFx_EnsureFloorNormalCached(const ActorFxSurfacePoly *poly) {
    void *cache_raw = kActorTable_0044;
    ActorFxPolyCache *cached_poly = cache_raw;
    void *normal_raw = gActorState_0065;
    Vec3f *cached_normal = normal_raw;

    if (poly != cached_poly->poly) {
        Vec3f edge_01;
        Vec3f edge_12;

        Math_Calc_0007(&edge_01, poly->verts[1], poly->verts[0]);
        Math_Calc_0007(&edge_12, poly->verts[2], poly->verts[1]);
        Math_Calc_0010(cached_normal, &edge_01, &edge_12);
    }

    cached_poly->poly = poly;
}

static f32 ActorFx_SampleFloorHeight(const ActorFxSurfacePoly *poly, f32 world_x, f32 world_z) {
    void *normal_raw = gActorState_0065;
    const Vec3f *cached_normal = normal_raw;
    Vec3f normal;

    ActorFx_EnsureFloorNormalCached(poly);
    normal = *cached_normal;

    if (normal.y == 0.0f) {
        return (poly->verts[0]->y + poly->verts[1]->y + poly->verts[2]->y) * ACTOR_FX_THIRD;
    }

    {
        const ActorFxSurfaceVertex *v0 = poly->verts[0];

        return (((v0->z - world_z) * normal.z) + ((v0->x - world_x) * normal.x) + (v0->y * normal.y)) / normal.y;
    }
}

void ActorFx_Update_0001(void *actor_raw, f32 target_x, f32 target_z) {
    ActorFxActor *actor = actor_raw;
    s32 clear_bit_18 = (AnimPose_Get_0143(actor_raw) == 0);
    s32 clear_mask_30000 = (AnimPose_Get_0142(actor_raw) == 0);
    f32 start_floor_y = ActorFx_Update_0027(actor->header.surface, actor->header.pos.x, actor->header.pos.z);
    Vec3f saved_vel = actor->header.vel;
    f32 start_y = actor->header.pos.y;
    f32 height_offset = start_y - start_floor_y;
    s32 saved_move_flags = gActorState_0056;
    u32 updated_flags = (u32)saved_move_flags;

    actor->header.vel.x = 0.0f;
    actor->header.vel.y = 0.0f;
    actor->header.vel.z = 0.0f;

    if (clear_bit_18 != 0) {
        updated_flags &= ~ACTOR_FX_MOVE_FLAG_BIT_18;
    } else {
        updated_flags |= ACTOR_FX_MOVE_FLAG_BIT_18;
    }

    if (clear_mask_30000 != 0) {
        updated_flags &= ~ACTOR_FX_MOVE_FLAG_MASK_30000;
    } else {
        updated_flags |= ACTOR_FX_MOVE_FLAG_MASK_30000;
    }

    gActorState_0056 = (s32)updated_flags;
    RenderFx_Update_0078(actor_raw, target_x, start_y, target_z, &gActorState_0056);
    gActorState_0056 = saved_move_flags;

    actor->header.vel = saved_vel;
    actor->header.pos.y =
        ActorFx_Update_0027(actor->header.surface, actor->header.pos.x, actor->header.pos.z) + height_offset;
}

s32 ActorFx_Update_0002(void *actor_raw, f32 target_x, f32 target_y, f32 target_z, void *out_cfg_raw) {
    ActorFxActor *actor = actor_raw;
    void *move_cfg;
    ActorFxMoveHeader saved_header;
    s32 sweep_result;

    if ((actor->header.active_type == ACTOR_FX_ACTIVE_TYPE) &&
        ((actor->status_flags & ACTOR_FX_STATUS_MASK_300000) != 0U)) {
        move_cfg = &gActorState_0056;
    } else {
        void *pose_flag_a = AnimPose_Get_0141(actor_raw);

        if (AnimPose_Get_0143(actor_raw) == 0) {
            if (pose_flag_a != NULL) {
                move_cfg = &gActorState_0054;
            } else {
                move_cfg = &gActorState_0056;
            }
        } else if (AnimPose_Get_0144(actor_raw) != NULL) {
            move_cfg = &gActorState_0053;
        } else {
            move_cfg = &gActorState_0055;
        }
    }

    if (out_cfg_raw != NULL) {
        void **out_cfg = out_cfg_raw;

        *out_cfg = move_cfg;
    }

    saved_header = actor->header;
    sweep_result = RenderFx_Update_0078(actor_raw, target_x, target_y, target_z, move_cfg);
    actor->header = saved_header;
    return sweep_result;
}

s32 ActorFx_Update_0003(void *actor_a_raw, void *actor_b_raw) {
    ActorFxActor *actor_a = actor_a_raw;
    const ActorFxActor *actor_b = actor_b_raw;
    ActorFxMoveHeader saved_header = actor_a->header;
    f32 height_a;
    f32 height_b;
    Vec3f target_pos;
    s32 hit_result;

    height_a = AnimPose_Dispatch_0119(actor_a_raw);
    actor_a->header.pos.y = (f32)((f64)actor_a->header.pos.y + ((f64)height_a * ACTOR_FX_EYE_HEIGHT_SCALE));

    target_pos = actor_b->header.pos;
    height_b = AnimPose_Dispatch_0119(actor_b_raw);
    target_pos.y = (f32)((f64)target_pos.y + ((f64)height_b * ACTOR_FX_EYE_HEIGHT_SCALE));

    hit_result = RenderFx_Update_0078(actor_a_raw, target_pos.x, target_pos.y, target_pos.z, &gRenderState_0080);
    actor_a->header = saved_header;
    return (hit_result == 0) ? 1 : 0;
}

s32 ActorFx_Update_0004(void *actor_raw, f32 target_x, f32 target_y, f32 target_z, void *move_cfg_raw) {
    ActorFxActor *actor = actor_raw;
    const ActorFxMoveConfig *src_cfg = move_cfg_raw;
    ActorFxMoveHeader saved_header = actor->header;
    ActorFxMoveConfig probe_cfg = *src_cfg;
    void *hit_raw = gRenderState_0085;
    const ActorFxMoveHitState *hit_state = hit_raw;

    probe_cfg.allow_step = 0U;
    probe_cfg.probe_mode = 1U;

    RenderFx_Update_0078(actor_raw, target_x, target_y, target_z, &probe_cfg);
    actor->header = saved_header;

    return ((hit_state->wall_hit == 0) && (hit_state->aux_hit_9c == 0)) ? 1 : 0;
}

void ActorFx_Update_0005(void *actor_raw) {
    ActorFxActor *actor = actor_raw;

    if (AnimPose_Update_0178(actor_raw) != ACTOR_FX_SURFACE_INVALID) {
        Hud_Update_0112(
            0,
            ActorFx_FloatToBits(actor->header.pos.x),
            ActorFx_FloatToBits(actor->header.pos.y),
            ActorFx_FloatToBits(actor->header.pos.z),
            0,
            -1
        );
        RenderSet_Update_0054(gSceneRegistry, 1, (s32)(uintptr_t)&actor->header.pos);
    }
}

void *ActorFx_Update_0006(void *out_normal_raw, void *poly_raw) {
    Vec3f *out_normal = out_normal_raw;
    const ActorFxSurfacePoly *poly = poly_raw;
    void *unit_cache_raw = kActorTable_0043;
    ActorFxPolyCache *cached_unit_poly = unit_cache_raw;
    void *unit_normal_raw = gActorState_0064;
    Vec3f *cached_unit_normal = unit_normal_raw;
    void *raw_normal_raw = gActorState_0061;
    const Vec3f *cached_raw_normal = raw_normal_raw;

    if (poly == NULL) {
        cached_unit_normal->x = 0.0f;
        cached_unit_normal->y = -1.0f;
        cached_unit_normal->z = 0.0f;
    } else if (poly != cached_unit_poly->poly) {
        ActorFx_EnsureCeilingNormalCached(poly);
        *cached_unit_normal = *cached_raw_normal;
        Math_Update_0011(cached_unit_normal);
    }

    *out_normal = *cached_unit_normal;
    cached_unit_poly->poly = poly;
    return out_normal;
}

f32 ActorFx_Update_0007(void *poly_raw, f32 world_x, f32 world_z) {
    const ActorFxSurfacePoly *poly = poly_raw;
    void *raw_normal_raw = gActorState_0061;
    const Vec3f *cached_normal = raw_normal_raw;
    Vec3f normal;

    if (poly == NULL) {
        return 0.0f;
    }

    ActorFx_EnsureCeilingNormalCached(poly);
    normal = *cached_normal;

    if (normal.y != 0.0f) {
        const ActorFxSurfaceVertex *v0 = poly->verts[0];

        return (((v0->z - world_z) * normal.z) + ((v0->x - world_x) * normal.x) + (v0->ceil_y * normal.y)) / normal.y;
    }

    return (poly->verts[0]->ceil_y + poly->verts[1]->ceil_y + poly->verts[2]->ceil_y) * ACTOR_FX_THIRD;
}

void *ActorFx_Update_0008(void *out_vec_raw, void *poly_raw, f32 slope_scale) {
    Vec3f *out_vec = out_vec_raw;
    const ActorFxSurfacePoly *poly = poly_raw;
    Vec3f result;

    if (poly == NULL) {
        result.x = 0.0f;
        result.y = 0.0f;
        result.z = 0.0f;
    } else {
        void *raw_normal_raw = gActorState_0065;
        const Vec3f *cached_normal = raw_normal_raw;
        Vec3f up_vec;
        Vec3f normal;
        Vec3f tangent;
        Vec3f slope_dir;
        f32 slide_mag;

        up_vec.x = 0.0f;
        up_vec.y = 1.0f;
        up_vec.z = 0.0f;

        ActorFx_EnsureFloorNormalCached(poly);
        normal = *cached_normal;

        Math_Calc_0010(&tangent, &normal, &up_vec);
        Math_Calc_0010(&slope_dir, &normal, &tangent);
        Math_Update_0011(&slope_dir);

        if (slope_dir.y > 0.0f) {
            Math_Calc_0008(&slope_dir, &slope_dir, -1.0f);
        }

        slide_mag = (-slope_dir.y) * (-slope_scale) * ACTOR_FX_SLOPE_SLIDE_SCALE;
        Math_Calc_0008(&result, &slope_dir, slide_mag);
    }

    *out_vec = result;
    return out_vec;
}

f32 ActorFx_Update_0009(void *poly_raw, f32 start_x, f32 start_z, f32 end_x, f32 end_z) {
    const ActorFxSurfacePoly *poly = poly_raw;
    f32 start_y;
    f32 end_y;

    if (poly == NULL) {
        return 1.0f;
    }

    start_y = ActorFx_SampleFloorHeight(poly, start_x, start_z);
    end_y = ActorFx_SampleFloorHeight(poly, end_x, end_z);

    if (start_y < end_y) {
        f32 dx = end_x - start_x;
        f32 dz = end_z - start_z;
        f32 dy = end_y - start_y;
        f32 horiz_sq = (dx * dx) + (dz * dz);
        f32 total_sq = horiz_sq + (dy * dy);

        if (total_sq != 0.0f) {
            return sqrtf(horiz_sq / total_sq);
        }
    }

    return 1.0f;
}

f32 ActorFx_Update_0010(void *poly_raw, f32 start_x, f32 start_z, f32 end_x, f32 end_z) {
    const ActorFxSurfacePoly *poly = poly_raw;
    f32 start_y;
    f32 end_y;
    f32 dx;
    f32 dz;
    f32 dy;
    f32 horiz_sq;
    f32 total_sq;

    if (poly == NULL) {
        return 0.0f;
    }

    start_y = ActorFx_SampleFloorHeight(poly, start_x, start_z);
    end_y = ActorFx_SampleFloorHeight(poly, end_x, end_z);

    dx = end_x - start_x;
    dz = end_z - start_z;
    dy = end_y - start_y;
    horiz_sq = (dx * dx) + (dz * dz);
    total_sq = horiz_sq + (dy * dy);

    if (total_sq == 0.0f) {
        return 0.0f;
    }

    {
        f32 cos_val = sqrtf(horiz_sq / total_sq);
        f32 pitch_angle;

        if (cos_val > 1.0f) {
            cos_val = 1.0f;
        } else if (cos_val < -1.0f) {
            cos_val = -1.0f;
        }

        pitch_angle = Math_Calc_0059(cos_val);
        if (!(start_y < end_y)) {
            pitch_angle = -pitch_angle;
        }
        return pitch_angle;
    }
}

s32 ActorFx_Update_0011(void *poly_raw, void *start_pos_raw, void *end_pos_raw, void *out_t_raw) {
    const ActorFxSurfacePoly *poly = poly_raw;
    f32 *out_t = out_t_raw;
    void *cache_raw = kActorTable_0044;
    ActorFxPolyCache *cached_poly = cache_raw;
    void *normal_raw = gActorState_0065;
    Vec3f *cached_normal = normal_raw;
    Vec3f normal;
    Vec3f seg_dir;
    Vec3f plane_pt;
    Vec3f rel_start;
    f32 denom;
    f32 hit_t;

    if (poly == NULL) {
        cached_normal->x = 0.0f;
        cached_normal->y = 1.0f;
        cached_normal->z = 0.0f;
        cached_poly->poly = NULL;
    } else {
        ActorFx_EnsureFloorNormalCached(poly);
    }

    normal = *cached_normal;
    Math_Calc_0007(&seg_dir, end_pos_raw, start_pos_raw);

    if (poly != NULL) {
        const ActorFxSurfaceVertex *v0 = poly->verts[0];

        plane_pt.x = v0->x;
        plane_pt.y = v0->y;
        plane_pt.z = v0->z;
    } else {
        plane_pt.x = 0.0f;
        plane_pt.y = 0.0f;
        plane_pt.z = 0.0f;
    }

    denom = (normal.x * seg_dir.x) + (normal.y * seg_dir.y) + (normal.z * seg_dir.z);
    if (denom >= 0.0f) {
        *out_t = 1.0f;
        return 0;
    }

    Math_Calc_0007(&rel_start, start_pos_raw, &plane_pt);
    hit_t = -((normal.x * rel_start.x) + (normal.y * rel_start.y) + (normal.z * rel_start.z)) / denom;
    *out_t = hit_t;

    return ((hit_t > 0.0f) && (hit_t < 1.0f)) ? 1 : 0;
}

s32 ActorFx_Update_0012(void *poly_raw, void *start_pos_raw, void *end_pos_raw, void *out_t_raw) {
    const ActorFxSurfacePoly *poly = poly_raw;
    f32 *out_t = out_t_raw;
    void *normal_raw = gActorState_0061;
    const Vec3f *cached_normal = normal_raw;
    Vec3f normal;
    Vec3f seg_dir;
    Vec3f plane_pt;
    Vec3f rel_start;
    f32 denom;
    f32 hit_t;

    if (poly == NULL) {
        return 0;
    }

    ActorFx_EnsureCeilingNormalCached(poly);
    normal = *cached_normal;
    Math_Calc_0007(&seg_dir, end_pos_raw, start_pos_raw);

    {
        const ActorFxSurfaceVertex *v0 = poly->verts[0];

        plane_pt.x = v0->x;
        plane_pt.y = v0->ceil_y;
        plane_pt.z = v0->z;
    }

    denom = (normal.x * seg_dir.x) + (normal.y * seg_dir.y) + (normal.z * seg_dir.z);
    if (denom >= 0.0f) {
        *out_t = 1.0f;
        return 0;
    }

    Math_Calc_0007(&rel_start, start_pos_raw, &plane_pt);
    hit_t = -((normal.x * rel_start.x) + (normal.y * rel_start.y) + (normal.z * rel_start.z)) / denom;
    *out_t = hit_t;

    return ((hit_t > 0.0f) && (hit_t < 1.0f)) ? 1 : 0;
}
