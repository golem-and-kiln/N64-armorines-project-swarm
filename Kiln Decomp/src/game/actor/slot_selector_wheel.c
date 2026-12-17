/* Actor slot selector wheel management, item slot filtering, and slot state command callbacks. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/slot_selector_wheel.h"

static u32 ActorSlot_GetModeMask(const ActorSlotEntityState *entity) {
    if ((entity->flags_400 & ACTOR_SLOT_ENTITY_ALT_MODE_FLAG) != 0U) {
        return ACTOR_SLOT_DESC_FLAG_ALT;
    }
    return ACTOR_SLOT_DESC_FLAG_NORMAL;
}

static void ActorSlot_AdjustFirstEntityStat(const ActorSlotCommand *cmd, s32 subtract) {
    if ((cmd->flags_0e & ACTOR_SLOT_CMD_FLAG_ENABLED) != 0U) {
        void *render_state_raw = gRenderState_0108;
        const SwarmEntitySlot *entity_slot = render_state_raw;
        ActorSlotEntityState *first_entity = SwarmEntitySlot_GetFirstEntity(entity_slot);
        s32 delta = (s32)((f32)cmd->amount_0c * ACTOR_SLOT_CMD_SCALE);

        if (subtract != 0) {
            delta = -delta;
        }
        first_entity->stat_counter_584 = (u16)((s32)first_entity->stat_counter_584 + delta);
    }
}

static void ActorSlot_TriggerSlotRefresh(void) {
    void *world_raw = gWorldState_0093;
    const ActorSlotWorldSession *session = world_raw;
    void *render_state_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = render_state_raw;
    const ActorSlotEntityState *first_entity = NULL;

    if (session->session_flag_19 == 0U) {
        first_entity = SwarmEntitySlot_GetFirstEntity(entity_slot);
    }
    if (session->session_flag_19 != 0U || first_entity->health_57c > 0) {
        ActorSlot_Update_0044(gRenderState_0108);
    }
}

s32 ActorSlot_Calc_0103(void *wheel_raw) {
    ActorSlotWheel *wheel = wheel_raw;
    void *timing_raw = kCameraTable_0008;
    const ActorSlotFrameTiming *timing = timing_raw;
    f32 remaining = wheel->timer - timing->frame_step;

    wheel->timer = remaining;
    if (remaining <= 0.0f) {
        return 1;
    }
    return 0;
}

s32 ActorSlot_Get_0104(void *wheel_raw, void *entity_raw) {
    const ActorSlotWheel *wheel = wheel_raw;
    const ActorSlotEntityState *entity = entity_raw;
    void *table_raw = kRenderTable_0017;
    const ActorSlotItemDesc *const *item_table = table_raw;
    s32 slot_index;

    for (slot_index = 0; slot_index < ACTOR_SLOT_ITEM_COUNT; slot_index++) {
        u32 mode_mask;
        s32 entry_index;
        s32 found = 0;

        if (entity->owned_slots[slot_index] == 0) {
            continue;
        }

        mode_mask = ActorSlot_GetModeMask(entity);
        if ((item_table[slot_index]->flags_14 & mode_mask) == 0U) {
            continue;
        }

        for (entry_index = 0; entry_index < wheel->entry_count; entry_index++) {
            if (wheel->entries[entry_index].slot_index == slot_index) {
                found = 1;
                break;
            }
        }

        if (found == 0) {
            return 1;
        }
    }

    return 0;
}

s32 ActorSlot_Get_0105(void *entity_raw, void *out_flags_raw) {
    const ActorSlotEntityState *entity = entity_raw;
    s32 *out_flags = out_flags_raw;
    void *table_raw = kRenderTable_0017;
    const ActorSlotItemDesc *const *item_table = table_raw;
    s32 eligible_count = 0;
    s32 slot_index;

    for (slot_index = 0; slot_index < ACTOR_SLOT_ITEM_COUNT; slot_index++) {
        s32 is_eligible = 0;

        if (entity->owned_slots[slot_index] != 0) {
            const ActorSlotItemDesc *desc = item_table[slot_index];
            u32 mode_mask = ActorSlot_GetModeMask(entity);

            if ((desc->flags_14 & mode_mask) != 0U) {
                s16 linked_slot = desc->linked_slot;

                if (entity->owned_slots[linked_slot] == 0 || slot_index >= linked_slot) {
                    is_eligible = (slot_index < ACTOR_SLOT_WHEEL_PRIMARY_LIMIT) ? 1 : 0;
                }
            }
        }

        out_flags[slot_index] = is_eligible;
        if (is_eligible != 0) {
            eligible_count++;
        }
    }

    return eligible_count;
}

void ActorSlot_Update_0106(void *wheel_raw, s32 slot_index, s32 entry_index, void *entity_raw) {
    ActorSlotWheel *wheel = wheel_raw;
    const ActorSlotEntityState *entity = entity_raw;
    void *table_raw = kRenderTable_0017;
    ActorSlotItemDesc *const *item_table = table_raw;
    ActorSlotItemDesc *desc = item_table[slot_index];
    ActorSlotWheelEntry *entry = &wheel->entries[entry_index];
    s32 is_available = 0;

    if ((ActorSlot_Update_0058(entity_raw, slot_index) != 0 ||
         PlayerMove_Stub_0094((u32)slot_index) != 0) &&
        entity->owned_slots[slot_index] != 0) {
        is_available = 1;
    }

    entry->slot_index = slot_index;
    entry->item_desc = desc;
    entry->available = is_available;

    if (wheel->selected_entry == -1 && slot_index == entity->equipped_slot_71c) {
        wheel->selected_entry = entry_index;
        wheel->selected_value_0c = entry->weight_0c;
    }

    wheel->entry_count += 1;
}

void ActorSlot_Get_0107(void *wheel_raw) {
    ActorSlotWheel *wheel = wheel_raw;

    wheel->active = 0U;
    wheel->timer = 0.0f;
    wheel->selected_entry = -1;
    wheel->open_fade_08 = 0.0f;
}

void ActorSlot_Update_0108(void *command_raw) {
    const ActorSlotCommand *cmd = command_raw;

    ActorSlot_AdjustFirstEntityStat(cmd, 0);
}

void ActorSlot_Update_0109(void *command_raw) {
    const ActorSlotCommand *cmd = command_raw;

    ActorSlot_AdjustFirstEntityStat(cmd, 1);
}

void ActorSlot_Get_0110(void *command_raw) {
    const ActorSlotCommand *cmd = command_raw;

    gActorState_0090[cmd->target_index_06] = (u8)ACTOR_SLOT_STATE_VALUE_2;
}

void ActorSlot_Get_0111(void *command_raw) {
    const ActorSlotCommand *cmd = command_raw;

    gActorState_0090[cmd->target_index_06] = (u8)ACTOR_SLOT_STATE_VALUE_1;
}

void ActorSlot_Update_0112(void) {
    ActorSlot_TriggerSlotRefresh();
}

void ActorSlot_Update_0113(void *unused_actor, void *unused_pose, void *command_raw) {
    const ActorSlotCommand *cmd = command_raw;

    (void)unused_actor;
    (void)unused_pose;
    ActorSlot_AdjustFirstEntityStat(cmd, 0);
}

void ActorSlot_Update_0114(void *unused_actor, void *unused_pose, void *command_raw) {
    const ActorSlotCommand *cmd = command_raw;

    (void)unused_actor;
    (void)unused_pose;
    ActorSlot_AdjustFirstEntityStat(cmd, 1);
}

void ActorSlot_Get_0115(void *unused_actor, void *unused_pose, void *command_raw) {
    const ActorSlotCommand *cmd = command_raw;

    (void)unused_actor;
    (void)unused_pose;
    gActorState_0090[cmd->target_index_06] = (u8)ACTOR_SLOT_STATE_VALUE_2;
}

void ActorSlot_Get_0116(void *unused_actor, void *unused_pose, void *command_raw) {
    const ActorSlotCommand *cmd = command_raw;

    (void)unused_actor;
    (void)unused_pose;
    gActorState_0090[cmd->target_index_06] = (u8)ACTOR_SLOT_STATE_VALUE_1;
}

void ActorSlot_Update_0117(void) {
    ActorSlot_TriggerSlotRefresh();
}

void ActorSlot_Update_0118(void *command_raw, s32 subtract) {
    const ActorSlotCommand *cmd = command_raw;

    ActorSlot_AdjustFirstEntityStat(cmd, subtract);
}
