/* Camera oscillator, floor-surface tracking, pool lifecycle, and overlay text helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "camera/camera_oscillator_floor.h"

void Camera_Update_0043(s32 manager_addr, s32 view_addr, s32 node_addr) {
    CameraManager *manager = (CameraManager *)(uintptr_t)(u32)manager_addr;
    CameraViewState *view = (CameraViewState *)(uintptr_t)(u32)view_addr;
    CameraTextNode *node = (CameraTextNode *)(uintptr_t)(u32)node_addr;

    ListHead_Remove(&view->active_texts, node);
    CoreList_Get_0001(&manager->free_texts, node_addr);
}

void Camera_Stub_0044(void *node_ptr) {
    CameraTextNode *node = node_ptr;

    node->mode = 0;
    node->tag = 0;
}

void Camera_Step_0045(void *channel_ptr) {
    CameraOscChannel *channel = channel_ptr;

    channel->speed = 0.0f;
    channel->rate = 0.0f;
    channel->amplitude = 0.0f;
    channel->phase = 0.0f;
}

void Camera_Step_0046(void *channel_ptr, f32 speed_input, s32 mode) {
    CameraOscChannel *channel = channel_ptr;

    channel->mode = mode;
    channel->speed = (f32)((f64)speed_input * CAMERA_OSC_SPEED_SCALE);
}

f32 Camera_Update_0047(void *channel_ptr) {
    CameraOscChannel *channel = channel_ptr;

    switch (channel->mode) {
        case CAMERA_OSC_MODE_SINE:
            return sinf(channel->phase * CAMERA_DEG_TO_RAD) * channel->amplitude;
        case CAMERA_OSC_MODE_RANDOM:
            return Math_Update_0064(-channel->amplitude, channel->amplitude);
        default:
            return 0.0f;
    }
}

void Camera_Calc_0048(void *shake_ptr) {
    CameraShakeState *shake = shake_ptr;

    shake->origin_x_bits = 0;
    shake->origin_y_bits = 0;
    shake->origin_z_bits = 0;
    shake->scale = 1.0f;
    Camera_Step_0045(&shake->axis_x);
    Camera_Step_0045(&shake->axis_y);
    Camera_Step_0045(&shake->axis_z);
}

void Camera_Calc_0049(void *shake_ptr, f32 x_speed, f32 y_speed, f32 z_speed,
                      f32 scale, s32 mode, s32 init_x, s32 init_y, s32 init_z) {
    CameraShakeState *shake = shake_ptr;

    shake->origin_x_bits = init_x;
    shake->origin_y_bits = init_y;
    shake->origin_z_bits = init_z;
    shake->scale = scale;
    shake->axis_x.mode = mode;
    shake->axis_y.mode = mode;
    shake->axis_z.mode = mode;
    shake->axis_x.speed = (f32)((f64)x_speed * CAMERA_OSC_SPEED_SCALE);
    shake->axis_y.speed = (f32)((f64)y_speed * CAMERA_OSC_SPEED_SCALE);
    shake->axis_z.speed = (f32)((f64)z_speed * CAMERA_OSC_SPEED_SCALE);
}

s32 Camera_Update_0050(s32 shake_addr) {
    CameraShakeState *shake = (CameraShakeState *)(uintptr_t)(u32)shake_addr;
    u32 x_active = (u32)Ai_Update_0050(&shake->axis_x);
    u32 y_active = (u32)Ai_Update_0050(&shake->axis_y);
    u32 z_active = (u32)Ai_Update_0050(&shake->axis_z);

    if (x_active != 0U && y_active != 0U) {
        return (z_active > 0U) ? 1 : 0;
    }
    return 0;
}

void Camera_Stub_0051(void) {
}

void Camera_Update_0052(void *view_ptr) {
    CameraViewState *view = view_ptr;
    void *default_surface_raw = kWorldTable_0028;
    const CameraWordSlot *default_surface = default_surface_raw;
    CameraWorldSector *sector;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 height_offset;

    if (CoreCmd_Calc_0019() != 0) {
        view->sector_addr = (u32)WorldGrid_Update_0018(gSceneRegistry, &view->pos);
    }

    sector = (CameraWorldSector *)(uintptr_t)view->sector_addr;
    pos_x = view->pos.x;
    pos_y = view->pos.y;
    pos_z = view->pos.z;
    height_offset = view->height_offset;
    view->floor_surface_id = default_surface->value;

    if (sector != NULL && CoreCmd_Calc_0019() == 0) {
        f32 floor_y = ActorFx_Update_0027(sector, pos_x, pos_z);
        f32 height_delta = ((pos_y + height_offset) - floor_y) * CAMERA_HEIGHT_TO_UNITS;

        if (height_delta < CAMERA_SURFACE_MAX_DIST && CAMERA_SURFACE_MIN_DIST < height_delta) {
            view->floor_surface_id = sector->surface_id;
        }
    }

    if (CoreCmd_Calc_0019() != 0) {
        view->floor_surface_id = default_surface->value;
    }
    if (view->zoom_blend > 0.0f) {
        view->floor_surface_id = default_surface->value;
    }
}

void Camera_Update_0053(void *manager_ptr, s32 camera_count) {
    CameraManager *manager = manager_ptr;
    s32 alloc_bytes = camera_count * CAMERA_VIEW_STRIDE;
    s32 handle_addr;
    CameraCacheHandle *handle;

    manager->camera_count = camera_count;
    handle_addr = Boot_Update_0012(alloc_bytes, CAMERA_ALLOC_FLAGS, (s32)(uintptr_t)"Cameras");
    handle = (CameraCacheHandle *)(uintptr_t)(u32)handle_addr;
    manager->cameras_alloc_addr = (u32)handle_addr;
    manager->cameras_data_addr = handle->data_addr;
    AnimPose_Get_0096((CameraViewState *)(uintptr_t)handle->data_addr, 0, alloc_bytes);
}

void Camera_Update_0054(void *manager_ptr, s32 text_count) {
    CameraManager *manager = manager_ptr;
    s32 alloc_bytes = text_count * (s32)sizeof(CameraTextNode);
    s32 handle_addr;
    CameraCacheHandle *handle;

    manager->text_count = text_count;
    handle_addr = Boot_Update_0012(alloc_bytes, CAMERA_ALLOC_FLAGS, (s32)(uintptr_t)"Camera Texts");
    handle = (CameraCacheHandle *)(uintptr_t)(u32)handle_addr;
    manager->texts_alloc_addr = (u32)handle_addr;
    manager->texts_data_addr = handle->data_addr;
    AnimPose_Get_0096((CameraTextNode *)(uintptr_t)handle->data_addr, 0, alloc_bytes);
}

void Camera_Update_0055(void *manager_ptr) {
    CameraManager *manager = manager_ptr;

    manager->shutdown_flag = 1;
    Hud_Update_0134((s32)(uintptr_t)&manager->primary_view);
    Boot_Update_0017();
    if (manager->cameras_alloc_addr != 0U) {
        Boot_Update_0016(0, (CameraCacheHandle *)(uintptr_t)manager->cameras_alloc_addr);
        manager->cameras_alloc_addr = 0U;
        manager->cameras_data_addr = 0U;
        manager->camera_count = 0;
    }
}

void Camera_Update_0056(void *manager_ptr) {
    CameraManager *manager = manager_ptr;

    Boot_Update_0017();
    if (manager->texts_alloc_addr != 0U) {
        Boot_Update_0016(0, (CameraCacheHandle *)(uintptr_t)manager->texts_alloc_addr);
        manager->texts_alloc_addr = 0U;
        manager->texts_data_addr = 0U;
        manager->text_count = 0;
    }
}

f32 Camera_Update_0057(f32 current, f32 target, f32 step) {
    if (SysInit_Get_0013() != 0) {
        current = target;
    }

    if (current < target) {
        current += step;
        gCameraFloat_0051 = CAMERA_STEP_BLEND_RATE;
        if (target < current) {
            current = target;
        }
    } else if (target < current) {
        current -= step;
        gCameraFloat_0051 = CAMERA_STEP_BLEND_RATE;
        if (current < target) {
            current = target;
        }
    }

    return current;
}

s32 Camera_Update_0058(s32 manager_addr, s32 view_addr, s32 text_addr,
                       s32 mode, f32 duration_sec, s32 tag) {
    CameraManager *manager = (CameraManager *)(uintptr_t)(u32)manager_addr;
    CameraViewState *view = (CameraViewState *)(uintptr_t)(u32)view_addr;
    const u8 *cursor = (const u8 *)(uintptr_t)(u32)text_addr;
    const u8 *line_start = cursor;
    CameraTextNode *last_node = NULL;
    void *width_raw = kAnimTable_0016;
    const CameraWordSlot *screen_width = width_raw;
    void *height_raw = kAnimTable_0017;
    const CameraWordSlot *screen_height = height_raw;

    if (*cursor == 0U) {
        return 0;
    }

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
                node->duration = duration_sec * CAMERA_TEXT_TICKS_PER_SEC;
            }
            last_node = node;
        }

        line_start = cursor + 1;
        if (*cursor == 0U) {
            break;
        }
        cursor++;
    }

    return (s32)(uintptr_t)last_node;
}
