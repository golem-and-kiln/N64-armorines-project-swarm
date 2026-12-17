/* Scene registry effect lists, categorized entry registration, spatial queries, and world event dispatch. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/scene_reg_effect_lists.h"

#define RENDER_SET_FX_TIMED_FLAG        0x0002U
#define RENDER_SET_FX_Q8_SCALE          0.00390625f
#define RENDER_SET_FX_TIMED_SCALE       15.0

#define RENDER_SET_REQ_MODE_ACTIVE      3
#define RENDER_SET_REQ_CODE_A           0x2AF8
#define RENDER_SET_REQ_CODE_B           0x2B5D

#define RENDER_SET_ENTRY_TYPE_1         1
#define RENDER_SET_ENTRY_TYPE_3         3
#define RENDER_SET_ENTRY_TYPE_5         5
#define RENDER_SET_ENTRY_TYPE_7         7
#define RENDER_SET_ENTRY_TYPE_D         0xD
#define RENDER_SET_DESC_FLAG_80         0x00000080U
#define RENDER_SET_ENTRY_FLAG_2         0x00000002U
#define RENDER_SET_TYPE_ID_SPECIAL      0x064FU

#define RENDER_SET_FLT_MAX              3.4028234663852886e+38f
#define RENDER_SET_WORLD_EVT_PARAM      0x42CCCCCC

static const RenderSetLightResult sDefaultZoneLight = {
    { 0x38383800U, 0x38383800U, 0xFFFFFF00U, 0xFFFFFF00U, 0xD61EDC00U, 0x00000000U }
};

static void RenderSet_ConfigureRequest(RenderSetRegistry *registry, s32 request_code, s32 target_actor) {
    registry->request_code_1240c = request_code;
    registry->request_mode_123e4 = RENDER_SET_REQ_MODE_ACTIVE;
    registry->request_target_1241c = target_actor;
    registry->request_state_12418 = 0;
    registry->request_active_123e8 = 1;
}

static RenderSetWorldEntry *RenderSet_FindNearestInList(
    RenderSetWorldEntry *const *entries,
    s32 count,
    const RenderSetWorldEntry *target
) {
    RenderSetWorldEntry *best_entry = NULL;
    f32 best_dist_sq = RENDER_SET_FLT_MAX;
    s32 i;

    for (i = 0; i < count; i++) {
        RenderSetWorldEntry *entry = entries[i];
        f32 dx = target->pos.x - entry->pos.x;
        f32 dy = target->pos.y - entry->pos.y;
        f32 dz = target->pos.z - entry->pos.z;
        f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

        if (dist_sq < best_dist_sq) {
            best_dist_sq = dist_sq;
            best_entry = entry;
        }
    }

    return best_entry;
}

void RenderSet_Get_0040(void *registry_raw) {
    RenderSetRegistry *registry = registry_raw;
    s32 counter = registry->spin_count_12a0 - 1;

    while (counter != -1) {
        counter--;
    }

    counter = registry->spin_count_12a4 - 1;
    while (counter != -1) {
        counter--;
    }
}

void RenderSet_Update_0041(void *registry_raw, void *fx_raw) {
    RenderSetRegistry *registry = registry_raw;
    RenderSetFxDesc *fx = fx_raw;
    RenderSetFxNode *node = (RenderSetFxNode *)(uintptr_t)registry->free_fx_list.head;

    if (node != NULL) {
        ListHead_Remove(&registry->free_fx_list, node);
        CoreList_Get_0001(&registry->active_fx_list, (s32)(uintptr_t)node);
        node->fx = fx;
    } else {
        node = (RenderSetFxNode *)(uintptr_t)registry->active_fx_list.tail;
        ActorFx_Update_0078(node->fx);
        node->fx = fx;
    }

    node->timer = (f32)fx->duration_q8 * RENDER_SET_FX_Q8_SCALE;
    if ((fx->flags & RENDER_SET_FX_TIMED_FLAG) != 0U) {
        node->timer = (f32)((f64)node->timer * RENDER_SET_FX_TIMED_SCALE);
    }
}

void RenderSet_Update_0042(void *registry_raw) {
    RenderSetRegistry *registry = registry_raw;
    RenderSetFxNode *node = (RenderSetFxNode *)(uintptr_t)registry->active_fx_list.head;
    void *timing_raw = kCameraTable_0008;
    const RenderSetFrameTiming *timing = timing_raw;

    while (node != NULL) {
        RenderSetFxDesc *fx = node->fx;
        RenderSetFxNode *next_node = node->prev;
        s32 expired = 0;

        if ((fx->flags & RENDER_SET_FX_TIMED_FLAG) != 0U) {
            f32 remaining = node->timer - timing->frame_step;

            node->timer = remaining;
            if (remaining <= 0.0f) {
                expired = 1;
            }
        }

        if (expired != 0) {
            ActorFx_Update_0078(fx);
            ListHead_Remove(&registry->active_fx_list, node);
            CoreList_Get_0001(&registry->free_fx_list, (s32)(uintptr_t)node);
        }

        node = next_node;
    }
}

void RenderSet_Update_0043(void *registry_raw, s32 pos_addr, void *out_light_raw) {
    RenderSetRegistry *registry = registry_raw;
    RenderSetLightResult *out_light = out_light_raw;
    void *world_flag_raw = kWorldTable_0007;
    const s32 *world_active = world_flag_raw;
    s32 zone_count = registry->zone_count;
    s32 has_active_zone = 0;
    s32 i;

    for (i = 0; i < zone_count; i++) {
        const RenderSetZoneSection *section = SwarmOffsetTable_GetEntry(registry->zone_slots[i].table_ref->table, 2);

        if (section->count != 0) {
            has_active_zone = 1;
            break;
        }
    }

    if (has_active_zone == 0 || *world_active == 0) {
        *out_light = sDefaultZoneLight;
        return;
    }

    {
        void *matched_entries[10];
        s32 matched_count = 0;

        RenderSet_Update_0001(registry, (Vec3f *)(uintptr_t)(u32)pos_addr, matched_entries, &matched_count);
        RenderSet_Update_0002(matched_entries, matched_count, pos_addr, out_light);
    }
}

void RenderSet_Get_0044(void *registry_raw, s32 target_actor) {
    RenderSetRegistry *registry = registry_raw;

    RenderSet_ConfigureRequest(registry, RENDER_SET_REQ_CODE_A, target_actor);
}

void RenderSet_Get_0045(void *registry_raw, s32 target_actor) {
    RenderSetRegistry *registry = registry_raw;

    RenderSet_ConfigureRequest(registry, RENDER_SET_REQ_CODE_B, target_actor);
}

void RenderSet_Update_0046(void *registry_raw, void *entry_raw) {
    RenderSetRegistry *registry = registry_raw;
    RenderSetWorldEntry *entry = entry_raw;
    const RenderSetWorldEntryDesc *desc;

    RenderMesh_Get_0050(entry);

    if (AnimPose_Get_0118(entry) != 0 && registry->count_8ec != 0x200) {
        registry->list_0ec[registry->count_8ec] = entry;
        registry->count_8ec++;
    }

    if (AnimPose_Get_0155(entry) != 0 && registry->count_af0 != 0x80) {
        registry->list_8f0[registry->count_af0] = entry;
        registry->count_af0++;
    }

    if (registry->count_df8 < 0x80) {
        registry->list_bf8[registry->count_df8] = entry;
        registry->count_df8++;
    }

    if (registry->count_efc < 0x40 && entry->desc->entry_type == RENDER_SET_ENTRY_TYPE_1) {
        registry->list_dfc[registry->count_efc] = entry;
        entry->dfc_list_idx_222 = (u8)registry->count_efc;
        registry->count_efc++;
    }

    if (registry->count_f84 < 0x20 && (entry->flags_e0 & RENDER_SET_ENTRY_FLAG_2) != 0U) {
        registry->list_f04[registry->count_f84] = entry;
        registry->count_f84++;
    }

    if (registry->count_1090 < 0x10 && entry->desc->entry_type == RENDER_SET_ENTRY_TYPE_5) {
        registry->list_1050[registry->count_1090] = entry;
        registry->count_1090++;
    }

    if (registry->count_1114 < 0x20 && entry->type_id == RENDER_SET_TYPE_ID_SPECIAL) {
        registry->list_1094[registry->count_1114] = entry;
        registry->count_1114++;
    }

    if (registry->count_1198 < 0x20) {
        desc = entry->desc;
        if ((desc->entry_type == RENDER_SET_ENTRY_TYPE_7 || desc->entry_type == RENDER_SET_ENTRY_TYPE_D) &&
            (desc->flags_3c & RENDER_SET_DESC_FLAG_80) != 0U) {
            registry->list_1118[registry->count_1198] = entry;
            registry->count_1198++;
        }
    }
}

void *RenderSet_Calc_0047(
    void *registry_raw,
    void *target_raw,
    s32 filter_id,
    s32 filter_type,
    s32 require_active
) {
    RenderSetRegistry *registry = registry_raw;
    const RenderSetWorldEntry *target = target_raw;
    RenderSetWorldEntry *best_entry = NULL;
    f32 best_dist_sq = RENDER_SET_FLT_MAX;
    s32 count = registry->world_entry_count;
    s32 i;

    for (i = 0; i < count; i++) {
        RenderSetWorldEntry *entry = &registry->world_entries[i];
        f32 dx;
        f32 dy;
        f32 dz;
        f32 dist_sq;

        if (entry == target) {
            continue;
        }
        if (filter_id != -1 && (s32)entry->type_id != filter_id) {
            continue;
        }
        if (filter_type != -1 && entry->desc->entry_type != filter_type) {
            continue;
        }
        if (require_active != 0 && entry->active_154 == 0) {
            continue;
        }

        dx = target->pos.x - entry->pos.x;
        dy = target->pos.y - entry->pos.y;
        dz = target->pos.z - entry->pos.z;
        dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

        if (dist_sq < best_dist_sq) {
            best_dist_sq = dist_sq;
            best_entry = entry;
        }
    }

    return best_entry;
}

s32 RenderSet_Update_0048(void *registry_raw, void *target_raw) {
    RenderSetRegistry *registry = registry_raw;
    const RenderSetWorldEntry *target = target_raw;
    RenderSetWorldEntry *best_entry = NULL;
    f32 best_dist_sq = RENDER_SET_FLT_MAX;
    s32 count = registry->count_1090;
    s32 i;

    for (i = 0; i < count; i++) {
        RenderSetWorldEntry *entry = registry->list_1050[i];
        f32 dx;
        f32 dy;
        f32 dz;
        f32 dist_sq;

        if (entry->desc->entry_type != RENDER_SET_ENTRY_TYPE_5) {
            continue;
        }
        if (PlayerWep_Stub_0166(entry, &entry->pose_150) != NULL) {
            continue;
        }

        dx = target->pos.x - entry->pos.x;
        dy = target->pos.y - entry->pos.y;
        dz = target->pos.z - entry->pos.z;
        dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

        if (dist_sq < best_dist_sq) {
            best_dist_sq = dist_sq;
            best_entry = entry;
        }
    }

    return (s32)(uintptr_t)best_entry;
}

s32 RenderSet_Calc_0049(void *registry_raw, void *target_raw) {
    RenderSetRegistry *registry = registry_raw;
    const RenderSetWorldEntry *target = target_raw;
    RenderSetWorldEntry *best_entry = RenderSet_FindNearestInList(registry->list_1094, registry->count_1114, target);

    return (s32)(uintptr_t)best_entry;
}

s32 RenderSet_Calc_0050(void *registry_raw, void *target_raw) {
    RenderSetRegistry *registry = registry_raw;
    const RenderSetWorldEntry *target = target_raw;
    RenderSetWorldEntry *best_entry = RenderSet_FindNearestInList(registry->list_1118, registry->count_1198, target);

    return (s32)(uintptr_t)best_entry;
}

s32 RenderSet_Get_0051(s32 registry_addr, s32 match_val) {
    RenderSetRegistry *registry = (RenderSetRegistry *)(uintptr_t)(u32)registry_addr;
    RenderSetWorldEntry *first_match = NULL;
    s32 count = registry->count_df8;
    s32 i;

    for (i = 0; i < count; i++) {
        RenderSetWorldEntry *entry = registry->list_bf8[i];

        if (entry->link_1bc == match_val) {
            first_match = entry;
            first_match->link_1bc = 0;
            break;
        }
    }

    for (i = 0; i < count; i++) {
        RenderSetWorldEntry *entry = registry->list_bf8[i];

        if (entry->link_1bc == match_val) {
            entry->link_1bc = (s32)(uintptr_t)first_match;
        }
    }

    return (s32)(uintptr_t)first_match;
}

void RenderSet_Get_0052(void *registry_raw, s32 match_val) {
    RenderSetRegistry *registry = registry_raw;
    s32 count = registry->count_df8;
    s32 i;

    for (i = 0; i < count; i++) {
        RenderSetWorldEntry *entry = registry->list_bf8[i];

        if (entry->link_1bc == match_val) {
            entry->link_1bc = 0;
        }
    }
}

void RenderSet_Update_0053(void *registry_raw, s32 param_a, s32 param_b) {
    RenderSetRegistry *registry = registry_raw;
    RenderSetWorldEvent event_data;
    s32 count;
    s32 i;

    WorldEvt_Get_0026(&event_data, 0, param_a, RENDER_SET_WORLD_EVT_PARAM, param_b, 0);
    count = registry->count_efc;
    for (i = 0; i < count; i++) {
        RenderSetWorldEntry *entry = registry->list_dfc[i];

        WorldEvt_Get_0044(entry, &entry->pose_150, &event_data);
    }
}

void RenderSet_Update_0054(void *registry_raw, s32 param_a, s32 param_b) {
    RenderSetRegistry *registry = registry_raw;
    s32 count = registry->count_efc;
    s32 i;

    for (i = 0; i < count; i++) {
        RenderSetWorldEntry *entry = registry->list_dfc[i];

        PlayerWep_Update_0006(
            (s32)(uintptr_t)entry,
            &entry->pose_150,
            (RenderSetWorldEntry *)(uintptr_t)(u32)param_b,
            param_a
        );
    }
}

void RenderSet_Update_0055(void *registry_raw) {
    RenderSetRegistry *registry = registry_raw;
    s32 count = registry->world_entry_count;
    s32 i;

    for (i = 0; i < count; i++) {
        RenderSetWorldEntry *entry = &registry->world_entries[i];
        s32 entry_type = entry->desc->entry_type;

        if (entry_type == RENDER_SET_ENTRY_TYPE_3 || entry_type == RENDER_SET_ENTRY_TYPE_D) {
            WorldGrid_Update_0013(registry, entry, 1U);
        }
    }
}
