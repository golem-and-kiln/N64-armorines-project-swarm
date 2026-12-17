#ifndef CORE_ENGINE_MODE_AI_GUARDS_H
#define CORE_ENGINE_MODE_AI_GUARDS_H

#include "common.h"

/* Extended view of gEngineConfig fields used by core command dispatch helpers. */
typedef struct CoreEngineConfigState {
    u32 pad_00[7]; /* 0x00: unreferenced padding */
    f32 current_time;
    u32 pad_20[4]; /* 0x20: unreferenced padding */
    f32 range_min;
    f32 range_max;
    u32 active_mode;
    s32 range_reached;
    u32 pad_40[13]; /* 0x40: unreferenced padding */
    u32 flags_74;
    u32 pad_78[12]; /* 0x78: unreferenced padding */
    void *ambient_track_override; /* 0xA8: non-NULL suppresses ambient track updates during cinema */
    void *music_cue_override;     /* 0xAC: non-NULL suppresses music cue updates during cinema */
    u32 pad_b0[17]; /* 0xB0: unreferenced padding */
    u32 pending_cinema_index;     /* 0xF4: directory index of pending cinema (-1 if none) */
} CoreEngineConfigState;

STATIC_ASSERT(offsetof(CoreEngineConfigState, current_time) == 0x1C, "current_time offset mismatch");
STATIC_ASSERT(offsetof(CoreEngineConfigState, range_min) == 0x30, "range_min offset mismatch");
STATIC_ASSERT(offsetof(CoreEngineConfigState, range_max) == 0x34, "range_max offset mismatch");
STATIC_ASSERT(offsetof(CoreEngineConfigState, active_mode) == 0x38, "active_mode offset mismatch");
STATIC_ASSERT(offsetof(CoreEngineConfigState, range_reached) == 0x3C, "range_reached offset mismatch");
STATIC_ASSERT(offsetof(CoreEngineConfigState, flags_74) == 0x74, "flags_74 offset mismatch");
STATIC_ASSERT(offsetof(CoreEngineConfigState, ambient_track_override) == 0xA8, "ambient_track_override offset mismatch");

/* Single-word state flag stored at the head of kCoreTable_0030. */
typedef struct CoreTableFlagWord {
    s32 flag_word;
} CoreTableFlagWord;

#endif /* CORE_ENGINE_MODE_AI_GUARDS_H */
