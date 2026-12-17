/* Actor dynamic headlamp light updates and HUD weapon-selector wheel layout, input, and rendering. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/headlamp_weapon_wheel.h"

static s32 ActorState_FloatBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void ActorState_ReleaseLightNode(ActorStateLightNode **slot) {
    if (*slot != NULL) {
        Anim_Update_0054((s32)(uintptr_t)&gAnimState_0046, *slot);
        *slot = NULL;
    }
}

static void ActorState_UpdateLightNode(ActorStateEntity *actor,
                                       ActorStateLightNode **slot,
                                       const void *light_desc,
                                       f32 forward_offset) {
    ActorStateLightNode *node = *slot;
    Vec3f world_pos;
    f32 pose_height;

    if (node == NULL) {
        s32 node_addr = Anim_Update_0053((s32)(uintptr_t)&gAnimState_0046,
                                         (s32)(uintptr_t)light_desc);

        node = (ActorStateLightNode *)(uintptr_t)(u32)node_addr;
        if (node == NULL) {
            return;
        }
    }

    *slot = node;
    RenderMesh_Update_0057(&world_pos, actor, 0, 0, ActorState_FloatBits(forward_offset));
    Math_Calc_0006(&world_pos, &world_pos, &actor->pos);

    node->active_16 = 1;
    node->pos_x_10 = (s16)(s32)world_pos.x;
    pose_height = AnimPose_Dispatch_0119(actor);
    node->pos_y_12 = (s16)(s32)((f64)world_pos.y + ((f64)pose_height * ACTOR_STATE_LIGHT_HEIGHT_HALF));
    node->intensity_0c = ACTOR_STATE_LIGHT_INTENSITY_ONE;
    node->pos_z_14 = (s16)(s32)world_pos.z;
}

static s32 ActorState_CollectEligibleSlots(const ActorStateEntity *actor, s32 *eligible_flags) {
    void *table_raw = kRenderTable_0017;
    const ActorStateItemDesc *const *item_table = table_raw;
    s32 eligible_count = 0;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < ACTOR_STATE_WHEEL_ITEM_COUNT; slot_idx++) {
        s32 is_eligible = 0;

        if (actor->owned_slots[slot_idx] != 0) {
            const ActorStateItemDesc *desc = item_table[slot_idx];
            u32 mode_mask = ((actor->flags_400 & ACTOR_STATE_ENTITY_ALT_MODE_FLAG) != 0U)
                                ? ACTOR_STATE_DESC_FLAG_ALT
                                : ACTOR_STATE_DESC_FLAG_NORMAL;

            if ((desc->flags_14 & mode_mask) != 0U) {
                s16 linked_slot = desc->linked_slot_0c;

                if ((actor->owned_slots[linked_slot] == 0) || (slot_idx >= (s32)linked_slot)) {
                    is_eligible = ((u32)slot_idx < ACTOR_STATE_WHEEL_PRIMARY_LIMIT) ? 1 : 0;
                }
            }
        }

        eligible_flags[slot_idx] = is_eligible;
        if (is_eligible != 0) {
            eligible_count++;
        }
    }

    return eligible_count;
}

static void ActorState_StepWheelFadeOut(ActorStateWheel *wheel,
                                        const ActorStateFrameTiming *timing) {
    f32 next_fade = (f32)((f64)wheel->fade_08 - ((f64)timing->frame_step * ACTOR_STATE_WHEEL_FADE_RATE));

    wheel->fade_08 = next_fade;
    if ((f64)next_fade <= ACTOR_STATE_WHEEL_FADE_MIN) {
        wheel->fade_08 = 0.0f;
        wheel->active = ACTOR_STATE_WHEEL_STATE_CLOSED;
    }
}

void ActorState_Update_0019(void *actor_raw) {
    ActorStateEntity *actor = actor_raw;

    ActorState_ReleaseLightNode(&actor->light_node_644);

    if (actor->light_timer_638 != 0.0f) {
        f32 timer;

        ActorState_UpdateLightNode(actor,
                                   &actor->light_node_63c,
                                   kActorTable_0007,
                                   ACTOR_STATE_LIGHT_NEAR_Z);
        ActorState_UpdateLightNode(actor,
                                   &actor->light_node_640,
                                   kActorTable_0008,
                                   ACTOR_STATE_LIGHT_FAR_Z);

        timer = actor->light_timer_638;
        if (timer < ACTOR_STATE_LIGHT_FLICKER_WARN) {
            s16 active_flag = 1;

            if (timer < ACTOR_STATE_LIGHT_FLICKER_CRIT) {
                active_flag = ((Math_Update_0056() % ACTOR_STATE_LIGHT_FLICKER_MOD) <
                               ACTOR_STATE_LIGHT_CRIT_CHANCE)
                                  ? 0
                                  : 1;
            } else if ((Math_Update_0056() % ACTOR_STATE_LIGHT_FLICKER_MOD) <
                       ACTOR_STATE_LIGHT_WARN_CHANCE) {
                active_flag = 0;
            }

            if (actor->light_node_63c != NULL) {
                actor->light_node_63c->active_16 = active_flag;
            }
            if (actor->light_node_640 != NULL) {
                actor->light_node_640->active_16 = active_flag;
            }
        }
    } else {
        ActorState_ReleaseLightNode(&actor->light_node_63c);
        ActorState_ReleaseLightNode(&actor->light_node_640);
    }
}

void ActorState_Update_0020(void *wheel_raw, void *entries_raw, s32 entry_count, void *actor_raw) {
    ActorStateWheel *wheel = wheel_raw;
    ActorStateWheelDrawEntry *entries = entries_raw;
    ActorStateEntity *actor = actor_raw;
    void *screen_w_raw = kAnimTable_0016;
    const ActorStateIntGlobal *screen_w = screen_w_raw;
    void *screen_h_raw = kAnimTable_0017;
    const ActorStateIntGlobal *screen_h = screen_h_raw;
    s32 alpha_raw;
    f32 alpha_base;
    f32 master_alpha;
    s32 idx;

    Anim_Update_0031(entries_raw,
                     entry_count,
                     (s32)sizeof(ActorStateWheelDrawEntry),
                     PlayerMove_Calc_0064,
                     PlayerMove_Get_0063);

    alpha_raw = (s32)gActorState_0084[0] + ACTOR_STATE_ALPHA_BIAS;
    alpha_base = (alpha_raw < ACTOR_STATE_ALPHA_LIMIT) ? (f32)alpha_raw : ACTOR_STATE_ALPHA_MAX_F;
    master_alpha = wheel->fade_08 * alpha_base;

    for (idx = 0; idx < entry_count; idx++) {
        ActorStateWheelDrawEntry *draw = &entries[idx];
        const ActorStateViewport *viewport = &actor->camera_574->viewport_28c;
        f32 half_height = (f32)(s32)(viewport->height * ACTOR_STATE_HALF_F);
        f32 center_y = viewport->origin_y + half_height;
        f32 draw_x = viewport->origin_x +
                     (viewport->width * ACTOR_STATE_WHEEL_X_SLIDE_MULT * wheel->fade_08);
        f32 draw_y = (f32)((f64)center_y +
                           ((f64)draw->pos.y * ACTOR_STATE_WHEEL_Y_SPAN_MULT * (f64)viewport->height));
        f32 scale_x = viewport->width / (f32)screen_w->value;
        f32 scale_y = viewport->height / (f32)screen_h->value;
        f32 alpha_factor = 0.0f;
        f32 size_mult;
        s32 sprite_w = 0;
        s32 sprite_h = 0;
        s32 color_r;
        s32 color_g;
        s32 color_b;
        u32 alpha_u8;
        ActorStateRdpCommand *dl_cmd;
        f32 entry_scale;
        s16 pos_x;
        s16 pos_y;

        if (draw->pos.z >= 0.0f) {
            f32 dist_y = draw_y - center_y;
            f32 norm_factor;

            if (dist_y < 0.0f) {
                dist_y = -dist_y;
            }
            norm_factor = ACTOR_STATE_ONE_F - (dist_y / half_height);
            if (norm_factor >= 0.0f) {
                alpha_factor = norm_factor;
            }
        }

        size_mult = (f32)(((f64)alpha_factor * ACTOR_STATE_WHEEL_SIZE_SCALE) +
                          ACTOR_STATE_WHEEL_SIZE_BASE);
        scale_x *= size_mult;
        scale_y *= size_mult;

        Ai_Update_0025(draw->icon_id, 0, &sprite_w, &sprite_h);
        if (sprite_w == 0) {
            continue;
        }

        if (wheel->selected_entry == draw->slot_index) {
            s32 pulse = (s32)((cosf(wheel->pulse_phase_14) * ACTOR_STATE_WHEEL_PULSE_AMP) +
                              ACTOR_STATE_WHEEL_PULSE_BASE);

            alpha_factor = ACTOR_STATE_ONE_F;
            color_r = pulse;
            color_g = pulse;
            color_b = pulse;
        } else {
            const ActorStateWheelEntry *wheel_entry = &wheel->entries[draw->slot_index];

            if (actor->owned_slots[wheel_entry->slot_index] == 0) {
                color_r = ACTOR_STATE_WHEEL_UNOWNED_RGB;
                color_g = ACTOR_STATE_WHEEL_UNOWNED_RGB;
                color_b = ACTOR_STATE_WHEEL_UNOWNED_RGB;
                alpha_factor *= ACTOR_STATE_WHEEL_UNOWNED_ALPHA;
            } else if (wheel_entry->available != 0) {
                color_r = ACTOR_STATE_WHEEL_AVAIL_RGB;
                color_g = ACTOR_STATE_WHEEL_AVAIL_RGB;
                color_b = ACTOR_STATE_WHEEL_AVAIL_RGB;
            } else {
                color_r = ACTOR_STATE_WHEEL_UNAVAIL_RGB;
                color_g = ACTOR_STATE_WHEEL_UNAVAIL_RGB;
                color_b = ACTOR_STATE_WHEEL_UNAVAIL_RGB;
                alpha_factor *= ACTOR_STATE_WHEEL_UNAVAIL_ALPHA;
            }
        }

        dl_cmd = (ActorStateRdpCommand *)(uintptr_t)gBootState_0044;
        gBootState_0044 += (u32)sizeof(ActorStateRdpCommand);
        dl_cmd->word0 = ACTOR_STATE_RDP_SETENVCOLOR_CMD;
        alpha_u8 = (u32)(alpha_factor * master_alpha) & 0xFFU;
        dl_cmd->word1 = (((u32)color_r) << 24) |
                        (((u32)color_g & 0xFFU) << 16) |
                        (((u32)color_b & 0xFFU) << 8) |
                        alpha_u8;

        entry_scale = draw->scale_18;
        pos_x = (s16)(s32)(draw_x - ((f32)sprite_w * entry_scale * scale_x * ACTOR_STATE_HALF_F));
        pos_y = (s16)(s32)(draw_y - ((f32)sprite_h * entry_scale * scale_y * ACTOR_STATE_HALF_F));
        Ai_Update_0034(draw->icon_id,
                       0,
                       pos_x,
                       pos_y,
                       scale_x * entry_scale,
                       scale_y * entry_scale,
                       1);
    }
}

void ActorState_Update_0021(void *wheel_raw, void *unused_p2, void *actor_raw) {
    ActorStateWheel *wheel = wheel_raw;
    Matrix4f rot_mtx;
    Vec3f transformed_pos;
    Vec3f wheel_offset;
    ActorStateWheelDrawEntry draw_entries[ACTOR_STATE_WHEEL_ITEM_COUNT];
    void *table_raw = kRenderTable_0017;
    const ActorStateItemDesc *const *item_table = table_raw;
    s32 draw_count = 0;
    s32 slot_idx;

    (void)unused_p2;

    if (wheel->active == ACTOR_STATE_WHEEL_STATE_CLOSED) {
        return;
    }

    for (slot_idx = 0; slot_idx < wheel->entry_count; slot_idx++) {
        ActorStateWheelEntry *entry = &wheel->entries[slot_idx];
        f32 target_scale;

        if (slot_idx == wheel->selected_entry) {
            target_scale = (f32)((f64)ACTOR_STATE_WHEEL_BASE_SCALE * ACTOR_STATE_WHEEL_SELECTED_MULT);
        } else {
            entry->highlight_decay_10 = Math_Calc_0062(entry->highlight_decay_10, 0.0f, ACTOR_STATE_WHEEL_DECAY_RATE);
            target_scale = ACTOR_STATE_WHEEL_BASE_SCALE;
        }

        entry->scale_14 = Math_Calc_0062(
            entry->scale_14,
            target_scale,
            (f32)((f64)ACTOR_STATE_WHEEL_BASE_SCALE * ACTOR_STATE_WHEEL_BLEND_RATE)
        );

        wheel_offset.x = 0.0f;
        wheel_offset.y = 0.0f;
        wheel_offset.z = ACTOR_STATE_WHEEL_RADIUS_Z;
        Math_Calc_0020(&rot_mtx);
        Math_Update_0043(&rot_mtx, ActorState_FloatBits(wheel->angle_0c - entry->angle_0c));
        Math_Calc_0022(&rot_mtx, &wheel_offset, &transformed_pos);

        draw_entries[draw_count].slot_index = slot_idx;
        draw_entries[draw_count].pos = transformed_pos;
        draw_entries[draw_count].icon_id = (s32)item_table[entry->slot_index]->icon_id_06;
        draw_entries[draw_count].scale_14 = 0.0f;
        draw_entries[draw_count].scale_18 = ACTOR_STATE_ONE_F;
        draw_count++;
    }

    ActorState_Update_0020(wheel_raw, draw_entries, draw_count, actor_raw);
}

void ActorState_Update_0022(void *wheel_raw, void *actor_raw) {
    ActorStateWheel *wheel = wheel_raw;
    ActorStateEntity *actor = actor_raw;
    void *table_raw = kRenderTable_0017;
    const ActorStateItemDesc *const *item_table = table_raw;
    void *timing_raw = kCameraTable_0008;
    const ActorStateFrameTiming *timing = timing_raw;
    u32 input_mask = 0U;

    if ((u32)(wheel->active - 1U) < 2U) {
        s32 idx;

        for (idx = 0; idx < wheel->entry_count; idx++) {
            s32 slot_id = wheel->entries[idx].slot_index;

            if (ActorSlot_Update_0058(actor_raw, slot_id) == 0) {
                wheel->entries[idx].available = 0;
            } else {
                wheel->entries[idx].available = 1;
            }
            if (PlayerMove_Stub_0094((u32)slot_id) != 0) {
                wheel->entries[idx].available = 1;
            }
        }
    }

    if ((ActorSlot_Get_0091(actor_raw) == 0) &&
        ((actor->flags_66c & ACTOR_STATE_ENTITY_FLAG_WHEEL_LOCK) != 0U)) {
        ActorStateInput *input = actor->input_658;
        s8 stick_x = input->stick_x_c2;
        s8 stick_y = input->stick_y_c3;
        f32 abs_x = (stick_x < 0) ? (f32)(-(s32)stick_x) : (f32)stick_x;
        f32 abs_y = (stick_y < 0) ? (f32)(-(s32)stick_y) : (f32)stick_y;

        actor->wheel_hold_timer_c74 = ACTOR_STATE_INPUT_HOLD_TIMER;

        if ((input->flags_c4 & ACTOR_STATE_INPUT_LATCH_FLAG) == 0U) {
            if (abs_x < abs_y) {
                if (stick_y >= ACTOR_STATE_STICK_HI_THRESH) {
                    input_mask = ACTOR_STATE_DIR_MASK_UP;
                } else if (stick_y < ACTOR_STATE_STICK_LO_THRESH) {
                    input_mask = ACTOR_STATE_DIR_MASK_DOWN;
                }
            } else {
                if (stick_x >= ACTOR_STATE_STICK_HI_THRESH) {
                    input_mask = ACTOR_STATE_DIR_MASK_RIGHT;
                } else if (stick_x < ACTOR_STATE_STICK_LO_THRESH) {
                    input_mask = ACTOR_STATE_DIR_MASK_LEFT;
                }
            }
        } else if ((abs_x < ACTOR_STATE_STICK_DEADZONE_F) &&
                   (abs_y < ACTOR_STATE_STICK_DEADZONE_F)) {
            input->flags_c4 &= (u16)(~ACTOR_STATE_INPUT_LATCH_FLAG);
        }
    }

    if (((wheel->active == ACTOR_STATE_WHEEL_STATE_CLOSED) && (input_mask != 0U)) ||
        ((ActorSlot_Get_0104(wheel_raw, actor_raw) != 0) &&
         (wheel->active != ACTOR_STATE_WHEEL_STATE_CLOSED)) ||
        ((wheel->selected_entry != -1) &&
         (wheel->entries[wheel->selected_entry].slot_index != (s32)actor->equipped_slot_71c))) {
        ActorState_Update_0026(wheel_raw, actor_raw);
    }

    if (input_mask != 0U) {
        s32 remaining = wheel->entry_count;

        actor->input_658->flags_c4 |= ACTOR_STATE_INPUT_LATCH_FLAG;
        if (remaining > 0) {
            s32 count = remaining;

            while (remaining > 0) {
                const ActorStateWheelEntry *sel;

                wheel->selected_entry++;
                if (wheel->selected_entry >= count) {
                    wheel->selected_entry = 0;
                }
                sel = &wheel->entries[wheel->selected_entry];
                if ((sel->available != 0) &&
                    ((item_table[sel->slot_index]->flags_14 & input_mask) != 0U)) {
                    break;
                }
                remaining--;
            }
        }

        actor->equipped_slot_71c = (s16)wheel->entries[wheel->selected_entry].slot_index;
        wheel->spin_dir_10 = -1;
        wheel->timer_04 = ACTOR_STATE_WHEEL_OPEN_TIMER_F;
        if ((wheel->active == ACTOR_STATE_WHEEL_STATE_CLOSED) ||
            (wheel->active == ACTOR_STATE_WHEEL_STATE_CLOSING)) {
            wheel->active = ACTOR_STATE_WHEEL_STATE_OPENING;
        }
    }

    if (wheel->active != ACTOR_STATE_WHEEL_STATE_CLOSED) {
        f32 cur_angle = wheel->angle_0c;
        f32 target_angle = wheel->entries[wheel->selected_entry].angle_0c;
        s32 spin_dir = wheel->spin_dir_10;
        f32 delta;
        f32 step;
        f32 abs_step;

        Math_Calc_0051(&cur_angle);
        Math_Calc_0051(&target_angle);

        if (spin_dir > 0) {
            if (target_angle < cur_angle) {
                target_angle += ACTOR_STATE_TWO_PI_F;
            }
        } else if (cur_angle < target_angle) {
            target_angle -= ACTOR_STATE_TWO_PI_F;
        }

        delta = target_angle - cur_angle;
        step = delta * ACTOR_STATE_WHEEL_SPIN_RATE * timing->frame_step;
        abs_step = (step < 0.0f) ? -step : step;
        if (delta < 0.0f) {
            if (-delta < abs_step) {
                step = delta;
            }
        } else if (delta < abs_step) {
            step = delta;
        }
        wheel->angle_0c += step;
    }
}

void ActorState_Update_0023(void *wheel_raw, void *actor_raw, s32 unused_p3) {
    ActorStateWheel *wheel = wheel_raw;
    ActorStateEntity *actor = actor_raw;
    void *pause_raw = gActorState_0083;
    const ActorStateIntGlobal *pause_state = pause_raw;
    void *timing_raw = kCameraTable_0008;
    const ActorStateFrameTiming *timing = timing_raw;

    (void)unused_p3;

    if (((actor->flags_624 & ACTOR_STATE_ENTITY_FLAG_WHEEL_LOCK) != 0U) ||
        (actor->desc_570->wheel_blocked_40 != 0U) ||
        (SwarmContext_GetActiveMode() != 0U)) {
        return;
    }

    if ((pause_state->value != 0) && (wheel->active != ACTOR_STATE_WHEEL_STATE_CLOSED)) {
        ActorSlot_Get_0107(wheel_raw);
        return;
    }

    ActorState_Update_0022(wheel_raw, actor_raw);

    if (actor->equipped_slot_71c != actor->weapon_id_5c0) {
        if (actor->fx_node_c7c != NULL) {
            ActorFx_Stub_0098(actor->fx_node_c7c, 0);
            actor->fx_node_c7c = NULL;
        }
    }

    switch (wheel->active) {
    case ACTOR_STATE_WHEEL_STATE_OPENING: {
        f32 next_fade = (f32)((f64)wheel->fade_08 +
                              ((f64)timing->frame_step * ACTOR_STATE_WHEEL_FADE_RATE));

        wheel->fade_08 = next_fade;
        if ((f64)next_fade >= ACTOR_STATE_WHEEL_FADE_MAX) {
            wheel->active = ACTOR_STATE_WHEEL_STATE_OPEN;
            wheel->fade_08 = ACTOR_STATE_ONE_F;
        }
        break;
    }
    case ACTOR_STATE_WHEEL_STATE_OPEN:
        if (ActorSlot_Calc_0103(wheel_raw) != 0) {
            wheel->active = ACTOR_STATE_WHEEL_STATE_CLOSING;
            actor->aim_suppress_c80 = 0;
            ActorState_StepWheelFadeOut(wheel, timing);
        }
        break;
    case ACTOR_STATE_WHEEL_STATE_CLOSING:
        ActorState_StepWheelFadeOut(wheel, timing);
        break;
    default:
        break;
    }

    if (wheel->active == ACTOR_STATE_WHEEL_STATE_CLOSED) {
        actor->aim_suppress_c80 = 0;
        return;
    }

    wheel->pulse_phase_14 += timing->frame_step * ACTOR_STATE_WHEEL_PULSE_SPEED;
}

void ActorState_Update_0024(void *wheel_raw,
                            s32 repeat_count,
                            void *eligible_flags_raw,
                            s32 eligible_count,
                            void *actor_raw) {
    ActorStateWheel *wheel = wheel_raw;
    const s32 *eligible_flags = eligible_flags_raw;
    ActorStateEntity *actor = actor_raw;
    void *table_raw = kRenderTable_0017;
    ActorStateItemDesc *const *item_table = table_raw;
    s32 total_entries = eligible_count * repeat_count;
    s32 entry_idx;
    s32 rep;

    wheel->entry_count = 0;

    for (entry_idx = 0; entry_idx < total_entries; entry_idx++) {
        f64 angle_deg = (f64)entry_idx * (ACTOR_STATE_FULL_CIRCLE_DEG / (f64)(f32)total_entries);
        f64 angle_rad = angle_deg * ACTOR_STATE_DEG_TO_RAD;

        wheel->entries[entry_idx].highlight_decay_10 = 0.0f;
        wheel->entries[entry_idx].scale_14 = ACTOR_STATE_WHEEL_BASE_SCALE;
        wheel->entries[entry_idx].angle_0c = (f32)(-angle_rad);
    }

    entry_idx = 0;
    for (rep = 0; rep < repeat_count; rep++) {
        s32 slot_id;

        for (slot_id = 0; slot_id < ACTOR_STATE_WHEEL_ITEM_COUNT; slot_id++) {
            if (eligible_flags[slot_id] != 0) {
                ActorStateItemDesc *desc = item_table[slot_id];
                s32 is_available = 0;

                if (((ActorSlot_Update_0058(actor_raw, slot_id) != 0) ||
                     (PlayerMove_Stub_0094((u32)slot_id) != 0)) &&
                    (actor->owned_slots[slot_id] != 0)) {
                    is_available = 1;
                }

                wheel->entries[entry_idx].slot_index = slot_id;
                wheel->entries[entry_idx].item_desc = desc;
                wheel->entries[entry_idx].available = is_available;

                if ((wheel->selected_entry == -1) && (slot_id == (s32)actor->equipped_slot_71c)) {
                    wheel->selected_entry = entry_idx;
                    wheel->angle_0c = wheel->entries[entry_idx].angle_0c;
                }

                entry_idx++;
                wheel->entry_count++;
            }
        }
    }
}

void ActorState_Update_0025(void *wheel_raw, s32 step_dir, void *actor_raw) {
    ActorStateWheel *wheel = wheel_raw;
    ActorStateEntity *actor = actor_raw;
    s32 eligible_flags[ACTOR_STATE_WHEEL_ITEM_COUNT];
    s32 range_count = (gActorState_0081 - gActorState_0080) + 1;
    s32 eligible_count = ActorState_CollectEligibleSlots(actor, eligible_flags);
    s32 repeat_count = range_count / eligible_count;

    if (repeat_count < 2) {
        repeat_count = 1;
        if ((f64)eligible_count < ((f64)range_count * ACTOR_STATE_REPEAT_RATIO)) {
            repeat_count = 2;
        }
    }

    ActorState_Update_0024(wheel_raw, repeat_count, eligible_flags, eligible_count, actor_raw);

    wheel->timer_04 = ACTOR_STATE_WHEEL_OPEN_TIMER_F;
    if ((wheel->active == ACTOR_STATE_WHEEL_STATE_CLOSED) ||
        (wheel->active == ACTOR_STATE_WHEEL_STATE_CLOSING)) {
        wheel->active = ACTOR_STATE_WHEEL_STATE_OPENING;
    }

    wheel->spin_dir_10 = -step_dir;
    wheel->pulse_phase_14 = 0.0f;

    while (wheel->entries[wheel->selected_entry].slot_index != (s32)actor->equipped_slot_71c) {
        s32 next_entry = wheel->selected_entry + step_dir;

        wheel->selected_entry = next_entry;
        if (next_entry < 0) {
            wheel->selected_entry = wheel->entry_count - 1;
        } else if (next_entry >= wheel->entry_count) {
            wheel->selected_entry = 0;
        }
    }
}

void ActorState_Update_0026(void *wheel_raw, void *actor_raw) {
    ActorStateEntity *actor = actor_raw;
    s32 eligible_flags[ACTOR_STATE_WHEEL_ITEM_COUNT];
    s32 eligible_count = ActorState_CollectEligibleSlots(actor, eligible_flags);

    ActorState_Update_0024(wheel_raw, 1, eligible_flags, eligible_count, actor_raw);
}
