/* Core engine timing/cleanup helpers, scene animation stepping, and controller poll dispatch. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/engine_timing_controller_poll.h"

#define CORE_CMD_PORT_COUNT 4
#define CORE_CMD_CTRL_FLAG_CONNECTED 0x0001U
#define CORE_CMD_ANIM_DIR_IDLE 0
#define CORE_CMD_ANIM_DIR_FWD 1
#define CORE_CMD_ANIM_DIR_FWD_MAX 3
#define CORE_CMD_ANIM_DIR_REV 3
#define CORE_CMD_ANIM_DIR_REV_MAX 5
#define CORE_CMD_ANIM_LOOP_BOUNCE 0
#define CORE_CMD_ANIM_LOOP_WRAP 1
#define CORE_CMD_CONT_ICACHE_BYTES 0x40
#define CORE_CMD_MESG_NOBLOCK 0
#define CORE_CMD_MESG_BLOCK 1

void CoreCmd_Step_0032(s32 value) {
    void *raw = kCoreTable_0031;
    CoreCmdWordBox *table = raw;

    table->word_value = value;
}

f32 CoreCmd_Update_0033(void) {
    void *raw = gEngineConfig;
    CoreCmdEngineState *config = raw;

    if (config->active_mode != 0U) {
        return SwarmAi_Update_0074(config->current_time);
    }
    return 47.5f;
}

f32 CoreCmd_Calc_0034(void) {
    void *raw = gEngineConfig;
    CoreCmdEngineState *config = raw;

    return config->scale_factor * 10.239999771118164f;
}

s32 CoreCmd_Get_0035(void) {
    void *raw = gEngineConfig;
    CoreCmdEngineState *config = raw;

    return config->fog_color_override;
}

s32 CoreCmd_Get_0036(void) {
    void *raw = gEngineConfig;
    CoreCmdEngineState *config = raw;

    return config->mode_code;
}

void CoreCmd_Update_0037(void) {
    void *raw = gEngineConfig;
    CoreCmdEngineState *config = raw;
    void *alloc_block = config->alloc_block;

    if (alloc_block != NULL) {
        Boot_Update_0016(0, alloc_block);
    }
    config->alloc_block = NULL;
    config->track_table = NULL;
    config->active_mode = 0U;
    config->range_reached = 0;
    config->fade_out_active = 0U;
}

void CoreCmd_Update_0038(s32 force_update) {
    void *raw = gEngineConfig;
    CoreCmdEngineState *config = raw;

    if (config->cleanup_done == 0) {
        CoreCmdCallbackFn on_cleanup;

        Hud_Update_0122(-1);
        if (config->force_cleanup_flag != 0 || force_update != 0) {
            CoreCmd_Update_0011();
        }
        on_cleanup = config->on_cleanup_cb;
        if (on_cleanup != NULL) {
            config->on_cleanup_cb = NULL;
            on_cleanup();
        }
        config->cleanup_done = 1;
    }
}

void CoreCmd_Update_0039(void) {
    void *raw = gEngineConfig;
    CoreCmdEngineState *config = raw;

    if (config->shutdown_done == 0) {
        void *alloc_block = config->alloc_block;
        CoreCmdCallbackFn on_shutdown;

        if (alloc_block != NULL) {
            Boot_Update_0016(0, alloc_block);
        }
        on_shutdown = config->on_shutdown_cb;
        config->alloc_block = NULL;
        config->track_table = NULL;
        config->active_mode = 0U;
        config->range_reached = 0;
        config->fade_out_active = 0U;
        if (on_shutdown != NULL) {
            config->on_shutdown_cb = NULL;
            on_shutdown();
        }
        config->shutdown_done = 1;
    }
}

void CoreCmd_Update_0040(void) {
    if (SwarmContext_GetActiveMode() != 0U) {
        void *raw = gEngineConfig;
        CoreCmdEngineState *config = raw;
        void *world_raw = gWorldState_0098;
        const CoreCmdWordBox *world_flag = world_raw;

        if (world_flag->word_value != 0 || CoreCmd_Get_0022() != 0) {
            config->prev_time = config->current_time;
            return;
        }

        {
            void *timing_raw = kCameraTable_0008;
            const CoreCmdFrameTiming *timing = timing_raw;
            f32 dt = (f32)((f64)timing->frame_step * 0.06666666666666667);
            f32 next_time = config->current_time + dt;

            config->prev_time = config->current_time;
            config->current_time = next_time;
            if (config->range_min <= next_time) {
                CoreCmd_Dispatch_0010();
            }

            if (config->duration_limit <= config->current_time) {
                config->current_time = config->duration_limit;
                if (config->end_trigger_armed != 0) {
                    config->range_reached = 1;
                    config->end_trigger_armed = 0;
                }
            }
        }
    }
}

u32 CoreCmd_Get_0041(void) {
    void *raw = gEngineConfig;
    CoreCmdEngineState *config = raw;

    return config->active_mode;
}

void CoreCmd_Update_0042(void *anim_ptr) {
    CoreCmdAnimState *anim = anim_ptr;
    void *track_raw = Anim_Update_0003(gSceneRegistry, anim->sub_id);
    const CoreCmdAnimTrackInfo *track = track_raw;
    s16 frame_count = track->frame_count;
    s8 mode = anim->mode;

    anim->prev_frame = anim->frame;
    if (mode <= CORE_CMD_ANIM_DIR_IDLE) {
        return;
    }

    if (mode < CORE_CMD_ANIM_DIR_FWD_MAX) {
        s16 next_frame = (s16)(anim->frame + 1);

        anim->mode = CORE_CMD_ANIM_DIR_FWD;
        anim->frame = next_frame;
        if (next_frame == frame_count) {
            if (track->loop_mode == CORE_CMD_ANIM_LOOP_WRAP) {
                anim->frame = 0;
            } else if (track->loop_mode == CORE_CMD_ANIM_LOOP_BOUNCE) {
                anim->frame = (s16)(frame_count - 2);
                anim->mode = CORE_CMD_ANIM_DIR_REV;
            }
        }
    } else if (mode < CORE_CMD_ANIM_DIR_REV_MAX) {
        s16 next_frame = (s16)(anim->frame - 1);

        anim->mode = CORE_CMD_ANIM_DIR_REV;
        anim->frame = next_frame;
        if (next_frame < 0) {
            if (track->loop_mode == CORE_CMD_ANIM_LOOP_BOUNCE) {
                anim->frame = 1;
                anim->mode = CORE_CMD_ANIM_DIR_FWD;
            } else if (track->loop_mode == CORE_CMD_ANIM_LOOP_WRAP) {
                anim->frame = (s16)(frame_count - 1);
            }
        }
    }
}

void CoreCmd_Update_0043(void *anim_ptr, s8 sub_id, void *pos_ptr) {
    CoreCmdAnimState *anim = anim_ptr;

    anim->mode = CORE_CMD_ANIM_DIR_FWD;
    anim->sub_id = (u8)sub_id;
    anim->frame = (s16)Anim_Update_0005(gSceneRegistry, sub_id, pos_ptr);
    anim->prev_frame = 0;
}

void *SwarmCommand_Dispatch(const SwarmCommandPacket *packet) {
    return Anim_Update_0004(gSceneRegistry, packet->sub_id, packet->param);
}

void *CoreCmd_Update_0044(void *anim_ptr) {
    const CoreCmdAnimState *anim = anim_ptr;

    return Anim_Update_0004(gSceneRegistry, anim->sub_id, anim->prev_frame);
}

void CoreCmd_Update_0045(void) {
    void *ports_raw = &gActorState_0074;
    CoreCmdControllerState *ports = ports_raw;
    s32 port;

    switch ((u8)gCoreState_0096) {
    case 0: {
        void *merged_raw = gActorState_0073;
        CoreCmdControllerState *merged = merged_raw;
        void *pads_raw = gCoreState_0077;
        const CoreCmdContPad *pads = pads_raw;
        void *filter_enabled_raw = kCoreTable_0013;
        const CoreCmdWordBox *filter_enabled = filter_enabled_raw;
        void *filter_port_a_raw = kCoreTable_0014;
        const CoreCmdWordBox *filter_port_a = filter_port_a_raw;
        void *filter_port_b_raw = kCoreTable_0015;
        const CoreCmdWordBox *filter_port_b = filter_port_b_raw;
        void *stick_raw = gCoreState_0081;
        CoreCmdStickSnapshot *stick = stick_raw;

        osRecvMesg(&gCoreState_0103, &gCoreState_0098, CORE_CMD_MESG_BLOCK);
        osContGetReadData(gCoreState_0077);

        merged->port = -1;
        merged->stick_x = 0U;
        merged->stick_y = 0U;
        merged->latched_stick_x = 0U;
        merged->latched_stick_y = 0U;
        merged->latched_buttons_held = 0U;
        merged->latched_prev_buttons = 0U;
        merged->latched_buttons_pressed = 0U;
        merged->latched_buttons_released = 0U;
        merged->latched_buttons_double_tap = 0U;
        merged->latched_buttons_repeat = 0U;
        merged->buttons_held = 0U;
        merged->prev_buttons = 0U;
        merged->buttons_pressed = 0U;
        merged->buttons_released = 0U;
        merged->buttons_double_tap = 0U;
        merged->buttons_repeat = 0U;
        merged->flags = (u16)(merged->flags & ~CORE_CMD_CTRL_FLAG_CONNECTED);

        for (port = 0; port < CORE_CMD_PORT_COUNT; port++) {
            if (filter_enabled->word_value == 0 ||
                port == filter_port_a->word_value ||
                port == filter_port_b->word_value) {
                CoreCmdControllerState *ctrl = &ports[port];

                CoreCmd_Calc_0049(ctrl, pads[port].stick_x, pads[port].stick_y, pads[port].button);
                merged->flags = (u16)(merged->flags | ctrl->flags);
                merged->stick_x = (u8)(merged->stick_x + ctrl->stick_x);
                merged->stick_y = (u8)(merged->stick_y + ctrl->stick_y);
                merged->latched_stick_x = (u8)(merged->latched_stick_x + ctrl->latched_stick_x);
                merged->latched_stick_y = (u8)(merged->latched_stick_y + ctrl->latched_stick_y);
                merged->latched_buttons_held |= ctrl->latched_buttons_held;
                merged->latched_buttons_pressed |= ctrl->latched_buttons_pressed;
                merged->latched_buttons_released |= ctrl->latched_buttons_released;
                merged->latched_buttons_double_tap |= ctrl->latched_buttons_double_tap;
                merged->latched_buttons_repeat |= ctrl->latched_buttons_repeat;
                merged->buttons_pressed |= ctrl->buttons_pressed;
                merged->buttons_held |= ctrl->buttons_held;
                merged->buttons_released |= ctrl->buttons_released;
                merged->buttons_double_tap |= ctrl->buttons_double_tap;
                merged->buttons_repeat |= ctrl->buttons_repeat;
                merged->prev_buttons |= ctrl->prev_buttons;
            }
        }

        stick->stick_x = (s8)((f64)stick->stick_x * 0.25);
        stick->stick_y = (s8)((f64)stick->stick_y * 0.25);
        stick->latched_stick_x = (s8)((f64)stick->latched_stick_x * 0.25);
        stick->latched_stick_y = (s8)((f64)stick->latched_stick_y * 0.25);
        break;
    }
    case 1:
        osRecvMesg(&gCoreState_0103, &gCoreState_0098, CORE_CMD_MESG_BLOCK);
        osInvalICache(&gCoreState_0147, CORE_CMD_CONT_ICACHE_BYTES);
        osContGetQuery(&gCoreState_0099);
        for (port = 0; port < CORE_CMD_PORT_COUNT; port++) {
            CoreCmd_Update_0048(&ports[port]);
        }
        break;
    case 3:
        __osSdkHelper_035(&gCoreState_0103, &gCoreState_0099);
        /* fallthrough */
    case 2:
        break;
    default:
        break;
    }
}

void CoreCmd_Update_0046(void) {
    if (kCoreTable_0010[0] != 0U) {
        ActorFx_Update_0103(&gRenderState_0099);
        if (osRecvMesg(&gCoreState_0097, NULL, CORE_CMD_MESG_NOBLOCK) == 0) {
            void *ports_raw = &gActorState_0074;
            CoreCmdControllerState *ports = ports_raw;
            s32 port;
            u8 state;

            CoreCmd_Update_0045();
            for (port = 0; port < CORE_CMD_PORT_COUNT; port++) {
                CoreCmd_Update_0050(&ports[port]);
            }

            state = (u8)gCoreState_0096;
            if (state == 0U) {
                if (CoreCmd_Get_0072() != 0) {
                    gCoreState_0096 = 1;
                    osWritebackDCacheAll();
                    osContStartQuery(&gCoreState_0103);
                } else {
                    osContStartReadData(&gCoreState_0103);
                }
            } else if (state < 4U) {
                gCoreState_0096 = 0;
                osContStartReadData(&gCoreState_0103);
            }

            osSendMesg(&gCoreState_0097, NULL, CORE_CMD_MESG_NOBLOCK);
        }
    }
}
