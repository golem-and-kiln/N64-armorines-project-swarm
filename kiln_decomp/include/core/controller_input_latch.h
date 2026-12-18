#ifndef CORE_CONTROLLER_INPUT_LATCH_H
#define CORE_CONTROLLER_INPUT_LATCH_H

#include "common.h"

/* Controller input, latch snapshot, and rumble/pak state (0x218 bytes per port). */
typedef struct CoreControllerState {
    s8 port;
    u8 pad_01[0x13]; /* 0x01: unreferenced padding */
    u32 buttons_held;
    u32 buttons_pressed;
    u32 buttons_released;
    u32 buttons_double_tap;
    u32 buttons_repeat;
    u32 pad_28[0x21]; /* 0x28: unreferenced padding */
    u32 latched_buttons_held;
    u32 latched_buttons_pressed;
    u32 latched_buttons_released;
    u32 latched_buttons_double_tap;
    u32 latched_buttons_repeat;
    u8 stick_x;
    u8 stick_y;
    u8 latched_stick_x;
    u8 latched_stick_y;
    u16 flags;
    u16 pad_c6; /* 0xC6: unreferenced padding */
    f32 rumble_intensity;
    f32 rumble_accum;
    u8 pfs_state[0x68];
    u8 fx_primary[0x2C];
    u8 fx_secondary[0xB4];
} CoreControllerState;

STATIC_ASSERT(sizeof(CoreControllerState) == 0x218, "CoreControllerState size mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, buttons_held) == 0x14, "buttons_held offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, buttons_pressed) == 0x18, "buttons_pressed offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, buttons_released) == 0x1C, "buttons_released offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, buttons_double_tap) == 0x20, "buttons_double_tap offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, buttons_repeat) == 0x24, "buttons_repeat offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, latched_buttons_held) == 0xAC, "latched_buttons_held offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, latched_buttons_pressed) == 0xB0, "latched_buttons_pressed offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, latched_buttons_released) == 0xB4, "latched_buttons_released offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, latched_buttons_double_tap) == 0xB8, "latched_buttons_double_tap offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, latched_buttons_repeat) == 0xBC, "latched_buttons_repeat offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, stick_x) == 0xC0, "stick_x offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, stick_y) == 0xC1, "stick_y offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, latched_stick_x) == 0xC2, "latched_stick_x offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, latched_stick_y) == 0xC3, "latched_stick_y offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, flags) == 0xC4, "flags offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, rumble_intensity) == 0xC8, "rumble_intensity offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, rumble_accum) == 0xCC, "rumble_accum offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, pfs_state) == 0xD0, "pfs_state offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, fx_primary) == 0x138, "fx_primary offset mismatch");
STATIC_ASSERT(offsetof(CoreControllerState, fx_secondary) == 0x164, "fx_secondary offset mismatch");

#endif /* CORE_CONTROLLER_INPUT_LATCH_H */
