/* Turret weapon transform/damage callbacks and world spawner/pickup dispatch routines. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/turret_damage_spawner_pickup.h"

#define PLAYER_WEP_INVALID_ID           (-1)
#define PLAYER_WEP_SCENE_MODE_4         4
#define PLAYER_WEP_EVT_GUARD_4          4

#define PLAYER_WEP_ACTOR_TYPE_0644      0x0644U
#define PLAYER_WEP_ACTOR_FLAG_0100      0x00000100U
#define PLAYER_WEP_ACTOR_FLAG_0200      0x00000200U
#define PLAYER_WEP_ACTOR_FLAG_2000      0x00002000U
#define PLAYER_WEP_ACTOR_FLAG_2100      0x00002100U
#define PLAYER_WEP_ACTOR_FLAG_10000     0x00010000U
#define PLAYER_WEP_ACTOR_FLAG_08000000  0x08000000U

#define PLAYER_WEP_SPAWN_FLAG_UNLIMITED 0x00000001U
#define PLAYER_WEP_SPAWN_FLAG_GATED_200 0x00000002U
#define PLAYER_WEP_SPAWN_FLAG_CLEAR_2K  0x00000008U
#define PLAYER_WEP_SPAWN_FLAG_MODE_GATE 0x00000010U
#define PLAYER_WEP_SPAWN_FLAG_DROP_A    0x00000020U
#define PLAYER_WEP_SPAWN_FLAG_DROP_B    0x00000040U
#define PLAYER_WEP_SPAWN_FLAG_DROP_C    0x00000080U

#define PLAYER_WEP_SPAWN_MODE_ASSET     0
#define PLAYER_WEP_SPAWN_MODE_FX_GROUP  1
#define PLAYER_WEP_SPAWN_MODE_DROP      2

#define PLAYER_WEP_RSET_TYPE_PICKUP     8
#define PLAYER_WEP_RSET_TYPE_SKIP_A     11
#define PLAYER_WEP_RSET_TYPE_SKIP_B     12
#define PLAYER_WEP_RSET_TYPE_MIN        1
#define PLAYER_WEP_RSET_TYPE_MAX        13

#define PLAYER_WEP_EXCLUDED_PICKUP_LO   0x06BA
#define PLAYER_WEP_EXCLUDED_PICKUP_HI   0x06BC
#define PLAYER_WEP_DROP_EQUAL_WEIGHT    100

#define PLAYER_WEP_EVT_01               0x01U
#define PLAYER_WEP_EVT_41               0x41U
#define PLAYER_WEP_EVT_65               0x65U
#define PLAYER_WEP_EVT_66               0x66U

#define PLAYER_WEP_MODE_MASK_FFFF00     0x00FFFF00U
#define PLAYER_WEP_MODE_MATCH_10100     0x00010100U

#define PLAYER_WEP_HALF_SCALE           0.5f
#define PLAYER_WEP_WORLD_POS_CLAMP      20000.0f
#define PLAYER_WEP_INIT_COOLDOWN_MIN    45.0f
#define PLAYER_WEP_INIT_COOLDOWN_MAX    60.0f
#define PLAYER_WEP_PCT_TO_UNIT          0.01f
#define PLAYER_WEP_PCT_BASE             100U
#define PLAYER_WEP_MP_MIN_PLAYERS       3U
#define PLAYER_WEP_MP_BASE_PLAYERS      2U
#define PLAYER_WEP_MP_PCT_STEP          25U

static void *PlayerWep_AddrToPtr(u32 addr) {
    union {
        uintptr_t raw;
        void *ptr;
    } cvt;

    cvt.raw = (uintptr_t)addr;
    return cvt.ptr;
}

static s32 PlayerWep_FloatToBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static s32 PlayerWep_IsAllowedPickupId(s32 pickup_id) {
    return (pickup_id < PLAYER_WEP_EXCLUDED_PICKUP_LO || pickup_id >= PLAYER_WEP_EXCLUDED_PICKUP_HI) ? 1 : 0;
}

static void PlayerWep_SpawnPickup(
    const PlayerWepActor *actor,
    PlayerWepState *state,
    s32 item_id,
    const Vec3f *spawn_pos,
    void *sector_ptr
) {
    s32 spawned = Anim_Update_0033(
        &gPlayerState_0106,
        (s32)(uintptr_t)&state->active_count_11c,
        item_id,
        actor->vel_18.x,
        PlayerWep_FloatToBits(actor->vel_18.y),
        PlayerWep_FloatToBits(actor->vel_18.z),
        PlayerWep_FloatToBits(spawn_pos->x),
        PlayerWep_FloatToBits(spawn_pos->y),
        PlayerWep_FloatToBits(spawn_pos->z),
        (s32)(uintptr_t)sector_ptr,
        0.0f
    );

    if (spawned != 0) {
        state->remaining_120 -= 1;
    }
}

static void PlayerWep_DispatchWeightedDrop(
    const PlayerWepActor *actor,
    PlayerWepState *state,
    const PlayerWepSpawnerDesc *desc,
    const Vec3f *spawn_pos,
    void *sector_ptr
) {
    PlayerWepWeightedPool pool;
    PlayerWepWeightedPool filtered_pool;
    s32 pick_a = PLAYER_WEP_INVALID_ID;
    s32 pick_b = PLAYER_WEP_INVALID_ID;
    s32 pick_c = PLAYER_WEP_INVALID_ID;

    if (gActorFreezeFlag == 1U) {
        if ((desc->flags_14 & PLAYER_WEP_SPAWN_FLAG_DROP_A) != 0U) {
            pick_a = (s32)ActorFx_Update_0073(kPlayerTable_0091, 0);
        }
        if ((desc->flags_14 & PLAYER_WEP_SPAWN_FLAG_DROP_B) != 0U) {
            pick_b = (s32)ActorFx_Update_0073(kPlayerTable_0094, 0);
        }
        if ((desc->flags_14 & PLAYER_WEP_SPAWN_FLAG_DROP_C) != 0U) {
            void *table_raw = kPlayerTable_0096;
            const PlayerWepWeightedItem *entry = table_raw;

            ActorFx_Stub_0074(&filtered_pool);
            while (entry->item_id != PLAYER_WEP_INVALID_ID) {
                if (PlayerWep_IsAllowedPickupId((s32)entry->item_id) != 0) {
                    ActorFx_Get_0075(&filtered_pool, entry->item_id, entry->weight);
                }
                entry++;
            }
            pick_c = (s32)ActorFx_Update_0076(&filtered_pool);
        }
    } else {
        void *slot_raw = gRenderState_0108;
        const SwarmEntitySlot *slot = slot_raw;
        void *entity = SwarmEntitySlot_GetFirstEntity(slot);

        if (entity == NULL) {
            return;
        }

        if ((desc->flags_14 & PLAYER_WEP_SPAWN_FLAG_DROP_A) != 0U) {
            void *table_raw = kPlayerTable_0090;
            const PlayerWepWeightedItem *entry = table_raw;

            ActorFx_Stub_0074(&pool);
            while (entry->item_id != PLAYER_WEP_INVALID_ID) {
                if (ActorSlot_Update_0062(entity, (s32)entry->item_id) != 0) {
                    ActorFx_Get_0075(&pool, entry->item_id, entry->weight);
                }
                entry++;
            }
            pick_a = (s32)ActorFx_Update_0076(&pool);
        }

        if ((desc->flags_14 & PLAYER_WEP_SPAWN_FLAG_DROP_B) != 0U) {
            void *table_raw = (gAnimState_0047 == 0) ? kPlayerTable_0092 : kPlayerTable_0093;
            const PlayerWepWeightedItem *entry = table_raw;

            ActorFx_Stub_0074(&pool);
            while (entry->item_id != PLAYER_WEP_INVALID_ID) {
                if (ActorSlot_Stub_0063(entity) != 0) {
                    ActorFx_Get_0075(&pool, entry->item_id, entry->weight);
                }
                entry++;
            }
            pick_b = (s32)ActorFx_Update_0076(&pool);
        }

        if ((desc->flags_14 & PLAYER_WEP_SPAWN_FLAG_DROP_C) != 0U) {
            pick_c = (s32)ActorFx_Update_0073(kPlayerTable_0095, 0);
        }
    }

    ActorFx_Stub_0074(&pool);
    if (pick_a != PLAYER_WEP_INVALID_ID) {
        ActorFx_Get_0075(&pool, (s16)pick_a, PLAYER_WEP_DROP_EQUAL_WEIGHT);
    }
    if (pick_b != PLAYER_WEP_INVALID_ID) {
        ActorFx_Get_0075(&pool, (s16)pick_b, PLAYER_WEP_DROP_EQUAL_WEIGHT);
    }
    if (pick_c != PLAYER_WEP_INVALID_ID) {
        ActorFx_Get_0075(&pool, (s16)pick_c, PLAYER_WEP_DROP_EQUAL_WEIGHT);
    }

    if (pool.count != 0) {
        s32 chosen_id = (s32)ActorFx_Update_0076(&pool);

        PlayerWep_SpawnPickup(actor, state, chosen_id, spawn_pos, sector_ptr);
    }
}

void PlayerWep_Update_0113(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    const PlayerWepDesc *desc = actor->desc_14;
    const SwarmActorInstance *swarm_actor = actor_raw;
    void *scene_raw = gSceneRegistry;
    const PlayerWepSceneHeader *scene_hdr = scene_raw;

    WorldEvt_Update_0041(actor_raw, state_raw, PLAYER_WEP_EVT_GUARD_4, desc->evt_flags_20);
    state->damage_fn_108 = NULL;
    WorldGrid_Update_0013(gSceneRegistry, actor_raw, 1U);
    SwarmActor_DispatchEffectPrimary(swarm_actor, 1U, (u32)(uintptr_t)actor_raw);
    actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_10000;
    if (scene_hdr->mode_00 != PLAYER_WEP_SCENE_MODE_4) {
        actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_08000000;
    }
}

void PlayerWep_Update_0114(void *actor_raw) {
    PlayerWepActor *actor = actor_raw;

    if (WorldGrid_Update_0014(gSceneRegistry, actor_raw) == 0) {
        actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_2100;
    }
}

void PlayerWep_Update_0115(s32 actor_addr, void *state_raw, s32 unused_param) {
    void *actor_raw = PlayerWep_AddrToPtr((u32)actor_addr);
    const PlayerWepState *state = state_raw;

    (void)unused_param;

    if (WorldGrid_Update_0014(gSceneRegistry, actor_raw) == 0 && state->state_34 == 0) {
        PlayerWep_Update_0114(actor_raw);
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_01);
    }
}

void PlayerWep_Update_0116(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    const PlayerWepState *state = state_raw;
    const PlayerWepDesc *desc = actor->desc_14;
    Quat4f rot_quat;
    Quat4f combined_quat;

    if (desc->bone_id_5c == PLAYER_WEP_INVALID_ID) {
        f32 half_angle = actor->yaw_5c * PLAYER_WEP_HALF_SCALE;
        f32 sin_val = sinf(half_angle);

        rot_quat.x = 0.0f;
        rot_quat.y = sin_val;
        rot_quat.z = 0.0f;
        gMathFloat_0003 = sin_val;
        rot_quat.w = cosf(half_angle);
    } else {
        gMathFloat_0003 = sinf(state->yaw_a0 * PLAYER_WEP_HALF_SCALE);
    }

    rot_quat.x = 0.0f;
    rot_quat.y = gMathFloat_0003;
    rot_quat.z = 0.0f;
    rot_quat.w = cosf(state->yaw_a0 * PLAYER_WEP_HALF_SCALE);

    Math_Calc_0052(&combined_quat, &rot_quat, &actor->orient_4c);
    Math_Calc_0054(&combined_quat, &actor->world_mtx_64);
    Math_Calc_0037(&actor->world_mtx_64, actor->scale_40.x, actor->scale_40.y, actor->scale_40.z);
    Math_Update_0016(&actor->pos_04, PLAYER_WEP_WORLD_POS_CLAMP);
    Math_Calc_0036(&actor->world_mtx_64, actor->pos_04.x, actor->pos_04.y, actor->pos_04.z);
    Math_Calc_0048(&actor->world_mtx_64);
}

void PlayerWep_Update_0117(s32 matrix_addr, void *ctx_raw) {
    void *matrix_raw = PlayerWep_AddrToPtr((u32)matrix_addr);
    const PlayerWepBoneCallbackCtx *ctx = ctx_raw;
    const PlayerWepActor *actor = ctx->actor;
    const PlayerWepDesc *desc = actor->desc_14;

    if (ctx->bone_id_90 == desc->bone_id_58) {
        Math_Update_0043(matrix_raw, actor->inline_state.active_count_11c);
    }
    if (ctx->bone_id_90 == desc->bone_id_5c) {
        f32 yaw_delta = ctx->actor->inline_state.yaw_a0 - ctx->actor->yaw_5c;

        Math_Update_0047(matrix_raw, PlayerWep_FloatToBits(yaw_delta));
    }
}

void PlayerWep_Update_0118(void *actor_raw, void *state_raw, void *damage_raw) {
    PlayerWepState *state = state_raw;
    const PlayerWepDamageInfo *damage = damage_raw;
    s32 new_health = state->health_04 - damage->damage_04;

    if (new_health < 0) {
        new_health = 0;
    }
    state->health_04 = new_health;
    if (new_health == 0) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_41);
    }
}

s32 PlayerWep_Dispatch_0119(s32 actor_addr, s32 state_addr) {
    void *actor_raw = PlayerWep_AddrToPtr((u32)actor_addr);
    void *state_raw = PlayerWep_AddrToPtr((u32)state_addr);
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    const PlayerWepSpawnerDesc *desc = actor->desc_14;
    Vec3f spawn_pos = actor->pos_04;
    void *sector_ptr = actor->sector_10;

    if (sector_ptr != NULL) {
        f32 floor_y = ActorFx_Update_0027(sector_ptr, actor->pos_04.x, actor->pos_04.z);

        if (spawn_pos.y < floor_y) {
            spawn_pos.y = floor_y;
        }
    }

    switch (desc->spawn_mode_18) {
    case PLAYER_WEP_SPAWN_MODE_ASSET: {
        s32 table_entry_addr = RenderSet_Update_0060(gSceneRegistry, (u16)desc->render_set_id_2a);
        const PlayerWepRenderSetEntry *table_entry = PlayerWep_AddrToPtr((u32)table_entry_addr);
        s32 entry_type = table_entry->entry_type;

        if (entry_type < PLAYER_WEP_RSET_TYPE_MIN || entry_type > PLAYER_WEP_RSET_TYPE_MAX ||
            entry_type == PLAYER_WEP_RSET_TYPE_SKIP_A || entry_type == PLAYER_WEP_RSET_TYPE_SKIP_B) {
            break;
        }

        if (entry_type == PLAYER_WEP_RSET_TYPE_PICKUP) {
            void *scene_raw = gSceneRegistry;
            const SwarmMeshContainer *scene_mc = scene_raw;
            s32 pickup_id = (s32)SwarmMeshContainer_GetSpanValue(scene_mc, (s32)desc->span_id_28);

            if (PlayerWep_IsAllowedPickupId(pickup_id) != 0) {
                PlayerWep_SpawnPickup(actor, state, pickup_id, &spawn_pos, sector_ptr);
            }
        } else {
            Vec3f spawn_scale = desc->spawn_scale_2c;
            s32 spawned = Anim_Update_0045(
                &gRenderState_0105,
                (s32)desc->span_id_28,
                0,
                table_entry_addr,
                (s32)actor->inline_state.life_param_99,
                (s32)(uintptr_t)sector_ptr,
                PlayerWep_FloatToBits(spawn_pos.x),
                PlayerWep_FloatToBits(spawn_pos.y),
                PlayerWep_FloatToBits(spawn_pos.z),
                actor->yaw_5c,
                PlayerWep_FloatToBits(actor->vel_18.x),
                PlayerWep_FloatToBits(actor->vel_18.y),
                PlayerWep_FloatToBits(actor->vel_18.z),
                PlayerWep_FloatToBits(spawn_scale.x),
                PlayerWep_FloatToBits(spawn_scale.y),
                PlayerWep_FloatToBits(spawn_scale.z),
                &state->active_count_11c
            );

            if (spawned != 0) {
                state->remaining_120 -= 1;
            }
        }
        break;
    }

    case PLAYER_WEP_SPAWN_MODE_FX_GROUP: {
        s32 spawned_count = RenderDl_Dispatch_0014(
            &gAnimState_0040,
            actor_raw,
            (s32)(uintptr_t)actor_raw,
            (s32)(uintptr_t)&state->active_count_11c,
            0,
            (s32)desc->fx_group_38,
            PlayerWep_FloatToBits(actor->vel_18.x),
            PlayerWep_FloatToBits(actor->vel_18.y),
            PlayerWep_FloatToBits(actor->vel_18.z),
            PlayerWep_FloatToBits(actor->orient_4c.x),
            PlayerWep_FloatToBits(actor->orient_4c.y),
            PlayerWep_FloatToBits(actor->orient_4c.z),
            PlayerWep_FloatToBits(actor->orient_4c.w),
            PlayerWep_FloatToBits(spawn_pos.x),
            PlayerWep_FloatToBits(spawn_pos.y),
            PlayerWep_FloatToBits(spawn_pos.z),
            (s32)(uintptr_t)sector_ptr,
            PLAYER_WEP_INVALID_ID,
            0
        );

        state->remaining_120 -= spawned_count;
        break;
    }

    case PLAYER_WEP_SPAWN_MODE_DROP:
        PlayerWep_DispatchWeightedDrop(actor, state, desc, &spawn_pos, sector_ptr);
        break;

    default:
        break;
    }

    return 0;
}

void PlayerWep_Update_0120(void *actor_raw) {
    PlayerWepActor *actor = actor_raw;
    const PlayerWepSpawnerDesc *desc = actor->desc_14;
    void *scene_raw = gSceneRegistry;
    const SwarmMeshContainer *scene_mc = scene_raw;
    Vec3f spawn_pos = actor->pos_04;
    void *sector_ptr = actor->sector_10;
    s32 pickup_id = (s32)SwarmMeshContainer_GetSpanValue(scene_mc, (s32)desc->span_id_28);

    PlayerWep_SpawnPickup(actor, &actor->inline_state, pickup_id, &spawn_pos, sector_ptr);
}

void PlayerWep_Get_0121(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    const PlayerWepSpawnerDesc *desc = actor->desc_14;
    void *update_fn = PlayerWep_Update_0123;

    state->state_table_2c = kPlayerTable_0097;
    state->update_fn_100 = update_fn;
    if (actor->type_c4 == PLAYER_WEP_ACTOR_TYPE_0644 ||
        (desc->flags_14 & PLAYER_WEP_SPAWN_FLAG_CLEAR_2K) != 0U) {
        actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_2000;
    }
}

void PlayerWep_Update_0122(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    const PlayerWepSpawnerDesc *desc = actor->desc_14;

    if ((desc->flags_14 & PLAYER_WEP_SPAWN_FLAG_MODE_GATE) == 0U ||
        (((u32)gPlayerState_0107 & PLAYER_WEP_MODE_MASK_FFFF00) == PLAYER_WEP_MODE_MATCH_10100)) {
        state->cooldown_64 = Math_Update_0064(PLAYER_WEP_INIT_COOLDOWN_MIN, PLAYER_WEP_INIT_COOLDOWN_MAX);
        state->active_count_11c = 0;
        state->remaining_120 = (s32)desc->init_count_1c;

        if (actor->type_c4 == PLAYER_WEP_ACTOR_TYPE_0644 ||
            (desc->flags_14 & PLAYER_WEP_SPAWN_FLAG_CLEAR_2K) != 0U) {
            actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_2000;
        }

        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_65);
        if ((desc->flags_14 & PLAYER_WEP_SPAWN_FLAG_MODE_GATE) != 0U && gPlayerState_0108 != 1U) {
            actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_0100;
        }
    } else {
        actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_0100;
    }
}

void PlayerWep_Update_0123(s32 actor_addr, void *state_raw) {
    void *actor_raw = PlayerWep_AddrToPtr((u32)actor_addr);
    const PlayerWepState *state = state_raw;

    if (WorldGrid_Update_0014(gSceneRegistry, actor_raw) == 1) {
        const PlayerWepStateEntry *cur_state = state->cur_state_30;

        if (cur_state != NULL && cur_state->on_update != NULL) {
            cur_state->on_update(actor_raw, state_raw);
        }
    }
}

void PlayerWep_Update_0124(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    const PlayerWepSpawnerDesc *desc = actor->desc_14;
    f32 cooldown = Math_Update_0064(desc->cooldown_min_20, desc->cooldown_max_24);

    state->cooldown_64 = cooldown;
    if (gActorFreezeFlag == 1U && gCoreState_0118 >= PLAYER_WEP_MP_MIN_PLAYERS) {
        u32 scale_pct = PLAYER_WEP_PCT_BASE - ((gCoreState_0118 - PLAYER_WEP_MP_BASE_PLAYERS) * PLAYER_WEP_MP_PCT_STEP);

        state->cooldown_64 = (cooldown * PLAYER_WEP_PCT_TO_UNIT) * (f32)scale_pct;
    }
}

void PlayerWep_Update_0125(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    const PlayerWepSpawnerDesc *desc = actor->desc_14;

    if (desc->spawn_mode_18 == PLAYER_WEP_SPAWN_MODE_ASSET) {
        if (desc->span_id_28 == PLAYER_WEP_INVALID_ID || desc->render_set_id_2a == PLAYER_WEP_INVALID_ID) {
            state->timer_40 = 0.0f;
            return;
        }
    }

    if (state->active_count_11c == (s32)desc->max_active_1e) {
        state->timer_40 = 0.0f;
        return;
    }

    if ((desc->flags_14 & PLAYER_WEP_SPAWN_FLAG_UNLIMITED) != 0U || state->remaining_120 > 0) {
        if ((desc->flags_14 & PLAYER_WEP_SPAWN_FLAG_GATED_200) != 0U &&
            (actor->status_flags & PLAYER_WEP_ACTOR_FLAG_0200) != 0U) {
            state->timer_40 = 0.0f;
            return;
        }

        if (state->cooldown_64 <= state->timer_40) {
            WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_66);
        }
    }
}

void PlayerWep_Update_0126(void *actor_raw, void *state_raw) {
    const PlayerWepState *state = state_raw;

    if (state->anim_done_flag != 0) {
        WorldEvt_Update_0016(actor_raw, state_raw, PLAYER_WEP_EVT_65);
    }
}

s32 PlayerWep_Update_0127(s32 actor_addr) {
    void *actor_raw = PlayerWep_AddrToPtr((u32)actor_addr);

    return (WorldGrid_Update_0014(gSceneRegistry, actor_raw) == 1) ? 1 : 0;
}

void PlayerWep_Update_0128(s32 actor_addr) {
    void *actor_raw = PlayerWep_AddrToPtr((u32)actor_addr);

    WorldGrid_Update_0013(gSceneRegistry, actor_raw, 1U);
}
