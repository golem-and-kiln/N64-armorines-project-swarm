#ifndef MENU_AUDIO_VOICE_POOL_LIST_H
#define MENU_AUDIO_VOICE_POOL_LIST_H

#include "common.h"
#include "types/swarm_structs.h"

#define AUDIO_VOICE_INVALID (-1)

/* Three-word position block copied directly as raw 32-bit values into the audio voice engine. */
typedef struct AudioVec3Words {
    s32 x_bits; /* 0x00 */
    s32 y_bits; /* 0x04 */
    s32 z_bits; /* 0x08 */
} AudioVec3Words;

STATIC_ASSERT(sizeof(AudioVec3Words) == 0x0CU, "AudioVec3Words size mismatch");

/* Single-word debug/tracking slot backed by menu table globals. */
typedef struct AudioVoiceLogSlot {
    s32 last_voice_handle; /* 0x00 */
} AudioVoiceLogSlot;

/* Active or free 3D audio voice node tracked by the voice pool intrusive lists. */
typedef struct AudioVoiceNode {
    struct AudioVoiceNode *next; /* 0x00: intrusive list link (offset 0) */
    struct AudioVoiceNode *prev; /* 0x04: intrusive list walk link (offset 4) */
    s32 voice_handle;            /* 0x08: engine voice handle (-1 when inactive) */
    s32 sound_id;                /* 0x0C: sound effect identifier (-1 when inactive) */
    s32 pos_x_bits;              /* 0x10: emitter X coordinate word */
    s32 pos_y_bits;              /* 0x14: emitter Y coordinate word */
    s32 pos_z_bits;              /* 0x18: emitter Z coordinate word */
    s32 owner_param;             /* 0x1C: emitter/owner parameter */
} AudioVoiceNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(AudioVoiceNode) == 0x20U, "AudioVoiceNode size mismatch");
STATIC_ASSERT(offsetof(AudioVoiceNode, voice_handle) == 0x08U, "AudioVoiceNode voice_handle mismatch");
STATIC_ASSERT(offsetof(AudioVoiceNode, sound_id) == 0x0CU, "AudioVoiceNode sound_id mismatch");
STATIC_ASSERT(offsetof(AudioVoiceNode, pos_x_bits) == 0x10U, "AudioVoiceNode pos_x_bits mismatch");
STATIC_ASSERT(offsetof(AudioVoiceNode, owner_param) == 0x1CU, "AudioVoiceNode owner_param mismatch");
#endif

/* Audio voice pool holding free/active intrusive lists and pause state. */
typedef struct AudioVoicePool {
    SwarmListHeader free_list;   /* 0x00 */
    SwarmListHeader active_list; /* 0x14 */
    s32 paused;                  /* 0x28: nonzero while active voices are suspended */
} AudioVoicePool;

STATIC_ASSERT(offsetof(AudioVoicePool, active_list) == 0x14U, "AudioVoicePool active_list mismatch");
STATIC_ASSERT(offsetof(AudioVoicePool, paused) == 0x28U, "AudioVoicePool paused mismatch");

#endif /* MENU_AUDIO_VOICE_POOL_LIST_H */
