/*
 * Runtime menu cursor navigation, lifecycle/input update state machine,
 * and multi-pass viewport layout and widget rendering.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/runtime_menu_navigation.h"

static s8 SwarmMenu_GetNavDelta(const SwarmMenuItem *item, u32 nav_dir) {
    switch (nav_dir) {
    case SWARM_MENU_NAV_LEFT:
        return item->nav_left_10;
    case SWARM_MENU_NAV_RIGHT:
        return item->nav_right_11;
    case SWARM_MENU_NAV_UP:
        return item->nav_up_12;
    case SWARM_MENU_NAV_DOWN:
        return item->nav_down_13;
    default:
        return 0;
    }
}

static void SwarmMenu_ExpandRect(SwarmMenuRect *dst, const SwarmMenuRect *src) {
    if (src->min_x < dst->min_x) {
        dst->min_x = src->min_x;
    }
    if (src->max_x > dst->max_x) {
        dst->max_x = src->max_x;
    }
    if (src->min_y < dst->min_y) {
        dst->min_y = src->min_y;
    }
    if (src->max_y > dst->max_y) {
        dst->max_y = src->max_y;
    }
}

static void SwarmMenu_AlignItemBox(
    const SwarmMenuItem *item,
    const SwarmMenuBoxMetrics *raw_metrics,
    const SwarmMenuBoxMetrics *menu_box,
    const SwarmMenuViewport *viewport,
    f32 center_x,
    SwarmMenuBoxMetrics *out_metrics) {
    *out_metrics = *raw_metrics;

    if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_ALIGN_CENTER) != 0U) {
        f32 scaled_width = (f32)raw_metrics->width * raw_metrics->scale_x;
        s32 aligned_min_x = (s32)((f32)out_metrics->bounds.min_x + (center_x - (scaled_width * SWARM_MENU_HALF_SCALE_F)));

        out_metrics->bounds.min_x = aligned_min_x;
        out_metrics->bounds.max_x = (s32)((f32)aligned_min_x + scaled_width);
    } else if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_ALIGN_LEFT) != 0U) {
        f32 scaled_width = (f32)raw_metrics->width * raw_metrics->scale_x;

        out_metrics->bounds.min_x = menu_box->bounds.min_x;
        out_metrics->bounds.max_x = (s32)((f32)menu_box->bounds.min_x + scaled_width);
    } else if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_ALIGN_RIGHT) != 0U) {
        f32 scaled_width = (f32)raw_metrics->width * raw_metrics->scale_x;

        out_metrics->bounds.max_x = menu_box->bounds.max_x;
        out_metrics->bounds.min_x = (s32)((f32)menu_box->bounds.max_x - scaled_width);
    } else {
        out_metrics->bounds.min_x = (s32)((f32)out_metrics->bounds.min_x + viewport->origin_x_294);
        out_metrics->bounds.max_x = (s32)((f32)out_metrics->bounds.max_x + viewport->origin_x_294);
    }
}

void SwarmAi_Get_0118(void *menu_raw, s32 nav_offset) {
    SwarmMenuInstance *menu = menu_raw;
    u32 nav_dir = (u32)nav_offset & 0xFFU;
    s16 prev_index = menu->selected_index_00;
    s8 step_delta = SwarmMenu_GetNavDelta(&menu->items_0c[prev_index], nav_dir);
    s16 next_index = (s16)(menu->selected_index_00 + step_delta);

    menu->selected_index_00 = next_index;

    while (next_index != prev_index) {
        SwarmMenuItem *item;
        s8 return_delta;

        if (menu->selected_index_00 < 0) {
            menu->selected_index_00 = (s16)(menu->item_count_10 - 1);
        } else if (menu->selected_index_00 >= menu->item_count_10) {
            menu->selected_index_00 = 0;
        }

        item = &menu->items_0c[menu->selected_index_00];
        return_delta = (s8)(prev_index - menu->selected_index_00);

        switch (nav_dir) {
        case SWARM_MENU_NAV_LEFT:
            if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_LINK_RIGHT) != 0U) {
                item->nav_right_11 = return_delta;
            }
            break;
        case SWARM_MENU_NAV_RIGHT:
            if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_LINK_LEFT) != 0U) {
                item->nav_left_10 = return_delta;
            }
            break;
        case SWARM_MENU_NAV_UP:
            if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_LINK_DOWN) != 0U) {
                item->nav_down_13 = return_delta;
            }
            break;
        case SWARM_MENU_NAV_DOWN:
            if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_LINK_UP) != 0U) {
                item->nav_up_12 = return_delta;
            }
            break;
        default:
            break;
        }

        if (((item->flags_08 & SWARM_MENU_ITEM_FLAG_FOCUSABLE) == SWARM_MENU_ITEM_FLAG_FOCUSABLE) &&
            (item->def_18->on_action_1c != NULL)) {
            break;
        }

        prev_index = menu->selected_index_00;
        next_index = (s16)(menu->selected_index_00 + SwarmMenu_GetNavDelta(item, nav_dir));
        menu->selected_index_00 = next_index;
    }
}

s32 SwarmAi_Update_0119(void *menu_raw, s32 menu_stack_addr) {
    SwarmMenuInstance *menu = menu_raw;
    void *timing_raw = kCameraTable_0008;
    const SwarmMenuFrameTiming *frame_timing = timing_raw;
    SwarmMenuItem *selected_item;
    f32 delta_time;
    s32 should_close = 0;
    s32 horiz_triggers_action;
    s32 allow_vert_nav;
    s32 trigger_action;
    s32 item_idx;

    if (menu->desc_14->on_update_14 != NULL) {
        should_close = menu->desc_14->on_update_14();
    }

    for (item_idx = 0; item_idx < menu->item_count_10; item_idx++) {
        SwarmMenuItem *item = &menu->items_0c[item_idx];

        if (item->def_18->on_update_18 != NULL) {
            item->def_18->on_update_18(item, menu, menu_stack_addr);
        }
    }

    selected_item = &menu->items_0c[menu->selected_index_00];
    delta_time = frame_timing->delta_time_04;
    menu->elapsed_time_2c += delta_time;
    horiz_triggers_action = ((selected_item->flags_08 & SWARM_MENU_ITEM_FLAG_HORIZ_ACTION) != 0U);

    switch (menu->state_28) {
    case SWARM_MENU_STATE_OPENING:
        menu->fade_progress_34 = 0.0f;
        menu->open_progress_30 = (f32)((f64)menu->open_progress_30 + (f64)delta_time);
        if ((f64)menu->open_progress_30 >= SWARM_MENU_OPEN_DONE_D) {
            menu->open_progress_30 = SWARM_MENU_OPEN_DONE_F;
            menu->state_28 = SWARM_MENU_STATE_FADING_IN;
        }
        break;
    case SWARM_MENU_STATE_FADING_IN:
        menu->fade_progress_34 = (f32)((f64)menu->fade_progress_34 + ((f64)delta_time * SWARM_MENU_FADE_RATE_D));
        if ((f64)menu->fade_progress_34 >= SWARM_MENU_OPEN_DONE_D) {
            menu->fade_progress_34 = SWARM_MENU_OPEN_DONE_F;
            menu->state_28 = SWARM_MENU_STATE_ACTIVE;
        }
        break;
    case SWARM_MENU_STATE_FADING_OUT:
        menu->fade_progress_34 = (f32)((f64)menu->fade_progress_34 - ((f64)delta_time * SWARM_MENU_FADE_RATE_D));
        if ((f64)menu->fade_progress_34 <= SWARM_MENU_PROGRESS_ZERO_D) {
            menu->fade_progress_34 = 0.0f;
            menu->state_28 = SWARM_MENU_STATE_CLOSING;
        }
        break;
    case SWARM_MENU_STATE_CLOSING:
        menu->open_progress_30 = (f32)((f64)menu->open_progress_30 - (f64)delta_time);
        if ((f64)menu->open_progress_30 <= SWARM_MENU_PROGRESS_ZERO_D) {
            menu->open_progress_30 = 0.0f;
            return 1;
        }
        break;
    default:
        break;
    }

    if ((menu->state_28 < 0) || (menu->state_28 >= SWARM_MENU_STATE_FADING_OUT)) {
        return 0;
    }

    if (should_close != 0) {
        menu->state_28 = SWARM_MENU_STATE_CLOSING;
    }

    if ((selected_item->flags_08 & SWARM_MENU_ITEM_FLAG_LOCKED) != 0U) {
        return 0;
    }

    allow_vert_nav = 1;
    if (selected_item->item_type_04 == SWARM_MENU_ITEM_TYPE_SLIDER) {
        u32 held = menu->ctrl_20->latched_buttons_held;

        if ((held & SWARM_MENU_BTN_LEFT) != 0U) {
            allow_vert_nav = 0;
            selected_item->slider_value_1c -= SWARM_MENU_SLIDER_STEP;
            if (selected_item->slider_value_1c < SWARM_MENU_SLIDER_MIN) {
                selected_item->slider_value_1c = SWARM_MENU_SLIDER_MIN;
            }
        } else if ((held & SWARM_MENU_BTN_RIGHT) != 0U) {
            allow_vert_nav = 0;
            selected_item->slider_value_1c += SWARM_MENU_SLIDER_STEP;
            if (selected_item->slider_value_1c > SWARM_MENU_SLIDER_MAX) {
                selected_item->slider_value_1c = SWARM_MENU_SLIDER_MAX;
            }
        }
    }

    if (!horiz_triggers_action) {
        if (CoreCmd_Update_0056(menu->ctrl_20) != 0) {
            SwarmAi_Get_0118(menu, (s32)SWARM_MENU_NAV_LEFT);
        }
        if (CoreCmd_Update_0057(menu->ctrl_20) != 0) {
            SwarmAi_Get_0118(menu, (s32)SWARM_MENU_NAV_RIGHT);
        }
    } else if ((menu->ctrl_20->latched_buttons_held & SWARM_MENU_BTN_HORIZ) != 0U) {
        allow_vert_nav = 0;
    }

    if (allow_vert_nav != 0) {
        if (CoreCmd_Update_0058(menu->ctrl_20) != 0) {
            SwarmAi_Get_0118(menu, (s32)SWARM_MENU_NAV_UP);
        }
        if (CoreCmd_Update_0059(menu->ctrl_20) != 0) {
            SwarmAi_Get_0118(menu, (s32)SWARM_MENU_NAV_DOWN);
        }
    }

    trigger_action = 0;
    if (menu->state_28 == SWARM_MENU_STATE_ACTIVE) {
        if (CoreCmd_Update_0055(menu->ctrl_20) != 0) {
            trigger_action = 1;
        } else if ((CoreCmd_Update_0056(menu->ctrl_20) != 0) && horiz_triggers_action) {
            trigger_action = 1;
        } else if ((CoreCmd_Update_0057(menu->ctrl_20) != 0) && horiz_triggers_action) {
            trigger_action = 1;
        }
    }

    if ((trigger_action == 0) &&
        ((selected_item->flags_08 & SWARM_MENU_ITEM_FLAG_HELD_ACTION) != 0U) &&
        (menu->state_28 == SWARM_MENU_STATE_ACTIVE)) {
        u32 held = menu->ctrl_20->latched_buttons_held;

        if (((held & SWARM_MENU_BTN_CONFIRM_HELD) != 0U) ||
            (((held & SWARM_MENU_BTN_LEFT) != 0U) && horiz_triggers_action) ||
            (((held & SWARM_MENU_BTN_RIGHT) != 0U) && horiz_triggers_action)) {
            trigger_action = 1;
        }
    }

    if (trigger_action != 0) {
        SwarmMenuItemActionFn on_action = selected_item->def_18->on_action_1c;

        if ((on_action == NULL) || (on_action(selected_item, menu, menu_stack_addr) != 0)) {
            menu->state_28 = SWARM_MENU_STATE_FADING_OUT;
        }
    }

    if ((menu->state_28 == SWARM_MENU_STATE_ACTIVE) &&
        (CoreCmd_Update_0054(menu->ctrl_20) != 0)) {
        for (item_idx = 0; item_idx < menu->item_count_10; item_idx++) {
            SwarmMenuItem *item = &menu->items_0c[item_idx];
            SwarmMenuItemDef *item_def = item->def_18;

            if (((item_def->flags_04 & SWARM_MENU_ITEM_DEF_FLAG_BACK) != 0U) &&
                (item_def->on_action_1c != NULL)) {
                if (item_def->on_action_1c(item, menu, menu_stack_addr) != 0) {
                    menu->state_28 = SWARM_MENU_STATE_FADING_OUT;
                }
                return 0;
            }
        }
    }

    return 0;
}

void SwarmAi_Update_0120(void *menu_raw, s32 menu_stack_addr) {
    SwarmMenuInstance *menu = menu_raw;
    s32 viewport_addr = MissionScript_Stub_0032(menu_stack_addr);
    const SwarmMenuViewport *viewport = (const SwarmMenuViewport *)(uintptr_t)(u32)viewport_addr;
    SwarmMenuBoxMetrics menu_box;
    SwarmMenuBoxMetrics item_metrics;
    SwarmMenuBoxMetrics draw_metrics;
    SwarmMenuRect panel_bounds;
    void *ai_slot_raw = kAiTable_0019;
    SwarmMenuWordSlot *ai_slot = ai_slot_raw;
    s32 total_width;
    s32 total_height;
    f32 center_x;
    f32 center_y;
    f32 half_width;
    f32 half_height;
    s32 item_idx;

    menu_box.item_index = 0;
    menu_box.width = 0;
    menu_box.height = 0;
    menu_box.scale_x = 0.0f;
    menu_box.scale_y = 0.0f;
    menu_box.bounds.min_x = SWARM_MENU_BOUND_MIN_INIT;
    menu_box.bounds.max_x = SWARM_MENU_BOUND_MAX_INIT;
    menu_box.bounds.min_y = SWARM_MENU_BOUND_MIN_INIT;
    menu_box.bounds.max_y = SWARM_MENU_BOUND_MAX_INIT;

    item_metrics.item_index = 0;
    item_metrics.width = 0;
    item_metrics.height = 0;
    item_metrics.scale_x = 0.0f;
    item_metrics.scale_y = 0.0f;
    item_metrics.bounds.min_x = 0;
    item_metrics.bounds.max_x = 0;
    item_metrics.bounds.min_y = 0;
    item_metrics.bounds.max_y = 0;

    for (item_idx = 0; item_idx < menu->item_count_10; item_idx++) {
        SwarmMenuItem *item = &menu->items_0c[item_idx];

        if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_VISIBLE) != 0U) {
            if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_NO_BOUNDS) != 0U) {
                item_metrics.bounds.min_x = SWARM_MENU_BOUND_MIN_INIT;
                item_metrics.bounds.max_x = SWARM_MENU_BOUND_MAX_INIT;
                item_metrics.bounds.min_y = SWARM_MENU_BOUND_MIN_INIT;
                item_metrics.bounds.max_y = SWARM_MENU_BOUND_MAX_INIT;
                item_metrics.width = 0;
                item_metrics.height = 0;
            } else {
                SwarmAi_Dispatch_0112(item, &item_metrics);
            }
            SwarmMenu_ExpandRect(&menu_box.bounds, &item_metrics.bounds);
        }
    }

    total_width = menu_box.bounds.max_x - menu_box.bounds.min_x;
    total_height = menu_box.bounds.max_y - menu_box.bounds.min_y;
    menu_box.width = total_width;
    menu_box.height = total_height;

    if ((total_width < 0) || (total_height < 0)) {
        return;
    }

    center_x = viewport->origin_x_294 + (viewport->width_28c * SWARM_MENU_HALF_SCALE_F) + (f32)menu->offset_x_02;
    center_y = viewport->origin_y_298 + (viewport->height_290 * SWARM_MENU_HALF_SCALE_F) + (f32)menu->offset_y_04;
    half_width = (f32)(total_width / 2);
    half_height = (f32)(total_height / 2);

    menu_box.bounds.min_x = (s32)(center_x - half_width);
    menu_box.bounds.max_x = (s32)(center_x + half_width);
    menu_box.bounds.min_y = (s32)(center_y - half_height);
    menu_box.bounds.max_y = (s32)(center_y + half_height);

    item_metrics.width = 0;
    item_metrics.height = 0;
    item_metrics.bounds.min_x = 0;
    item_metrics.bounds.max_x = 0;
    item_metrics.bounds.min_y = 0;
    item_metrics.bounds.max_y = 0;

    panel_bounds.min_x = SWARM_MENU_BOUND_MIN_INIT;
    panel_bounds.max_x = SWARM_MENU_BOUND_MAX_INIT;
    panel_bounds.min_y = SWARM_MENU_BOUND_MIN_INIT;
    panel_bounds.max_y = SWARM_MENU_BOUND_MAX_INIT;

    ai_slot->value = -1;

    for (item_idx = 0; item_idx < menu->item_count_10; item_idx++) {
        SwarmMenuItem *item = &menu->items_0c[item_idx];

        if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_VISIBLE) != 0U) {
            item_metrics.item_index = item_idx;
            SwarmAi_Dispatch_0112(item, &item_metrics);
            SwarmMenu_AlignItemBox(item, &item_metrics, &menu_box, viewport, center_x, &draw_metrics);

            if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_NO_BOUNDS) == 0U) {
                SwarmMenu_ExpandRect(&panel_bounds, &draw_metrics.bounds);
            }
        }
    }

    menu->panel_x_1d8 = (s32)((f32)panel_bounds.min_x - SWARM_MENU_PANEL_MARGIN_F);
    menu->panel_y_1dc = (s32)((f32)panel_bounds.min_y - SWARM_MENU_PANEL_MARGIN_F);
    menu->panel_width_1e0 = (s32)((f32)(panel_bounds.max_x - panel_bounds.min_x) + SWARM_MENU_PANEL_MARGIN_F);
    menu->panel_height_1e4 = (s32)((f32)(panel_bounds.max_y - panel_bounds.min_y) + SWARM_MENU_PANEL_MARGIN_F);

    for (item_idx = 0; item_idx < menu->item_count_10; item_idx++) {
        SwarmMenuItem *item = &menu->items_0c[item_idx];

        if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_VISIBLE) != 0U) {
            item_metrics.item_index = item_idx;
            SwarmAi_Dispatch_0112(item, &item_metrics);
            SwarmMenu_AlignItemBox(item, &item_metrics, &menu_box, viewport, center_x, &draw_metrics);

            if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_VISIBLE) != 0U) {
                if ((item->flags_08 & SWARM_MENU_ITEM_FLAG_NO_BOUNDS) == 0U) {
                    SwarmMenu_ExpandRect(&panel_bounds, &draw_metrics.bounds);
                }

                if (item->def_18->on_draw_14 != NULL) {
                    item->def_18->on_draw_14(item, &draw_metrics, &menu_box, menu);
                }
            }
        }
    }
}
