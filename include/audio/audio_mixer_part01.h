#ifndef AUDIO_AUDIO_MIXER_PART01_H
#define AUDIO_AUDIO_MIXER_PART01_H

#include "common.h"
#include "types/swarm_structs.h"
#include "audio/synth_driver_part04.h"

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
    u32 reserved_00[5];         /* TODO: verify AudioStateBuffer header fields 0x00..0x13 */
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
    u16 reserved_22;            /* TODO: verify field at 0x22 */
    s32 flags_24;               /* TODO: verify runtime flags at 0x24 */
    s16 volume;                 /* 0x28: playback volume */
    u16 reserved_2a;            /* TODO: verify field at 0x2A */
    f32 envelope_a;             /* TODO: verify float parameter initialized to -1.0f */
    u32 reserved_30;            /* TODO: verify field at 0x30 */
    f32 envelope_b;             /* TODO: verify float parameter initialized to -1.0f */
    s16 priority;               /* 0x38: priority for queue ordering */
    s16 sound_id;               /* 0x3A: sound definition index */
    s16 category_short;         /* 0x3C: 16-bit category identifier copy */
    u16 reserved_3e;            /* TODO: verify field at 0x3E */
    s32 instance_id;            /* 0x40: active playback instance identifier */
    Vec3f position;             /* 0x44: 3D emitter position */
    s32 state_50;               /* TODO: verify state word at 0x50 */
    u8 channel_mode;            /* 0x54: channel mode bits from descriptor */
    u8 reserved_55[3];          /* TODO: verify byte fields 0x55..0x57 */
    u32 reserved_58[18];        /* TODO: verify spatial/pitch fields 0x58..0x9F */
    s32 pending_flag;           /* TODO: verify pending/active flag at 0xA0 */
    u32 sound_flags;            /* 0xA4: descriptor sound flags bitmask */
    s32 group_id;               /* 0xA8: mixer group / owner identifier */
    s32 active_state;           /* 0xAC: active channel state (0 = ready/inactive) */
    u32 driver_ptr_word;        /* TODO: 32-bit AudioDriver pointer on target */
    s32 tag_id;                 /* TODO: verify filter tag identifier at 0xB4 */
    f32 envelope_c;             /* TODO: verify float parameter initialized to -1.0f */
    s32 word_bc;                /* TODO: verify field cleared to 0 at 0xBC */
    s32 user_tag;               /* 0xC0: driver default tag copied on queue */
    s32 word_c4;                /* TODO: verify field initialized to 1 at 0xC4 */
    u32 reserved_c8[3];         /* TODO: verify tail fields 0xC8..0xD3 */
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
    u8 reserved_00[0x0E];       /* TODO: verify sound table header bytes 0x00..0x0D */
    s16 sound_count;            /* 0x0E: number of sound entries */
    SwarmSoundDef *sounds[1];   /* 0x10: array of sound definition pointers */
} AudioSoundTable;

typedef struct AudioSoundBank {
    u32 reserved_00[3];         /* TODO: verify sound bank header 0x00..0x0B */
    AudioSoundTable *sound_table; /* 0x0C: pointer to sound definition table */
} AudioSoundBank;

typedef struct AudioChannelPool {
    void *driver;               /* 0x00: back-pointer to AudioDriver */
    AudioMixSlot slots[AUDIO_MIX_MAX_CHANNELS]; /* 0x04: active channel slots */
} AudioChannelPool;

typedef struct AudioDriver {
    u32 reserved_00[31];        /* TODO: verify AudioDriver header fields 0x00..0x7B */
    AudioSoundBank *sound_bank; /* 0x7C: active sound bank info */
    u32 reserved_80;            /* TODO: verify field at 0x80 */
    SwarmVoicePool voice_pool;  /* 0x84: synthesizer voice pool */
    u32 reserved_cc[4];         /* TODO: verify fields 0xCC..0xDB */
    s16 voice_slots[AUDIO_MIX_MAX_CHANNELS]; /* 0xDC: mapped synthesizer voice indices */
    u32 reserved_fc[2];         /* TODO: verify fields 0xFC..0x103 */
    s32 frame_counter;          /* 0x104: audio mixer frame counter */
    s32 next_handle_id;         /* 0x108: monotonically incrementing handle counter */
    u32 reserved_10c[1903];     /* TODO: verify driver state/queues 0x10C..0x1EC7 */
    AudioChannelPool channel_pool; /* 0x1EC8: 16 active mixer channel slots */
    u32 reserved_2c0c[2];       /* TODO: verify fields 0x2C0C..0x2C13 */
    s32 active_handle_a;        /* 0x2C14: active handle slot A */
    s32 active_handle_b;        /* 0x2C18: active handle slot B */
    u32 reserved_2c1c[10];      /* TODO: verify fields 0x2C1C..0x2C43 */
    s16 active_flag_2c44;       /* 0x2C44: active flag */
    s16 active_slot_2c46;       /* 0x2C46: active slot index */
    u32 reserved_2c48[55];      /* TODO: verify fields 0x2C48..0x2D23 */
    s16 current_group_id;       /* 0x2D24: default group identifier */
    u16 reserved_2d26;          /* TODO: verify field at 0x2D26 */
    u32 reserved_2d28[6];       /* TODO: verify fields 0x2D28..0x2D3F */
    s32 default_user_tag;       /* 0x2D40: default tag copied to new requests */
} AudioDriver;

typedef struct AudioMixPool {
    AudioDriver *driver;        /* 0x00: owning audio driver */
    AudioMixEntry active_head;  /* 0x04: priority-sorted active entries sentinel */
    AudioMixEntry free_head;    /* 0xE0: free entries sentinel */
    AudioMixEntry entries[AUDIO_MIX_POOL_SIZE]; /* 0x1BC: pooled request entries */
} AudioMixPool;

#endif /* AUDIO_AUDIO_MIXER_PART01_H */
