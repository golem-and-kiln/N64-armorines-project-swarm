/* Per-camera RSP/RDP frame pass setup: viewport, scissor, projection, look-at, Z-buffer/color clear, and fog configuration. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/camera_rsp_rdp_pass.h"

static void AiBehavior_EmitRdpCmd(u32 w0, u32 w1) {
    AiBehaviorRdpCommand *dl_cmd = (AiBehaviorRdpCommand *)(uintptr_t)gBootState_0044;

    gBootState_0044 += (u32)sizeof(AiBehaviorRdpCommand);
    dl_cmd->w0 = w0;
    dl_cmd->w1 = w1;
}

static void AiBehavior_EmitFillRect(s16 ulx, s16 uly, s16 lrx, s16 lry) {
    u32 w0 = AI_BEHAVIOR_RDP_FILLRECT |
             (((u32)(s32)lrx & 0x3FFU) << 14) |
             (((u32)(s32)lry & 0x3FFU) << 2);
    u32 w1 = (((u32)(s32)ulx & 0x3FFU) << 14) |
             (((u32)(s32)uly & 0x3FFU) << 2);

    AiBehavior_EmitRdpCmd(w0, w1);
}

void Ai_Update_0057(void *camera_raw) {
    AiBehaviorCameraView *view = camera_raw;
    void *screen_w_raw = kAnimTable_0016;
    const AiBehaviorIntSlot *screen_w_slot = screen_w_raw;
    void *screen_h_raw = kAnimTable_0017;
    const AiBehaviorIntSlot *screen_h_slot = screen_h_raw;
    void *screen_w_u16_raw = kAiTable_0028;
    const AiBehaviorU16Slot *screen_w_u16_slot = screen_w_u16_raw;
    void *screen_h_u16_raw = kAiTable_0029;
    const AiBehaviorU16Slot *screen_h_u16_slot = screen_h_u16_raw;
    void *buf_idx_raw = kBootTable_0027;
    const AiBehaviorIntSlot *frame_buf_idx = buf_idx_raw;
    void *primary_view_raw = gAiState_0051;
    void *skip_clear_raw = gRenderState_0111;
    const AiBehaviorIntSlot *skip_clear = skip_clear_raw;
    const AiBehaviorRenderTarget *render_target;
    AiBehaviorViewport *vp;
    AiBehaviorLookAt *lookat;
    f32 vp_w;
    f32 vp_h;
    f32 vp_x;
    f32 vp_y;
    f32 scale_x;
    f32 scale_y;
    s16 scissor_ulx;
    s16 scissor_uly;
    s16 scissor_lrx;
    s16 scissor_lry;
    s32 vp_scale_x_fixed;
    s32 vp_scale_y_fixed;
    s32 buf_idx;
    u32 scissor_w0;
    u32 scissor_w1;

    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_PIPESYNC, 0U);
    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RSP_DL, (u32)(uintptr_t)kAiTable_0005);
    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RSP_DL, (u32)(uintptr_t)kAiTable_0006);

    scale_x = view->vp_scale_x;
    scale_y = view->vp_scale_y;
    vp_w = view->viewport_w;
    vp_h = view->viewport_h;
    vp_x = view->viewport_x;
    vp_y = view->viewport_y;

    view->active_scale_x = scale_x;
    view->active_scale_y = scale_y;

    scissor_ulx = (s16)(s32)vp_x;
    scissor_uly = (s16)(s32)vp_y;
    scissor_lrx = (s16)(s32)(vp_x + vp_w);
    scissor_lry = (s16)(s32)(vp_y + vp_h);

    vp_scale_x_fixed = (s32)(2.0f * vp_w * scale_x);
    vp_scale_y_fixed = (s32)(2.0f * vp_h * scale_y);

    if ((s32)scissor_lrx > (screen_w_slot->value - 1)) {
        scissor_lrx = (s16)((s32)screen_w_u16_slot->value - 1);
    }
    if (scissor_ulx < 0) {
        scissor_ulx = 0;
    }
    if (scissor_uly < 0) {
        scissor_uly = 0;
    }
    if ((s32)scissor_lry > (screen_h_slot->value - 1)) {
        scissor_lry = (s16)((s32)screen_h_u16_slot->value - 1);
    }

    render_target = (const AiBehaviorRenderTarget *)(uintptr_t)gCoreState_0112;
    buf_idx = frame_buf_idx->value;

    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RSP_MTX_PROJ_LOAD,
                          (u32)(uintptr_t)&view->proj_mtx[buf_idx]);
    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RSP_MW_PERSPNORM, (u32)view->persp_norm);

    vp = &view->viewports[buf_idx];
    vp->scale_x = (s16)vp_scale_x_fixed;
    vp->scale_y = (s16)vp_scale_y_fixed;
    vp->trans_x = (s16)(s32)((((f64)vp->scale_x * AI_BEHAVIOR_VP_QUARTER_SCALE_D) + (f64)view->viewport_x) *
                             AI_BEHAVIOR_SUBPIXEL_SCALE_D);
    vp->trans_y = (s16)(s32)((((f64)vp->scale_y * AI_BEHAVIOR_VP_QUARTER_SCALE_D) + (f64)view->viewport_y) *
                             AI_BEHAVIOR_SUBPIXEL_SCALE_D);

    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RSP_MOVEMEM_VP, (u32)(uintptr_t)vp);

    scissor_w0 = AI_BEHAVIOR_RDP_SETSCISSOR |
                 (((u32)(s32)((f32)scissor_ulx * AI_BEHAVIOR_SUBPIXEL_SCALE_F) & 0xFFFU) << 12) |
                 ((u32)(s32)((f32)scissor_uly * AI_BEHAVIOR_SUBPIXEL_SCALE_F) & 0xFFFU);
    scissor_w1 = (((u32)(s32)((f32)scissor_lrx * AI_BEHAVIOR_SUBPIXEL_SCALE_F) & 0xFFFU) << 12) |
                 ((u32)(s32)((f32)scissor_lry * AI_BEHAVIOR_SUBPIXEL_SCALE_F) & 0xFFFU);
    AiBehavior_EmitRdpCmd(scissor_w0, scissor_w1);

    lookat = &view->lookat[buf_idx];
    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RSP_MOVEMEM_LOOKATX, (u32)(uintptr_t)&lookat->light_x);
    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RSP_MOVEMEM_LOOKATY, (u32)(uintptr_t)&lookat->light_y);

    Boot_Step_0061();

    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_SETOTHERMODE_TEXTFILT,
                          AI_BEHAVIOR_RDP_TEXTFILT_BILERP);

    if ((camera_raw != primary_view_raw) || (skip_clear->value == 0)) {
        u8 fog_r;
        u8 fog_g;
        u8 fog_b;
        s32 fog_near;
        s32 fog_span;
        s32 fog_mul;
        s32 fog_off;
        u32 fog_rgba;
        u32 fill_rgba5551;

        Boot_Get_0063(AI_BEHAVIOR_CLEAR_PASS_TOKEN);

        AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_PIPESYNC, 0U);
        AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_SETOTHERMODE_CYC, AI_BEHAVIOR_RDP_CYC_FILL);
        AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_SETCIMG_RGBA16 |
                                  ((u32)(screen_w_slot->value - 1) & 0xFFFU),
                              (u32)gAiState_0068);
        AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_PIPESYNC, 0U);
        AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_SETOTHERMODE_CYC, AI_BEHAVIOR_RDP_CYC_FILL);
        AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_SETFILLCOLOR, AI_BEHAVIOR_RDP_FILL_MAX_DEPTH);
        AiBehavior_EmitFillRect(scissor_ulx, scissor_uly, scissor_lrx, scissor_lry);

        fog_r = (u8)(view->fog_color_r & 0xF8U);
        fog_g = (u8)(view->fog_color_g & 0xF8U);
        fog_b = (u8)(view->fog_color_b & 0xF8U);

        if (CoreCmd_Calc_0019() != 0) {
            u32 override_color = (u32)CoreCmd_Get_0035();

            if (override_color != AI_BEHAVIOR_FOG_COLOR_NO_OVERRIDE) {
                fog_b = (u8)(override_color >> 16);
                fog_g = (u8)(override_color >> 8);
                fog_r = (u8)override_color;
            }
        }

        fog_near = (s32)view->fog_near;
        fog_span = AI_BEHAVIOR_FOG_MAX_DEPTH - fog_near;
        fog_mul = AI_BEHAVIOR_FOG_MUL_NUMERATOR / fog_span;
        fog_off = ((AI_BEHAVIOR_FOG_HALF_RANGE - fog_near) * 256) / fog_span;
        fog_rgba = ((u32)fog_r << 24) | ((u32)fog_g << 16) | ((u32)fog_b << 8) | 0xFFU;
        fill_rgba5551 = (((u32)fog_r << 8) & 0xF800U) |
                        (((u32)fog_g << 3) & 0x07C0U) |
                        (((u32)fog_b >> 2) & 0x003EU) |
                        1U;

        AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RSP_GEOM_SET_ALL, AI_BEHAVIOR_RSP_GEOM_FOG);
        AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RSP_MW_FOG,
                              ((u32)fog_mul << 16) | ((u32)fog_off & 0xFFFFU));
        AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_SETFOGCOLOR, fog_rgba);
        AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_SETCIMG_RGBA16 |
                                  ((u32)(screen_w_slot->value - 1) & 0xFFFU),
                              render_target->color_image_addr);
        AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_SETFILLCOLOR,
                              (fill_rgba5551 << 16) | fill_rgba5551);
        AiBehavior_EmitFillRect(scissor_ulx, scissor_uly, scissor_lrx, scissor_lry);
    }

    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_PIPESYNC, 0U);
    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_SETOTHERMODE_RGBDITHER, 0U);
    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_SETOTHERMODE_ADITHER,
                          AI_BEHAVIOR_RDP_ADITHER_NOTPATTERN);
    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_SETOTHERMODE_CYC, AI_BEHAVIOR_RDP_CYC_2CYCLE);

    if (camera_raw != primary_view_raw) {
        Anim_Update_0049((s32)(uintptr_t)camera_raw);
    }

    AiBehavior_EmitRdpCmd(AI_BEHAVIOR_RDP_PIPESYNC, 0U);
}
