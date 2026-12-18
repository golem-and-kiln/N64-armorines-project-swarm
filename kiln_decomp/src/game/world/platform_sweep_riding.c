/* Platform collision volumes, sweep dispatch, riding motion, and actor event-state initialization. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/platform_sweep_riding.h"

/* Converts an IEEE-754 float value into its raw 32-bit integer bit pattern. */
static s32 WorldEvt_FloatToBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

/* Returns the active global collision hit scratch block referenced by gAnimState_0031. */
static WorldEvtHitScratch *WorldEvt_GetHitScratch(void) {
    return (WorldEvtHitScratch *)(uintptr_t)(u32)gAnimState_0031;
}

/* Clears all active collision hit slots in the global hit scratch block. */
static void WorldEvt_ResetHitScratch(WorldEvtHitScratch *scratch) {
    scratch->actor_00 = NULL;
    scratch->slot_14 = -1;
    scratch->slot_88 = 0;
    scratch->slot_9c = 0;
    scratch->slot_b0 = 0;
    scratch->slot_b4 = 0;
    scratch->slot_c4 = 0;
}

/* Applies landing response for a platform top quad and marks platform contact flags. */
static s32 WorldEvt_ApplyTopSurfaceHit(WorldEvtSweepQuery *query, WorldEvtActor *platform,
                                       WorldEvtActor *mover, WorldEvtQuad *top_quad) {
    f32 slope_factor = sinf(platform->state_150.pitch_12c) * cosf(platform->state_150.pitch_12c);

    if (RenderFx_Dispatch_0081(query, &top_quad->normal, top_quad, 0,
                               WORLD_EVT_RESP_SLIDE, slope_factor, 0) != 0) {
        u32 state_flags = platform->state_150.flags_00 | WORLD_EVT_PLATFORM_FLAG_STEPPED;

        platform->state_150.flags_00 = state_flags;
        if ((mover->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) &&
            ((mover->flags_e0 & WORLD_EVT_ACTOR_ORIENT_MASK) != 0U)) {
            platform->state_150.flags_00 = state_flags | WORLD_EVT_PLATFORM_FLAG_PLAYER_STEPPED;
        }
        mover->standing_actor_3c = platform;
        if (mover->vel.y < 0.0f) {
            mover->vel.y = 0.0f;
        }
        return 1;
    }

    return 0;
}

void WorldEvt_Update_0001(void) {
    void *scratch_raw = gRenderState_0085;
    void *preset_table_raw = LevelLoad_Calc_0054;

    gAnimState_0031 = (s32)(uintptr_t)scratch_raw;
    WorldEvt_Calc_0003(preset_table_raw);
}

void WorldEvt_Get_0002(void *unused_config) {
    (void)unused_config;
    WorldEvt_ResetHitScratch(WorldEvt_GetHitScratch());
}

s32 WorldEvt_Calc_0003(void *preset_table_raw) {
    const WorldEvtSweepPreset *preset = preset_table_raw;

    while (preset->target_config != NULL) {
        WorldEvtSweepConfig *dst = preset->target_config;

        WorldEvt_ResetHitScratch(WorldEvt_GetHitScratch());
        dst->flags_00 = preset->flags_04;
        dst->mode_04 = (s8)(u8)preset->mode_a_08;
        dst->mode_05 = (u8)preset->mode_b_0c;
        dst->mode_06 = (u8)preset->mode_c_10;
        dst->param_08 = preset->param_14;
        dst->param_0c = preset->param_18;
        dst->param_10 = preset->param_1c;
        dst->param_14 = preset->param_20;
        dst->param_18 = preset->param_24;
        preset++;
    }

    return 0;
}

void WorldEvt_Update_0004(void *platform_raw, void *box_raw, void *mover_raw) {
    WorldEvtActor *platform = platform_raw;
    WorldEvtBoxCorners *box = box_raw;
    WorldEvtActor *mover = mover_raw;
    const WorldEvtPlatformShape *shape = &platform->desc->body.platform;
    f32 min_x;
    f32 max_x;
    f32 min_z;
    f32 max_z;
    f32 top_y;
    f32 bottom_y;
    f32 half_x;
    f32 half_z;
    f32 bottom_offset;
    f32 half_yaw;
    f32 sin_half_yaw;
    Matrix4f world_mtx;
    Matrix4f pitch_mtx;
    Matrix4f rot_mtx;
    Quat4f yaw_quat;
    Quat4f combined_quat;

    if (shape->shape_kind_04 == WORLD_EVT_SHAPE_FLOOR_PLANE) {
        min_x = platform->pos.x - WORLD_EVT_PLANE_HALF_EXTENT;
        max_x = platform->pos.x + WORLD_EVT_PLANE_HALF_EXTENT;
        top_y = ActorFx_Update_0027(platform->surface, platform->pos.x, platform->pos.z) +
                WORLD_EVT_PLANE_SURFACE_EPSILON;
        min_z = platform->pos.z - WORLD_EVT_PLANE_HALF_EXTENT;
        max_z = platform->pos.z + WORLD_EVT_PLANE_HALF_EXTENT;
        bottom_y = top_y - WORLD_EVT_PLANE_HALF_EXTENT;

        box->corners[0].x = min_x;
        box->corners[1].x = max_x;
        box->corners[2].x = max_x;
        box->corners[3].x = min_x;
        box->corners[4].x = min_x;
        box->corners[5].x = max_x;
        box->corners[6].x = max_x;
        box->corners[7].x = min_x;

        box->corners[0].y = top_y;
        box->corners[1].y = top_y;
        box->corners[2].y = top_y;
        box->corners[3].y = top_y;
        box->corners[4].y = bottom_y;
        box->corners[5].y = bottom_y;
        box->corners[6].y = bottom_y;
        box->corners[7].y = bottom_y;

        box->corners[0].z = max_z;
        box->corners[1].z = max_z;
        box->corners[2].z = min_z;
        box->corners[3].z = min_z;
        box->corners[4].z = max_z;
        box->corners[5].z = max_z;
        box->corners[6].z = min_z;
        box->corners[7].z = min_z;
        return;
    }

    if (shape->shape_kind_04 == WORLD_EVT_SHAPE_CYLINDER) {
        if (mover != NULL) {
            half_z = shape->radius_08 + AnimPose_Dispatch_0120(mover);
        } else {
            half_z = shape->radius_08;
        }
        bottom_offset = 0.0f;
        half_x = half_z;
    } else {
        half_x = shape->width_0c * WORLD_EVT_HALF_SCALE;
        bottom_offset = 0.0f;
        half_z = shape->depth_14 * WORLD_EVT_HALF_SCALE;
        if (mover != NULL) {
            if ((mover->flags_e0 & WORLD_EVT_ACTOR_ORIENT_MASK) != 0U) {
                half_x += AnimPose_Dispatch_0120(mover) * WORLD_EVT_HALF_SCALE;
                bottom_offset = -AnimPose_Dispatch_0119(mover);
                half_z += AnimPose_Dispatch_0120(mover) * WORLD_EVT_HALF_SCALE;
            } else {
                half_x += AnimPose_Dispatch_0120(mover);
                bottom_offset = -AnimPose_Dispatch_0119(mover);
                half_z += AnimPose_Dispatch_0120(mover);
            }
        }
    }

    min_x = shape->local_center_18.x - half_x;
    max_x = shape->local_center_18.x + half_x;
    bottom_y = shape->local_center_18.y + bottom_offset;
    top_y = shape->local_center_18.y + shape->height_10;
    min_z = shape->local_center_18.z - half_z;
    max_z = shape->local_center_18.z + half_z;

    box->corners[0].x = min_x;
    box->corners[1].x = max_x;
    box->corners[2].x = max_x;
    box->corners[3].x = min_x;
    box->corners[4].x = min_x;
    box->corners[5].x = max_x;
    box->corners[6].x = max_x;
    box->corners[7].x = min_x;

    box->corners[0].y = top_y;
    box->corners[1].y = top_y;
    box->corners[2].y = top_y;
    box->corners[3].y = top_y;
    box->corners[4].y = bottom_y;
    box->corners[5].y = bottom_y;
    box->corners[6].y = bottom_y;
    box->corners[7].y = bottom_y;

    box->corners[0].z = max_z;
    box->corners[1].z = max_z;
    box->corners[2].z = min_z;
    box->corners[3].z = min_z;
    box->corners[4].z = max_z;
    box->corners[5].z = max_z;
    box->corners[6].z = min_z;
    box->corners[7].z = min_z;

    Math_Update_0039(&pitch_mtx, WorldEvt_FloatToBits(platform->state_150.pitch_12c));

    half_yaw = platform->yaw_5c * WORLD_EVT_HALF_SCALE;
    sin_half_yaw = sinf(half_yaw);
    yaw_quat.x = 0.0f;
    yaw_quat.y = sin_half_yaw;
    yaw_quat.z = 0.0f;
    gMathFloat_0003 = sin_half_yaw;
    yaw_quat.w = cosf(half_yaw);

    Math_Calc_0052(&combined_quat, &yaw_quat, &platform->rot_quat_4c);
    Math_Calc_0054(&combined_quat, &rot_mtx);
    CoreCtx_Calc_0023(&world_mtx, &pitch_mtx, &rot_mtx);
    Math_Calc_0036(&world_mtx, platform->pos.x, platform->pos.y, platform->pos.z);
    Math_Calc_0023(&world_mtx, box->corners, box->corners, 8);

    if ((shape->flags_00 & WORLD_EVT_SHAPE_FLAG_FLOOR_CLAMP) != 0U) {
        bottom_y = AnimPose_Update_0167(platform, NULL);
        box->corners[4].y = bottom_y;
        box->corners[5].y = bottom_y;
        box->corners[6].y = bottom_y;
        box->corners[7].y = bottom_y;
    }
}

void WorldEvt_Update_0005(void *query_raw, void *target_raw) {
    WorldEvtSweepQuery *query = query_raw;
    WorldEvtActor *target = target_raw;
    WorldEvtActor *platform = query->origin_actor;
    const WorldEvtPlatformShape *shape = &platform->desc->body.platform;
    WorldEvtBoxCorners box;
    WorldEvtQuad top_quad;
    f32 surface_y;
    f32 target_y;

    if ((shape->shape_kind_04 == WORLD_EVT_SHAPE_FLOOR_PLANE) &&
        (target->surface != NULL) &&
        (platform->surface->surface_id != target->surface->surface_id)) {
        return;
    }

    WorldEvt_Update_0004(platform, &box, target);
    if (query->delta.y <= 0.0f) {
        return;
    }

    RenderLight_Update_0014(&top_quad, &box);
    if ((shape->shape_kind_04 != WORLD_EVT_SHAPE_FLOOR_PLANE) &&
        (RenderLight_Calc_0011(&top_quad, target->pos.x, target->pos.z) == 0)) {
        return;
    }

    surface_y = RenderLight_Calc_0012(&top_quad, target->pos.x, target->pos.z);
    target_y = target->pos.y;
    if (((surface_y <= target_y) || (shape->shape_kind_04 == WORLD_EVT_SHAPE_FLOOR_PLANE)) &&
        (target_y <= (surface_y + query->delta.y))) {
        u32 state_flags;

        target->standing_actor_3c = platform;
        target->pos.y = surface_y + WORLD_EVT_LIFT_SNAP_OFFSET;
        if (target->vel.y < 0.0f) {
            target->vel.y = 0.0f;
        }
        state_flags = platform->state_150.flags_00 | WORLD_EVT_PLATFORM_FLAG_STEPPED;
        platform->state_150.flags_00 = state_flags;
        if ((target->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) &&
            ((target->flags_e0 & WORLD_EVT_ACTOR_ORIENT_MASK) != 0U)) {
            platform->state_150.flags_00 = state_flags | WORLD_EVT_PLATFORM_FLAG_PLAYER_STEPPED;
        }
    }
}

s32 WorldEvt_Update_0006(void *query_raw, void *platform_raw) {
    WorldEvtSweepQuery *query = query_raw;
    WorldEvtActor *platform = platform_raw;
    WorldEvtActor *mover = query->origin_actor;
    WorldEvtBoxCorners box;
    WorldEvtQuad top_quad;
    Vec3f hit_pos;

    if ((mover->surface != NULL) &&
        (platform->surface->surface_id != mover->surface->surface_id)) {
        return 0;
    }

    WorldEvt_Update_0004(platform, &box, mover);
    RenderLight_Update_0014(&top_quad, &box);

    if ((mover->standing_actor_3c == NULL) ||
        (mover->standing_actor_3c->pos.y < platform->pos.y)) {
        mover->standing_actor_3c = platform;
    }

    if ((RenderLight_Update_0007(&top_quad, &mover->pos, &query->target_pos) != 0) &&
        (RenderLight_Update_0009(&top_quad, &mover->pos, &query->target_pos,
                                 (s32)(uintptr_t)&hit_pos) != 0)) {
        return WorldEvt_ApplyTopSurfaceHit(query, platform, mover, &top_quad);
    }

    return 0;
}

s32 WorldEvt_Update_0007(void *query_raw, void *platform_raw) {
    WorldEvtSweepQuery *query = query_raw;
    WorldEvtActor *platform = platform_raw;
    WorldEvtActor *mover = query->origin_actor;
    const void *quad_table_raw = kWorldTable_0012;
    const WorldEvtQuadExtractFn *quad_table = quad_table_raw;
    WorldEvtBoxCorners box;
    WorldEvtQuad quad;
    Vec3f hit_pos;
    s32 hit_found = 0;
    s32 face_index = 0;

    WorldEvt_Update_0004(platform, &box, mover);

    while (quad_table[face_index] != NULL) {
        WorldEvtQuadExtractFn extract_fn = quad_table[face_index];

        face_index++;
        extract_fn(&quad, &box);
        if ((RenderLight_Update_0007(&quad, &mover->pos, &query->target_pos) != 0) &&
            (RenderLight_Update_0009(&quad, &mover->pos, &query->target_pos,
                                     (s32)(uintptr_t)&hit_pos) != 0) &&
            (RenderLight_Update_0010(&quad,
                                     WorldEvt_FloatToBits(hit_pos.x),
                                     WorldEvt_FloatToBits(hit_pos.y),
                                     WorldEvt_FloatToBits(hit_pos.z)) != 0)) {
            s32 response_mode = (face_index == 0)
                                    ? WORLD_EVT_RESP_SLIDE
                                    : (s32)query->config->mode_04;

            hit_found |= RenderFx_Dispatch_0081(
                query, &quad.normal, &quad, 1, response_mode, 0.0f, 0
            );
        }
    }

    RenderLight_Update_0014(&quad, &box);
    if (RenderLight_Calc_0011(&quad, query->target_pos.x, query->target_pos.z) != 0) {
        if ((mover->standing_actor_3c == NULL) ||
            (mover->standing_actor_3c->pos.y < platform->pos.y)) {
            mover->standing_actor_3c = platform;
        }
    }

    if ((RenderLight_Update_0007(&quad, &mover->pos, &query->target_pos) != 0) &&
        (RenderLight_Update_0009(&quad, &mover->pos, &query->target_pos,
                                 (s32)(uintptr_t)&hit_pos) != 0) &&
        (RenderLight_Update_0010(&quad,
                                 WorldEvt_FloatToBits(hit_pos.x),
                                 WorldEvt_FloatToBits(hit_pos.y),
                                 WorldEvt_FloatToBits(hit_pos.z)) != 0)) {
        hit_found |= WorldEvt_ApplyTopSurfaceHit(query, platform, mover, &quad);
    }

    return hit_found;
}

s32 WorldEvt_Update_0008(void *query_raw, void *platform_raw) {
    WorldEvtSweepQuery *query = query_raw;
    WorldEvtActor *platform = platform_raw;
    WorldEvtActor *mover = query->origin_actor;
    const WorldEvtPlatformShape *shape = &platform->desc->body.platform;
    WorldEvtBoxCorners box;
    WorldEvtQuad cap_quad;
    WorldEvtCircle2D cap_circle;
    Vec3f hit_pos;
    f32 combined_radius;
    f32 max_y;
    f32 min_y;
    s32 hit_found;

    WorldEvt_Update_0004(platform, &box, mover);

    combined_radius = shape->radius_08 + AnimPose_Dispatch_0120(mover);
    RenderLight_Calc_0020(&cap_circle, &platform->pos, combined_radius);

    if ((shape->flags_00 & WORLD_EVT_SHAPE_FLAG_FLOOR_CLAMP) != 0U) {
        combined_radius = shape->radius_08 + AnimPose_Dispatch_0120(mover);
        max_y = platform->pos.y + shape->height_10;
        min_y = mover->pos.y;
    } else {
        f32 mover_height;

        combined_radius = shape->radius_08 + AnimPose_Dispatch_0120(mover);
        mover_height = AnimPose_Dispatch_0119(mover);
        max_y = platform->pos.y + shape->height_10;
        min_y = platform->pos.y - mover_height;
    }

    hit_found = RenderFx_Update_0082(
        query,
        &platform->pos,
        combined_radius,
        1,
        max_y,
        min_y,
        1,
        (s32)query->config->mode_04,
        0.0f,
        0
    );

    RenderLight_Update_0014(&cap_quad, &box);
    if (RenderLight_Calc_0011(&cap_quad, query->target_pos.x, query->target_pos.z) != 0) {
        if ((mover->standing_actor_3c == NULL) ||
            (mover->standing_actor_3c->pos.y < platform->pos.y)) {
            mover->standing_actor_3c = platform;
        }
    }

    if ((RenderLight_Update_0007(&cap_quad, &mover->pos, &query->target_pos) != 0) &&
        (RenderLight_Update_0009(&cap_quad, &mover->pos, &query->target_pos,
                                 (s32)(uintptr_t)&hit_pos) != 0) &&
        (RenderLight_Calc_0021(&cap_circle, &hit_pos) != 0)) {
        hit_found |= WorldEvt_ApplyTopSurfaceHit(query, platform, mover, &cap_quad);
    }

    RenderLight_Update_0019(&cap_quad, &box);
    if ((RenderLight_Update_0007(&cap_quad, &mover->pos, &query->target_pos) != 0) &&
        (RenderLight_Update_0009(&cap_quad, &mover->pos, &query->target_pos,
                                 (s32)(uintptr_t)&hit_pos) != 0) &&
        (RenderLight_Calc_0021(&cap_circle, &hit_pos) != 0)) {
        hit_found |= RenderFx_Dispatch_0081(
            query, &cap_quad.normal, &cap_quad, 1, WORLD_EVT_RESP_SLIDE, 0.0f, 0
        );
    }

    return hit_found;
}

f32 WorldEvt_Update_0009(void *platform_raw, f32 pos_x, f32 pos_z) {
    WorldEvtBoxCorners box;
    WorldEvtQuad top_quad;

    WorldEvt_Update_0004(platform_raw, &box, NULL);
    RenderLight_Update_0014(&top_quad, &box);
    return RenderLight_Calc_0012(&top_quad, pos_x, pos_z);
}

void WorldEvt_Update_0010(void *query_raw, void *platform_raw) {
    WorldEvtSweepQuery *query = query_raw;
    WorldEvtActor *platform = platform_raw;
    const WorldEvtPlatformShape *shape = &platform->desc->body.platform;
    const void *default_cfg_raw = &gRenderState_0097;
    s32 hit_found = 0;

    if ((query->config == default_cfg_raw) || (query->config->mode_04 == 0)) {
        return;
    }

    switch (shape->shape_kind_04) {
    case WORLD_EVT_SHAPE_FLOOR_PLANE:
        hit_found = WorldEvt_Update_0006(query, platform);
        break;
    case WORLD_EVT_SHAPE_CYLINDER:
        hit_found = WorldEvt_Update_0008(query, platform);
        break;
    case WORLD_EVT_SHAPE_ORIENTED_BOX:
        hit_found = WorldEvt_Update_0007(query, platform);
        break;
    default:
        hit_found = 0;
        break;
    }

    if (hit_found != 0) {
        WorldEvtHitScratch *scratch = WorldEvt_GetHitScratch();

        query->hit_sub_3c = NULL;
        query->part_index_40 = 0;
        query->hit_actor_48 = platform;
        query->hit_sub_34 = &scratch->vec_90;
        query->hit_sub_38 = &scratch->hit_aux_8c;
        query->hit_state_44 = &scratch->slot_88;
    }
}

s32 WorldEvt_Update_0011(void *query_raw, void *platform_raw, void *mover_raw, s32 quad_addr) {
    WorldEvtQuad *top_quad = (WorldEvtQuad *)(uintptr_t)(u32)quad_addr;

    return WorldEvt_ApplyTopSurfaceHit(query_raw, platform_raw, mover_raw, top_quad);
}

s32 WorldEvt_Update_0012(void *actor_raw, void *state_raw, void *init_entry_raw) {
    WorldEvtActor *actor = actor_raw;
    WorldEvtActorState *state = state_raw;
    const WorldEvtInitTableEntry *init_entry = init_entry_raw;
    const WorldEvtActorDesc *desc;
    const void *world_state_raw = gWorldState_0094;
    const WorldEvtWorldState *world_state = world_state_raw;
    s32 saved_slot_6c = state->slot_6c;
    s8 desc_param = 0;
    f32 stat_a = WORLD_EVT_DEFAULT_STAT_A;
    f32 stat_b = WORLD_EVT_DEFAULT_STAT_B;
    f32 health_f = stat_a;
    s32 health_fixed;

    AnimPose_Get_0096(state_raw, 0, WORLD_EVT_ACTOR_STATE_SIZE);
    state->flags_00 = WORLD_EVT_STATE_INIT_FLAGS;
    state->slot_6c = saved_slot_6c;
    state->target_slot_0c = -1;

    desc = actor->desc;
    if (desc != NULL) {
        desc_param = desc->param_12;
        switch (desc->kind_00) {
        case WORLD_EVT_DESC_KIND_ENEMY_A:
            health_f = (f32)desc->body.stats.health_04;
            stat_a = (f32)desc->body.stats.stat_a_39;
            stat_b = (f32)desc->body.stats.stat_b_38;
            break;
        case WORLD_EVT_DESC_KIND_ENEMY_B:
            health_f = (f32)desc->body.stats.health_04;
            break;
        case WORLD_EVT_DESC_KIND_PROP_A:
        case WORLD_EVT_DESC_KIND_PROP_B:
            health_f = (f32)desc->body.stats.health_2c;
            break;
        default:
            break;
        }

        if (((desc->kind_00 == WORLD_EVT_DESC_KIND_ENEMY_A) ||
             (desc->kind_00 == WORLD_EVT_DESC_KIND_ENEMY_B)) &&
            (world_state->mode_00 == WORLD_EVT_HARD_MODE_ID)) {
            health_f = (f32)((f64)health_f * WORLD_EVT_HARD_MODE_HEALTH_SCALE);
            stat_b = WORLD_EVT_HARD_MODE_STAT_B;
        }
    }

    health_fixed = ((s32)health_f) << WORLD_EVT_HEALTH_SHIFT;
    state->health_04 = health_fixed;
    state->max_health_08 = health_fixed;
    state->stat_a_10 = (s8)(s32)stat_a;
    state->stat_b_d0 = (s8)(s32)stat_b;
    state->update_cb_114 = RenderMesh_Update_0042;
    state->render_cb_104 = RenderMesh_Update_0051;
    state->param_11 = desc_param;
    state->state_34 = -1;
    state->state_35 = -1;
    state->state_entry_30 = 0;

    state->pos_48 = actor->pos;
    state->pos_54 = actor->pos;
    state->vec_70.x = 0.0f;
    state->vec_70.y = 0.0f;
    state->vec_70.z = 0.0f;
    state->phase_timer_64 = 0;
    state->forced_target_7c = 0;
    state->forced_timer_80 = 0;
    state->ref_actor_84 = 0;
    state->excluded_poly_88 = 0;
    state->nav_target_8c = 0;
    state->yaw_60 = actor->yaw_5c;
    state->yaw_90 = actor->yaw_5c;
    state->ground_y_94 = actor->pos.y;
    state->yaw_a0 = actor->yaw_5c;
    state->spawn_pos_a4 = actor->pos;
    state->spawn_surface_b0 = actor->surface;
    state->home_pos_b4 = actor->pos;
    state->home_surface_c0 = actor->surface;

    if (((actor->desc->flags_04 & WORLD_EVT_DESC_FLAG_SNAP_HOME_Y) != 0U) &&
        (actor->surface != NULL)) {
        state->home_pos_b4.y = ActorFx_Update_0027(
            actor->surface, state->home_pos_b4.x, state->home_pos_b4.z
        );
    }

    state->anim_slot_ce = -1;
    state->rate_limit_13 = 0x14;
    state->patrol_group_99 = 0xFFU;
    state->anim_id_cc = -1;
    state->state_35 = -1;
    state->sub_slot_14 = -1;
    state->sub_slot_15 = -1;
    state->sub_slot_16 = -1;
    state->sub_slot_17 = -1;
    state->patrol_node_9a = -1;
    state->anim_done_cf = 0;
    state->hazard_timer_d4 = 0.0f;
    state->aux_timer_d8 = 0;
    state->alert_timer_44 = 0;
    state->nav_mode_12 = 0;
    state->init_param_1c = 0;
    state->init_param_20 = 0;
    state->init_param_24 = 0;
    state->init_param_28 = 0;
    state->patrol_active_98 = 0;
    state->sound_handle_fc = 0;
    state->scale_c4 = WORLD_EVT_UNIT_SCALE;
    state->scale_c8 = WORLD_EVT_UNIT_SCALE;
    state->flags_00 &= ~WORLD_EVT_STATE_CLEAR_BIT0;
    state->scale_18 = WORLD_EVT_UNIT_SCALE;

    if ((init_entry != NULL) && (init_entry->on_init != NULL)) {
        init_entry->on_init(actor_raw, state_raw);
    }

    if ((actor->flags_e0 & WORLD_EVT_ACTOR_FLAG_PERSIST_CF) != 0U) {
        state->anim_done_cf = 1;
    }

    return 0;
}

void WorldEvt_Update_0013(void *actor_raw, void *pose_flags_raw) {
    WorldEvtActor *actor = actor_raw;
    WorldEvtPoseFlags *pose_flags = pose_flags_raw;
    void *platform_raw = AnimPose_Update_0124(actor_raw);
    WorldEvtActor *platform;

    if (platform_raw == NULL) {
        pose_flags->flags_00 &= ~WORLD_EVT_POSE_FLAG_RIDE_MASK;
        return;
    }

    platform = platform_raw;
    if (platform->desc->kind_00 != WORLD_EVT_DESC_KIND_PLATFORM) {
        pose_flags->flags_00 = (pose_flags->flags_00 & ~WORLD_EVT_POSE_FLAG_ON_PLATFORM) |
                               WORLD_EVT_POSE_FLAG_ON_OTHER;
        return;
    }

    {
        Vec3f next_pos = actor->pos;
        Vec3f platform_delta;
        Vec3f saved_vel;
        Vec3f rel_pos;
        Matrix4f rot_mtx;
        f32 delta_yaw;

        pose_flags->flags_00 = (pose_flags->flags_00 & ~WORLD_EVT_POSE_FLAG_ON_OTHER) |
                               WORLD_EVT_POSE_FLAG_ON_PLATFORM;
        AnimPose_Update_0168(platform_raw, &platform_delta);
        if (((pose_flags->flags_00 & WORLD_EVT_POSE_FLAG_GROUND_MASK) == 0U) ||
            (platform_delta.y > 0.0f)) {
            Math_Calc_0006(&next_pos, &next_pos, &platform_delta);
        }

        saved_vel = actor->vel;
        actor->vel.x = 0.0f;
        actor->vel.y = 0.0f;
        actor->vel.z = 0.0f;

        Math_Calc_0007(&rel_pos, &next_pos, &platform->pos);
        delta_yaw = AnimPose_Update_0169(platform_raw);
        Math_Update_0040(&rot_mtx, WorldEvt_FloatToBits(delta_yaw));
        Math_Calc_0023(&rot_mtx, &rel_pos, &rel_pos, 1);
        Math_Calc_0006(&rel_pos, &rel_pos, &platform->pos);
        Math_Calc_0007(&rel_pos, &rel_pos, &next_pos);

        actor->yaw_5c += delta_yaw;
        Math_Calc_0006(&next_pos, &next_pos, &rel_pos);
        RenderFx_Update_0078(actor_raw, next_pos.x, next_pos.y, next_pos.z, &gRenderState_0097);
        actor->vel = saved_vel;

        if ((platform->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) &&
            (platform->desc->kind_00 == WORLD_EVT_DESC_KIND_PLATFORM)) {
            PlayerWep_Stub_0138();
        }
    }
}
