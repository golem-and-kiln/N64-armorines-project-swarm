/* Audio driver mutex helpers, channel slot queries, parameter table lookups, and driver state accessors. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/audio_driver_mutex_slots.h"

/**
 * Acquires the audio driver's interrupt-guarded mutex, blocking on its message queue if contended.
 */
static void HudAudio_AcquireMutex(HudAudioMutex *mutex) {
    u32 saved_mask = __osDisableInt();
    s32 lock_count = mutex->lock_count + 1;

    mutex->lock_count = lock_count;
    __osRestoreInt(saved_mask);

    if (lock_count != 1) {
        osRecvMesg(&mutex->mesg_queue, NULL, HUD_AUDIO_OS_MESG_BLOCK);
    }
}

/**
 * Releases the audio driver's interrupt-guarded mutex, waking a waiting thread if contended.
 */
static void HudAudio_ReleaseMutex(HudAudioMutex *mutex) {
    u32 saved_mask = __osDisableInt();
    s32 lock_count = mutex->lock_count - 1;

    mutex->lock_count = lock_count;
    __osRestoreInt(saved_mask);

    if (lock_count != 0) {
        osSendMesg(&mutex->mesg_queue, NULL, HUD_AUDIO_OS_MESG_BLOCK);
    }
}

void Hud_Step_0030(void *driver_ptr, s32 raw_value) {
    HudAudioDriver *driver = driver_ptr;
    f64 wide_value = (f64)(u32)raw_value;

    driver->music_vol = (f32)wide_value;
}

void *Hud_Get_0031(void *driver_ptr, s32 entry_index) {
    HudAudioDriver *driver = driver_ptr;

    return &driver->param_table_2d08[entry_index];
}

void *Hud_Get_0032(void *driver_ptr, s32 entry_index) {
    HudAudioDriver *driver = driver_ptr;

    return &driver->param_table_2d0c[entry_index];
}

void *Hud_Get_0033(void *driver_ptr, s32 entry_index) {
    HudAudioDriver *driver = driver_ptr;

    return &driver->param_table_2d10[entry_index];
}

void Hud_Update_0034(void *driver_ptr, s32 filter_arg) {
    HudAudioDriver *driver = driver_ptr;

    HudAudio_AcquireMutex(&driver->mutex);
    Hud_Update_0067(&driver->channel_pool, filter_arg);
    AudioMix_Get_0010(&driver->mix_pool, filter_arg);
    driver->reverb_offset = 0;
    HudAudio_ReleaseMutex(&driver->mutex);
}

void Hud_Update_0035(s32 driver_addr) {
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;

    Hud_Calc_0102(&driver->fade_controller);
}

void Hud_Stub_0036(void *driver_ptr, s32 user_tag) {
    HudAudioDriver *driver = driver_ptr;

    driver->default_user_tag = user_tag;
}

void *Hud_Stub_0037(void *driver_ptr) {
    HudAudioDriver *driver = driver_ptr;

    return (HudAudioOpaqueTag *)(uintptr_t)(u32)driver->default_user_tag;
}

void Hud_Stub_0038(void *driver_ptr, s32 value) {
    HudAudioDriver *driver = driver_ptr;

    driver->ambient_enabled = value;
}

void Hud_Stub_0039(void *driver_ptr, s32 value) {
    HudAudioDriver *driver = driver_ptr;

    driver->listener = value;
}

void *Hud_Stub_0040(void *driver_ptr) {
    HudAudioDriver *driver = driver_ptr;

    return (HudAudioOpaqueTag *)(uintptr_t)(u32)driver->sound_mode;
}

void Hud_Stub_0041(void *driver_ptr, s32 value) {
    HudAudioDriver *driver = driver_ptr;

    driver->sound_mode = value;
}

s32 Hud_Stub_0042(s32 driver_addr) {
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;

    return (s32)(uintptr_t)&driver->voice_pool;
}

void Hud_Stub_0043(void *driver_ptr, s32 value) {
    HudAudioDriver *driver = driver_ptr;

    driver->attenuate_flag = value;
}

s32 Hud_Update_0044(void *driver_ptr, s32 category_id) {
    HudAudioDriver *driver = driver_ptr;
    s32 match_count = 0;
    s32 slot_index;

    HudAudio_AcquireMutex(&driver->mutex);

    for (slot_index = 0; slot_index < HUD_AUDIO_CHANNEL_SLOT_COUNT; slot_index++) {
        if (driver->channel_pool.slots[slot_index].category_id == category_id) {
            match_count++;
        }
    }

    HudAudio_ReleaseMutex(&driver->mutex);
    return match_count;
}

void Hud_Update_0045(s32 driver_addr) {
    HudAudioDriver *driver = (HudAudioDriver *)(uintptr_t)driver_addr;

    Hud_Update_0105(&driver->fade_controller);
}
