/* Display-list fill/Z-clear helpers, mission launch setup, thread wrappers, and mission clock tick. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/mission_launch_clock_tick.h"

#define CORE_RDP_CMD_PIPESYNC          0xE7000000U
#define CORE_RDP_CMD_OTHERMODE_CYCLE   0xE3000A01U
#define CORE_RDP_CMD_SETPRIMCOLOR      0xFA00FFFFU
#define CORE_RDP_CMD_SETFILLCOLOR      0xF7000000U
#define CORE_RDP_CMD_FILLRECT          0xF6000000U
#define CORE_RDP_CMD_SETCIMG_RGBA16    0xFF100000U
#define CORE_RDP_CYCLE_TYPE_FILL       0x00300000U
#define CORE_RDP_CYCLE_TYPE_2CYCLE     0x00100000U
#define CORE_RDP_ZBUFFER_CLEAR_COLOR   0xFFFCFFFCU

#define CORE_BOOT_STATE_FILL_SETUP     0x13
#define CORE_BOOT_STATE_ZCLEAR_SETUP   0x14
#define CORE_BOOT_MODE_SOLID_FILL      0x19
#define CORE_WORLD_STATE_ACTIVE_PLAY   0x0C
#define CORE_SR_RCP_INTERRUPT_BIT      0x0400

static void CoreCmd_EmitRdpCommand(CoreRdpCommand **cursor, u32 w0, u32 w1) {
    CoreRdpCommand *cmd = *cursor;

    cmd->w0 = w0;
    cmd->w1 = w1;
    *cursor = cmd + 1;
}

static s32 CoreCmd_ClampNonNegative(s32 value) {
    return (value < 0) ? 0 : value;
}

static void CoreCmd_EmitFillRect(CoreRdpCommand **cursor, s32 x0, s32 y0, s32 x1, s32 y1) {
    u32 w0 = CORE_RDP_CMD_FILLRECT | (((u32)x1 & 0x3FFU) << 14) | (((u32)y1 & 0x3FFU) << 2);
    u32 w1 = (((u32)x0 & 0x3FFU) << 14) | (((u32)y0 & 0x3FFU) << 2);

    CoreCmd_EmitRdpCommand(cursor, w0, w1);
}

void CoreCmd_Update_0109(void *world_state, void *color_ptr, s32 x0, s32 y0, s32 x1, s32 y1) {
    const u8 *rgba = color_ptr;
    CoreRdpCommand *dl_cursor;
    u32 packed_rgba;

    (void)world_state;
    if (rgba[3] == 0U) {
        return;
    }

    dl_cursor = (CoreRdpCommand *)(uintptr_t)gBootState_0044;
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_PIPESYNC, 0U);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_OTHERMODE_CYCLE, 0U);
    gBootState_0044 = (u32)(uintptr_t)dl_cursor;

    Boot_Get_0063(CORE_BOOT_STATE_FILL_SETUP);
    Boot_Get_0062(CORE_BOOT_MODE_SOLID_FILL);

    dl_cursor = (CoreRdpCommand *)(uintptr_t)gBootState_0044;
    packed_rgba = ((u32)rgba[0] << 24) | ((u32)rgba[1] << 16) | ((u32)rgba[2] << 8) | (u32)rgba[3];
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_SETPRIMCOLOR, packed_rgba);

    CoreCmd_EmitFillRect(&dl_cursor,
                         CoreCmd_ClampNonNegative(x0),
                         CoreCmd_ClampNonNegative(y0),
                         CoreCmd_ClampNonNegative(x1),
                         CoreCmd_ClampNonNegative(y1));
    gBootState_0044 = (u32)(uintptr_t)dl_cursor;
}

void CoreCmd_Update_0110(void *world_state, s32 x0, s32 x1, s32 y0, s32 y1) {
    void *width_raw = kAnimTable_0016;
    const s32 *screen_width = width_raw;
    CoreRdpCommand *dl_cursor;
    CoreRenderTargetState *render_target;
    u32 set_cimg_cmd;

    (void)world_state;

    dl_cursor = (CoreRdpCommand *)(uintptr_t)gBootState_0044;
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_PIPESYNC, 0U);
    gBootState_0044 = (u32)(uintptr_t)dl_cursor;

    Boot_Get_0063(CORE_BOOT_STATE_ZCLEAR_SETUP);

    dl_cursor = (CoreRdpCommand *)(uintptr_t)gBootState_0044;
    set_cimg_cmd = CORE_RDP_CMD_SETCIMG_RGBA16 | ((u32)(*screen_width - 1) & 0xFFFU);
    render_target = (CoreRenderTargetState *)(uintptr_t)gCoreState_0112;

    CoreCmd_EmitRdpCommand(&dl_cursor, set_cimg_cmd, (u32)gAiState_0068);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_PIPESYNC, 0U);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_OTHERMODE_CYCLE, CORE_RDP_CYCLE_TYPE_FILL);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_SETFILLCOLOR, CORE_RDP_ZBUFFER_CLEAR_COLOR);
    CoreCmd_EmitFillRect(&dl_cursor, x0, y0, x1, y1);
    CoreCmd_EmitRdpCommand(&dl_cursor, set_cimg_cmd, render_target->color_image_addr);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_PIPESYNC, 0U);
    CoreCmd_EmitRdpCommand(&dl_cursor, CORE_RDP_CMD_OTHERMODE_CYCLE, CORE_RDP_CYCLE_TYPE_2CYCLE);
    gBootState_0044 = (u32)(uintptr_t)dl_cursor;
}

void CoreCmd_Update_0111(void) {
    CoreCmd_Update_0062();
    Ai_Update_0045();
}

void CoreCmd_Update_0112(void *world_ptr, void *params_ptr) {
    CoreWorldLaunchContext *world = world_ptr;
    const CoreMissionLaunchParams *params = params_ptr;
    void *session_raw = gWorldState_0093;
    CoreSessionConfigState *session = session_raw;
    void *clock_raw = gWorldState_0099;
    CoreMissionClockState *clock = clock_raw;
    CoreSceneLoadEntry load_entry;
    s32 fx_id;

    fx_id = ActorFx_Get_0108(params->level_id);
    if (LevelLoad_Update_0031(gSceneRegistry, -1, fx_id, &load_entry, 1) == 0) {
        fx_id = 0;
    }

    session->mode_word = (params->mode_flag == 0) ? 0x10 : 0x20;
    if (params->player_mode == 2) {
        session->multiplayer_mode = 2U;
        session->player_count = 2U;
    } else {
        session->multiplayer_mode = 0U;
        session->player_count = 1U;
        session->primary_character_id = (params->player_mode != 0) ? 1U : 0U;
    }

    CoreCmd_Update_0104(gWorldState_0099);
    clock->mission_reset_flag = 0;
    gCoreState_0117 = 0;
    clock->launch_level_id = params->level_id;
    clock->launch_mode_flag = params->mode_flag;
    clock->launch_player_mode = params->player_mode;
    clock->launch_carryover_count = params->carryover_count;
    clock->launch_carryover_flags = params->carryover_flags;
    clock->launch_active = 1;

    world->scene_fx_id = fx_id;
    world->mission_launch_flag = 1;

    if (params->level_id == 2 || params->level_id == 0xE) {
        gActorState_0082 |= 1;
    }

    world->fade_state = 2U;
    world->next_state_id = CORE_WORLD_STATE_ACTIVE_PLAY;
}

s32 CoreCmd_Get_0113(void) {
    void *world_raw = gWorldState_0097;
    const s32 *world_mode = world_raw;

    return (*world_mode == CORE_WORLD_STATE_ACTIVE_PLAY) ? 1 : 0;
}

s32 CoreCmd_Get_0114(void) {
    void *world_raw = gWorldState_0098;
    const s32 *world_flag = world_raw;

    return (*world_flag != 0) ? 1 : 0;
}

void CoreCmd_Update_0115(s32 thread_arg) {
    CoreCmd_Update_0107(gWorldState_0081, thread_arg);
}

void CoreCmd_Update_0116(void) {
    void *build_raw = &gAudioState_0022;
    char *build_str = build_raw;

    sprintf(build_str, "%s %s", "Oct 25 1999", "12:11:19");
    __osSdkHelper_102(__osSetSR() | CORE_SR_RCP_INTERRUPT_BIT);
    CoreCmd_Update_0089(gWorldState_0081);
}

void CoreCmd_Calc_0117(void *clock_ptr) {
    CoreMissionClockState *clock = clock_ptr;
    void *timing_raw = kCameraTable_0008;
    const CoreFrameTimingTable *timing = timing_raw;
    f32 dt = timing->frame_step;

    if (clock->countdown_active != 0) {
        if (clock->countdown_timer >= dt) {
            clock->countdown_timer -= dt;
        } else {
            clock->countdown_timer = 0.0f;
        }
    }

    clock->ticks += dt;
    if ((f64)clock->ticks >= 15.0) {
        f32 next_seconds;

        clock->ticks = (f32)((f64)clock->ticks - 15.0);
        next_seconds = (f32)((f64)clock->seconds + 1.0);
        clock->seconds = next_seconds;
        if ((f64)next_seconds >= 60.0) {
            f32 next_minutes;

            clock->seconds = (f32)((f64)next_seconds - 60.0);
            next_minutes = (f32)((f64)clock->minutes + 1.0);
            clock->minutes = next_minutes;
            if ((f64)next_minutes >= 60.0) {
                clock->minutes = (f32)((f64)next_minutes - 60.0);
                clock->hours = (f32)((f64)clock->hours + 1.0);
            }
        }
    }
}
