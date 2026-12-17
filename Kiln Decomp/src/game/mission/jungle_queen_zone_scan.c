/*
 * Jungle Queen boss initialization, sector-zone centroid scanning,
 * target-yaw steering, and combat phase transition callbacks.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/jungle_queen_zone_scan.h"

static MissionCoreJungleQueenState *MissionCore_GetJungleQueenState(void) {
    void *state_raw = gMissionState_0727;
    return state_raw;
}

static void MissionCore_GetPolyCentroidXZ(
    const MissionCoreSectorPoly *poly,
    f32 *out_x,
    f32 *out_z
) {
    const Vec3f *vert_a = poly->verts_04[0];
    const Vec3f *vert_b = poly->verts_04[1];
    const Vec3f *vert_c = poly->verts_04[2];

    *out_x = (vert_a->x + vert_b->x + vert_c->x) * MISSION_CORE_ONE_THIRD_F;
    *out_z = (vert_a->z + vert_b->z + vert_c->z) * MISSION_CORE_ONE_THIRD_F;
}

static f32 MissionCore_CalcSignedYawToPoint(
    const MissionCoreQueenActor *actor,
    f32 target_x,
    f32 target_z
) {
    f32 delta_x = target_x - actor->pos_04.x;
    f32 delta_z = target_z - actor->pos_04.z;
    f32 dist = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
    f32 sin_yaw;
    f32 neg_cos_yaw;
    f32 cos_angle;
    f32 angle;

    if (dist == 0.0f) {
        return 0.0f;
    }

    sin_yaw = sinf(actor->yaw_5c);
    neg_cos_yaw = -cosf(actor->yaw_5c);
    cos_angle = ((delta_x * -sin_yaw) + (delta_z * neg_cos_yaw)) / dist;

    if (cos_angle > MISSION_CORE_COS_MAX_F) {
        cos_angle = MISSION_CORE_COS_MAX_F;
    } else if (cos_angle < MISSION_CORE_COS_MIN_F) {
        cos_angle = MISSION_CORE_COS_MIN_F;
    }

    angle = Math_Calc_0059(cos_angle);
    if (((delta_x * neg_cos_yaw) + (delta_z * sin_yaw)) <= 0.0f) {
        angle = -angle;
    }

    return angle;
}

void MissionCore_Update_0102(void *actor_raw, s32 unused_param) {
    const MissionCoreQueenActor *actor = actor_raw;
    MissionCoreJungleQueenState *queen = MissionCore_GetJungleQueenState();
    s32 sector_idx;

    /*
     * MIPS asm forwards unused_param in $a2 to MissionCore_Update_0096,
     * which only consumes ($a0, $a1), matching game_api.h's 2-arg signature.
     */
    (void)unused_param;
    MissionCore_Update_0096(gMissionState_0727, (s32)(uintptr_t)actor_raw);

    queen->active_sector_idx_3e8 = 0;
    (void)RenderSet_Update_0015(gSceneRegistry);

    for (sector_idx = 0;
         (queen->sector_count_3e4 < MISSION_CORE_MAX_SECTORS) &&
         (sector_idx < (s32)(uintptr_t)RenderSet_Update_0015(gSceneRegistry));
         sector_idx++) {
        void *sector_poly_raw = RenderSet_Update_0014(gSceneRegistry, sector_idx);
        const MissionCoreSectorMeta *sector_meta = RenderSet_Update_0012(
            gSceneRegistry,
            sector_poly_raw
        );

        queen->sector_polys_400[queen->sector_count_3e4] = NULL;
        if ((sector_meta->flags_44 & MISSION_CORE_SECTOR_FLAG_QUEEN) != 0U) {
            MissionCoreSectorPoly *cand_poly = RenderSet_Update_0014(
                gSceneRegistry,
                sector_idx
            );
            const MissionCoreSectorPoly *best_poly;
            f32 cand_x;
            f32 cand_z;
            f32 best_x;
            f32 best_z;

            queen->sector_polys_400[queen->sector_count_3e4] = cand_poly;
            best_poly = queen->sector_polys_400[queen->active_sector_idx_3e8];

            MissionCore_GetPolyCentroidXZ(cand_poly, &cand_x, &cand_z);
            MissionCore_GetPolyCentroidXZ(best_poly, &best_x, &best_z);

            if (queen->sector_count_3e4 == 0) {
                queen->active_sector_idx_3e8 = 0;
                queen->target_yaw_3f0 = WorldEvt_Update_0039(
                    actor_raw,
                    cand_x,
                    0.0f,
                    cand_z
                );
            } else {
                f32 cand_dist_sq = (cand_x * cand_x) + (cand_z * cand_z);
                f32 best_dist_sq = (best_x * best_x) + (best_z * best_z);

                if (cand_dist_sq < best_dist_sq) {
                    queen->active_sector_idx_3e8 = queen->sector_count_3e4;
                    queen->target_yaw_3f0 = WorldEvt_Update_0039(
                        actor_raw,
                        cand_x,
                        0.0f,
                        cand_z
                    );
                } else if (cand_dist_sq == best_dist_sq) {
                    f32 cand_yaw;

                    queen->target_yaw_3f0 = WorldEvt_Update_0039(
                        actor_raw,
                        best_x,
                        0.0f,
                        best_z
                    );
                    cand_yaw = WorldEvt_Update_0039(
                        actor_raw,
                        cand_x,
                        0.0f,
                        cand_z
                    );

                    if (ABS(cand_yaw) < ABS(queen->target_yaw_3f0)) {
                        queen->target_yaw_3f0 = cand_yaw;
                        queen->active_sector_idx_3e8 = queen->sector_count_3e4;
                    }
                }
            }

            queen->sector_count_3e4 += 1;
        }
    }

    queen->home_pos_24 = actor->pos_04;
    queen->spawn_entry_count_500 = Anim_Get_0001(
        gSceneRegistry,
        MISSION_CORE_SPAWN_QUERY_TYPE,
        MISSION_CORE_SPAWN_QUERY_FLAGS,
        MISSION_CORE_SPAWN_QUERY_TAG,
        queen->spawn_entries_49c,
        MISSION_CORE_MAX_SECTORS
    );
    queen->active_sector_idx_3e8 = -1;
    Ai_Update_0016(
        gAiState_0045,
        (s32)(uintptr_t)actor_raw,
        (s32)(uintptr_t)MISSION_CORE_JUNGLE_QUEEN_LABEL
    );
}

void MissionCore_Update_0103(void *actor_raw, void *ai_state_raw) {
    const MissionCoreQueenActor *actor = actor_raw;
    MissionCoreQueenAiState *ai_state = ai_state_raw;
    const MissionCoreJungleQueenState *queen = MissionCore_GetJungleQueenState();
    f32 turn_angle = queen->base_turn_angle_518;

    if (actor->pos_04.y < MISSION_CORE_FALL_Y_THRESHOLD_F) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_12);
        return;
    }

    if ((queen->alt_dist_08 <= MISSION_CORE_CLOSE_ALT_DIST_F) &&
        ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_01);
    }

    if (((actor->flags_18c & MISSION_CORE_ACTOR_FLAG_80000) != 0U) &&
        (queen->target_dist_04 < MISSION_CORE_FAST_TURN_DIST_F) &&
        ((queen->timer_508 > 0.0f) ||
         (queen->target_dist_04 < MISSION_CORE_MID_RANGE_DIST_F))) {
        turn_angle = queen->fast_turn_angle_56c;
    }

    WorldEvt_Update_0031(
        actor_raw,
        ai_state_raw,
        MISSION_CORE_TURN_STEP_F,
        turn_angle
    );

    if ((MISSION_CORE_MID_RANGE_DIST_F < queen->target_dist_04) &&
        (MISSION_CORE_MID_RANGE_DIST_F < queen->alt_dist_08) &&
        (MISSION_CORE_MIN_MIDPOINT_Y_F < actor->pos_04.y)) {
        Vec3f midpoint;
        Vec3f delta;
        f32 half_dx = (queen->anchor_pos_50c.x - queen->origin_pos_18.x) *
                      MISSION_CORE_MIDPOINT_HALF_F;
        f32 half_dz = (queen->anchor_pos_50c.z - queen->origin_pos_18.z) *
                      MISSION_CORE_MIDPOINT_HALF_F;
        f32 dist;

        midpoint.x = queen->origin_pos_18.x + half_dx;
        midpoint.y = 0.0f;
        midpoint.z = queen->origin_pos_18.z + half_dz;

        Math_Calc_0007(&delta, &ai_state->target_pos_b4, &midpoint);
        dist = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
        if (dist < MISSION_CORE_MIDPOINT_RADIUS_F) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_14);
        }
    }
}

void MissionCore_Update_0104(void *actor_raw) {
    const MissionCoreQueenActor *actor = actor_raw;
    MissionCoreJungleQueenState *queen = MissionCore_GetJungleQueenState();
    s32 sector_idx;

    queen->target_yaw_3f0 = 0.0f;
    queen->nearest_sector_dist_3ec = MISSION_CORE_INIT_NEAREST_DIST_F;

    for (sector_idx = 0; sector_idx < queen->sector_count_3e4; sector_idx++) {
        const MissionCoreSectorPoly *poly = queen->sector_polys_400[sector_idx];
        f32 centroid_x;
        f32 centroid_z;
        f32 delta_x;
        f32 delta_z;
        f32 dist;
        f32 yaw;

        MissionCore_GetPolyCentroidXZ(poly, &centroid_x, &centroid_z);
        delta_x = actor->pos_04.x - centroid_x;
        delta_z = actor->pos_04.z - centroid_z;
        dist = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
        yaw = WorldEvt_Update_0039(actor_raw, centroid_x, 0.0f, centroid_z);

        if (dist < queen->nearest_sector_dist_3ec) {
            queen->active_sector_idx_3e8 = sector_idx;
            queen->nearest_sector_dist_3ec = dist;
            queen->target_yaw_3f0 = yaw;
            queen->target_sector_pos_3f4.x = centroid_x;
            queen->target_sector_pos_3f4.y = 0.0f;
            queen->target_sector_pos_3f4.z = centroid_z;
        }
    }
}

void MissionCore_Update_0105(void *actor_raw, void *ai_state_raw) {
    MissionCoreQueenActor *actor = actor_raw;
    const MissionCoreQueenAiState *ai_state = ai_state_raw;
    const MissionCoreJungleQueenState *queen = MissionCore_GetJungleQueenState();
    Vec3f target_pos = queen->target_sector_pos_3f4;
    f32 delta_x = actor->pos_04.x - target_pos.x;
    f32 delta_z = actor->pos_04.z - target_pos.z;
    f32 dist = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
    f32 yaw_delta = MissionCore_CalcSignedYawToPoint(
        actor,
        target_pos.x,
        target_pos.z
    );

    WorldEvt_Update_0031(
        actor_raw,
        ai_state_raw,
        MISSION_CORE_TURN_STEP_F,
        yaw_delta
    );

    if (dist < MISSION_CORE_SECTOR_ARRIVE_DIST_F) {
        actor->status_flags_e0 &= ~MISSION_CORE_ACTOR_FLAG_10000;
        if ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_13);
        }
    } else if ((ai_state->phase_ready_cf != 0) &&
               ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_12);
    }
}

void MissionCore_Update_0106(void *actor_raw, void *ai_state_raw) {
    const MissionCoreQueenActor *actor = actor_raw;
    const MissionCoreQueenAiState *ai_state = ai_state_raw;
    const MissionCoreJungleQueenState *queen = MissionCore_GetJungleQueenState();
    Vec3f target_pos = queen->target_sector_pos_3f4;
    f32 delta_x = actor->pos_04.x - target_pos.x;
    f32 delta_z = actor->pos_04.z - target_pos.z;
    f32 dist = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
    f32 yaw_delta = MissionCore_CalcSignedYawToPoint(
        actor,
        target_pos.x,
        target_pos.z
    );

    WorldEvt_Update_0031(
        actor_raw,
        ai_state_raw,
        MISSION_CORE_TURN_STEP_F,
        yaw_delta
    );

    if (dist < MISSION_CORE_SECTOR_ARRIVE_DIST_F) {
        if ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_15);
        }
    } else if ((ai_state->phase_ready_cf != 0) &&
               ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_14);
    }
}

void MissionCore_Update_0107(void *actor_raw, void *ai_state_raw) {
    const MissionCoreQueenActor *actor = actor_raw;
    const MissionCoreQueenAiState *ai_state = ai_state_raw;
    const MissionCoreJungleQueenState *queen = MissionCore_GetJungleQueenState();
    Vec3f target_pos = ai_state->target_pos_b4;
    f32 yaw_delta = MissionCore_CalcSignedYawToPoint(
        actor,
        target_pos.x,
        target_pos.z
    );

    WorldEvt_Update_0031(
        actor_raw,
        ai_state_raw,
        MISSION_CORE_TURN_STEP_F,
        yaw_delta
    );

    if ((queen->target_dist_04 < MISSION_CORE_ATTACK_RANGE_DIST_F) &&
        (ABS(yaw_delta) < MISSION_CORE_ALIGN_ANGLE_TOL_F)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_16);
    }
}

void MissionCore_Update_0108(void *actor_raw, void *ai_state_raw) {
    const MissionCoreQueenActor *actor = actor_raw;
    const MissionCoreQueenAiState *ai_state = ai_state_raw;
    const MissionCoreJungleQueenState *queen = MissionCore_GetJungleQueenState();
    Vec3f target_pos = ai_state->target_pos_b4;
    f32 yaw_delta = MissionCore_CalcSignedYawToPoint(
        actor,
        target_pos.x,
        target_pos.z
    );

    WorldEvt_Update_0031(
        actor_raw,
        ai_state_raw,
        MISSION_CORE_TURN_STEP_F,
        yaw_delta
    );

    if ((queen->target_dist_04 < MISSION_CORE_ATTACK_RANGE_DIST_F) &&
        (ABS(yaw_delta) < MISSION_CORE_ALIGN_ANGLE_TOL_F)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_18);
    }

    if ((ai_state->phase_ready_cf != 0) &&
        ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_17);
    }
}
