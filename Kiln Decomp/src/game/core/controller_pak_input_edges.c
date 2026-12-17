/* Controller pak status tracking, analog/button edge processing, rumble updates, and menu navigation input checks. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/controller_pak_input_edges.h"

#define CORE_CMD_PORT_COUNT              4
#define CORE_CMD_BUTTON_TIMING_SLOTS     0x20
#define CORE_CMD_TRACKED_BUTTON_BITS     20

#define CORE_CMD_CTRL_FLAG_CONNECTED     0x0001U
#define CORE_CMD_CTRL_FLAG_PAK_READY     0x0002U
#define CORE_CMD_CTRL_FLAG_RUMBLE_ACTIVE 0x0004U

#define CORE_CMD_CONT_NO_RESPONSE        0x08U
#define CORE_CMD_CONT_MODE_RUMBLE_RESET  2

#define CORE_CMD_STICK_DIGITAL_THRESH    0x1E
#define CORE_CMD_STICK_DEADZONE          3
#define CORE_CMD_STICK_MAX_F64           80.0
#define CORE_CMD_STICK_MAX_F32           80.0f

#define CORE_CMD_STICK_POS_Y_BIT         0x00010000U
#define CORE_CMD_STICK_NEG_X_BIT         0x00020000U
#define CORE_CMD_STICK_POS_X_BIT         0x00040000U
#define CORE_CMD_STICK_NEG_Y_BIT         0x00080000U

#define CORE_CMD_DOUBLE_TAP_WINDOW       0x1E
#define CORE_CMD_DOUBLE_TAP_MAX          0x1F
#define CORE_CMD_REPEAT_INITIAL_DELAY    0x30U
#define CORE_CMD_REPEAT_RELOAD           4U
#define CORE_CMD_QUICK_RELEASE_WINDOW    0x11U

#define CORE_CMD_WORLD_STATE_ACTIVE_PLAY 0x0CU
#define CORE_CMD_MESG_NOBLOCK            0
#define CORE_CMD_MESG_BLOCK              1

#define CORE_CMD_HUD_SFX_CONFIRM         0x816
#define CORE_CMD_HUD_SFX_MOVE            0x80C

static void CoreCmd_ResetControllerRumble(CoreCmdCtrlState *ctrl) {
    osRecvMesg(&gCoreState_0097, NULL, CORE_CMD_MESG_BLOCK);
    CoreCmd_Update_0045();
    gCoreState_0096 = CORE_CMD_CONT_MODE_RUMBLE_RESET;
    ctrl->rumble_intensity = 0.0f;
    ctrl->rumble_accum = 0.0f;
    ctrl->flags = (u16)(ctrl->flags & ~CORE_CMD_CTRL_FLAG_RUMBLE_ACTIVE);
    ActorFx_Update_0101(ctrl->fx_primary, ctrl->fx_secondary, 3);
    __osSdkHelper_039(&gCoreState_0103, ctrl->pfs_state, ctrl->port);
    __osSdkHelper_037(ctrl->pfs_state);
    __osSdkHelper_037(ctrl->pfs_state);
    if (__osSdkHelper_039(&gCoreState_0103, ctrl->pfs_state, ctrl->port) == 0) {
        ctrl->flags = (u16)(ctrl->flags | CORE_CMD_CTRL_FLAG_PAK_READY);
    }
    gCoreState_0096 = CORE_CMD_CONT_MODE_RUMBLE_RESET;
    osSendMesg(&gCoreState_0097, NULL, CORE_CMD_MESG_NOBLOCK);
}

static s32 CoreCmd_TriggerHudNavSfx(u32 button_field, u32 mask, s16 sfx_id) {
    if ((button_field & mask) != 0U) {
        void *raw = kCoreTable_0016;
        const s32 *sfx_enabled = raw;

        if (*sfx_enabled != 0) {
            Hud_Update_0136(1.0f);
            Hud_Update_0114(sfx_id);
        }
        return 1;
    }
    return 0;
}

void CoreCmd_Update_0047(void) {
    void *present_raw = gCoreState_0084;
    s32 *pak_present = present_raw;
    void *removed_raw = gCoreState_0105;
    s32 *pak_removed = removed_raw;
    void *changed_raw = gCoreState_0102;
    s32 *pak_changed = changed_raw;
    s32 port;

    for (port = 0; port < CORE_CMD_PORT_COUNT; port++) {
        if (CoreCmd_Get_0073(port) == 0U) {
            pak_changed[port] = 0;
            pak_removed[port] = 0;
            pak_present[port] = 0;
        } else if (gCoreState_0100[port * 4] != 0U) {
            if (CoreCmd_Get_0069(port) != 0) {
                pak_present[port] = 1;
                if (pak_removed[port] != 0) {
                    pak_changed[port] = 1;
                    pak_removed[port] = 0;
                }
            } else if (pak_present[port] != 0) {
                pak_removed[port] = 1;
            }
        }
    }
}

void CoreCmd_Update_0048(void *ctrl_ptr) {
    CoreCmdCtrlState *ctrl = ctrl_ptr;
    s8 port = ctrl->port;
    s32 is_connected = ((gCoreState_0101[port * 4] & CORE_CMD_CONT_NO_RESPONSE) == 0U) ? 1 : 0;

    if (is_connected != 0) {
        if ((ctrl->flags & CORE_CMD_CTRL_FLAG_CONNECTED) == 0U) {
            s32 slot;

            ctrl->port = port;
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

            for (slot = 0; slot < CORE_CMD_BUTTON_TIMING_SLOTS; slot++) {
                ctrl->button_timings[slot].tap_count = 0U;
                ctrl->button_timings[slot].idle_timer = 0;
                ctrl->button_timings[slot].repeat_timer = CORE_CMD_REPEAT_INITIAL_DELAY;
                ctrl->button_timings[slot].hold_timer = 0U;
            }

            if ((gCoreState_0101[port * 4] & CORE_CMD_CONT_NO_RESPONSE) == 0U) {
                ctrl->flags = (u16)(ctrl->flags | CORE_CMD_CTRL_FLAG_CONNECTED);
            } else {
                ctrl->flags = (u16)(ctrl->flags & ~CORE_CMD_CTRL_FLAG_CONNECTED);
            }
            ctrl->rumble_intensity = 0.0f;
            ctrl->rumble_accum = 0.0f;
            ActorFx_Update_0101(ctrl->fx_primary, ctrl->fx_secondary, 3);
        }
        ctrl->flags = (u16)(ctrl->flags | CORE_CMD_CTRL_FLAG_CONNECTED);
    } else {
        ctrl->flags = (u16)(ctrl->flags & ~CORE_CMD_CTRL_FLAG_CONNECTED);
    }
}

void CoreCmd_Calc_0049(void *ctrl_ptr, s8 raw_stick_x, s32 raw_stick_y, s32 raw_buttons) {
    CoreCmdCtrlState *ctrl = ctrl_ptr;
    s8 stick_y_in = (s8)raw_stick_y;
    s8 adj_x;
    s8 adj_y;
    f32 clamped_x;
    f32 clamped_y;
    u32 buttons;
    u32 prev_buttons;
    u32 newly_pressed;
    s32 bit;

    if ((ctrl->flags & CORE_CMD_CTRL_FLAG_CONNECTED) == 0U) {
        return;
    }

    buttons = (u32)raw_buttons & 0xFFFFU;
    if (raw_stick_x < -CORE_CMD_STICK_DIGITAL_THRESH) {
        buttons |= CORE_CMD_STICK_NEG_X_BIT;
    } else if (raw_stick_x >= CORE_CMD_STICK_DIGITAL_THRESH + 1) {
        buttons |= CORE_CMD_STICK_POS_X_BIT;
    }

    if (stick_y_in < -CORE_CMD_STICK_DIGITAL_THRESH) {
        buttons |= CORE_CMD_STICK_NEG_Y_BIT;
    } else if (stick_y_in >= CORE_CMD_STICK_DIGITAL_THRESH + 1) {
        buttons |= CORE_CMD_STICK_POS_Y_BIT;
    }

    if (raw_stick_x > 0) {
        adj_x = (s8)(raw_stick_x - CORE_CMD_STICK_DEADZONE);
        if (adj_x < 0) {
            adj_x = 0;
        }
    } else {
        adj_x = (s8)(raw_stick_x + CORE_CMD_STICK_DEADZONE);
        if (adj_x > 0) {
            adj_x = 0;
        }
    }

    if (stick_y_in > 0) {
        adj_y = (s8)(stick_y_in - CORE_CMD_STICK_DEADZONE);
        if (adj_y < 0) {
            adj_y = 0;
        }
    } else {
        adj_y = (s8)(stick_y_in + CORE_CMD_STICK_DEADZONE);
        if (adj_y > 0) {
            adj_y = 0;
        }
    }

    clamped_x = (f32)adj_x;
    clamped_y = (f32)adj_y;
    if ((f64)clamped_x < -CORE_CMD_STICK_MAX_F64) {
        clamped_x = -CORE_CMD_STICK_MAX_F32;
    }
    if ((f64)clamped_x > CORE_CMD_STICK_MAX_F64) {
        clamped_x = CORE_CMD_STICK_MAX_F32;
    }
    if ((f64)clamped_y < -CORE_CMD_STICK_MAX_F64) {
        clamped_y = -CORE_CMD_STICK_MAX_F32;
    }
    if ((f64)clamped_y > CORE_CMD_STICK_MAX_F64) {
        clamped_y = CORE_CMD_STICK_MAX_F32;
    }

    ctrl->stick_x = (s8)(s32)clamped_x;
    ctrl->stick_y = (s8)(s32)clamped_y;

    prev_buttons = ctrl->buttons_held;
    newly_pressed = (prev_buttons ^ buttons) & buttons;
    ctrl->buttons_held = buttons;
    ctrl->prev_buttons = prev_buttons;
    ctrl->buttons_pressed |= newly_pressed;
    ctrl->buttons_repeat |= newly_pressed;

    for (bit = 0; bit < CORE_CMD_TRACKED_BUTTON_BITS; bit++) {
        u32 mask = 1U << bit;
        CoreCmdButtonTiming *timing = &ctrl->button_timings[bit];

        if ((newly_pressed & mask) != 0U) {
            if (timing->idle_timer >= CORE_CMD_DOUBLE_TAP_WINDOW) {
                timing->tap_count = 1U;
                timing->idle_timer = 0;
            } else {
                timing->idle_timer = 0;
                timing->tap_count = (u8)(timing->tap_count + 1U);
                if ((s8)timing->tap_count >= 2) {
                    ctrl->buttons_double_tap |= mask;
                    timing->tap_count = 0U;
                }
            }
        }

        timing->idle_timer = (s8)(timing->idle_timer + 1);
        if (timing->idle_timer >= CORE_CMD_DOUBLE_TAP_MAX) {
            timing->idle_timer = CORE_CMD_DOUBLE_TAP_WINDOW;
        }

        if ((buttons & mask) != 0U) {
            u8 prev_repeat;
            u8 next_repeat;

            if (timing->hold_timer < 0xFFU) {
                timing->hold_timer = (u8)(timing->hold_timer + 1U);
            }
            prev_repeat = timing->repeat_timer;
            next_repeat = (u8)(prev_repeat - 1U);
            timing->repeat_timer = next_repeat;
            if ((s8)next_repeat < 0) {
                timing->repeat_timer = (u8)(prev_repeat + CORE_CMD_REPEAT_RELOAD);
                ctrl->buttons_repeat |= mask;
            }
        } else {
            if (timing->hold_timer < CORE_CMD_QUICK_RELEASE_WINDOW &&
                (ctrl->prev_buttons & mask) != 0U) {
                ctrl->buttons_released |= mask;
            }
            timing->hold_timer = 0U;
            ctrl->buttons_repeat &= ~mask;
            timing->repeat_timer = CORE_CMD_REPEAT_INITIAL_DELAY;
        }
    }
}

void CoreCmd_Update_0050(void *ctrl_ptr) {
    CoreCmdCtrlState *ctrl = ctrl_ptr;
    void *world_raw = gWorldState_0098;
    const s32 *world_paused = world_raw;

    if ((ctrl->flags & CORE_CMD_CTRL_FLAG_PAK_READY) == 0U) {
        return;
    }

    if ((ctrl->flags & CORE_CMD_CTRL_FLAG_RUMBLE_ACTIVE) == 0U ||
        *world_paused != 0 ||
        gRenderState_0106 != 0 ||
        gAiState_0052 != CORE_CMD_WORLD_STATE_ACTIVE_PLAY) {
        ctrl->rumble_intensity = 0.0f;
        ActorFx_Update_0104(ctrl->fx_primary);
    } else {
        f32 world_rumble;
        f32 local_rumble;

        ActorFx_Update_0103(ctrl->fx_primary);
        world_rumble = ActorFx_Update_0096(&gRenderState_0099, ctrl->pos.x, ctrl->pos.y, ctrl->pos.z);
        local_rumble = ActorFx_Update_0096(ctrl->fx_primary, 0.0f, 0.0f, 0.0f);
        ctrl->rumble_intensity = world_rumble + local_rumble;
    }

    if ((ctrl->flags & CORE_CMD_CTRL_FLAG_RUMBLE_ACTIVE) != 0U) {
        if (ctrl->rumble_intensity != 0.0f) {
            f32 next_accum = ctrl->rumble_accum + ctrl->rumble_intensity;

            ctrl->rumble_accum = next_accum;
            if (next_accum >= 1.0f) {
                ctrl->rumble_accum = next_accum - 1.0f;
                __osSdkHelper_038(ctrl->pfs_state);
                return;
            }
        }
        __osSdkHelper_037(ctrl->pfs_state);
    }
}

void CoreCmd_Update_0051(void *ctrl_ptr, s32 enable_rumble) {
    CoreCmdCtrlState *ctrl = ctrl_ptr;

    if (enable_rumble != 0) {
        ctrl->flags = (u16)(ctrl->flags | CORE_CMD_CTRL_FLAG_RUMBLE_ACTIVE);
    } else {
        ctrl->flags = (u16)(ctrl->flags & ~CORE_CMD_CTRL_FLAG_RUMBLE_ACTIVE);
    }

    if (enable_rumble == 0 &&
        kCoreTable_0010[0] != 0U &&
        (ctrl->flags & CORE_CMD_CTRL_FLAG_CONNECTED) != 0U) {
        CoreCmd_ResetControllerRumble(ctrl);
    }
}

void CoreCmd_Update_0052(void) {
    void *ports_raw = &gActorState_0074;
    CoreCmdCtrlState *ports = ports_raw;
    s32 port;

    for (port = 0; port < CORE_CMD_PORT_COUNT; port++) {
        CoreCmdCtrlState *ctrl = &ports[port];

        if (kCoreTable_0010[0] != 0U &&
            (ctrl->flags & CORE_CMD_CTRL_FLAG_CONNECTED) != 0U) {
            CoreCmd_ResetControllerRumble(ctrl);
        }
    }
}

s32 CoreCmd_Update_0053(void *ctrl_ptr) {
    const CoreCmdCtrlState *ctrl = ctrl_ptr;

    if ((ctrl->latched_buttons_pressed & 0x1000U) != 0U) {
        void *raw = kCoreTable_0016;
        const s32 *sfx_enabled = raw;

        if (*sfx_enabled != 0 && SwarmContext_GetActiveMode() == 0U) {
            Hud_Update_0136(1.0f);
            Hud_Update_0114(CORE_CMD_HUD_SFX_CONFIRM);
        }
        return 1;
    }
    return 0;
}

s32 CoreCmd_Update_0054(void *ctrl_ptr) {
    const CoreCmdCtrlState *ctrl = ctrl_ptr;

    return CoreCmd_TriggerHudNavSfx(ctrl->latched_buttons_pressed, 0x4000U, CORE_CMD_HUD_SFX_CONFIRM);
}

s32 CoreCmd_Update_0055(void *ctrl_ptr) {
    const CoreCmdCtrlState *ctrl = ctrl_ptr;

    return CoreCmd_TriggerHudNavSfx(ctrl->latched_buttons_pressed, 0x9000U, CORE_CMD_HUD_SFX_CONFIRM);
}

s32 CoreCmd_Update_0056(void *ctrl_ptr) {
    const CoreCmdCtrlState *ctrl = ctrl_ptr;

    return CoreCmd_TriggerHudNavSfx(ctrl->latched_buttons_repeat, 0x00020202U, CORE_CMD_HUD_SFX_CONFIRM);
}

s32 CoreCmd_Update_0057(void *ctrl_ptr) {
    const CoreCmdCtrlState *ctrl = ctrl_ptr;

    return CoreCmd_TriggerHudNavSfx(ctrl->latched_buttons_repeat, 0x00040101U, CORE_CMD_HUD_SFX_MOVE);
}

s32 CoreCmd_Update_0058(void *ctrl_ptr) {
    const CoreCmdCtrlState *ctrl = ctrl_ptr;

    return CoreCmd_TriggerHudNavSfx(ctrl->latched_buttons_repeat, 0x00010808U, CORE_CMD_HUD_SFX_MOVE);
}

s32 CoreCmd_Update_0059(void *ctrl_ptr) {
    const CoreCmdCtrlState *ctrl = ctrl_ptr;

    return CoreCmd_TriggerHudNavSfx(ctrl->latched_buttons_repeat, 0x00080404U, CORE_CMD_HUD_SFX_MOVE);
}

s32 CoreCmd_Update_0060(void *ctrl_ptr) {
    const CoreCmdCtrlState *ctrl = ctrl_ptr;

    return CoreCmd_TriggerHudNavSfx(ctrl->latched_buttons_pressed, 0x4000U, CORE_CMD_HUD_SFX_CONFIRM);
}

s32 CoreCmd_Update_0061(void *ctrl_ptr) {
    const CoreCmdCtrlState *ctrl = ctrl_ptr;

    return CoreCmd_TriggerHudNavSfx(ctrl->latched_buttons_pressed, 0x8000U, CORE_CMD_HUD_SFX_CONFIRM);
}

void CoreCmd_Update_0062(void) {
    if (kCoreTable_0010[0] != 0U) {
        void *ports_raw = &gActorState_0074;
        CoreCmdCtrlState *ports = ports_raw;
        s32 port;

        for (port = 0; port < CORE_CMD_PORT_COUNT; port++) {
            CoreCmd_Get_0063(&ports[port]);
        }
        CoreCmd_Get_0063(gActorState_0073);
    }
}
