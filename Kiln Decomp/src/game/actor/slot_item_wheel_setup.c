/* Actor entity slot queries, world completion checks, and item wheel initialization/drawing. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/slot_item_wheel_setup.h"

static s32 ActorSlot_F32ToBits(f32 value) {
    union {
        f32 value;
        s32 bits;
    } conv;

    conv.value = value;
    return conv.bits;
}

static const ActorSlotDesc *ActorSlot_ResolveDescriptor(s32 variant_id) {
    s32 desc_addr = RenderSet_Update_0061(
        gSceneRegistry,
        ACTOR_SLOT_DESC_FILTER_PLAYER,
        variant_id
    );

    if (desc_addr == 0) {
        desc_addr = RenderSet_Update_0061(
            gSceneRegistry,
            ACTOR_SLOT_DESC_FILTER_PLAYER,
            ACTOR_SLOT_DESC_FILTER_ANY
        );
        if (desc_addr == 0) {
            desc_addr = RenderSet_Update_0061(
                gSceneRegistry,
                ACTOR_SLOT_DESC_FILTER_ANY,
                ACTOR_SLOT_DESC_FILTER_ANY
            );
        }
    }

    return (const ActorSlotDesc *)(uintptr_t)(u32)desc_addr;
}

static s32 ActorSlot_IsEntitySelectable(const ActorSlotEntity *entity) {
    const ActorSlotCamera *camera = entity->camera;

    if ((camera != NULL) && (camera->active_block_564 == 0U) && (entity->desc_570->selection_blocked_41 == 0U)) {
        return 1;
    }

    return 0;
}

void ActorSlot_Calc_0087(void *entity_raw) {
    ActorSlotEntity *entity = entity_raw;
    void *timing_raw = kCameraTable_0008;
    const ActorSlotFrameTiming *timing = timing_raw;

    if ((f64)entity->action_timer_638 > 0.0) {
        f32 remaining = entity->action_timer_638 - timing->frame_step;

        entity->action_timer_638 = remaining;
        if ((f64)remaining < 0.0) {
            entity->action_timer_638 = 0.0f;
        }
    }
}

void ActorSlot_Stub_0088(void) {
}

void ActorSlot_Update_0089(void) {
    Ai_Update_0006((s32)gActorState_0084[0]);
}

void ActorSlot_Update_0090(void) {
    Ai_Update_0006((s32)gActorState_0084[0]);
}

s32 ActorSlot_Get_0091(void *entity_raw) {
    const ActorSlotEntity *entity = entity_raw;
    s16 state_id = entity->state_id_610;

    if ((state_id == ACTOR_SLOT_STATE_12) ||
        (state_id == ACTOR_SLOT_STATE_10) ||
        (state_id == ACTOR_SLOT_STATE_11)) {
        return 1;
    }

    return 0;
}

void ActorSlot_Update_0092(void *unused_context, void *view_raw) {
    (void)unused_context;

    if ((f64)gActorFloat_0087 > 0.0) {
        ActorSlot_Update_0019(view_raw, (s32)(gActorFloat_0087 * ACTOR_SLOT_INV_15));
    }
}

void ActorSlot_Update_0093(void *slot_raw) {
    void *world_raw = gWorldState_0099;
    ActorSlotWorldState *world = world_raw;
    void *gate_raw = gWorldState_0098;
    const ActorSlotWorldGate *gate = gate_raw;
    void *timing_raw = kCameraTable_0008;
    const ActorSlotFrameTiming *timing = timing_raw;

    if ((world->completion_gate_1c != 0) || ((u32)gActorFreezeFlag != ACTOR_SLOT_FREEZE_ACTIVE)) {
        return;
    }

    if (MissionScript_Get_0031(gActorState_0083) == 0) {
        if (((f64)world->timer_14 > 0.0) && (gate->disabled == 0)) {
            if (ActorSlot_Update_0099(slot_raw) != 0) {
                world->timer_14 -= timing->frame_step;
            }
            if (((f64)world->timer_14 <= 0.0) && (world->completion_gate_1c == 0)) {
                world->timer_14 = 0.0f;
                ActorSlot_Update_0036(slot_raw);
            }
        }
    }

    if (MissionScript_Get_0031(gActorState_0083) == 0) {
        if ((ActorSlot_Update_0017(slot_raw, 0) != 0) &&
            (world->completion_gate_1c == 0) &&
            (gate->disabled == 0) &&
            (world->score_limit_18 > 0) &&
            (world->completion_blocked_44 == 0)) {
            ActorSlot_Update_0036(slot_raw);
        }
    }
}

s32 ActorSlot_Update_0094(void *slot_raw, s32 unused_p2) {
    ActorSlotContainer *slot = slot_raw;
    void *world_raw = gWorldState_0099;
    const ActorSlotWorldState *world = world_raw;
    ActorSlotEntity *entity = slot->first_entity;

    (void)unused_p2;

    while (entity != NULL) {
        s32 self_slot = ActorSlot_Get_0033(slot_raw, entity);
        s32 total = 0;
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < ACTOR_SLOT_TEAM_COUNT; slot_idx++) {
            if (slot_idx != self_slot) {
                total += (s32)entity->desc_570->team_scores_12[slot_idx];
            }
        }

        if (total >= world->score_limit_18) {
            return 1;
        }

        entity = entity->next;
    }

    return 0;
}

s32 ActorSlot_Get_0095(s32 slot_addr, s32 target_index) {
    const ActorSlotContainer *slot = (const ActorSlotContainer *)(uintptr_t)(u32)slot_addr;
    const ActorSlotEntity *entity;
    u32 desired_index = (u32)target_index;
    u32 match_count = 0U;

    if (desired_index >= ACTOR_SLOT_TARGET_INDEX_LIMIT) {
        return 0;
    }

    entity = slot->first_entity;
    while (entity != NULL) {
        if (ActorSlot_IsEntitySelectable(entity) != 0) {
            if (match_count == desired_index) {
                return (s32)(uintptr_t)entity;
            }
            match_count++;
        }
        entity = entity->next;
    }

    return 0;
}

void ActorSlot_Get_0096(void *slot_raw) {
    const ActorSlotContainer *slot = slot_raw;
    const ActorSlotEntity *entity = slot->first_entity;

    while (entity != NULL) {
        ActorSlotEntityDesc *desc = entity->desc_570;

        if (desc->selection_blocked_41 == 1U) {
            desc->selection_blocked_41 = 0U;
        }
        entity = entity->next;
    }
}

void ActorSlot_Update_0097(void *slot_raw) {
    const ActorSlotContainer *slot = slot_raw;
    ActorSlotEntity *entity = slot->first_entity;

    while (entity != NULL) {
        const ActorSlotDesc *desc;

        entity->desc_570->roulette_selected_40 = 0U;
        desc = ActorSlot_ResolveDescriptor(entity->variant_id_578);
        entity->desc_14 = desc;
        entity->scale_40 = desc->scale_38;
        entity->health_57c = (s32)((u32)desc->base_health_18 << 8);
        entity->hit_state_161 = -1;
        entity->health_154 = (s32)((u32)entity->desc_14->base_health_18 << 8);
        entity = entity->next;
    }
}

s32 ActorSlot_Get_0098(void *slot_raw) {
    const ActorSlotContainer *slot = slot_raw;
    const ActorSlotEntity *entity = slot->first_entity;
    s32 selectable_count = 0;

    while (entity != NULL) {
        if (ActorSlot_IsEntitySelectable(entity) != 0) {
            selectable_count++;
        }
        entity = entity->next;
    }

    return selectable_count;
}

s32 ActorSlot_Update_0099(void *slot_raw) {
    const ActorSlotContainer *slot = slot_raw;
    const ActorSlotEntity *entity = slot->first_entity;
    s32 active_count = 0;

    while (entity != NULL) {
        if ((entity->state_mode_568 != 0) && (MissionScript_Get_0031(&entity->camera->target_554) == 0)) {
            active_count++;
        }
        entity = entity->next;
    }

    return active_count;
}

void ActorSlot_Calc_0100(void *wheel_raw) {
    ActorSlotWheel *wheel = wheel_raw;
    s32 idx;

    wheel->active = 0U;
    wheel->timer = 0.0f;
    wheel->open_fade_08 = 0.0f;
    wheel->selected_value_0c = 0.0f;
    wheel->pulse_phase_14 = 0;
    wheel->selected_entry = -1;
    wheel->state_ext_1b8 = 0;
    wheel->state_ext_1c0 = 0;
    wheel->entry_count = 0;
    wheel->state_ext_1c4 = 0;
    wheel->reset_index_1c8 = -1;

    for (idx = 0; idx < ACTOR_SLOT_WHEEL_ITEM_COUNT; idx++) {
        f64 angle = (f64)(f32)idx * ACTOR_SLOT_WHEEL_ANGLE_STEP;

        wheel->entries[idx].highlight_decay_10 = 0;
        wheel->entries[idx].scale_14 = ACTOR_SLOT_WHEEL_BASE_SCALE;
        wheel->entries[idx].angle_0c = (f32)(-angle);
    }
}

void ActorSlot_Update_0101(s32 wheel_addr, s32 unused_p2, s32 actor_addr) {
    ActorSlotRdpCommand *dl_cmd;
    void *wheel_raw = (ActorSlotWheel *)(uintptr_t)(u32)wheel_addr;
    void *unused_raw = (ActorSlotView *)(uintptr_t)(u32)unused_p2;
    void *actor_raw = (ActorSlotEntity *)(uintptr_t)(u32)actor_addr;

    Ai_Update_0006((s32)ACTOR_SLOT_AI_CLEAR_PARAM);
    dl_cmd = (ActorSlotRdpCommand *)(uintptr_t)gBootState_0044;
    gBootState_0044 += (u32)sizeof(ActorSlotRdpCommand);
    dl_cmd->word0 = ACTOR_SLOT_RDP_OTHERMODE_H_CMD;
    dl_cmd->word1 = ACTOR_SLOT_RDP_OTHERMODE_H_ARG;
    ActorState_Update_0021(wheel_raw, unused_raw, actor_raw);
}

void ActorSlot_Update_0102(void *wheel_raw, s32 unused_p2, void *actor_raw) {
    ActorSlotWheel *wheel = wheel_raw;
    Matrix4f rot_mtx;
    Vec3f transformed_pos;
    ActorSlotWheelDrawEntry draw_entries[ACTOR_SLOT_WHEEL_VISIBLE_MAX];
    Vec3f wheel_offset;
    void *table_raw = kRenderTable_0017;
    const ActorSlotItemDesc *const *item_table = table_raw;
    s32 draw_count = 0;
    s32 slot_idx;

    (void)unused_p2;

    if (wheel->active == 0U) {
        return;
    }

    wheel_offset.x = 0.0f;
    wheel_offset.y = ACTOR_SLOT_WHEEL_OFFSET_Y_BASE -
        (ACTOR_SLOT_WHEEL_OFFSET_Y_SCALE - (wheel->open_fade_08 * ACTOR_SLOT_WHEEL_OFFSET_Y_SCALE));
    wheel_offset.z = 0.0f;

    for (slot_idx = 0; slot_idx < ACTOR_SLOT_WHEEL_VISIBLE_MAX; slot_idx++) {
        ActorSlotWheelEntry *entry = &wheel->entries[slot_idx];
        f32 target_scale;

        if (entry->slot_index == -1) {
            continue;
        }

        if (slot_idx == wheel->selected_entry) {
            target_scale = (f32)((f64)ACTOR_SLOT_WHEEL_BASE_SCALE * ACTOR_SLOT_WHEEL_SELECTED_MULT);
        } else {
            target_scale = ACTOR_SLOT_WHEEL_BASE_SCALE;
        }

        entry->scale_14 = Math_Calc_0062(
            entry->scale_14,
            target_scale,
            (f32)((f64)ACTOR_SLOT_WHEEL_BASE_SCALE * ACTOR_SLOT_WHEEL_BLEND_RATE)
        );
        Math_Calc_0020(&rot_mtx);
        Math_Update_0047(&rot_mtx, ActorSlot_F32ToBits(entry->angle_0c));
        Math_Calc_0022(&rot_mtx, &wheel_offset, &transformed_pos);

        draw_entries[draw_count].slot_index = slot_idx;
        draw_entries[draw_count].pos = transformed_pos;
        draw_entries[draw_count].icon_id = (s32)item_table[entry->slot_index]->icon_id_06;
        draw_entries[draw_count].scale_14 = ACTOR_SLOT_DRAW_SCALE_ONE;
        draw_entries[draw_count].scale_18 = ACTOR_SLOT_DRAW_SCALE_ONE;
        draw_count++;
    }

    ActorState_Update_0020(wheel_raw, draw_entries, draw_count, actor_raw);
}
