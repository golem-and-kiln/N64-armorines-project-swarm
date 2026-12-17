/* Weapon and actor action state callbacks for timed event gating, progress, and scene toggles. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/action_timed_event_gating.h"

#define PLAYER_WEP_PROGRESS_DONE       1.0f

#define PLAYER_WEP_ACTOR_FLAG_0100     0x00000100U
#define PLAYER_WEP_ACTOR_FLAG_2100     0x00002100U

#define PLAYER_WEP_STATE_FLAG_20000    0x00020000U
#define PLAYER_WEP_STATE_FLAG_08000000 0x08000000U
#define PLAYER_WEP_STATE_FLAG_10000000 0x10000000U

#define PLAYER_WEP_CFG_FLAG_10         0x00000010U
#define PLAYER_WEP_CFG_FLAG_20         0x00000020U
#define PLAYER_WEP_CFG_FLAG_40         0x00000040U
#define PLAYER_WEP_CFG_FLAG_80         0x00000080U
#define PLAYER_WEP_CFG_FLAG_100        0x00000100U
#define PLAYER_WEP_CFG_FLAG_200        0x00000200U
#define PLAYER_WEP_CFG_FLAG_400        0x00000400U
#define PLAYER_WEP_CFG_FLAG_800        0x00000800U
#define PLAYER_WEP_CFG_FLAG_4000       0x00004000U
#define PLAYER_WEP_CFG_FLAG_8000       0x00008000U
#define PLAYER_WEP_CFG_FLAG_10000      0x00010000U
#define PLAYER_WEP_CFG_FLAG_20000      0x00020000U

#define PLAYER_WEP_FX_FLAG_1000        0x00001000U
#define PLAYER_WEP_FX_FLAG_10000       0x00010000U
#define PLAYER_WEP_FX_FLAG_20000       0x00020000U

#define PLAYER_WEP_EVT_0               0U
#define PLAYER_WEP_EVT_1               1U
#define PLAYER_WEP_EVT_2               2U
#define PLAYER_WEP_EVT_3               3U
#define PLAYER_WEP_EVT_4               4U

#define PLAYER_WEP_MODE_ALT            1

static void PlayerWep_ClearStateFlagIfDisabled(
    const PlayerWepActor *actor,
    PlayerWepState *state,
    u32 config_mask,
    u32 state_mask
) {
    if ((actor->desc->config.flags_24 & config_mask) == 0U) {
        state->state_flags &= ~state_mask;
    }
}

static s32 PlayerWep_CheckTimedGateFlags(
    const PlayerWepActionConfig *config,
    const PlayerWepState *state,
    u32 gate_cfg_mask,
    u32 gate_state_mask,
    u32 require_active_mask,
    u32 forbid_active_mask
) {
    u32 config_flags = config->flags_24;
    s32 can_trigger = 1;

    if ((config_flags & gate_cfg_mask) != 0U) {
        can_trigger = (state->state_flags & gate_state_mask) != 0U;
    }
    if ((config_flags & require_active_mask) != 0U &&
        (state->state_flags & PLAYER_WEP_STATE_FLAG_20000) == 0U) {
        can_trigger = 0;
    }
    if ((config->flags_24 & forbid_active_mask) != 0U &&
        (state->state_flags & PLAYER_WEP_STATE_FLAG_20000) != 0U) {
        can_trigger = 0;
    }
    return can_trigger;
}

static s32 PlayerWep_ShouldAdvanceProgress(
    const PlayerWepActionConfig *config,
    const PlayerWepState *state,
    u32 forbid_active_mask,
    u32 require_active_mask
) {
    u32 config_flags = config->flags_24;
    s32 advance = 1;

    if ((config_flags & forbid_active_mask) != 0U) {
        advance = (state->state_flags & PLAYER_WEP_STATE_FLAG_20000) == 0U;
    }
    if ((config_flags & require_active_mask) != 0U &&
        (state->state_flags & PLAYER_WEP_STATE_FLAG_20000) == 0U) {
        advance = 0;
    }
    return advance;
}

void PlayerWep_Get_0145(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;

    PlayerWep_ClearStateFlagIfDisabled(
        actor,
        state,
        PLAYER_WEP_CFG_FLAG_40,
        PLAYER_WEP_STATE_FLAG_08000000
    );
}

void PlayerWep_Update_0146(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    const PlayerWepActionConfig *config = &actor->desc->config;
    PlayerWepState *state = state_raw;

    if (!PlayerWep_CheckTimedGateFlags(
            config,
            state,
            PLAYER_WEP_CFG_FLAG_10,
            PLAYER_WEP_STATE_FLAG_08000000,
            PLAYER_WEP_CFG_FLAG_100,
            PLAYER_WEP_CFG_FLAG_400
        )) {
        state->timer_40 = 0.0f;
        return;
    }

    if (config->threshold_4c <= state->timer_40) {
        u8 event_id = (state->mode_98 == PLAYER_WEP_MODE_ALT) ? PLAYER_WEP_EVT_4 : PLAYER_WEP_EVT_1;

        WorldEvt_Update_0016(actor_raw, state_raw, event_id);
    }
}

void PlayerWep_Update_0147(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    const SwarmActorInstance *swarm_actor = actor_raw;
    PlayerWepState *state = state_raw;

    SwarmActor_DispatchEffectPrimary(swarm_actor, PLAYER_WEP_FX_FLAG_10000, (u32)(uintptr_t)actor_raw);
    PlayerWep_ClearStateFlagIfDisabled(
        actor,
        state,
        PLAYER_WEP_CFG_FLAG_40,
        PLAYER_WEP_STATE_FLAG_08000000
    );
}

void PlayerWep_Update_0148(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    const PlayerWepActionConfig *config = &actor->desc->config;
    const SwarmActorInstance *swarm_actor = actor_raw;
    PlayerWepState *state = state_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;

    if (PlayerWep_ShouldAdvanceProgress(
            config,
            state,
            PLAYER_WEP_CFG_FLAG_10000,
            PLAYER_WEP_CFG_FLAG_4000
        )) {
        state->progress_64 += timing->frame_step / config->duration_38;
    }

    if (PLAYER_WEP_PROGRESS_DONE <= state->progress_64) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_2);
        SwarmActor_DispatchEffectPrimary(swarm_actor, PLAYER_WEP_FX_FLAG_1000, (u32)(uintptr_t)actor_raw);
    }
}

void PlayerWep_Get_0149(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;

    PlayerWep_ClearStateFlagIfDisabled(
        actor,
        state,
        PLAYER_WEP_CFG_FLAG_80,
        PLAYER_WEP_STATE_FLAG_10000000
    );
}

void PlayerWep_Update_0150(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    const PlayerWepActionConfig *config = &actor->desc->config;
    PlayerWepState *state = state_raw;

    if (!PlayerWep_CheckTimedGateFlags(
            config,
            state,
            PLAYER_WEP_CFG_FLAG_20,
            PLAYER_WEP_STATE_FLAG_10000000,
            PLAYER_WEP_CFG_FLAG_200,
            PLAYER_WEP_CFG_FLAG_800
        )) {
        state->timer_40 = 0.0f;
        return;
    }

    if (config->threshold_50 <= state->timer_40) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_3);
    }
}

void PlayerWep_Update_0151(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    const SwarmActorInstance *swarm_actor = actor_raw;
    PlayerWepState *state = state_raw;

    SwarmActor_DispatchEffectPrimary(swarm_actor, PLAYER_WEP_FX_FLAG_20000, (u32)(uintptr_t)actor_raw);
    PlayerWep_ClearStateFlagIfDisabled(
        actor,
        state,
        PLAYER_WEP_CFG_FLAG_80,
        PLAYER_WEP_STATE_FLAG_10000000
    );
}

void PlayerWep_Update_0152(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    const PlayerWepActionConfig *config = &actor->desc->config;
    PlayerWepState *state = state_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;

    if (PlayerWep_ShouldAdvanceProgress(
            config,
            state,
            PLAYER_WEP_CFG_FLAG_20000,
            PLAYER_WEP_CFG_FLAG_8000
        )) {
        state->progress_64 -= timing->frame_step / config->duration_38;
    }

    if (state->progress_64 <= 0.0f) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_0);
    }
}

void PlayerWep_Update_0153(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;

    actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_2100;
    state->state_flags |= PLAYER_WEP_STATE_FLAG_08000000;
    WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_1);
}

void PlayerWep_Update_0154(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;

    actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_2100;
    state->state_flags |= PLAYER_WEP_STATE_FLAG_10000000;
    WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_3);
}

void PlayerWep_Update_0155(void *actor_raw) {
    PlayerWepActor *actor = actor_raw;

    WorldGrid_Update_0013(gSceneRegistry, actor_raw, 1U);
    actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_0100;
}

void PlayerWep_Update_0156(void *render_slot_raw) {
    const PlayerWepRenderSlot *render_slot = render_slot_raw;

    RenderSet_Update_0020(gSceneRegistry, (s32)render_slot->group_index, (s32)render_slot->bit_index, 1);
}

void PlayerWep_Update_0157(void *actor_raw) {
    PlayerWepActor *actor = actor_raw;

    WorldGrid_Update_0013(gSceneRegistry, actor_raw, 0U);
    actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_0100;
}

void PlayerWep_Update_0158(void *render_slot_raw) {
    const PlayerWepRenderSlot *render_slot = render_slot_raw;

    RenderSet_Update_0020(gSceneRegistry, (s32)render_slot->group_index, (s32)render_slot->bit_index, 0);
}

void PlayerWep_Get_0159(void *actor_raw) {
    PlayerWepActor *actor = actor_raw;

    actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_2100;
}

void PlayerWep_Get_0160(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;

    state->state_flags |= PLAYER_WEP_STATE_FLAG_08000000;
    actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_2100;
}
