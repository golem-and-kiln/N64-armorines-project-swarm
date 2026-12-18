#ifndef AUDIO_MIXER_REQUEST_QUEUE_H
#define AUDIO_MIXER_REQUEST_QUEUE_H

#include "common.h"
#include "types/swarm_structs.h"
#include "audio/midi_marker_voice_alloc.h"

#define AUDIO_MIX_POOL_SIZE       32
#define AUDIO_MIX_MAX_CHANNELS    16
#define AUDIO_MIX_DEFAULT_RATE    0x7D00
#define AUDIO_MIX_EXPIRE_FRAMES   16
#define AUDIO_MIX_INVALID_CHANNEL 16
#define AUDIO_MIX_INVALID_ID      (-1)

typedef enum AudioMixFilterKind {
    AUDIO_MIX_FILTER_CATEGORY = 0,
    AUDIO_MIX_FILTER_NOT_GROUP,
    AUDIO_MIX_FILTER_GROUP,
    AUDIO_MIX_FILTER_TAG,
    AUDIO_MIX_FILTER_FLAG_MASK
} AudioMixFilterKind;

typedef struct AudioSoundDefHeader {
    s16 sound_id;               /* 0x00: primary sound identifier */
} AudioSoundDefHeader;

typedef struct AudioStateChannel {
    struct AudioStateChannel *prev; /* 0x00: previous channel node */
    struct AudioStateChannel *next; /* 0x04: next channel node */
    s32 voice_id;               /* 0x08: active voice handle */
    s32 handle_id;              /* 0x0C: playback instance handle */
} AudioStateChannel;

typedef struct AudioStateBuffer {
    u32 pad_00[5];         /* 0x00: unreferenced padding */
    SwarmListHeader channel_list; /* 0x14: active channel list header */
} AudioStateBuffer;

STATIC_ASSERT(offsetof(AudioStateBuffer, channel_list) == 0x14, "AudioStateBuffer channel_list mismatch");

typedef struct AudioMixSlot {
    s32 channel_index;          /* 0x00: active hardware channel slot index */
    s32 category_id;            /* 0x04: sound category / request identifier */
    s32 voice_index;            /* 0x08: allocated synthesizer voice index (-1 if none) */
    s32 handle_id;              /* 0x0C: unique playback instance handle */
    s32 start_frame;            /* 0x10: driver frame counter when queued/started */
    s32 delay_frames;           /* 0x14: remaining pre-start delay frames */
    s32 sample_rate_a;          /* 0x18: primary sample rate (default 0x7D00) */
    s32 sample_rate_b;          /* 0x1C: secondary sample rate (default 0x7D00) */
    s16 pan;                    /* 0x20: stereo pan */
    u16 pad_22;            /* 0x22: unreferenced padding */
    f32 pitch_ratio;            /* 0x24: evaluated pitch ratio */
    s16 volume;                 /* 0x28: playback volume */
    u16 pad_2a;            /* 0x2A: unreferenced padding */
    f32 distance_atten_curr;    /* 0x2C: current distance attenuation factor */
    u32 pad_30;            /* 0x30: unreferenced padding */
    f32 doppler_pitch_scale;    /* 0x34: Doppler pitch multiplier */
    s16 priority;               /* 0x38: priority for queue ordering */
    s16 sound_id;               /* 0x3A: sound definition index */
    s16 category_short;         /* 0x3C: 16-bit category identifier copy */
    u16 pad_3e;            /* 0x3E: unreferenced padding */
    s32 instance_id;            /* 0x40: active playback instance identifier */
    Vec3f position;             /* 0x44: 3D emitter position */
    s32 follow_pos_guest_ptr;   /* 0x50: 32-bit guest pointer to optional tracked emitter position */
    u8 channel_mode;            /* 0x54: channel mode bits from descriptor */
    u8 pad_55[3];          /* 0x55: unreferenced padding */
    u32 pad_58[18];        /* 0x58: unreferenced padding */
    s32 start_delay;            /* 0xA0: remaining pre-start ticks before voice launch */
    u32 sound_flags;            /* 0xA4: descriptor sound flags bitmask */
    s32 group_id;               /* 0xA8: mixer group / owner identifier */
    s32 active_state;           /* 0xAC: active channel state (0 = ready/inactive) */
    u32 driver_guest_ptr;       /* 0xB0: 32-bit guest AudioDriver pointer on target */
    s32 tag_id;                 /* 0xB4: filter tag identifier matched by AudioMix_MatchesFilter */
    f32 pitch_multiplier;       /* 0xB8: secondary pitch multiplier */
    s32 pad_bc;                /* 0xBC: unreferenced padding */
    s32 user_tag;               /* 0xC0: driver default tag copied on queue */
    s32 pad_c4;                /* 0xC4: unreferenced padding */
    u32 pad_c8[3];         /* 0xC8: unreferenced padding */
} AudioMixSlot;

STATIC_ASSERT(sizeof(AudioMixSlot) == 0xD4, "AudioMixSlot size mismatch");
STATIC_ASSERT(offsetof(AudioMixSlot, priority) == 0x38, "AudioMixSlot priority mismatch");
STATIC_ASSERT(offsetof(AudioMixSlot, instance_id) == 0x40, "AudioMixSlot instance_id mismatch");
STATIC_ASSERT(offsetof(AudioMixSlot, position) == 0x44, "AudioMixSlot position mismatch");
STATIC_ASSERT(offsetof(AudioMixSlot, sound_flags) == 0xA4, "AudioMixSlot sound_flags mismatch");
STATIC_ASSERT(offsetof(AudioMixSlot, group_id) == 0xA8, "AudioMixSlot group_id mismatch");
STATIC_ASSERT(offsetof(AudioMixSlot, active_state) == 0xAC, "AudioMixSlot active_state mismatch");
STATIC_ASSERT(offsetof(AudioMixSlot, tag_id) == 0xB4, "AudioMixSlot tag_id mismatch");
STATIC_ASSERT(offsetof(AudioMixSlot, user_tag) == 0xC0, "AudioMixSlot user_tag mismatch");

typedef struct AudioMixEntry {
    SwarmListNode node;         /* 0x00: intrusive doubly-linked list node */
    AudioMixSlot slot;          /* 0x08: channel request payload */
} AudioMixEntry;

typedef struct AudioSoundTable {
    u8 pad_00[0x0E];       /* 0x00: unreferenced padding */
    s16 sound_count;            /* 0x0E: number of sound entries */
    SwarmSoundDef *sounds[1];   /* 0x10: array of sound definition pointers */
} AudioSoundTable;

typedef struct AudioSoundBank {
    u32 pad_00[3];         /* 0x00: unreferenced padding */
    AudioSoundTable *sound_table; /* 0x0C: pointer to sound definition table */
} AudioSoundBank;

typedef struct AudioChannelPool {
    void *driver;               /* 0x00: back-pointer to AudioDriver */
    AudioMixSlot slots[AUDIO_MIX_MAX_CHANNELS]; /* 0x04: active channel slots */
} AudioChannelPool;

typedef struct AudioDriver {
    u32 pad_00[31];        /* 0x00: unreferenced padding */
    AudioSoundBank *sound_bank; /* 0x7C: active sound bank info */
    u32 pad_80;            /* 0x80: unreferenced padding */
    SwarmVoicePool voice_pool;  /* 0x84: synthesizer voice pool */
    u32 pad_cc[4];         /* 0xCC: unreferenced padding */
    s16 voice_slots[AUDIO_MIX_MAX_CHANNELS]; /* 0xDC: mapped synthesizer voice indices */
    u32 pad_fc[2];         /* 0xFC: unreferenced padding */
    s32 frame_counter;          /* 0x104: audio mixer frame counter */
    s32 next_handle_id;         /* 0x108: monotonically incrementing handle counter */
    u32 pad_10c[1903];     /* 0x10C: unreferenced padding */
    AudioChannelPool channel_pool; /* 0x1EC8: 16 active mixer channel slots */
    u32 pad_2c0c[2];       /* 0x2C0C: unreferenced padding */
    s32 active_handle_a;        /* 0x2C14: active handle slot A */
    s32 active_handle_b;        /* 0x2C18: active handle slot B */
    u32 pad_2c1c[10];      /* 0x2C1C: unreferenced padding */
    s16 active_flag_2c44;       /* 0x2C44: active flag */
    s16 active_slot_2c46;       /* 0x2C46: active slot index */
    u32 pad_2c48[55];      /* 0x2C48: unreferenced padding */
    s16 current_group_id;       /* 0x2D24: default group identifier */
    u16 pad_2d26;          /* 0x2D26: unreferenced padding */
    u32 pad_2d28[6];       /* 0x2D28: unreferenced padding */
    s32 default_user_tag;       /* 0x2D40: default tag copied to new requests */
} AudioDriver;

typedef struct AudioMixPool {
    AudioDriver *driver;        /* 0x00: owning audio driver */
    AudioMixEntry active_head;  /* 0x04: priority-sorted active entries sentinel */
    AudioMixEntry free_head;    /* 0xE0: free entries sentinel */
    AudioMixEntry entries[AUDIO_MIX_POOL_SIZE]; /* 0x1BC: pooled request entries */
} AudioMixPool;

#endif /* AUDIO_MIXER_REQUEST_QUEUE_H */
