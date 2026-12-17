/* Player weapon state dispatchers, partner/target event triggers, turn-rate helpers, and timer calculations. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/weapon_partner_turn_timers.h"

#define PLAYER_WEP_EVT_FLAG_MASK         0x00100000
#define PLAYER_WEP_POSE_FLAG_1000        0x00001000U
#define PLAYER_WEP_POSE_FLAG_04000000    0x04000000U
#define PLAYER_WEP_POSE_FLAG_80000000    0x80000000U

#define PLAYER_WEP_ACTOR_FLAG_0100       0x00000100U
#define PLAYER_WEP_ACTOR_FLAG_20000      0x00020000U
#define PLAYER_WEP_ACTOR_FLAG_80000      0x00080000U
#define PLAYER_WEP_ACTOR_FLAG_PARTNER    0x00000020U

#define PLAYER_WEP_DESC_KIND_PARTNER     5U

#define PLAYER_WEP_DISPATCH_CASE_CB      0x00CBU
#define PLAYER_WEP_DISPATCH_CASE_CD      0x00CDU
#define PLAYER_WEP_DISPATCH_CASE_D5      0x00D5U
#define PLAYER_WEP_DISPATCH_CASE_D6      0x00D6U
#define PLAYER_WEP_DISPATCH_CASE_DF      0x00DFU
#define PLAYER_WEP_DISPATCH_CASE_F3      0x00F3U
#define PLAYER_WEP_DISPATCH_SPECIAL_44C  0x044CU

#define PLAYER_WEP_EVT_00                0U
#define PLAYER_WEP_EVT_01                1U
#define PLAYER_WEP_EVT_02                2U
#define PLAYER_WEP_EVT_0A                0x0AU
#define PLAYER_WEP_EVT_15                0x15U
#define PLAYER_WEP_EVT_32                0x32U

#define PLAYER_WEP_TAG_BASE_206C         0x206CU
#define PLAYER_WEP_TAG_BASE_2076         0x2076U
#define PLAYER_WEP_TAG_BASE_2080         0x2080U
#define PLAYER_WEP_TAG_SPAN              5U

#define PLAYER_WEP_STATE_RANGE_START     0x11U
#define PLAYER_WEP_STATE_RANGE_LEN       2U
#define PLAYER_WEP_DONE_THRESHOLD_5      5

#define PLAYER_WEP_TURN_JITTER_RAD       0.12217305600643158f
#define PLAYER_WEP_ALIGN_RAD             0.2617994248867035f
#define PLAYER_WEP_TIMER_LIMIT_30        30.0f
#define PLAYER_WEP_BYTE_NORM             0.00392156862745098
#define PLAYER_WEP_CALC45_SCALE          (-45.0f)
#define PLAYER_WEP_CALC45_OFFSET         60.0f
#define PLAYER_WEP_CALC46_SCALE          30.0f
#define PLAYER_WEP_CALC46_OFFSET         15.0f

static void PlayerWep_FillSlotTriple(PlayerWepState *pose, u8 value) {
    pose->slot_140 = value;
    pose->slot_141 = value;
    pose->slot_142 = value;
}

static f32 PlayerWep_ComputeTurnRate(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;
    f32 turn_rate = actor->desc->turn_rate_6c;

    if (AnimPose_Get_0130(actor_raw) != NULL) {
        turn_rate += Math_Update_0064(0.0f, PLAYER_WEP_TURN_JITTER_RAD);
    }
    return turn_rate;
}

static f32 PlayerWep_ScaleByteWeight(u8 weight, f32 scale, f32 offset) {
    return ((f32)((f64)(f32)weight * PLAYER_WEP_BYTE_NORM) * scale) + offset;
}

void PlayerWep_Update_0033(void *actor_raw, s32 state_addr) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = (PlayerWepState *)(uintptr_t)(u32)state_addr;
    PlayerWepWorldEvent event_data;

    WorldEvt_Get_0026(
        &event_data,
        0,
        actor->inline_pose.slot_04 + 1,
        0,
        PLAYER_WEP_EVT_FLAG_MASK,
        0
    );
    PlayerMove_Update_0198(actor_raw, state, &event_data);
}

void PlayerWep_Get_0034(void *actor_raw) {
    PlayerWepActor *actor = actor_raw;

    actor->inline_pose.state_flags |= PLAYER_WEP_POSE_FLAG_80000000;
}

void PlayerWep_Update_0035(s32 actor_addr, s32 state_addr, void *event_cfg_raw) {
    PlayerWepActor *actor = (PlayerWepActor *)(uintptr_t)(u32)actor_addr;
    PlayerWepState *state = (PlayerWepState *)(uintptr_t)(u32)state_addr;
    const PlayerWepEventConfig *event_cfg = event_cfg_raw;
    PlayerWepWorldEvent event_data;

    WorldEvt_Get_0026(
        &event_data,
        0,
        (s32)event_cfg->event_type_0c,
        0,
        PLAYER_WEP_EVT_FLAG_MASK,
        0
    );
    PlayerMove_Update_0198(actor, state, &event_data);
}

void PlayerWep_Get_0036(void *actor_raw, void *pose_raw) {
    PlayerWepState *pose = pose_raw;

    (void)actor_raw;
    PlayerWep_FillSlotTriple(pose, 1U);
}

void PlayerWep_Get_0037(void *actor_raw, void *pose_raw) {
    PlayerWepState *pose = pose_raw;

    (void)actor_raw;
    PlayerWep_FillSlotTriple(pose, 4U);
}

void PlayerWep_Dispatch_0038(void *actor_raw, void *pose_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;

    switch (actor->type_id_c4) {
    case PLAYER_WEP_DISPATCH_CASE_CB:
        MissionCore_Update_0014(actor_raw, pose_raw);
        break;
    case PLAYER_WEP_DISPATCH_CASE_CD:
        MissionCore_Update_0002((s32)(uintptr_t)actor_raw, pose_raw);
        break;
    case PLAYER_WEP_DISPATCH_CASE_D5:
        MissionCore_Update_0046(actor_raw, pose_raw);
        break;
    case PLAYER_WEP_DISPATCH_CASE_D6:
        MissionCore_Update_0059(actor_raw, pose_raw);
        break;
    case PLAYER_WEP_DISPATCH_CASE_DF:
        SwarmAi_Update_0003(actor_raw, pose_raw);
        break;
    case PLAYER_WEP_DISPATCH_CASE_F3:
        SwarmAi_Update_0044(actor_raw, pose_raw);
        break;
    default:
        {
            u8 event_id;

            if (actor->type_id_c4 == PLAYER_WEP_DISPATCH_SPECIAL_44C) {
                event_id = PLAYER_WEP_EVT_32;
            } else if ((actor->status_flags & PLAYER_WEP_ACTOR_FLAG_80000) != 0U) {
                event_id = PLAYER_WEP_EVT_02;
            } else {
                event_id = PLAYER_WEP_EVT_00;
            }
            WorldEvt_Update_0016(actor_raw, pose_raw, event_id);
            pose->step_done_37 = 0;
            break;
        }
    }

    if (WorldGrid_Update_0014(gSceneRegistry, actor_raw) == 1) {
        actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_0100;
    }
}

void PlayerWep_Update_0039(void *actor_raw, void *pose_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;
    void *actor_slot_raw = gRenderState_0085;
    const PlayerWepActorSlot *actor_slot = actor_slot_raw;
    PlayerWepActor *partner = actor_slot->actor;

    if (pose->slot_04 != 0 &&
        partner != NULL &&
        (pose->flags_3c & PLAYER_WEP_POSE_FLAG_1000) == 0U &&
        pose->partner_actor_124 == NULL &&
        partner == pose->detected_actor_8c &&
        partner->desc->kind_id == PLAYER_WEP_DESC_KIND_PARTNER) {
        pose->partner_actor_124 = partner;
        PlayerWep_Stub_0167(partner, &partner->inline_pose, actor_raw);
        actor->flags_2a4 |= PLAYER_WEP_ACTOR_FLAG_PARTNER;
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_15);
    }
}

void *PlayerWep_Get_0040(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;

    return actor->desc->gate_handle_1c;
}

void PlayerWep_Update_0041(void *actor_raw, void *pose_raw) {
    PlayerWepState *pose = pose_raw;

    if (pose->target_entity_84 != NULL) {
        PlayerWepSensePair sense_info;
        f32 turn_rate;

        WorldEvt_Update_0036(actor_raw, pose_raw, &sense_info, 0, 1);
        turn_rate = PlayerWep_ComputeTurnRate(actor_raw);
        WorldEvt_Update_0031(actor_raw, pose_raw, turn_rate, sense_info.primary.angle);
    }

    if (pose->anim_done_flag != 0 || pose->step_done_37 == 1) {
        CoreCmd_Update_0042(&pose->anim_ctrl_98);
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_0A);
    }
}

void PlayerWep_Update_0042(void *actor_raw, void *pose_raw) {
    const PlayerWepState *pose = pose_raw;
    void *origin_x_raw = kPlayerTable_0080;
    const PlayerWepScalarF32 *origin_x = origin_x_raw;
    void *origin_y_raw = kPlayerTable_0081;
    const PlayerWepScalarF32 *origin_y = origin_y_raw;
    void *origin_z_raw = kPlayerTable_0082;
    const PlayerWepScalarF32 *origin_z = origin_z_raw;
    PlayerWepSensePair sense_info;
    f32 turn_rate;
    f32 turn_angle;

    turn_rate = PlayerWep_ComputeTurnRate(actor_raw);
    turn_angle = WorldEvt_Update_0039(actor_raw, origin_x->value, origin_y->value, origin_z->value);
    WorldEvt_Update_0031(actor_raw, pose_raw, turn_rate, turn_angle);
    WorldEvt_Update_0036(actor_raw, pose_raw, &sense_info, 1, 1);

    if (pose->anim_done_flag >= PLAYER_WEP_DONE_THRESHOLD_5 ||
        (pose->anim_done_flag != 0 && pose->target_entity_84 != NULL)) {
        PlayerMove_Dispatch_0206(actor_raw, pose_raw);
    }
}

void PlayerWep_Update_0043(void *actor_raw, void *pose_raw) {
    PlayerMove_Dispatch_0206(actor_raw, pose_raw);
}

void PlayerWep_Update_0044(void *actor_raw, void *pose_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;
    u16 anim_tag;

    actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_20000;
    anim_tag = pose->anim_tag_cc;
    if (((u32)anim_tag - PLAYER_WEP_TAG_BASE_206C) < PLAYER_WEP_TAG_SPAN ||
        ((u32)anim_tag - PLAYER_WEP_TAG_BASE_2076) < PLAYER_WEP_TAG_SPAN ||
        ((u32)anim_tag - PLAYER_WEP_TAG_BASE_2080) < PLAYER_WEP_TAG_SPAN) {
        if (WorldEvt_Update_0024(actor_raw, pose_raw, pose->target_entity_84, PLAYER_WEP_ALIGN_RAD) != 0) {
            pose->timer_40 = 0.0f;
            return;
        }
        if (PLAYER_WEP_TIMER_LIMIT_30 < pose->timer_40) {
            WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_0A);
        }
    } else if (pose->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_0A);
    }
}

void PlayerWep_Calc_0045(void *actor_raw, void *pose_raw) {
    PlayerWepState *pose = pose_raw;

    (void)actor_raw;
    if (((u32)pose->state_34 - PLAYER_WEP_STATE_RANGE_START) < PLAYER_WEP_STATE_RANGE_LEN) {
        pose->timer_130 = PlayerWep_ScaleByteWeight(
            pose->weight_d0,
            PLAYER_WEP_CALC45_SCALE,
            PLAYER_WEP_CALC45_OFFSET
        );
    }
    pose->state_flags &= ~PLAYER_WEP_POSE_FLAG_04000000;
}

void PlayerWep_Calc_0046(void *actor_raw, void *pose_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;

    pose->state_flags &= ~PLAYER_WEP_POSE_FLAG_04000000;
    actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_20000;
    pose->timer_64 = PlayerWep_ScaleByteWeight(
        pose->weight_d0,
        PLAYER_WEP_CALC46_SCALE,
        PLAYER_WEP_CALC46_OFFSET
    );
}

void PlayerWep_Update_0047(void *actor_raw, void *pose_raw) {
    const PlayerWepState *pose = pose_raw;

    if (pose->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_0A);
    }
}

void PlayerWep_Update_0048(void *actor_raw, void *pose_raw) {
    const PlayerWepState *pose = pose_raw;
    PlayerWepActor *partner = pose->partner_actor_124;

    (void)actor_raw;
    WorldEvt_Update_0016(partner, &partner->inline_pose, PLAYER_WEP_EVT_01);
}
