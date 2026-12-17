#ifndef CORE_CONTROLLER_PAK_INPUT_EDGES_H
#define CORE_CONTROLLER_PAK_INPUT_EDGES_H

#include "common.h"
#include "types/swarm_structs.h"

/* Per-button timing state for double-tap, hold, and auto-repeat tracking. */
typedef struct CoreCmdButtonTiming {
    u8 tap_count;
    s8 idle_timer;
    u8 repeat_timer;
    u8 hold_timer;
} CoreCmdButtonTiming;

STATIC_ASSERT(sizeof(CoreCmdButtonTiming) == 0x04U, "CoreCmdButtonTiming size mismatch");

/* Per-port controller input, latched state, and rumble/pak control block (0x218 bytes). */
typedef struct CoreCmdCtrlState {
    s8 port;
    u8 pad_01[3]; /* 0x01: unreferenced padding */
    Vec3f pos;
    u32 prev_buttons;
    u32 buttons_held;
    u32 buttons_pressed;
    u32 buttons_released;
    u32 buttons_double_tap;
    u32 buttons_repeat;
    CoreCmdButtonTiming button_timings[0x20];
    u32 latched_prev_buttons;
    u32 latched_buttons_held;
    u32 latched_buttons_pressed;
    u32 latched_buttons_released;
    u32 latched_buttons_double_tap;
    u32 latched_buttons_repeat;
    s8 stick_x;
    s8 stick_y;
    s8 latched_stick_x;
    s8 latched_stick_y;
    u16 flags;
    u16 pad_c6; /* 0xC6: unreferenced padding */
    f32 rumble_intensity;
    f32 rumble_accum;
    u8 pfs_state[0x68];
    u8 fx_primary[0x2C];
    u8 fx_secondary[0xB4];
} CoreCmdCtrlState;

STATIC_ASSERT(sizeof(CoreCmdCtrlState) == 0x218U, "CoreCmdCtrlState size mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, pos) == 0x04U, "pos offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, prev_buttons) == 0x10U, "prev_buttons offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, buttons_held) == 0x14U, "buttons_held offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, buttons_pressed) == 0x18U, "buttons_pressed offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, buttons_released) == 0x1CU, "buttons_released offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, buttons_double_tap) == 0x20U, "buttons_double_tap offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, buttons_repeat) == 0x24U, "buttons_repeat offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, button_timings) == 0x28U, "button_timings offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, latched_buttons_pressed) == 0xB0U, "latched_buttons_pressed offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, latched_buttons_repeat) == 0xBCU, "latched_buttons_repeat offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, stick_x) == 0xC0U, "stick_x offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, stick_y) == 0xC1U, "stick_y offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, latched_stick_x) == 0xC2U, "latched_stick_x offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, latched_stick_y) == 0xC3U, "latched_stick_y offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, flags) == 0xC4U, "flags offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, rumble_intensity) == 0xC8U, "rumble_intensity offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, rumble_accum) == 0xCCU, "rumble_accum offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, pfs_state) == 0xD0U, "pfs_state offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, fx_primary) == 0x138U, "fx_primary offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdCtrlState, fx_secondary) == 0x164U, "fx_secondary offset mismatch");

#endif /* CORE_CONTROLLER_PAK_INPUT_EDGES_H */
