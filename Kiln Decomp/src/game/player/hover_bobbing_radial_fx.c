/* Player weapon and hover/bobbing state callbacks, radial effect spawning, and mode transitions. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/hover_bobbing_radial_fx.h"

#define PLAYER_WEP_DEFAULT_RADIUS 2048.0f
#define PLAYER_WEP_PI_NEG         (-3.1415929794311523f)
#define PLAYER_WEP_PI_POS         3.1415929794311523f
#define PLAYER_WEP_RAND_MIN       150.0f
#define PLAYER_WEP_RAND_MAX       300.0f
#define PLAYER_WEP_BOB_FREQ_SCALE 15.0f
#define PLAYER_WEP_DEG_TO_RAD     0.01745329424738884f
#define PLAYER_WEP_BOB_AMP        61.439998626708984f
#define PLAYER_WEP_BOB_BIAS       51.19999694824219f
#define PLAYER_WEP_VEL_Y_STEP     10.239999771118164f
#define PLAYER_WEP_VEL_Y_MAX      40.959999084472656f
#define PLAYER_WEP_VEL_Y_MIN      (-40.959999084472656f)

#define PLAYER_WEP_DONE_THRESHOLD 4
#define PLAYER_WEP_EVT_04         4U
#define PLAYER_WEP_EVT_0A         0xAU
#define PLAYER_WEP_EVT_18         0x18U
#define PLAYER_WEP_EVT_3D         0x3DU
#define PLAYER_WEP_STATE_3D       0x3D

static void PlayerWep_AdvanceOnDone(void *actor_raw, void *pose_raw, u8 event_id) {
    const PlayerWepState *pose = pose_raw;

    if (pose->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, pose_raw, event_id);
    }
}

static void PlayerWep_SetSubModeAndAdvanceOnDone(void *actor_raw, void *pose_raw, s8 sub_mode) {
    PlayerWepState *pose = pose_raw;

    pose->sub_mode_143 = sub_mode;
    if (pose->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_04);
    }
}

void PlayerWep_Stub_0049(void) {
}

void PlayerWep_Update_0050(void *actor_raw, void *pose_raw) {
    PlayerWep_AdvanceOnDone(actor_raw, pose_raw, PLAYER_WEP_EVT_0A);
}

void PlayerWep_Update_0051(void *actor_raw, void *pose_raw) {
    PlayerWep_AdvanceOnDone(actor_raw, pose_raw, PLAYER_WEP_EVT_18);
}

void PlayerWep_Update_0052(void *actor_raw, void *pose_raw) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;
    f32 max_radius;
    f32 radius;
    f32 angle;
    f32 fx_x;
    f32 fx_y;
    f32 fx_z;

    if (AnimPose_Get_0139(actor_raw) != NULL) {
        max_radius = AnimPose_Calc_0163(actor_raw);
    } else {
        max_radius = PLAYER_WEP_DEFAULT_RADIUS;
    }

    radius = Math_Update_0064(0.0f, max_radius);
    angle = Math_Update_0064(PLAYER_WEP_PI_NEG, PLAYER_WEP_PI_POS);
    fx_x = pose->fx_origin_b4.x + (radius * cosf(angle));
    fx_y = pose->fx_origin_b4.y;
    fx_z = pose->fx_origin_b4.z + (radius * sinf(angle));
    RenderFx_Update_0078(actor_raw, fx_x, fx_y, fx_z, pose->fx_owner_30->fx_config_0c);
    pose->saved_pos_54 = actor->pos;
}

void PlayerWep_Update_0053(void *actor_raw, void *pose_raw) {
    PlayerWep_AdvanceOnDone(actor_raw, pose_raw, PLAYER_WEP_EVT_0A);
}

void PlayerWep_Update_0054(void *actor_raw, void *pose_raw) {
    PlayerWepState *pose = pose_raw;

    (void)actor_raw;
    pose->rand_val_144 = Math_Update_0064(PLAYER_WEP_RAND_MIN, PLAYER_WEP_RAND_MAX);
    pose->rand_val_148 = Math_Update_0064(PLAYER_WEP_RAND_MIN, PLAYER_WEP_RAND_MAX);
}

void PlayerWep_Update_0055(void *actor_raw, void *pose_raw) {
    const PlayerWepState *pose = pose_raw;

    if (pose->anim_done_flag >= PLAYER_WEP_DONE_THRESHOLD) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_0A);
    }
}

void PlayerWep_Stub_0056(void) {
}

void PlayerWep_Update_0057(void *actor_raw, void *pose_raw) {
    PlayerWep_AdvanceOnDone(actor_raw, pose_raw, PLAYER_WEP_EVT_0A);
}

void PlayerWep_Update_0058(void *actor_raw, void *pose_raw) {
    PlayerWep_SetSubModeAndAdvanceOnDone(actor_raw, pose_raw, 1);
}

void PlayerWep_Update_0059(void *actor_raw, void *pose_raw) {
    PlayerWep_SetSubModeAndAdvanceOnDone(actor_raw, pose_raw, 2);
}

void PlayerWep_Update_0060(void *actor_raw, void *pose_raw) {
    PlayerWep_SetSubModeAndAdvanceOnDone(actor_raw, pose_raw, 0);
}

void PlayerWep_Update_0061(void *actor_raw, void *pose_raw) {
    PlayerWep_SetSubModeAndAdvanceOnDone(actor_raw, pose_raw, 2);
}

void PlayerWep_Update_0062(void *actor_raw, void *pose_raw) {
    PlayerWep_SetSubModeAndAdvanceOnDone(actor_raw, pose_raw, 0);
}

void PlayerWep_Update_0063(void *actor_raw, void *pose_raw) {
    PlayerWep_SetSubModeAndAdvanceOnDone(actor_raw, pose_raw, 1);
}

void PlayerWep_Update_0064(void *actor_raw, void *pose_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *pose = pose_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;
    PlayerWepSensePair sense_info;
    f32 phase_deg;
    f32 target_vel_y;
    f32 next_vel_y;

    if (pose->state_34 == PLAYER_WEP_STATE_3D) {
        PlayerWep_Update_0016(actor_raw, pose_raw);
    }

    WorldEvt_Update_0036(actor_raw, pose_raw, &sense_info, 1, 0);

    phase_deg = pose->phase_timer_64 + (timing->frame_step * PLAYER_WEP_BOB_FREQ_SCALE);
    pose->phase_timer_64 = phase_deg;

    target_vel_y = sense_info.secondary.target_vel.y +
                   ((sinf(phase_deg * PLAYER_WEP_DEG_TO_RAD) * PLAYER_WEP_BOB_AMP) + PLAYER_WEP_BOB_BIAS);
    sense_info.secondary.target_vel.y = target_vel_y;

    next_vel_y = Math_Calc_0062(actor->vel.y, target_vel_y, PLAYER_WEP_VEL_Y_STEP);
    if (next_vel_y > PLAYER_WEP_VEL_Y_MAX) {
        actor->vel.y = PLAYER_WEP_VEL_Y_MAX;
    } else if (next_vel_y < PLAYER_WEP_VEL_Y_MIN) {
        actor->vel.y = PLAYER_WEP_VEL_Y_MIN;
    } else {
        actor->vel.y = next_vel_y;
    }

    if (sense_info.secondary.target_pos.y <= (actor->pos.y + actor->vel.y)) {
        actor->vel.y = sense_info.secondary.target_vel.y;
        if (pose->state_34 != PLAYER_WEP_STATE_3D) {
            WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_WEP_EVT_3D);
        }
    }
}
