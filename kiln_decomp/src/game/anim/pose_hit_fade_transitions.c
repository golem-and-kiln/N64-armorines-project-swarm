/* Actor animation pose state transitions, hit-event counter updates, fade callbacks, and render-set toggles. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/pose_hit_fade_transitions.h"

#define ANIM_ACTOR_FLAG_0100                0x00000100U
#define ANIM_ACTOR_FLAG_2000                0x00002000U
#define ANIM_ACTOR_FLAG_10000               0x00010000U
#define ANIM_ACTOR_FLAG_08000000            0x08000000U
#define ANIM_EFFECT_FLAG_80000              0x00080000U
#define ANIM_EFFECT_FLAG_200000             0x00200000U

#define ANIM_DEF_FLAG_01                    0x00000001U
#define ANIM_DEF_FLAG_02                    0x00000002U

#define ANIM_EVENT_FLAG_01                  0x00000001U
#define ANIM_EVENT_FLAG_02                  0x00000002U
#define ANIM_EVENT_FLAG_40                  0x00000040U
#define ANIM_EVENT_FLAG_100                 0x00000100U
#define ANIM_EVENT_FLAG_200                 0x00000200U

#define ANIM_HIT_FLAG_100000                0x00100000U
#define ANIM_HIT_FLAG_200000                0x00200000U
#define ANIM_HIT_FLAG_400000                0x00400000U
#define ANIM_HIT_FLAG_800000                0x00800000U

#define ANIM_EVENT_ID_PRIMARY               0xCAU
#define ANIM_EVENT_ID_ALT                   0xCBU
#define ANIM_SCENE_MODE_ALT                 4U

#define ANIM_FADE_RATE_SCALE                34.0f
#define ANIM_FADE_ALPHA_MAX                 255.0f
#define ANIM_CALC_THRESHOLD                 30.0f

s32 AnimPose_Get_0017(void *unused_param) {
    (void)unused_param;
    return 0;
}

void AnimPose_Update_0018(void *actor_ptr, void *pose_state_ptr, void *hit_info_ptr) {
    AnimPoseActor *actor = actor_ptr;
    AnimPoseState *pose_state = pose_state_ptr;
    const AnimPoseHitInfo *hit_info = hit_info_ptr;
    const AnimPoseActorDef *def = actor->def;
    u32 event_flags = def->event_flags;
    s32 matched = 0;

    if ((event_flags & ANIM_EVENT_FLAG_01) != 0U) {
        matched = ((hit_info->flags & ANIM_HIT_FLAG_100000) != 0U) ? 1 : 0;
    }
    if ((event_flags & ANIM_EVENT_FLAG_02) != 0U && (hit_info->flags & ANIM_HIT_FLAG_400000) != 0U) {
        matched = 1;
    }
    if ((def->event_flags & ANIM_EVENT_FLAG_100) != 0U && (hit_info->flags & ANIM_HIT_FLAG_800000) != 0U) {
        matched = 1;
    }
    if ((def->event_flags & ANIM_EVENT_FLAG_200) != 0U && (hit_info->flags & ANIM_HIT_FLAG_200000) != 0U) {
        matched = 1;
    }

    if (matched != 0) {
        s32 remaining = pose_state->hit_counter_04 - hit_info->amount;
        if (remaining < 0) {
            remaining = 0;
        }
        pose_state->hit_counter_04 = remaining;
        if (remaining == 0) {
            u8 event_id = ((actor->def->event_flags & ANIM_EVENT_FLAG_40) != 0U)
                ? ANIM_EVENT_ID_ALT
                : ANIM_EVENT_ID_PRIMARY;
            WorldEvt_Update_0016(actor_ptr, pose_state_ptr, event_id);
        }
    }
}

void AnimPose_Update_0019(void *actor_ptr, void *pose_state_ptr, void *render_arg_ptr) {
    const AnimPoseState *pose_state = pose_state_ptr;
    void *fog_raw = kBootTable_0018;
    AnimPoseFogState *fog_state = fog_raw;
    void *fade_raw = kBootTable_0020;
    AnimPoseFadeValue *fade_value = fade_raw;
    f32 alpha = ANIM_FADE_ALPHA_MAX - (pose_state->fade_progress * ANIM_FADE_RATE_SCALE);

    fog_state->active = 1U;
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    fade_value->alpha = alpha;
    RenderMesh_Update_0052(actor_ptr, pose_state_ptr, render_arg_ptr);
}

s32 AnimPose_Stub_0020(void) {
    return 1;
}

void AnimPose_Get_0021(void *actor_ptr, void *pose_state_ptr) {
    const AnimPoseState *pose_state = pose_state_ptr;
    const AnimPoseDesc *desc = pose_state->cur_desc;

    if (desc != NULL && desc->on_enter != NULL) {
        desc->on_enter(actor_ptr, pose_state_ptr);
    }
}

void AnimPose_Get_0022(void *actor_ptr, void *pose_state_ptr) {
    AnimPoseActor *actor = actor_ptr;
    AnimPoseState *pose_state = pose_state_ptr;
    void *on_enter_fn = AnimPose_Get_0021;
    void *on_update_fn = AnimPose_Update_0036;

    pose_state->anim_table = kAnimTable_0009;
    pose_state->on_enter = on_enter_fn;
    pose_state->on_update = on_update_fn;
    pose_state->pitch_bits_11c = 0;
    pose_state->roll_gate_120 = 0;
    pose_state->transition_state_124 = 0;

    if ((actor->def->config_flags & ANIM_DEF_FLAG_01) != 0U) {
        actor->status_flags |= ANIM_ACTOR_FLAG_10000;
    } else {
        actor->status_flags &= ~ANIM_ACTOR_FLAG_10000;
    }
}

void AnimPose_Update_0023(s32 actor_addr, s32 pose_state_addr) {
    AnimPoseActor *actor_ptr = (AnimPoseActor *)(uintptr_t)(u32)actor_addr;
    AnimPoseState *pose_state_ptr = (AnimPoseState *)(uintptr_t)(u32)pose_state_addr;
    u8 transition_flag = (WorldGrid_Update_0014(gSceneRegistry, actor_ptr) == 1) ? 1U : 0U;

    WorldEvt_Update_0016(actor_ptr, pose_state_ptr, transition_flag);
}

s16 AnimPose_Get_0024(void *actor_ptr) {
    AnimPoseActor *actor = actor_ptr;
    s16 trigger_val = actor->def->trigger_val_20;

    if (trigger_val != 0) {
        actor->status_flags |= ANIM_ACTOR_FLAG_2000;
    } else {
        actor->status_flags &= ~ANIM_ACTOR_FLAG_2000;
    }
    return trigger_val;
}

void AnimPose_Update_0025(void *actor_ptr, void *pose_state_ptr) {
    AnimPoseState *pose_state = pose_state_ptr;
    const SwarmActorInstance *actor = actor_ptr;

    WorldGrid_Update_0013(gSceneRegistry, actor_ptr, 0U);
    SwarmActor_DispatchEffectPrimary(actor, ANIM_EFFECT_FLAG_200000, (u32)(uintptr_t)actor_ptr);
    pose_state->transition_state_124 = 0;
}

s16 AnimPose_Get_0026(void *actor_ptr) {
    AnimPoseActor *actor = actor_ptr;
    s16 trigger_val = actor->def->trigger_val_28;

    if (trigger_val != 0) {
        actor->status_flags |= ANIM_ACTOR_FLAG_2000;
    } else {
        actor->status_flags &= ~(ANIM_ACTOR_FLAG_2000 | ANIM_ACTOR_FLAG_0100);
    }
    return trigger_val;
}

void AnimPose_Update_0027(void *actor_ptr) {
    AnimPoseActor *actor = actor_ptr;
    const AnimPoseActorDef *def = actor->def;
    const SwarmActorInstance *swarm_actor = actor_ptr;
    void *scene_raw = gSceneRegistry;
    const AnimPoseSceneHeader *scene = scene_raw;

    WorldGrid_Update_0013(gSceneRegistry, actor_ptr, 1U);
    SwarmActor_DispatchEffectPrimary(swarm_actor, ANIM_EFFECT_FLAG_80000, (u32)(uintptr_t)actor_ptr);
    RenderFx_Update_0022(&gRenderState_0107, (s32)(uintptr_t)actor_ptr);

    if (scene->mode != ANIM_SCENE_MODE_ALT) {
        actor->status_flags |= ANIM_ACTOR_FLAG_08000000;
        if ((def->config_flags & ANIM_DEF_FLAG_02) != 0U) {
            actor->status_flags &= ~(ANIM_ACTOR_FLAG_2000 | ANIM_ACTOR_FLAG_0100);
        }
        if (actor->def->trigger_val_28 == 0) {
            actor->status_flags &= ~ANIM_ACTOR_FLAG_0100;
        }
    }
}

void AnimPose_Update_0028(void *actor_ptr, void *pose_state_ptr) {
    AnimPoseActor *actor = actor_ptr;
    const AnimPoseState *pose_state = pose_state_ptr;
    const AnimPoseActorDef *def = actor->def;

    if (pose_state->active_flag != 0) {
        if ((def->config_flags & ANIM_DEF_FLAG_02) != 0U) {
            actor->status_flags &= ~(ANIM_ACTOR_FLAG_2000 | ANIM_ACTOR_FLAG_0100);
        }
        if (pose_state->roll_gate_120 != 0) {
            WorldEvt_Update_0016(actor_ptr, pose_state_ptr, 0U);
        }
    }
}

void AnimPose_Get_0029(void *actor_ptr, void *pose_state_ptr) {
    AnimPoseState *pose_state = pose_state_ptr;
    void *on_update_fn = AnimPose_Update_0037;

    (void)actor_ptr;
    pose_state->on_update = on_update_fn;
}

void AnimPose_Calc_0030(void *actor_ptr) {
    AnimPoseActor *actor = actor_ptr;

    if (ANIM_CALC_THRESHOLD < actor->threshold_val) {
        actor->status_flags &= ~(ANIM_ACTOR_FLAG_2000 | ANIM_ACTOR_FLAG_0100);
    }
}

void AnimPose_Update_0031(void *actor_ptr, void *pose_state_ptr) {
    WorldEvt_Update_0016(actor_ptr, pose_state_ptr, 1U);
}

void AnimPose_Update_0032(void *render_slot_ptr) {
    const AnimPoseRenderSlot *render_slot = render_slot_ptr;

    RenderSet_Update_0020(gSceneRegistry, (s32)render_slot->group_index, (s32)render_slot->bit_index, 1);
}
