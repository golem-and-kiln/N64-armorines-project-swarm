#ifndef MENU_HUD_OVERLAY_PART05_H
#define MENU_HUD_OVERLAY_PART05_H

#include "common.h"
#include "types/swarm_structs.h"

#define HUD_AUDIO_INVALID_ID              (-1)
#define HUD_AUDIO_ACTIVE_CHANNEL_COUNT    16
#define HUD_AUDIO_OVERFLOW_SLOT_INDEX     16
#define HUD_AUDIO_TOTAL_CHANNEL_COUNT     17
#define HUD_AUDIO_OVERFLOW_ACTIVE_ID      0x63
#define HUD_AUDIO_UNSTEALABLE_PRIORITY    100
#define HUD_AUDIO_PROBABILITY_ALWAYS      100
#define HUD_AUDIO_DEFAULT_SAMPLE_RATE     0x7D00
#define HUD_AUDIO_PAN_CENTER              0x40
#define HUD_AUDIO_VOLUME_CURVE_LEN        91
#define HUD_AUDIO_VOLUME_CURVE_MAX_INDEX  90

#define HUD_AUDIO_FLAG_PLAY_STARTED       0x0008
#define HUD_AUDIO_FLAG_PITCH_ENV_MASK     0x000A
#define HUD_AUDIO_FLAG_DELAY_PENDING      0x0010
#define HUD_AUDIO_FLAG_START_STATE_MASK   0x0018
#define HUD_AUDIO_FLAG_EXCLUSIVE          0x0040
#define HUD_AUDIO_FLAG_DOPPLER_ENABLED    0x0400

#define HUD_AUDIO_DOPPLER_STEP            0.007499999832361937f
#define HUD_AUDIO_DOPPLER_MAX_SCALE       1.399999976158142f
#define HUD_AUDIO_DOPPLER_MIN_SCALE       0.6000000238418579f
#define HUD_AUDIO_PITCH_CENTS_OFFSET      6000.0f
#define HUD_AUDIO_PITCH_CENTS_INV_STEP    0.01666666753590107f
#define HUD_AUDIO_PRIORITY_SYNTH_SCALE    1.27
#define HUD_AUDIO_CURVE_INV_STEPS         0.011111111380159855f
#define HUD_AUDIO_CURVE_MAX_GAIN          32000.0f

/* Raw 32-bit float/integer bit-pattern punning helper for synth pitch messages. */
typedef union HudAudioFloatBits {
    f32 value;
    s32 bits;
} HudAudioFloatBits;

/* Quintic volume attenuation lookup table stored in gMenuState_0071. */
typedef struct HudAudioVolumeCurveTable {
    s16 entries[HUD_AUDIO_VOLUME_CURVE_LEN]; /* 0x00: 91-entry attenuation curve */
} HudAudioVolumeCurveTable;

/* Sound descriptor header inspected during channel allocation. */
typedef struct HudAudioSoundDesc {
    s16 sound_id;         /* 0x00: sound bank table index */
    s16 delay_frames;     /* 0x02: pre-start delay ticks */
    u8 reserved_04[0x0A]; /* TODO: verify descriptor fields 0x04..0x0D */
    s8 reverb_mix_0e;     /* 0x0E: signed reverb/mix parameter copied to channel */
} HudAudioSoundDesc;

STATIC_ASSERT(offsetof(HudAudioSoundDesc, delay_frames) == 0x02U,
              "HudAudioSoundDesc delay_frames mismatch");
STATIC_ASSERT(offsetof(HudAudioSoundDesc, reverb_mix_0e) == 0x0EU,
              "HudAudioSoundDesc reverb_mix_0e mismatch");

/* 12-byte pitch envelope block embedded inside each voice channel slot. */
typedef struct HudAudioPitchEnv {
    u16 header_word;   /* 0x00: TODO: verify pitch envelope header halfword */
    u16 start_code;    /* 0x02: starting pitch parameter encoded for ActorFx_Calc_0066 */
    u16 end_code;      /* 0x04: target pitch parameter encoded for ActorFx_Calc_0066 */
    s16 step_count;    /* 0x06: ramp step divisor */
    s16 delay_counter; /* 0x08: remaining frames before pitch ramp starts */
    u16 tail_word_0a;  /* 0x0A: TODO: verify trailing envelope halfword */
} HudAudioPitchEnv;

STATIC_ASSERT(sizeof(HudAudioPitchEnv) == 0x0CU, "HudAudioPitchEnv size mismatch");
STATIC_ASSERT(offsetof(HudAudioPitchEnv, end_code) == 0x04U, "HudAudioPitchEnv end_code mismatch");
STATIC_ASSERT(offsetof(HudAudioPitchEnv, delay_counter) == 0x08U, "HudAudioPitchEnv delay_counter mismatch");

/* 3D audio listener block referenced by the owning audio driver. */
typedef struct HudAudioListener {
    u8 reserved_000[0x118]; /* TODO: verify listener fields 0x000..0x117 */
    Vec3f position;         /* 0x118: world-space listener coordinates */
} HudAudioListener;

STATIC_ASSERT(offsetof(HudAudioListener, position) == 0x118U,
              "HudAudioListener position mismatch");

/* Sound definition table stored inside the active sound bank. */
typedef struct HudAudioSoundTable {
    u8 reserved_00[0x0E]; /* TODO: verify sound table header bytes 0x00..0x0D */
    s16 sound_count;      /* 0x0E: maximum valid sound index */
    void *sounds[1];      /* 0x10: array of synthesizer sound definition pointers */
} HudAudioSoundTable;

STATIC_ASSERT(offsetof(HudAudioSoundTable, sound_count) == 0x0EU,
              "HudAudioSoundTable sound_count mismatch");
STATIC_ASSERT(offsetof(HudAudioSoundTable, sounds) == 0x10U,
              "HudAudioSoundTable sounds mismatch");

/* Active sound bank wrapper referenced by HudAudioDriver. */
typedef struct HudAudioSoundBank {
    u32 reserved_00[3];             /* TODO: verify sound bank header fields 0x00..0x0B */
    HudAudioSoundTable *sound_table; /* 0x0C: sound definition lookup table */
} HudAudioSoundBank;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(HudAudioSoundBank, sound_table) == 0x0CU,
              "HudAudioSoundBank sound_table mismatch");
#endif

typedef struct HudAudioQueueEntry HudAudioQueueEntry;

/* Intrusive doubly-linked queue sentinel embedded in HudAudioDriver. */
typedef struct HudAudioQueueNode {
    HudAudioQueueEntry *next; /* 0x00: next queued request */
    HudAudioQueueEntry *prev; /* 0x04: oldest/highest-priority queued request */
} HudAudioQueueNode;

/* Queued mixer request entry inspected during voice stealing. */
struct HudAudioQueueEntry {
    HudAudioQueueNode node; /* 0x00: intrusive doubly-linked list node */
    u8 reserved_08[0x38];   /* TODO: verify queued request payload fields 0x08..0x3F */
    s16 priority;           /* 0x40: queued request priority */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(HudAudioQueueEntry, priority) == 0x40U,
              "HudAudioQueueEntry priority mismatch");
#endif

/* Owning audio driver block referenced by channel slots and channel pools. */
typedef struct HudAudioDriver {
    u8 reserved_0000[0x7C];                        /* TODO: verify driver header fields 0x0000..0x007B */
    HudAudioSoundBank *sound_bank;                 /* 0x007C: active sound bank pointer */
    u32 reserved_0080;                             /* TODO: verify field at 0x0080 */
    u8 synth_player[0x58];                         /* 0x0084: libultra sound player state block */
    s16 voice_ids[HUD_AUDIO_ACTIVE_CHANNEL_COUNT]; /* 0x00DC: sound player voice ID per active slot */
    u16 voice_alloc_count;                         /* 0x00FC: cumulative allocated voice count */
    u16 reserved_00fe[2];                          /* TODO: verify halfwords at 0x00FE..0x0101 */
    s16 skipped_channel_index;                     /* 0x0102: channel index currently allocating/skipped */
    s32 frame_counter;                             /* 0x0104: driver update frame counter */
    s32 next_handle_id;                            /* 0x0108: monotonically incrementing handle counter */
    u8 reserved_010c[0x28];                        /* TODO: verify fields 0x010C..0x0133 */
    s32 active_group_134;                          /* 0x0134: active group ID checked when group-locked */
    u32 reserved_0138;                             /* TODO: verify mix pool driver pointer at 0x0138 */
    HudAudioQueueNode mix_active_head;             /* 0x013C: active mixer request queue sentinel */
    u8 reserved_0144[0x2BE0];                      /* TODO: verify driver fields 0x0144..0x2D23 */
    s16 current_group_id;                          /* 0x2D24: default owner/group ID for new voices */
    u16 reserved_2d26;                             /* TODO: verify halfword at 0x2D26 */
    s32 default_tag_2d28;                          /* 0x2D28: default tag ID copied on allocation */
    u32 reserved_2d2c;                             /* TODO: verify fields 0x2D2C..0x2D2F */
    HudAudioListener *listener_2d30;               /* 0x2D30: active 3D listener reference */
    u32 reserved_2d34[3];                          /* TODO: verify fields 0x2D34..0x2D3F */
    s32 default_user_tag;                          /* 0x2D40: default pan-lock/user flag copied on alloc */
    u32 reserved_2d44[3];                          /* TODO: verify fields 0x2D44..0x2D4F */
    f32 default_pitch_2d50;                        /* 0x2D50: default pitch multiplier copied on alloc */
} HudAudioDriver;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(HudAudioDriver, sound_bank) == 0x007CU, "HudAudioDriver sound_bank mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, synth_player) == 0x0084U, "HudAudioDriver synth_player mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, voice_ids) == 0x00DCU, "HudAudioDriver voice_ids mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, voice_alloc_count) == 0x00FCU, "HudAudioDriver voice_alloc_count mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, skipped_channel_index) == 0x0102U, "HudAudioDriver skipped_channel_index mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, frame_counter) == 0x0104U, "HudAudioDriver frame_counter mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, next_handle_id) == 0x0108U, "HudAudioDriver next_handle_id mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, active_group_134) == 0x0134U, "HudAudioDriver active_group_134 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, mix_active_head) == 0x013CU, "HudAudioDriver mix_active_head mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, current_group_id) == 0x2D24U, "HudAudioDriver current_group_id mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, default_tag_2d28) == 0x2D28U, "HudAudioDriver default_tag_2d28 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, listener_2d30) == 0x2D30U, "HudAudioDriver listener_2d30 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, default_user_tag) == 0x2D40U, "HudAudioDriver default_user_tag mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, default_pitch_2d50) == 0x2D50U, "HudAudioDriver default_pitch_2d50 mismatch");
#endif

/* Per-voice audio channel slot managed by HudAudioChannelPool. */
typedef struct HudAudioChannelSlot {
    s32 channel_index;          /* 0x00: hardware voice slot index (0..16) */
    s32 category_id;            /* 0x04: active channel category/request handle (-1 when stopped) */
    s32 active_id;              /* 0x08: active synthesizer voice ID (-1 when free, 0x63 overflow) */
    s32 handle_id;              /* 0x0C: unique playback instance handle (-1 when free) */
    s32 start_frame;            /* 0x10: driver frame counter when channel started */
    s32 delay_frames;           /* 0x14: pre-start delay frames */
    s32 sample_rate_a;          /* 0x18: primary sample rate (default 0x7D00) */
    s32 sample_rate_b;          /* 0x1C: secondary sample rate (default 0x7D00) */
    s16 reverb_mix_20;          /* 0x20: signed reverb/mix value from descriptor */
    u16 reserved_22;            /* TODO: verify halfword at 0x22 */
    f32 pitch_ratio;            /* 0x24: evaluated pitch ratio from pitch envelope */
    s16 pan;                    /* 0x28: stereo pan value (0x40 = center) */
    u16 reserved_2a;            /* TODO: verify halfword at 0x2A */
    f32 volume_env_scale_2c;    /* 0x2C: volume scale initialized to 1.0f */
    u32 reserved_30;            /* TODO: verify word at 0x30 */
    f32 doppler_pitch_scale;    /* 0x34: Doppler pitch multiplier clamped to [0.6, 1.4] */
    s16 priority;               /* 0x38: channel priority (100 = unstealable) */
    s16 sound_id;               /* 0x3A: sound definition index (-1 when free) */
    s16 category_short;         /* 0x3C: 16-bit category identifier copy */
    u16 reserved_3e;            /* TODO: verify halfword at 0x3E */
    s32 instance_id;            /* 0x40: active playback instance identifier (-1 when free) */
    Vec3f position;             /* 0x44: 3D world-space emitter position */
    Vec3f *follow_position;     /* 0x50: optional tracked emitter position pointer */
    s8 falloff_mode;            /* 0x54: distance attenuation curve mode */
    u8 reserved_55[3];          /* TODO: verify alignment bytes 0x55..0x57 */
    f32 curr_dist_sq;           /* 0x58: current squared distance to listener */
    f32 prev_dist_sq;           /* 0x5C: previous squared distance to listener */
    HudAudioPitchEnv pitch_env; /* 0x60: 12-byte pitch envelope parameters */
    f32 pitch_env_current;      /* 0x6C: current pitch envelope value in cents */
    f32 pitch_env_delta;        /* 0x70: per-tick pitch envelope delta in cents */
    u8 reserved_74[0x2C];       /* TODO: verify volume/pan envelope fields 0x74..0x9F */
    s32 start_delay_a0;         /* 0xA0: remaining pre-start ticks before voice launch */
    s32 channel_flags;          /* 0xA4: channel behavior bitmask flags */
    s32 owner_id;               /* 0xA8: owner/group identifier */
    s32 stop_requested;         /* 0xAC: nonzero when channel stop has been requested */
    HudAudioDriver *driver;     /* 0xB0: back-pointer to owning HudAudioDriver */
    s32 tag_id;                 /* 0xB4: secondary tag identifier (-1 when free) */
    f32 pitch_multiplier;       /* 0xB8: secondary pitch multiplier */
    s32 group_locked_bc;        /* 0xBC: nonzero stops channel when driver active group changes */
    s32 pan_locked_c0;          /* 0xC0: nonzero locks Doppler pitch scale to 1.0f */
    s32 active_flag_c4;         /* 0xC4: initialized to 1 on reset/allocation */
    s32 callback_enabled_c8;    /* 0xC8: nonzero enables per-tick callback */
    s32 callback_arg_cc;        /* 0xCC: argument forwarded to per-tick callback */
    f32 volume_scale;           /* 0xD0: volume multiplier */
} HudAudioChannelSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(HudAudioChannelSlot) == 0xD4U, "HudAudioChannelSlot size mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pitch_ratio) == 0x24U, "HudAudioChannelSlot pitch_ratio mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, doppler_pitch_scale) == 0x34U, "HudAudioChannelSlot doppler_pitch_scale mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, priority) == 0x38U, "HudAudioChannelSlot priority mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, position) == 0x44U, "HudAudioChannelSlot position mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, follow_position) == 0x50U, "HudAudioChannelSlot follow_position mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pitch_env) == 0x60U, "HudAudioChannelSlot pitch_env mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, start_delay_a0) == 0xA0U, "HudAudioChannelSlot start_delay_a0 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, driver) == 0xB0U, "HudAudioChannelSlot driver mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, volume_scale) == 0xD0U, "HudAudioChannelSlot volume_scale mismatch");
#endif

/* Pool of 16 active audio channel slots plus 1 overflow slot, with driver back-pointer. */
typedef struct HudAudioChannelPool {
    HudAudioDriver *driver;                                   /* 0x00: owning audio driver */
    HudAudioChannelSlot slots[HUD_AUDIO_TOTAL_CHANNEL_COUNT]; /* 0x04: 17 voice channel slots */
} HudAudioChannelPool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(HudAudioChannelPool, slots) == 0x04U,
              "HudAudioChannelPool slots mismatch");
#endif

#endif /* MENU_HUD_OVERLAY_PART05_H */
