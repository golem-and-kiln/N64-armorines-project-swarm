/* Path-following actor pose state updates, audio handle lifecycle, hit handling, and position swaps. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/pose_path_audio_swaps.h"

#define ANIM_POSE_ACTOR_FLAG_2100      0x00002100U
#define ANIM_POSE_ACTOR_FLAG_10000     0x00010000U
#define ANIM_POSE_ACTOR_FLAG_10000000  0x10000000U
#define ANIM_POSE_ACTOR_FLAG_20000000  0x20000000U

#define ANIM_POSE_HIT_FLAG_400000      0x00400000U
#define ANIM_POSE_PATH_FLAG_BLEND      0x0002U

#define ANIM_POSE_MODE_PRIMARY         1U
#define ANIM_POSE_MODE_ALT             2U
#define ANIM_POSE_STATE_END            0x65
#define ANIM_POSE_EVT_START            0x66U
#define ANIM_POSE_EVT_PRIMARY          0x67U
#define ANIM_POSE_EVT_ALT              0x69U

#define ANIM_POSE_SOUND_DEFAULT        7
#define ANIM_POSE_SOUND_ALT            0x80B
#define ANIM_POSE_INIT_HEALTH          0x6400
#define ANIM_POSE_STUB_VALUE           0x5460
#define ANIM_POSE_HIT_EFFECT_ID        0x19

#define ANIM_POSE_TIME_SCALE           15.0f
#define ANIM_POSE_BONUS_SCALE          0.75f
#define ANIM_POSE_BONUS_MAX            20.0f
#define ANIM_POSE_MIN_SPEED_SCALE      0.5f
#define ANIM_POSE_RADIUS_SCALE         10.239999771118164f
#define ANIM_POSE_TURN_RATE            10.0f
#define ANIM_POSE_BANK_GAIN            5.0f
#define ANIM_POSE_BANK_DAMP            0.01
#define ANIM_POSE_BANK_LIMIT_SCALE     0.1

void AnimPose_Update_0049(void *actor_raw, void *unused_pose, void *target_desc) {
    AnimPoseActor *actor = actor_raw;

    (void)unused_pose;
    SwarmAi_Update_0079((s32)(uintptr_t)actor_raw, target_desc);
    actor->status_flags |= ANIM_POSE_ACTOR_FLAG_2100;
    WorldGrid_Update_0013(gSceneRegistry, actor_raw, 0U);
}

void AnimPose_Update_0050(void *target_desc) {
    SwarmAi_Update_0079(0, target_desc);
}

void AnimPose_Get_0051(void *actor_raw, void *unused_pose, void *trigger_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseTriggerInfo *trigger = trigger_raw;
    AnimPoseDesc *desc = actor->desc;
    u8 value = trigger->value_07;

    (void)unused_pose;
    desc->slot_0e = value;
    desc->slot_10 = value;
}

void AnimPose_Update_0052(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;
    void *sound_slot_raw = kAnimTable_0012;
    AnimPoseAudioEntry **sound_slot = sound_slot_raw;
    AnimPoseAudioEntry *sound_entry = *sound_slot;
    u8 mode = actor->desc->mode_18;
    s32 sound_id = (mode == ANIM_POSE_MODE_ALT) ? ANIM_POSE_SOUND_ALT : ANIM_POSE_SOUND_DEFAULT;

    actor->pos = actor->saved_pos;

    if (sound_entry == NULL) {
        *sound_slot = Hud_Update_0143(SwarmAudio_GetStateBuffer(), sound_id, &actor->pos, NULL, -1);
    } else if (sound_entry->sound_handle == -1) {
        s32 prev_handle = sound_entry->sound_handle;

        Hud_Update_0145(SwarmAudio_GetStateBuffer(), (s32)(uintptr_t)sound_entry);
        *sound_slot = Hud_Update_0143(SwarmAudio_GetStateBuffer(), sound_id, &actor->pos, NULL, prev_handle);
    }

    actor->status_flags |= ANIM_POSE_ACTOR_FLAG_20000000;

    if (pose->cmd_state.mode != 0) {
        void *cmd_raw = &pose->cmd_state;
        f32 dt_scaled = gActorFloat_0050 * ANIM_POSE_TIME_SCALE;
        AnimPosePathNode *prev_node = CoreCmd_Update_0044(&pose->cmd_state);
        f32 blend_step = prev_node->speed_20 * dt_scaled;
        AnimPosePathNode *node = SwarmCommand_Dispatch(cmd_raw);
        Vec3f delta;
        f32 base_speed;
        f32 arrival_radius;
        f32 dist;
        void *render_state_raw = gRenderState_0108;
        const SwarmEntitySlot *entity_slot = render_state_raw;
        const AnimPoseEntity *entity;
        f32 bonus_range;
        f32 target_speed;
        f32 max_speed;
        f32 min_speed;
        f32 cur_speed;
        f32 accel_dir;
        f32 next_speed;
        f32 move_step;
        f32 turn_angle;

        Math_Calc_0007(&delta, node, &actor->pos);
        base_speed = node->speed_24;
        arrival_radius = node->radius_1c;
        dist = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
        Math_Update_0011(&delta);

        entity = SwarmEntitySlot_GetFirstEntity(entity_slot);
        bonus_range = base_speed * ANIM_POSE_BONUS_SCALE;
        if (bonus_range > ANIM_POSE_BONUS_MAX) {
            bonus_range = ANIM_POSE_BONUS_MAX;
        }
        target_speed = base_speed + (entity->speed_factor_668 * bonus_range);
        max_speed = base_speed + ANIM_POSE_BONUS_MAX;
        if (target_speed > max_speed) {
            target_speed = max_speed;
        }
        min_speed = base_speed * ANIM_POSE_MIN_SPEED_SCALE;
        if (target_speed < min_speed) {
            target_speed = min_speed;
        }

        cur_speed = pose->cur_speed_128;
        accel_dir = ((target_speed - cur_speed) < 0.0f) ? -1.0f : 1.0f;
        next_speed = Math_Calc_0060(cur_speed, accel_dir, target_speed);
        move_step = next_speed * (gActorFloat_0050 * ANIM_POSE_TIME_SCALE);
        pose->cur_speed_128 = next_speed;
        if (move_step < 0.0f) {
            move_step = 0.0f;
        }

        if (dist <= (arrival_radius * ANIM_POSE_RADIUS_SCALE)) {
            pose->blend_t_148 = 0.0f;
            CoreCmd_Update_0042(&pose->cmd_state);
            pose->blend_dir_13c = pose->dir_130;
        }

        if ((node->flags_14 & ANIM_POSE_PATH_FLAG_BLEND) == 0U) {
            pose->blend_t_148 = blend_step;
        } else if (pose->blend_t_148 <= 0.0f) {
            pose->blend_t_148 = blend_step;
        } else {
            f32 next_blend = pose->blend_t_148 + blend_step;

            if (next_blend > 1.0f) {
                next_blend = 1.0f;
            }
            pose->blend_t_148 = next_blend;
        }

        delta.x = pose->blend_dir_13c.x + (pose->blend_t_148 * (delta.x - pose->blend_dir_13c.x));
        delta.y = pose->blend_dir_13c.y + (pose->blend_t_148 * (delta.y - pose->blend_dir_13c.y));
        delta.z = pose->blend_dir_13c.z + (pose->blend_t_148 * (delta.z - pose->blend_dir_13c.z));
        Math_Update_0011(&delta);

        if ((node->flags_14 & ANIM_POSE_PATH_FLAG_BLEND) == 0U || pose->blend_t_148 >= 1.0f) {
            pose->blend_dir_13c = delta;
        }
        pose->dir_130 = delta;

        pose->target_pos_54.x = actor->pos.x + (delta.x * move_step);
        pose->target_pos_54.y = actor->pos.y + (delta.y * move_step);
        pose->target_pos_54.z = actor->pos.z + (delta.z * move_step);

        turn_angle = WorldEvt_Update_0039(
            actor_raw,
            pose->target_pos_54.x,
            pose->target_pos_54.y,
            pose->target_pos_54.z
        );
        WorldEvt_Update_0031(actor_raw, pose_raw, ANIM_POSE_TURN_RATE, turn_angle);

        if (actor->desc->mode_18 == ANIM_POSE_MODE_PRIMARY) {
            f32 bank_vel = (f32)((f64)pose->bank_vel_120 +
                ((f64)((turn_angle * ANIM_POSE_BANK_GAIN) - pose->bank_angle_124 - pose->bank_vel_120) *
                 ANIM_POSE_BANK_DAMP));
            f64 abs_limit = (f64)bank_vel * ANIM_POSE_BANK_LIMIT_SCALE;
            f32 limit;

            if (abs_limit < 0.0) {
                abs_limit = -abs_limit;
            }
            limit = (f32)abs_limit;
            pose->bank_vel_120 = bank_vel;
            if (limit < bank_vel) {
                pose->bank_vel_120 = limit;
            } else if (bank_vel < -limit) {
                pose->bank_vel_120 = -limit;
            }
            pose->bank_angle_124 += pose->bank_vel_120;
        }
    }
}

void AnimPose_Update_0053(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    const AnimPoseState *pose = pose_raw;
    void *sound_slot_raw = kAnimTable_0012;
    AnimPoseAudioEntry *const *sound_slot = sound_slot_raw;

    actor->vel_x_18 = 0U;
    actor->vel_y_1c = 0U;
    actor->vel_z_20 = 0U;
    Hud_Update_0145(SwarmAudio_GetStateBuffer(), (s32)(uintptr_t)(*sound_slot));
    if (pose->mode_34 != ANIM_POSE_STATE_END) {
        WorldEvt_Update_0016(actor_raw, pose_raw, (u8)ANIM_POSE_STATE_END);
    }
}

void AnimPose_Get_0054(void *actor_raw) {
    AnimPoseActor *actor = actor_raw;
    Vec3f prev_pos = actor->pos;

    actor->pos = actor->saved_pos;
    actor->saved_pos = prev_pos;
}

void AnimPose_Get_0055(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;

    pose->anim_table = kAnimTable_0011;
    pose->callback_fn = AnimPose_Get_0057;
    pose->on_hit_fn = AnimPose_Update_0058;
    actor->status_flags &= ~ANIM_POSE_ACTOR_FLAG_10000000;

    pose->dir_130.x = 0.0f;
    pose->dir_130.y = 0.0f;
    pose->dir_130.z = 0.0f;
    pose->blend_dir_13c.x = 0.0f;
    pose->blend_dir_13c.y = 0.0f;
    pose->blend_dir_13c.z = 0.0f;
    pose->bank_vel_120 = 0.0f;
    pose->bank_angle_124 = 0.0f;
    pose->health_04 = ANIM_POSE_INIT_HEALTH;
    actor->saved_pos = actor->pos;
}

void AnimPose_Update_0056(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;

    WorldEvt_Update_0016(actor_raw, pose_raw, (u8)ANIM_POSE_STATE_END);
    actor->status_flags |= ANIM_POSE_ACTOR_FLAG_10000;
}

void AnimPose_Get_0057(void *actor_raw, void *pose_raw) {
    const AnimPoseState *pose = pose_raw;
    const AnimPoseAnimEntry *anim_entry = pose->anim_entry;

    if (anim_entry != NULL && anim_entry->on_event != NULL) {
        anim_entry->on_event(actor_raw, pose_raw);
    }
}

void AnimPose_Update_0058(void *actor_raw, void *pose_raw, void *hit_raw) {
    const AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;
    AnimPoseHitInfo *hit = hit_raw;

    if (pose->mode_34 != ANIM_POSE_STATE_END) {
        s32 damage = hit->amount_04;
        s32 remaining;

        if (actor->desc->mode_18 == ANIM_POSE_MODE_PRIMARY) {
            damage = (damage * 3) >> 1;
        }
        remaining = pose->health_04 - damage;
        if (remaining < 0) {
            remaining = 0;
        }
        pose->health_04 = remaining;

        if (remaining == 0) {
            void *player_head_raw = gAnimState_0048;
            AnimPosePlayerNode *const *player_head_slot = player_head_raw;
            AnimPosePlayerNode *player = *player_head_slot;

            hit->flags_0c |= ANIM_POSE_HIT_FLAG_400000;
            while (player != NULL) {
                ActorState_Update_0011(player, (s32)(uintptr_t)player, (s32)ANIM_POSE_HIT_FLAG_400000, ANIM_POSE_HIT_EFFECT_ID);
                player = player->next_d10;
            }
            ActorSlot_Update_0044(gRenderState_0108);
        }
    }
}

void AnimPose_Get_0059(void *actor_raw) {
    AnimPoseActor *actor = actor_raw;

    actor->saved_pos = actor->pos;
}

s32 AnimPose_Stub_0060(void) {
    return ANIM_POSE_STUB_VALUE;
}

void AnimPose_Stub_0061(void) {
}

void AnimPose_Update_0062(void *actor_raw, void *pose_raw) {
    const AnimPoseActor *actor = actor_raw;
    u8 mode = actor->desc->mode_18;

    if (mode == ANIM_POSE_MODE_PRIMARY) {
        WorldEvt_Update_0016(actor_raw, pose_raw, ANIM_POSE_EVT_PRIMARY);
    } else if (mode == ANIM_POSE_MODE_ALT) {
        WorldEvt_Update_0016(actor_raw, pose_raw, ANIM_POSE_EVT_ALT);
    }
}

void AnimPose_Stub_0063(void *unused_actor, void *pose_raw) {
    AnimPoseState *pose = pose_raw;

    (void)unused_actor;
    pose->bank_vel_120 = 0.0f;
    pose->bank_angle_124 = 0.0f;
}

void AnimPose_Update_0064(void *actor_raw, void *pose_raw) {
    WorldEvt_Update_0016(actor_raw, pose_raw, ANIM_POSE_EVT_START);
    RenderSet_Get_0044(gSceneRegistry, (s32)(uintptr_t)actor_raw);
}
