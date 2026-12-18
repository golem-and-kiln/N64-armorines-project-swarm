/* Audio mixer channel request queue management, priority scheduling, and state buffer helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "audio/mixer_request_queue.h"

/**
 * Unlinks and returns the oldest entry from the mixer's free list, or NULL when empty.
 */
static AudioMixEntry *AudioMix_PopFreeEntry(AudioMixPool *mixer) {
    void *entry_raw = mixer->free_head.node.prev;
    AudioMixEntry *entry = entry_raw;

    if (entry == &mixer->free_head) {
        return NULL;
    }

    AudioMix_Get_0006(&entry->node);
    return entry;
}

/**
 * Unlinks an active entry and pushes it to the head of the mixer's free list.
 */
static void AudioMix_ReleaseEntry(AudioMixPool *mixer, AudioMixEntry *entry) {
    AudioMix_Get_0006(&entry->node);
    AudioMix_Get_0014(&mixer->free_head.node, &entry->node);
}

/**
 * Inserts an entry into the mixer's active list in priority order.
 */
static void AudioMix_InsertByPriority(AudioMixPool *mixer, AudioMixEntry *entry) {
    void *cursor_raw = mixer->active_head.node.prev;
    AudioMixEntry *cursor = cursor_raw;
    s16 priority = entry->slot.priority;

    while (cursor != &mixer->active_head) {
        if (cursor->slot.priority < priority) {
            break;
        }
        cursor_raw = cursor->node.prev;
        cursor = cursor_raw;
    }

    AudioMix_Get_0014(&cursor->node, &entry->node);
}

/**
 * Resets a mixer entry's list links and initializes its channel slot payload.
 */
static void AudioMix_InitEntry(AudioMixEntry *entry, s32 driver_addr) {
    entry->node.prev = &entry->node;
    entry->node.next = &entry->node;
    Hud_Calc_0068(&entry->slot, driver_addr, AUDIO_MIX_INVALID_ID);
}

void AudioMix_Update_0001(void *state_ptr) {
    AudioStateBuffer *state = state_ptr;
    AudioStateChannel *cur = (AudioStateChannel *)(uintptr_t)state->channel_list.head;

    while (cur != NULL) {
        Hud_Update_0118(cur->voice_id);
        cur->handle_id = AUDIO_MIX_INVALID_ID;
        cur->voice_id = AUDIO_MIX_INVALID_ID;
        cur = cur->next;
    }
}

void *SwarmAudio_GetStateBuffer(void) {
    return gAudioStateBuffer;
}

void AudioMix_Stub_0002(void) {
}

s32 AudioMix_Update_0003(void *mixer_ptr, void *sound_def_ptr, void *pos_ptr, s32 category_id, s32 sound_arg) {
    AudioMixPool *mixer = mixer_ptr;
    const Vec3f *pos = pos_ptr;
    AudioDriver *driver;
    AudioMixEntry *entry;
    s32 handle_id;

    if (mixer->free_head.node.prev == &mixer->free_head.node) {
        return AUDIO_MIX_INVALID_ID;
    }

    Hud_Update_0021((s32)(uintptr_t)mixer->driver);
    entry = AudioMix_PopFreeEntry(mixer);
    driver = mixer->driver;

    handle_id = driver->next_handle_id;
    entry->slot.handle_id = handle_id;
    driver->next_handle_id = handle_id + 1;

    entry->slot.category_id = category_id;
    entry->slot.instance_id = AUDIO_MIX_INVALID_ID;
    entry->slot.category_short = (s16)category_id;
    entry->slot.sound_id = AudioMix_Stub_0015(sound_def_ptr);
    entry->slot.priority = (s16)(s8)(uintptr_t)AudioMix_Stub_0017(sound_def_ptr);
    entry->slot.delay_frames = (s32)(s16)(uintptr_t)AudioMix_Stub_0016(sound_def_ptr);
    entry->slot.channel_mode = (u8)(uintptr_t)AudioMix_Stub_0021(sound_def_ptr);
    entry->slot.sound_flags = (u32)(s16)(uintptr_t)AudioMix_Stub_0025(sound_def_ptr);
    entry->slot.pan = (s16)(s8)(uintptr_t)AudioMix_Stub_0022(sound_def_ptr);
    entry->slot.sample_rate_b = AUDIO_MIX_DEFAULT_RATE;
    entry->slot.sample_rate_a = AUDIO_MIX_DEFAULT_RATE;
    entry->slot.pitch_ratio = 0.0f;
    entry->slot.start_frame = driver->frame_counter;
    entry->slot.position = *pos;
    entry->slot.follow_pos_guest_ptr = 0;
    entry->slot.active_state = 0;

    Hud_Stub_0077(&entry->slot, driver->current_group_id);
    entry->slot.user_tag = driver->default_user_tag;
    Hud_Update_0078(&entry->slot, sound_def_ptr, sound_arg);

    AudioMix_InsertByPriority(mixer, entry);
    Hud_Update_0022((s32)(uintptr_t)mixer->driver);
    return entry->slot.handle_id;
}

void AudioMix_Update_0004(void *mixer_ptr) {
    AudioMixPool *mixer = mixer_ptr;
    AudioDriver *driver;
    AudioSoundTable *sound_table;
    void *entry_raw;

    Hud_Update_0021((s32)(uintptr_t)mixer->driver);
    driver = mixer->driver;
    sound_table = driver->sound_bank->sound_table;
    entry_raw = mixer->active_head.node.prev;

    while (entry_raw != &mixer->active_head.node) {
        AudioMixEntry *entry = entry_raw;
        void *prev_raw = entry->node.prev;
        s16 slot_idx;
        s16 *voice_slot_ptr;
        s16 prev_voice;
        s16 new_voice;
        AudioMixSlot *chan;

        if (entry->slot.delay_frames != 0) {
            entry->slot.delay_frames--;
            if (entry->slot.delay_frames == 0) {
                entry->slot.start_frame = driver->frame_counter;
                entry->slot.instance_id = driver->next_handle_id;
                driver->next_handle_id++;
                entry->slot.start_delay = 0;
            }
            entry_raw = prev_raw;
            continue;
        }

        if ((driver->frame_counter - entry->slot.start_frame) >= AUDIO_MIX_EXPIRE_FRAMES) {
            AudioMix_ReleaseEntry(mixer, entry);
            entry_raw = prev_raw;
            continue;
        }

        slot_idx = (s16)Hud_Update_0065(&driver->channel_pool, entry->slot.category_short,
                                        entry->slot.sound_id, entry->slot.priority, 0);
        if ((slot_idx == AUDIO_MIX_INVALID_ID) || (slot_idx == AUDIO_MIX_INVALID_CHANNEL)) {
            break;
        }

        voice_slot_ptr = &driver->voice_slots[slot_idx];
        prev_voice = *voice_slot_ptr;
        if (prev_voice != AUDIO_MIX_INVALID_ID) {
            break;
        }

        new_voice = (s16)AudioSynth_Calc_0057(&driver->voice_pool,
                                              sound_table->sounds[entry->slot.sound_id]);
        *voice_slot_ptr = new_voice;
        if (new_voice == prev_voice) {
            break;
        }

        chan = &driver->channel_pool.slots[slot_idx];
        memcpy(chan, &entry->slot, sizeof(AudioMixSlot));
        chan->handle_id = entry->slot.instance_id;
        chan->voice_index = *voice_slot_ptr;
        chan->channel_index = slot_idx;
        chan->start_frame = driver->frame_counter;
        Hud_Update_0015(driver, chan->handle_id);

        entry->slot.instance_id = prev_voice;
        entry->slot.priority = prev_voice;
        AudioMix_ReleaseEntry(mixer, entry);
        entry_raw = prev_raw;
    }

    Hud_Update_0022((s32)(uintptr_t)mixer->driver);
}

void AudioMix_Update_0005(void *entry_ptr, s32 driver_addr) {
    AudioMixEntry *entry = entry_ptr;

    AudioMix_InitEntry(entry, driver_addr);
}

void AudioMix_Get_0006(void *node_ptr) {
    SwarmListNode *node = node_ptr;

    node->next->prev = node->prev;
    node->prev->next = node->next;
}

void AudioMix_Update_0007(void *mixer_ptr, s32 driver_addr) {
    AudioMixPool *mixer = mixer_ptr;
    s32 i;

    mixer->driver = (AudioDriver *)(uintptr_t)driver_addr;
    AudioMix_InitEntry(&mixer->active_head, driver_addr);
    AudioMix_InitEntry(&mixer->free_head, driver_addr);

    for (i = 0; i < AUDIO_MIX_POOL_SIZE; i++) {
        AudioMixEntry *entry = &mixer->entries[i];

        AudioMix_InitEntry(entry, driver_addr);
        AudioMix_Get_0014(mixer->free_head.node.prev, &entry->node);
    }
}

void AudioMix_Update_0008(void *mixer_ptr, s32 channel_idx, s32 instance_id, void *pos_ptr) {
    AudioMixPool *mixer = mixer_ptr;
    const Vec3f *pos = pos_ptr;
    AudioDriver *driver = mixer->driver;
    AudioMixSlot *chan = &driver->channel_pool.slots[channel_idx];
    AudioMixEntry *entry;

    if (chan->active_state != 0) {
        return;
    }

    entry = AudioMix_PopFreeEntry(mixer);
    if (entry != NULL) {
        memcpy(&entry->slot, chan, sizeof(AudioMixSlot));
        entry->slot.instance_id = instance_id;
        entry->slot.position = *pos;
        entry->slot.delay_frames = 0;
        AudioMix_InsertByPriority(mixer, entry);
    }

    driver->active_flag_2c44 = 0;
    driver->active_slot_2c46 = AUDIO_MIX_INVALID_ID;
    driver->active_handle_b = AUDIO_MIX_INVALID_ID;
    driver->active_handle_a = AUDIO_MIX_INVALID_ID;
}

/**
 * Returns non-zero when an active mixer entry matches the requested release filter.
 */
static s32 AudioMix_MatchesFilter(const AudioMixEntry *entry, AudioMixFilterKind filter, s32 value) {
    switch (filter) {
        case AUDIO_MIX_FILTER_CATEGORY:
            return entry->slot.category_id == value;
        case AUDIO_MIX_FILTER_NOT_GROUP:
            return (value == AUDIO_MIX_INVALID_ID) || (entry->slot.group_id != value);
        case AUDIO_MIX_FILTER_GROUP:
            return entry->slot.group_id == value;
        case AUDIO_MIX_FILTER_TAG:
            return entry->slot.tag_id == value;
        case AUDIO_MIX_FILTER_FLAG_MASK:
            return (entry->slot.sound_flags & (u32)value) != 0U;
    }
    return FALSE;
}

/**
 * Releases all active mixer entries matching a filter predicate back to the free list.
 */
static void AudioMix_ReleaseMatching(AudioMixPool *mixer, AudioMixFilterKind filter, s32 value) {
    void *entry_raw = mixer->active_head.node.prev;

    while (entry_raw != &mixer->active_head.node) {
        AudioMixEntry *entry = entry_raw;
        void *prev_raw = entry->node.prev;

        if (AudioMix_MatchesFilter(entry, filter, value)) {
            AudioMix_ReleaseEntry(mixer, entry);
        }
        entry_raw = prev_raw;
    }
}

void AudioMix_Get_0009(void *mixer_ptr, s32 category_id) {
    AudioMix_ReleaseMatching(mixer_ptr, AUDIO_MIX_FILTER_CATEGORY, category_id);
}

void AudioMix_Get_0010(void *mixer_ptr, s32 group_id) {
    AudioMix_ReleaseMatching(mixer_ptr, AUDIO_MIX_FILTER_NOT_GROUP, group_id);
}

void AudioMix_Get_0011(void *mixer_ptr, s32 group_id) {
    AudioMix_ReleaseMatching(mixer_ptr, AUDIO_MIX_FILTER_GROUP, group_id);
}

void AudioMix_Get_0012(void *mixer_ptr, s32 tag_id) {
    AudioMix_ReleaseMatching(mixer_ptr, AUDIO_MIX_FILTER_TAG, tag_id);
}

void AudioMix_Get_0013(void *mixer_ptr, s32 flag_mask) {
    AudioMix_ReleaseMatching(mixer_ptr, AUDIO_MIX_FILTER_FLAG_MASK, flag_mask);
}

void AudioMix_Get_0014(void *head_ptr, void *node_ptr) {
    SwarmListNode *head = head_ptr;
    SwarmListNode *node = node_ptr;

    node->prev = head;
    node->next = head->next;
    head->next->prev = node;
    head->next = node;
}

s16 AudioMix_Stub_0015(void *sound_def_ptr) {
    const AudioSoundDefHeader *def = sound_def_ptr;

    return def->sound_id;
}
