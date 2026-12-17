/* Actor animation pose state callbacks, mesh visibility toggles, and trigger handlers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/pose_mesh_visibility.h"

#define ANIM_POSE_FOG_SCALE 8.5f
#define ANIM_POSE_FOG_MAX 255.0f

void AnimPose_Update_0033(void *actor_raw, void *pose_raw) {
    WorldEvt_Update_0016(actor_raw, pose_raw, 0U);
}

void AnimPose_Update_0034(void *toggle_raw) {
    const AnimPoseSceneToggle *toggle = toggle_raw;

    RenderSet_Update_0020(gSceneRegistry, (s32)toggle->group_index, (s32)toggle->bit_index, 0);
}

void AnimPose_Update_0035(void *actor_raw, void *unused_pose, void *trigger_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseTriggerDesc *trigger = trigger_raw;
    AnimPoseSlotTarget *target;

    (void)unused_pose;

    RenderSet_Update_0025(gSceneRegistry, trigger_raw, 0);
    target = ActorSlot_Calc_0031(gRenderState_0108, actor->pos_bits_x, actor->pos_bits_y, actor->pos_bits_z);
    if (target != NULL) {
        target->slot_ca0 = (s32)trigger->target_id_0c;
    }
}

void AnimPose_Update_0036(void *actor_raw, void *pose_raw, void *event_desc_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;
    AnimPoseEventDesc *event_desc = event_desc_raw;
    const AnimPoseDesc *desc = actor->desc;
    s8 group_idx;
    s8 anim_frame;

    if (pose->mode_34 == 0) {
        group_idx = desc->primary_group;
        anim_frame = desc->primary_frame;
    } else {
        group_idx = desc->alt_group;
        anim_frame = desc->alt_frame;
    }

    event_desc->group_idx = (s32)group_idx;
    event_desc->shadow_group_idx = (s32)group_idx;
    pose->anim_frame = anim_frame;
    actor->group_mask_15c = 1U << (u32)event_desc->group_idx;

    if (event_desc->render_flag != 0) {
        RenderMesh_Update_0035(actor_raw, pose_raw, event_desc_raw);
    }

    if (event_desc->ctx_flag != 0) {
        void *buf_idx_raw = kBootTable_0027;
        const s32 *frame_buf_idx = buf_idx_raw;

        CoreCtx_Update_0015(
            event_desc->model_handle,
            actor->mtx_addr,
            1,
            (s32)(uintptr_t)&actor->frame_lights[*frame_buf_idx],
            0,
            (s32)group_idx,
            (s32)anim_frame
        );
    }
}

void AnimPose_Update_0037(void *actor_raw, void *pose_raw, void *event_desc_raw) {
    const AnimPoseState *pose = pose_raw;
    void *fog_mode_raw = kBootTable_0018;
    u32 *fog_mode = fog_mode_raw;
    void *fog_alpha_raw = kBootTable_0020;
    f32 *fog_alpha = fog_alpha_raw;
    f32 alpha = ANIM_POSE_FOG_MAX - (pose->fade_timer * ANIM_POSE_FOG_SCALE);

    *fog_mode = 1U;
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    *fog_alpha = alpha;

    RenderMesh_Update_0052(actor_raw, pose_raw, event_desc_raw);
}

void AnimPose_Update_0038(void *actor_raw, void *pose_raw, s32 anim_id) {
    AnimPoseState *pose = pose_raw;

    pose->blend_flag_35 = -1;
    pose->dirty_flag_cf = 0;
    pose->anim_id = anim_id;
    RenderMesh_Update_0046(actor_raw, anim_id, 1);
    RenderMesh_Update_0026(actor_raw);
}

void AnimPose_Get_0039(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;
    u32 flags;

    pose->anim_table = kAnimTable_0010;
    pose->callback_fn = AnimPose_Get_0041;
    flags = actor->status_flags | 0x01000000U | 0x02000000U | 0x00020000U;
    actor->status_flags = flags;
    if (gActorFreezeFlag != 1U) {
        actor->status_flags = flags | 0x10000000U;
    }
}

void AnimPose_Update_0040(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;
    u16 model_id;

    pose->anim_id = actor->desc->default_anim_id;
    WorldEvt_Update_0016(actor_raw, pose_raw, 0U);
    pose->scale_x_120 = 1.0f;
    pose->scale_y_124 = 1.0f;

    model_id = actor->model_id_c4;
    if (model_id == 0x66U || model_id == 0x69U) {
        void *render_state_raw = gRenderState_0108;
        const SwarmEntitySlot *entity_slot = render_state_raw;
        const AnimPoseRenderState *render_state = render_state_raw;
        const AnimPoseEntity *entity = SwarmEntitySlot_GetFirstEntity(entity_slot);

        if (entity != NULL &&
            (entity->sub_info->character_id_32 == 1 ||
             (render_state->mode_12d9 == 2U && (Math_Update_0056() & 1) == 0))) {
            u16 target_id = (actor->model_id_c4 == 0x66U) ? 0x67U : 0x68U;

            RenderSet_Update_0011(gSceneRegistry, actor_raw, target_id);
        }
    }

    if (WorldGrid_Update_0014(gSceneRegistry, actor_raw) == 1) {
        actor->status_flags &= ~(0x2000U | 0x0100U);
    }
}

void AnimPose_Get_0041(void *actor_raw, void *pose_raw) {
    const AnimPoseState *pose = pose_raw;

    if (pose->anim_entry != NULL && pose->anim_entry->on_event != NULL) {
        pose->anim_entry->on_event(actor_raw, pose_raw);
    }
}

s32 AnimPose_Stub_0042(void *unused_actor, void *pose_raw) {
    const AnimPoseState *pose = pose_raw;

    (void)unused_actor;
    return pose->anim_id;
}

void AnimPose_Update_0043(void *actor_raw, void *pose_raw) {
    AnimPoseState *pose = pose_raw;

    if ((u32)(pose->anim_tag_cc - 0xFA0U) < 0x401U && pose->dirty_flag_cf != 0) {
        s32 anim_id = WorldEvt_Update_0030(actor_raw, pose_raw, kPlayerTable_0006, -1);

        pose->blend_flag_35 = -1;
        pose->dirty_flag_cf = 0;
        pose->anim_id = anim_id;
        RenderMesh_Update_0046(actor_raw, anim_id, 1);
        RenderMesh_Update_0026(actor_raw);
    }
}

void AnimPose_Update_0044(void *actor_raw, void *pose_raw, void *trigger_raw) {
    AnimPoseActor *actor = actor_raw;
    const AnimPoseTriggerDesc *trigger = trigger_raw;

    AnimPose_Update_0038(actor_raw, pose_raw, (s32)trigger->anim_id_06);
    actor->status_flags |= 0x2100U;
    RenderMesh_Update_0026(actor_raw);
    WorldGrid_Update_0013(gSceneRegistry, actor_raw, 0U);
}

void AnimPose_Update_0045(void *actor_raw) {
    AnimPoseActor *actor = actor_raw;

    actor->status_flags &= ~(0x2000U | 0x0100U);
    WorldGrid_Update_0013(gSceneRegistry, actor_raw, 1U);
}

void AnimPose_Update_0046(void *toggle_raw) {
    const AnimPoseSceneToggle *toggle = toggle_raw;

    RenderSet_Update_0020(gSceneRegistry, (s32)toggle->group_index, (s32)toggle->bit_index, 1);
}

void AnimPose_Update_0047(void *actor_raw, void *flags_raw) {
    AnimPoseActor *actor = actor_raw;
    u32 *out_flags = flags_raw;

    actor->status_flags |= 0x2100U;
    if (CoreCmd_Calc_0019() != 0) {
        *out_flags |= 0x200U;
    }
    RenderMesh_Update_0026(actor_raw);
    WorldGrid_Update_0013(gSceneRegistry, actor_raw, 0U);
}

void AnimPose_Update_0048(void *toggle_raw) {
    const AnimPoseSceneToggle *toggle = toggle_raw;

    RenderSet_Update_0020(gSceneRegistry, (s32)toggle->group_index, (s32)toggle->bit_index, 0);
}
