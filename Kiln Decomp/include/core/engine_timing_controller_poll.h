#ifndef CORE_ENGINE_TIMING_CONTROLLER_POLL_H
#define CORE_ENGINE_TIMING_CONTROLLER_POLL_H

#include "common.h"

typedef void (*CoreCmdCallbackFn)(void);

/* Extended view of gEngineConfig fields used by core command dispatch helpers. */
typedef struct CoreCmdEngineState {
    void *alloc_block;
    void *track_table;
    u32 pad_08; /* 0x08: unreferenced padding */
    CoreCmdCallbackFn on_shutdown_cb;
    CoreCmdCallbackFn on_cleanup_cb;
    u32 pad_14[2]; /* 0x14: unreferenced padding */
    f32 current_time;
    f32 prev_time;
    u32 pad_24[2]; /* 0x24: unreferenced padding */
    f32 duration_limit;
    f32 range_min;
    f32 range_max;
    u32 active_mode;
    s32 range_reached;
    u32 pad_40; /* 0x40: unreferenced padding */
    s32 cleanup_done;
    s32 shutdown_done;
    u32 pad_4c[4]; /* 0x4C: unreferenced padding */
    s32 force_cleanup_flag;
    u32 fade_out_active; /* 0x60: non-zero while fade-out is active */
    u32 pad_64[15]; /* 0x64: unreferenced padding */
    f32 scale_factor;
    u32 pad_a4[3]; /* 0xA4: unreferenced padding */
    s32 fog_color_override; /* 0xB0: packed RGB fog color override (-1 if unused) */
    s32 end_trigger_armed;
    u32 pad_b8[16]; /* 0xB8: unreferenced padding */
    s32 mode_code; /* 0xF8: active or pending cinema mode identifier */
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
STATIC_ASSERT(offsetof(CoreCmdEngineState, fade_out_active) == 0x60U, "fade_out_active offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, scale_factor) == 0xA0U, "scale_factor offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineState, fog_color_override) == 0xB0U, "fog_color_override offset mismatch");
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
    u8 pad_05; /* 0x05: unreferenced padding */
} CoreCmdContPad;

STATIC_ASSERT(sizeof(CoreCmdContPad) == 0x06U, "CoreCmdContPad size mismatch");
STATIC_ASSERT(offsetof(CoreCmdContPad, stick_x) == 0x02U, "stick_x offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdContPad, stick_y) == 0x03U, "stick_y offset mismatch");

/* Per-port controller input and latched snapshot state (0x218 bytes per port). */
typedef struct CoreCmdControllerState {
    s8 port;
    u8 pad_01[0x0F]; /* 0x01: unreferenced padding */
    u32 prev_buttons;
    u32 buttons_held;
    u32 buttons_pressed;
    u32 buttons_released;
    u32 buttons_double_tap;
    u32 buttons_repeat;
    u32 pad_28[0x20]; /* 0x28: unreferenced padding */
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
    u16 pad_c6; /* 0xC6: unreferenced padding */
    u8 pad_c8[0x150]; /* 0xC8: unreferenced padding */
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
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;
} CoreCmdFrameTiming;

STATIC_ASSERT(offsetof(CoreCmdFrameTiming, frame_step) == 0x04U, "frame_step offset mismatch");

/* Single-word global state slot stored in u8 table buffers. */
typedef struct CoreCmdWordBox {
    s32 word_value;
} CoreCmdWordBox;

#endif /* CORE_ENGINE_TIMING_CONTROLLER_POLL_H */
