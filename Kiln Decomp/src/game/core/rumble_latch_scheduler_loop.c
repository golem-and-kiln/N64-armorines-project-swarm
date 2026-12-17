/* Controller rumble latch, RDP frame setup, credits scroll rendering, and scheduler main loop. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/rumble_latch_scheduler_loop.h"

#define CORE_CTRL_PORT_COUNT            4
#define CORE_CTRL_FLAG_RUMBLE_ACTIVE    0x0004U
#define CORE_MENU_STACK_OFFSET          0x2000U

#define CORE_RDP_CMD_MOVEWORD           0xDB060000U
#define CORE_RDP_CMD_MOVEMEM_VP         0xDC080008U
#define CORE_RDP_CMD_DL                 0xDE000000U
#define CORE_RDP_CMD_SETOTHERMODE_L     0xE200001CU
#define CORE_RDP_CMD_SETOTHERMODE_H     0xE3000A01U
#define CORE_RDP_CMD_SETSCISSOR         0xED000000U
#define CORE_RDP_CMD_FILLRECT           0xF6000000U
#define CORE_RDP_CMD_SETFILLCOLOR       0xF7000000U
#define CORE_RDP_CMD_SETCOMBINE         0xFCFFFFFFU
#define CORE_RDP_CMD_SETZIMG            0xFE000000U
#define CORE_RDP_CMD_SETCIMG_RGBA16     0xFF100000U
#define CORE_RDP_CYCLE_TYPE_FILL        0x00300000U
#define CORE_RDP_COMBINE_LO_SOLID       0xFFFE793CU
#define CORE_RDP_FILL_COLOR_BLACK16     0x00010001U

#define CORE_GFX_TASK_TYPE              1U
#define CORE_GFX_TASK_STATE             0x23U
#define CORE_GFX_UCODE_SIZE             0x1000U
#define CORE_GFX_UCODE_DATA_SIZE        0x0800U
#define CORE_GFX_YIELD_DATA_SIZE        0x0C00U

#define CORE_SC_MSG_DONE                1
#define CORE_SC_MSG_FRAME               2
#define CORE_SC_MSG_PRE_NMI             4

#define CORE_WORLD_MODE_PRE_NMI         0x11
#define CORE_FADE_IDLE                  0U
#define CORE_FADE_IN                    1U
#define CORE_FADE_OUT                   2U

static const u32 kCoreMenuTintTable[5] = {
    0x38383800U,
    0x38383800U,
    0xFFFFFF00U,
    0xFFFFFF00U,
    0x00007F00U,
};

static const u8 kCoreRspBootUcode[0xD0] = {0};
static const u8 kCoreGfxUcodeText[CORE_GFX_UCODE_SIZE] = {0};

static void *CoreCmd_AddrToPtr(u32 addr) {
    CoreByteView *view = (CoreByteView *)(uintptr_t)addr;

    return view;
}

static s32 CoreCmd_FloatToBits(f32 value) {
    s32 bits = 0;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void CoreCmd_EmitRdpCommand(CoreRdpCommand **cursor, u32 w0, u32 w1) {
    CoreRdpCommand *cmd = *cursor;

    cmd->w0 = w0;
    cmd->w1 = w1;
    *cursor = cmd + 1;
}

static u32 CoreCmd_PackScissorLowerRight(s32 width, s32 height) {
    u32 x_lr = (u32)(s32)((f32)(width - 1) * 4.0f) & 0xFFFU;
    u32 y_lr = (u32)(s32)((f32)(height - 1) * 4.0f) & 0xFFFU;

    return (x_lr << 12) | y_lr;
}

void CoreCmd_Update_0079(s32 enable_rumble) {
    void *ports_raw = &gActorState_0074;
    CoreControllerEntry *ports = ports_raw;
    s32 port;

    for (port = 0; port < CORE_CTRL_PORT_COUNT; port++) {
        CoreCmd_Update_0051(&ports[port], enable_rumble);
    }

    if (enable_rumble == 0) {
        ActorFx_Update_0104(&gRenderState_0099);
    }
}

void CoreCmd_Update_0080(void) {
    void *flags_raw = gCoreState_0095;
    const CorePortFlagsSlot *port_flags = flags_raw;
    void *saved_raw = gCoreState_0104;
    s32 *saved_rumble = saved_raw;
    void *save_flag_raw = kCoreTable_0012;
    s32 *rumble_saved_flag = save_flag_raw;
    s32 port;

    for (port = 0; port < CORE_CTRL_PORT_COUNT; port++) {
        saved_rumble[port] = (s32)((port_flags[port].flags >> 2) & 1U);
    }

    ActorFx_Update_0104(&gRenderState_0099);
    CoreCmd_Update_0052();
    *rumble_saved_flag = 1;
}

void CoreCmd_Update_0081(void) {
    void *save_flag_raw = kCoreTable_0012;
    s32 *rumble_saved_flag = save_flag_raw;

    if (*rumble_saved_flag != 0) {
        void *flags_raw = gCoreState_0095;
        CorePortFlagsSlot *port_flags = flags_raw;
        void *saved_raw = gCoreState_0104;
        const s32 *saved_rumble = saved_raw;
        s32 port;

        CoreCmd_Update_0052();
        for (port = 0; port < CORE_CTRL_PORT_COUNT; port++) {
            if (saved_rumble[port] != 0) {
                port_flags[port].flags = (u16)(port_flags[port].flags | CORE_CTRL_FLAG_RUMBLE_ACTIVE);
            }
        }
        ActorFx_Update_0104(&gRenderState_0099);
        *rumble_saved_flag = 0;
    }
}

void CoreCmd_Step_0082(void) {
    void *sfx_flag_raw = kCoreTable_0016;
    s32 *sfx_enabled = sfx_flag_raw;

    *sfx_enabled = 0;
}

void CoreCmd_Get_0083(void) {
    void *sfx_flag_raw = kCoreTable_0016;
    s32 *sfx_enabled = sfx_flag_raw;

    *sfx_enabled = 1;
}

void CoreCmd_Update_0084(s32 mission_queue_addr) {
    s32 has_active_slot = 0;
    s32 has_unready_slot = 0;
    s32 has_busy_slot = 0;
    s32 slot;

    MissionText_Update_0120();
    for (slot = 0; slot < CORE_CTRL_PORT_COUNT; slot++) {
        if (MissionText_Get_0128(slot) != -2) {
            s32 text_state = 0;
            u32 text_timer = 0U;

            has_active_slot = 1;
            if (MissionText_Get_0139(slot) != 0) {
                has_busy_slot = 1;
            } else if (MissionText_Get_0131(slot, &text_state) != 0) {
                has_busy_slot = 1;
            } else if (MissionText_Get_0132(slot, &text_timer) != 0) {
                has_busy_slot = 1;
            } else if ((text_state == 0 || text_timer < MissionText_Stub_0147(0x14)) &&
                       MissionScript_Update_0255(slot) == 0) {
                has_unready_slot = 1;
            }
        }
    }

    if (gCoreState_0146 != 0 &&
        (has_active_slot == 0 ||
         has_busy_slot != 0 ||
         has_unready_slot != 0 ||
         (gCoreState_0080 & 0x1000) != 0)) {
        MissionScript_Update_0025(CoreCmd_AddrToPtr((u32)mission_queue_addr),
                                  &gCoreState_0002,
                                  0,
                                  (s32)(uintptr_t)gActorState_0073,
                                  0);
        return;
    }

    gCoreState_0145 = 1;
}

void CoreCmd_Update_0085(void *world_ptr) {
    CoreWorldState *world = world_ptr;
    void *clear_flag_raw = kCoreTable_0008;
    s32 *clear_flag = clear_flag_raw;
    s32 scene_slot;

    *clear_flag = 0;
    scene_slot = RenderSet_Get_0010(gSceneRegistry, 0xCE7);
    if (scene_slot != -1) {
        void *buf_idx_raw = kBootTable_0027;
        const s32 *buf_idx = buf_idx_raw;
        void *fixed_mtx_raw = &gCoreState_0106;
        CoreFixedMtx *fixed_mtx_table = fixed_mtx_raw;
        void *width_raw = kAnimTable_0016;
        const s32 *screen_width = width_raw;
        uintptr_t text_slot_addr = CORE_OVERLAY_TEXT_PTR_ADDR;
        const CoreOverlayPtrSlot *text_slot = (const CoreOverlayPtrSlot *)text_slot_addr;
        Matrix4f model_mtx;
        s32 render_handle;

        Ai_Update_0057(gAiState_0051);
        Math_Calc_0027(&model_mtx, 0, CoreCmd_FloatToBits(-100.0f), CoreCmd_FloatToBits(-500.0f));
        Math_Update_0044(&model_mtx, CoreCmd_FloatToBits(world->logo_angle * 0.174532949924469f));
        Math_Calc_0048(&model_mtx);
        CoreCtx_Calc_0026(&model_mtx, &fixed_mtx_table[*buf_idx]);

        render_handle = RenderSet_Update_0035(gSceneRegistry, scene_slot);
        SwarmGlobals_ResetState();
        CoreCtx_Update_0016(render_handle,
                            (s32)(uintptr_t)&fixed_mtx_table[*buf_idx],
                            (s32)(uintptr_t)kCoreMenuTintTable,
                            0,
                            -1);
        CoreCtx_Update_0014();
        CoreCmd_Update_0093(world,
                            0,
                            CoreCmd_AddrToPtr(text_slot->addr),
                            *screen_width / 2,
                            0xBE,
                            0xA,
                            0.800000011920929f,
                            1.0f);
    }
}

void CoreCmd_Update_0086(void *world_ptr, s32 scene_id) {
    void *width_raw = kAnimTable_0016;
    const s32 *screen_width_ptr = width_raw;
    void *height_raw = kAnimTable_0017;
    const s32 *screen_height_ptr = height_raw;
    s32 screen_width = *screen_width_ptr;
    s32 screen_height = *screen_height_ptr;
    CoreRenderTargetDesc *render_target = (CoreRenderTargetDesc *)(uintptr_t)gCoreState_0112;
    CoreRdpCommand *dl_cursor;
    u32 set_cimg_cmd;
    u32 fill_rect_cmd;
    s32 img_width = 0;
    s32 img_height = 0;

    CoreCmd_Update_0110(world_ptr, 0, screen_width, 0, screen_height);

    dl_cursor = (CoreRdpCommand *)(uintptr_t)gBootState_0044;
    set_cimg_cmd = CORE_RDP_CMD_SETCIMG_RGBA16 | ((u32)(screen_width - 1) & 0xFFFU);
    fill_rect_cmd = CORE_RDP_CMD_FILLRECT |
                    (((u32)screen_width & 0x3FFU) << 14) |
                    (((u32)screen_height & 0x3FFU) << 2);

    CoreCmd_EmitRdpCommand(&dl_cursor,
                           CORE_RDP_CMD_SETSCISSOR,
                           CoreCmd_PackScissorLowerRight(screen_width, screen_height));
    CoreCmd_EmitRdpCommand(&dl_cursor, set_cimg_cmd, render_target->color_image_addr);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_SETOTHERMODE_H, CORE_RDP_CYCLE_TYPE_FILL);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_SETCOMBINE, CORE_RDP_COMBINE_LO_SOLID);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_SETOTHERMODE_L, 0U);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_SETFILLCOLOR, CORE_RDP_FILL_COLOR_BLACK16);
    CoreCmd_EmitRdpCommand(&dl_cursor, fill_rect_cmd, 0U);
    gBootState_0044 = (u32)(uintptr_t)dl_cursor;

    Ai_Update_0025(scene_id, 0, &img_width, &img_height);
    if (img_width != 0 && img_height != 0) {
        Ai_Update_0006(0xFF);
        Ai_Update_0034(scene_id,
                       0,
                       0,
                       0,
                       (f32)screen_width / (f32)img_width,
                       (f32)screen_height / (f32)img_height,
                       1);
    }
}

void CoreCmd_Update_0087(void) {
    void *width_raw = kAnimTable_0016;
    const s32 *screen_width_ptr = width_raw;
    void *height_raw = kAnimTable_0017;
    const s32 *screen_height_ptr = height_raw;
    uintptr_t table_slot_addr = CORE_CREDITS_LINES_PTR_ADDR;
    const CoreOverlayPtrSlot *lines_ptr_slot = (const CoreOverlayPtrSlot *)table_slot_addr;
    const CoreOverlayLineTable *line_table = (const CoreOverlayLineTable *)(uintptr_t)lines_ptr_slot->addr;
    s32 line_idx = gCoreState_0109;
    f32 scroll_y = gCoreFloat_0137;
    s32 screen_height;

    AudioMix_Update_0039();
    Ai_Update_0001();
    Ai_Get_0030(1.0f, 1.0f);

    do {
        u32 line_addr = line_table->lines[line_idx];

        if (line_addr != 0U) {
            f64 y_double = (f64)scroll_y;
            f32 alpha_f;
            s32 alpha;

            if (y_double < 0.0) {
                alpha_f = 0.0f;
            } else if (y_double > 16.0) {
                alpha_f = 256.0f;
            } else {
                alpha_f = (f32)(y_double * 16.0);
            }

            if (alpha_f > 255.0f) {
                alpha_f = 255.0f;
            }

            alpha = (s32)alpha_f;
            Ai_Get_0029(0xFF, 0xFF, 0xFF, alpha, alpha, alpha);

            if (y_double >= 0.0) {
                s32 screen_width = *screen_width_ptr;
                s32 cur_height = *screen_height_ptr;
                s32 text_len = MissionScript_Get_0018(CoreCmd_AddrToPtr(line_addr));
                f32 pos_x = (f32)((screen_width * 14) / 320);
                f32 pos_y = (f32)(s32)scroll_y;
                f32 scale_x = (f32)((f64)screen_width * 0.0025000000000000005);
                f32 scale_y = (f32)((f64)cur_height * 0.004166666666666667);

                Ai_Update_0033((s32)line_addr,
                               CoreCmd_FloatToBits(pos_x),
                               CoreCmd_FloatToBits(pos_y),
                               CoreCmd_FloatToBits(scale_x),
                               CoreCmd_FloatToBits(scale_y),
                               1,
                               alpha,
                               gAudioState_0018,
                               text_len);
            }
            line_idx++;
        }

        screen_height = *screen_height_ptr;
        scroll_y = (f32)((f64)scroll_y + ((f64)screen_height * 0.041666666666666664));
    } while (scroll_y <= (f32)screen_height);
}

void CoreCmd_Update_0088(void *world_ptr) {
    CoreWorldState *world = world_ptr;
    u8 *menu_stack_base = gCoreState_0037;
    void *menu_stack_top = &menu_stack_base[CORE_MENU_STACK_OFFSET];
    void *menu_stack_size_raw = kCoreTable_0027;
    const s32 *menu_stack_size = menu_stack_size_raw;
    void *clock_raw = gWorldState_0099;
    CoreClockState *clock = clock_raw;
    void *task_count_raw = kCoreTable_0033;
    const u32 *task_count_ptr = task_count_raw;
    u32 task_count;

    __osSdkHelper_070(&gCoreState_0124, &gCoreState_0136, 0x1000);
    AnimPose_Get_0096(gCoreState_0037, 7, CORE_MENU_STACK_OFFSET);
    Menu_Update_0075(&gMenuState_0079, menu_stack_top, *menu_stack_size, 0, 1);
    Menu_Update_0076(&gMenuState_0079, &gCoreState_0139, (s32)(uintptr_t)&gCoreState_0124);

    world->prev_state_id = -1;
    Menu_Get_0002(world);
    gBootState_0044 = 0U;
    guMtxIdent(&gCoreState_0131);

    if (gCoreState_0146 != 0) {
        SysInit_Get_0011();
        MissionScript_Update_0193(gWorldState_0093);
    }

    CoreCmd_Get_0009();
    CameraScript_Get_0031();
    LevelLoad_Update_0051(world->light_state);

    world->transition_locked = 0;
    world->worker_boot_pending = 1;
    world->init_clear_flag = 0;
    world->clock_pause = 0;
    world->script_substate = 0;

    CoreCmd_Update_0104(gWorldState_0099);
    clock->mission_reset_flag = 0;
    gCoreState_0117 = 0;
    clock->schedule_reset_flag = 0;

    task_count = *task_count_ptr;
    if (task_count != 0U) {
        void *fb_raw = gCoreState_0155;
        const u32 *framebuffers = fb_raw;
        u32 idx;

        for (idx = 0U; idx < task_count; idx++) {
            u32 prev_idx = (idx + (task_count - 1U)) % task_count;
            u32 next_idx = (idx + (task_count + 1U)) % task_count;
            CoreFrameTask *task = &world->frame_tasks[idx];

            task->msg_type = CORE_SC_MSG_FRAME;
            task->framebuffer_addr = framebuffers[idx];
            task->prev_addr = (u32)(uintptr_t)&world->frame_tasks[prev_idx];
            task->next_addr = (u32)(uintptr_t)&world->frame_tasks[next_idx];
            Anim_Stub_0057(task);
        }
    }

    CoreCmd_Get_0108(world);
    Hud_Update_0110();
}

void CoreCmd_Update_0089(void *world_ptr) {
    CoreWorldState *world = world_ptr;
    void *fb_raw = gCoreState_0155;
    const u32 *framebuffers = fb_raw;
    void *timing_raw = gCoreState_0129;
    CoreTimingConfig *timing = timing_raw;
    void *task_count_raw = kCoreTable_0033;
    const u32 *task_count_ptr = task_count_raw;
    void *width_raw = kAnimTable_0016;
    const s32 *screen_width = width_raw;
    void *height_raw = kAnimTable_0017;
    const s32 *screen_height = height_raw;
    u32 task_count;
    u32 idx;
    s32 menu_mode;

    CoreTable_Update_0024();
    osCreateViManager(0xFE);
    __osSdkHelper_066(1.0f);
    __osSdkHelper_062(0);
    __osSdkHelper_058(1);

    while ((u32)(gCoreState_0003 - 1) >= 2U) {
    }

    MissionText_Get_0115(&gCoreState_0152);
    MissionText_Update_0114(&gCoreState_0152);
    __osSdkHelper_067(CoreCmd_AddrToPtr(framebuffers[0]));

    timing->frame_rate = (gCoreState_0003 == 0) ? 50.0f : 60.0f;
    gCoreState_0138 = 0U;
    CameraScript_Get_0006();

    gCoreState_0134 = 2;
    gCoreState_0126 = 0;
    gCoreState_0133 = 0;
    gCoreState_0111 = 0;
    gCoreState_0122 = 0;
    gCoreState_0128 = 0;
    gCoreState_0140 = 0;
    gCoreState_0141 = 0;
    gCoreState_0142 = 0;
    gCoreState_0110 = 0;
    timing->displayed_fb_addr = 0;
    gCoreState_0127 = 0;

    CoreCmd_Update_0088(world);

    task_count = *task_count_ptr;
    for (idx = 0U; idx < task_count; idx++) {
        s32 pixel_count = (*screen_width) * (*screen_height);

        AnimPose_Get_0096(CoreCmd_AddrToPtr(framebuffers[idx]), 0, pixel_count * 2);
    }

    CameraScript_Update_0024(world->camera_script_state);
    LevelLoad_Update_0061(world->glyph_pool);
    WorldEvt_Update_0001();
    world->scene_script_id = 0x4F588C;
    CameraScript_Update_0023(world->camera_script_state, 0);
    LevelLoad_Update_0059(world->glyph_pool, 0, 0);
    LevelLoad_Update_0024(gSceneRegistry, world->scene_script_id);

    if (kCoreTable_0011[0] == 0U) {
        CameraScript_Update_0029();
    }

    LevelLoad_Update_0068(world->glyph_mapper);
    MissionText_Update_0125();

    gCoreState_0125 = 3;
    gCoreState_0143 = 0;
    gCoreState_0145 = 0;
    gCoreState_0132 = 0;
    gCoreState_0144 = 1;
    gCoreState_0135 = 0;

    CoreCmd_Get_0076();
    if (SysInit_Get_0013() != 0) {
        menu_mode = 0xC;
    } else {
        Hud_Update_0122(-1);
        menu_mode = 0;
    }

    Menu_Update_0004(world, menu_mode);
    __osSdkHelper_058(0);

    for (;;) {
        void *msg_raw;
        const s16 *msg_type_ptr;
        s16 msg_type;

        osRecvMesg(&gCoreState_0124, &gCoreState_0138, 1);
        msg_raw = CoreCmd_AddrToPtr(gCoreState_0138);
        msg_type_ptr = msg_raw;
        msg_type = *msg_type_ptr;

        if (msg_type == CORE_SC_MSG_FRAME) {
            if (msg_type_ptr == &world->frame_tasks[0].msg_type) {
                gCoreState_0123 = (u32)(uintptr_t)&world->frame_tasks[0];
            } else if (msg_type_ptr == &world->frame_tasks[1].msg_type) {
                gCoreState_0123 = (u32)(uintptr_t)&world->frame_tasks[1];
            } else if (msg_type_ptr == &world->frame_tasks[2].msg_type) {
                gCoreState_0123 = (u32)(uintptr_t)&world->frame_tasks[2];
            }

            if (world->state_id == CORE_WORLD_MODE_PRE_NMI) {
                gCoreState_0134++;
            } else {
                CoreCmd_Dispatch_0095(world);
            }
        } else if (msg_type == CORE_SC_MSG_DONE) {
            Menu_Update_0006(world);
        } else if (msg_type == CORE_SC_MSG_PRE_NMI) {
            kCoreTable_0028[0] = 0U;
            CoreCmd_Update_0052();
            CoreCmd_Update_0079(0);
            world->fade_fast = 1U;
            world->transition_locked = 1;
            Menu_Get_0005(world, CORE_WORLD_MODE_PRE_NMI);
        }
    }
}

void CoreCmd_Calc_0090(void) {
    const CoreRenderTargetDesc *render_target = (const CoreRenderTargetDesc *)(uintptr_t)gCoreState_0112;
    void *buf_idx_raw = kBootTable_0027;
    const s32 *buf_idx = buf_idx_raw;
    void *vp_raw = &gCoreState_0130;
    CoreViewport *vp_table = vp_raw;
    CoreViewport *vp;
    void *width_raw = kAnimTable_0016;
    const s32 *screen_width_ptr = width_raw;
    void *height_raw = kAnimTable_0017;
    const s32 *screen_height_ptr = height_raw;
    s32 screen_width = *screen_width_ptr;
    s32 screen_height = *screen_height_ptr;
    CoreRdpCommand *dl_cursor;

    gBootState_0044 = render_target->dl_buffer_addr;
    dl_cursor = (CoreRdpCommand *)(uintptr_t)gBootState_0044;

    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_MOVEWORD, 0U);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_DL, (u32)(uintptr_t)kAiTable_0005);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_DL, (u32)(uintptr_t)kAiTable_0006);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_SETZIMG, (u32)gAiState_0068);

    vp = &vp_table[*buf_idx];
    vp->vscale[0] = (s16)(screen_width * 2);
    vp->vscale[1] = (s16)(screen_height * 2);
    vp->vscale[2] = 0x3FF;
    vp->vscale[3] = 0;
    vp->vtrans[0] = (s16)(screen_width * 2);
    vp->vtrans[1] = (s16)(screen_height * 2);
    vp->vtrans[2] = 0;
    vp->vtrans[3] = 0;

    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_MOVEMEM_VP, (u32)(uintptr_t)vp);
    CoreCmd_EmitRdpCommand(&dl_cursor,
                           CORE_RDP_CMD_SETSCISSOR,
                           CoreCmd_PackScissorLowerRight(screen_width, screen_height));
    gBootState_0044 = (u32)(uintptr_t)dl_cursor;
}

void CoreCmd_Update_0091(void *world_ptr, void *task_ptr) {
    CoreWorldState *world = world_ptr;
    CoreFrameTask *task = task_ptr;
    CoreScTask *sc_task = &task->sc_task;
    void *frame_counter_raw = kCoreTable_0017;
    u32 *frame_counter = frame_counter_raw;
    void *task_count_raw = kCoreTable_0033;
    const u32 *task_count = task_count_raw;
    void *buf_idx_raw = kBootTable_0027;
    s32 *buf_idx = buf_idx_raw;
    void *frame_seq_raw = kBootTable_0028;
    s32 *frame_seq = frame_seq_raw;
    CoreFrameTask *next_task;
    u32 next_frame;
    s32 next_buf_idx;

    sc_task->type = CORE_GFX_TASK_TYPE;
    sc_task->task_flags = 0U;
    sc_task->ucode_boot = (u32)(uintptr_t)kCoreRspBootUcode;
    sc_task->ucode_boot_size = (u32)sizeof(kCoreRspBootUcode);
    sc_task->ucode = (u32)(uintptr_t)kCoreGfxUcodeText;
    sc_task->ucode_size = CORE_GFX_UCODE_SIZE;
    sc_task->ucode_data = (u32)(uintptr_t)kCoreTable_0029;
    sc_task->ucode_data_size = CORE_GFX_UCODE_DATA_SIZE;
    sc_task->dram_stack = 0U;
    sc_task->dram_stack_size = 0U;
    sc_task->output_buff = (u32)gCoreState_0149;
    sc_task->output_buff_size = (u32)(gCoreState_0149 + gCoreState_0148);
    sc_task->data_ptr = task->dl_buffer_addr;
    sc_task->data_size = task->dl_buffer_size;
    sc_task->yield_data_ptr = (u32)(uintptr_t)kAnimTable_0018;
    sc_task->yield_data_size = CORE_GFX_YIELD_DATA_SIZE;
    sc_task->next_addr = 0U;
    sc_task->msg_queue_addr = (u32)(uintptr_t)&gCoreState_0124;
    sc_task->msg_addr = (u32)(uintptr_t)&task->msg_type;
    sc_task->state = CORE_GFX_TASK_STATE;
    sc_task->flags = task->framebuffer_addr;

    osWritebackDCacheAll();
    Menu_Update_0086(&gMenuState_0079, sc_task);

    next_frame = *frame_counter + 1U;
    *frame_counter = next_frame;
    next_buf_idx = *buf_idx ^ 1;
    (*frame_seq)++;
    *buf_idx = next_buf_idx;

    next_task = &world->frame_tasks[next_frame % *task_count];
    world->active_task_addr = (u32)(uintptr_t)next_task;
    next_task->dl_buffer_addr = (next_buf_idx != 0) ? (u32)gCoreState_0154 : (u32)gCoreState_0153;
    next_task = CoreCmd_AddrToPtr(world->active_task_addr);
    next_task->aux_buffer_addr = (*buf_idx != 0) ? (u32)gCoreState_0150 : (u32)gCoreState_0151;
}

void CoreCmd_Calc_0092(void *world_ptr) {
    CoreWorldState *world = world_ptr;
    void *timing_raw = kCameraTable_0008;
    const CoreFrameTimingTable *timing = timing_raw;
    f32 fade_speed;

    if (world->fade_state == CORE_FADE_IDLE) {
        return;
    }

    fade_speed = (world->fade_fast != 0U) ? 0.5f : 0.10000000149011612f;

    switch (world->fade_state) {
        case CORE_FADE_OUT: {
            f32 cur_alpha = world->fade_alpha;

            if ((f64)cur_alpha > 0.0) {
                f32 next_alpha = cur_alpha - (fade_speed * timing->frame_step);

                world->fade_alpha = next_alpha;
                if (next_alpha < 0.0f) {
                    world->fade_alpha = 0.0f;
                }
            } else {
                world->fade_alpha = (f32)((f64)cur_alpha - 1.0);
            }

            if ((f64)world->fade_alpha < -4.0) {
                s32 prev_mode = world->state_id;

                world->state_id = CORE_WORLD_MODE_PRE_NMI;
                world->fade_alpha = 0.0f;
                world->fade_state = CORE_FADE_IN;
                world->prev_state_id = prev_mode;
            }
            break;
        }
        case CORE_FADE_IN: {
            f64 step = ((f64)timing->frame_step < 0.5)
                ? ((f64)fade_speed * 0.5)
                : ((f64)fade_speed * (f64)timing->frame_step);
            f32 next_alpha = (f32)((f64)world->fade_alpha + step);

            world->fade_alpha = next_alpha;
            if ((f64)next_alpha >= 1.0) {
                world->fade_state = CORE_FADE_IDLE;
                world->fade_fast = 0U;
                world->fade_alpha = 1.0f;
            }
            break;
        }
        default:
            break;
    }
}
