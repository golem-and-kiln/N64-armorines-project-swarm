/* Player weapon state table initialization, scene/render toggles, and effect dispatch callbacks. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/weapon_state_table_init.h"

#define PLAYER_WEP_SCENE_MODE_ALT     4U
#define PLAYER_WEP_FX_FLAG_PRIMARY    0x4000U
#define PLAYER_WEP_FX_FLAG_ALT        0x8000U
#define PLAYER_WEP_ACTOR_FLAG_FX_DONE 0x08000000U
#define PLAYER_WEP_FX_TYPE_PRIMARY    6
#define PLAYER_WEP_FX_TYPE_ALT        7

static void PlayerWep_EmitFxAtActorPos(const PlayerWepActor *actor, void *actor_raw, s32 fx_type) {
    s32 actor_addr = (s32)(uintptr_t)actor_raw;

    RenderFx_Get_0034(
        actor_addr,
        actor_addr,
        fx_type,
        actor->pos_x_bits,
        actor->pos_y_bits,
        actor->pos_z_bits,
        0,
        0
    );
}

static void PlayerWep_ApplySceneFxState(
    void *actor_raw,
    u32 grid_flag,
    u32 dispatch_flag,
    s32 fx_type
) {
    PlayerWepActor *actor = actor_raw;
    void *scene_raw = gSceneRegistry;
    const PlayerWepSceneHeader *scene = scene_raw;

    WorldGrid_Update_0013(gSceneRegistry, actor_raw, grid_flag);
    SwarmActor_DispatchEffectPrimary(actor_raw, dispatch_flag, (u32)(uintptr_t)actor_raw);
    RenderFx_Update_0022(&gRenderState_0107, (s32)(uintptr_t)actor_raw);

    if (scene->mode != PLAYER_WEP_SCENE_MODE_ALT) {
        PlayerWep_EmitFxAtActorPos(actor, actor_raw, fx_type);
        actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_FX_DONE;
    }
}

void PlayerWep_Get_0177(void *actor_raw, void *pose_state_raw) {
    PlayerWepState *pose_state = pose_state_raw;

    (void)actor_raw;
    pose_state->anim_table = kPlayerTable_0100;
    pose_state->on_enter = PlayerWep_Get_0179;
}

void PlayerWep_Update_0178(s32 actor_addr, s32 pose_addr) {
    PlayerWepActor *actor = (PlayerWepActor *)(uintptr_t)(u32)actor_addr;
    PlayerWepState *pose_state = (PlayerWepState *)(uintptr_t)(u32)pose_addr;
    u8 event_flag = (WorldGrid_Update_0014(gSceneRegistry, actor) == 1) ? 0U : 1U;

    WorldEvt_Update_0016(actor, pose_state, event_flag);
}

void PlayerWep_Get_0179(void *actor_raw, void *pose_state_raw) {
    const PlayerWepState *pose_state = pose_state_raw;
    const PlayerWepDescEntry *desc = pose_state->cur_desc;

    if (desc != NULL && desc->on_enter != NULL) {
        desc->on_enter(actor_raw, pose_state_raw);
    }
}

void PlayerWep_Update_0180(void *actor_raw, void *pose_state_raw) {
    PlayerWepState *pose_state = pose_state_raw;

    pose_state->progress_64 = 0.0f;
    PlayerWep_ApplySceneFxState(
        actor_raw,
        1U,
        PLAYER_WEP_FX_FLAG_PRIMARY,
        PLAYER_WEP_FX_TYPE_PRIMARY
    );
}

void PlayerWep_Update_0181(void *actor_raw) {
    PlayerWep_ApplySceneFxState(
        actor_raw,
        0U,
        PLAYER_WEP_FX_FLAG_ALT,
        PLAYER_WEP_FX_TYPE_ALT
    );
}

void PlayerWep_Update_0182(void *actor_raw, void *pose_state_raw) {
    WorldEvt_Update_0016(actor_raw, pose_state_raw, 0U);
}

void PlayerWep_Update_0183(void *render_slot_raw) {
    const PlayerWepRenderSlot *render_slot = render_slot_raw;

    RenderSet_Update_0020(
        gSceneRegistry,
        (s32)render_slot->group_index,
        (s32)render_slot->bit_index,
        1
    );
}

void PlayerWep_Update_0184(void *actor_raw, void *pose_state_raw) {
    WorldEvt_Update_0016(actor_raw, pose_state_raw, 1U);
}

void PlayerWep_Update_0185(void *render_slot_raw) {
    const PlayerWepRenderSlot *render_slot = render_slot_raw;

    RenderSet_Update_0020(
        gSceneRegistry,
        (s32)render_slot->group_index,
        (s32)render_slot->bit_index,
        0
    );
}

s32 PlayerWep_Update_0186(s32 actor_addr) {
    PlayerWepActor *actor = (PlayerWepActor *)(uintptr_t)(u32)actor_addr;

    return (WorldGrid_Update_0014(gSceneRegistry, actor) == 1) ? 1 : 0;
}

void PlayerWep_Update_0187(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;

    PlayerWep_EmitFxAtActorPos(actor, actor_raw, PLAYER_WEP_FX_TYPE_PRIMARY);
    WorldGrid_Update_0013(gSceneRegistry, actor_raw, 1U);
}

/* Note: in the original binary, two unreferenced static helpers follow this function's return. */
void PlayerWep_Update_0188(void *actor_raw) {
    const PlayerWepActor *actor = actor_raw;

    PlayerWep_EmitFxAtActorPos(actor, actor_raw, PLAYER_WEP_FX_TYPE_ALT);
    WorldGrid_Update_0013(gSceneRegistry, actor_raw, 0U);
}
