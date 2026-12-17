/* Frame loop orchestration, RDP Z-buffer/screen clears, mission timer/slot helpers, and thread startup. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/frame_loop_zclear_threads.h"

#define CORE_RDP_CMD_PIPESYNC        0xE7000000U
#define CORE_RDP_CMD_FULLSYNC        0xE9000000U
#define CORE_RDP_CMD_ENDDL           0xDF000000U
#define CORE_RDP_CMD_OTHERMODE_CYCLE 0xE3000A01U
#define CORE_RDP_CMD_OTHERMODE_L_CLR 0xE200001CU
#define CORE_RDP_CMD_SETCOMBINE      0xFCFFFFFFU
#define CORE_RDP_COMBINE_SOLID_LO    0xFFFE793CU
#define CORE_RDP_CMD_SETFILLCOLOR    0xF7000000U
#define CORE_RDP_CMD_FILLRECT        0xF6000000U
#define CORE_RDP_CMD_SETSCISSOR      0xED000000U
#define CORE_RDP_CMD_SETCIMG_RGBA16  0xFF100000U
#define CORE_RDP_CYCLE_TYPE_FILL     0x00300000U
#define CORE_RDP_CYCLE_TYPE_2CYCLE   0x00100000U
#define CORE_RDP_ZBUFFER_CLEAR_COLOR 0xFFFCFFFCU
#define CORE_RDP_BLACK_FILL_COLOR    0x00010001U

#define CORE_BOOT_STATE_ZCLEAR_SETUP 0x14
#define CORE_MESG_NOBLOCK            1

#define CORE_SCREEN_BASE_HEIGHT      240
#define CORE_SUBPIXEL_SCALE          4.0f
#define CORE_INV_320_F32             0.0031250000465661287f
#define CORE_INV_240_F32             0.004166666883975267f
#define CORE_TICKS_PER_SEC_F32       15.0f
#define CORE_INV_15_F32              0.06666667014360428f
#define CORE_RCP_TO_SEC_F32          9.999999974752427e-07f
#define CORE_TICKS_PER_VBLANK_F64    0.016666666666666666

#define CORE_MAX_CLOCK_ITEMS         3
#define CORE_PAUSE_STATE_ID          0x0F
#define CORE_PAUSE_CHECK_VALUE       0x99U
#define CORE_THREAD_MAIN_STACK_SIZE  0x80
#define CORE_THREAD_WORK_STACK_SIZE  0x8000

static void CoreCmd_EmitRdp(CoreCmdRdpCommand **cursor, u32 w0, u32 w1) {
    CoreCmdRdpCommand *cmd = *cursor;

    cmd->w0 = w0;
    cmd->w1 = w1;
    *cursor = cmd + 1;
}

static void CoreCmd_EmitZClearAndReset(CoreCmdRdpCommand **cursor,
                                       u32 set_cimg_cmd,
                                       u32 zbuffer_addr,
                                       u32 color_addr,
                                       u32 fill_rect_cmd,
                                       u32 scissor_bounds) {
    CoreCmd_EmitRdp(cursor, set_cimg_cmd, zbuffer_addr);
    CoreCmd_EmitRdp(cursor, CORE_RDP_CMD_PIPESYNC, 0U);
    CoreCmd_EmitRdp(cursor, CORE_RDP_CMD_OTHERMODE_CYCLE, CORE_RDP_CYCLE_TYPE_FILL);
    CoreCmd_EmitRdp(cursor, CORE_RDP_CMD_SETFILLCOLOR, CORE_RDP_ZBUFFER_CLEAR_COLOR);
    CoreCmd_EmitRdp(cursor, fill_rect_cmd, 0U);
    CoreCmd_EmitRdp(cursor, set_cimg_cmd, color_addr);
    CoreCmd_EmitRdp(cursor, CORE_RDP_CMD_PIPESYNC, 0U);
    CoreCmd_EmitRdp(cursor, CORE_RDP_CMD_OTHERMODE_CYCLE, CORE_RDP_CYCLE_TYPE_2CYCLE);
    CoreCmd_EmitRdp(cursor, CORE_RDP_CMD_SETSCISSOR, scissor_bounds);
}

static void CoreCmd_EmitColorClear(CoreCmdRdpCommand **cursor,
                                   u32 set_cimg_cmd,
                                   u32 color_addr,
                                   u32 fill_rect_cmd) {
    CoreCmd_EmitRdp(cursor, set_cimg_cmd, color_addr);
    CoreCmd_EmitRdp(cursor, CORE_RDP_CMD_OTHERMODE_CYCLE, CORE_RDP_CYCLE_TYPE_FILL);
    CoreCmd_EmitRdp(cursor, CORE_RDP_CMD_SETCOMBINE, CORE_RDP_COMBINE_SOLID_LO);
    CoreCmd_EmitRdp(cursor, CORE_RDP_CMD_OTHERMODE_L_CLR, 0U);
    CoreCmd_EmitRdp(cursor, CORE_RDP_CMD_SETFILLCOLOR, CORE_RDP_BLACK_FILL_COLOR);
    CoreCmd_EmitRdp(cursor, fill_rect_cmd, 0U);
}

static u32 CoreCmd_CalcSmoothedFrameTicks(void) {
    u32 t0 = (u32)gCoreState_0128;
    u32 t1 = (u32)gCoreState_0133;
    u32 t2 = (u32)gCoreState_0111;
    u32 t3 = (u32)gCoreState_0122;
    u32 sum = t0 + t1 + t2 + t3;
    u32 min_val = t0;

    if (t3 < min_val) {
        min_val = t3;
    }
    if (t2 < min_val) {
        min_val = t2;
    }
    if (t1 < min_val) {
        min_val = t1;
    }

    return ((sum - min_val) + 2U) / 3U;
}

static u32 CoreCmd_ClampMinU32(u32 val, u32 min_val) {
    return (val < min_val) ? min_val : val;
}

void CoreCmd_Update_0093(void *world_ptr,
                         s32 clear_zbuffer,
                         void *text_lines_ptr,
                         s32 pos_x,
                         s32 start_y,
                         s32 line_step,
                         f32 scale_x,
                         f32 scale_y) {
    CoreCmdWorldState *world = world_ptr;
    void *width_raw = kAnimTable_0016;
    const s32 *screen_width_ptr = width_raw;
    void *height_raw = kAnimTable_0017;
    const s32 *screen_height_ptr = height_raw;
    void *audio_raw = gAudioState_0021;
    CoreCmdAudioState *audio_state = audio_raw;
    const s32 *text_lines = text_lines_ptr;
    s32 cur_y;
    f32 scaled_y;
    f32 scaled_x;
    s32 i;

    cur_y = (start_y * (*screen_height_ptr)) / CORE_SCREEN_BASE_HEIGHT;
    if (clear_zbuffer != 0) {
        s32 screen_w = *screen_width_ptr;
        s32 screen_h = *screen_height_ptr;
        CoreCmdRdpCommand *dl_cursor;
        const CoreCmdRenderFrameContext *render_ctx;
        u32 set_cimg_cmd;
        u32 fill_rect_cmd;
        u32 scissor_bounds;

        dl_cursor = (CoreCmdRdpCommand *)(uintptr_t)gBootState_0044;
        CoreCmd_EmitRdp(&dl_cursor, CORE_RDP_CMD_PIPESYNC, 0U);
        gBootState_0044 = (u32)(uintptr_t)dl_cursor;

        Boot_Get_0063(CORE_BOOT_STATE_ZCLEAR_SETUP);

        dl_cursor = (CoreCmdRdpCommand *)(uintptr_t)gBootState_0044;
        render_ctx = (const CoreCmdRenderFrameContext *)(uintptr_t)gCoreState_0112;
        set_cimg_cmd = CORE_RDP_CMD_SETCIMG_RGBA16 | ((u32)(screen_w - 1) & 0xFFFU);
        fill_rect_cmd = CORE_RDP_CMD_FILLRECT | (((u32)screen_w & 0x3FFU) << 14) | (((u32)screen_h & 0x3FFU) << 2);
        scissor_bounds = (((u32)(s32)((f32)(screen_w - 1) * CORE_SUBPIXEL_SCALE) & 0xFFFU) << 12)
                       | ((u32)(s32)((f32)(screen_h - 1) * CORE_SUBPIXEL_SCALE) & 0xFFFU);

        CoreCmd_EmitZClearAndReset(&dl_cursor,
                                   set_cimg_cmd,
                                   (u32)gAiState_0068,
                                   render_ctx->color_image_addr,
                                   fill_rect_cmd,
                                   scissor_bounds);
        CoreCmd_EmitColorClear(&dl_cursor, set_cimg_cmd, render_ctx->color_image_addr, fill_rect_cmd);
        gBootState_0044 = (u32)(uintptr_t)dl_cursor;
    }

    AudioMix_Update_0039();
    AudioMix_Update_0041();

    scaled_y = scale_y * (f32)(*screen_height_ptr) * CORE_INV_240_F32;
    scaled_x = scale_x * (f32)(*screen_width_ptr) * CORE_INV_320_F32;
    Ai_Get_0030(scaled_x, scaled_y);

    audio_state->mode_x = 1;
    audio_state->mode_y = 1;
    for (i = 0; i < 6; i++) {
        world->text_overlay_slots[i] = 0xFF;
    }

    while (*text_lines != 0) {
        Ai_Update_0004(*text_lines, pos_x, cur_y, 0xFF, 1, 1, 1.0f, 1.0f);
        text_lines++;
        cur_y = (s32)((f32)cur_y + ((f32)line_step * scaled_y));
    }
}

void CoreCmd_Update_0094(void *world_ptr) {
    CoreCmdWorldState *world = world_ptr;
    void *width_raw = kAnimTable_0016;
    const s32 *screen_width_ptr = width_raw;
    void *height_raw = kAnimTable_0017;
    const s32 *screen_height_ptr = height_raw;
    void *buf_idx_raw = kBootTable_0027;
    const s32 *buf_idx_ptr = buf_idx_raw;
    void *zclear_raw = kCoreTable_0032;
    s32 *zclear_counter = zclear_raw;
    void *state_table_raw = kCoreTable_0018;
    const CoreCmdStateDesc *state_table = state_table_raw;
    CoreCmdRenderFrameContext *frame_ctx;
    CoreCmdRdpCommand *dl_cursor;
    u64 start_time;
    u64 end_time;
    u64 elapsed_scaled;
    u8 fade_rgba[4];
    f32 fade;
    u8 alpha;

    start_time = __osSdkHelper_074();
    gCoreState_0123 = gCoreState_0112;
    Boot_Update_0018(0, *buf_idx_ptr);
    Boot_Step_0061();
    CoreCtx_Update_0013();
    CoreCmd_Calc_0090();
    Anim_Get_0050();
    CoreCmd_Update_0047();
    Camera_Update_0004(world->camera_state);
    CoreCmd_Update_0111();

    if (state_table[world->state_id].update_fn_addr != 0U) {
        CoreCmdStateHandler state_fn = (CoreCmdStateHandler)(uintptr_t)state_table[world->state_id].update_fn_addr;

        state_fn(world_ptr);
    }

    fade_rgba[0] = 0U;
    fade_rgba[1] = 0U;
    fade_rgba[2] = 0U;
    fade = world->fade_alpha;
    if (fade < 0.0f) {
        alpha = 0xFFU;
    } else if (fade > 1.0f) {
        alpha = 0U;
    } else {
        alpha = (u8)(~(s32)(fade * 255.0f));
    }
    fade_rgba[3] = alpha;
    CoreCmd_Update_0109(world_ptr, fade_rgba, 0, 0, *screen_width_ptr, *screen_height_ptr);

    if (*zclear_counter != 0) {
        const CoreCmdRenderFrameContext *src_ctx;
        u32 set_cimg_cmd;
        u32 fixed_fill_rect;
        u32 fixed_scissor;
        u32 fixed_set_cimg;

        if (*zclear_counter == 0x14) {
            MissionText_Update_0022();
        }

        dl_cursor = (CoreCmdRdpCommand *)(uintptr_t)gBootState_0044;
        CoreCmd_EmitRdp(&dl_cursor, CORE_RDP_CMD_PIPESYNC, 0U);
        gBootState_0044 = (u32)(uintptr_t)dl_cursor;

        Boot_Get_0063(CORE_BOOT_STATE_ZCLEAR_SETUP);

        dl_cursor = (CoreCmdRdpCommand *)(uintptr_t)gBootState_0044;
        src_ctx = (const CoreCmdRenderFrameContext *)(uintptr_t)gCoreState_0112;
        frame_ctx = (CoreCmdRenderFrameContext *)(uintptr_t)gCoreState_0123;
        set_cimg_cmd = CORE_RDP_CMD_SETCIMG_RGBA16 | ((u32)(*screen_width_ptr - 1) & 0xFFFU);
        fixed_fill_rect = CORE_RDP_CMD_FILLRECT | ((480U & 0x3FFU) << 14) | ((360U & 0x3FFU) << 2);
        fixed_scissor = (((480U - 1U) * 4U) << 12) | ((360U - 1U) * 4U);
        fixed_set_cimg = CORE_RDP_CMD_SETCIMG_RGBA16 | (480U - 1U);

        CoreCmd_EmitZClearAndReset(&dl_cursor,
                                   set_cimg_cmd,
                                   (u32)gAiState_0068,
                                   src_ctx->color_image_addr,
                                   fixed_fill_rect,
                                   fixed_scissor);
        CoreCmd_EmitColorClear(&dl_cursor, fixed_set_cimg, frame_ctx->color_image_addr, fixed_fill_rect);
        (*zclear_counter)--;
        gBootState_0044 = (u32)(uintptr_t)dl_cursor;
    }

    dl_cursor = (CoreCmdRdpCommand *)(uintptr_t)gBootState_0044;
    CoreCmd_EmitRdp(&dl_cursor, CORE_RDP_CMD_FULLSYNC, 0U);
    CoreCmd_EmitRdp(&dl_cursor, CORE_RDP_CMD_ENDDL, 0U);
    gBootState_0044 = (u32)(uintptr_t)dl_cursor;

    frame_ctx = (CoreCmdRenderFrameContext *)(uintptr_t)gCoreState_0123;
    frame_ctx->frame_ticks = gAiState_0054;
    frame_ctx->dl_size = (s32)((u32)(uintptr_t)dl_cursor - frame_ctx->dl_start);

    end_time = __osSdkHelper_074();
    elapsed_scaled = ((end_time - start_time) << 6) / 3ULL;
    gAudioFloat_0013 = (f32)elapsed_scaled * CORE_RCP_TO_SEC_F32;

    if (Boot_Update_0019() != 0) {
        CoreCmd_Update_0091(world_ptr, frame_ctx);
    } else {
        Boot_Get_0030();
        osSendMesg(&gCoreState_0124, &frame_ctx->mesg_payload, CORE_MESG_NOBLOCK);
    }

    CoreCmd_Calc_0092(world_ptr);
    CoreCmd_Update_0013();
}

s32 CoreCmd_Dispatch_0095(void *world_ptr) {
    CoreCmdWorldState *world = world_ptr;
    void *height_raw = kAnimTable_0017;
    const s32 *screen_height_ptr = height_raw;
    void *divisor_raw = gCoreState_0129;
    const CoreCmdFrameTiming *divisor_cfg = divisor_raw;
    void *timing_raw = kCameraTable_0008;
    CoreCmdFrameTiming *timing_out = timing_raw;
    u64 now_time;
    u64 prev_time;
    u64 elapsed_ticks;
    f32 dt_sec;
    f32 dt_15hz;
    u32 smoothed_ticks;
    s32 pause_requested;

    now_time = __osSdkHelper_074();
    prev_time = ((u64)gCoreState_0120 << 32) | (u64)gCoreState_0121;
    elapsed_ticks = ((now_time - prev_time) << 6) / 3000ULL;
    dt_sec = (f32)elapsed_ticks * CORE_RCP_TO_SEC_F32;
    dt_15hz = dt_sec * CORE_TICKS_PER_SEC_F32;
    gCoreState_0120 = (u32)(now_time >> 32);
    gCoreState_0121 = (u32)now_time;
    gActorFloat_0050 = (dt_15hz > CORE_TICKS_PER_SEC_F32) ? CORE_INV_15_F32 : dt_sec;

    switch (world->state_id) {
        case 5:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 14:
            world->clock_pause = MissionScript_Get_0031(world->mission_script_state);
            break;
        default:
            world->clock_pause = 1;
            world->script_substate = 0;
            break;
    }

    if (world->state_id > 0 && world->state_id < 4) {
        smoothed_ticks = CoreCmd_ClampMinU32(CoreCmd_CalcSmoothedFrameTicks(), 2U);
    } else {
        smoothed_ticks = CoreCmd_ClampMinU32(CoreCmd_CalcSmoothedFrameTicks(), 2U);
        if (gCoreState_0118 >= 3U) {
            smoothed_ticks = CoreCmd_ClampMinU32(smoothed_ticks, 3U);
        }
        if (CoreCmd_Calc_0019() != 0) {
            if ((world->state_id == 15 || world->state_id == 16) && (*screen_height_ptr < 241)) {
                smoothed_ticks = CoreCmd_ClampMinU32(smoothed_ticks, 2U);
            } else {
                smoothed_ticks = CoreCmd_ClampMinU32(smoothed_ticks, 4U);
            }
        }
    }
    gAiState_0054 = (s32)smoothed_ticks;

    Ai_Update_0046();
    timing_out->frame_step = (f32)(gAiState_0054 * 15) / divisor_cfg->frame_step;
    if (CoreCmd_Calc_0019() != 0) {
        timing_out->frame_step = dt_15hz;
    }
    if (SwarmSubsystem_GetActiveValue() != 0U) {
        timing_out->frame_step = (f32)((f64)(gAiState_0054 * 15) * CORE_TICKS_PER_VBLANK_F64);
    }

    Boot_Update_0011();
    gCoreState_0123 = gCoreState_0112;
    CoreCmd_Update_0094(world_ptr);
    world->elapsed_time += timing_out->frame_step;
    Menu_Update_0011(world_ptr);

    pause_requested = 0;
    if (MissionScript_Get_0031(gActorState_0083) == 0 && CoreCmd_Calc_0019() != 0
        && CoreCmd_Get_0022() == 0 && CoreCmd_Get_0036() == (s32)CORE_PAUSE_CHECK_VALUE) {
        if (gCoreState_0119 != 0) {
            if (CoreCmd_Get_0022() == 0) {
                pause_requested = 1;
            }
        } else if (world->clock_pause == 0) {
            gCoreState_0119 = 1;
            SwarmAi_Get_0085();
        }
    } else if (gCoreState_0119 != 0) {
        if (CoreCmd_Get_0022() == 0) {
            pause_requested = 1;
        }
    }

    if (pause_requested != 0 && world->state_id != CORE_PAUSE_STATE_ID && world->next_state_id != CORE_PAUSE_STATE_ID) {
        world->fade_state = 2U;
        world->next_state_id = CORE_PAUSE_STATE_ID;
    }

    return 0;
}

void CoreCmd_Update_0096(void) {
    CoreCmd_Update_0106();
}

void CoreCmd_Get_0097(void *clock_ptr, s32 seconds) {
    CoreCmdClockState *clock = clock_ptr;

    clock->countdown_timer = (f32)(seconds * 15);
    clock->countdown_active = 1;
}

void * CoreCmd_Stub_0098(void *clock_ptr) {
    const CoreCmdClockState *clock = clock_ptr;
    CoreCmdOpaqueHandle *ret = (CoreCmdOpaqueHandle *)(uintptr_t)clock->countdown_active;

    return ret;
}

void * CoreCmd_Calc_0099(void *clock_ptr) {
    const CoreCmdClockState *clock = clock_ptr;
    s32 seconds = (s32)(clock->countdown_timer * CORE_INV_15_F32);
    CoreCmdOpaqueHandle *ret = (CoreCmdOpaqueHandle *)(uintptr_t)seconds;

    return ret;
}

void CoreCmd_Get_0100(void *clock_ptr, s32 item_id) {
    CoreCmdClockState *clock = clock_ptr;
    s32 count = clock->item_count;

    if (count < CORE_MAX_CLOCK_ITEMS) {
        clock->items[count] = item_id;
        clock->item_count = count + 1;
    }
}

void * CoreCmd_Stub_0101(void *clock_ptr) {
    const CoreCmdClockState *clock = clock_ptr;
    CoreCmdOpaqueHandle *ret = (CoreCmdOpaqueHandle *)(uintptr_t)clock->item_count;

    return ret;
}

void * CoreCmd_Get_0102(s32 clock_addr, s32 slot_index) {
    const CoreCmdClockState *clock = (const CoreCmdClockState *)(uintptr_t)clock_addr;
    CoreCmdOpaqueHandle *ret = (CoreCmdOpaqueHandle *)(uintptr_t)clock->items[slot_index];

    return ret;
}

void CoreCmd_Get_0103(void *clock_ptr, s32 item_id) {
    CoreCmdClockState *clock = clock_ptr;
    s32 count = clock->item_count;
    s32 i;

    for (i = 0; i < count; i++) {
        if (clock->items[i] == item_id) {
            clock->items[i] = clock->items[count];
            clock->item_count = count - 1;
            return;
        }
    }
}

void CoreCmd_Update_0104(void *clock_ptr) {
    CoreCmdClockState *clock = clock_ptr;

    CoreCmd_Step_0105(clock_ptr);
    clock->ticks = 0.0f;
    clock->seconds = 0.0f;
    clock->minutes = 0.0f;
    clock->hours = 0.0f;
    clock->launch_active = 0;
    clock->items[3] = 0;
}

void CoreCmd_Step_0105(void *clock_ptr) {
    CoreCmdClockState *clock = clock_ptr;

    clock->countdown_active = 0;
    clock->countdown_timer = 0.0f;
    clock->item_count = 0;
}

void CoreCmd_Update_0106(void) {
    void *pri_raw = kCoreTable_0021;
    const s32 *thread_pri = pri_raw;
    CoreCmdOpaqueHandle *entry_fn = (CoreCmdOpaqueHandle *)(uintptr_t)CoreCmd_Update_0115;

    AnimPose_Get_0096(gCoreState_0035, 0, CORE_THREAD_MAIN_STACK_SIZE);
    __osSdkHelper_071(&gCoreState_0107, 0, entry_fn, 0, &gCoreState_0035[CORE_THREAD_MAIN_STACK_SIZE], *thread_pri);
    osStartThread(&gCoreState_0107);
}

void CoreCmd_Update_0107(void *world_ptr, s32 thread_arg) {
    CoreCmdWorldState *world = world_ptr;
    void *pri_raw = kCoreTable_0023;
    const s32 *work_pri = pri_raw;
    void *idle_pri_raw = kCoreTable_0020;
    const s32 *idle_pri = idle_pri_raw;
    CoreCmdOpaqueHandle *entry_fn = (CoreCmdOpaqueHandle *)(uintptr_t)CoreCmd_Update_0116;

    AnimPose_Get_0096(&gCoreState_0036, 1, CORE_THREAD_WORK_STACK_SIZE);
    __osSdkHelper_071(&gCoreState_0108, 1, entry_fn, thread_arg, gCoreState_0037, *work_pri);
    osStartThread(&gCoreState_0108);
    world->worker_boot_pending = 0;
    __osSdkHelper_077(0, *idle_pri);
    while (1) {
    }
}

void CoreCmd_Get_0108(void *world_ptr) {
    CoreCmdWorldState *world = world_ptr;
    void *ring_raw = kCoreTable_0017;
    u32 *ring_idx = ring_raw;
    void *ring_count_raw = kCoreTable_0033;
    const u32 *ring_count = ring_count_raw;
    void *buf_idx_raw = kBootTable_0027;
    s32 *buf_idx = buf_idx_raw;
    void *frame_cnt_raw = kBootTable_0028;
    s32 *frame_counter = frame_cnt_raw;
    CoreCmdRenderFrameContext *slot;
    CoreCmdRenderFrameContext *active_slot;

    (*ring_idx)++;
    (*frame_counter)++;
    *buf_idx ^= 1;

    slot = &world->render_frames[*ring_idx % (*ring_count)];
    world->active_render_frame_addr = (u32)(uintptr_t)slot;
    slot->dl_start = (*buf_idx != 0) ? (u32)gCoreState_0154 : (u32)gCoreState_0153;
    active_slot = (CoreCmdRenderFrameContext *)(uintptr_t)world->active_render_frame_addr;
    active_slot->aux_buffer_addr = (*buf_idx != 0) ? gCoreState_0150 : gCoreState_0151;
}
