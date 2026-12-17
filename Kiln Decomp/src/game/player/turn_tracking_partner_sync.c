/* Movement and turn-tracking state update callbacks for actor steering and partner completion. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/turn_tracking_partner_sync.h"

#define PLAYER_MOVE_TURN_JITTER_RAD        0.12217305600643158f
#define PLAYER_MOVE_CHANCE_TIMER_MIN       15.0f
#define PLAYER_MOVE_CHANCE_NORM            0.00392156862745098
#define PLAYER_MOVE_CHANCE_SCALE           400.0f
#define PLAYER_MOVE_CHANCE_BASE            100.0f
#define PLAYER_MOVE_CHANCE_MOD             10000
#define PLAYER_MOVE_TURN_RATE_SCALE        1.5
#define PLAYER_MOVE_PARTNER_PROGRESS_RATIO 0.7
#define PLAYER_MOVE_ALIGN_THRESHOLD_RAD    0.2617994248867035f

#define PLAYER_MOVE_TAG_RANGE_START        0x1130U
#define PLAYER_MOVE_TAG_RANGE_LEN          0x9BU

#define PLAYER_MOVE_POSE_FLAG_ACTIVE_TAG   0x04000000U
#define PLAYER_MOVE_ACTOR_FLAG_DONE        0x00020000U
#define PLAYER_MOVE_ACTOR_FLAG_PARTNER     0x00000020U

#define PLAYER_MOVE_RENDER_ANIM_QUERY      0x2710
#define PLAYER_MOVE_EVT_PARTNER_DONE       2
#define PLAYER_MOVE_EVT_TURN_LEFT          8
#define PLAYER_MOVE_EVT_TURN_RIGHT         9
#define PLAYER_MOVE_EVT_STATE_0A           0xA
#define PLAYER_MOVE_EVT_STATE_14           0x14

#define PLAYER_MOVE_MODE_MASK_0            0x001FU
#define PLAYER_MOVE_MODE_MASK_1            0x03E0U
#define PLAYER_MOVE_MODE_MASK_2            0x7C00U

static f32 PlayerMove_ComputeTurnRate(void *actor_raw, const PlayerMoveActor *actor) {
    f32 turn_rate = actor->desc->turn_rate_6c;

    if (AnimPose_Get_0130(actor_raw) != NULL) {
        turn_rate += Math_Update_0064(0.0f, PLAYER_MOVE_TURN_JITTER_RAD);
    }
    return turn_rate;
}

static s32 PlayerMove_HasModeMask(const PlayerMoveDesc *desc, s8 sub_mode) {
    switch (sub_mode) {
    case 0:
        return (desc->mode_mask_8c & PLAYER_MOVE_MODE_MASK_0) != 0U;
    case 1:
        return (desc->mode_mask_8c & PLAYER_MOVE_MODE_MASK_1) != 0U;
    case 2:
        return (desc->mode_mask_8c & PLAYER_MOVE_MODE_MASK_2) != 0U;
    default:
        return 0;
    }
}

void PlayerMove_Update_0209(void *actor_raw, void *pose_raw) {
    PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *pose = pose_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerMoveFrameTiming *timing = timing_raw;
    PlayerMoveSensePair sense_info;
    f32 turn_rate;

    WorldEvt_Update_0036(actor_raw, pose_raw, &sense_info, 0, 1);
    turn_rate = PlayerMove_ComputeTurnRate(actor_raw, actor);
    WorldEvt_Update_0031(actor_raw, pose_raw, 2.0f * turn_rate, sense_info.primary.angle);

    if (pose->anim_tag_cc >= PLAYER_MOVE_TAG_RANGE_START &&
        pose->anim_tag_cc < (PLAYER_MOVE_TAG_RANGE_START + PLAYER_MOVE_TAG_RANGE_LEN)) {
        pose->state_flags |= PLAYER_MOVE_POSE_FLAG_ACTIVE_TAG;
    }

    pose->timer_64 -= timing->frame_step;
    if (pose->anim_done_flag != 0) {
        if ((pose->state_flags & PLAYER_MOVE_POSE_FLAG_ACTIVE_TAG) == 0U) {
            WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_MOVE_EVT_STATE_0A);
            actor->status_flags |= PLAYER_MOVE_ACTOR_FLAG_DONE;
        } else if (pose->timer_64 <= 0.0f) {
            WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_MOVE_EVT_STATE_14);
            actor->status_flags |= PLAYER_MOVE_ACTOR_FLAG_DONE;
        } else {
            pose->state_flags &= ~PLAYER_MOVE_POSE_FLAG_ACTIVE_TAG;
            pose->blend_flag_35 = -1;
        }
    }

    if (PLAYER_MOVE_CHANCE_TIMER_MIN < pose->timer_64 &&
        PlayerMove_HasModeMask(actor->desc, pose->sub_mode_143)) {
        s32 trigger_chance = (s32)(((f32)((f64)pose->chance_weight_d0 * PLAYER_MOVE_CHANCE_NORM) *
                                    PLAYER_MOVE_CHANCE_SCALE) +
                                   PLAYER_MOVE_CHANCE_BASE);

        if ((Math_Update_0056() % PLAYER_MOVE_CHANCE_MOD) < trigger_chance) {
            s32 turn_dir = WorldEvt_Update_0024(
                actor_raw,
                pose_raw,
                pose->target_entity_84,
                PLAYER_MOVE_ALIGN_THRESHOLD_RAD
            );

            if (turn_dir == -1) {
                WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_MOVE_EVT_TURN_LEFT);
            } else if (turn_dir == 1) {
                WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_MOVE_EVT_TURN_RIGHT);
            }
        }
    }
}

void PlayerMove_Update_0210(void *actor_raw, void *pose_raw) {
    PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *pose = pose_raw;
    PlayerMoveActor *partner_actor = pose->partner_actor_124;

    if (actor->anim_id_e8 == RenderMesh_Update_0021(actor_raw, PLAYER_MOVE_RENDER_ANIM_QUERY, -1)) {
        PlayerMoveSensePair sense_info;
        f32 turn_rate;

        WorldEvt_Update_0036(actor_raw, pose_raw, &sense_info, 0, 1);
        turn_rate = PlayerMove_ComputeTurnRate(actor_raw, actor);
        WorldEvt_Update_0031(
            actor_raw,
            pose_raw,
            (f32)((f64)turn_rate * PLAYER_MOVE_TURN_RATE_SCALE),
            sense_info.primary.angle
        );

        if (AnimPose_Get_0133(actor_raw) == NULL &&
            partner_actor != NULL &&
            ((f64)actor->anim_len_ec * PLAYER_MOVE_PARTNER_PROGRESS_RATIO) <= (f64)actor->anim_time_e4) {
            WorldEvt_Update_0016(partner_actor, partner_actor->inline_pose, PLAYER_MOVE_EVT_PARTNER_DONE);
            pose->partner_actor_124 = NULL;
            actor->flags_2a4 &= ~PLAYER_MOVE_ACTOR_FLAG_PARTNER;
        }
    }

    if (pose->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_MOVE_EVT_STATE_0A);
    }
}
