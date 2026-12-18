/* Actor weapon/ammo slot queries, health/height checks, sector sync, and sound handle updates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/slot_ammo_health_queries.h"

static s16 ActorSlot_GetWeaponAmmoType(s32 weapon_id) {
    void *table_raw = kRenderTable_0017;
    const ActorSlotItemDesc *const *item_table = table_raw;
    const ActorSlotAmmoDesc *ammo_desc = item_table[weapon_id]->ammo_desc;

    if (ammo_desc == NULL) {
        return ACTOR_SLOT_NONE;
    }

    return ammo_desc->ammo_type;
}

static s16 ActorSlot_GetMaxAmmoForType(const ActorSlotEntity *actor, s32 ammo_type, s32 require_owned) {
    void *table_raw = kRenderTable_0017;
    const ActorSlotItemDesc *const *item_table = table_raw;
    s16 max_cap = 0;
    s32 weapon_idx;

    if (ammo_type == ACTOR_SLOT_NONE) {
        return 0;
    }

    for (weapon_idx = 0; weapon_idx < ACTOR_SLOT_WEAPON_SLOTS; weapon_idx++) {
        if ((require_owned == 0) || (actor->owned_weapons[weapon_idx] != 0)) {
            const ActorSlotAmmoDesc *ammo_desc = item_table[weapon_idx]->ammo_desc;

            if ((ammo_desc != NULL) && ((s32)ammo_desc->ammo_type == ammo_type)) {
                if (max_cap < ammo_desc->max_ammo) {
                    max_cap = ammo_desc->max_ammo;
                }
            }
        }
    }

    return max_cap;
}

static s16 *ActorSlot_GetAmmoSlot(ActorSlotEntity *actor, s32 ammo_type) {
    if (ammo_type == ACTOR_SLOT_NONE) {
        return &actor->slot_58e;
    }

    return &actor->ammo[ammo_type];
}

static void ActorSlot_RestartSoundHandle(const ActorSlotEntity *actor,
                                         ActorSlotSoundHandle **handle_slot,
                                         s32 sound_id) {
    void *gate_raw = gWorldState_0098;
    const ActorSlotWorldGate *world_gate = gate_raw;

    if ((gRenderState_0106 == 0) && (world_gate->disabled == 0)) {
        Hud_Update_0145(SwarmAudio_GetStateBuffer(), (s32)(uintptr_t)(*handle_slot));
        *handle_slot = Hud_Update_0143(
            SwarmAudio_GetStateBuffer(),
            sound_id,
            &actor->camera->world_pos,
            &actor->camera->world_pos,
            ACTOR_SLOT_NONE
        );
    }
}

static void ActorSlot_StopSoundHandle(ActorSlotSoundHandle **handle_slot) {
    ActorSlotSoundHandle *handle = *handle_slot;

    if (handle != NULL) {
        Hud_Update_0119(handle->sound_id);
    }
    Hud_Update_0145(SwarmAudio_GetStateBuffer(), (s32)(uintptr_t)(*handle_slot));
    *handle_slot = NULL;
}

s32 ActorSlot_Get_0055(s32 mask) {
    s32 count = 0;
    u32 bit = 1U;
    s32 i;

    for (i = 0; i < ACTOR_SLOT_BITMASK_WIDTH; i++) {
        if ((bit & (u32)mask & 0xFFU) != 0U) {
            count++;
        }
        bit <<= 1;
    }

    return count;
}

s32 ActorSlot_Get_0056(void *actor_raw) {
    const ActorSlotEntity *actor = actor_raw;

    return ActorSlot_Get_0055((s32)actor->bit_flags_586);
}

void ActorSlot_Get_0057(void *actor_raw, s32 bit_index) {
    ActorSlotEntity *actor = actor_raw;

    actor->bit_flags_586 = (u8)(actor->bit_flags_586 | (1U << (u32)bit_index));
}

s32 ActorSlot_Update_0058(void *actor_raw, s32 weapon_id) {
    const ActorSlotEntity *actor = actor_raw;
    void *session_raw = gWorldState_0093;
    const ActorSlotSessionFlags *session = session_raw;
    s16 ammo_type;

    if ((weapon_id >= ACTOR_SLOT_SPECIAL_MIN) && (weapon_id < ACTOR_SLOT_SPECIAL_MAX)) {
        return (s32)actor->special_ammo_564;
    }

    ammo_type = ActorSlot_GetWeaponAmmoType(weapon_id);
    if (ammo_type == ACTOR_SLOT_NONE) {
        return ACTOR_SLOT_NONE;
    }

    if ((session->flags_00 & ACTOR_SESSION_SHARED_AMMO) != 0U) {
        return ActorSlot_Get_0060(actor_raw, (s32)ammo_type, 1);
    }

    return (s32)actor->ammo[ammo_type];
}

s32 ActorSlot_Get_0059(void *actor_raw) {
    const ActorSlotEntity *actor = actor_raw;
    s16 ammo_type = ActorSlot_GetWeaponAmmoType((s32)actor->weapon_limit_5c0);

    if (ammo_type == ACTOR_SLOT_NONE) {
        return ACTOR_SLOT_NONE;
    }

    return ACTOR_SLOT_QUERY_AMMO_CAP;
}

s32 ActorSlot_Get_0060(void *actor_raw, s32 ammo_type, s32 require_owned) {
    const ActorSlotEntity *actor = actor_raw;

    return (s32)ActorSlot_GetMaxAmmoForType(actor, ammo_type, require_owned);
}

s32 ActorSlot_Get_0061(s32 actor_addr, s32 ammo_type, s32 amount) {
    ActorSlotEntity *actor = (ActorSlotEntity *)(uintptr_t)(u32)actor_addr;
    s16 *ammo_slot = ActorSlot_GetAmmoSlot(actor, ammo_type);
    s16 max_cap = ActorSlot_GetMaxAmmoForType(actor, ammo_type, 0);
    s32 can_add = (*ammo_slot < max_cap) ? 1 : 0;

    if (can_add != 0) {
        s16 next_ammo = (s16)((s32)(u16)*ammo_slot + amount);

        if (max_cap < next_ammo) {
            next_ammo = max_cap;
        }
        *ammo_slot = next_ammo;
    }

    return can_add;
}

s32 ActorSlot_Update_0062(void *actor_raw, s32 item_type) {
    ActorSlotEntity *actor = actor_raw;
    s32 entry_addr = RenderLight_Get_0038(item_type);
    const ActorSlotPickupEntry *entry;
    s16 ammo_type;
    s16 max_cap;
    const s16 *ammo_slot;

    if (entry_addr == 0) {
        return 0;
    }

    entry = (const ActorSlotPickupEntry *)(uintptr_t)(u32)entry_addr;
    ammo_type = entry->ammo_type;
    ammo_slot = ActorSlot_GetAmmoSlot(actor, (s32)ammo_type);
    max_cap = ActorSlot_GetMaxAmmoForType(actor, (s32)ammo_type, 1);

    return (*ammo_slot < max_cap) ? 1 : 0;
}

s32 ActorSlot_Stub_0063(void *actor_raw) {
    const ActorSlotEntity *actor = actor_raw;

    return (actor->health_57c < ACTOR_SLOT_HEALTH_FULL) ? 1 : 0;
}

f32 ActorSlot_Calc_0064(void *actor_raw) {
    const ActorSlotEntity *actor = actor_raw;

    if (actor->desc == NULL) {
        return ACTOR_SLOT_DESC_FALLBACK_A;
    }

    return (f32)((f64)actor->desc->height_30 * ACTOR_SLOT_DESC_SCALE_09);
}

f32 ActorSlot_Update_0065(void *actor_raw) {
    const ActorSlotEntity *actor = actor_raw;

    if (actor->desc == NULL) {
        return ACTOR_SLOT_DESC_FALLBACK_B;
    }

    return AnimPose_Dispatch_0119(actor_raw);
}

s32 ActorSlot_Update_0066(void *actor_raw, void *pos_raw) {
    ActorSlotEntity *actor = actor_raw;
    const Vec3f *pos = pos_raw;
    s32 sector = WorldGrid_Update_0018(gSceneRegistry, pos_raw);

    actor->pos = *pos;
    actor->sector_10 = sector;
    actor->prev_pos = *pos;
    actor->prev_sector_2c0 = sector;

    return (sector != 0) ? 1 : 0;
}

void ActorSlot_Update_0067(void *actor_raw, s32 sound_id) {
    ActorSlotEntity *actor = actor_raw;

    ActorSlot_RestartSoundHandle(actor, &actor->sound_handle_a, sound_id);
}

void ActorSlot_Update_0068(void *actor_raw) {
    ActorSlotEntity *actor = actor_raw;

    ActorSlot_StopSoundHandle(&actor->sound_handle_a);
}

void ActorSlot_Update_0069(void *actor_raw, s32 sound_id) {
    ActorSlotEntity *actor = actor_raw;

    ActorSlot_RestartSoundHandle(actor, &actor->sound_handle_b, sound_id);
}

void ActorSlot_Update_0070(void *actor_raw) {
    ActorSlotEntity *actor = actor_raw;

    ActorSlot_StopSoundHandle(&actor->sound_handle_b);
}
