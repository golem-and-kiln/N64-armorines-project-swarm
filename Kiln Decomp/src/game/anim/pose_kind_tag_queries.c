/* Actor pose descriptor flag queries for kind tags 1, 4, and 0xB. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/pose_kind_tag_queries.h"

static void *AnimPose_FlagToVoidPtr(u32 flag_value) {
    return (AnimPoseFlagResult *)(uintptr_t)flag_value;
}

static const AnimPoseDesc *AnimPose_GetDesc(const void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;

    return (const AnimPoseDesc *)(uintptr_t)actor->desc_addr;
}

static void *AnimPose_QueryPrimaryFlags(const void *actor_raw, u32 mask, s32 allow_alt_kind) {
    const AnimPoseDesc *desc = AnimPose_GetDesc(actor_raw);

    if (desc->kind_id == 1 || (allow_alt_kind != 0 && desc->kind_id == 4)) {
        return AnimPose_FlagToVoidPtr(desc->flags_14 & mask);
    }
    return NULL;
}

static void *AnimPose_QuerySecondaryFlags(const void *actor_raw, u32 mask) {
    const AnimPoseDesc *desc = AnimPose_GetDesc(actor_raw);

    if (desc->kind_id == 1) {
        return AnimPose_FlagToVoidPtr(desc->flags_54 & mask);
    }
    return NULL;
}

static s32 AnimPose_CheckCounterOrSecondaryFlag(const void *actor_raw, u32 mask) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = AnimPose_GetDesc(actor_raw);

    if (desc->kind_id == 1) {
        if (actor->counter_154 <= 0 || (desc->flags_54 & mask) != 0U) {
            return 1;
        }
    }
    return 0;
}

void *AnimPose_Get_0129(void *actor_raw) {
    return AnimPose_QueryPrimaryFlags(actor_raw, 0x8000U, 1);
}

void *AnimPose_Get_0130(void *actor_raw) {
    return AnimPose_QueryPrimaryFlags(actor_raw, 0x200000U, 0);
}

void *AnimPose_Get_0131(void *actor_raw) {
    return AnimPose_QueryPrimaryFlags(actor_raw, 0x10000U, 0);
}

void *AnimPose_Get_0132(void *actor_raw) {
    const AnimPoseDesc *desc = AnimPose_GetDesc(actor_raw);

    if (desc->kind_id == 1 || desc->kind_id == 4) {
        return AnimPose_FlagToVoidPtr(((desc->flags_14 >> 13) ^ 1U) & 1U);
    }
    return AnimPose_FlagToVoidPtr(1U);
}

void *AnimPose_Get_0133(void *actor_raw) {
    return AnimPose_QueryPrimaryFlags(actor_raw, 0x400U, 0);
}

void *AnimPose_Get_0134(void *actor_raw) {
    return AnimPose_QueryPrimaryFlags(actor_raw, 0x800U, 1);
}

void *AnimPose_Get_0135(void *actor_raw) {
    return AnimPose_QueryPrimaryFlags(actor_raw, 0x40U, 1);
}

void *AnimPose_Get_0136(void *actor_raw) {
    return AnimPose_QueryPrimaryFlags(actor_raw, 0x100000U, 1);
}

void *AnimPose_Get_0137(void *actor_raw) {
    return AnimPose_QueryPrimaryFlags(actor_raw, 0x1U, 0);
}

void *AnimPose_Get_0138(void *actor_raw) {
    return AnimPose_QueryPrimaryFlags(actor_raw, 0x2U, 0);
}

void *AnimPose_Get_0139(void *actor_raw) {
    return AnimPose_QueryPrimaryFlags(actor_raw, 0x10U, 1);
}

void *AnimPose_Get_0140(void *actor_raw) {
    const AnimPoseDesc *desc = AnimPose_GetDesc(actor_raw);

    if (desc->kind_id == 0xB) {
        if (gActorFreezeFlag == 1U) {
            return AnimPose_FlagToVoidPtr(desc->flags_14 & 0x1U);
        }
        return AnimPose_FlagToVoidPtr(1U);
    }
    return NULL;
}

void *AnimPose_Get_0141(void *actor_raw) {
    return AnimPose_QuerySecondaryFlags(actor_raw, 0x1U);
}

s32 AnimPose_Get_0142(void *actor_raw) {
    const AnimPoseDesc *desc = AnimPose_GetDesc(actor_raw);

    if (desc->kind_id == 0xB) {
        return 1;
    }
    return AnimPose_CheckCounterOrSecondaryFlag(actor_raw, 0x2U);
}

s32 AnimPose_Get_0143(void *actor_raw) {
    return AnimPose_CheckCounterOrSecondaryFlag(actor_raw, 0x4U);
}

void *AnimPose_Get_0144(void *actor_raw) {
    return AnimPose_QuerySecondaryFlags(actor_raw, 0x8U);
}
