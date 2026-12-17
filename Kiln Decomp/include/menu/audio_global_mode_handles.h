#ifndef MENU_AUDIO_GLOBAL_MODE_HANDLES_H
#define MENU_AUDIO_GLOBAL_MODE_HANDLES_H

#include "common.h"

#define HUD_AUDIO_HANDLE_NONE (-1)

typedef struct HudAudioChannelEntry {
    u32 list_links[2]; /* 0x00: intrusive doubly-linked list links */
    s32 voice_handle;  /* 0x08: active voice handle (-1 when unassigned) */
    s32 sound_id;      /* 0x0C: associated sound identifier (-1 when unassigned) */
} HudAudioChannelEntry;

STATIC_ASSERT(offsetof(HudAudioChannelEntry, voice_handle) == 0x08, "HudAudioChannelEntry voice_handle mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelEntry, sound_id) == 0x0C, "HudAudioChannelEntry sound_id mismatch");

#endif /* MENU_AUDIO_GLOBAL_MODE_HANDLES_H */
