/* Player weapon animation selection, partner state, proximity alert, and lifecycle handlers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/weapon_anim_proximity_alert.h"

#define PLAYER_WEP_ACTOR_KIND_1          1U
#define PLAYER_WEP_ACTOR_KIND_4          4U

#define PLAYER_WEP_SCENE_FLAG_400000     0x00400000U
#define PLAYER_WEP_SCENE_FLAG_C0         0x00C0U

#define PLAYER_WEP_POSE_FLAG_01          0x00000001U
#define PLAYER_WEP_POSE_FLAG_20          0x00000020U
#define PLAYER_WEP_POSE_PHASE_MASK       0x03F00000U
#define PLAYER_WEP_POSE_PHASE_UPPER      0x00C00000U
#define PLAYER_WEP_POSE_PHASE_MID        0x00200000U
#define PLAYER_WEP_POSE_PHASE_LOW        0x00100000U

#define PLAYER_WEP_SUBMODE_MASK_0        0x001FU
#define PLAYER_WEP_SUBMODE_MASK_1        0x03E0U
#define PLAYER_WEP_SUBMODE_MASK_2        0x7C00U

#define PLAYER_WEP_TAG_M0_MIN            0x07D0
#define PLAYER_WEP_TAG_M0_MAX            0x07E9
#define PLAYER_WEP_TAG_M1_MIN            0x0834
#define PLAYER_WEP_TAG_M1_MAX            0x084D
#define PLAYER_WEP_TAG_M2_MIN            0x0898
#define PLAYER_WEP_TAG_M2_MAX            0x089D

#define PLAYER_WEP_DISPATCH_TAG_BASE     0x1B6C
#define PLAYER_WEP_DISPATCH_TAG_COUNT    0x16U
#define PLAYER_WEP_DISPATCH_STRIDE       5

#define PLAYER_WEP_ACTOR_FLAG_0100       0x00000100U
#define PLAYER_WEP_ACTOR_FLAG_2000       0x00002000U
#define PLAYER_WEP_ACTOR_FLAG_10000      0x00010000U
#define PLAYER_WEP_ACTOR_FLAG_20000      0x00020000U
#define PLAYER_WEP_ACTOR_FLAG_80000      0x00080000U
#define PLAYER_WEP_ACTOR_FLAG_01000000   0x01000000U
#define PLAYER_WEP_FLAGS_2A4_PARTNER     0x00000020U
#define PLAYER_WEP_DESC_FLAG_NO_GRID     0x00000020U

#define PLAYER_WEP_STATE_36              0x36
#define PLAYER_WEP_STATE_37              0x37
#define PLAYER_WEP_STATE_RANGE_LEN       7U

#define PLAYER_WEP_EVT_02                2U
#define PLAYER_WEP_EVT_0A                0x0AU
#define PLAYER_WEP_EVT_37                0x37U
#define PLAYER_WEP_EVT_3D                0x3DU

#define PLAYER_WEP_ALERT_STRENGTH_1      45.0f
#define PLAYER_WEP_ALERT_STRENGTH_2      105.0f
#define PLAYER_WEP_ALERT_STRENGTH_3      150.0f
#define PLAYER_WEP_ALERT_MAX_DIST        4096.0f
#define PLAYER_WEP_ALERT_INV_DIST        0.000244140625f
#define PLAYER_WEP_TIMER_THRESHOLD_7_5   7.5f

static u16 PlayerWep_SubmodeMask(s8 sub_mode) {
    switch (sub_mode) {
    case 0:
        return PLAYER_WEP_SUBMODE_MASK_0;
    case 1:
        return PLAYER_WEP_SUBMODE_MASK_1;
    case 2:
        return PLAYER_WEP_SUBMODE_MASK_2;
    default:
        return 0U;
    }
}

s32 PlayerWep_Update_0001(void *actor_raw, void *pose_raw) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;
    const PlayerWepDesc *desc = actor->desc;
    s32 anim_id = -1;
    u32 orig_flags = pose->state_flags;
    u32 phase_bits = orig_flags & PLAYER_WEP_POSE_PHASE_MASK;
    u32 base_flags = orig_flags & ~PLAYER_WEP_POSE_PHASE_MASK;
    s8 sub_mode = pose->sub_mode_143;

    if (desc->kind_id != PLAYER_WEP_ACTOR_KIND_1) {
        return 0;
    }

    if (actor->parent_10 != NULL) {
        const PlayerWepSceneEntry *scene_entry = RenderSet_Update_0012(gSceneRegistry, actor->parent_10);

        if (scene_entry != NULL &&
            ((scene_entry->flags_44 & PLAYER_WEP_SCENE_FLAG_400000) != 0U ||
             (scene_entry->flags_52 & PLAYER_WEP_SCENE_FLAG_C0) != 0U)) {
            anim_id = (s32)PlayerMove_Update_0181(actor_raw, pose_raw);
            if (anim_id != -1) {
                return anim_id;
            }
        }
    }

    if ((phase_bits & PLAYER_WEP_POSE_PHASE_UPPER) != 0U) {
        u16 sub_mask = PlayerWep_SubmodeMask(sub_mode);

        if ((desc->event_mask_a0 & sub_mask) != 0U) {
            if (sub_mode == 0) {
                anim_id = (s32)PlayerMove_Update_0178(actor_raw, pose_raw);
            } else if (sub_mode == 1) {
                anim_id = (s32)PlayerMove_Update_0179(actor_raw, pose_raw);
            } else if (sub_mode == 2) {
                anim_id = (s32)PlayerMove_Update_0180(actor_raw, pose_raw);
            }
        }
        if (RenderMesh_Update_0021(actor_raw, anim_id, -1) == -1) {
            phase_bits = PLAYER_WEP_POSE_PHASE_MID;
        }
    }

    if ((phase_bits & PLAYER_WEP_POSE_PHASE_MID) != 0U) {
        u16 sub_mask = PlayerWep_SubmodeMask(sub_mode);

        if ((desc->event_mask_9e & sub_mask) != 0U) {
            if (sub_mode == 0) {
                anim_id = (s32)PlayerMove_Update_0175(actor_raw, pose_raw);
            } else if (sub_mode == 1) {
                anim_id = (s32)PlayerMove_Update_0176(actor_raw, pose_raw);
            } else if (sub_mode == 2) {
                anim_id = (s32)PlayerMove_Update_0177(actor_raw, pose_raw);
            }
        }
        if (RenderMesh_Update_0021(actor_raw, anim_id, -1) == -1) {
            phase_bits = PLAYER_WEP_POSE_PHASE_LOW;
        }
    }

    if (anim_id == -1) {
        s16 tag = pose->anim_tag_cc;

        if (sub_mode == 0) {
            if ((desc->event_mask_9c & PLAYER_WEP_SUBMODE_MASK_0) != 0U &&
                tag >= PLAYER_WEP_TAG_M0_MIN &&
                tag < PLAYER_WEP_TAG_M0_MAX) {
                anim_id = (s32)PlayerMove_Update_0172(actor_raw, pose_raw);
            } else {
                anim_id = (s32)PlayerMove_Update_0169(actor_raw, pose_raw);
            }
        } else if (sub_mode == 1) {
            if ((desc->event_mask_9c & PLAYER_WEP_SUBMODE_MASK_1) != 0U &&
                tag >= PLAYER_WEP_TAG_M1_MIN &&
                tag < PLAYER_WEP_TAG_M1_MAX) {
                anim_id = (s32)PlayerMove_Update_0173(actor_raw, pose_raw);
            } else {
                anim_id = (s32)PlayerMove_Update_0170(actor_raw, pose_raw);
            }
        } else if (sub_mode == 2) {
            if ((desc->event_mask_9c & PLAYER_WEP_SUBMODE_MASK_2) != 0U &&
                tag >= PLAYER_WEP_TAG_M2_MIN &&
                tag < PLAYER_WEP_TAG_M2_MAX) {
                anim_id = (s32)PlayerMove_Update_0174(actor_raw, pose_raw);
            } else {
                anim_id = (s32)PlayerMove_Update_0171(actor_raw, pose_raw);
            }
        }
    }

    pose->state_flags = base_flags | phase_bits;
    return anim_id;
}

s32 PlayerWep_Dispatch_0002(s32 actor_addr, s32 pose_addr) {
    PlayerWepActor *actor = (PlayerWepActor *)(uintptr_t)(u32)actor_addr;
    PlayerWepState *pose = (PlayerWepState *)(uintptr_t)(u32)pose_addr;
    void *actor_raw = actor;
    void *pose_raw = pose;

    if (pose->sub_mode_143 == 2) {
        s32 rel_tag = (s32)(s16)((u16)pose->anim_tag_cc - (u16)PLAYER_WEP_DISPATCH_TAG_BASE);

        if ((u32)rel_tag < PLAYER_WEP_DISPATCH_TAG_COUNT) {
            s32 lane = rel_tag % PLAYER_WEP_DISPATCH_STRIDE;

            if (lane == 0) {
                s32 anim_id;

                if (pose->anim_done_flag == 0) {
                    return 0;
                }
                anim_id = (s32)PlayerMove_Update_0182(actor_raw, pose_raw);
                pose->anim_slot_ce = (s8)RenderMesh_Update_0021(actor_raw, anim_id, -1);
                pose->anim_tag_cc = (s16)anim_id;
                pose->anim_done_flag = 0;
                pose->state_flags &= ~PLAYER_WEP_POSE_FLAG_01;
                return 0;
            }
            if (lane == 1) {
                s32 anim_id;

                if (AnimPose_Update_0165(actor_raw) == 0) {
                    return 0;
                }
                anim_id = (s32)PlayerMove_Update_0183(actor_raw, pose_raw);
                pose->anim_slot_ce = (s8)RenderMesh_Update_0021(actor_raw, anim_id, -1);
                pose->anim_tag_cc = (s16)anim_id;
                pose->anim_done_flag = 0;
                pose->state_flags &= ~PLAYER_WEP_POSE_FLAG_01;
                return 0;
            }
        }
    }

    if (pose->anim_done_flag == 0) {
        pose->timer_40 = 0.0f;
        return 0;
    }

    if (pose->state_34 == PLAYER_WEP_STATE_36) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_37);
        return 0;
    }

    pose->state_flags |= PLAYER_WEP_POSE_FLAG_20;
    actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_01000000;
    WorldEvt_Update_0041(actor_raw, pose_raw, 4, actor->desc->evt_flags_20);
    actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_20000;

    if (pose->state_34 == PLAYER_WEP_STATE_37) {
        SwarmActor_DispatchEffectSecondary(actor->parent_10, 0x80U, (u32)(uintptr_t)actor_raw);
        actor->status_flags &= ~(PLAYER_WEP_ACTOR_FLAG_0100 | PLAYER_WEP_ACTOR_FLAG_2000);
        WorldEvt_Update_0050(actor_raw, pose_raw);
        if ((actor->status_flags & PLAYER_WEP_ACTOR_FLAG_80000) != 0U) {
            Anim_Update_0044(actor_raw);
        }
    } else if (pose->timer_40 > PLAYER_WEP_TIMER_THRESHOLD_7_5) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_3D);
    }

    return 0;
}

void *PlayerWep_Stub_0003(void *actor_raw, void *pose_raw) {
    const PlayerWepState *pose = pose_raw;

    (void)actor_raw;
    return pose->partner_actor_124;
}

void PlayerWep_Update_0004(void *actor_raw, void *pose_raw, s32 partner_addr) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;
    PlayerWepActor *partner = (PlayerWepActor *)(uintptr_t)(u32)partner_addr;

    pose->partner_actor_124 = partner;
    if (partner != NULL) {
        PlayerWep_Stub_0167(partner, &partner->inline_pose, actor_raw);
        actor->flags_2a4 |= PLAYER_WEP_FLAGS_2A4_PARTNER;
    } else {
        actor->flags_2a4 &= ~PLAYER_WEP_FLAGS_2A4_PARTNER;
    }
}

void PlayerWep_Update_0005(s32 actor_addr, void *entry_raw) {
    void *actor_raw = (PlayerWepActor *)(uintptr_t)(u32)actor_addr;
    const PlayerWepLightEntry *entry = entry_raw;
    const PlayerWepLightDesc *desc = entry->desc_14;
    s32 frame_idx = entry->frame_90;

    if (frame_idx >= (s32)desc->start_frame_18 && frame_idx <= (s32)desc->end_frame_19) {
        Math_Update_0047(actor_raw, entry->owner_00->slot_174);
        Math_Update_0043(actor_raw, entry->owner_00->slot_178);
    }
}

void PlayerWep_Update_0006(s32 actor_addr, void *pose_raw, void *source_pos_raw, s32 intensity_mode) {
    PlayerWepActor *actor = (PlayerWepActor *)(uintptr_t)(u32)actor_addr;
    void *actor_raw = actor;
    PlayerWepState *pose = pose_raw;
    const Vec3f *source_pos = source_pos_raw;
    f32 base_strength;
    f32 dist;
    s8 slot_val;

    if (AnimPose_Get_0131(actor_raw) != NULL) {
        return;
    }

    slot_val = pose->slot_bytes_140[(s32)pose->sub_mode_143];
    if (slot_val != 0 && slot_val != 1 && slot_val != 4) {
        return;
    }

    switch (intensity_mode) {
    case 1:
        base_strength = PLAYER_WEP_ALERT_STRENGTH_1;
        break;
    case 2:
        base_strength = PLAYER_WEP_ALERT_STRENGTH_2;
        break;
    case 3:
        base_strength = PLAYER_WEP_ALERT_STRENGTH_3;
        break;
    default:
        return;
    }

    dist = Math_Update_0018(&actor->pos.f, source_pos_raw);
    if (dist < PLAYER_WEP_ALERT_MAX_DIST) {
        f32 scaled = (base_strength * PLAYER_WEP_ALERT_INV_DIST) * (PLAYER_WEP_ALERT_MAX_DIST - dist);

        if (pose->alert_level_44 < scaled) {
            f32 next_level = pose->alert_level_44 + scaled;
            void *alert_pos_raw = kPlayerTable_0083;
            Vec3f *alert_pos = alert_pos_raw;

            if (next_level > scaled) {
                next_level = scaled;
            }
            pose->alert_level_44 = next_level;
            *alert_pos = *source_pos;
        }
    }
}

void PlayerWep_Stub_0007(void) {
}

void PlayerWep_Update_0008(s32 actor_addr, s32 pose_addr) {
    void *actor_raw = (PlayerWepActor *)(uintptr_t)(u32)actor_addr;
    void *pose_raw = (PlayerWepState *)(uintptr_t)(u32)pose_addr;

    if (AnimPose_Get_0134(actor_raw) == NULL) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_02);
    }
}

void PlayerWep_Stub_0009(void) {
}

void PlayerWep_Update_0010(void *actor_raw, void *pose_raw) {
    PlayerWepState *pose = pose_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;

    pose->timer_64 -= timing->frame_step;
    if (pose->timer_64 <= 0.0f) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_02);
    }
}

void PlayerWep_Update_0011(void *actor_raw, void *pose_raw) {
    const PlayerWepActor *actor = actor_raw;
    const PlayerWepState *pose = pose_raw;

    if (actor->desc->gate_handle_1c == NULL) {
        if (pose->slot_bytes_140[0] != 0) {
            /* In the ROM binary, PlayerMove_Step_0120 falls directly into PlayerMove_Update_0121(actor_raw). */
            PlayerMove_Step_0120(actor_raw);
            return;
        }
        if (pose->slot_bytes_140[1] == 0) {
            PlayerMove_Update_0123(actor_raw);
            return;
        }
        PlayerMove_Update_0122(actor_raw);
    }
}

void PlayerWep_Update_0012(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;
    u16 effect_id = actor->desc->effect_id_50;

    if (effect_id != 0U) {
        Hud_Update_0112(
            (s16)effect_id,
            actor->pos.raw[0],
            actor->pos.raw[1],
            actor->pos.raw[2],
            0,
            -1
        );
    }
}

void PlayerWep_Update_0013(void *actor_raw, void *pose_raw) {
    const PlayerWepActor *actor = actor_raw;
    const PlayerWepState *pose = pose_raw;

    if (actor->desc->gate_handle_1c == NULL || pose->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_0A);
    }
}

void PlayerWep_Update_0014(void *actor_raw, void *pose_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;
    u32 kind_id;

    pose->slot_04 = 0;
    pose->slot_35 = -1;
    actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_20000;
    kind_id = actor->desc->kind_id;

    if ((kind_id == PLAYER_WEP_ACTOR_KIND_1 || kind_id == PLAYER_WEP_ACTOR_KIND_4) &&
        (u32)((u8)pose->state_34 - (u8)PLAYER_WEP_STATE_36) < PLAYER_WEP_STATE_RANGE_LEN) {
        pose->state_flags |= PLAYER_WEP_POSE_FLAG_20;
    }

    if ((actor->status_flags & PLAYER_WEP_ACTOR_FLAG_80000) == 0U) {
        const SwarmActorInstance *swarm_actor = actor_raw;

        if ((actor->desc->flags_14 & PLAYER_WEP_DESC_FLAG_NO_GRID) == 0U) {
            WorldGrid_Update_0013(gSceneRegistry, actor_raw, 1U);
        }
        SwarmActor_DispatchEffectPrimary(swarm_actor, 1U, (u32)(uintptr_t)actor_raw);
    }
}

void PlayerWep_Update_0015(void *actor_raw, void *pose_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;

    pose->post_update_fn_104 = PlayerWep_Update_0094;
    pose->state_flags |= PLAYER_WEP_POSE_FLAG_20;
    actor->flags_2a4 = 0U;
    actor->status_flags &= ~(PLAYER_WEP_ACTOR_FLAG_01000000 | PLAYER_WEP_ACTOR_FLAG_10000);
    WorldEvt_Update_0050(actor_raw, pose_raw);
    SwarmActor_DispatchEffectSecondary(actor->parent_10, 0x80U, (u32)(uintptr_t)actor_raw);
}

void PlayerWep_Update_0016(void *actor_raw, void *pose_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;

    pose->slot_d8 = 0;
    WorldEvt_Update_0050(actor_raw, pose_raw);

    if (actor->inline_pose.timer_40 > PLAYER_WEP_TIMER_THRESHOLD_7_5) {
        actor->status_flags &= ~(PLAYER_WEP_ACTOR_FLAG_0100 | PLAYER_WEP_ACTOR_FLAG_2000);
        WorldEvt_Update_0050(actor_raw, pose_raw);
        if ((actor->status_flags & PLAYER_WEP_ACTOR_FLAG_80000) != 0U) {
            Anim_Update_0044(actor_raw);
        }
    }
}
