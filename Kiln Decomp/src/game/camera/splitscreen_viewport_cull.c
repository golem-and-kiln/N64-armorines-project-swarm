/* Splitscreen viewport layout, cull-bounds aggregation, shake reaping, and profiled camera frame dispatch. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "camera/splitscreen_viewport_cull.h"

static void Camera_BeginProfile(void *timer_raw, s32 *start_count_out) {
    CameraProfileTimer *timer = timer_raw;
    s32 count = __osGetSR();

    timer->active = 0;
    *start_count_out = count;
}

static void Camera_EndProfile(void *timer_raw,
                              const s32 *start_count_in,
                              s32 *call_count_ptr,
                              f32 *accum_us_ptr) {
    CameraProfileTimer *timer = timer_raw;
    void *frame_tag_raw = kCoreTable_0017;
    const CameraIntSlot *frame_tag = frame_tag_raw;
    u32 elapsed_counts = (u32)__osGetSR() - (u32)(*start_count_in);
    u64 elapsed_us;

    if (frame_tag->value != timer->last_frame_tag) {
        f32 prev_accum = *accum_us_ptr;
        s32 prev_calls = *call_count_ptr;

        timer->last_frame_tag = frame_tag->value;
        *accum_us_ptr = 0.0f;
        *call_count_ptr = 0;
        timer->prev_accum_us = prev_accum;
        timer->prev_call_count = prev_calls;
        timer->smoothed_avg_us =
            (timer->smoothed_avg_us * CAMERA_PROF_EMA_KEEP) + (prev_accum * CAMERA_PROF_EMA_NEW);
    }

    elapsed_us = ((u64)elapsed_counts * CAMERA_COP0_TICKS_NUM) / CAMERA_COP0_TICKS_DEN;
    (*call_count_ptr)++;
    *accum_us_ptr += (f32)elapsed_us;
}

static void Camera_EmitRdpCmd(u32 w0, u32 w1) {
    CameraRdpCommand *cmd = (CameraRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static void Camera_ExpandBBox(BBox3f *dst, const BBox3f *src) {
    if (src->min.x < dst->min.x) {
        dst->min.x = src->min.x;
    }
    if (src->min.y < dst->min.y) {
        dst->min.y = src->min.y;
    }
    if (src->min.z < dst->min.z) {
        dst->min.z = src->min.z;
    }
    if (dst->max.x < src->max.x) {
        dst->max.x = src->max.x;
    }
    if (dst->max.y < src->max.y) {
        dst->max.y = src->max.y;
    }
    if (dst->max.z < src->max.z) {
        dst->max.z = src->max.z;
    }
}

static void Camera_EmitFullScreenClear(CameraViewState *view, s32 screen_w, s32 screen_h) {
    void *buf_idx_raw = kBootTable_0027;
    const CameraIntSlot *frame_buf_idx = buf_idx_raw;
    void *vp_scale_x_raw = kAiTable_0028;
    const CameraU16Slot *vp_scale_x = vp_scale_x_raw;
    void *vp_scale_y_raw = kAiTable_0029;
    const CameraU16Slot *vp_scale_y = vp_scale_y_raw;
    const CameraRenderTarget *render_target = (const CameraRenderTarget *)(uintptr_t)gCoreState_0112;
    CameraViewportPair *vp = &view->viewports[frame_buf_idx->value];
    u32 scissor_lrx = (u32)(s32)((f32)(screen_w - 1) * CAMERA_SUBPIXEL_SCALE) & 0xFFFU;
    u32 scissor_lry = (u32)(s32)((f32)(screen_h - 1) * CAMERA_SUBPIXEL_SCALE) & 0xFFFU;
    u32 fill_rect_hi = CAMERA_RDP_FILLRECT |
                       (((u32)screen_w & 0x3FFU) << 14) |
                       (((u32)screen_h & 0x3FFU) << 2);

    Camera_EmitRdpCmd(CAMERA_RDP_PIPESYNC, 0U);
    Camera_EmitRdpCmd(CAMERA_RSP_DL, (u32)(uintptr_t)kAiTable_0005);
    Camera_EmitRdpCmd(CAMERA_RSP_DL, (u32)(uintptr_t)kAiTable_0006);

    vp->scale_x = vp_scale_x->value;
    vp->scale_y = vp_scale_y->value;
    vp->trans_x = vp_scale_x->value;
    vp->trans_y = vp_scale_y->value;

    Camera_EmitRdpCmd(CAMERA_RSP_MOVEMEM_VP, (u32)(uintptr_t)vp);
    Camera_EmitRdpCmd(CAMERA_RDP_SETSCISSOR, (scissor_lrx << 12) | scissor_lry);
    Camera_EmitRdpCmd(CAMERA_RDP_SETCIMG_RGBA16 | ((u32)(screen_w - 1) & 0xFFFU),
                      render_target->color_image_addr);
    Camera_EmitRdpCmd(CAMERA_RDP_SETOTHERMODE_H, CAMERA_RDP_CYC_FILL);
    Camera_EmitRdpCmd(CAMERA_RDP_SETCOMBINE, CAMERA_RDP_COMBINE_SOLID_LO);
    Camera_EmitRdpCmd(CAMERA_RDP_SETOTHERMODE_L, 0U);
    Camera_EmitRdpCmd(CAMERA_RDP_SETFILLCOLOR, CAMERA_RDP_FILL_BLACK_RGBA5551);
    Camera_EmitRdpCmd(fill_rect_hi, 0U);

    SwarmGlobals_ClearIndices();
}

void Camera_Update_0004(void *manager_ptr) {
    CameraManager *manager = manager_ptr;
    void *width_raw = kAnimTable_0016;
    const CameraIntSlot *screen_w_slot = width_raw;
    void *height_raw = kAnimTable_0017;
    const CameraIntSlot *screen_h_slot = height_raw;
    void *bounds_a_raw = gCameraState_0027;
    BBox3f *bounds_a_global = bounds_a_raw;
    void *bounds_b_raw = gWorldState_0077;
    BBox3f *bounds_b_global = bounds_b_raw;
    void *default_surface_raw = kWorldTable_0028;
    const CameraIntSlot *default_surface = default_surface_raw;
    f32 max_x = (f32)screen_w_slot->value;
    f32 min_x = 0.0f;
    f32 max_y = (f32)screen_h_slot->value;
    f32 min_y = 0.0f;
    f32 span_w;
    f32 half_w;
    f32 span_h;
    f32 half_h;
    CameraShakeNode *shake;
    CameraViewState *view;

    if (manager->active_views.count >= 2U) {
        min_y = CAMERA_SPLIT_MARGIN_TOP;
        max_y -= CAMERA_SPLIT_MARGIN_BOTTOM;
        min_x = CAMERA_SPLIT_MARGIN_LEFT;
        max_x -= CAMERA_SPLIT_MARGIN_RIGHT;
    }

    span_w = max_x - min_x;
    half_w = span_w * CAMERA_HALF_SCALE;
    span_h = max_y - min_y;
    half_h = span_h * CAMERA_HALF_SCALE;

    shake = (CameraShakeNode *)(uintptr_t)gCameraState_0062;
    while (shake != NULL) {
        CameraShakeNode *next_shake = (CameraShakeNode *)(uintptr_t)shake->prev_addr;
        u32 x_done = (u32)Ai_Update_0050(&shake->axis_x);
        u32 y_done = (u32)Ai_Update_0050(&shake->axis_y);
        u32 z_done = (u32)Ai_Update_0050(&shake->axis_z);

        if (x_done != 0U && y_done != 0U && z_done > 0U) {
            ListHead_Remove(&manager->active_shakes, shake);
            CoreList_Get_0001(&manager->free_shakes, (s32)(uintptr_t)shake);
        }
        shake = next_shake;
    }

    manager->primary_view.viewport_w = (f32)screen_w_slot->value;
    manager->primary_view.viewport_h = (f32)screen_h_slot->value;
    manager->primary_view.viewport_x = 0.0f;
    manager->primary_view.viewport_y = 0.0f;

    view = (CameraViewState *)(uintptr_t)manager->active_views.head;
    if (CoreCmd_Calc_0019() == 0) {
        switch (manager->active_views.count) {
            case 1U:
                Camera_Update_0003(view, span_w, span_h, 0.0f, 0.0f);
                break;
            case 2U:
                if (gCameraState_0063 != 0U) {
                    Camera_Update_0003(view, half_w, span_h, min_x + half_w, min_y);
                    view = (CameraViewState *)(uintptr_t)view->next_addr;
                    Camera_Update_0003(view, half_w, span_h, min_x, min_y);
                } else {
                    Camera_Update_0003(view, span_w, half_h, min_x, min_y + half_h);
                    view = (CameraViewState *)(uintptr_t)view->next_addr;
                    Camera_Update_0003(view, span_w, half_h, min_x, min_y);
                }
                break;
            case 3U:
                Camera_Update_0003(view, half_w, half_h, min_x, min_y);
                view = (CameraViewState *)(uintptr_t)view->next_addr;
                Camera_Update_0003(view, half_w, half_h, min_x + half_w, min_y);
                view = (CameraViewState *)(uintptr_t)view->next_addr;
                Camera_Update_0003(view, half_w, half_h, min_x, min_y + half_h);
                break;
            case 4U:
                Camera_Update_0003(view, half_w, half_h, min_x, min_y);
                view = (CameraViewState *)(uintptr_t)view->next_addr;
                Camera_Update_0003(view, half_w, half_h, min_x + half_w, min_y);
                view = (CameraViewState *)(uintptr_t)view->next_addr;
                Camera_Update_0003(view, half_w, half_h, min_x, min_y + half_h);
                view = (CameraViewState *)(uintptr_t)view->next_addr;
                Camera_Update_0003(view, half_w, half_h, min_x + half_w, min_y + half_h);
                break;
            default:
                break;
        }
    } else if (view != NULL) {
        view->viewport_w = (f32)screen_w_slot->value;
        view->viewport_h = (f32)screen_h_slot->value;
        view->viewport_x = 0.0f;
        view->viewport_y = 0.0f;
    }

    *bounds_a_global = manager->primary_view.primary_bounds;
    *bounds_b_global = manager->primary_view.secondary_bounds;
    gWorldState_0080 = default_surface->value;

    Ai_Update_0056(&manager->primary_view);

    view = (CameraViewState *)(uintptr_t)manager->active_views.head;
    if (view != NULL) {
        Ai_Update_0056(view);
        *bounds_a_global = view->primary_bounds;
        *bounds_b_global = view->secondary_bounds;
        gWorldState_0080 = view->floor_surface_id;
        view = (CameraViewState *)(uintptr_t)view->next_addr;
    }

    if (CoreCmd_Calc_0019() == 0) {
        while (view != NULL) {
            Ai_Update_0056(view);
            Camera_ExpandBBox(bounds_a_global, &view->primary_bounds);
            Camera_ExpandBBox(bounds_b_global, &view->secondary_bounds);
            gWorldState_0080 |= view->floor_surface_id;
            view = (CameraViewState *)(uintptr_t)view->next_addr;
        }
    }

    if (manager->prev_view_count != manager->active_views.count) {
        manager->layout_change_timer = CAMERA_LAYOUT_TIMER_RESET;
        manager->prev_view_count = manager->active_views.count;
    } else if (manager->layout_change_timer != 0) {
        manager->layout_change_timer--;
    }
}

void Camera_Update_0005(void *manager_ptr, s32 level_ctx_addr) {
    CameraManager *manager = manager_ptr;
    void *cam_timer_24_raw = gCameraState_0024;
    CameraProfileTimer *cam_timer_24 = cam_timer_24_raw;
    void *cam_timer_35_raw = gCameraState_0035;
    CameraProfileTimer *cam_timer_35 = cam_timer_35_raw;
    void *alert_msg_raw = kCameraTable_0004;
    CameraIntSlot *alert_msg = alert_msg_raw;
    void *alert_color_raw = kCameraTable_0005;
    CameraIntSlot *alert_color = alert_color_raw;
    void *world_cutscene_raw = gWorldState_0098;
    const CameraIntSlot *world_cutscene = world_cutscene_raw;
    void *frame_timing_raw = kCameraTable_0008;
    const CameraFrameTiming *frame_timing = frame_timing_raw;
    void *width_raw = kAnimTable_0016;
    const CameraIntSlot *screen_w_slot = width_raw;
    void *height_raw = kAnimTable_0017;
    const CameraIntSlot *screen_h_slot = height_raw;
    void *ai_render_flag_raw = gAiState_0053;
    const CameraIntSlot *ai_render_flag = ai_render_flag_raw;
    CameraViewState *view;

    Camera_BeginProfile(gCameraState_0024, &gCameraState_0025);

    manager->primary_view.tint_rgba[0] = 0U;
    manager->primary_view.tint_rgba[1] = 0U;
    manager->primary_view.tint_rgba[2] = 0U;
    alert_msg->value = 0;
    alert_color->value = 0;

    if (manager->cameras_alloc_addr != 0U) {
        CameraAllocHandle *cameras_alloc = (CameraAllocHandle *)(uintptr_t)manager->cameras_alloc_addr;

        Boot_Update_0020(NULL, cameras_alloc);
    }

    if (world_cutscene->value != 0 || manager->active_views.count == 3U) {
        gCameraFloat_0051 = CAMERA_CLEAR_TIMER_RESET;
    }

    if (gCameraFloat_0051 != 0.0f) {
        gCameraFloat_0051 -= frame_timing->frame_step;
    }

    if ((f64)gCameraFloat_0051 < 0.0) {
        gCameraFloat_0051 = 0.0f;
    }

    if (gCameraFloat_0051 != 0.0f) {
        view = (CameraViewState *)(uintptr_t)manager->active_views.head;
        if (view != NULL) {
            Camera_EmitFullScreenClear(view, screen_w_slot->value, screen_h_slot->value);
        }
    }

    Camera_EndProfile(gCameraState_0024,
                      &gCameraState_0025,
                      &gCameraState_0026,
                      &cam_timer_24->accum_us);

    view = (CameraViewState *)(uintptr_t)manager->active_views.head;
    while (view != NULL) {
        void *timer_48_raw = gCameraState_0048;
        CameraProfileTimer *timer_48 = timer_48_raw;
        void *timer_45_raw = gCameraState_0045;
        CameraProfileTimer *timer_45 = timer_45_raw;
        void *timer_42_raw = gCameraState_0042;
        CameraProfileTimer *timer_42 = timer_42_raw;
        void *timer_11_raw = gCameraState_0011;
        CameraProfileTimer *timer_11 = timer_11_raw;
        void *timer_28_raw = gCameraState_0028;
        CameraProfileTimer *timer_28 = timer_28_raw;
        void *timer_52_raw = gCameraState_0052;
        CameraProfileTimer *timer_52 = timer_52_raw;

        Camera_BeginProfile(timer_48, &timer_48->start_count);
        Ai_Update_0057(view);
        Camera_EndProfile(timer_48, &timer_48->start_count, &gCameraState_0049, &gCameraFloat_0050);

        if (ai_render_flag->value != 0) {
            Camera_BeginProfile(timer_45, &timer_45->start_count);
            Camera_Update_0002(view, level_ctx_addr);
            Camera_EndProfile(timer_45, &timer_45->start_count, &gCameraState_0046, &gCameraFloat_0047);
        }

        Camera_BeginProfile(timer_42, &timer_42->start_count);
        Ai_Update_0054(view);
        Camera_EndProfile(timer_42, &timer_42->start_count, &gCameraState_0043, &gCameraFloat_0044);

        Camera_BeginProfile(timer_11, &timer_11->start_count);
        Camera_Update_0009((s32)(uintptr_t)manager, view);
        Camera_EndProfile(timer_11, &timer_11->start_count, &gCameraState_0012, &gCameraFloat_0013);

        Camera_BeginProfile(timer_28, &timer_28->start_count);
        MissionScript_Get_0030(&view->mission_script);
        Camera_EndProfile(timer_28, &timer_28->start_count, &gCameraState_0029, &gCameraFloat_0030);

        Camera_BeginProfile(timer_52, &timer_52->start_count);
        Camera_Update_0006(view);
        Camera_EndProfile(timer_52, &timer_52->start_count, &gCameraState_0053, &gCameraFloat_0054);

        if (CoreCmd_Calc_0019() != 0) {
            view = NULL;
        } else {
            view = (CameraViewState *)(uintptr_t)view->next_addr;
        }
    }

    Camera_BeginProfile(gCameraState_0035, &gCameraState_0036);

    Ai_Update_0057(&manager->primary_view);
    if (manager->active_views.count == 0U) {
        Ai_Update_0054(&manager->primary_view);
    }
    Camera_Update_0009((s32)(uintptr_t)manager, &manager->primary_view);

    if (alert_msg->value != 0) {
        f32 scale_x = (f32)screen_w_slot->value * CAMERA_BANNER_INV_REF_W;
        f32 scale_y = (f32)screen_h_slot->value * CAMERA_BANNER_INV_REF_H;
        s16 pos_y = (s16)(s32)((f32)(screen_h_slot->value / 2) - (scale_y * CAMERA_BANNER_Y_OFFSET));

        Ai_Update_0005(alert_color->value);
        Ai_Update_0034(alert_msg->value, 0, CAMERA_BANNER_X_POS, pos_y, scale_x, scale_y, 1);
    }

    view = (CameraViewState *)(uintptr_t)manager->active_views.head;
    if (view != NULL) {
        if (gActorFreezeFlag == 1U) {
            ActorSlot_Update_0029(gRenderState_0108, view);
        } else if (CoreCmd_Stub_0098(gWorldState_0099) != NULL) {
            ActorSlot_Update_0019(view, (s32)(uintptr_t)CoreCmd_Calc_0099(gWorldState_0099));
        }
    }

    MissionScript_Get_0030(&manager->primary_view.mission_script);

    Camera_EndProfile(gCameraState_0035,
                      &gCameraState_0036,
                      &gCameraState_0037,
                      &cam_timer_35->accum_us);
}
