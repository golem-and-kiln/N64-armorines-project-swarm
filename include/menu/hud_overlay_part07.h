#ifndef MENU_HUD_OVERLAY_PART07_H
#define MENU_HUD_OVERLAY_PART07_H

#include "common.h"
#include "types/swarm_structs.h"

#define HUD_AUDIO_INVALID_ID              (-1)
#define HUD_AUDIO_TOTAL_CHANNEL_COUNT     17
#define HUD_AUDIO_PAN_CENTER              0x40
#define HUD_AUDIO_SPATIAL_OWNER_THRESHOLD 0x100

#define HUD_MUSIC_STATE_IDLE              0x10
#define HUD_MUSIC_STATE_FADE_OUT          0x20
#define HUD_MUSIC_STATE_LOAD              0x40
#define HUD_MUSIC_STATE_START             0x80
#define HUD_MUSIC_STATE_WAIT              0x100

#define HUD_MUSIC_FLAG_FADING             0x02
#define HUD_MUSIC_FLAG_FADE_DONE          0x04
#define HUD_MUSIC_FLAG_RETRY_READY        0x08

#define HUD_MUSIC_CHANNEL_COUNT           20
#define HUD_MUSIC_MAX_VOICES              20
#define HUD_MUSIC_MAX_EVENTS              192
#define HUD_MUSIC_SEQ_PLAYER_SIZE         0x7C
#define HUD_MUSIC_SEQ_HANDLE_SIZE         0xF8
#define HUD_MUSIC_DEFAULT_VOL_PERCENT     50
#define HUD_MUSIC_RETRY_LIMIT             10

#define HUD_MUSIC_MIN_FADE_TIME           0.10000000149011612f
#define HUD_MUSIC_DEFAULT_FADE_TIME       1.0f
#define HUD_MUSIC_DEFAULT_FADE_STEP       125.0f
#define HUD_MUSIC_TICKS_PER_SEC           60.0f
#define HUD_MUSIC_DUCK_STEP               0.01666666753590107f
#define HUD_MUSIC_MAX_VOL_F               32767.0f
#define HUD_MUSIC_PERCENT_SCALE           0.01
#define HUD_MUSIC_ATTENUATE_FACTOR        0.7

/* Typed view over 32-bit global music state words stored in menu data tables. */
typedef struct HudMusicGlobalWord {
    s32 value; /* 0x00: 32-bit signed state value */
} HudMusicGlobalWord;

STATIC_ASSERT(sizeof(HudMusicGlobalWord) == 0x04U, "HudMusicGlobalWord size mismatch");

/* Sound descriptor header inspected during channel pan initialization. */
typedef struct HudAudioSoundDesc {
    u8 reserved_00[0x0C]; /* TODO: verify descriptor fields 0x00..0x0B */
    s16 pan_env_id;       /* 0x0C: pan envelope table index (-1 when unused) */
} HudAudioSoundDesc;

STATIC_ASSERT(offsetof(HudAudioSoundDesc, pan_env_id) == 0x0CU,
              "HudAudioSoundDesc pan_env_id mismatch");

/* 12-byte pan envelope table entry copied into a voice channel slot. */
typedef struct HudAudioPanEnv {
    u16 header_word;  /* 0x00: TODO: verify envelope header halfword */
    u16 start_code;   /* 0x02: starting pan parameter encoded for ActorFx_Calc_0066 */
    u16 end_code;     /* 0x04: ending pan parameter encoded for ActorFx_Calc_0066 */
    s16 step_count;   /* 0x06: ramp step divisor */
    u16 tail_word_08; /* 0x08: TODO: verify trailing envelope halfword */
    u16 tail_word_0a; /* 0x0A: TODO: verify trailing envelope halfword */
} HudAudioPanEnv;

STATIC_ASSERT(sizeof(HudAudioPanEnv) == 0x0CU, "HudAudioPanEnv size mismatch");
STATIC_ASSERT(offsetof(HudAudioPanEnv, start_code) == 0x02U, "HudAudioPanEnv start_code mismatch");
STATIC_ASSERT(offsetof(HudAudioPanEnv, end_code) == 0x04U, "HudAudioPanEnv end_code mismatch");
STATIC_ASSERT(offsetof(HudAudioPanEnv, step_count) == 0x06U, "HudAudioPanEnv step_count mismatch");

/* Music track header entry stored in the audio sequence offset table. */
typedef struct HudMusicTrackHeader {
    s32 volume_percent; /* 0x00: base track volume percentage */
    u16 fade_code;      /* 0x04: fade duration code decoded via ActorFx_Calc_0066 */
    u16 reserved_06;    /* TODO: verify trailing halfword at 0x06 */
} HudMusicTrackHeader;

STATIC_ASSERT(offsetof(HudMusicTrackHeader, volume_percent) == 0x00U,
              "HudMusicTrackHeader volume_percent mismatch");
STATIC_ASSERT(offsetof(HudMusicTrackHeader, fade_code) == 0x04U,
              "HudMusicTrackHeader fade_code mismatch");

/* Instrument bank wrapper header referenced by HudMusicPlayer. */
typedef struct HudMusicBankHeader {
    u32 reserved_00;   /* TODO: verify bank header word at 0x00 */
    s32 bank_ptr_word; /* 0x04: ALBank handle passed to AudioSynth_Update_0007 */
} HudMusicBankHeader;

STATIC_ASSERT(offsetof(HudMusicBankHeader, bank_ptr_word) == 0x04U,
              "HudMusicBankHeader bank_ptr_word mismatch");

/* Sequence player initialization configuration passed to SysInit_Update_0059. */
typedef struct HudSeqPlayerConfig {
    s32 max_voices;      /* 0x00: maximum simultaneous synthesizer voices */
    s32 max_events;      /* 0x04: maximum queued sequence events */
    u8 max_channels;     /* 0x08: active channel count */
    u8 reserved_09[3];   /* TODO: verify alignment/debug flag bytes 0x09..0x0B */
    void *heap;          /* 0x0C: owning audio heap pointer */
    s32 init_osc;        /* 0x10: oscillator init callback (NULL) */
    s32 update_osc;      /* 0x14: oscillator update callback (NULL) */
    s32 stop_osc;        /* 0x18: oscillator stop callback (NULL) */
} HudSeqPlayerConfig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(HudSeqPlayerConfig) == 0x1CU, "HudSeqPlayerConfig size mismatch");
STATIC_ASSERT(offsetof(HudSeqPlayerConfig, max_channels) == 0x08U,
              "HudSeqPlayerConfig max_channels mismatch");
STATIC_ASSERT(offsetof(HudSeqPlayerConfig, heap) == 0x0CU,
              "HudSeqPlayerConfig heap mismatch");
STATIC_ASSERT(offsetof(HudSeqPlayerConfig, init_osc) == 0x10U,
              "HudSeqPlayerConfig init_osc mismatch");
#endif

/* Owning audio driver block referenced by channel slots and the music player. */
typedef struct HudAudioDriver {
    u8 reserved_0000[0x84];                       /* TODO: verify driver header fields 0x0000..0x0083 */
    u8 synth_player[0x58];                        /* 0x0084: libultra sound player state block */
    s16 voice_ids[HUD_AUDIO_TOTAL_CHANNEL_COUNT]; /* 0x00DC: sound player voice ID per channel slot */
    u16 reserved_00fe[3];                         /* TODO: verify halfwords 0x00FE..0x0103 */
    s32 protected_sound_id;                       /* 0x0104: sound ID excluded from immediate voice stop */
    u8 reserved_0108[0x1DB0];                     /* TODO: verify driver fields 0x0108..0x1EB7 */
    u8 audio_heap_1eb8[0x10];                     /* 0x1EB8: ALHeap block for sequence allocations */
    u8 reserved_1ec8[0xE20];                      /* TODO: verify driver fields 0x1EC8..0x2CE7 */
    SwarmOffsetTable *seq_table_2ce8;             /* 0x2CE8: sequence header/data offset table */
    u32 reserved_2cec[3];                         /* TODO: verify fields 0x2CEC..0x2CF7 */
    s32 track_lookup_2cf8;                        /* 0x2CF8: track ID lookup table pointer word */
    s32 track_count_2cfc;                         /* 0x2CFC: track ID lookup entry count */
    u8 reserved_2d00[0x2C];                       /* TODO: verify fields 0x2D00..0x2D2B */
    s8 default_pan_2d2c;                          /* 0x2D2C: fallback signed pan value for non-spatial sounds */
    u8 reserved_2d2d[3];                          /* TODO: verify alignment bytes 0x2D2D..0x2D2F */
    s32 listener_2d30;                            /* 0x2D30: listener reference passed to spatial pan calculation */
    u32 reserved_2d34[2];                         /* TODO: verify fields 0x2D34..0x2D3B */
    f32 music_vol_2d3c;                           /* 0x2D3C: master music volume setting */
    u32 reserved_2d40[3];                         /* TODO: verify fields 0x2D40..0x2D4B */
    s32 music_attenuate_2d4c;                     /* 0x2D4C: nonzero attenuates music volume by 0.7 */
} HudAudioDriver;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(HudAudioDriver, synth_player) == 0x0084U,
              "HudAudioDriver synth_player mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, voice_ids) == 0x00DCU,
              "HudAudioDriver voice_ids mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, protected_sound_id) == 0x0104U,
              "HudAudioDriver protected_sound_id mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, audio_heap_1eb8) == 0x1EB8U,
              "HudAudioDriver audio_heap_1eb8 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, seq_table_2ce8) == 0x2CE8U,
              "HudAudioDriver seq_table_2ce8 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, track_lookup_2cf8) == 0x2CF8U,
              "HudAudioDriver track_lookup_2cf8 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, track_count_2cfc) == 0x2CFCU,
              "HudAudioDriver track_count_2cfc mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, default_pan_2d2c) == 0x2D2CU,
              "HudAudioDriver default_pan_2d2c mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, listener_2d30) == 0x2D30U,
              "HudAudioDriver listener_2d30 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, music_vol_2d3c) == 0x2D3CU,
              "HudAudioDriver music_vol_2d3c mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, music_attenuate_2d4c) == 0x2D4CU,
              "HudAudioDriver music_attenuate_2d4c mismatch");
#endif

/* Per-voice audio channel slot managed by HudAudioChannelPool. */
typedef struct HudAudioChannelSlot {
    s32 channel_index;        /* 0x00: hardware voice slot index (0..16) */
    s32 category_id;          /* 0x04: active channel category (-1 when stopped) */
    s32 active_id;            /* 0x08: active playback slot state (-1 when free) */
    s32 handle_0c;            /* 0x0C: channel handle cleared to -1 on release */
    s32 sound_id;             /* 0x10: sound identifier compared against protected_sound_id */
    u8 reserved_14[0x14];     /* TODO: verify channel slot fields 0x14..0x27 */
    s16 pan;                  /* 0x28: stereo pan value (0x40 = center) */
    u8 reserved_2a[0x0E];     /* TODO: verify channel slot fields 0x2A..0x37 */
    s16 state_38;             /* 0x38: halfword cleared to 0 on voice release */
    s16 state_3a;             /* 0x3A: halfword reset to -1 on voice release */
    u8 reserved_3c[0x08];     /* TODO: verify channel slot fields 0x3C..0x43 */
    u8 spatial_state_44[0x0C]; /* 0x44: spatial emitter block passed to Hud_Update_0057 */
    s32 active_state_50;      /* 0x50: cleared to 0 when channel stop is requested */
    u8 reserved_54[0x34];     /* TODO: verify channel slot fields 0x54..0x87 */
    s32 pan_env_active;       /* 0x88: nonzero while pan envelope ramp is active */
    HudAudioPanEnv pan_env;   /* 0x8C: copied 12-byte pan envelope parameters */
    f32 pan_env_current;      /* 0x98: current pan envelope floating-point value */
    f32 pan_env_delta;        /* 0x9C: per-step pan envelope delta */
    u32 reserved_a0[2];       /* TODO: verify channel slot words at 0xA0..0xA7 */
    s32 owner_id;             /* 0xA8: owner/group identifier (-1 when released) */
    s32 stop_requested;       /* 0xAC: set to 1 when channel stop is issued */
    HudAudioDriver *driver;   /* 0xB0: back-pointer to owning HudAudioDriver */
    s32 tag_id;               /* 0xB4: secondary tag identifier (-1 when released) */
    u32 reserved_b8[2];       /* TODO: verify channel slot words at 0xB8..0xBF */
    s32 pan_locked_c0;        /* 0xC0: nonzero skips default/spatial pan override */
    u32 reserved_c4[4];       /* TODO: verify channel slot words at 0xC4..0xD3 */
} HudAudioChannelSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(HudAudioChannelSlot) == 0xD4U, "HudAudioChannelSlot size mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, handle_0c) == 0x0CU, "HudAudioChannelSlot handle_0c mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, sound_id) == 0x10U, "HudAudioChannelSlot sound_id mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan) == 0x28U, "HudAudioChannelSlot pan mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, state_38) == 0x38U, "HudAudioChannelSlot state_38 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, state_3a) == 0x3AU, "HudAudioChannelSlot state_3a mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, spatial_state_44) == 0x44U,
              "HudAudioChannelSlot spatial_state_44 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, active_state_50) == 0x50U,
              "HudAudioChannelSlot active_state_50 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan_env_active) == 0x88U,
              "HudAudioChannelSlot pan_env_active mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan_env) == 0x8CU,
              "HudAudioChannelSlot pan_env mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan_env_current) == 0x98U,
              "HudAudioChannelSlot pan_env_current mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan_env_delta) == 0x9CU,
              "HudAudioChannelSlot pan_env_delta mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, owner_id) == 0xA8U, "HudAudioChannelSlot owner_id mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, stop_requested) == 0xACU,
              "HudAudioChannelSlot stop_requested mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, driver) == 0xB0U, "HudAudioChannelSlot driver mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, tag_id) == 0xB4U, "HudAudioChannelSlot tag_id mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan_locked_c0) == 0xC0U,
              "HudAudioChannelSlot pan_locked_c0 mismatch");
#endif

/* Pool of 17 audio channel slots with a back-pointer to the owning driver. */
typedef struct HudAudioChannelPool {
    HudAudioDriver *driver;                                   /* 0x00: owning audio driver */
    HudAudioChannelSlot slots[HUD_AUDIO_TOTAL_CHANNEL_COUNT]; /* 0x04: 17 voice channel slots */
} HudAudioChannelPool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(HudAudioChannelPool, slots) == 0x04U,
              "HudAudioChannelPool slots mismatch");
#endif

/* Music sequence player state machine embedded inside HudAudioDriver at 0x1E74. */
typedef struct HudMusicPlayer {
    HudAudioDriver *driver;          /* 0x00: owning audio driver */
    s32 track_loaded_04;             /* 0x04: set to 1 once a sequence track is resolved */
    HudMusicBankHeader *bank_header; /* 0x08: instrument bank header */
    void *seq_data;                  /* 0x0C: resolved sequence data pointer */
    void *seq_handle;                /* 0x10: allocated ALCSeq handle */
    void *seq_player;                /* 0x14: allocated ALCSPlayer handle */
    s32 state;                       /* 0x18: state machine code (0x10/0x20/0x40/0x80/0x100) */
    s32 flags;                       /* 0x1C: fade/retry status bitmask */
    s32 fade_vol;                    /* 0x20: active fade-out volume (0..32767) */
    s32 track_vol_percent;           /* 0x24: per-track volume percentage (default 50) */
    s32 target_track_id;             /* 0x28: requested music track ID */
    f32 current_vol;                 /* 0x2C: last applied normalized music volume */
    f32 fade_duration;               /* 0x30: fade-out duration in seconds */
    f32 fade_step;                   /* 0x34: per-tick volume decrement during fade-out */
    s32 duck_active;                 /* 0x38: nonzero while ducking ramp is enabled */
    f32 duck_current;                /* 0x3C: current ducking multiplier (0.0..1.0) */
    f32 duck_target;                 /* 0x40: target ducking multiplier (0.0 or 1.0) */
} HudMusicPlayer;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(HudMusicPlayer) == 0x44U, "HudMusicPlayer size mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, bank_header) == 0x08U, "HudMusicPlayer bank_header mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, seq_data) == 0x0CU, "HudMusicPlayer seq_data mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, seq_handle) == 0x10U, "HudMusicPlayer seq_handle mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, seq_player) == 0x14U, "HudMusicPlayer seq_player mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, state) == 0x18U, "HudMusicPlayer state mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, flags) == 0x1CU, "HudMusicPlayer flags mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, fade_vol) == 0x20U, "HudMusicPlayer fade_vol mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, track_vol_percent) == 0x24U,
              "HudMusicPlayer track_vol_percent mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, target_track_id) == 0x28U,
              "HudMusicPlayer target_track_id mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, current_vol) == 0x2CU, "HudMusicPlayer current_vol mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, fade_duration) == 0x30U,
              "HudMusicPlayer fade_duration mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, fade_step) == 0x34U, "HudMusicPlayer fade_step mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, duck_active) == 0x38U, "HudMusicPlayer duck_active mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, duck_current) == 0x3CU, "HudMusicPlayer duck_current mismatch");
STATIC_ASSERT(offsetof(HudMusicPlayer, duck_target) == 0x40U, "HudMusicPlayer duck_target mismatch");
#endif

#endif /* MENU_HUD_OVERLAY_PART07_H */
