/* Core engine mode, time-window queries, AI dispatch guards, and state flag helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/engine_mode_ai_guards.h"

#define CORE_ENGINE_FLAG_ACTIVE_TARGET 0x0002U

s32 CoreCmd_Stub_0017(void) {
    return 0;
}

s32 CoreCmd_Get_0018(void) {
    void *raw = gEngineConfig;
    CoreEngineConfigState *config = raw;

    return (~config->pending_cinema_index != 0U) ? 1 : 0;
}

u32 SwarmContext_GetActiveMode(void) {
    return gEngineConfig->active_mode;
}

s32 CoreCmd_Calc_0019(void) {
    void *raw = gEngineConfig;
    CoreEngineConfigState *config = raw;

    if (config->active_mode != 0U) {
        f32 current_time = config->current_time;

        if (config->range_min <= current_time && current_time <= config->range_max) {
            return 1;
        }
    }
    return 0;
}

s32 CoreCmd_Calc_0020(void) {
    void *raw = gEngineConfig;
    CoreEngineConfigState *config = raw;

    if (config->active_mode != 0U && !(config->range_max < config->current_time)) {
        return 0;
    }
    return 1;
}

s32 CoreCmd_Update_0021(void) {
    if (SwarmContext_GetActiveMode() == 0U) {
        return (CoreCmd_Get_0018() == 0) ? 1 : 0;
    }
    return 0;
}

s32 CoreCmd_Get_0022(void) {
    void *raw = gEngineConfig;
    CoreEngineConfigState *config = raw;

    return config->range_reached;
}

void CoreCmd_Update_0023(void *target) {
    void *raw = gEngineConfig;
    CoreEngineConfigState *config = raw;

    if (config->active_mode != 0U && target != NULL) {
        SwarmAi_Update_0075(target);
    }
}

void CoreCmd_Update_0024(void *target) {
    void *raw = gEngineConfig;
    CoreEngineConfigState *config = raw;

    if (config->active_mode != 0U && target != NULL) {
        SwarmAi_Update_0078(target);
    }
}

void CoreCmd_Get_0025(void) {
    void *raw = kCoreTable_0030;
    CoreTableFlagWord *flag_state = raw;

    flag_state->flag_word = 1;
}

void CoreCmd_Step_0026(void) {
    void *raw = kCoreTable_0030;
    CoreTableFlagWord *flag_state = raw;

    flag_state->flag_word = 0;
}

s32 CoreCmd_Get_0027(void) {
    void *raw = kCoreTable_0030;
    CoreTableFlagWord *flag_state = raw;

    return flag_state->flag_word;
}

void CoreCmd_Get_0028(void) {
    void *raw = gEngineConfig;
    CoreEngineConfigState *config = raw;

    config->range_reached = 0;
}

s32 CoreCmd_Update_0029(void) {
    void *raw = gEngineConfig;
    CoreEngineConfigState *config = raw;

    if (CoreCmd_Calc_0019() == 0) {
        return 0;
    }
    return ((config->flags_74 & CORE_ENGINE_FLAG_ACTIVE_TARGET) != 0U) ? 1 : 0;
}

void *CoreCmd_Get_0030(void) {
    void *raw = gEngineConfig;
    CoreEngineConfigState *config = raw;

    if (config->active_mode != 0U) {
        return config->music_cue_override;
    }
    return NULL;
}

void *CoreCmd_Get_0031(void) {
    void *raw = gEngineConfig;
    CoreEngineConfigState *config = raw;

    if (config->active_mode != 0U) {
        return config->ambient_track_override;
    }
    return NULL;
}
