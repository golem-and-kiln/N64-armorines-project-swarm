/*
 * Swarm AI boss state machine callbacks for initialization, periodic meter
 * recharge, render-list group checks, steering, and animation-timed flags.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/boss_meter_steering.h"

static void SwarmAi_TickPeriodicMeter(SwarmAiMissionState *mission) {
    const void *frame_raw = kBootTable_0028;
    const SwarmAiUintSlot *frame_slot = frame_raw;

    if ((frame_slot->value % SWARM_AI_METER_TICK_MOD) == 0U) {
        s32 next_value = mission->meter_3c + SWARM_AI_METER_STEP_INC;
        s32 percent;

        if (next_value >= mission->meter_max_38) {
            next_value = mission->meter_max_38;
        }

        /* Offset 0x30 of gMissionState_0727 aliases gMissionState_0728 in RDRAM. */
        mission->meter_30 = next_value;
        gMissionState_0728 = next_value;

        percent = ((gMissionState_0728 >> 8) * SWARM_AI_PERCENT_MAX) /
                  (gMissionState_0729 >> 8);
        mission->meter_3c = next_value;

        if (percent > SWARM_AI_PERCENT_MAX) {
            percent = SWARM_AI_PERCENT_MAX;
        } else if (percent < SWARM_AI_PERCENT_MIN) {
            percent = SWARM_AI_PERCENT_MIN;
        }

        Ai_Stub_0018(gAiState_0045, percent);
    }
}

static s32 SwarmAi_CountActiveByTag(u16 group_tag) {
    const void *list_raw = gRenderState_0102;
    const SwarmAiRenderList *render_list = list_raw;
    s32 total = gRenderState_0103;
    s32 match_count = 0;
    s32 idx;

    for (idx = 0; idx < total; idx++) {
        const SwarmAiActor *entry = render_list->entries[idx];

        if ((entry->desc_14->kind_00 == SWARM_AI_ACTOR_KIND_1) &&
            (entry->group_tag_c4 == group_tag)) {
            match_count++;
        }
    }

    return match_count;
}

static void SwarmAi_ClearFlagAtAnimFrame(
    void *actor_raw,
    void *ai_state_raw,
    s32 anim_tag,
    f32 frame_threshold,
    u32 clear_mask
) {
    const SwarmAiActor *actor = actor_raw;
    SwarmAiState *ai_state = ai_state_raw;
    s16 target_anim = RenderMesh_Update_0021(actor_raw, anim_tag, -1);

    if ((actor->anim_id_e8 == target_anim) &&
        (actor->anim_frame_e4 >= frame_threshold)) {
        if ((ai_state->action_flags_0c & clear_mask) != 0U) {
            ai_state->action_flags_0c &= ~clear_mask;
        }
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_01);
    }
}

void SwarmAi_Update_0001(void *actor_raw, void *ai_state_raw) {
    const SwarmAiState *ai_state = ai_state_raw;
    void *mission_raw = gMissionState_0727;
    SwarmAiMissionState *mission = mission_raw;
    const void *frame_raw = kBootTable_0028;
    const SwarmAiUintSlot *frame_slot = frame_raw;

    SwarmAi_TickPeriodicMeter(mission);

    if (mission->next_check_frame_488 < frame_slot->value) {
        s32 active_count = SwarmAi_CountActiveByTag(SWARM_AI_GROUP_TAG_DD);

        if (active_count < SWARM_AI_MIN_ACTIVE_GROUP_DD) {
            s32 idx;

            for (idx = 0; idx < mission->linked_actor_count_500; idx++) {
                SwarmAiActor *linked_actor = mission->linked_actors_49c[idx];

                WorldEvt_Update_0016(
                    linked_actor,
                    &linked_actor->ai_state_150,
                    SWARM_AI_EVT_65
                );
            }

            mission->phase_state_504 = SWARM_AI_MISSION_PHASE_3;
            WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_12);
            return;
        }
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_19);
    }
}

void SwarmAi_Update_0002(void *actor_raw, void *ai_state_raw) {
    const SwarmAiState *ai_state = ai_state_raw;
    void *mission_raw = gMissionState_0727;
    SwarmAiMissionState *mission = mission_raw;
    s32 active_count;

    SwarmAi_TickPeriodicMeter(mission);

    active_count = SwarmAi_CountActiveByTag(SWARM_AI_GROUP_TAG_DC);
    if (active_count <= 0) {
        mission->phase_state_504 = SWARM_AI_MISSION_PHASE_5;
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_12);
    } else if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_1A);
    }
}

void SwarmAi_Update_0003(void *actor_raw, void *ai_state_raw) {
    SwarmAiActor *actor = actor_raw;
    SwarmAiState *ai_state = ai_state_raw;
    const void *world_raw = gWorldState_0094;
    const SwarmAiIntSlot *world_mode = world_raw;

    gActorState_0077 = SWARM_AI_INIT_ACTOR_STATE_8FD;
    gAnimState_0047 = SWARM_AI_INIT_ANIM_STATE_1;

    ai_state->config_ptr_2c = &gAiState_0001;
    ai_state->dispatch_fn_100 = MissionCore_Dispatch_0097;
    ai_state->update_fn_108 = MissionCore_Update_0099;
    ai_state->weapon_fn_118 = PlayerWep_Update_0005;

    ai_state->progress_d0 = SWARM_AI_PROGRESS_DEFAULT_80;
    if (world_mode->value == SWARM_AI_WORLD_MODE_HARD_20) {
        ai_state->progress_d0 = SWARM_AI_PROGRESS_ALT_FF;
    }

    ai_state->update_fn_104 = SwarmAi_Update_0037;
    ai_state->action_flags_0c = SWARM_AI_INIT_ACTION_MASK_1FF;
    actor->desc_14->flags_14 |= SWARM_AI_DESC_FLAG_400000;

    WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_00);
}

void SwarmAi_Update_0004(void *actor_raw, void *ai_state_raw) {
    WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_10);
}

void SwarmAi_Update_0005(void *actor_raw, void *ai_state_raw) {
    const SwarmAiState *ai_state = ai_state_raw;

    if (ai_state->sub_state_36 == SWARM_AI_SUB_STATE_13) {
        RenderMesh_Get_0045(actor_raw);
    }
}

void SwarmAi_Update_0006(void *actor_raw, void *ai_state_raw) {
    const SwarmAiState *ai_state = ai_state_raw;
    const void *mission_raw = gMissionState_0727;
    const SwarmAiMissionState *mission = mission_raw;

    if (mission->target_dist_08 > SWARM_AI_FAR_DIST_THRESHOLD_F) {
        if ((ai_state->state_flags_00 & SWARM_AI_STATE_FLAG_20) == 0U) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_02);
        }
        return;
    }

    /* Offset 0x518 of gMissionState_0727 aliases gAiFloat_0061 in RDRAM. */
    {
        f32 heading_delta = gAiFloat_0061;
        f32 abs_delta = (heading_delta < 0.0f) ? -heading_delta : heading_delta;

        if (abs_delta > SWARM_AI_ANGLE_THRESHOLD_F) {
            u8 turn_event = (heading_delta > 0.0f) ? SWARM_AI_EVT_0C : SWARM_AI_EVT_0B;

            WorldEvt_Update_0016(actor_raw, ai_state_raw, turn_event);
        }
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_01);
    }
}

void SwarmAi_Stub_0007(void) {
}

void SwarmAi_Get_0008(void) {
    const void *frame_raw = kBootTable_0028;
    const SwarmAiUintSlot *frame_slot = frame_raw;
    void *mission_raw = gMissionState_0727;
    SwarmAiMissionState *mission = mission_raw;

    if ((frame_slot->value % SWARM_AI_METER_TICK_MOD) == 0U) {
        s32 next_value = mission->meter_3c + SWARM_AI_METER_STEP_INC;

        if (next_value >= mission->meter_max_38) {
            next_value = mission->meter_max_38;
        }

        mission->meter_3c = next_value;
        mission->meter_30 = next_value;
        gMissionState_0728 = next_value;
        mission->meter_a4 = next_value;
        mission->meter_174 = next_value;
        mission->meter_2ac = next_value;
        mission->meter_1dc = next_value;
        mission->meter_314 = next_value;
    }
}

void SwarmAi_Update_0009(void *actor_raw, void *ai_state_raw) {
    const SwarmAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_01);
    }
}

void SwarmAi_Update_0010(void *actor_raw, void *ai_state_raw) {
    const SwarmAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_01);
    }
}

void SwarmAi_Update_0011(void *actor_raw, void *ai_state_raw) {
    const SwarmAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_01);
    }
}

void SwarmAi_Update_0012(void *actor_raw, void *ai_state_raw) {
    const SwarmAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_01);
    }
}

void SwarmAi_Update_0013(void *actor_raw, void *ai_state_raw) {
    SwarmAi_ClearFlagAtAnimFrame(
        actor_raw,
        ai_state_raw,
        SWARM_AI_ANIM_TAG_5620,
        SWARM_AI_ANIM_FRAME_56_F,
        SWARM_AI_ACTION_FLAG_100
    );
}

void SwarmAi_Update_0014(void *actor_raw, void *ai_state_raw) {
    SwarmAi_ClearFlagAtAnimFrame(
        actor_raw,
        ai_state_raw,
        SWARM_AI_ANIM_TAG_5621,
        SWARM_AI_ANIM_FRAME_14_F,
        SWARM_AI_ACTION_FLAG_04
    );
}

void SwarmAi_Update_0015(void *actor_raw, void *ai_state_raw) {
    SwarmAi_ClearFlagAtAnimFrame(
        actor_raw,
        ai_state_raw,
        SWARM_AI_ANIM_TAG_5622,
        SWARM_AI_ANIM_FRAME_12_F,
        SWARM_AI_ACTION_FLAG_20
    );
}

void SwarmAi_Update_0016(void *actor_raw, void *ai_state_raw) {
    const SwarmAiState *ai_state = ai_state_raw;
    f32 heading_delta = gAiFloat_0061;
    f32 abs_delta = (heading_delta < 0.0f) ? -heading_delta : heading_delta;

    if (abs_delta < SWARM_AI_ANGLE_THRESHOLD_F) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_01);
    }

    if ((ai_state->phase_ready_cf != 0) &&
        ((ai_state->state_flags_00 & SWARM_AI_STATE_FLAG_20) == 0U)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_0B);
    }
}
