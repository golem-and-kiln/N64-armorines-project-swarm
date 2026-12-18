/* Actor slot surface tracking, velocity damping, and state transition updates. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/slot_surface_damping.h"

static s32 ActorSlot_FloatBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

void ActorSlot_Update_0135(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    ActorSlotPose *pose = pose_raw;

    if ((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_SURFACE_LOCK) == 0U) {
        f32 surface_height;
        f32 target_height;

        pose->vel_y_1c = 0.0f;
        surface_height = AnimPose_Update_0172(pose_raw);
        target_height = (f32)((f64)surface_height - ((f64)actor->eye_offset_y_6ec * ACTOR_SLOT_HEIGHT_SCALE_06));
        Math_Calc_0063(&actor->saved_pos_y_6ac, target_height, ACTOR_SLOT_HEIGHT_SMOOTH_RATE);
    }
}

void ActorSlot_Update_0136(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    ActorSlotPose *pose = pose_raw;
    f32 adjusted_height;
    f32 scaled_vel;

    adjusted_height = AnimPose_Update_0172(pose_raw) - actor->eye_offset_y_6ec;
    if (adjusted_height < actor->saved_pos_y_6ac) {
        actor->saved_pos_y_6ac = adjusted_height;
    }

    actor->move_speed_x_680 = (f32)((f64)actor->move_speed_x_680 * ACTOR_SLOT_DAMP_HALF);
    actor->move_speed_z_684 = (f32)((f64)actor->move_speed_z_684 * ACTOR_SLOT_DAMP_HALF);

    scaled_vel = (f32)((f64)pose->vel_y_1c * ACTOR_SLOT_VEL_DAMP_075);
    if (scaled_vel < ACTOR_SLOT_VEL_Y_MIN) {
        pose->vel_y_1c = ACTOR_SLOT_VEL_Y_MIN;
    } else {
        pose->vel_y_1c = scaled_vel;
    }

    actor->exit_alert_use_pos_7e8 = 0;
    Camera_Calc_0016(actor->camera);

    actor->subsystem_status.header_word = 0U;
    actor->subsystem_status.primary_active = 0U;
    actor->subsystem_status.active_value = ACTOR_SLOT_SUBSYS_NONE;
    actor->subsystem_status.secondary_active = 0U;

    Hud_Update_0112(
        ACTOR_SLOT_HUD_EVENT_0165,
        ActorSlot_FloatBits(pose->pos.x),
        ActorSlot_FloatBits(pose->pos.y),
        ActorSlot_FloatBits(pose->pos.z),
        0,
        -1
    );
}

void ActorSlot_Calc_0137(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    ActorSlotPose *pose = pose_raw;

    actor->move_speed_x_680 = (f32)((f64)actor->move_speed_x_680 * ACTOR_SLOT_DAMP_HALF);
    actor->move_speed_z_684 = (f32)((f64)actor->move_speed_z_684 * ACTOR_SLOT_DAMP_HALF);
    pose->vel_y_1c = (f32)((f64)pose->vel_y_1c * ACTOR_SLOT_DAMP_HALF);
}

void ActorSlot_Update_0138(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    const ActorSlotPose *pose = pose_raw;

    /* Select state 0xC when swim_speed_688 is zero, otherwise state 0xD. */
    if (actor->swim_speed_688 == 0.0f) {
        actor->state_id = 0xC;
    } else {
        actor->state_id = 0xD;
    }

    ActorState_Update_0035(actor_raw, pose_raw, kActorTable_0033);
    ActorSlot_Update_0001(actor_raw, pose_raw, kActorTable_0034);

    if ((actor->action_code_7fc != 0x1144) || (actor->action_lock_ee != 0)) {
        f64 speed_val = (f64)actor->move_speed_x_680;

        /* Select code 0x8A2 (>= 1.024), 0x8A7 (<= -1.024), or 0x14 (neutral). */
        if (ACTOR_SLOT_SPEED_POS_THRESH <= speed_val) {
            actor->action_code_7fc = 0x8A2;
        } else if (speed_val <= ACTOR_SLOT_SPEED_NEG_THRESH) {
            actor->action_code_7fc = 0x8A7;
        } else {
            actor->action_code_7fc = 0x14;
        }
    }

    if (((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_HOLD_STATE) == 0U) &&
        (ACTOR_SLOT_STATE_TIMEOUT_2S < actor->state_timer)) {
        SwarmActor_SetState(actor_raw, (s32)(uintptr_t)pose_raw, 3);
    }
}
