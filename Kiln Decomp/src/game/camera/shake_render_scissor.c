/* Camera screen shake sampling, profiled scene render pass dispatch, and viewport scissor stepping. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "camera/shake_render_scissor.h"

static void Camera_BeginProfile(void *timer_raw) {
    CameraProfileTimer *timer = timer_raw;

    timer->active = 0;
    timer->start_count = (u32)__osGetSR();
}

static void Camera_EndProfile(void *timer_raw, s32 *total_calls) {
    CameraProfileTimer *timer = timer_raw;
    void *frame_tag_raw = kCoreTable_0017;
    const CameraIntSlot *frame_tag = frame_tag_raw;
    u32 elapsed_counts = (u32)__osGetSR() - timer->start_count;
    u64 elapsed_us;

    if (frame_tag->value != timer->last_frame_tag) {
        f32 prev_accum = timer->accum_us;
        s32 prev_calls = timer->call_count;

        timer->last_frame_tag = frame_tag->value;
        timer->accum_us = 0.0f;
        timer->call_count = 0;
        timer->prev_accum_us = prev_accum;
        timer->prev_call_count = prev_calls;
        timer->smoothed_avg_us =
            (timer->smoothed_avg_us * CAMERA_PROF_EMA_KEEP) + (prev_accum * CAMERA_PROF_EMA_NEW);
    }

    elapsed_us = ((u64)elapsed_counts * CAMERA_COP0_TICKS_NUM) / CAMERA_COP0_TICKS_DEN;
    (*total_calls)++;
    timer->accum_us += (f32)elapsed_us;
}

static void Camera_EmitRdpCmd(u32 w0, u32 w1) {
    CameraRdpCommand *cmd = (CameraRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static u32 Camera_PackFillRectCoords(u32 x_coord, u32 y_coord, u32 opcode) {
    return opcode | ((x_coord & 0x3FFU) << 14) | ((y_coord & 0x3FFU) << 2);
}

static f32 Camera_ApproachRectComponent(f32 current, f32 target) {
    f32 value = current;

    if (SysInit_Get_0013() != 0) {
        value = target;
    }

    if (value < target) {
        value += CAMERA_RECT_STEP;
        gCameraFloat_0051 = CAMERA_RECT_ACTIVITY_TIMER;
        if (target < value) {
            value = target;
        }
    } else if (target < value) {
        value -= CAMERA_RECT_STEP;
        gCameraFloat_0051 = CAMERA_RECT_ACTIVITY_TIMER;
        if (value < target) {
            value = target;
        }
    }

    return value;
}

void Camera_Update_0001(void *camera_ptr, void *out_shake_ptr) {
    CameraCoreInstance *camera = camera_ptr;
    Vec3f *out_shake = out_shake_ptr;
    f32 target_rot_amp = 0.0f;
    f32 target_y_amp = 0.0f;
    f32 next_rot_amp;
    f32 next_y_amp;

    if (camera->shake_level != 0) {
        f64 level = (f64)camera->shake_level;

        target_rot_amp = (f32)(level * CAMERA_SHAKE_LEVEL_ROT_SCALE);
        target_y_amp = (f32)(level * CAMERA_SHAKE_LEVEL_Y_SCALE);
    } else {
        CameraSectorRef *sector_ref = (CameraSectorRef *)(uintptr_t)camera->sector_addr;
        void *sector_info_raw = RenderSet_Update_0012(&gSceneRegistry, sector_ref);
        const CameraSceneSectorInfo *sector_info = sector_info_raw;

        if (sector_info == NULL) {
            out_shake->x = 0.0f;
            out_shake->y = 0.0f;
            out_shake->z = 0.0f;
            return;
        }

        if ((sector_info->flags_44 & CAMERA_SHAKE_FLAG_WATER_TREMOR) != 0U) {
            target_rot_amp = CAMERA_SHAKE_ROT_ACTIVE_VAL;
            target_y_amp = CAMERA_SHAKE_Y_ACTIVE_VAL;
        }
    }

    next_rot_amp =
        (f32)((f64)camera->shake_rot_amp + ((f64)(target_rot_amp - camera->shake_rot_amp) * CAMERA_SHAKE_ROT_SMOOTH));
    next_y_amp =
        (f32)((f64)camera->shake_y_amp + ((f64)(target_y_amp - camera->shake_y_amp) * CAMERA_SHAKE_Y_SMOOTH));

    camera->shake_rot_amp = next_rot_amp;
    camera->shake_y_amp = next_y_amp;

    out_shake->x = Math_Update_0064(-next_rot_amp * CAMERA_DEG_TO_RAD, next_rot_amp * CAMERA_DEG_TO_RAD);
    out_shake->y = Math_Update_0064(0.0f, camera->shake_y_amp * CAMERA_SHAKE_Y_RANGE_SCALE);
    out_shake->z = Math_Update_0064(-camera->shake_rot_amp * CAMERA_DEG_TO_RAD,
                                    camera->shake_rot_amp * CAMERA_DEG_TO_RAD);
}

void Camera_Update_0002(void *camera_ptr, s32 level_ctx_addr) {
    CameraCoreInstance *camera = camera_ptr;
    CameraLevelContext *level_ctx = (CameraLevelContext *)(uintptr_t)(u32)level_ctx_addr;
    void *world_mode_raw = gWorldState_0097;
    const CameraIntSlot *world_mode = world_mode_raw;
    void *world_flags_raw = gWorldState_0093;
    const CameraUIntSlot *world_flags = world_flags_raw;
    s32 camera_addr = (s32)(uintptr_t)camera_ptr;

    Camera_BeginProfile(gCameraState_0022);
    WorldGrid_Update_0027(level_ctx, camera);
    Camera_EndProfile(gCameraState_0022, &gCameraState_0023);

    Camera_BeginProfile(gCameraState_0055);
    if (CoreCmd_Calc_0019() == 0) {
        ActorSlot_Update_0018(gRenderState_0108, camera);
    }
    Camera_EndProfile(gCameraState_0055, &gCameraState_0056);

    Camera_BeginProfile(gCameraState_0016);
    if (world_mode->value == CAMERA_WORLD_MODE_PLAY) {
        ActorSlot_Update_0025(gRenderState_0108, camera);
    }
    Camera_EndProfile(gCameraState_0016, &gCameraState_0017);

    Camera_BeginProfile(gCameraState_0038);
    RenderSet_Update_0008(level_ctx, camera_addr);
    Camera_EndProfile(gCameraState_0038, &gCameraState_0039);

    Camera_BeginProfile(gCameraState_0009);
    RenderFx_Update_0009(&gRenderState_0107);
    Camera_EndProfile(gCameraState_0009, &gCameraState_0010);

    if (CoreCmd_Calc_0019() == 0) {
        Camera_BeginProfile(gCameraState_0040);
        Anim_Update_0038(&level_ctx->anim_ctx, camera);
        Camera_EndProfile(gCameraState_0040, &gCameraState_0041);
    }

    Camera_BeginProfile(gCameraState_0018);
    WorldGrid_Update_0017(level_ctx, camera);
    Camera_EndProfile(gCameraState_0018, &gCameraState_0019);

    if (CoreCmd_Calc_0019() == 0) {
        Camera_BeginProfile(gCameraState_0031);
        CoreCmd_Update_0002(&camera->effect_manager, camera);
        Camera_EndProfile(gCameraState_0031, &gCameraState_0032);
    }

    Camera_BeginProfile(gCameraState_0033);
    RenderSet_Update_0009(level_ctx_addr, camera_addr);
    Camera_EndProfile(gCameraState_0033, &gCameraState_0034);

    Camera_BeginProfile(gCameraState_0020);
    RenderFx_Update_0005(&gRenderState_0107, camera_addr);
    Camera_EndProfile(gCameraState_0020, &gCameraState_0021);

    if (CoreCmd_Calc_0019() == 0) {
        Camera_BeginProfile(gCameraState_0014);
        if (world_mode->value == CAMERA_WORLD_MODE_PLAY) {
            ActorSlot_Update_0026(gRenderState_0108, camera);
        }
        Camera_EndProfile(gCameraState_0014, &gCameraState_0015);
    }

    if ((world_flags->value & CAMERA_WORLD_FLAG_SCISSOR_BARS) != 0U) {
        u32 rect_right = (u32)(camera->viewport_x + camera->viewport_w);
        u32 rect_bottom = (u32)(camera->viewport_y + camera->viewport_h);
        u32 rect_left = (u32)camera->viewport_x;
        u32 rect_top = (u32)camera->viewport_y;

        Camera_EmitRdpCmd(CAMERA_RDP_PIPESYNC, 0U);
        Camera_EmitRdpCmd(CAMERA_RDP_SETOTHERMODE_H, 0U);
        Camera_EmitRdpCmd(CAMERA_RDP_SETBLENDCOLOR, 0xFFFFFFFFU);
        Camera_EmitRdpCmd(CAMERA_RDP_SETPRIMDEPTH, 0xFFFFFFFFU);
        Camera_EmitRdpCmd(CAMERA_RDP_SETOTHERMODE_L, 4U);
        Boot_Get_0063(CAMERA_BOOT_MODE_OVERLAY);

        Camera_EmitRdpCmd(Camera_PackFillRectCoords(rect_right, rect_bottom, CAMERA_RDP_FILLRECT),
                          Camera_PackFillRectCoords(rect_left, rect_top, 0U));
    }
}

void Camera_Update_0003(void *camera_ptr,
                        f32 target_w,
                        f32 target_h,
                        f32 target_x,
                        f32 target_y) {
    CameraCoreInstance *camera = camera_ptr;

    camera->viewport_w = Camera_ApproachRectComponent(camera->viewport_w, target_w);
    camera->viewport_h = Camera_ApproachRectComponent(camera->viewport_h, target_h);
    camera->viewport_x = Camera_ApproachRectComponent(camera->viewport_x, target_x);
    camera->viewport_y = Camera_ApproachRectComponent(camera->viewport_y, target_y);
}
