/*
 * Cutscene/cinema directory lookup, timed FX event dispatch, camera spline
 * queries, bitset helpers, and temporary cinema buffer allocation.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/cinema_directory_fx_events.h"

static SwarmCinemaFxEntry *SwarmCinema_ResolveEventFxEntry(const SwarmCinemaEventEntry *event) {
    void *registry_raw = gSceneRegistry;
    SwarmCinemaSceneRegistry *registry = registry_raw;

    if (event->bank_select == 0) {
        return &registry->primary_fx_entries[event->fx_index];
    }
    return &registry->secondary_fx_entries[event->fx_index];
}

static s32 SwarmCinema_IsChainedEvent(const SwarmCinemaFxEntry *fx_entry) {
    switch (fx_entry->event_type_15) {
    case SWARM_CINEMA_FX_TYPE_01:
        return fx_entry->event_subtype_16 == SWARM_CINEMA_FX_SUBTYPE_01_CHAIN;
    case SWARM_CINEMA_FX_TYPE_09:
        return fx_entry->event_subtype_16 == SWARM_CINEMA_FX_SUBTYPE_09_CHAIN;
    case SWARM_CINEMA_FX_TYPE_0A:
        return fx_entry->event_subtype_16 == SWARM_CINEMA_FX_SUBTYPE_0A_CHAIN;
    default:
        return FALSE;
    }
}

void SwarmAi_Update_0081(s32 cinema_name_addr) {
    void *table_raw = kCoreTable_0030;
    const SwarmCinemaFlagSlot *cinema_flag = table_raw;
    const SwarmOffsetTable *dir_table;
    SwarmCinemaOpaqueHandle *base_data;
    void *entry_rom_ptr;
    u32 entry_size;
    SwarmCinemaDirHandle *alloc_handle;
    s32 entry_count;

    if (cinema_flag->enabled == 0) {
        return;
    }

    dir_table = (const SwarmOffsetTable *)(uintptr_t)(u32)gAiState_0044;
    base_data = (SwarmCinemaOpaqueHandle *)(uintptr_t)(u32)gAiState_0043;
    entry_rom_ptr = SwarmOffsetTable_GetEntryWithSize(dir_table, base_data, 0, &entry_size);
    if (entry_rom_ptr == NULL) {
        alloc_handle = NULL;
    } else {
        s32 handle_addr = Boot_Update_0003(
            0,
            (s32)(uintptr_t)entry_rom_ptr,
            (s32)entry_size,
            SWARM_CINEMA_ALLOC_FLAGS,
            0,
            0,
            "Cinema",
            1
        );
        alloc_handle = (SwarmCinemaDirHandle *)(uintptr_t)(u32)handle_addr;
    }

    dir_table = (const SwarmOffsetTable *)(uintptr_t)(u32)gAiState_0044;
    entry_count = (s32)dir_table->count - 1;
    if ((alloc_handle != NULL) && (entry_count > 0)) {
        SwarmCinemaDirectory *directory = alloc_handle->directory;
        SwarmCinemaOpaqueHandle *target_name = (SwarmCinemaOpaqueHandle *)(uintptr_t)(u32)cinema_name_addr;
        s32 entry_idx;

        for (entry_idx = 0; entry_idx < entry_count; entry_idx++) {
            SwarmCinemaDirEntry *entry = &directory->entries[entry_idx];

            if (AnimPose_Get_0115(target_name, entry->name) == 0) {
                void *config_raw = gEngineConfig;
                SwarmCinemaConfig *config = config_raw;

                config->pending_cinema_id = entry->cinema_id;
                config->pending_cinema_index = entry_idx;
                config->cinema_pending = 1;
                config->pending_level = entry->level_id;
                break;
            }
        }
    }

    Boot_Update_0015(0, alloc_handle);
}

s32 SwarmAi_Update_0082(void) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    const SwarmCinemaEventTable *event_table = SwarmOffsetTable_GetEntry(
        config->track_table,
        SWARM_CINEMA_TABLE_EVENTS
    );
    s32 has_chained_event = 0;
    s32 event_idx;

    for (event_idx = 0; event_idx < event_table->count; event_idx++) {
        const SwarmCinemaFxEntry *fx_entry = SwarmCinema_ResolveEventFxEntry(&event_table->entries[event_idx]);

        if (SwarmCinema_IsChainedEvent(fx_entry)) {
            has_chained_event = 1;
        }
    }

    return has_chained_event ^ 1;
}

void SwarmAi_Update_0083(void) {
    void *config_raw = gEngineConfig;
    SwarmCinemaConfig *config = config_raw;
    f32 current_time = config->current_time;
    s32 force_flush = 0;
    SwarmCinemaEventTable *event_table;
    s32 event_idx;

    if ((SwarmContext_GetActiveMode() == 0U) || (config->events_enabled == 0)) {
        return;
    }

    event_table = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_EVENTS);
    if (event_table->count <= 0) {
        return;
    }

    if (config->range_max <= current_time) {
        force_flush = 1;
    }

    for (event_idx = 0; event_idx < event_table->count; event_idx++) {
        SwarmCinemaEventEntry *event = &event_table->entries[event_idx];
        f32 trigger_time = event->trigger_time;

        if ((trigger_time > SWARM_CINEMA_FIRED_THRESHOLD_F) &&
            ((current_time >= trigger_time) || (force_flush != 0))) {
            SwarmCinemaFxEntry *fx_entry = SwarmCinema_ResolveEventFxEntry(event);

            if (SwarmCinema_IsChainedEvent(fx_entry)) {
                SwarmAi_Update_0079(0, fx_entry);
                config_raw = gEngineConfig;
                config = config_raw;
                config->cinema_pending = 0;
            } else {
                ActorFx_Update_0079(fx_entry);
            }

            event->trigger_time = SWARM_CINEMA_FIRED_SENTINEL_F;
            fx_entry->flags_0e = (u16)((fx_entry->flags_0e | SWARM_CINEMA_FX_FLAG_TRIGGERED) &
                                       SWARM_CINEMA_FX_FLAG_CLEAR_MASK);
            RenderSet_Update_0025(gSceneRegistry, fx_entry, 0);
        }
    }
}

s32 SwarmAi_Update_0084(s32 out_angles_addr) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    Vec3f *out_angles = (Vec3f *)(uintptr_t)(u32)out_angles_addr;
    Vec3f angles;

    if (config->active_mode == 0U) {
        angles.x = 0.0f;
        angles.y = 0.0f;
    } else {
        SwarmOffsetTable *shot_list = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_SHOTS);
        SwarmOffsetTable *shot_table = SwarmOffsetTable_GetEntry(shot_list, 0);
        SwarmCinemaTrack *eye_track = SwarmOffsetTable_GetEntry(shot_table, SWARM_CINEMA_CHANNEL_EYE);
        Vec3f eye_pos;
        Vec3f target_pos;
        Vec3f look_dir;

        SwarmAi_Calc_0069(&eye_pos, (s32)(uintptr_t)eye_track->keyframes, eye_track->keyframe_count, 0);

        config_raw = gEngineConfig;
        config = config_raw;
        if (config->active_mode == 0U) {
            target_pos.x = SWARM_CINEMA_DEFAULT_TARGET_X_F;
            target_pos.y = 0.0f;
            target_pos.z = 0.0f;
        } else {
            SwarmCinemaTrack *target_track;

            shot_list = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_SHOTS);
            shot_table = SwarmOffsetTable_GetEntry(shot_list, 0);
            target_track = SwarmOffsetTable_GetEntry(shot_table, SWARM_CINEMA_CHANNEL_TARGET);
            SwarmAi_Calc_0069(&target_pos, (s32)(uintptr_t)target_track->keyframes, target_track->keyframe_count, 0);
        }

        Math_Calc_0007(&look_dir, &target_pos, &eye_pos);
        angles.x = -Math_Update_0017(&look_dir);
        angles.y = Math_Update_0005(&look_dir);
    }

    angles.z = 0.0f;
    *out_angles = angles;
    return out_angles_addr;
}

void SwarmAi_Get_0085(void) {
    void *config_raw = gEngineConfig;
    SwarmCinemaConfig *config = config_raw;

    config->end_trigger_armed = 1;
}

void SwarmAi_Update_0086(s32 cinema_id) {
    void *table_raw = kCoreTable_0030;
    const SwarmCinemaFlagSlot *cinema_flag = table_raw;

    if (cinema_flag->enabled != 0) {
        SwarmAi_Update_0080(cinema_id);
    }
}

s32 SwarmAi_Update_0087(s32 out_pos_addr) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    Vec3f *out_pos = (Vec3f *)(uintptr_t)(u32)out_pos_addr;
    SwarmOffsetTable *shot_list;
    SwarmOffsetTable *shot_table;
    SwarmCinemaTrack *eye_track;
    Vec3f sample_pos;

    if (config->active_mode == 0U) {
        out_pos->x = 0.0f;
        out_pos->y = 0.0f;
        out_pos->z = 0.0f;
        return out_pos_addr;
    }

    shot_list = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_SHOTS);
    shot_table = SwarmOffsetTable_GetEntry(shot_list, 0);
    eye_track = SwarmOffsetTable_GetEntry(shot_table, SWARM_CINEMA_CHANNEL_EYE);
    SwarmAi_Calc_0069(&sample_pos, (s32)(uintptr_t)eye_track->keyframes, eye_track->keyframe_count, 0);
    *out_pos = sample_pos;
    return out_pos_addr;
}

s32 SwarmAi_Update_0088(s32 out_pos_addr) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    Vec3f *out_pos = (Vec3f *)(uintptr_t)(u32)out_pos_addr;
    SwarmOffsetTable *shot_list;
    SwarmOffsetTable *shot_table;
    SwarmCinemaTrack *target_track;
    Vec3f sample_pos;

    if (config->active_mode == 0U) {
        out_pos->x = SWARM_CINEMA_DEFAULT_TARGET_X_F;
        out_pos->y = 0.0f;
        out_pos->z = 0.0f;
        return out_pos_addr;
    }

    shot_list = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_SHOTS);
    shot_table = SwarmOffsetTable_GetEntry(shot_list, 0);
    target_track = SwarmOffsetTable_GetEntry(shot_table, SWARM_CINEMA_CHANNEL_TARGET);
    SwarmAi_Calc_0069(&sample_pos, (s32)(uintptr_t)target_track->keyframes, target_track->keyframe_count, 0);
    *out_pos = sample_pos;
    return out_pos_addr;
}

f32 SwarmAi_Update_0089(void) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    SwarmOffsetTable *shot_list = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_SHOTS);
    f32 total_duration = 0.0f;
    s32 shot_idx;

    for (shot_idx = 0; shot_idx < (s32)shot_list->count; shot_idx++) {
        SwarmOffsetTable *shot_table = SwarmOffsetTable_GetEntry(shot_list, shot_idx);
        const SwarmCinemaTrack *eye_track = SwarmOffsetTable_GetEntry(shot_table, SWARM_CINEMA_CHANNEL_EYE);

        total_duration += eye_track->keyframes[eye_track->keyframe_count - 1].time;
    }

    return total_duration;
}

void *SwarmAi_Update_0090(void) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    SwarmOffsetTable *shot_list = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_SHOTS);
    /*
     * In MIPS asm this returns shot_list->count as an integer in $v0;
     * game_api.h declares void *(void), so we return the count via an opaque handle.
     */
    SwarmCinemaOpaqueHandle *count_handle = (SwarmCinemaOpaqueHandle *)(uintptr_t)shot_list->count;

    return count_handle;
}

void *SwarmAi_Update_0091(s32 shot_index) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    SwarmOffsetTable *shot_list = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_SHOTS);
    SwarmOffsetTable *shot_table = SwarmOffsetTable_GetEntry(shot_list, shot_index);

    return SwarmOffsetTable_GetEntry(shot_table, SWARM_CINEMA_CHANNEL_EYE);
}

s32 SwarmAi_Update_0092(void) {
    void *config_raw = gEngineConfig;
    const SwarmCinemaConfig *config = config_raw;
    void *timeline_table = SwarmOffsetTable_GetEntry(config->track_table, SWARM_CINEMA_TABLE_TIMELINE);

    return (s32)(uintptr_t)timeline_table;
}

s32 SwarmAi_Stub_0093(s32 chunk_addr) {
    return chunk_addr + SWARM_CINEMA_CHUNK_HEADER_SIZE;
}

s32 SwarmAi_Get_0094(s32 bitset_addr, s32 bit_index) {
    const SwarmCinemaBitset *bitset = (const SwarmCinemaBitset *)(uintptr_t)(u32)bitset_addr;
    s32 byte_index = bit_index >> 3;
    u32 bit_mask = 1U << (u32)(bit_index & 7);

    return (s32)((u32)bitset->bytes[byte_index] & bit_mask);
}

void SwarmAi_Get_0095(s32 bitset_addr, s32 bit_index, s32 enabled) {
    SwarmCinemaBitset *bitset = (SwarmCinemaBitset *)(uintptr_t)(u32)bitset_addr;
    s32 byte_index = bit_index >> 3;
    u8 bit_mask = (u8)(1U << (u32)(bit_index & 7));

    if (enabled != 0) {
        bitset->bytes[byte_index] |= bit_mask;
    } else {
        bitset->bytes[byte_index] &= (u8)(~bit_mask);
    }
}

s32 SwarmAi_Update_0096(s32 payload_size) {
    s32 handle_addr;
    SwarmCinemaTempHandle *handle;

    /*
     * NOTE: In MIPS asm, Boot_Update_0012 receives (0, payload_size + 0x10, 0x13, "Cinema temp alloc").
     * game_api.h declares a 3-arg signature omitting the unused leading zero argument.
     */
    handle_addr = Boot_Update_0012(
        payload_size + SWARM_CINEMA_TEMP_HEADER_SIZE,
        SWARM_CINEMA_ALLOC_FLAGS,
        (s32)(uintptr_t)"Cinema temp alloc"
    );
    handle = (SwarmCinemaTempHandle *)(uintptr_t)(u32)handle_addr;
    if (handle == NULL) {
        return 0;
    }

    handle->block->alloc_handle = handle;
    return (s32)(uintptr_t)handle->block->payload;
}
