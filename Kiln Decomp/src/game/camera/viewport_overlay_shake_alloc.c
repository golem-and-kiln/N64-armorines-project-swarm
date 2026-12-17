/* Camera viewport overlays, distance queries, shake allocation, and text queue management. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "camera/viewport_overlay_shake_alloc.h"

/* Enqueue newline-delimited lines from text onto view's active text list. */
static CameraTextNode *Camera_EnqueueTextLines(CameraManager *manager,
                                               CameraViewState *view,
                                               const u8 *text,
                                               s32 mode,
                                               s32 tag,
                                               f32 duration_ticks) {
    void *width_raw = kAnimTable_0016;
    const CameraWordSlot *screen_width = width_raw;
    void *height_raw = kAnimTable_0017;
    const CameraWordSlot *screen_height = height_raw;
    const u8 *cursor = text;
    const u8 *line_start = text;
    CameraTextNode *last_node = NULL;

    if (*cursor == 0U) {
        return NULL;
    }

    cursor++;
    for (;;) {
        while (*cursor != '\n' && *cursor != 0U) {
            cursor++;
        }

        if (line_start != cursor) {
            s32 node_addr = Camera_Update_0042((s32)(uintptr_t)manager, (s32)(uintptr_t)view);
            CameraTextNode *node = (CameraTextNode *)(uintptr_t)(u32)node_addr;

            if (node != NULL) {
                node->mode = mode;
                node->text_addr = (u32)(uintptr_t)line_start;
                node->alpha_byte = 0;
                node->alpha = 1.0f;
                node->tag = tag;
                node->is_last_line = 0;
                node->fade_timer = 0;
                node->aux_state = 0;
                node->scale_x = 1.0f;
                node->scale_y = 1.0f;
                node->alert_msg_id = 0;
                node->pos_x = (f32)(screen_width->value / 2);
                node->pos_y = (f32)(screen_height->value - CAMERA_TEXT_Y_BOTTOM_PAD);
                node->duration = duration_ticks;
            }
            last_node = node;
            line_start = cursor + 1;
        }

        if (*cursor == 0U) {
            break;
        }
        cursor++;
    }

    return last_node;
}

void Camera_Get_0027(void *camera_ptr) {
    CameraViewState *camera = camera_ptr;

    camera->cam_param_f8 = 0;
    camera->cam_param_f4 = 1;
}

void Camera_Get_0028(void *camera_ptr) {
    CameraViewState *camera = camera_ptr;

    camera->cam_param_f8 = 0;
    camera->cam_param_f4 = 2;
}

void Camera_Update_0029(void *camera_ptr, s32 label_text_addr) {
    const CameraViewState *camera = camera_ptr;
    void *cam_flags_raw = kCameraTable_0008;
    const CameraU32Slot *cam_flags = cam_flags_raw;
    f32 viewport_w = camera->viewport_w;
    f32 viewport_h = camera->viewport_h;
    f32 viewport_x = camera->viewport_x;
    f32 viewport_y = camera->viewport_y;
    s32 channel_val;

    AudioMix_Update_0039();
    AudioMix_Update_0041();

    channel_val = ((cam_flags->value & CAMERA_OVERLAY_FLAG_MASK) != 0U)
                      ? CAMERA_OVERLAY_ALPHA_FULL
                      : 0;
    Ai_Get_0029(channel_val, channel_val, channel_val, channel_val, channel_val, channel_val);

    Ai_Update_0004(label_text_addr,
                   (s32)(viewport_x + (viewport_w * CAMERA_CENTER_HALF_SCALE)),
                   (s32)(viewport_y + (viewport_h * CAMERA_CENTER_HALF_SCALE)),
                   CAMERA_OVERLAY_ALPHA_FULL,
                   1,
                   1,
                   CAMERA_OVERLAY_SCALE_X,
                   CAMERA_OVERLAY_SCALE_Y);
}

void Camera_Get_0030(s32 camera_addr) {
    CameraViewState *camera = (CameraViewState *)(uintptr_t)(u32)camera_addr;
    CameraRdpCommand *dl_cursor = (CameraRdpCommand *)(uintptr_t)gBootState_0044;
    void *buf_idx_raw = kBootTable_0027;
    const CameraWordSlot *frame_buf_idx = buf_idx_raw;

    gBootState_0044 = (u32)(uintptr_t)(dl_cursor + 1);
    dl_cursor->w0 = CAMERA_RSP_MTX_CMD;
    dl_cursor->w1 = (u32)(uintptr_t)&camera->view_mtx[frame_buf_idx->value];
}

void Camera_Update_0031(s32 view_addr, s32 target_pos_addr) {
    CameraViewState *view = (CameraViewState *)(uintptr_t)(u32)view_addr;
    Vec3f *target_pos = (Vec3f *)(uintptr_t)(u32)target_pos_addr;
    Vec3f delta;

    Math_Calc_0007(&delta, &view->world_pos_118, target_pos);
    (void)sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
}

void Camera_Stub_0032(void) {
}

void Camera_Update_0033(void *manager_ptr,
                        f32 speed_x,
                        f32 speed_y,
                        f32 speed_z,
                        f32 scale,
                        s32 mode,
                        s32 origin_x_bits,
                        s32 origin_y_bits,
                        s32 origin_z_bits) {
    CameraManager *manager = manager_ptr;
    CameraShakeState *shake = (CameraShakeState *)(uintptr_t)manager->free_shakes.head;

    if (shake != NULL) {
        ListHead_Remove(&manager->free_shakes, shake);
        CoreList_Get_0001(&manager->active_shakes, (s32)(uintptr_t)shake);
    } else {
        shake = (CameraShakeState *)(uintptr_t)manager->active_shakes.tail;
    }

    shake->origin_x_bits = origin_x_bits;
    shake->origin_y_bits = origin_y_bits;
    shake->origin_z_bits = origin_z_bits;
    shake->scale = scale;
    shake->axis_x.mode = mode;
    shake->axis_y.mode = mode;
    shake->axis_z.mode = mode;
    shake->axis_x.speed = (f32)((f64)speed_x * CAMERA_OSC_SPEED_SCALE);
    shake->axis_y.speed = (f32)((f64)speed_y * CAMERA_OSC_SPEED_SCALE);
    shake->axis_z.speed = (f32)((f64)speed_z * CAMERA_OSC_SPEED_SCALE);
}

s32 Camera_Update_0034(void *manager_ptr, s32 pos_addr) {
    CameraManager *manager = manager_ptr;
    Vec3f *target_pos = (Vec3f *)(uintptr_t)(u32)pos_addr;
    CameraViewState *view;
    CameraViewState *closest;
    f32 min_dist_sq;

    Math_Update_0016(target_pos, CAMERA_CULL_RADIUS);
    if (manager->shutdown_flag != 0) {
        return (s32)(uintptr_t)&manager->primary_view;
    }

    view = (CameraViewState *)(uintptr_t)manager->active_views.head;
    closest = NULL;
    min_dist_sq = CAMERA_FLT_MAX;
    while (view != NULL) {
        Vec3f delta;
        f32 dist_sq;

        Math_Calc_0007(&delta, target_pos, &view->world_pos_118);
        dist_sq = (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z);
        if (dist_sq < min_dist_sq) {
            closest = view;
            min_dist_sq = dist_sq;
        }
        view = (CameraViewState *)(uintptr_t)view->next_addr;
    }

    return (closest != NULL) ? (s32)(uintptr_t)closest : (s32)(uintptr_t)&manager->primary_view;
}

f32 Camera_Update_0035(void *manager_ptr, void *target_pos) {
    const CameraManager *manager = manager_ptr;
    CameraViewState *view;
    f32 total_dist;

    if (manager->active_views.count == 0U) {
        return 0.0f;
    }

    view = (CameraViewState *)(uintptr_t)manager->active_views.head;
    total_dist = 0.0f;
    while (view != NULL) {
        Vec3f delta;

        Math_Calc_0007(&delta, &view->world_pos_118, target_pos);
        total_dist += sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
        view = (CameraViewState *)(uintptr_t)view->next_addr;
    }

    return total_dist / (f32)(f64)manager->active_views.count;
}

s32 Camera_Update_0036(void *manager_ptr, s32 view_addr, s32 text_addr) {
    CameraManager *manager = manager_ptr;
    CameraViewState *view = (CameraViewState *)(uintptr_t)(u32)view_addr;
    const u8 *text = (const u8 *)(uintptr_t)(u32)text_addr;
    s32 mode = CAMERA_TEXT_MODE_DEFAULT;

    if (SwarmContext_GetActiveMode() != 0U) {
        CameraTextNode *existing = (CameraTextNode *)(uintptr_t)view->active_texts.head;

        if (existing != NULL) {
            mode = CAMERA_TEXT_MODE_REPLACE;
            while (existing != NULL) {
                existing->mode = CAMERA_TEXT_MODE_FADEOUT;
                existing->alert_msg_id = 0;
                existing = (CameraTextNode *)(uintptr_t)existing->prev_addr;
            }
        }
    }

    return (s32)(uintptr_t)Camera_EnqueueTextLines(
        manager, view, text, mode, -1, CAMERA_TEXT_TICKS_PER_SEC);
}

s32 Camera_Update_0037(void *manager_ptr, s32 view_addr, void *text_ptr, f32 duration_sec) {
    CameraManager *manager = manager_ptr;
    CameraViewState *view = (CameraViewState *)(uintptr_t)(u32)view_addr;
    const u8 *text = text_ptr;

    return (s32)(uintptr_t)Camera_EnqueueTextLines(
        manager, view, text, CAMERA_TEXT_MODE_DEFAULT, -1, duration_sec * CAMERA_TEXT_TICKS_PER_SEC);
}

s32 Camera_Update_0038(void *manager_ptr,
                       void *view_ptr,
                       s32 text_addr,
                       s32 tag,
                       f32 duration_sec) {
    CameraManager *manager = manager_ptr;
    CameraViewState *view = view_ptr;
    const u8 *text = (const u8 *)(uintptr_t)(u32)text_addr;
    void *actor_text_raw = kActorTable_0049;
    CameraU32Slot *actor_text_slot = actor_text_raw;
    CameraTextNode *node;

    actor_text_slot->value = (u32)(uintptr_t)text;
    node = (CameraTextNode *)(uintptr_t)view->active_texts.head;
    while (node != NULL) {
        CameraTextNode *prev = (CameraTextNode *)(uintptr_t)node->prev_addr;

        if (node->tag == tag) {
            ListHead_Remove(&view->active_texts, node);
            CoreList_Get_0001(&manager->free_texts, (s32)(uintptr_t)node);
        }
        node = prev;
    }

    return (s32)(uintptr_t)Camera_EnqueueTextLines(
        manager, view, text, CAMERA_TEXT_MODE_DEFAULT, tag, duration_sec * CAMERA_TEXT_TICKS_PER_SEC);
}

void Camera_Update_0039(s32 manager_addr, void *view_ptr) {
    CameraManager *manager = (CameraManager *)(uintptr_t)(u32)manager_addr;
    CameraViewState *view = view_ptr;
    CameraTextNode *node = (CameraTextNode *)(uintptr_t)view->active_texts.tail;

    while (node != NULL) {
        CameraTextNode *next = (CameraTextNode *)(uintptr_t)node->next_addr;

        ListHead_Remove(&view->active_texts, node);
        CoreList_Get_0001(&manager->free_texts, (s32)(uintptr_t)node);
        node = next;
    }
}

void Camera_Update_0040(s32 manager_addr) {
    CameraManager *manager = (CameraManager *)(uintptr_t)(u32)manager_addr;
    CameraViewState *extra_view = (CameraViewState *)(uintptr_t)(u32)gWorldState_0089;

    Camera_Update_0039(manager_addr, &manager->primary_view);
    while (extra_view != NULL) {
        Camera_Update_0039(manager_addr, extra_view);
        extra_view = (CameraViewState *)(uintptr_t)extra_view->next_addr;
    }
}

void Camera_Update_0041(void *camera_ptr) {
    CameraViewState *camera = camera_ptr;

    CameraScript_Update_0028(camera->script_state);
}

s32 Camera_Update_0042(s32 manager_addr, s32 view_addr) {
    CameraManager *manager = (CameraManager *)(uintptr_t)(u32)manager_addr;
    CameraViewState *view = (CameraViewState *)(uintptr_t)(u32)view_addr;
    CameraTextNode *node = (CameraTextNode *)(uintptr_t)manager->free_texts.head;

    if (node != NULL) {
        Camera_Stub_0044(node);
        ListHead_Remove(&manager->free_texts, node);
        CoreList_Get_0002(&view->active_texts, (s32)(uintptr_t)node);
    }

    return (s32)(uintptr_t)node;
}
