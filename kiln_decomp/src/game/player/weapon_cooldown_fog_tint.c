/* Player weapon pose transitions, attack cooldown timers, mesh fog tinting, and AI/grid helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/weapon_cooldown_fog_tint.h"

#define PLAYER_WEP_POSE_FLAG_20          0x00000020U
#define PLAYER_WEP_POSE_FLAG_200         0x00000200U

#define PLAYER_WEP_ACTOR_FLAG_0100       0x00000100U
#define PLAYER_WEP_ACTOR_FLAG_2000       0x00002000U
#define PLAYER_WEP_ACTOR_FLAG_20000      0x00020000U
#define PLAYER_WEP_ACTOR_FLAG_80000      0x00080000U
#define PLAYER_WEP_ACTOR_FLAG_01000000   0x01000000U

#define PLAYER_WEP_DESC_FLAG_20          0x00000020U
#define PLAYER_WEP_DESC_KIND_ALT         1U

#define PLAYER_WEP_SUBMODE_MASK_0        0x001FU
#define PLAYER_WEP_SUBMODE_MASK_1        0x03E0U
#define PLAYER_WEP_SUBMODE_MASK_2        0x7C00U

#define PLAYER_WEP_EVT_02                2U
#define PLAYER_WEP_EVT_08                8U
#define PLAYER_WEP_EVT_09                9U
#define PLAYER_WEP_EVT_17                0x17U
#define PLAYER_WEP_EVT_19                0x19U
#define PLAYER_WEP_EVT_1A                0x1AU
#define PLAYER_WEP_EVT_47                0x47U

#define PLAYER_WEP_STATE_04              0x04
#define PLAYER_WEP_STATE_0A              0x0A
#define PLAYER_WEP_STATE_0E              0x0E
#define PLAYER_WEP_STATE_0F              0x0F
#define PLAYER_WEP_STATE_10              0x10
#define PLAYER_WEP_STATE_11              0x11
#define PLAYER_WEP_STATE_12              0x12

#define PLAYER_WEP_COUNT_LIMIT           3
#define PLAYER_WEP_RNG_MOD               10000

#define PLAYER_WEP_ALIGN_RAD             0.2617994248867035f
#define PLAYER_WEP_TURN_JITTER_RAD       0.12217305600643158f
#define PLAYER_WEP_BYTE_NORM             0.00392156862745098
#define PLAYER_WEP_CHANCE_SCALE          400.0f
#define PLAYER_WEP_CHANCE_OFFSET         100.0f
#define PLAYER_WEP_COOLDOWN_MIN          75.0f
#define PLAYER_WEP_COOLDOWN_MAX          150.0f
#define PLAYER_WEP_FOG_PHASE_EARLY       15.0f
#define PLAYER_WEP_FOG_PHASE_LATE        90.0f
#define PLAYER_WEP_FOG_EARLY_SLOPE       0.06666667014360428f
#define PLAYER_WEP_FOG_LATE_SLOPE        0.013333333656191826f
#define PLAYER_WEP_FOG_INTENSITY_MAX     210.0f
#define PLAYER_WEP_FOG_COLOR_MAX         255.0f

static s32 PlayerWep_IsCombatState(s8 state, s32 include_alt) {
    if (state == PLAYER_WEP_STATE_04 ||
        state == PLAYER_WEP_STATE_0E ||
        state == PLAYER_WEP_STATE_0F ||
        state == PLAYER_WEP_STATE_10 ||
        state == PLAYER_WEP_STATE_11 ||
        state == PLAYER_WEP_STATE_12) {
        return TRUE;
    }
    if (include_alt != FALSE && state == PLAYER_WEP_STATE_0A) {
        return TRUE;
    }
    return FALSE;
}

void PlayerWep_Update_0017(void *actor_raw, void *pose_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;

    pose->state_flags |= PLAYER_WEP_POSE_FLAG_20;
    actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_01000000;
    WorldEvt_Update_0041(actor_raw, pose_raw, 4, actor->desc->evt_flags_20);
    actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_20000;

    if ((actor->status_flags & PLAYER_WEP_ACTOR_FLAG_80000) == 0U) {
        if ((actor->desc->flags_14 & PLAYER_WEP_DESC_FLAG_20) == 0U) {
            WorldGrid_Update_0013(gSceneRegistry, actor_raw, 1U);
        }
        SwarmActor_DispatchEffectPrimary(actor_raw, 1U, (u32)(uintptr_t)actor_raw);
    }

    actor->flags_2a4 = 0U;
    WorldEvt_Update_0050(actor_raw, pose_raw);
    SwarmActor_DispatchEffectSecondary(actor->parent_10, 0x80U, (u32)(uintptr_t)actor_raw);
    actor->status_flags &= ~(PLAYER_WEP_ACTOR_FLAG_0100 | PLAYER_WEP_ACTOR_FLAG_2000);
    WorldEvt_Update_0050(actor_raw, pose_raw);

    if ((actor->status_flags & PLAYER_WEP_ACTOR_FLAG_80000) != 0U) {
        Anim_Update_0044(actor_raw);
    }
}

f32 PlayerWep_Calc_0018(void) {
    return PLAYER_WEP_ALIGN_RAD;
}

f32 PlayerWep_Update_0019(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;
    f32 turn_rate = actor->desc->turn_rate_6c;

    if (AnimPose_Get_0130(actor_raw) != NULL) {
        turn_rate += Math_Update_0064(0.0f, PLAYER_WEP_TURN_JITTER_RAD);
    }
    return turn_rate;
}

void PlayerWep_Update_0020(void *actor_raw, void *pose_raw) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;
    u16 desc_flags = actor->desc->flags_8c;
    s32 mode_active = FALSE;

    switch (pose->sub_mode_143) {
    case 0:
        mode_active = (desc_flags & PLAYER_WEP_SUBMODE_MASK_0) != 0U;
        break;
    case 1:
        mode_active = (desc_flags & PLAYER_WEP_SUBMODE_MASK_1) != 0U;
        break;
    case 2:
        mode_active = (desc_flags & PLAYER_WEP_SUBMODE_MASK_2) != 0U;
        break;
    default:
        break;
    }

    if (mode_active != FALSE) {
        s32 chance = (s32)(((f32)((f64)(f32)pose->weight_d0 * PLAYER_WEP_BYTE_NORM) *
                            PLAYER_WEP_CHANCE_SCALE) +
                           PLAYER_WEP_CHANCE_OFFSET);

        if ((Math_Update_0056() % PLAYER_WEP_RNG_MOD) < chance) {
            s32 dir = WorldEvt_Update_0024(actor_raw, pose_raw, pose->target_entity_84, PLAYER_WEP_ALIGN_RAD);

            if (dir == -1) {
                WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_08);
            } else if (dir == 1) {
                WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_09);
            }
        }
    }
}

f32 PlayerWep_Calc_0021(void *actor_raw, void *pose_raw, f32 min_val, f32 max_val) {
    const PlayerWepState *pose = pose_raw;

    (void)actor_raw;
    return min_val + ((f32)((f64)(f32)pose->weight_d0 * PLAYER_WEP_BYTE_NORM) * (max_val - min_val));
}

void PlayerWep_Update_0022(void *actor_raw) {
    PlayerWepActor *actor = actor_raw;

    actor->status_flags &= ~(PLAYER_WEP_ACTOR_FLAG_0100 | PLAYER_WEP_ACTOR_FLAG_2000);
    WorldEvt_Update_0050(actor_raw, &actor->inline_pose);

    if ((actor->status_flags & PLAYER_WEP_ACTOR_FLAG_80000) != 0U) {
        Anim_Update_0044(actor_raw);
    }
}

s32 PlayerWep_Update_0023(void *actor_raw, void *pose_raw) {
    const PlayerWepActor *actor = actor_raw;
    const PlayerWepState *pose = pose_raw;

    if (pose->slot_04 != 0 &&
        PlayerWep_IsCombatState(pose->state_34, FALSE) != FALSE &&
        pose->target_entity_84 != NULL &&
        actor->inline_pose.slot_148.count < PLAYER_WEP_COUNT_LIMIT) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_1A);
        return 1;
    }
    return 0;
}

s32 PlayerWep_Update_0024(void *actor_raw, void *pose_raw) {
    PlayerWepState *pose = pose_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;

    pose->timer_134 -= timing->frame_step;
    if (pose->timer_134 < 0.0f) {
        pose->timer_134 = 0.0f;
    }

    if (pose->slot_04 != 0 &&
        pose->timer_134 <= 0.0f &&
        PlayerWep_IsCombatState(pose->state_34, TRUE) != FALSE) {
        pose->timer_134 = Math_Update_0064(PLAYER_WEP_COOLDOWN_MIN, PLAYER_WEP_COOLDOWN_MAX);
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_17);
        return 1;
    }
    return 0;
}

s32 PlayerWep_Update_0025(void *actor_raw, void *pose_raw) {
    PlayerWepState *pose = pose_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;

    pose->timer_144 -= timing->frame_step;
    if (pose->timer_144 < 0.0f) {
        pose->timer_144 = 0.0f;
        pose->slot_148.timer -= timing->frame_step;
        if (pose->slot_148.timer < 0.0f) {
            pose->slot_148.timer = 0.0f;
        }
    }

    if (pose->slot_04 != 0 &&
        pose->timer_144 <= 0.0f &&
        pose->slot_148.timer <= 0.0f &&
        PlayerWep_IsCombatState(pose->state_34, TRUE) != FALSE) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_19);
        return 1;
    }
    return 0;
}

void PlayerWep_Update_0026(void *actor_raw, void *pose_raw, void *event_desc_raw) {
    PlayerWepActor *actor = actor_raw;
    const PlayerWepEventDesc *event_desc = event_desc_raw;
    void *frame_idx_raw = kBootTable_0027;
    const PlayerWepFrameIndex *frame_idx = frame_idx_raw;

    RenderMesh_Update_0052(actor_raw, pose_raw, event_desc_raw);
    CoreCtx_Update_0008(
        event_desc->model_handle_0c,
        actor->mtx_addr,
        1,
        (s32)(uintptr_t)&actor->frame_lights[frame_idx->index],
        NULL,
        (s32)event_desc->group_idx_1b,
        -1
    );
}

void PlayerWep_Update_0027(void *actor_raw, void *pose_raw, void *event_desc_raw) {
    const PlayerWepState *pose = pose_raw;
    void *fog_raw = kBootTable_0018;
    PlayerWepFogColorState *fog = fog_raw;
    void *fog_params_raw = kBootTable_0020;
    PlayerWepFogParams *fog_params = fog_params_raw;
    f32 intensity_norm = 1.0f;

    if (pose->timer_40 < PLAYER_WEP_FOG_PHASE_EARLY) {
        fog->red = PLAYER_WEP_FOG_COLOR_MAX;
        fog->green = PLAYER_WEP_FOG_COLOR_MAX;
        fog->blue = 0.0f;
        intensity_norm -= pose->timer_40 * PLAYER_WEP_FOG_EARLY_SLOPE;
    } else {
        fog->red = 0.0f;
        fog->green = 0.0f;
        fog->blue = 0.0f;
        if (pose->timer_40 < PLAYER_WEP_FOG_PHASE_LATE) {
            intensity_norm = (pose->timer_40 - PLAYER_WEP_FOG_PHASE_EARLY) * PLAYER_WEP_FOG_LATE_SLOPE;
        }
    }

    fog->active = 3U;
    fog_params->alpha = PLAYER_WEP_FOG_COLOR_MAX;
    fog_params->intensity = intensity_norm * PLAYER_WEP_FOG_INTENSITY_MAX;
    RenderMesh_Update_0052(actor_raw, pose_raw, event_desc_raw);
    fog->active = 0U;
}

void PlayerWep_Update_0028(void *actor_raw, void *pose_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;

    if (WorldGrid_Update_0014(gSceneRegistry, actor_raw) == 0) {
        actor->status_flags |= (PLAYER_WEP_ACTOR_FLAG_0100 | PLAYER_WEP_ACTOR_FLAG_2000);
    }
    if (CoreCmd_Calc_0019() != 0) {
        pose->state_flags |= PLAYER_WEP_POSE_FLAG_200;
    }
}

void PlayerWep_Update_0029(void *actor_raw, void *pose_raw, s32 unused_param) {
    const PlayerWepState *pose = pose_raw;

    (void)unused_param;
    if (WorldGrid_Update_0014(gSceneRegistry, actor_raw) == 0 && pose->state_34 == 0) {
        PlayerWep_Update_0028(actor_raw, pose_raw);
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_02);
    }
}

void PlayerWep_Update_0030(void *actor_raw, void *pose_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;

    if (actor->desc->kind_id == PLAYER_WEP_DESC_KIND_ALT &&
        actor->inline_pose.slot_bytes_140[(s32)actor->inline_pose.sub_mode_143] == 2) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_47);
        return;
    }

    actor->status_flags &= ~(PLAYER_WEP_ACTOR_FLAG_0100 | PLAYER_WEP_ACTOR_FLAG_2000);
    if (CoreCmd_Calc_0019() != 0) {
        pose->state_flags &= ~PLAYER_WEP_POSE_FLAG_200;
    }
}

void PlayerWep_Update_0031(s32 actor_addr, void *unused_pose, void *target_desc) {
    (void)unused_pose;
    SwarmAi_Update_0079(actor_addr, target_desc);
}

void PlayerWep_Update_0032(s32 target_desc_addr) {
    void *target_desc = (PlayerWepTargetDesc *)(uintptr_t)(u32)target_desc_addr;

    SwarmAi_Update_0079(0, target_desc);
}
