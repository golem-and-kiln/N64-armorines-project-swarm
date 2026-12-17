/* Audio driver initialization, voice dispatch, mutex locking, and per-frame update routines. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/audio_driver_voice_init.h"

/* Acquire the audio driver's interrupt-guarded counting mutex. */
static void Hud_AcquireAudioMutex(HudAudioMutex *mutex) {
    u32 saved_int = __osDisableInt();
    s32 lock_count = mutex->lock_count + 1;

    mutex->lock_count = lock_count;
    __osRestoreInt(saved_int);
    if (lock_count != 1) {
        osRecvMesg(mutex, NULL, HUD_AUDIO_OS_MESG_BLOCK);
    }
}

/* Release the audio driver's interrupt-guarded counting mutex. */
static void Hud_ReleaseAudioMutex(HudAudioMutex *mutex) {
    u32 saved_int = __osDisableInt();
    s32 lock_count = mutex->lock_count - 1;

    mutex->lock_count = lock_count;
    __osRestoreInt(saved_int);
    if (lock_count != 0) {
        osSendMesg(mutex, NULL, HUD_AUDIO_OS_MESG_BLOCK);
    }
}

/* Reconstruct a Vec3f from three ABI-passed 32-bit float bit-patterns. */
static Vec3f Hud_UnpackVec3Bits(s32 pos_x_bits, s32 pos_y_bits, s32 pos_z_bits) {
    HudAudioFloatBits x_bits;
    HudAudioFloatBits y_bits;
    HudAudioFloatBits z_bits;
    Vec3f result;

    x_bits.bits = pos_x_bits;
    y_bits.bits = pos_y_bits;
    z_bits.bits = pos_z_bits;
    result.x = x_bits.value;
    result.y = y_bits.value;
    result.z = z_bits.value;
    return result;
}

void Hud_Update_0014(void *driver_raw) {
    HudAudioDriver *driver = driver_raw;
    SwarmOffsetTable *bank_root;
    SwarmOffsetTable *sfx_group_table;
    SwarmOffsetTable *music_group_table;
    SwarmOffsetTable *sound_table;
    HudAudioArrayHeader *id_chunk;
    HudAudioArrayHeader *weight_chunk;
    HudAudioArrayHeader *param_a_chunk;
    HudAudioArrayHeader *param_b_chunk;
    HudAudioArrayHeader *param_c_chunk;
    HudAudioArrayHeader *track_chunk;

    bank_root = (SwarmOffsetTable *)(uintptr_t)SysInit_Update_0030(
        HUD_AUDIO_BANK_ROM_SIZE, HUD_AUDIO_BANK_ROM_OFFSET);
    driver->sfx_bank_root_2ce0 = bank_root;

    sfx_group_table = SwarmOffsetTable_GetEntry(bank_root, 0);
    SwarmOffsetTable_GetEntry(driver->sfx_bank_root_2ce0, 1);

    id_chunk = SwarmOffsetTable_GetEntry(sfx_group_table, 0);
    weight_chunk = SwarmOffsetTable_GetEntry(sfx_group_table, 1);
    sound_table = SwarmOffsetTable_GetEntry(sfx_group_table, 2);

    driver->sound_table_2ce4 = sound_table;
    driver->sound_id_table_2cf0 = id_chunk->data;
    {
        void *weight_data_raw = weight_chunk->data;
        driver->sound_weight_table_2cf4 = weight_data_raw;
    }
    driver->sound_entry_count_2cec = (s32)sound_table->count;

    param_a_chunk = SwarmOffsetTable_GetEntry(sfx_group_table, 3);
    param_b_chunk = SwarmOffsetTable_GetEntry(sfx_group_table, 4);
    param_c_chunk = SwarmOffsetTable_GetEntry(sfx_group_table, 5);

    driver->param_table_2d08 = param_a_chunk->data;
    driver->param_count_2d14 = param_a_chunk->count;
    driver->param_table_2d0c = param_b_chunk->data;
    driver->param_count_2d18 = param_b_chunk->count;
    driver->param_table_2d10 = param_c_chunk->data;
    driver->param_count_2d1c = param_c_chunk->count;

    music_group_table = SwarmOffsetTable_GetEntry(driver->sfx_bank_root_2ce0, 1);
    track_chunk = SwarmOffsetTable_GetEntry(music_group_table, 0);
    driver->track_lookup_2cf8 = track_chunk->data;
    driver->track_count_2cfc = track_chunk->count;
    driver->seq_table_2ce8 = SwarmOffsetTable_GetEntry(music_group_table, 1);
}

s32 Hud_Update_0015(void *driver_raw, s32 handle_id) {
    HudAudioDriver *driver = driver_raw;
    HudAudioChannelSlot *slot;
    s16 slot_idx;
    s16 matched_idx;

    if (handle_id == HUD_AUDIO_INVALID_ID) {
        return HUD_AUDIO_INVALID_ID;
    }

    matched_idx = HUD_AUDIO_INVALID_ID;
    for (slot_idx = 0; slot_idx < HUD_AUDIO_TOTAL_CHANNEL_COUNT; slot_idx++) {
        if (driver->channel_pool.slots[slot_idx].handle_id == handle_id) {
            matched_idx = slot_idx;
            break;
        }
    }

    if (matched_idx == HUD_AUDIO_INVALID_ID) {
        return HUD_AUDIO_INVALID_ID;
    }

    slot = &driver->channel_pool.slots[matched_idx];
    if (matched_idx == HUD_AUDIO_OVERFLOW_SLOT_INDEX) {
        AudioMix_Update_0008(
            driver->mix_pool, HUD_AUDIO_OVERFLOW_SLOT_INDEX, handle_id, &slot->position);
        return HUD_AUDIO_INVALID_ID;
    }

    if ((slot->base_volume_18 == 0) && ((slot->channel_flags & HUD_AUDIO_FLAG_KEEP_SILENT) == 0)) {
        slot->channel_flags |= HUD_AUDIO_FLAG_PLAY_STARTED;
        driver->skipped_channel_index = HUD_AUDIO_INVALID_ID;
        return 0;
    }

    if (Hud_Update_0070((s32)(uintptr_t)&driver->channel_pool, matched_idx) == 0) {
        s32 mix_sum;
        s32 mix_clamped;
        f32 master_vol;
        s16 final_vol;

        AudioSynth_Update_0069(driver->synth_player, slot->pitch_bits_24);

        mix_sum = (s32)slot->reverb_mix_20 + driver->reverb_offset_2d34;
        if (mix_sum < HUD_AUDIO_REVERB_MAX_BOUND) {
            mix_clamped = mix_sum & 0xFF;
        } else {
            mix_clamped = HUD_AUDIO_REVERB_MAX_VALUE;
        }
        AudioSynth_Update_0067(driver->synth_player, (s8)mix_clamped);
        AudioSynth_Update_0068(driver->synth_player, (s8)(slot->pan & 0xFF));

        master_vol = driver->sfx_volume_2d38;
        if ((slot->active_flag_c4 != 0) && (driver->attenuate_flag_2d4c != 0)) {
            master_vol = (f32)((f64)master_vol * HUD_AUDIO_SFX_DUCK_FACTOR);
        }

        final_vol = (s16)(s32)((f32)slot->base_volume_18 * master_vol * slot->volume_env_scale_2c);
        AudioSynth_Update_0071(driver->synth_player, final_vol);

        if (slot->start_delay_a0 == 0) {
            Hud_Update_0071((s32)(uintptr_t)&driver->channel_pool, matched_idx);
        }
    }

    driver->skipped_channel_index = HUD_AUDIO_INVALID_ID;
    return 0;
}

s32 Hud_Update_0016(void *driver_raw, s32 group_handle) {
    HudAudioDriver *driver = driver_raw;
    s32 stopped_count = 0;
    s16 slot_idx;

    if (group_handle == HUD_AUDIO_INVALID_ID) {
        return 0;
    }

    Hud_AcquireAudioMutex(&driver->mutex);
    AudioMix_Get_0009(driver->mix_pool, group_handle);

    for (slot_idx = 0; slot_idx < HUD_AUDIO_TOTAL_CHANNEL_COUNT; slot_idx++) {
        HudAudioChannelSlot *slot = &driver->channel_pool.slots[slot_idx];

        if (slot->category_id == group_handle) {
            stopped_count++;
            if (slot_idx == HUD_AUDIO_OVERFLOW_SLOT_INDEX) {
                slot->category_id = HUD_AUDIO_INVALID_ID;
                slot->priority = 0;
                slot->sound_id = HUD_AUDIO_INVALID_ID;
                slot->handle_id = HUD_AUDIO_INVALID_ID;
                slot->active_id = HUD_AUDIO_INVALID_ID;
            } else {
                if (slot->start_delay_a0 > 0) {
                    slot->start_delay_a0 = 0;
                    slot->channel_flags &= ~HUD_AUDIO_FLAG_DELAY_PENDING;
                }
                if (driver->voice_ids[slot_idx] != HUD_AUDIO_INVALID_ID) {
                    Hud_Update_0074((s32)(uintptr_t)&driver->channel_pool, slot_idx);
                }
            }
        }
    }

    Hud_ReleaseAudioMutex(&driver->mutex);
    return stopped_count;
}

s32 Hud_Update_0017(
    void *driver_raw,
    void *sound_desc_raw,
    void *pos_raw,
    s16 category_id,
    s32 handle_arg,
    s32 flag_arg,
    s32 follow_pos,
    s32 callback_arg
) {
    HudAudioDriver *driver = driver_raw;
    HudAudioSoundDesc *sound_desc = sound_desc_raw;
    HudAudioChannelSlot *slot;

    driver->listener_2d30 = (HudAudioListener *)(uintptr_t)Camera_Update_0034(
        gWorldState_0088, (s32)(uintptr_t)pos_raw);

    if ((sound_desc->flags & HUD_AUDIO_DESC_FLAG_SINGLE_OWNER) != 0U) {
        if (Hud_Get_0073(&driver->channel_pool, (s32)driver->current_group_id) != 0) {
            return HUD_AUDIO_INVALID_ID;
        }
        if (Hud_Calc_0085(pos_raw, &driver->listener_2d30->position) == 0.0f) {
            return HUD_AUDIO_INVALID_ID;
        }
    }

    if ((sound_desc->flags & HUD_AUDIO_DESC_FLAG_UNIQUE_TAG) != 0U) {
        s32 tag_id = driver->default_tag_2d28;

        if ((tag_id != HUD_AUDIO_INVALID_ID) &&
            (Hud_Get_0081(&driver->channel_pool, (s32)driver->current_group_id, tag_id) !=
             HUD_AUDIO_INVALID_ID)) {
            return HUD_AUDIO_INVALID_ID;
        }
    }

    if (sound_desc->delay_frames != 0) {
        return AudioMix_Update_0003(
            driver->mix_pool, sound_desc_raw, pos_raw, (s32)category_id, flag_arg);
    }

    if ((sound_desc->flags & HUD_AUDIO_DESC_FLAG_EXCLUSIVE) != 0U) {
        Hud_Update_0072(&driver->channel_pool, driver->current_group_id, sound_desc->sound_id);
    }

    slot = Hud_Update_0066(&driver->channel_pool, sound_desc_raw, (s32)category_id, handle_arg);
    if (slot == NULL) {
        return HUD_AUDIO_INVALID_ID;
    }

    Hud_Get_0076(slot, pos_raw, follow_pos);
    Hud_Stub_0077(slot, (s32)driver->current_group_id);
    Hud_Update_0078(slot, sound_desc_raw, flag_arg);

    if (callback_arg != 0) {
        slot->callback_enabled_c8 = 1;
        slot->callback_arg_cc = callback_arg;
        AnimPose_Calc_0072(callback_arg, slot);
    } else {
        slot->callback_enabled_c8 = 0;
    }

    Hud_AcquireAudioMutex(&driver->mutex);
    Hud_Update_0015(driver_raw, slot->handle_id);
    Hud_ReleaseAudioMutex(&driver->mutex);
    return 0;
}

s32 Hud_Update_0018(
    void *driver_raw,
    s16 sound_id,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 follow_pos,
    s32 tag_id,
    s32 callback_arg
) {
    HudAudioDriver *driver = driver_raw;
    Vec3f emitter_pos;
    s32 selected_entry;
    s32 first_idx;
    s32 last_idx;
    SwarmOffsetTable *entry_table;
    HudAudioArrayHeader *desc_array;
    u32 desc_count;
    u32 desc_idx;
    s32 group_handle;

    if ((sound_id == 1) || (driver->skipped_channel_index != HUD_AUDIO_INVALID_ID)) {
        return HUD_AUDIO_INVALID_ID;
    }

    selected_entry = HUD_AUDIO_INVALID_ID;
    if ((driver->sound_entry_count_2cec != 0) &&
        (AnimPose_Get_0099(
             (s32)(uintptr_t)driver->sound_id_table_2cf0,
             driver->sound_entry_count_2cec,
             (u32)(s32)sound_id,
             &first_idx,
             &last_idx) != 0)) {
        if (first_idx == last_idx) {
            selected_entry = first_idx;
        } else {
            s32 total_weight = 0;
            s32 accum_weight = 0;
            s32 roll;
            s32 idx;

            for (idx = first_idx; idx <= last_idx; idx++) {
                total_weight += driver->sound_weight_table_2cf4[idx] * HUD_AUDIO_WEIGHT_SCALE;
            }

            roll = Math_Update_0056() % total_weight;
            idx = first_idx;
            while (idx < last_idx) {
                accum_weight += driver->sound_weight_table_2cf4[idx] * HUD_AUDIO_WEIGHT_SCALE;
                if (accum_weight >= roll) {
                    break;
                }
                idx++;
            }
            selected_entry = idx;
        }
    }

    if (selected_entry == HUD_AUDIO_INVALID_ID) {
        return HUD_AUDIO_INVALID_ID;
    }

    emitter_pos = Hud_UnpackVec3Bits(pos_x_bits, pos_y_bits, pos_z_bits);

    entry_table = SwarmOffsetTable_GetEntry(driver->sound_table_2ce4, (s32)(s16)selected_entry);
    driver->active_entry_meta_2d20 = SwarmOffsetTable_GetEntry(entry_table, 0);
    driver->current_group_id = sound_id;
    driver->default_tag_2d28 = tag_id;

    entry_table = SwarmOffsetTable_GetEntry(driver->sound_table_2ce4, (s32)(s16)selected_entry);
    desc_array = SwarmOffsetTable_GetEntry(entry_table, 1);
    desc_count = desc_array->count;
    group_handle = HUD_AUDIO_INVALID_ID;

    if (desc_count != 0U) {
        Hud_AcquireAudioMutex(&driver->mutex);
        group_handle = driver->next_group_handle_10c + 1;
        driver->next_group_handle_10c = group_handle;
        Hud_ReleaseAudioMutex(&driver->mutex);

        for (desc_idx = 0U; desc_idx < desc_count; desc_idx++) {
            Hud_Update_0017(
                driver_raw,
                &desc_array->data[desc_idx * desc_array->elem_size],
                &emitter_pos,
                (s16)selected_entry,
                group_handle,
                0,
                follow_pos,
                callback_arg);
        }
    }

    driver->default_tag_2d28 = HUD_AUDIO_INVALID_ID;
    return group_handle;
}

s32 Hud_Update_0019(
    void *driver_raw,
    s16 entry_index,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 follow_pos
) {
    HudAudioDriver *driver = driver_raw;
    Vec3f emitter_pos;
    SwarmOffsetTable *entry_table;
    HudAudioArrayHeader *desc_array;
    u32 desc_count;
    u32 desc_idx;
    s32 group_handle;

    if ((s32)entry_index >= driver->sound_entry_count_2cec) {
        return HUD_AUDIO_INVALID_ID;
    }

    emitter_pos = Hud_UnpackVec3Bits(pos_x_bits, pos_y_bits, pos_z_bits);

    entry_table = SwarmOffsetTable_GetEntry(driver->sound_table_2ce4, (s32)entry_index);
    driver->active_entry_meta_2d20 = SwarmOffsetTable_GetEntry(entry_table, 0);
    driver->current_group_id = HUD_AUDIO_SPATIAL_OWNER_THRESHOLD;
    driver->default_tag_2d28 = HUD_AUDIO_INVALID_ID;

    entry_table = SwarmOffsetTable_GetEntry(driver->sound_table_2ce4, (s32)entry_index);
    desc_array = SwarmOffsetTable_GetEntry(entry_table, 1);
    desc_count = desc_array->count;
    group_handle = HUD_AUDIO_INVALID_ID;

    if (desc_count != 0U) {
        Hud_AcquireAudioMutex(&driver->mutex);
        group_handle = driver->next_group_handle_10c + 1;
        driver->next_group_handle_10c = group_handle;
        Hud_ReleaseAudioMutex(&driver->mutex);

        for (desc_idx = 0U; desc_idx < desc_count; desc_idx++) {
            Hud_Update_0017(
                driver_raw,
                &desc_array->data[desc_idx * desc_array->elem_size],
                &emitter_pos,
                entry_index,
                group_handle,
                0,
                follow_pos,
                0);
        }
    }

    return group_handle;
}

void Hud_Update_0020(void *driver_raw) {
    HudAudioDriver *driver = driver_raw;
    void *ambient_enable_raw = kMenuTable_0009;
    const HudAudioGlobalWord *ambient_enable = ambient_enable_raw;
    void *world_state_raw = gWorldState_0097;
    const HudAudioGlobalWord *world_state = world_state_raw;

    driver->sfx_volume_2d38 = (f32)gMenuState_0075[0] * HUD_AUDIO_BYTE_TO_NORM;
    driver->music_vol_2d3c = (f32)gMissionState_0698 * HUD_AUDIO_BYTE_TO_NORM;
    driver->sound_mode_2d44 = (s32)gMissionState_0697;

    Hud_AcquireAudioMutex(&driver->mutex);
    Hud_Update_0079(&driver->channel_pool);
    Hud_ReleaseAudioMutex(&driver->mutex);

    AudioMix_Update_0004(driver->mix_pool);
    Hud_Update_0100(driver->music_player);
    Hud_Update_0098(driver->music_player);

    if ((ambient_enable->value != 0) &&
        (driver->ambient_enabled_2d48 != 0) &&
        (world_state->value == HUD_AUDIO_AMBIENT_WORLD_STATE) &&
        (driver->active_group_134 > 0)) {
        Vec3f zero_pos = { 0.0f, 0.0f, 0.0f };
        HudAudioListener *listener = (HudAudioListener *)(uintptr_t)Camera_Update_0034(
            gWorldState_0088, (s32)(uintptr_t)&zero_pos);

        if ((driver->frame_counter & 3) == 0) {
            HudAudioFloatBits pos_x;
            HudAudioFloatBits pos_y;
            HudAudioFloatBits pos_z;

            pos_x.value = listener->position.x;
            pos_y.value = listener->position.y;
            pos_z.value = listener->position.z;
            Hud_Update_0018(
                driver_raw,
                (s16)driver->active_group_134,
                pos_x.bits,
                pos_y.bits,
                pos_z.bits,
                0,
                HUD_AUDIO_INVALID_ID,
                0);
        }
    }

    driver->frame_counter++;
}

void Hud_Update_0021(s32 driver_addr) {
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;

    Hud_AcquireAudioMutex(&driver->mutex);
}

void Hud_Update_0022(s32 driver_addr) {
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;

    Hud_ReleaseAudioMutex(&driver->mutex);
}

void Hud_Update_0023(s32 driver_addr, s32 owner_id) {
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;

    Hud_AcquireAudioMutex(&driver->mutex);
    Hud_Update_0082(&driver->channel_pool, owner_id);
    AudioMix_Get_0011(driver->mix_pool, owner_id);
    Hud_ReleaseAudioMutex(&driver->mutex);
}

void Hud_Update_0024(s32 driver_addr, s32 tag_id) {
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;

    Hud_AcquireAudioMutex(&driver->mutex);
    Hud_Update_0083(&driver->channel_pool, tag_id);
    AudioMix_Get_0012(driver->mix_pool, tag_id);
    Hud_ReleaseAudioMutex(&driver->mutex);
}

void Hud_Update_0025(s32 driver_addr, s32 flag_mask) {
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;

    Hud_AcquireAudioMutex(&driver->mutex);
    Hud_Update_0084(&driver->channel_pool, flag_mask);
    AudioMix_Get_0013(driver->mix_pool, flag_mask);
    Hud_ReleaseAudioMutex(&driver->mutex);
}

s32 Hud_Update_0026(
    void *driver_raw,
    s16 sound_id,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 follow_pos,
    s32 tag_id
) {
    return Hud_Update_0018(
        driver_raw, sound_id, pos_x_bits, pos_y_bits, pos_z_bits, follow_pos, tag_id, 0);
}

s32 Hud_Update_0027(
    void *driver_raw,
    s16 sound_id,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 follow_pos,
    s32 tag_id,
    f32 pitch_scale
) {
    HudAudioDriver *driver = driver_raw;
    s32 voice_handle;

    driver->default_pitch_2d50 = pitch_scale;
    voice_handle = Hud_Update_0018(
        driver_raw, sound_id, pos_x_bits, pos_y_bits, pos_z_bits, follow_pos, tag_id, 0);
    driver->default_pitch_2d50 = HUD_AUDIO_DEFAULT_PITCH;
    return voice_handle;
}

void Hud_Update_0028(void *driver_raw) {
    HudAudioDriver *driver = driver_raw;
    void *ambient_enable_raw = kMenuTable_0009;
    const HudAudioGlobalWord *ambient_enable = ambient_enable_raw;
    void *world_state_raw = gWorldState_0097;
    const HudAudioGlobalWord *world_state = world_state_raw;

    if ((ambient_enable->value != 0) &&
        (driver->ambient_enabled_2d48 != 0) &&
        (world_state->value == HUD_AUDIO_AMBIENT_WORLD_STATE) &&
        (driver->active_group_134 > 0)) {
        Vec3f zero_pos = { 0.0f, 0.0f, 0.0f };
        HudAudioListener *listener = (HudAudioListener *)(uintptr_t)Camera_Update_0034(
            gWorldState_0088, (s32)(uintptr_t)&zero_pos);

        if ((driver->frame_counter & 3) == 0) {
            HudAudioFloatBits pos_x;
            HudAudioFloatBits pos_y;
            HudAudioFloatBits pos_z;

            pos_x.value = listener->position.x;
            pos_y.value = listener->position.y;
            pos_z.value = listener->position.z;
            Hud_Update_0018(
                driver_raw,
                (s16)driver->active_group_134,
                pos_x.bits,
                pos_y.bits,
                pos_z.bits,
                0,
                HUD_AUDIO_INVALID_ID,
                0);
        }
    }
}

void Hud_Stub_0029(void *driver_raw, s32 volume_bits) {
    HudAudioDriver *driver = driver_raw;
    HudAudioFloatBits volume;

    volume.bits = volume_bits;
    driver->sfx_volume_2d38 = volume.value;
}
