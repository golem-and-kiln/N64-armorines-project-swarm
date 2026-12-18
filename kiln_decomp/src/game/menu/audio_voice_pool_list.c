/* Intrusive-list pool manager for active 3D audio voices: init, start, stop, pause, resume, and poll. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/audio_voice_pool_list.h"

static void AudioVoiceLog_Store(void *slot_raw, s32 voice_handle) {
    AudioVoiceLogSlot *slot = slot_raw;

    slot->last_voice_handle = voice_handle;
}

void Hud_Update_0142(void *pool_raw, void *nodes_raw, s32 count) {
    AudioVoicePool *pool = pool_raw;
    AudioVoiceNode *nodes = nodes_raw;
    s32 i;

    ListHead_Init(&pool->free_list, 0U, 4U);
    ListHead_Init(&pool->active_list, 0U, 4U);

    for (i = 0; i < count; i++) {
        CoreList_Get_0002(&pool->free_list, (s32)(uintptr_t)&nodes[i]);
    }

    pool->paused = 0;
}

void *Hud_Update_0143(void *pool_raw, s32 sound_id, void *pos_raw, void *owner_raw, s32 flags) {
    s32 node_addr = Hud_Update_0144(
        (s32)(uintptr_t)pool_raw,
        sound_id,
        pos_raw,
        (s32)(uintptr_t)owner_raw,
        flags,
        NULL
    );

    return (AudioVoiceNode *)(uintptr_t)(u32)node_addr;
}

s32 Hud_Update_0144(
    s32 pool_addr,
    s32 sound_id,
    void *pos_raw,
    s32 owner_param,
    s32 flags,
    void *extra_raw
) {
    AudioVoicePool *pool = (AudioVoicePool *)(uintptr_t)(u32)pool_addr;
    AudioVoiceNode *node = (AudioVoiceNode *)(uintptr_t)pool->free_list.head;

    if (node != NULL) {
        AudioVec3Words *pos = pos_raw;
        s32 voice_handle;

        ListHead_Remove(&pool->free_list, node);
        CoreList_Get_0002(&pool->active_list, (s32)(uintptr_t)node);
        node->sound_id = AUDIO_VOICE_INVALID;
        node->voice_handle = AUDIO_VOICE_INVALID;

        voice_handle = Hud_Update_0111(
            (s16)sound_id,
            pos->x_bits,
            pos->y_bits,
            pos->z_bits,
            owner_param,
            flags,
            (s32)(uintptr_t)extra_raw
        );
        node->voice_handle = voice_handle;
        AudioVoiceLog_Store(kMenuTable_0015, voice_handle);

        node->sound_id = sound_id;
        node->pos_x_bits = pos->x_bits;
        node->pos_y_bits = pos->y_bits;
        node->pos_z_bits = pos->z_bits;
        node->owner_param = owner_param;
    }

    return (s32)(uintptr_t)node;
}

s32 Hud_Update_0145(void *pool_raw, s32 node_addr) {
    AudioVoicePool *pool = pool_raw;
    AudioVoiceNode *target = (AudioVoiceNode *)(uintptr_t)(u32)node_addr;
    AudioVoiceNode *node;

    if (target == NULL) {
        return 0;
    }

    for (node = (AudioVoiceNode *)(uintptr_t)pool->active_list.head; node != NULL; node = node->prev) {
        if (node == target) {
            Hud_Update_0118(node->voice_handle);
            AudioVoiceLog_Store(kMenuTable_0016, node->voice_handle);
            ListHead_Remove(&pool->active_list, node);
            CoreList_Get_0002(&pool->free_list, (s32)(uintptr_t)node);
            return 1;
        }
    }

    return 0;
}

void Hud_Update_0146(void *pool_raw) {
    AudioVoicePool *pool = pool_raw;
    AudioVoiceNode *node;

    for (node = (AudioVoiceNode *)(uintptr_t)pool->active_list.head; node != NULL; node = node->prev) {
        Hud_Update_0118(node->voice_handle);
        AudioVoiceLog_Store(kMenuTable_0017, node->voice_handle);
    }

    pool->paused = 1;
}

void Hud_Update_0147(void *pool_raw) {
    AudioVoicePool *pool = pool_raw;
    AudioVoiceNode *node;

    for (node = (AudioVoiceNode *)(uintptr_t)pool->active_list.head; node != NULL; node = node->prev) {
        s32 voice_handle = Hud_Update_0112(
            (s16)node->sound_id,
            node->pos_x_bits,
            node->pos_y_bits,
            node->pos_z_bits,
            node->owner_param,
            AUDIO_VOICE_INVALID
        );

        node->voice_handle = voice_handle;
        AudioVoiceLog_Store(kMenuTable_0018, voice_handle);
    }

    pool->paused = 0;
}

void Hud_Update_0148(void *pool_raw) {
    AudioVoicePool *pool = pool_raw;
    AudioVoiceNode *node;

    if (pool->paused != 0) {
        return;
    }

    for (node = (AudioVoiceNode *)(uintptr_t)pool->active_list.head; node != NULL; node = node->prev) {
        if (Hud_Update_0117(node->voice_handle) == 0) {
            node->sound_id = AUDIO_VOICE_INVALID;
            node->voice_handle = AUDIO_VOICE_INVALID;
        }
    }
}
