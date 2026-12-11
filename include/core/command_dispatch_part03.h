#ifndef COMMAND_DISPATCH_PART03_H
#define COMMAND_DISPATCH_PART03_H

#include "common.h"

typedef void (*CoreCmdCallbackFn)(void);

/* Extended view of gEngineConfig fields used by core command dispatch helpers. */
typedef struct CoreCmdEngineState {
    void *alloc_block;
    void *track_table;
    u32 reserved_08; /* TODO */
    CoreCmdCallbackFn on_shutdown_cb;
    CoreCmdCallbackFn on_cleanup_cb;
    u32 reserved_14[2]; /* TODO */
    f32 current_time;
    f32 prev_time;
    u32 reserved_24[2]; /* TODO */
    f32 duration_limit;
    f32 range_min;
    f32 range_max;
    u32 active_mode;
    s32 range_reached;
    u32 reserved_40; /* TODO */
    s32 cleanup_done;
    s32 shutdown_done;
    u32 reserved_4c[4]; /* TODO */
    s32 force_cleanup_flag;
    u32 state_60; /* TODO */
    u32 reserved_64[15]; /* TODO */
    f32 scale_factor;
    u32 reserved_a4[3]; /* TODO */
    s32 status_value; /* TODO */
    s32 end_trigger_armed;
    u32 reserved_b8[16]; /* TODO */
    s32 mode_code; /* TODO */
} CoreCmdEngineState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(CoreCmdEngineState, on_shutdown_cb) == 0x0CU, "on_shutdown_cb offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, on_cleanup_cb) == 0x10U, "on_cleanup_cb offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, current_time) == 0x1CU, "current_time offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, prev_time) == 0x20U, "prev_time offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, duration_limit) == 0x2CU, "duration_limit offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, range_min) == 0x30U, "range_min offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, active_mode) == 0x38U, "active_mode offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, range_reached) == 0x3CU, "range_reached offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, cleanup_done) == 0x44U, "cleanup_done offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, shutdown_done) == 0x48U, "shutdown_done offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, force_cleanup_flag) == 0x5CU, "force_cleanup_flag offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, state_60) == 0x60U, "state_60 offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, scale_factor) == 0xA0U, "scale_factor offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, status_value) == 0xB0U, "status_value offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, end_trigger_armed) == 0xB4U, "end_trigger_armed offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, mode_code) == 0xF8U, "mode_code offset mismatch");
#endif

/* Animation track header returned by Anim_Update_0003. */
typedef struct CoreCmdAnimTrackInfo {
    s16 loop_mode;
    s16 frame_count;
} CoreCmdAnimTrackInfo;

STATIC_ASSERT(sizeof(CoreCmdAnimTrackInfo) == 0x04U, "CoreCmdAnimTrackInfo size mismatch");

/* Scene animation playback cursor state. */
typedef struct CoreCmdAnimState {
    s8 mode;
    u8 sub_id;
    s16 frame;
    s16 prev_frame;
} CoreCmdAnimState;

STATIC_ASSERT(sizeof(CoreCmdAnimState) == 0x06U, "CoreCmdAnimState size mismatch");
STATIC_ASSERT(offsetof(CoreCmdAnimState, sub_id) == 0x01U, "sub_id offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdAnimState, frame) == 0x02U, "frame offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdAnimState, prev_frame) == 0x04U, "prev_frame offset mismatch");

/* N64 OSContPad 6-byte controller poll entry. */
typedef struct CoreCmdContPad {
    u16 button;
    s8 stick_x;
    s8 stick_y;
    u8 err_no;
    u8 reserved_05; /* TODO */
} CoreCmdContPad;

STATIC_ASSERT(sizeof(CoreCmdContPad) == 0x06U, "CoreCmdContPad size mismatch");
STATIC_ASSERT(offsetof(CoreCmdContPad, stick_x) == 0x02U, "stick_x offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdContPad, stick_y) == 0x03U, "stick_y offset mismatch");

/* Per-port controller input and latched snapshot state (0x218 bytes per port). */
typedef struct CoreCmdControllerState {
    s8 port;
    u8 reserved_01[0x0F]; /* TODO */
    u32 prev_buttons;
    u32 buttons_held;
    u32 buttons_pressed;
    u32 buttons_released;
    u32 buttons_double_tap;
    u32 buttons_repeat;
    u32 reserved_28[0x20]; /* TODO */
    u32 latched_prev_buttons;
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
    u16 reserved_c6; /* TODO */
    u8 reserved_c8[0x150]; /* TODO */
} CoreCmdControllerState;

STATIC_ASSERT(sizeof(CoreCmdControllerState) == 0x218U, "CoreCmdControllerState size mismatch");
STATIC_ASSERT(offsetof(CoreCmdControllerState, prev_buttons) == 0x10U, "prev_buttons offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdControllerState, buttons_held) == 0x14U, "buttons_held offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdControllerState, buttons_repeat) == 0x24U, "buttons_repeat offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdControllerState, latched_prev_buttons) == 0xA8U, "latched_prev_buttons offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdControllerState, latched_buttons_held) == 0xACU, "latched_buttons_held offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdControllerState, latched_buttons_repeat) == 0xBCU, "latched_buttons_repeat offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdControllerState, stick_x) == 0xC0U, "stick_x offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdControllerState, flags) == 0xC4U, "flags offset mismatch");

/* Merged controller analog stick byte quartet at gCoreState_0081. */
typedef struct CoreCmdStickSnapshot {
    s8 stick_x;
    s8 stick_y;
    s8 latched_stick_x;
    s8 latched_stick_y;
} CoreCmdStickSnapshot;

STATIC_ASSERT(sizeof(CoreCmdStickSnapshot) == 0x04U, "CoreCmdStickSnapshot size mismatch");

/* Frame timing table exposing the per-tick frame step. */
typedef struct CoreCmdFrameTiming {
    u32 reserved_00; /* TODO */
    f32 frame_step;
} CoreCmdFrameTiming;

STATIC_ASSERT(offsetof(CoreCmdFrameTiming, frame_step) == 0x04U, "frame_step offset mismatch");

/* Single-word global state slot stored in u8 table buffers. */
typedef struct CoreCmdWordBox {
    s32 word_value;
} CoreCmdWordBox;

#endif /* COMMAND_DISPATCH_PART03_H */
