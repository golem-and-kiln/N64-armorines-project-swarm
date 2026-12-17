/* Animation pose playback, proximity sound attenuation, and target-tracking state updates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/pose_playback_tracking.h"

#define ANIM_POSE_FRAME_END_OFFSET 3
#define ANIM_POSE_FRAME_LOOP_OFFSET 2
#define ANIM_POSE_INV_255 0.003921568859368563f
#define ANIM_POSE_TURN_DIST_MIN 10.239999771118164f
#define ANIM_POSE_TURN_DIST_FAR 204.79998779296875f
#define ANIM_POSE_TURN_RATE_SLOW 0.24434611201286316f
#define ANIM_POSE_TURN_RATE_FAST 0.7330383062362671f
#define ANIM_POSE_SIGHT_RANGE_BASE 163.83999633789062f
#define ANIM_POSE_SIGHT_RANGE_EXT 184.3199920654297f
#define ANIM_POSE_STATE_TIMER_DEFAULT 15.0f

#define ANIM_POSE_STATE_35 0x35
#define ANIM_POSE_STATE_3D 0x3D
#define ANIM_POSE_STATE_42 0x42
#define ANIM_POSE_STATE_43 0x43
#define ANIM_POSE_STATE_44 0x44
#define ANIM_POSE_STATE_45 0x45
#define ANIM_POSE_STATE_46 0x46
#define ANIM_POSE_STATE_47 0x47
#define ANIM_POSE_STATE_UNUSED_6 6

#define ANIM_POSE_SENSE_MODE_ACTIVE 4
#define ANIM_POSE_SUBSTATE_LIMIT 3

#define ANIM_POSE_FLAG_BIT_5 0x00000020U
#define ANIM_POSE_FLAG_EXT_SIGHT 0x00000400U
#define ANIM_ACTOR_FLAG_BIT_8 0x00000100U
#define ANIM_ACTOR_FLAG_BIT_13 0x00002000U
#define ANIM_ACTOR_FLAG_BIT_17 0x00020000U
#define ANIM_ACTOR_FLAG_BIT_28 0x10000000U
#define ANIM_ACTOR_FLAG_BIT_29 0x20000000U

#define ANIM_POSE_FX_1 0x00000001U
#define ANIM_POSE_FX_400 0x00000400U

void AnimPose_Update_0065(s32 actor_addr) {
    AnimPoseActor *actor = (AnimPoseActor *)(uintptr_t)(u32)actor_addr;

    AnimPose_Update_0053(actor, &actor->inline_pose);
    RenderSet_Get_0045(gSceneRegistry, actor_addr);
}

void AnimPose_Update_0066(void *actor_raw, void *pose_raw, void *event_desc_raw) {
    const AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;
    AnimPoseEventDesc *event_desc = event_desc_raw;
    AnimPoseModelSlot *model_slot = event_desc->model_handle;
    const s32 *frame_count_ptr = SwarmOffsetTable_GetEntry(model_slot->anim_table, 0);
    s32 frame_count = *frame_count_ptr;
    void *buf_idx_raw = kBootTable_0027;
    const s32 *frame_buf_idx = buf_idx_raw;

    if (pose->clamp_flag != 0) {
        f32 max_frame = (f32)(frame_count - ANIM_POSE_FRAME_END_OFFSET);
        if (max_frame < pose->anim_time) {
            pose->anim_time = max_frame;
        }
    } else if (frame_count >= ANIM_POSE_FRAME_END_OFFSET) {
        f32 loop_len = (f32)(frame_count - ANIM_POSE_FRAME_LOOP_OFFSET);
        while (loop_len <= pose->anim_time) {
            pose->anim_time -= loop_len;
        }
    }

    CoreCtx_Update_0002(model_slot->anim_table, pose->anim_time);
    event_desc->group_idx = (s32)actor->desc->group_0e;
    event_desc->shadow_group_idx = (s32)actor->desc->shadow_group_10;
    CoreCtx_Update_0015(
        model_slot,
        actor->mtx_addr,
        1,
        (s32)(uintptr_t)&actor->frame_lights[*frame_buf_idx],
        0,
        event_desc->group_idx,
        (s32)actor->desc->anim_frame_12
    );
}

void AnimPose_Calc_0067(void *actor_raw) {
    AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = actor->desc;

    if (desc->sound_id_18 == 0 || actor->inline_pose.sound_volume != 0.0f) {
        void *timing_raw = kCameraTable_0008;
        const AnimPoseFrameTiming *timing = timing_raw;

        actor->inline_pose.channel.anim_time += timing->frame_step * desc->speed_or_range_24;
    }
}

void AnimPose_Get_0068(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;
    u32 flags;

    pose->post_update_fn = AnimPose_Update_0066;
    pose->anim_time = 0.0f;
    pose->clamp_flag = 0;

    flags = actor->status_flags & ~ANIM_ACTOR_FLAG_BIT_28;
    actor->status_flags = flags;
    if ((actor->desc->variant_flags_14 & 2U) != 0U) {
        actor->status_flags = flags & ~ANIM_ACTOR_FLAG_BIT_13;
    }
}

void AnimPose_Get_0069(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;

    pose->post_update_fn = AnimPose_Update_0066;
    pose->anim_time = 0.0f;
    pose->clamp_flag = 0;
    actor->status_flags &= ~ANIM_ACTOR_FLAG_BIT_28;
}

void AnimPose_Stub_0070(void *actor_raw, void *pose_raw) {
    AnimPoseState *pose = pose_raw;

    (void)actor_raw;
    pose->clamp_flag = 1;
}

void AnimPose_Update_0071(void *actor_raw) {
    AnimPoseActor *actor = actor_raw;
    void *slot_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = slot_raw;
    AnimPoseEntity *first_entity = SwarmEntitySlot_GetFirstEntity(entity_slot);

    if (first_entity != NULL) {
        const AnimPoseDesc *desc = actor->desc;
        f32 max_dist = desc->speed_or_range_24;
        f32 max_dist_sq = max_dist * max_dist;
        s32 sound_handle = actor->inline_pose.channel.sound_handle;
        Vec3f delta;
        f32 dist_sq;

        Math_Calc_0007(&delta, &actor->pos.vec, &first_entity->pos);
        dist_sq = (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z);

        if (max_dist_sq < dist_sq && sound_handle != 0) {
            Hud_Update_0145(SwarmAudio_GetStateBuffer(), sound_handle);
            actor->inline_pose.channel.sound_handle = 0;
            return;
        }

        if (dist_sq < max_dist_sq && sound_handle == 0) {
            actor->inline_pose.channel.sound_handle = Hud_Update_0144(
                (s32)(uintptr_t)SwarmAudio_GetStateBuffer(),
                desc->sound_id_18,
                &actor->pos.vec,
                0,
                (s32)desc->sound_param_0c,
                actor
            );
            actor->inline_pose.sound_volume = 0.0f;
            return;
        }

        if (dist_sq < max_dist_sq) {
            f32 min_dist = desc->min_range_20;
            f32 min_dist_sq = min_dist * min_dist;

            if (dist_sq < min_dist_sq) {
                actor->inline_pose.sound_volume = (f32)desc->volume_1c * ANIM_POSE_INV_255;
                return;
            }
            if (min_dist_sq < max_dist_sq) {
                actor->inline_pose.sound_volume = 1.0f - ((dist_sq - min_dist_sq) / (max_dist_sq - min_dist_sq));
            }
        }
    }
}

void AnimPose_Calc_0072(s32 actor_addr, void *audio_out_raw) {
    const AnimPoseActor *actor = (AnimPoseActor *)(uintptr_t)(u32)actor_addr;
    AnimPoseAudioOut *audio_out = audio_out_raw;
    f32 volume = actor->inline_pose.sound_volume;

    audio_out->right_gain = volume;
    audio_out->left_gain = volume;
}

void AnimPose_Stub_0073(void *actor_raw, void *pose_raw) {
    AnimPoseState *pose = pose_raw;

    (void)actor_raw;
    pose->post_update_fn = NULL;
    pose->anim_time = 0.0f;
}

void AnimPose_Stub_0074(void *actor_raw, void *pose_raw) {
    AnimPoseState *pose = pose_raw;

    (void)actor_raw;
    pose->post_update_fn = NULL;
    pose->anim_time = 0.0f;
}

void AnimPose_Update_0075(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    const SwarmActorInstance *swarm_actor = actor_raw;
    AnimPoseState *pose = pose_raw;
    AnimPoseSensePair sense_info;
    AnimPoseTargetInfo target_info;
    void *nearest_entity;
    f32 max_sight_dist;

    actor->status_flags |= (ANIM_ACTOR_FLAG_BIT_17 | ANIM_ACTOR_FLAG_BIT_29);
    WorldEvt_Update_0036(actor, pose, &sense_info, 1, 1);
    WorldEvt_Update_0029(actor, pose, &target_info);
    nearest_entity = ActorSlot_Calc_0031(gRenderState_0108, actor->pos.vec.x, actor->pos.vec.y, actor->pos.vec.z);

    if (ANIM_POSE_TURN_DIST_MIN < sense_info.secondary.distance) {
        f32 turn_rate = ANIM_POSE_TURN_RATE_SLOW;

        if (sense_info.secondary.distance < ANIM_POSE_TURN_DIST_FAR) {
            turn_rate = ANIM_POSE_TURN_RATE_FAST;
        }
        WorldEvt_Update_0031(actor, pose, turn_rate, sense_info.secondary.angle);
    }

    max_sight_dist = ANIM_POSE_SIGHT_RANGE_BASE;
    if ((pose->flags_3c & ANIM_POSE_FLAG_EXT_SIGHT) != 0U) {
        max_sight_dist = ANIM_POSE_SIGHT_RANGE_EXT;
    }

    switch (pose->mode_34) {
    case ANIM_POSE_STATE_42:
        if (pose->target_entity_84 != NULL && pose->target_entity_84 == nearest_entity) {
            pose->sub_state_37 = 1;
            pose->timer_44 = ANIM_POSE_STATE_TIMER_DEFAULT;
            if ((s8)pose->cmd.opcode != 0) {
                WorldEvt_Update_0016(actor, pose, ANIM_POSE_STATE_44);
            } else if (max_sight_dist < sense_info.primary.distance) {
                WorldEvt_Update_0016(actor, pose, ANIM_POSE_STATE_43);
            }
        }
        break;

    case ANIM_POSE_STATE_43:
        pose->timer_44 = ANIM_POSE_STATE_TIMER_DEFAULT;
        if (sense_info.primary.entity_slot != nearest_entity || sense_info.primary.distance < max_sight_dist) {
            WorldEvt_Update_0016(actor, pose, ANIM_POSE_STATE_42);
        }
        break;

    case ANIM_POSE_STATE_44:
        pose->timer_44 = ANIM_POSE_STATE_TIMER_DEFAULT;
        if (sense_info.secondary.distance <= max_sight_dist && pose->mode_34 != ANIM_POSE_STATE_UNUSED_6) {
            if (sense_info.secondary.mode == ANIM_POSE_SENSE_MODE_ACTIVE) {
                void *cmd_res_raw = SwarmCommand_Dispatch(&pose->cmd);
                const AnimPoseCmdResult *cmd_res = cmd_res_raw;

                if ((cmd_res->flags_14 & 1U) != 0U) {
                    WorldEvt_Update_0016(actor, pose, ANIM_POSE_STATE_46);
                } else {
                    CoreCmd_Update_0042(&pose->cmd);
                }
            } else {
                WorldEvt_Update_0016(actor, pose, ANIM_POSE_STATE_42);
            }
        }
        break;

    default:
        break;
    }

    if (pose->mode_34 >= ANIM_POSE_STATE_47 ||
        (pose->mode_34 < ANIM_POSE_STATE_42 &&
         pose->mode_34 != ANIM_POSE_STATE_35 &&
         pose->mode_34 != ANIM_POSE_STATE_3D)) {
        WorldEvt_Update_0016(actor, pose, ANIM_POSE_STATE_42);
    }

    if (actor->slot_10 != NULL) {
        void *render_entry_raw = RenderSet_Update_0012(gSceneRegistry, actor->slot_10);
        const AnimPoseRenderEntry *render_entry = render_entry_raw;

        if (render_entry != NULL && (render_entry->flags_54 & 0x40U) != 0U) {
            WorldEvt_Update_0016(actor, pose, ANIM_POSE_STATE_45);
            SwarmActor_DispatchEffectPrimary(swarm_actor, ANIM_POSE_FX_400, (u32)(uintptr_t)actor);
        }
    }
}

void AnimPose_Update_0076(void *actor_raw) {
    WorldGrid_Update_0013(gSceneRegistry, actor_raw, 1U);
}

void AnimPose_Update_0077(void *actor_raw, void *pose_raw) {
    AnimPoseState *pose = pose_raw;

    if (pose->dirty_flag_cf != 0) {
        CoreCmd_Update_0042(&pose->cmd);
        WorldEvt_Update_0016(actor_raw, pose, (u8)pose->prev_mode_36);
    }
}

void AnimPose_Update_0078(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    const SwarmActorInstance *swarm_actor = actor_raw;
    AnimPoseState *pose = pose_raw;

    pose->active_flag_04 = 0;
    pose->blend_flag_35 = -1;
    actor->status_flags |= ANIM_ACTOR_FLAG_BIT_17;
    pose->state_flags_00 |= ANIM_POSE_FLAG_BIT_5;
    WorldGrid_Update_0013(gSceneRegistry, actor, 1U);
    SwarmActor_DispatchEffectPrimary(swarm_actor, ANIM_POSE_FX_1, (u32)(uintptr_t)actor);
}

void AnimPose_Update_0079(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;

    if (WorldGrid_Update_0014(gSceneRegistry, actor) == 1) {
        actor->status_flags &= ~ANIM_ACTOR_FLAG_BIT_8;
    }
    WorldEvt_Update_0016(actor, pose_raw, ANIM_POSE_STATE_42);
}

void AnimPose_Calc_0080(void *actor_raw, void *pose_raw) {
    AnimPoseState *pose = pose_raw;

    (void)actor_raw;
    if (pose->active_flag_04 != 0 && pose->mode_34 != 0) {
        s8 sub_state = pose->sub_state_37;

        if (sub_state > 0 && sub_state < ANIM_POSE_SUBSTATE_LIMIT) {
            void *timing_raw = kCameraTable_0008;
            const AnimPoseFrameTiming *timing = timing_raw;
            f32 remaining = pose->timer_44 - timing->frame_step;

            pose->timer_44 = remaining;
            if (remaining <= 0.0f) {
                pose->timer_44 = 0.0f;
                pose->sub_state_37 = 0;
            }
        }
    }
}
