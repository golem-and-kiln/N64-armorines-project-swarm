/* Animation pose descriptor flag queries, state gating, and parameter accessors. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/pose_flag_gating.h"

#define ANIM_POSE_ACTIVE_TYPE 1U
#define ANIM_POSE_KIND_PRIMARY 1

#define ANIM_POSE_FALLBACK_256 256.0f
#define ANIM_POSE_FALLBACK_81_92 81.91999816894531f
#define ANIM_POSE_FALLBACK_61_44 61.439998626708984f

static s32 AnimPose_CheckTimerOrFlag(void *actor_raw, u32 flag_mask) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = actor->desc;

    if (desc->kind != ANIM_POSE_KIND_PRIMARY) {
        return 0;
    }
    if (actor->override_timer_154 <= 0 || (desc->state_flags & flag_mask) != 0U) {
        return 1;
    }
    return 0;
}

static s32 AnimPose_CheckDescStateFlag(void *actor_raw, u32 flag_mask) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = actor->desc;

    if (desc->kind != ANIM_POSE_KIND_PRIMARY) {
        return 0;
    }
    return (s32)(desc->state_flags & flag_mask);
}

s32 AnimPose_Get_0145(void *actor_raw) {
    return AnimPose_CheckTimerOrFlag(actor_raw, 0x0800U);
}

s32 AnimPose_Get_0146(void *actor_raw) {
    return AnimPose_CheckDescStateFlag(actor_raw, 0x1000U);
}

s32 AnimPose_Get_0147(void *actor_raw) {
    return AnimPose_CheckTimerOrFlag(actor_raw, 0x0010U);
}

s32 AnimPose_Get_0148(void *actor_raw) {
    return AnimPose_CheckDescStateFlag(actor_raw, 0x0020U);
}

s32 AnimPose_Get_0149(void *actor_raw) {
    return AnimPose_CheckDescStateFlag(actor_raw, 0x0200U);
}

s32 AnimPose_Get_0150(void *actor_raw) {
    return AnimPose_CheckDescStateFlag(actor_raw, 0x0400U);
}

s32 AnimPose_Get_0151(void *actor_raw) {
    return AnimPose_CheckDescStateFlag(actor_raw, 0x2000U);
}

s32 AnimPose_Get_0152(void *actor_raw) {
    return AnimPose_CheckDescStateFlag(actor_raw, 0x4000U);
}

s32 AnimPose_Get_0153(void) {
    return 0;
}

s32 AnimPose_Get_0154(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;

    if (actor->active_type == ANIM_POSE_ACTIVE_TYPE && (actor->status_flags & 0x00300000U) != 0U) {
        return 1;
    }

    switch (actor->desc->kind) {
        case 1:
        case 2:
        case 5:
        case 8:
        case 9:
        case 14:
            return 1;
        default:
            return 0;
    }
}

s32 AnimPose_Get_0155(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseSubState *sub_state;

    if (actor->active_type != ANIM_POSE_ACTIVE_TYPE) {
        return 0;
    }
    if ((actor->status_flags & 0x2000U) == 0U) {
        return 0;
    }

    sub_state = actor->sub_state;
    if (sub_state == NULL || (sub_state->flags_1c & 0x00010000U) == 0U) {
        return 1;
    }
    return 0;
}

s32 AnimPose_Update_0156(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    s32 kind = actor->desc->kind;

    if (kind == 1 || kind == 5) {
        return 1;
    }
    if (kind == 11 && actor->active_type == ANIM_POSE_ACTIVE_TYPE &&
        (actor->status_flags & 0x00300000U) != 0U) {
        if (actor->detail->mount_target_7c4 != 0) {
            return 1;
        }
        if (CoreCmd_Calc_0019() != 0) {
            return 1;
        }
    }
    return 0;
}

s32 AnimPose_Get_0157(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;

    return (s32)((actor->desc->header_flags >> 2) & 1U);
}

s32 AnimPose_Get_0158(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;

    switch (actor->desc->kind) {
        case 1:
        case 4:
        case 9:
        case 11:
            return 0;
        default:
            return 1;
    }
}

f32 AnimPose_Calc_0159(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = actor->desc;

    switch (desc->kind) {
        case 1:
            return desc->param_2c;
        case 2:
            if (desc->payload.step.has_override == 0U) {
                return ANIM_POSE_FALLBACK_256;
            }
            return desc->payload.step.override_val;
        case 5:
            return desc->payload.float_val;
        case 8:
            if ((desc->variant_flags & 1U) != 0U) {
                return ANIM_POSE_FALLBACK_81_92;
            }
            return desc->payload.float_val;
        case 11:
            return desc->param_28;
        default:
            return ANIM_POSE_FALLBACK_61_44;
    }
}

f32 AnimPose_Calc_0160(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = actor->desc;
    s32 kind = desc->kind;

    if (kind == 1 || kind == 4 || kind == 11) {
        return desc->scale_34;
    }
    return 0.0f;
}
