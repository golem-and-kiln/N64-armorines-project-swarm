/* Polygon neighbor traversal and surface/height validation for actor movement. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/poly_neighbor_height_valid.h"

#define RENDER_FX_PI_RADIANS           3.1415927410125732f
#define RENDER_FX_CLIMB_ANGLE_LIMIT    0.698131799697876f
#define RENDER_FX_STEP_UP_CLEARANCE    1.0239999771118165
#define RENDER_FX_STEP_DOWN_CLEARANCE  0.1

void *RenderFx_Update_0083(void *ctx_raw, void *poly_raw, s32 edge_index, void *target_pos_raw) {
    RenderFxTraversalContext *ctx = ctx_raw;
    RenderFxPoly *poly = poly_raw;
    const Vec3f *target_pos = target_pos_raw;
    RenderFxPoly *candidate = poly->neighbors[edge_index];
    RenderFxActorState *actor;
    u32 *ctx_flags;
    RenderFxMaterial *poly_mat;
    RenderFxMaterial *cand_mat;
    s32 poly_cond;
    s32 cand_cond;
    s32 poly_steep;
    s32 cand_steep;
    s32 pose_ok;
    s32 can_step_up;
    s32 can_drop;
    f32 poly_y_sum;
    f32 cand_y_sum;

    if (candidate == NULL) {
        return NULL;
    }

    actor = ctx->actor;
    ctx_flags = ctx->flags;

    if ((poly->flags & 0x20U) != 0U) {
        s32 is_mutual_neighbor = 0;
        s32 i;

        for (i = 0; i < 3; i++) {
            if (candidate->neighbors[i] == poly) {
                is_mutual_neighbor = 1;
                break;
            }
        }

        if (is_mutual_neighbor == 0) {
            s32 allow_fallback = (((*ctx_flags & 0x20000U) != 0U) || (AnimPose_Get_0142(actor) != 0));

            if (allow_fallback == 0) {
                return NULL;
            }
            if (ActorFx_Calc_0024(candidate, target_pos->x, target_pos->z) == 0) {
                candidate = ActorFx_Update_0018(poly, target_pos->x, actor->pos.y, target_pos->z);
                if (candidate == NULL) {
                    return NULL;
                }
            }
        }
    }

    poly_mat = RenderSet_Update_0012(gSceneRegistry, poly);
    cand_mat = RenderSet_Update_0012(gSceneRegistry, candidate);

    if (((*ctx_flags & 0x10U) == 0U) && ((candidate->flags & 0x6U) == 2U)) {
        return NULL;
    }

    if (((candidate->flags & 0x1000U) == 0U) && ((poly->flags & 0x1000U) != 0U) &&
        ((*ctx_flags & 0x200U) == 0U) && (AnimPose_Get_0150(actor) == 0)) {
        return NULL;
    }
    if (((candidate->flags & 0x1000U) != 0U) && ((poly->flags & 0x1000U) == 0U) &&
        ((*ctx_flags & 0x100U) == 0U) && (AnimPose_Get_0149(actor) == 0)) {
        return NULL;
    }

    if (((cand_mat->flags_54 & 0x2U) == 0U) && ((poly_mat->flags_54 & 0x2U) != 0U) &&
        ((*ctx_flags & 0x800U) == 0U)) {
        return NULL;
    }
    if (((cand_mat->flags_54 & 0x2U) != 0U) && ((poly_mat->flags_54 & 0x2U) == 0U) &&
        ((*ctx_flags & 0x400U) == 0U)) {
        return NULL;
    }

    if (((candidate->flags & 0x40U) != 0U) && ((poly->flags & 0x40U) == 0U) &&
        (ActorFx_Update_0007(candidate, target_pos->x, target_pos->z) < target_pos->y)) {
        return NULL;
    }

    if ((actor->kind == 1U) && ((actor->state_flags & 0xC0000U) != 0U)) {
        return candidate;
    }

    if (((cand_mat->flags_44 & 0x400000U) == 0U) && ((poly_mat->flags_44 & 0x400000U) != 0U) &&
        ((*ctx_flags & 0x04000000U) == 0U) && (AnimPose_Get_0148(actor) == 0)) {
        return NULL;
    }
    if (((cand_mat->flags_44 & 0x400000U) != 0U) && ((poly_mat->flags_44 & 0x400000U) == 0U) &&
        ((*ctx_flags & 0x02000000U) == 0U) && (AnimPose_Get_0147(actor) == 0)) {
        return NULL;
    }

    if (((cand_mat->flags_52 & 0x80U) == 0U) && ((poly_mat->flags_52 & 0x80U) != 0U) &&
        ((*ctx_flags & 0x10000000U) == 0U) && (AnimPose_Get_0146(actor) == 0)) {
        return NULL;
    }
    if (((cand_mat->flags_52 & 0x80U) != 0U) && ((poly_mat->flags_52 & 0x80U) == 0U) &&
        ((*ctx_flags & 0x08000000U) == 0U) && (AnimPose_Get_0145(actor) == 0)) {
        return NULL;
    }

    if ((*ctx_flags & 0x80U) == 0U) {
        if (((candidate->flags & 0x80U) == 0U) && ((poly->flags & 0x80U) != 0U) &&
            ((*ctx_flags & 0x2000U) == 0U) && (AnimPose_Get_0152(actor) == 0)) {
            return NULL;
        }
        if (((candidate->flags & 0x80U) != 0U) && ((poly->flags & 0x80U) == 0U) &&
            ((*ctx_flags & 0x1000U) == 0U) && (AnimPose_Get_0151(actor) == 0)) {
            return NULL;
        }
    }

    poly_cond = ((poly->flags & 0x1U) != 0U) && ((poly_mat->flags_44 & 0x20000000U) == 0U);
    cand_cond = ((candidate->flags & 0x1U) != 0U) && ((cand_mat->flags_44 & 0x20000000U) == 0U);

    if ((cand_cond == 0) && (poly_cond != 0) &&
        ((*ctx_flags & 0x80000U) == 0U) && (AnimPose_Get_0144(actor) == NULL)) {
        return NULL;
    }
    if ((cand_cond != 0) && (poly_cond == 0) &&
        ((*ctx_flags & 0x40000U) == 0U) && (AnimPose_Get_0143(actor) == 0)) {
        return NULL;
    }

    if (((candidate->flags & 0x40U) != 0U) && ((poly->flags & 0x40U) == 0U) &&
        (ActorFx_Update_0007(candidate, target_pos->x, target_pos->z) < target_pos->y)) {
        return NULL;
    }

    poly_steep = ActorFx_Update_0016(poly);
    cand_steep = ActorFx_Update_0016(candidate);
    if ((*ctx->flags & 0x40U) != 0U) {
        return (cand_steep != 0) ? candidate : NULL;
    }

    pose_ok = (AnimPose_Get_0140(actor) != NULL);
    can_step_up = (((*ctx_flags & 0x10000U) != 0U) || (AnimPose_Get_0141(actor) != NULL));
    can_drop = (((*ctx_flags & 0x20000U) != 0U) || (AnimPose_Get_0142(actor) != 0));

    if ((pose_ok != 0) && (poly_steep != 0)) {
        if (cand_steep == 0) {
            return candidate;
        }
        if (((poly->flags & 0x10U) != 0U) && ((candidate->flags & 0x10U) == 0U)) {
            f32 surface_y = ActorFx_Update_0027(poly, actor->pos.x, actor->pos.z);

            if ((f64)actor->pos.y < ((f64)surface_y + RENDER_FX_STEP_UP_CLEARANCE)) {
                return NULL;
            }
        }
        return candidate;
    }

    if (cand_steep == 0) {
        return candidate;
    }
    if (poly_steep != 0) {
        return candidate;
    }

    if (((candidate->flags & 0x10U) != 0U) && (pose_ok != 0)) {
        f32 edge_angle = ActorFx_Update_0032(poly, edge_index) + RENDER_FX_PI_RADIANS;
        f32 angle_diff;

        Math_Calc_0051(&edge_angle);
        angle_diff = Math_Update_0050(edge_angle, actor->yaw);
        if (angle_diff < 0.0f) {
            if (-angle_diff <= RENDER_FX_CLIMB_ANGLE_LIMIT) {
                can_step_up = 1;
            }
        } else if (angle_diff <= RENDER_FX_CLIMB_ANGLE_LIMIT) {
            can_step_up = 1;
        }
    }

    if ((can_step_up != 0) && (can_drop != 0)) {
        return candidate;
    }

    poly_y_sum = poly->verts[0]->y + poly->verts[1]->y + poly->verts[2]->y;
    cand_y_sum = candidate->verts[0]->y + candidate->verts[1]->y + candidate->verts[2]->y;

    if (poly_y_sum < cand_y_sum) {
        f32 min_y = candidate->verts[0]->y;

        if (can_step_up != 0) {
            return candidate;
        }
        if (candidate->verts[1]->y < min_y) {
            min_y = candidate->verts[1]->y;
        }
        if (candidate->verts[2]->y < min_y) {
            min_y = candidate->verts[2]->y;
        }
        if (min_y < (f32)((f64)actor->pos.y - RENDER_FX_STEP_DOWN_CLEARANCE)) {
            return candidate;
        }
        return NULL;
    }

    return (can_drop != 0) ? candidate : NULL;
}
