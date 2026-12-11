#ifndef MENU_HUD_OVERLAY_PART02_H
#define MENU_HUD_OVERLAY_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

#define HUD_AUDIO_INVALID_ID              (-1)
#define HUD_AUDIO_ACTIVE_CHANNEL_COUNT    16
#define HUD_AUDIO_OVERFLOW_SLOT_INDEX     16
#define HUD_AUDIO_TOTAL_CHANNEL_COUNT     17
#define HUD_AUDIO_OS_MESG_BLOCK           1
#define HUD_AUDIO_SPATIAL_OWNER_THRESHOLD 0x100
#define HUD_AUDIO_AMBIENT_WORLD_STATE     0x0C
#define HUD_AUDIO_BANK_ROM_SIZE           0x12D90
#define HUD_AUDIO_BANK_ROM_OFFSET         0x4E2AFC
#define HUD_AUDIO_WEIGHT_SCALE            10
#define HUD_AUDIO_REVERB_MAX_BOUND        0x80
#define HUD_AUDIO_REVERB_MAX_VALUE        0x7F

#define HUD_AUDIO_FLAG_KEEP_SILENT        0x0004
#define HUD_AUDIO_FLAG_PLAY_STARTED       0x0008
#define HUD_AUDIO_FLAG_DELAY_PENDING      0x0010

#define HUD_AUDIO_DESC_FLAG_SINGLE_OWNER  0x0001U
#define HUD_AUDIO_DESC_FLAG_EXCLUSIVE     0x0040U
#define HUD_AUDIO_DESC_FLAG_UNIQUE_TAG    0x1000U

#define HUD_AUDIO_SFX_DUCK_FACTOR         0.5
#define HUD_AUDIO_BYTE_TO_NORM            0.003921568859368563f
#define HUD_AUDIO_DEFAULT_PITCH           1.0f

/* Raw 32-bit float/integer bit-pattern punning helper for ABI vector arguments. */
typedef union HudAudioFloatBits {
    f32 value;
    s32 bits;
} HudAudioFloatBits;

/* Typed view over 32-bit signed global state words stored in byte-typed data tables. */
typedef struct HudAudioGlobalWord {
    s32 value; /* 0x00: 32-bit signed global state value */
} HudAudioGlobalWord;

STATIC_ASSERT(sizeof(HudAudioGlobalWord) == 0x04U, "HudAudioGlobalWord size mismatch");

/* Packed element array header stored inside SwarmOffsetTable audio chunks. */
typedef struct HudAudioArrayHeader {
    u32 elem_size; /* 0x00: byte stride of each packed element */
    u32 count;     /* 0x04: number of elements following this header */
    u8 data[1];    /* 0x08: start of packed element payload */
} HudAudioArrayHeader;

STATIC_ASSERT(offsetof(HudAudioArrayHeader, count) == 0x04U, "HudAudioArrayHeader count mismatch");
STATIC_ASSERT(offsetof(HudAudioArrayHeader, data) == 0x08U, "HudAudioArrayHeader data mismatch");

/* Sound descriptor header inspected during playback dispatch. */
typedef struct HudAudioSoundDesc {
    s16 sound_id;     /* 0x00: sound bank table index */
    s16 delay_frames; /* 0x02: pre-start delay ticks (nonzero queues into mixer) */
    u16 reserved_04;  /* TODO: verify descriptor halfword at 0x04 */
    u16 flags;        /* 0x06: playback policy bitmask (0x0001, 0x0040, 0x1000) */
} HudAudioSoundDesc;

STATIC_ASSERT(offsetof(HudAudioSoundDesc, delay_frames) == 0x02U,
              "HudAudioSoundDesc delay_frames mismatch");
STATIC_ASSERT(offsetof(HudAudioSoundDesc, flags) == 0x06U,
              "HudAudioSoundDesc flags mismatch");

/* 3D audio listener block returned by Camera_Update_0034. */
typedef struct HudAudioListener {
    u8 reserved_000[0x118]; /* TODO: verify listener fields 0x000..0x117 */
    Vec3f position;         /* 0x118: world-space listener coordinates */
} HudAudioListener;

STATIC_ASSERT(offsetof(HudAudioListener, position) == 0x118U,
              "HudAudioListener position mismatch");

/* Interrupt-guarded counting mutex backed by an N64 OSMesgQueue. */
typedef struct HudAudioMutex {
    u32 mesg_queue[7]; /* 0x00: N64 OSMesgQueue and inline message storage */
    s32 lock_count;    /* 0x1C: active contention counter */
} HudAudioMutex;

STATIC_ASSERT(sizeof(HudAudioMutex) == 0x20U, "HudAudioMutex size mismatch");
STATIC_ASSERT(offsetof(HudAudioMutex, lock_count) == 0x1CU, "HudAudioMutex lock_count mismatch");

/* Per-voice audio channel slot managed by HudAudioChannelPool. */
typedef struct HudAudioChannelSlot {
    s32 channel_index;       /* 0x00: hardware voice slot index (0..16) */
    s32 category_id;         /* 0x04: active playback group handle (-1 when stopped) */
    s32 active_id;           /* 0x08: active synthesizer voice ID (-1 when free) */
    s32 handle_id;           /* 0x0C: unique voice instance handle (-1 when free) */
    s32 start_frame;         /* 0x10: driver frame counter when channel started */
    s32 delay_frames;        /* 0x14: pre-start delay frames */
    s32 base_volume_18;      /* 0x18: base linear volume before master/envelope scaling */
    s32 sample_rate_b;       /* 0x1C: secondary sample rate parameter */
    s16 reverb_mix_20;       /* 0x20: signed reverb/mix offset combined with driver offset */
    u16 reserved_22;         /* TODO: verify halfword at 0x22 */
    s32 pitch_bits_24;       /* 0x24: raw float pitch ratio word passed to synth */
    s16 pan;                 /* 0x28: stereo pan value (low byte forwarded to synth) */
    u16 reserved_2a;         /* TODO: verify halfword at 0x2A */
    f32 volume_env_scale_2c; /* 0x2C: envelope volume multiplier */
    u32 reserved_30;         /* TODO: verify word at 0x30 */
    f32 doppler_pitch_scale; /* 0x34: Doppler pitch multiplier */
    s16 priority;            /* 0x38: channel priority (0 when stopped) */
    s16 sound_id;            /* 0x3A: sound definition index (-1 when free) */
    u8 reserved_3c[0x08];    /* TODO: verify fields 0x3C..0x43 */
    Vec3f position;          /* 0x44: 3D world-space emitter position */
    u8 reserved_50[0x50];    /* TODO: verify fields 0x50..0x9F */
    s32 start_delay_a0;      /* 0xA0: remaining pre-start ticks before voice launch */
    s32 channel_flags;       /* 0xA4: channel state/behavior bitmask */
    u8 reserved_a8[0x1C];    /* TODO: verify fields 0xA8..0xC3 */
    s32 active_flag_c4;      /* 0xC4: nonzero enables 0.5x SFX ducking when driver flag set */
    s32 callback_enabled_c8; /* 0xC8: nonzero enables per-tick animation pose callback */
    s32 callback_arg_cc;     /* 0xCC: argument forwarded to AnimPose_Calc_0072 */
    f32 volume_scale;        /* 0xD0: volume multiplier */
} HudAudioChannelSlot;

STATIC_ASSERT(sizeof(HudAudioChannelSlot) == 0xD4U, "HudAudioChannelSlot size mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, handle_id) == 0x0CU, "HudAudioChannelSlot handle_id mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, base_volume_18) == 0x18U,
              "HudAudioChannelSlot base_volume_18 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, reverb_mix_20) == 0x20U,
              "HudAudioChannelSlot reverb_mix_20 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pitch_bits_24) == 0x24U,
              "HudAudioChannelSlot pitch_bits_24 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan) == 0x28U, "HudAudioChannelSlot pan mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, volume_env_scale_2c) == 0x2CU,
              "HudAudioChannelSlot volume_env_scale_2c mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, priority) == 0x38U, "HudAudioChannelSlot priority mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, position) == 0x44U, "HudAudioChannelSlot position mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, start_delay_a0) == 0xA0U,
              "HudAudioChannelSlot start_delay_a0 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, channel_flags) == 0xA4U,
              "HudAudioChannelSlot channel_flags mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, active_flag_c4) == 0xC4U,
              "HudAudioChannelSlot active_flag_c4 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, callback_enabled_c8) == 0xC8U,
              "HudAudioChannelSlot callback_enabled_c8 mismatch");

/* Pool of 16 active voice channel slots plus 1 overflow slot, with driver back-pointer. */
typedef struct HudAudioChannelPool {
    void *driver;                                             /* 0x00: owning audio driver */
    HudAudioChannelSlot slots[HUD_AUDIO_TOTAL_CHANNEL_COUNT]; /* 0x04: 17 voice channel slots */
} HudAudioChannelPool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(HudAudioChannelPool, slots) == 0x04U, "HudAudioChannelPool slots mismatch");
STATIC_ASSERT(sizeof(HudAudioChannelPool) == 0xE18U, "HudAudioChannelPool size mismatch");
#endif

/* Main audio driver state block managing SFX bank tables, mutex, mixer, music, and channels. */
typedef struct HudAudioDriver {
    u8 reserved_0000[0x84];                        /* TODO: verify driver header fields 0x0000..0x0083 */
    u8 synth_player[0x58];                         /* 0x0084: libultra sound player state block */
    s16 voice_ids[HUD_AUDIO_ACTIVE_CHANNEL_COUNT]; /* 0x00DC: sound player voice ID per active slot */
    u16 reserved_00fc[3];                          /* TODO: verify halfwords at 0x00FC..0x0101 */
    s16 skipped_channel_index;                     /* 0x0102: allocating channel index (-1 when idle) */
    s32 frame_counter;                             /* 0x0104: driver update tick counter */
    s32 next_handle_id;                            /* 0x0108: monotonically incrementing voice handle */
    s32 next_group_handle_10c;                     /* 0x010C: monotonically incrementing playback group ID */
    HudAudioMutex mutex;                           /* 0x0110: interrupt-guarded driver mutex */
    u32 reserved_0130;                             /* TODO: verify word at 0x0130 */
    s32 active_group_134;                          /* 0x0134: periodic ambient sound ID when > 0 */
    u8 mix_pool[0x1D3C];                           /* 0x0138: delayed/overflow audio mixer pool */
    u8 music_player[0x54];                         /* 0x1E74: music sequence player state block */
    HudAudioChannelPool channel_pool;              /* 0x1EC8: 17 voice channel slots */
    SwarmOffsetTable *sfx_bank_root_2ce0;          /* 0x2CE0: root ROM-loaded audio offset table */
    SwarmOffsetTable *sound_table_2ce4;            /* 0x2CE4: SFX entry offset table */
    SwarmOffsetTable *seq_table_2ce8;              /* 0x2CE8: music sequence offset table */
    s32 sound_entry_count_2cec;                    /* 0x2CEC: number of entries in sound_table_2ce4 */
    void *sound_id_table_2cf0;                     /* 0x2CF0: sorted sound ID lookup array */
    s32 *sound_weight_table_2cf4;                  /* 0x2CF4: per-variant random selection weight array */
    void *track_lookup_2cf8;                       /* 0x2CF8: music track lookup array */
    u32 track_count_2cfc;                          /* 0x2CFC: music track lookup entry count */
    u32 reserved_2d00[2];                          /* TODO: verify words at 0x2D00..0x2D07 */
    void *param_table_2d08;                        /* 0x2D08: audio parameter table A */
    void *param_table_2d0c;                        /* 0x2D0C: audio parameter table B */
    void *param_table_2d10;                        /* 0x2D10: audio parameter table C */
    u32 param_count_2d14;                          /* 0x2D14: entry count for param_table_2d08 */
    u32 param_count_2d18;                          /* 0x2D18: entry count for param_table_2d0c */
    u32 param_count_2d1c;                          /* 0x2D1C: entry count for param_table_2d10 */
    void *active_entry_meta_2d20;                  /* 0x2D20: metadata pointer for active SFX entry */
    s16 current_group_id;                          /* 0x2D24: owner/group sound ID for current spawn */
    u16 reserved_2d26;                             /* TODO: verify halfword at 0x2D26 */
    s32 default_tag_2d28;                          /* 0x2D28: tag ID copied on channel allocation */
    u32 reserved_2d2c;                             /* TODO: verify word at 0x2D2C */
    HudAudioListener *listener_2d30;               /* 0x2D30: active 3D listener reference */
    s32 reverb_offset_2d34;                        /* 0x2D34: global reverb/mix additive offset */
    f32 sfx_volume_2d38;                           /* 0x2D38: master SFX volume multiplier (0.0..1.0) */
    f32 music_vol_2d3c;                            /* 0x2D3C: master music volume multiplier (0.0..1.0) */
    s32 default_user_tag;                          /* 0x2D40: default pan-lock/user tag */
    s32 sound_mode_2d44;                           /* 0x2D44: stereo/mono sound mode flag */
    s32 ambient_enabled_2d48;                      /* 0x2D48: nonzero enables periodic ambient trigger */
    s32 attenuate_flag_2d4c;                       /* 0x2D4C: nonzero ducks active SFX volume by 0.5x */
    f32 default_pitch_2d50;                        /* 0x2D50: default pitch multiplier for new voices */
} HudAudioDriver;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(HudAudioDriver, synth_player) == 0x0084U, "HudAudioDriver synth_player mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, voice_ids) == 0x00DCU, "HudAudioDriver voice_ids mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, skipped_channel_index) == 0x0102U,
              "HudAudioDriver skipped_channel_index mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, frame_counter) == 0x0104U,
              "HudAudioDriver frame_counter mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, next_group_handle_10c) == 0x010CU,
              "HudAudioDriver next_group_handle_10c mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, mutex) == 0x0110U, "HudAudioDriver mutex mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, active_group_134) == 0x0134U,
              "HudAudioDriver active_group_134 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, mix_pool) == 0x0138U, "HudAudioDriver mix_pool mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, music_player) == 0x1E74U, "HudAudioDriver music_player mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, channel_pool) == 0x1EC8U, "HudAudioDriver channel_pool mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, sfx_bank_root_2ce0) == 0x2CE0U,
              "HudAudioDriver sfx_bank_root_2ce0 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, sound_table_2ce4) == 0x2CE4U,
              "HudAudioDriver sound_table_2ce4 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, seq_table_2ce8) == 0x2CE8U,
              "HudAudioDriver seq_table_2ce8 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, sound_entry_count_2cec) == 0x2CECU,
              "HudAudioDriver sound_entry_count_2cec mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, sound_id_table_2cf0) == 0x2CF0U,
              "HudAudioDriver sound_id_table_2cf0 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, sound_weight_table_2cf4) == 0x2CF4U,
              "HudAudioDriver sound_weight_table_2cf4 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, track_lookup_2cf8) == 0x2CF8U,
              "HudAudioDriver track_lookup_2cf8 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, track_count_2cfc) == 0x2CFCU,
              "HudAudioDriver track_count_2cfc mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, param_table_2d08) == 0x2D08U,
              "HudAudioDriver param_table_2d08 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, param_count_2d14) == 0x2D14U,
              "HudAudioDriver param_count_2d14 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, active_entry_meta_2d20) == 0x2D20U,
              "HudAudioDriver active_entry_meta_2d20 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, current_group_id) == 0x2D24U,
              "HudAudioDriver current_group_id mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, default_tag_2d28) == 0x2D28U,
              "HudAudioDriver default_tag_2d28 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, listener_2d30) == 0x2D30U,
              "HudAudioDriver listener_2d30 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, reverb_offset_2d34) == 0x2D34U,
              "HudAudioDriver reverb_offset_2d34 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, sfx_volume_2d38) == 0x2D38U,
              "HudAudioDriver sfx_volume_2d38 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, music_vol_2d3c) == 0x2D3CU,
              "HudAudioDriver music_vol_2d3c mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, sound_mode_2d44) == 0x2D44U,
              "HudAudioDriver sound_mode_2d44 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, ambient_enabled_2d48) == 0x2D48U,
              "HudAudioDriver ambient_enabled_2d48 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, attenuate_flag_2d4c) == 0x2D4CU,
              "HudAudioDriver attenuate_flag_2d4c mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, default_pitch_2d50) == 0x2D50U,
              "HudAudioDriver default_pitch_2d50 mismatch");
#endif

#endif /* MENU_HUD_OVERLAY_PART02_H */
