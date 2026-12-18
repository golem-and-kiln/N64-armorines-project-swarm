/* Camera viewport border rendering, overlay text queueing/fading/drawing, and lens flare setup. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "camera/viewport_border_lens_flare.h"

static void Camera_EmitRdpCmd(u32 w0, u32 w1) {
    CameraRdpCommand *cmd = (CameraRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static u32 Camera_PackFillRectCoords(u32 x_coord, u32 y_coord, u32 opcode) {
    return opcode | ((x_coord & 0x3FFU) << 14) | ((y_coord & 0x3FFU) << 2);
}

static void Camera_RetireTextNode(CameraManager *manager, CameraViewState *view, CameraTextNode *node) {
    ListHead_Remove(&view->active_texts, node);
    CoreList_Get_0001(&manager->free_texts, (s32)(uintptr_t)node);
}

static f32 Camera_MinEdgeMargin(f32 screen_x, f32 screen_y, f32 screen_w, f32 screen_h, f32 margin) {
    f32 dist_top = (screen_h + margin) - screen_y;
    f32 dist_right = (screen_w + margin) - screen_x;
    f32 dist_bottom = screen_y + margin;
    f32 dist_left = screen_x + margin;
    f32 min_dist = dist_top;

    if (dist_right < min_dist) {
        min_dist = dist_right;
    }
    if (dist_bottom < min_dist) {
        min_dist = dist_bottom;
    }
    if (dist_left < min_dist) {
        min_dist = dist_left;
    }
    if (margin < min_dist) {
        min_dist = margin;
    }
    return min_dist;
}

void Camera_Update_0006(void *view_ptr) {
    CameraViewState *view = view_ptr;
    f32 vx;
    f32 vy;
    f32 vw;
    f32 vh;
    u32 x0;
    u32 y0;
    u32 x_right_edge;
    u32 x_right_outer;
    u32 y_bottom_edge;

    SwarmGlobals_ClearIndices();

    vx = view->viewport_x;
    vy = view->viewport_y;
    vw = view->viewport_w;
    vh = view->viewport_h;

    Camera_EmitRdpCmd(CAMERA_RDP_PIPESYNC, 0U);
    Camera_EmitRdpCmd(CAMERA_RDP_SETOTHERMODE_H, CAMERA_RDP_SETOTHERMODE_H_VAL);
    Camera_EmitRdpCmd(CAMERA_RDP_SETCOMBINE, CAMERA_RDP_SETCOMBINE_VAL);
    Camera_EmitRdpCmd(CAMERA_RDP_SETOTHERMODE_L, 0U);
    Camera_EmitRdpCmd(CAMERA_RDP_SETFILLCOLOR, CAMERA_RDP_FILLCOLOR_BLACK);

    x0 = (u32)vx;
    y0 = (u32)vy;
    x_right_edge = (u32)((vx + vw) - 1.0f);
    x_right_outer = (u32)(vx + vw);
    y_bottom_edge = (u32)((vy + vh) - 1.0f);

    /* Top, bottom, left, and right 1-pixel viewport border lines. */
    Camera_EmitRdpCmd(Camera_PackFillRectCoords(x_right_edge, y0, CAMERA_RDP_FILLRECT),
                      Camera_PackFillRectCoords(x0, y0, 0U));
    Camera_EmitRdpCmd(Camera_PackFillRectCoords(x_right_edge, y_bottom_edge, CAMERA_RDP_FILLRECT),
                      Camera_PackFillRectCoords(x0, y_bottom_edge, 0U));
    Camera_EmitRdpCmd(Camera_PackFillRectCoords(x0, y_bottom_edge, CAMERA_RDP_FILLRECT),
                      Camera_PackFillRectCoords(x0, y0, 0U));
    Camera_EmitRdpCmd(Camera_PackFillRectCoords(x_right_outer, y_bottom_edge, CAMERA_RDP_FILLRECT),
                      Camera_PackFillRectCoords(x_right_edge, y0, 0U));
}

s32 Camera_Update_0007(s32 manager_addr, s32 view_addr, s32 text_addr) {
    CameraManager *manager = (CameraManager *)(uintptr_t)(u32)manager_addr;
    CameraViewState *view = (CameraViewState *)(uintptr_t)(u32)view_addr;
    const u8 *cursor = (const u8 *)(uintptr_t)(u32)text_addr;
    const u8 *line_start = cursor;
    void *width_raw = kAnimTable_0016;
    const CameraWordSlot *screen_width = width_raw;
    void *height_raw = kAnimTable_0017;
    const CameraWordSlot *screen_height = height_raw;
    s32 line_mode = CAMERA_TEXT_MODE_FADEIN;
    CameraTextNode *last_node = NULL;

    if (SwarmContext_GetActiveMode() != 0U) {
        CameraTextNode *existing = (CameraTextNode *)(uintptr_t)view->active_texts.head;

        if (existing != NULL) {
            line_mode = CAMERA_TEXT_MODE_QUEUED;
            while (existing != NULL) {
                existing->mode = CAMERA_TEXT_MODE_FADEOUT;
                existing->alert_msg_id = 0;
                existing = (CameraTextNode *)(uintptr_t)existing->prev_addr;
            }
        }
        last_node = NULL;
    }

    if (*cursor != 0U) {
        cursor++;
        for (;;) {
            while (*cursor != '\n' && *cursor != 0U) {
                cursor++;
            }

            if (line_start != cursor) {
                CameraTextNode *node = (CameraTextNode *)(uintptr_t)manager->free_texts.head;

                if (node != NULL) {
                    Camera_Stub_0044(node);
                    ListHead_Remove(&manager->free_texts, node);
                    CoreList_Get_0002(&view->active_texts, (s32)(uintptr_t)node);
                }

                last_node = node;
                if (node != NULL) {
                    node->mode = line_mode;
                    node->text_addr = (u32)(uintptr_t)line_start;
                    node->alpha_byte = 0;
                    node->duration = CAMERA_TEXT_DURATION_DEFAULT;
                    node->alpha = CAMERA_TEXT_UNIT_SCALE;
                    node->tag = -1;
                    node->is_last_line = 0;
                    node->fade_timer = 0.0f;
                    node->aux_state = 0;
                    node->scale_x = CAMERA_TEXT_UNIT_SCALE;
                    node->scale_y = CAMERA_TEXT_UNIT_SCALE;
                    node->alert_msg_id = 0;
                    node->pos_x = (f32)(screen_width->value / 2);
                    node->pos_y = (f32)(screen_height->value - CAMERA_TEXT_Y_BOTTOM_PAD);
                }
                line_start = cursor + 1;
            }

            if (*cursor == 0U) {
                break;
            }
            cursor++;
        }
    }

    if (last_node != NULL) {
        last_node->is_last_line = 1;
    }

    return (s32)(uintptr_t)last_node;
}

void Camera_Update_0008(s32 manager_addr, void *view_ptr) {
    CameraManager *manager = (CameraManager *)(uintptr_t)(u32)manager_addr;
    CameraViewState *view = view_ptr;
    void *height_raw = kAnimTable_0017;
    const CameraWordSlot *screen_height = height_raw;
    void *timing_raw = kCameraTable_0008;
    const CameraFrameTiming *timing = timing_raw;
    CameraTextNode *cur_head;
    CameraTextNode *node;

    AudioMix_Update_0039();
    Ai_Update_0001();

    cur_head = (CameraTextNode *)(uintptr_t)view->active_texts.head;
    if (cur_head != NULL) {
        CameraTextNode *prev = (CameraTextNode *)(uintptr_t)cur_head->prev_addr;

        cur_head->pos_y = (f32)screen_height->value * CAMERA_TEXT_TOP_RATIO;
        while (prev != NULL) {
            prev->pos_y = cur_head->pos_y + CAMERA_TEXT_LINE_SPACING_PX;
            cur_head = prev;
            prev = (CameraTextNode *)(uintptr_t)prev->prev_addr;
        }
    }

    node = (CameraTextNode *)(uintptr_t)view->active_texts.tail;
    while (node != NULL) {
        Ai_Update_0004((s32)node->text_addr,
                       (s32)node->pos_x,
                       (s32)node->pos_y,
                       node->alpha_byte,
                       1,
                       1,
                       CAMERA_TEXT_UNIT_SCALE,
                       CAMERA_TEXT_UNIT_SCALE);
        node = (CameraTextNode *)(uintptr_t)node->next_addr;
    }

    node = (CameraTextNode *)(uintptr_t)view->active_texts.tail;
    while (node != NULL) {
        f32 fade_step = (f32)((f64)timing->frame_step * CAMERA_TEXT_FADE_RATE_INV);

        switch (node->mode) {
            case CAMERA_TEXT_MODE_QUEUED:
                node->alpha_byte = 0;
                break;

            case CAMERA_TEXT_MODE_FADEIN: {
                f32 alpha_val = sinf((f32)((f64)node->fade_timer * CAMERA_TEXT_HALF_PI)) *
                                CAMERA_TEXT_ALPHA_SCALE_F;
                f32 next_timer = node->fade_timer + fade_step;

                node->fade_timer = next_timer;
                node->alpha_byte = (s32)alpha_val;
                if (CAMERA_TEXT_UNIT_SCALE < next_timer) {
                    node->mode = CAMERA_TEXT_MODE_HOLD;
                    node->fade_timer = 0.0f;
                }
                break;
            }

            case CAMERA_TEXT_MODE_HOLD:
                node->alpha_byte = CAMERA_TEXT_ALPHA_OPAQUE;
                break;

            case CAMERA_TEXT_MODE_FADEOUT: {
                f32 alpha_val = cosf((f32)((f64)node->fade_timer * CAMERA_TEXT_HALF_PI)) *
                                CAMERA_TEXT_ALPHA_SCALE_F;
                f32 next_timer = node->fade_timer + fade_step;

                node->fade_timer = next_timer;
                node->alpha_byte = (s32)alpha_val;
                if (CAMERA_TEXT_UNIT_SCALE < next_timer) {
                    CameraTextNode *queued = (CameraTextNode *)(uintptr_t)view->active_texts.head;

                    while (queued != NULL) {
                        if (queued->mode == CAMERA_TEXT_MODE_QUEUED) {
                            queued->mode = CAMERA_TEXT_MODE_FADEIN;
                            queued->fade_timer = 0.0f;
                        }
                        queued = (CameraTextNode *)(uintptr_t)queued->prev_addr;
                    }
                    node->mode = CAMERA_TEXT_MODE_INACTIVE;
                    node->fade_timer = 0.0f;
                }
                break;
            }

            default:
                node->alpha_byte = 0;
                node->mode = CAMERA_TEXT_MODE_INACTIVE;
                break;
        }

        node = (CameraTextNode *)(uintptr_t)node->next_addr;
    }

    node = (CameraTextNode *)(uintptr_t)view->active_texts.tail;
    while (node != NULL) {
        CameraTextNode *next = (CameraTextNode *)(uintptr_t)node->next_addr;

        if (node->mode == CAMERA_TEXT_MODE_INACTIVE) {
            Camera_RetireTextNode(manager, view, node);
        }
        node = next;
    }
}

void Camera_Update_0009(s32 manager_addr, void *view_ptr) {
    CameraManager *manager = (CameraManager *)(uintptr_t)(u32)manager_addr;
    CameraViewState *view = view_ptr;
    void *width_raw = kAnimTable_0016;
    const CameraWordSlot *screen_width = width_raw;
    void *height_raw = kAnimTable_0017;
    const CameraWordSlot *screen_height = height_raw;
    void *timing_raw = kCameraTable_0008;
    const CameraFrameTiming *timing = timing_raw;
    void *world_gate_raw = gWorldState_0098;
    const CameraWordSlot *world_gate = world_gate_raw;
    void *flag_0004_raw = kCameraTable_0004;
    CameraWordSlot *flag_0004 = flag_0004_raw;
    void *max_alpha_raw = kCameraTable_0005;
    CameraWordSlot *max_alpha_0005 = max_alpha_raw;
    void *primary_view_raw = gAiState_0051;
    f32 vw;
    f32 vh;
    f32 vx;
    f32 vy;
    f32 scale_x;
    f32 scale_y;
    f32 draw_x;
    f32 draw_y;
    f64 draw_y_d;
    CameraTextNode *node;

    if (CoreCmd_Calc_0019() != 0) {
        Camera_Update_0008(manager_addr, view_ptr);
        return;
    }

    vw = view->viewport_w;
    vh = view->viewport_h;
    vx = view->viewport_x;
    vy = view->viewport_y;
    scale_x = vw * CAMERA_TEXT_SCALE_X_NORM;
    scale_y = vh * CAMERA_TEXT_SCALE_Y_NORM;
    draw_x = (f32)(((f64)vw * CAMERA_TEXT_HALF_SCALE) + (f64)vx);

    if (gActorFreezeFlag != 0U) {
        if (view_ptr == primary_view_raw) {
            draw_y_d = ((f64)vh * CAMERA_TEXT_HALF_SCALE) + (f64)vy;
        } else {
            scale_x = (f32)((f64)scale_x * CAMERA_TEXT_SPLIT_X_DAMP *
                            (f64)((f32)screen_width->value / vw));
            scale_y *= (f32)screen_height->value / vh;
            draw_y_d = (f64)(vh + vy) - ((f64)scale_y * CAMERA_TEXT_BOTTOM_MARGIN);
        }
    } else {
        draw_y_d = (f64)(vh + vy) - ((f64)scale_y * CAMERA_TEXT_BOTTOM_MARGIN);
    }
    draw_y = (f32)draw_y_d;

    node = (CameraTextNode *)(uintptr_t)view->active_texts.tail;
    AudioMix_Update_0039();
    AudioMix_Update_0041();
    Ai_Get_0029(CAMERA_TEXT_ALPHA_OPAQUE,
                CAMERA_TEXT_ALPHA_OPAQUE,
                CAMERA_TEXT_ICON_COLOR,
                CAMERA_TEXT_ALPHA_OPAQUE,
                CAMERA_TEXT_ALPHA_OPAQUE,
                CAMERA_TEXT_ICON_COLOR);

    while (node != NULL) {
        CameraTextNode *next = (CameraTextNode *)(uintptr_t)node->next_addr;

        if (node->mode != CAMERA_TEXT_MODE_INACTIVE) {
            if ((flag_0004->value == 0) && (node->alert_msg_id != 0)) {
                s32 alpha_byte = node->alpha_byte;

                flag_0004->value = node->alert_msg_id;
                if (alpha_byte < max_alpha_0005->value) {
                    alpha_byte = max_alpha_0005->value;
                }
                max_alpha_0005->value = alpha_byte;
                draw_x = (f32)((f64)draw_x + ((f64)scale_x * CAMERA_TEXT_ICON_SHIFT_X));
            }

            Ai_Update_0004((s32)node->text_addr,
                           (s32)draw_x,
                           (s32)draw_y,
                           node->alpha_byte,
                           1,
                           1,
                           node->alpha * scale_x,
                           node->alpha * scale_y);

            if (world_gate->value == 0) {
                switch (node->mode) {
                    case CAMERA_TEXT_MODE_FADEIN:
                        node->alpha_byte += CAMERA_TEXT_ALPHA_STEP_IN;
                        if (node->alpha_byte >= CAMERA_TEXT_ALPHA_OPAQUE) {
                            node->alpha_byte = CAMERA_TEXT_ALPHA_OPAQUE;
                            node->mode = CAMERA_TEXT_MODE_HOLD;
                            node->timer = node->duration;
                        }
                        node->alpha = sinf((f32)((f64)node->alpha_byte * CAMERA_TEXT_ALPHA_TO_HALF_PI));
                        break;

                    case CAMERA_TEXT_MODE_HOLD:
                        node->timer -= timing->frame_step;
                        node->alpha_byte = CAMERA_TEXT_ALPHA_OPAQUE;
                        node->alpha = CAMERA_TEXT_UNIT_SCALE;
                        if (node->timer < 0.0f) {
                            if (node->alert_msg_id != 0) {
                                Hud_Update_0114(CAMERA_TEXT_EXPIRE_HUD_ARG);
                            }
                            node->mode = CAMERA_TEXT_MODE_FADEOUT;
                        }
                        break;

                    case CAMERA_TEXT_MODE_FADEOUT: {
                        f32 alpha_sin = sinf((f32)((f64)node->alpha_byte * CAMERA_TEXT_ALPHA_TO_HALF_PI));

                        node->alpha = (alpha_sin < 0.0f) ? 0.0f : alpha_sin;
                        node->alpha_byte -= CAMERA_TEXT_ALPHA_STEP_OUT;
                        if (node->alpha_byte < 0) {
                            node->alpha_byte = 0;
                            node->mode = CAMERA_TEXT_MODE_INACTIVE;
                        }
                        break;
                    }

                    default:
                        break;
                }
            } else {
                node->alpha_byte -= CAMERA_TEXT_ALPHA_STEP_FAST;
                if (node->alpha_byte < 0) {
                    node->alpha_byte = 0;
                    node->mode = CAMERA_TEXT_MODE_FADEIN;
                }
            }

            if (node->mode == CAMERA_TEXT_MODE_INACTIVE) {
                Camera_RetireTextNode(manager, view, node);
            }
        } else {
            Camera_RetireTextNode(manager, view, node);
        }

        node = next;
        draw_y = (f32)((f64)draw_y - ((f64)scale_y * CAMERA_TEXT_LINE_ADVANCE_Y));
    }
}

void Camera_Update_0010(void *camera_ptr,
                        f32 screen_x,
                        f32 screen_y,
                        f32 alpha,
                        s32 is_center,
                        s32 flags) {
    void *sizes_raw = kCameraTable_0001;
    const CameraFlareSizeTable *sizes_src = sizes_raw;
    void *alphas_raw = kCameraTable_0002;
    const CameraFlareAlphaTable *alphas_src = alphas_raw;
    void *colors_raw = kCameraTable_0003;
    const CameraFlareColorTable *colors_src = colors_raw;
    void *width_raw = kAnimTable_0016;
    const CameraWordSlot *screen_width = width_raw;
    void *height_raw = kAnimTable_0017;
    const CameraWordSlot *screen_height = height_raw;
    CameraFlareSizeTable sizes = *sizes_src;
    CameraFlareAlphaTable alphas = *alphas_src;
    CameraFlareColorTable colors = *colors_src;
    f32 dx;
    f32 dy;
    f32 dist;
    f32 step_dist;
    f32 abs_dx;
    f32 abs_dy;
    f32 dir_x;
    f32 dir_y;
    f32 step_x;
    f32 step_y;
    s32 i;

    (void)camera_ptr;
    (void)flags;

    if (alpha == 0.0f) {
        return;
    }

    dx = (f32)(screen_width->value / 2) - screen_x;
    dy = (f32)(screen_height->value / 2) - screen_y;
    Camera_EmitRdpCmd(CAMERA_RDP_SETOTHERMODE_H_FL, CAMERA_RDP_SETOTHERMODE_L_FL);

    dist = sqrtf((dx * dx) + (dy * dy));
    if (is_center == 0) {
        f32 max_radius = sqrtf((f32)(((f64)(screen_width->value * screen_width->value) *
                                      CAMERA_FLARE_RADIUS_QUARTER) +
                                     ((f64)(screen_height->value * screen_height->value) *
                                      CAMERA_FLARE_RADIUS_QUARTER)));
        f32 norm_dist = dist / max_radius;

        if (CAMERA_TEXT_UNIT_SCALE < norm_dist) {
            alpha = 0.0f;
        } else {
            alpha = (f32)((f64)alpha * (1.0 - (f64)norm_dist));
        }
    }

    step_dist = (f32)((f64)dist * CAMERA_FLARE_STEP_SCALE);
    abs_dx = (dx < 0.0f) ? -dx : dx;
    abs_dy = (dy < 0.0f) ? -dy : dy;
    if (abs_dy < abs_dx) {
        dir_x = (dx > 0.0f) ? CAMERA_TEXT_UNIT_SCALE : -CAMERA_TEXT_UNIT_SCALE;
        dir_y = (dx < 0.0f) ? (dy / -dx) : (dy / dx);
    } else {
        dir_x = (dy < 0.0f) ? (dx / -dy) : (dx / dy);
        dir_y = (dy > 0.0f) ? CAMERA_TEXT_UNIT_SCALE : -CAMERA_TEXT_UNIT_SCALE;
    }

    if (is_center != 0) {
        f32 min_edge = Camera_MinEdgeMargin(screen_x,
                                            screen_y,
                                            (f32)screen_width->value,
                                            (f32)screen_height->value,
                                            CAMERA_FLARE_EDGE_MARGIN);

        if (min_edge < 0.0f) {
            alpha = 0.0f;
        } else {
            alpha *= (min_edge / CAMERA_FLARE_EDGE_MARGIN);
        }

        if (alpha < 0.0f) {
            alpha = 0.0f;
        } else if (CAMERA_TEXT_UNIT_SCALE < alpha) {
            alpha = CAMERA_TEXT_UNIT_SCALE;
        }
    }

    step_x = dir_x * step_dist;
    step_y = dir_y * step_dist;
    for (i = 0; i < CAMERA_FLARE_COUNT; i++) {
        f32 size_scale;
        f32 half_extent;

        screen_x += step_x;
        screen_y += step_y;
        size_scale = ((is_center != 0) && (i == 0))
                         ? CAMERA_FLARE_CENTER_SIZE
                         : (sizes.items[i] * CAMERA_FLARE_SIZE_INV_32);
        half_extent = size_scale * CAMERA_FLARE_EXTENT_SCALE * CAMERA_FLARE_EXTENT_PX;

        if (!((-half_extent < screen_x) && (screen_x < ((f32)screen_width->value + half_extent)) &&
              (-half_extent < screen_y) && (screen_y < ((f32)screen_height->value + half_extent)))) {
            break;
        }

        if ((is_center != 0) && (i == 0)) {
            u32 alpha_byte = (u32)(alpha * CAMERA_TEXT_ALPHA_SCALE_F);

            Camera_EmitRdpCmd(CAMERA_RDP_SETENVCOLOR, alpha_byte | CAMERA_FLARE_WHITE_RGB);
        } else {
            u32 env_alpha = (u32)((f32)alphas.items[i] * alpha) & 0xFFU;
            u32 env_color = ((u32)(colors.items[i].r & 0xFF) << 24) |
                            ((u32)(colors.items[i].g & 0xFF) << 16) |
                            ((u32)(colors.items[i].b & 0xFF) << 8) |
                            env_alpha;

            Camera_EmitRdpCmd(CAMERA_RDP_SETENVCOLOR, env_color);
        }
    }
}
