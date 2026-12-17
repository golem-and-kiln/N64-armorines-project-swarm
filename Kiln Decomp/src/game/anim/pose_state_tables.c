/* Actor pose state tables, enter/update callbacks, and descriptor queries. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/pose_state_tables.h"

#define ANIM_POSE_DEFAULT_SOUND_ID 0x5334
#define ANIM_POSE_SCENE_MODE_ACTIVE 4
#define ANIM_POSE_STATE_C9 0xC9U
#define ANIM_POSE_STATE_CA 0xCAU
#define ANIM_POSE_STATE_CB 0xCBU
#define ANIM_POSE_STATE_CC 0xCCU
#define ANIM_POSE_TIMEOUT_THRESHOLD 7.5f

#define ANIM_POSE_FLAG_BIT_8 0x00000100U
#define ANIM_POSE_FLAG_BIT_13 0x00002000U
#define ANIM_POSE_FLAG_BIT_16 0x00010000U
#define ANIM_POSE_FLAG_BIT_27 0x08000000U
#define ANIM_POSE_FX_PRIMARY 0x00040000U
#define ANIM_POSE_FX_SECONDARY 0x00800000U

static void AnimPose_DispatchActiveSlotEvents(AnimPoseActor *actor, void *pose_raw,
                                              const AnimPoseSlotParams *slot, s32 evt_kind) {
    if (slot->hud_param != -1) {
        Hud_Update_0112((s16)slot->hud_param, actor->pos_x, actor->pos_y, actor->pos_z, 0, -1);
    }
    if (slot->evt_id != -1) {
        WorldEvt_Update_0047(actor, slot->evt_id, actor->pos_x, actor->pos_y, actor->pos_z, 0);
    }
    WorldEvt_Update_0041(actor, pose_raw, evt_kind, slot->evt_flags);
}

void AnimPose_Update_0001(s32 actor_addr, void *pose_raw) {
    void *actor_raw = (AnimPoseActor *)(uintptr_t)(u32)actor_addr;
    AnimPoseController *pose = pose_raw;

    AnimPose_Get_0003(actor_raw, pose);
    PlayerWep_Get_0121(actor_raw, pose);
    pose->state_table = kAnimTable_0007;
    pose->update_fn = PlayerWep_Update_0123;
}

void AnimPose_Update_0002(s32 actor_addr, s32 pose_addr) {
    void *actor_raw = (AnimPoseActor *)(uintptr_t)(u32)actor_addr;
    void *pose_raw = (AnimPoseController *)(uintptr_t)(u32)pose_addr;

    AnimPose_Update_0004(actor_raw, pose_addr);
    PlayerWep_Update_0122(actor_raw, pose_raw);
}

void AnimPose_Get_0003(void *actor_raw, void *pose_raw) {
    AnimPoseController *pose = pose_raw;

    (void)actor_raw;
    pose->state_table = kAnimTable_0008;
    pose->update_fn = AnimPose_Get_0005;
    pose->alt_update_fn = AnimPose_Update_0018;
}

void AnimPose_Update_0004(void *actor_raw, s32 pose_addr) {
    AnimPoseActor *actor = actor_raw;
    void *pose_raw = (AnimPoseController *)(uintptr_t)(u32)pose_addr;

    if (RenderSet_Update_0031(gSceneRegistry, actor) == 1) {
        WorldEvt_Update_0016(actor, pose_raw, ANIM_POSE_STATE_CA);
        return;
    }

    WorldEvt_Update_0016(actor, pose_raw, ANIM_POSE_STATE_C9);
    actor->status_flags |= ANIM_POSE_FLAG_BIT_16;
}

void AnimPose_Get_0005(void *actor_raw, void *pose_raw) {
    AnimPoseController *pose = pose_raw;
    AnimPoseStateDesc *state = pose->active_state;

    if (state != NULL && state->on_update != NULL) {
        state->on_update(actor_raw, pose_raw);
    }
}

s32 AnimPose_Get_0006(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    s32 sound_id = actor->desc->default_sound_id;

    if (sound_id == 0) {
        sound_id = ANIM_POSE_DEFAULT_SOUND_ID;
    }
    return sound_id;
}

void *AnimPose_Get_0007(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;

    return (AnimPoseIdResult *)(uintptr_t)(u32)actor->desc->primary.pose_id;
}

void AnimPose_Update_0008(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    const SwarmActorInstance *swarm_actor = actor_raw;
    const AnimPoseController *pose = pose_raw;
    const AnimPoseDetailDesc *desc = actor->desc;
    void *scene_raw = gSceneRegistry;
    const AnimPoseSceneRegistry *scene = scene_raw;
    s32 scene_mode;

    RenderSet_Update_0030(gSceneRegistry, actor, 1);
    SwarmActor_DispatchEffectPrimary(swarm_actor, ANIM_POSE_FX_PRIMARY, (u32)(uintptr_t)actor);

    if (pose->active_flag == 0) {
        actor->status_flags &= ~ANIM_POSE_FLAG_BIT_16;
    }
    if (desc->primary.pose_id == 0) {
        actor->status_flags &= ~(ANIM_POSE_FLAG_BIT_13 | ANIM_POSE_FLAG_BIT_8);
    }

    scene_mode = scene->mode;
    if (scene_mode == ANIM_POSE_SCENE_MODE_ACTIVE) {
        AnimPose_DispatchActiveSlotEvents(actor, pose_raw, &desc->primary, 4);
        RenderFx_Update_0022(&gRenderState_0107, (s32)(uintptr_t)actor);
    }

    if (scene_mode != ANIM_POSE_SCENE_MODE_ACTIVE || scene->mode != scene_mode) {
        actor->status_flags = (actor->status_flags & ~ANIM_POSE_FLAG_BIT_8) | ANIM_POSE_FLAG_BIT_27;
    }
}

void AnimPose_Get_0009(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    const AnimPoseController *pose = pose_raw;

    if (pose->anim_done_flag != 0 && (actor->desc->action_flags & 0x4U) != 0U) {
        actor->status_flags &= ~(ANIM_POSE_FLAG_BIT_13 | ANIM_POSE_FLAG_BIT_8);
    }
}

void *AnimPose_Get_0010(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;

    return (AnimPoseIdResult *)(uintptr_t)(u32)actor->desc->secondary.pose_id;
}

void AnimPose_Update_0011(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    const SwarmActorInstance *swarm_actor = actor_raw;
    const AnimPoseDetailDesc *desc = actor->desc;
    void *scene_raw = gSceneRegistry;
    const AnimPoseSceneRegistry *scene = scene_raw;

    RenderSet_Update_0030(gSceneRegistry, actor, 1);
    actor->status_flags &= ~ANIM_POSE_FLAG_BIT_16;
    SwarmActor_DispatchEffectPrimary(swarm_actor, ANIM_POSE_FX_SECONDARY, (u32)(uintptr_t)actor);

    if (desc->secondary.pose_id == 0) {
        actor->status_flags &= ~(ANIM_POSE_FLAG_BIT_13 | ANIM_POSE_FLAG_BIT_8);
    }

    if (scene->mode == ANIM_POSE_SCENE_MODE_ACTIVE) {
        AnimPose_DispatchActiveSlotEvents(actor, pose_raw, &desc->secondary, 8);
    }
}

void AnimPose_Update_0012(void *actor_raw, void *pose_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseController *pose = pose_raw;

    if (pose->anim_done_flag != 0 && (actor->desc->action_flags & 0x20U) != 0U) {
        WorldEvt_Update_0016(actor_raw, pose_raw, ANIM_POSE_STATE_CC);
    }
}

void AnimPose_Update_0013(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseController *pose = pose_raw;

    pose->post_update_fn = AnimPose_Update_0019;
    actor->counter_2a4 = 0;
    actor->status_flags &= ~ANIM_POSE_FLAG_BIT_16;
    WorldEvt_Update_0050(actor_raw, pose_raw);
}

void AnimPose_Update_0014(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;

    WorldEvt_Update_0050(actor_raw, pose_raw);
    if (ANIM_POSE_TIMEOUT_THRESHOLD < actor->pose_timer) {
        actor->status_flags &= ~(ANIM_POSE_FLAG_BIT_13 | ANIM_POSE_FLAG_BIT_8);
    }
}

void AnimPose_Update_0015(void *actor_raw, void *pose_raw) {
    WorldEvt_Update_0016(actor_raw, pose_raw, ANIM_POSE_STATE_CA);
    RenderSet_Update_0030(gSceneRegistry, actor_raw, 1);
}

void AnimPose_Update_0016(void *actor_raw, void *pose_raw) {
    WorldEvt_Update_0016(actor_raw, pose_raw, ANIM_POSE_STATE_CB);
}
