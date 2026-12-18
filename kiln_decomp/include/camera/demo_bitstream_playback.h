#ifndef CAMERA_DEMO_BITSTREAM_PLAYBACK_H
#define CAMERA_DEMO_BITSTREAM_PLAYBACK_H

#include "common.h"

#define CAMERA_SCRIPT_MAX_PLAYERS  4
#define CAMERA_SCRIPT_WORLD_WORDS  100
#define CAMERA_SCRIPT_TABLE_ADDR   0x004394C4U

/* Byte-stream view used for MSB-first bit extraction without raw byte-pointer casts. */
typedef struct CameraBitBuffer {
    u8 bytes[1];
} CameraBitBuffer;

/* Table entry holding a 32-bit overlay address of a CameraScriptHeader (NULL-terminated). */
typedef struct CameraScriptTableEntry {
    u32 script_addr;
} CameraScriptTableEntry;

STATIC_ASSERT(sizeof(CameraScriptTableEntry) == 0x04U, "CameraScriptTableEntry size mismatch");

typedef void (*CameraStreamStepFn)(void *stream);
typedef s32 (*CameraStreamReadFn)(void *stream);

/* Bitstream decoder channel state (0x20 bytes). */
typedef struct CameraBitStream {
    s32 value;
    const void *data;
    u32 bit_pos;
    s32 timer;
    s32 channel_id;
    CameraStreamStepFn on_step;
    s32 extra_18;
    CameraStreamReadFn on_read;
} CameraBitStream;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(CameraBitStream) == 0x20U, "CameraBitStream size mismatch");
STATIC_ASSERT(offsetof(CameraBitStream, data) == 0x04U, "CameraBitStream data offset mismatch");
STATIC_ASSERT(offsetof(CameraBitStream, bit_pos) == 0x08U, "CameraBitStream bit_pos offset mismatch");
STATIC_ASSERT(offsetof(CameraBitStream, timer) == 0x0CU, "CameraBitStream timer offset mismatch");
STATIC_ASSERT(offsetof(CameraBitStream, channel_id) == 0x10U, "CameraBitStream channel_id offset mismatch");
STATIC_ASSERT(offsetof(CameraBitStream, on_step) == 0x14U, "CameraBitStream on_step offset mismatch");
STATIC_ASSERT(offsetof(CameraBitStream, extra_18) == 0x18U, "CameraBitStream extra_18 offset mismatch");
STATIC_ASSERT(offsetof(CameraBitStream, on_read) == 0x1CU, "CameraBitStream on_read offset mismatch");
#endif

/* Per-player character/config entry embedded in CameraScriptHeader (2 bytes). */
typedef struct CameraScriptPlayerConfig {
    u8 pad_00; /* 0x00: unreferenced padding */
    u8 character_id;
} CameraScriptPlayerConfig;

STATIC_ASSERT(sizeof(CameraScriptPlayerConfig) == 0x02U, "CameraScriptPlayerConfig size mismatch");

/* Script header describing recorded input streams and session setup. */
typedef struct CameraScriptHeader {
    u16 rng_seed;
    s16 player_count;
    s16 frame_count;
    s16 timing_bit_offset;
    CameraScriptPlayerConfig player_configs[CAMERA_SCRIPT_MAX_PLAYERS];
    s16 button_bit_offsets[CAMERA_SCRIPT_MAX_PLAYERS];
    s16 stick_x_bit_offsets[CAMERA_SCRIPT_MAX_PLAYERS];
    s16 stick_y_bit_offsets[CAMERA_SCRIPT_MAX_PLAYERS];
} CameraScriptHeader;

STATIC_ASSERT(offsetof(CameraScriptHeader, player_count) == 0x02U, "CameraScriptHeader player_count offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptHeader, frame_count) == 0x04U, "CameraScriptHeader frame_count offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptHeader, timing_bit_offset) == 0x06U, "CameraScriptHeader timing_bit_offset offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptHeader, player_configs) == 0x08U, "CameraScriptHeader player_configs offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptHeader, button_bit_offsets) == 0x10U, "CameraScriptHeader button_bit_offsets offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptHeader, stick_x_bit_offsets) == 0x18U, "CameraScriptHeader stick_x_bit_offsets offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptHeader, stick_y_bit_offsets) == 0x20U, "CameraScriptHeader stick_y_bit_offsets offset mismatch");

/* Full camera/demo input playback state overlaid onto gSubsystemStatus (0x360 bytes). */
typedef struct CameraScriptPlaybackState {
    u32 header_word;
    u32 primary_active;
    u32 secondary_active;
    s32 first_frame_flag;
    s32 finished_flag;
    CameraBitStream button_streams[CAMERA_SCRIPT_MAX_PLAYERS];
    CameraBitStream stick_x_streams[CAMERA_SCRIPT_MAX_PLAYERS];
    CameraBitStream stick_y_streams[CAMERA_SCRIPT_MAX_PLAYERS];
    CameraBitStream timing_stream;
    s32 player_count;
    s32 aux_state_1b8; /* 0x1B8: cleared to 0 when starting camera script playback */
    s32 frames_remaining;
    f32 elapsed_time;
    u32 checksum;
    s32 saved_world_valid;
    u32 saved_world_words[CAMERA_SCRIPT_WORLD_WORDS];
    s32 script_index;
} CameraScriptPlaybackState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, first_frame_flag) == 0x0CU, "first_frame_flag offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, finished_flag) == 0x10U, "finished_flag offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, button_streams) == 0x14U, "button_streams offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, stick_x_streams) == 0x94U, "stick_x_streams offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, stick_y_streams) == 0x114U, "stick_y_streams offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, timing_stream) == 0x194U, "timing_stream offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, player_count) == 0x1B4U, "player_count offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, frames_remaining) == 0x1BCU, "frames_remaining offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, elapsed_time) == 0x1C0U, "elapsed_time offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, checksum) == 0x1C4U, "checksum offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, saved_world_valid) == 0x1C8U, "saved_world_valid offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, saved_world_words) == 0x1CCU, "saved_world_words offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptPlaybackState, script_index) == 0x35CU, "script_index offset mismatch");
#endif

/* Frame timing header overlaid at kCameraTable_0008. */
typedef struct CameraScriptFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;
} CameraScriptFrameTiming;

STATIC_ASSERT(offsetof(CameraScriptFrameTiming, frame_step) == 0x04U, "frame_step offset mismatch");

/* Per-player slot inside the world session block at gWorldState_0093 (0x42 bytes). */
typedef struct CameraWorldPlayerSlot {
    u8 is_active; /* 0x00: non-zero when multiplayer player slot is active (base 0xAC) */
    u8 pad_01[7]; /* 0x01: unreferenced padding */
    u8 character_id_b4;
    u8 pad_09[0x39]; /* 0x09: unreferenced padding */
} CameraWorldPlayerSlot;

STATIC_ASSERT(sizeof(CameraWorldPlayerSlot) == 0x42U, "CameraWorldPlayerSlot size mismatch");
STATIC_ASSERT(offsetof(CameraWorldPlayerSlot, character_id_b4) == 0x08U, "character_id_b4 offset mismatch");

/* World session block overlaid onto gWorldState_0093. */
typedef struct CameraWorldSession {
    u8 pad_00[0x19]; /* 0x00: unreferenced padding */
    u8 splitscreen_mode; /* 0x19: gActorFreezeFlag; cleared to 0 when player_count < 2 */
    u8 pad_1a[0x50]; /* 0x1A: unreferenced padding */
    u8 is_single_player; /* 0x6A: set to 1 when player_count < 2, cleared to 0 otherwise */
    u8 pad_6b[0x41]; /* 0x6B: unreferenced padding */
    CameraWorldPlayerSlot player_slots[CAMERA_SCRIPT_MAX_PLAYERS];
} CameraWorldSession;

STATIC_ASSERT(offsetof(CameraWorldSession, splitscreen_mode) == 0x19U, "splitscreen_mode offset mismatch");
STATIC_ASSERT(offsetof(CameraWorldSession, is_single_player) == 0x6AU, "is_single_player offset mismatch");
STATIC_ASSERT(offsetof(CameraWorldSession, player_slots) == 0xACU, "player_slots offset mismatch");

/* Per-port controller input block overlaid onto gActorState_0074 (0x218 bytes per port). */
typedef struct CameraControllerPortState {
    u8 pad_00[0xAC]; /* 0x00: unreferenced padding */
    u32 latched_buttons_held;
    u8 pad_b0[0x12]; /* 0xB0: unreferenced padding */
    u8 latched_stick_x;
    u8 latched_stick_y;
    u8 pad_c4[0x154]; /* 0xC4: unreferenced padding */
} CameraControllerPortState;

STATIC_ASSERT(sizeof(CameraControllerPortState) == 0x218U, "CameraControllerPortState size mismatch");
STATIC_ASSERT(offsetof(CameraControllerPortState, latched_buttons_held) == 0xACU, "latched_buttons_held offset mismatch");
STATIC_ASSERT(offsetof(CameraControllerPortState, latched_stick_x) == 0xC2U, "latched_stick_x offset mismatch");
STATIC_ASSERT(offsetof(CameraControllerPortState, latched_stick_y) == 0xC3U, "latched_stick_y offset mismatch");

#endif /* CAMERA_DEMO_BITSTREAM_PLAYBACK_H */
