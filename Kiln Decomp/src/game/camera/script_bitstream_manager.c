/* Camera-script bitstream readers, camera manager/pool lifecycle, and controller setup helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "camera/script_bitstream_manager.h"

static s32 CameraScript_ReadBits(CameraBitstream *stream, s32 bit_count) {
    const CameraBitstreamBytes *buf = (const CameraBitstreamBytes *)(uintptr_t)stream->data_addr;
    s32 value = 0;
    s32 i;

    for (i = 0; i < bit_count; i++) {
        u32 pos = stream->bit_offset;
        u8 byte = buf->bytes[pos >> 3];
        s32 bit = ((byte & (0x80U >> (pos & 7U))) != 0U) ? 1 : 0;

        stream->bit_offset = pos + 1U;
        value = (value << 1) | bit;
    }

    return value;
}

static void CameraScript_InitShakeBlock(CameraScriptShakeBlock *shake) {
    shake->origin_x_bits = 0;
    shake->origin_y_bits = 0;
    shake->origin_z_bits = 0;
    shake->scale = CAMERA_SCRIPT_SCALE_ONE;
    shake->axis_x.speed = 0.0f;
    shake->axis_x.rate = 0.0f;
    shake->axis_x.amplitude = 0.0f;
    shake->axis_x.phase = 0.0f;
    shake->axis_y.speed = 0.0f;
    shake->axis_y.rate = 0.0f;
    shake->axis_y.amplitude = 0.0f;
    shake->axis_y.phase = 0.0f;
    shake->axis_z.speed = 0.0f;
    shake->axis_z.rate = 0.0f;
    shake->axis_z.amplitude = 0.0f;
    shake->axis_z.phase = 0.0f;
}

void CameraScript_Update_0017(void *stream_ptr) {
    CameraBitstream *stream = stream_ptr;

    stream->value = CameraScript_ReadBits(stream, 8);
    CameraScript_Get_0001(stream);
}

void CameraScript_Update_0018(void *stream_ptr) {
    CameraBitstream *stream = stream_ptr;

    stream->value = CameraScript_ReadBits(stream, 2) + 2;
    CameraScript_Get_0001(stream);
}

void CameraScript_Get_0019(void *stream_ptr) {
    CameraBitstream *stream = stream_ptr;

    stream->timer--;
    if (stream->timer <= 0) {
        CameraBitstreamCallback cb = (CameraBitstreamCallback)(uintptr_t)stream->callback_addr;

        cb(stream);
    }
}

s32 CameraScript_Get_0020(void) {
    void *status_raw = &gSubsystemStatus;
    CameraSubsystemState *status = status_raw;
    void *seed_raw = kBootTable_0028;
    const CameraScriptWordSlot *seed = seed_raw;
    s32 scale = seed->value;
    s32 idx;

    for (idx = 0; idx < status->channel_count; idx++) {
        status->checksum += (u32)scale * (u32)status->ch_a[idx].value * CAMERA_SCRIPT_HASH_MUL_A;
        status->checksum += (u32)scale * (u32)status->ch_b[idx].value * CAMERA_SCRIPT_HASH_MUL_B;
        status->checksum += (u32)scale * (u32)status->ch_c[idx].value * CAMERA_SCRIPT_HASH_MUL_C;
    }

    status->checksum += (u32)scale * (u32)status->master_ch.value * CAMERA_SCRIPT_HASH_MUL_MASTER;
    return (s32)status->checksum;
}

s32 CameraScript_Get_0021(void) {
    void *status_raw = &gSubsystemStatus;
    CameraSubsystemState *status = status_raw;
    CameraBitstream *master = &status->master_ch;

    if (status->force_step != 0 || (--master->timer <= 0)) {
        CameraBitstreamCallback cb = (CameraBitstreamCallback)(uintptr_t)master->callback_addr;

        cb(master);
    }

    gAiState_0054 = master->value;
    return gAiState_0054;
}

void CameraScript_Update_0022(void *view_ptr) {
    CameraScriptView *view = view_ptr;
    void *width_raw = kAnimTable_0016;
    const CameraScriptWordSlot *screen_width = width_raw;
    void *height_raw = kAnimTable_0017;
    const CameraScriptWordSlot *screen_height = height_raw;
    s16 half_w_x2;
    s32 i;

    Camera_Calc_0012(view->init_state);
    Math_Calc_0020(&view->mtx_150);
    Math_Calc_0020(&view->view_proj_mtx);

    view->offset_vec.z = 0.0f;
    view->offset_vec.y = 0.0f;
    view->offset_vec.x = 0.0f;
    view->offset_w = CAMERA_SCRIPT_SCALE_ONE;

    Math_Calc_0020(&view->mtx_190);

    view->viewport_w = (f32)screen_width->value;
    view->viewport_h = (f32)screen_height->value;
    view->prev_env_id = -1;
    view->viewport_x = 0.0f;
    view->viewport_y = 0.0f;

    for (i = 0; i < 4; i++) {
        view->tint_rgba[i] = 0U;
        view->target_tint_rgba[i] = 0U;
    }

    view->env_blend_t = CAMERA_SCRIPT_SCALE_ONE;
    view->fog_near = 0x3E3;
    view->prev_fog_near = 0x3E3;
    view->flash_alpha = 0;
    view->shake_level = 0;
    view->view_scale_a = CAMERA_SCRIPT_SCALE_ONE;
    view->view_scale_b = CAMERA_SCRIPT_SCALE_ONE;
    view->far_clip = CAMERA_SCRIPT_DEFAULT_1024;
    view->prev_far_clip = CAMERA_SCRIPT_DEFAULT_1024;
    view->base_fov = CAMERA_SCRIPT_DEFAULT_FOV_REF;
    view->prev_base_fov = CAMERA_SCRIPT_DEFAULT_FOV_REF;

    Camera_Calc_0025(view);

    view->shake_rot_amp = 0.0f;
    view->shake_y_amp = 0.0f;
    CameraScript_InitShakeBlock(&view->shake);

    Camera_Get_0015(view, 0);

    half_w_x2 = (s16)(screen_width->value * 2);
    for (i = 0; i < 2; i++) {
        view->viewports[i].scale_x = half_w_x2;
        view->viewports[i].scale_y = half_w_x2;
        view->viewports[i].depth_scale = 0x3FF;
        view->viewports[i].scale_pad = 0;
        view->viewports[i].trans_x = half_w_x2;
        view->viewports[i].trans_y = half_w_x2;
        view->viewports[i].trans_z = 0;
        view->viewports[i].trans_pad = 0;
    }

    MissionScript_Update_0024(view->mission_script);
    CameraScript_Update_0028(&view->overlay_pool);
    Math_Calc_0020(&view->mtx_ed4);
    Math_Calc_0020(&view->mtx_f14);

    view->view_param_378 = 0;
    view->view_param_37c = 0;
    view->tint_phase = 0;
    gCameraFloat_0051 = 0.0f;
    view->half_width = screen_width->value / 2;
    view->half_height = screen_height->value / 2;

    ListHead_Init(&view->active_texts, 0U, 4U);
    Camera_Update_0041(view);
}

void CameraScript_Update_0023(void *manager_ptr, s32 camera_count) {
    CameraScriptManager *manager = manager_ptr;
    CameraScriptAllocHandle *handle;
    CameraScriptTextNode *texts;
    s32 i;

    manager->prev_view_count = 0;
    manager->layout_change_timer = 0;
    manager->primary_view.player_index = 0;
    CameraScript_Update_0022(&manager->primary_view);
    manager->layout_change_timer = 2;

    ListHead_Init(&manager->free_shakes, 0U, 4U);
    ListHead_Init(&manager->active_shakes, 0U, 4U);

    for (i = 0; i < CAMERA_SCRIPT_SHAKE_POOL_COUNT; i++) {
        CameraScriptShakeBlock *shake = &manager->shake_nodes[i];

        CameraScript_InitShakeBlock(shake);
        CoreList_Get_0002(&manager->free_shakes, (s32)(uintptr_t)shake);
    }

    ListHead_Init(&manager->free_cameras, 0U, 4U);
    ListHead_Init(&manager->active_cameras, 0U, 4U);
    ListHead_Init(&manager->free_texts, 0U, 4U);

    manager->shutdown_flag = 1;
    Hud_Update_0134((s32)(uintptr_t)&manager->primary_view);

    Boot_Update_0017();
    if (manager->cameras_alloc_addr != 0U) {
        Boot_Update_0016(0, (CameraScriptAllocHandle *)(uintptr_t)manager->cameras_alloc_addr);
        manager->cameras_alloc_addr = 0U;
        manager->cameras_data_addr = 0U;
        manager->camera_count = 0;
    }

    Boot_Update_0017();
    if (manager->texts_alloc_addr != 0U) {
        Boot_Update_0016(0, (CameraScriptAllocHandle *)(uintptr_t)manager->texts_alloc_addr);
        manager->texts_alloc_addr = 0U;
        manager->texts_data_addr = 0U;
        manager->text_count = 0;
    }

    if (camera_count != 0) {
        s32 alloc_bytes = camera_count * (s32)sizeof(CameraScriptView);
        s32 handle_addr;
        CameraScriptView *cameras;

        manager->camera_count = camera_count;
        handle_addr = Boot_Update_0012(alloc_bytes, CAMERA_SCRIPT_ALLOC_FLAGS, (s32)(uintptr_t)"Cameras");
        handle = (CameraScriptAllocHandle *)(uintptr_t)(u32)handle_addr;
        manager->cameras_alloc_addr = (u32)handle_addr;
        manager->cameras_data_addr = handle->data_addr;

        cameras = (CameraScriptView *)(uintptr_t)handle->data_addr;
        AnimPose_Get_0096(cameras, 0, alloc_bytes);

        for (i = 0; i < manager->camera_count; i++) {
            cameras[i].player_index = i;
            CoreList_Get_0002(&manager->free_cameras, (s32)(uintptr_t)&cameras[i]);
        }

        Hud_Update_0134((s32)manager->cameras_data_addr);
        manager->shutdown_flag = 0;
    }

    {
        s32 text_bytes = CAMERA_SCRIPT_TEXT_POOL_COUNT * CAMERA_SCRIPT_TEXT_STRIDE;
        s32 text_handle_addr;

        manager->text_count = CAMERA_SCRIPT_TEXT_POOL_COUNT;
        text_handle_addr = Boot_Update_0012(text_bytes, CAMERA_SCRIPT_ALLOC_FLAGS, (s32)(uintptr_t)"Camera Texts");
        handle = (CameraScriptAllocHandle *)(uintptr_t)(u32)text_handle_addr;
        manager->texts_alloc_addr = (u32)text_handle_addr;
        manager->texts_data_addr = handle->data_addr;

        texts = (CameraScriptTextNode *)(uintptr_t)handle->data_addr;
        AnimPose_Get_0096(texts, 0, text_bytes);

        for (i = 0; i < manager->text_count; i++) {
            CoreList_Get_0002(&manager->free_texts, (s32)(uintptr_t)&texts[i]);
        }
    }
}

void CameraScript_Update_0024(void *manager_ptr) {
    CameraScriptManager *manager = manager_ptr;
    CameraScriptView *primary = &manager->primary_view;

    AnimPose_Get_0096(manager, 0, (s32)sizeof(CameraScriptManager));
    ListHead_Init(&manager->free_cameras, 0U, 4U);
    ListHead_Init(&manager->active_cameras, 0U, 4U);
    ListHead_Init(&manager->free_texts, 0U, 4U);

    manager->shutdown_flag = 1;
    manager->cameras_alloc_addr = 0U;
    manager->cameras_data_addr = 0U;
    manager->camera_count = 0;
    manager->texts_alloc_addr = 0U;
    manager->texts_data_addr = 0U;
    manager->text_count = 0;
    manager->layout_change_timer = 2;

    CameraScript_Update_0022(primary);
    Ai_Update_0056(primary);
}

void CameraScript_Update_0025(void *manager_ptr) {
    CameraScriptManager *manager = manager_ptr;
    CameraScriptView *cameras = (CameraScriptView *)(uintptr_t)manager->cameras_data_addr;
    s32 i;

    for (i = 0; i < manager->camera_count; i++) {
        CameraScript_Update_0028(&cameras[i].overlay_pool);
    }

    CameraScript_Update_0028(&manager->primary_view.overlay_pool);
}

s32 CameraScript_Update_0026(void *manager_ptr) {
    CameraScriptManager *manager = manager_ptr;
    CameraScriptView *camera = (CameraScriptView *)(uintptr_t)manager->free_cameras.head;

    if (camera != NULL) {
        CameraScript_Update_0022(camera);
        ListHead_Remove(&manager->free_cameras, camera);
        CoreList_Get_0002(&manager->active_cameras, (s32)(uintptr_t)camera);
    }

    return (s32)(uintptr_t)camera;
}

void CameraScript_Update_0027(s32 manager_addr, s32 camera_addr) {
    CameraScriptManager *manager = (CameraScriptManager *)(uintptr_t)(u32)manager_addr;
    CameraScriptView *camera = (CameraScriptView *)(uintptr_t)(u32)camera_addr;

    ListHead_Remove(&manager->active_cameras, camera);
    CoreList_Get_0001(&manager->free_cameras, camera_addr);
}

void CameraScript_Update_0028(void *pool_ptr) {
    CameraOverlayPool *pool = pool_ptr;
    s32 i;

    ListHead_Init(&pool->active_list, 0U, 4U);
    ListHead_Init(&pool->free_list, 0U, 4U);

    for (i = 0; i < CAMERA_SCRIPT_OVERLAY_SLOTS; i++) {
        CoreList_Get_0002(&pool->free_list, (s32)(uintptr_t)&pool->slots[i]);
    }

    pool->active_count = 0;
}

s16 CameraScript_Update_0029(void) {
    void *ctrl_tail_raw = &gCameraState_0060;
    CameraScriptController *ctrl = ctrl_tail_raw;
    CameraScriptEventToken *event_token = (CameraScriptEventToken *)(uintptr_t)1;
    void *state_102_raw = gCoreState_0102;
    s32 *state_102 = state_102_raw;
    void *state_105_raw = gCoreState_0105;
    s32 *state_105 = state_105_raw;
    void *state_084_raw = gCoreState_0084;
    s32 *state_084 = state_084_raw;
    s16 port;

    ActorFx_Update_0101(&gRenderState_0099, &gCameraState_0057, 8);
    gCoreState_0096 = 2;
    __osSdkHelper_070(&gCoreState_0103, &gCoreState_0098, 1);
    __osSdkHelper_070(&gCoreState_0097, &gCameraState_0058, 1);
    osSetEventMesg(CAMERA_SCRIPT_EVENT_SI, &gCoreState_0103, event_token);
    osContInit(&gCoreState_0103, kCoreTable_0011, &gCoreState_0099);
    osSendMesg(&gCoreState_0097, NULL, CAMERA_SCRIPT_MESG_NOBLOCK);

    gCameraState_0059 = -1;
    kCameraTable_0007[0] = 0U;

    for (port = CAMERA_SCRIPT_PORT_COUNT - 1; port >= 0; port--) {
        state_102[port] = 0;
        state_105[port] = 0;
        state_084[port] = 0;
        CoreCmd_Step_0075((s32)port);
        if (CameraScript_Update_0030(ctrl, (s8)port) != NULL) {
            gCameraState_0059 = port;
            kCameraTable_0007[0]++;
        }
        ctrl--;
    }

    kCoreTable_0010[0] = 1U;
    return gCameraState_0059;
}

void *CameraScript_Update_0030(void *ctrl_ptr, s8 port_index) {
    CameraScriptController *ctrl = ctrl_ptr;
    s32 slot;

    ctrl->port = port_index;
    ctrl->pos.x = 0.0f;
    ctrl->pos.y = 0.0f;
    ctrl->pos.z = 0.0f;
    ctrl->stick_x = 0;
    ctrl->stick_y = 0;
    ctrl->latched_stick_x = 0;
    ctrl->latched_stick_y = 0;
    ctrl->prev_buttons = 0U;
    ctrl->buttons_held = 0U;
    ctrl->buttons_pressed = 0U;
    ctrl->buttons_released = 0U;
    ctrl->buttons_double_tap = 0U;
    ctrl->buttons_repeat = 0U;

    for (slot = 0; slot < CAMERA_SCRIPT_BUTTON_SLOTS; slot++) {
        ctrl->button_timings[slot].tap_count = 0U;
        ctrl->button_timings[slot].idle_timer = 0;
        ctrl->button_timings[slot].repeat_timer = CAMERA_SCRIPT_REPEAT_DELAY;
        ctrl->button_timings[slot].hold_timer = 0U;
    }

    if ((gCoreState_0101[(s32)port_index * 4] & CAMERA_SCRIPT_CONT_NO_RESP) == 0U) {
        ctrl->flags = (u16)(ctrl->flags | CAMERA_SCRIPT_CTRL_CONNECTED);
    } else {
        ctrl->flags = (u16)(ctrl->flags & ~CAMERA_SCRIPT_CTRL_CONNECTED);
    }

    ctrl->rumble_intensity = 0.0f;
    ctrl->rumble_accum = 0.0f;
    ActorFx_Update_0101(ctrl->fx_primary, ctrl->fx_secondary, 3);

    return ((ctrl->flags & CAMERA_SCRIPT_CTRL_CONNECTED) != 0U) ? ctrl : NULL;
}

void CameraScript_Get_0031(void) {
    void *quad_raw = gRenderState_0116;
    CameraScriptQuadVertex *verts = quad_raw;
    s32 i;

    verts[0].x = -1;
    verts[0].z = 1;
    verts[0].tex_s = 0;
    verts[0].tex_t = 0;

    verts[1].x = 1;
    verts[1].z = 1;
    verts[1].tex_s = 0x400;
    verts[1].tex_t = 0;

    verts[2].x = 1;
    verts[2].z = -1;
    verts[2].tex_s = 0x400;
    verts[2].tex_t = 0x400;

    verts[3].x = -1;
    verts[3].z = -1;
    verts[3].tex_s = 0;
    verts[3].tex_t = 0x400;

    for (i = 0; i < CAMERA_SCRIPT_QUAD_VERTICES; i++) {
        verts[i].y = 0;
        verts[i].flag = 0U;
        verts[i].rgba[0] = 0xFFU;
        verts[i].rgba[1] = 0xFFU;
        verts[i].rgba[2] = 0xFFU;
        verts[i].rgba[3] = 0xFFU;
    }
}

void CameraScript_Update_0032(void *world_ptr) {
    CameraScriptWorldState *world = world_ptr;
    void *core_13_raw = kCoreTable_0013;
    CameraScriptWordSlot *core_13 = core_13_raw;
    void *clock_raw = gWorldState_0099;
    CameraScriptClockState *clock = clock_raw;

    core_13->value = 0;
    CoreCmd_Update_0079(0);
    ActorFx_Update_0104(&gRenderState_0099);
    ActorSlot_Update_0038(gRenderState_0108);

    clock->team_mode = 0;
    clock->alt_model_enabled = 0;
    clock->pause_latch = 0;
    gCoreState_0117 = 0;

    Hud_Update_0131();
    Hud_Update_0128();
    CoreCmd_Get_0009();

    world->fade_state = 2U;
    world->next_world_mode = 3;
}
