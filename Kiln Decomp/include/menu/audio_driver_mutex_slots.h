#ifndef MENU_AUDIO_DRIVER_MUTEX_SLOTS_H
#define MENU_AUDIO_DRIVER_MUTEX_SLOTS_H

#include "common.h"

#define HUD_AUDIO_OS_MESG_BLOCK      1
#define HUD_AUDIO_CHANNEL_SLOT_COUNT 17

typedef struct HudAudioOpaqueTag HudAudioOpaqueTag;

typedef struct HudAudioParamEntry {
    u32 words[3]; /* 0x00: 12-byte audio parameter table entry */
} HudAudioParamEntry;

STATIC_ASSERT(sizeof(HudAudioParamEntry) == 0x0C, "HudAudioParamEntry size mismatch");

typedef struct HudAudioMutex {
    u32 mesg_queue[7]; /* 0x00: N64 OSMesgQueue and inline message storage */
    s32 lock_count;    /* 0x1C: active contention counter */
} HudAudioMutex;

STATIC_ASSERT(sizeof(HudAudioMutex) == 0x20, "HudAudioMutex size mismatch");
STATIC_ASSERT(offsetof(HudAudioMutex, lock_count) == 0x1C, "HudAudioMutex lock_count mismatch");

typedef struct HudAudioChannelSlot {
    s32 channel_index;    /* 0x00: hardware channel slot index */
    s32 category_id;      /* 0x04: sound category identifier */
    u8 pad_08[0xCC]; /* 0x08: unreferenced padding */
} HudAudioChannelSlot;

STATIC_ASSERT(sizeof(HudAudioChannelSlot) == 0xD4, "HudAudioChannelSlot size mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, category_id) == 0x04, "HudAudioChannelSlot category_id mismatch");

typedef struct HudAudioChannelPool {
    u32 driver_ref_word; /* 0x00: back-reference word to owning driver */
    HudAudioChannelSlot slots[HUD_AUDIO_CHANNEL_SLOT_COUNT]; /* 0x04: active channel slots */
} HudAudioChannelPool;

STATIC_ASSERT(offsetof(HudAudioChannelPool, slots) == 0x04, "HudAudioChannelPool slots mismatch");

typedef struct HudAudioDriver {
    u8 pad_0000[0x84];    /* 0x0000: unreferenced padding */
    u8 voice_pool[0x8C];       /* 0x0084: synthesizer voice pool region */
    HudAudioMutex mutex;       /* 0x0110: interrupt-guarded driver mutex */
    u32 pad_0130[2];      /* 0x0130: unreferenced padding */
    u8 mix_pool[0x1D3C];       /* 0x0138: audio mixer request pool */
    u8 fade_controller[0x54];  /* 0x1E74: fade / envelope controller state */
    HudAudioChannelPool channel_pool; /* 0x1EC8: 17 active audio channel slots */
    u8 pad_2ce0[0x28];    /* 0x2CE0: unreferenced padding */
    HudAudioParamEntry *param_table_2d08; /* 0x2D08: 12-byte parameter table A */
    HudAudioParamEntry *param_table_2d0c; /* 0x2D0C: 12-byte parameter table B */
    HudAudioParamEntry *param_table_2d10; /* 0x2D10: 12-byte parameter table C */
    u8 pad_2d14[0x1C];    /* 0x2D14: unreferenced padding */
    s32 listener;              /* 0x2D30: active 3D listener address */
    s32 reverb_offset;         /* 0x2D34: global reverb/mix additive offset (cleared on channel stop) */
    u32 pad_2d38;         /* 0x2D38: unreferenced padding */
    f32 music_vol;             /* 0x2D3C: master music volume multiplier */
    s32 default_user_tag;      /* 0x2D40: default tag copied to queued sound requests */
    s32 sound_mode;            /* 0x2D44: stereo/mono output mode flag */
    s32 ambient_enabled;       /* 0x2D48: nonzero enables periodic ambient trigger */
    s32 attenuate_flag;        /* 0x2D4C: nonzero ducks active SFX and attenuates music */
} HudAudioDriver;

STATIC_ASSERT(offsetof(HudAudioDriver, voice_pool) == 0x0084, "HudAudioDriver voice_pool mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, mutex) == 0x0110, "HudAudioDriver mutex mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, mix_pool) == 0x0138, "HudAudioDriver mix_pool mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, fade_controller) == 0x1E74, "HudAudioDriver fade_controller mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, channel_pool) == 0x1EC8, "HudAudioDriver channel_pool mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, param_table_2d08) == 0x2D08, "HudAudioDriver param_table_2d08 mismatch");

#endif /* MENU_AUDIO_DRIVER_MUTEX_SLOTS_H */
