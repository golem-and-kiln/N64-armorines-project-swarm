#ifndef COMMAND_DISPATCH_PART02_H
#define COMMAND_DISPATCH_PART02_H

#include "common.h"

/* Extended view of gEngineConfig fields used by core command dispatch helpers. */
typedef struct CoreEngineConfigState {
    u32 reserved_00[7]; /* TODO */
    f32 current_time;
    u32 reserved_20[4]; /* TODO */
    f32 range_min;
    f32 range_max;
    u32 active_mode;
    s32 range_reached;
    u32 reserved_40[13]; /* TODO */
    u32 flags_74;
    u32 reserved_78[12]; /* TODO */
    void *slot_a8; /* TODO */
    void *slot_ac; /* TODO */
    u32 reserved_b0[17]; /* TODO */
    u32 slot_f4; /* TODO */
} CoreEngineConfigState;

STATIC_ASSERT(offsetof(CoreEngineConfigState, current_time) == 0x1C, "current_time offset mismatch");
STATIC_ASSERT(offsetof(CoreEngineConfigState, range_min) == 0x30, "range_min offset mismatch");
STATIC_ASSERT(offsetof(CoreEngineConfigState, range_max) == 0x34, "range_max offset mismatch");
STATIC_ASSERT(offsetof(CoreEngineConfigState, active_mode) == 0x38, "active_mode offset mismatch");
STATIC_ASSERT(offsetof(CoreEngineConfigState, range_reached) == 0x3C, "range_reached offset mismatch");
STATIC_ASSERT(offsetof(CoreEngineConfigState, flags_74) == 0x74, "flags_74 offset mismatch");
STATIC_ASSERT(offsetof(CoreEngineConfigState, slot_a8) == 0xA8, "slot_a8 offset mismatch");

/* Single-word state flag stored at the head of kCoreTable_0030. */
typedef struct CoreTableFlagWord {
    s32 flag_word;
} CoreTableFlagWord;

#endif /* COMMAND_DISPATCH_PART02_H */
