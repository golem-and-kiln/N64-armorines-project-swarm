/* Controller input latch, status query, port enable flags, and rumble/pak sync helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/controller_input_latch.h"

#define CORE_CTRL_PORT_COUNT 4
#define CORE_CTRL_FLAG_CONNECTED 0x0001U
#define CORE_CTRL_FLAG_PAK_READY 0x0002U
#define CORE_CTRL_FLAG_RUMBLE_ACTIVE 0x0004U
#define CORE_CONT_NO_RESPONSE 0x08U
#define CORE_CONT_CARD_ON 0x01U
#define CORE_MESG_NOBLOCK 0
#define CORE_MESG_BLOCK 1

void CoreCmd_Get_0063(void *ctrl_ptr) {
    CoreControllerState *ctrl = ctrl_ptr;
    u32 pressed = ctrl->buttons_pressed;
    u32 released = ctrl->buttons_released;
    u32 double_tap = ctrl->buttons_double_tap;
    u32 repeat = ctrl->buttons_repeat;

    ctrl->buttons_pressed = 0U;
    ctrl->buttons_released = 0U;
    ctrl->buttons_double_tap = 0U;
    ctrl->buttons_repeat = 0U;

    ctrl->latched_stick_x = ctrl->stick_x;
    ctrl->latched_stick_y = ctrl->stick_y;
    ctrl->latched_buttons_held = ctrl->buttons_held;
    ctrl->latched_buttons_pressed = pressed;
    ctrl->latched_buttons_released = released;
    ctrl->latched_buttons_double_tap = double_tap;
    ctrl->latched_buttons_repeat = repeat;
}

s32 CoreCmd_Update_0064(s32 block_mode) {
    return (osRecvMesg(&gCoreState_0097, NULL, block_mode) == 0) ? 1 : 0;
}

void CoreCmd_Update_0065(void) {
    osSendMesg(&gCoreState_0097, NULL, CORE_MESG_NOBLOCK);
}

s32 CoreCmd_Update_0066(s32 port) {
    if (CoreCmd_Get_0073(port) != 0U) {
        void *raw = gCoreState_0102;
        s32 *port_flags = raw;
        s32 prev_value = port_flags[port];

        port_flags[port] = 0;
        return prev_value;
    }
    return 0;
}

s32 CoreCmd_Update_0067(s32 port) {
    if (CoreCmd_Get_0073(port) != 0U) {
        void *raw = gCoreState_0102;
        s32 *port_flags = raw;

        return port_flags[port];
    }
    return 0;
}

s32 CoreCmd_Get_0068(s32 port) {
    return ((gCoreState_0101[port * 4] & CORE_CONT_NO_RESPONSE) == 0U) ? 1 : 0;
}

s32 CoreCmd_Get_0069(s32 port) {
    return (s32)(gCoreState_0100[port * 4] & CORE_CONT_CARD_ON);
}

s32 CoreCmd_Get_0070(void) {
    s32 port;

    for (port = 0; port < CORE_CTRL_PORT_COUNT; port++) {
        if ((gCoreState_0101[port * 4] & CORE_CONT_NO_RESPONSE) == 0U) {
            return 1;
        }
    }
    return 0;
}

s32 CoreCmd_Get_0071(void) {
    s32 connected_count = 0;
    s32 port;

    for (port = 0; port < CORE_CTRL_PORT_COUNT; port++) {
        if ((gCoreState_0101[port * 4] & CORE_CONT_NO_RESPONSE) == 0U) {
            connected_count++;
        }
    }
    return connected_count;
}

s32 CoreCmd_Get_0072(void) {
    s32 port;

    for (port = 0; port < CORE_CTRL_PORT_COUNT; port++) {
        if (gCoreState_0082[port] != 0U) {
            return 1;
        }
    }
    return 0;
}

u8 CoreCmd_Get_0073(s32 port) {
    return gCoreState_0082[port];
}

void CoreCmd_Get_0074(s32 port) {
    gCoreState_0082[port] = 1U;
}

void CoreCmd_Step_0075(s32 port) {
    gCoreState_0082[port] = 0U;
}

void CoreCmd_Get_0076(void) {
    s32 port;

    for (port = CORE_CTRL_PORT_COUNT - 1; port >= 0; port--) {
        gCoreState_0082[port] = 1U;
    }
}

void CoreCmd_Get_0077(void) {
    s32 port;

    for (port = CORE_CTRL_PORT_COUNT - 1; port >= 0; port--) {
        gCoreState_0082[port] = 0U;
    }
}

void CoreCmd_Update_0078(void *ctrl_ptr) {
    CoreControllerState *ctrl = ctrl_ptr;

    if (kCoreTable_0010[0] != 0U && (ctrl->flags & CORE_CTRL_FLAG_CONNECTED) != 0U) {
        osRecvMesg(&gCoreState_0097, NULL, CORE_MESG_BLOCK);
        CoreCmd_Update_0045();
        gCoreState_0096 = 2;
        ctrl->rumble_intensity = 0.0f;
        ctrl->rumble_accum = 0.0f;
        ctrl->flags = (u16)(ctrl->flags & ~CORE_CTRL_FLAG_RUMBLE_ACTIVE);
        ActorFx_Update_0101(ctrl->fx_primary, ctrl->fx_secondary, 3);
        __osSdkHelper_039(&gCoreState_0103, ctrl->pfs_state, ctrl->port);
        __osSdkHelper_037(ctrl->pfs_state);
        __osSdkHelper_037(ctrl->pfs_state);
        if (__osSdkHelper_039(&gCoreState_0103, ctrl->pfs_state, ctrl->port) == 0) {
            ctrl->flags = (u16)(ctrl->flags | CORE_CTRL_FLAG_PAK_READY);
        }
        gCoreState_0096 = 2;
        osSendMesg(&gCoreState_0097, NULL, CORE_MESG_NOBLOCK);
    }
}
