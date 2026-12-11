#ifndef MENU_HUD_OVERLAY_PART04_H
#define MENU_HUD_OVERLAY_PART04_H

#include "common.h"
#include "types/swarm_structs.h"

#define HUD_AUDIO_INVALID_ID              (-1)
#define HUD_AUDIO_ACTIVE_CHANNEL_COUNT    16
#define HUD_AUDIO_TOTAL_CHANNEL_COUNT     17
#define HUD_AUDIO_PAN_CENTER              0x40
#define HUD_AUDIO_VOLUME_CURVE_LEN        91
#define HUD_AUDIO_WEIGHT_SCALE            10

#define HUD_AUDIO_FLAG_PITCH_ENV          0x0002U
#define HUD_AUDIO_FLAG_VOLUME_ENV         0x0004U
#define HUD_AUDIO_FLAG_PITCH_UP_SHIFT     0x0040
#define HUD_AUDIO_FLAG_PITCH_DOWN_SHIFT   0x0080
#define HUD_AUDIO_FLAG_3D_ENABLED         0x0400
#define HUD_AUDIO_FLAG_NO_DISTANCE_ATTEN  0x0800U

#define HUD_AUDIO_FALLOFF_STEEP           0
#define HUD_AUDIO_FALLOFF_QUADRATIC       1
#define HUD_AUDIO_FALLOFF_LINEAR          2

#define HUD_AUDIO_LEVEL_MAX_STEPS         40.0f
#define HUD_AUDIO_PAN_MIN_DIST_SQ         100.0f
#define HUD_AUDIO_PAN_HALF_RANGE          64.0f
#define HUD_AUDIO_PITCH_SHIFT_CENTS       1000.0
#define HUD_AUDIO_PITCH_MAX_CENTS_D       1200.0
#define HUD_AUDIO_PITCH_MAX_CENTS_F       1200.0f
#define HUD_AUDIO_PITCH_CENTS_OFFSET      6000.0f
#define HUD_AUDIO_PITCH_CENTS_INV_STEP    0.01666666753590107f
#define HUD_AUDIO_ALT_MODE_VOLUME_SCALE   0.800000011920929f
#define HUD_AUDIO_PERCENT_TO_SCALE        0.009999999776482582f
#define HUD_AUDIO_MIN_HEARING_RADIUS      3072.0f
#define HUD_AUDIO_FALLOFF_QUAD_BOOST      0.25
#define HUD_AUDIO_FALLOFF_LINEAR_BOOST    0.5
#define HUD_AUDIO_DUCKING_VOLUME_SCALE    0.5
#define HUD_AUDIO_ATTEN_SMOOTH_RATE       0.017000000923871994f

/* Opaque pointer tag for forwarding integer status values via void * returns. */
typedef struct HudAudioOpaqueTag HudAudioOpaqueTag;

/* Forward declaration for mutual pointer references between driver and channels. */
typedef struct HudAudioDriver HudAudioDriver;

/* Raw 32-bit float/integer bit-pattern punning helper. */
typedef union HudAudioFloatBits {
    f32 value;
    s32 bits;
} HudAudioFloatBits;

/* Typed view of gMenuFloat_0011 storing the active squared hearing distance threshold. */
typedef struct HudAudioMaxDistSq {
    f32 value; /* 0x00: active squared audible range */
} HudAudioMaxDistSq;

/* Typed view of gMenuState_0071 storing the 91-entry volume attenuation curve. */
typedef struct HudAudioVolumeCurveTable {
    s16 entries[HUD_AUDIO_VOLUME_CURVE_LEN]; /* 0x00: attenuation lookup table */
} HudAudioVolumeCurveTable;

/* Header and entry array sorted in ascending order by Hud_Get_0050. */
typedef struct HudAudioEntryTable {
    u8 reserved_00[0x0E]; /* TODO: verify table header bytes 0x00..0x0D */
    s16 entry_count;      /* 0x0E: number of sortable 32-bit entries */
    u32 entries[1];       /* 0x10: array of unsigned 32-bit entries */
} HudAudioEntryTable;

STATIC_ASSERT(offsetof(HudAudioEntryTable, entry_count) == 0x0EU,
              "HudAudioEntryTable entry_count mismatch");
STATIC_ASSERT(offsetof(HudAudioEntryTable, entries) == 0x10U,
              "HudAudioEntryTable entries mismatch");

/* 12-byte envelope block embedded inside channel slots for pitch, volume, and pan. */
typedef struct HudAudioEnvBlock {
    u16 base_code;     /* 0x00: encoded base parameter for ActorFx_Calc_0066 */
    u16 start_code;    /* 0x02: encoded ramp start value */
    u16 end_code;      /* 0x04: encoded ramp target value */
    s16 step_count;    /* 0x06: ramp step divisor */
    s16 delay_counter; /* 0x08: remaining frames before ramp advances */
    u16 tail_word_0a;  /* 0x0A: TODO: verify trailing envelope halfword */
} HudAudioEnvBlock;

STATIC_ASSERT(sizeof(HudAudioEnvBlock) == 0x0CU, "HudAudioEnvBlock size mismatch");
STATIC_ASSERT(offsetof(HudAudioEnvBlock, end_code) == 0x04U, "HudAudioEnvBlock end_code mismatch");
STATIC_ASSERT(offsetof(HudAudioEnvBlock, delay_counter) == 0x08U, "HudAudioEnvBlock delay_counter mismatch");

/* Random volume range percentages referenced by HudAudioDriver.atten_config_2d20. */
typedef struct HudAudioAttenConfig {
    u8 min_volume_pct; /* 0x00: minimum random volume percentage */
    u8 max_volume_pct; /* 0x01: maximum random volume percentage */
} HudAudioAttenConfig;

STATIC_ASSERT(offsetof(HudAudioAttenConfig, max_volume_pct) == 0x01U,
              "HudAudioAttenConfig max_volume_pct mismatch");

/* Sound descriptor header inspected during pitch and volume setup. */
typedef struct HudAudioSoundDesc {
    u8 reserved_00[0x06]; /* TODO: verify descriptor header fields 0x00..0x05 */
    u16 flags;            /* 0x06: behavior bitmask (pitch/volume env, 2D flags) */
    s16 vol_env_id;       /* 0x08: volume envelope table index (-1 uses volume_0f) */
    s16 pitch_env_id;     /* 0x0A: pitch envelope table index (-1 uses pitch_cents_10) */
    u8 reserved_0c[0x03]; /* TODO: verify descriptor bytes 0x0C..0x0E */
    s8 volume_0f;         /* 0x0F: fallback volume table index when vol_env_id == -1 */
    s16 pitch_cents_10;   /* 0x10: fallback pitch offset in cents when pitch_env_id == -1 */
} HudAudioSoundDesc;

STATIC_ASSERT(offsetof(HudAudioSoundDesc, flags) == 0x06U, "HudAudioSoundDesc flags mismatch");
STATIC_ASSERT(offsetof(HudAudioSoundDesc, vol_env_id) == 0x08U, "HudAudioSoundDesc vol_env_id mismatch");
STATIC_ASSERT(offsetof(HudAudioSoundDesc, pitch_env_id) == 0x0AU, "HudAudioSoundDesc pitch_env_id mismatch");
STATIC_ASSERT(offsetof(HudAudioSoundDesc, volume_0f) == 0x0FU, "HudAudioSoundDesc volume_0f mismatch");
STATIC_ASSERT(offsetof(HudAudioSoundDesc, pitch_cents_10) == 0x10U, "HudAudioSoundDesc pitch_cents_10 mismatch");

/* 3D audio listener state referenced by HudAudioDriver. */
typedef struct HudAudioListener {
    u8 reserved_000[0x118]; /* TODO: verify listener fields 0x000..0x117 */
    Vec3f position;         /* 0x118: world-space listener position */
    u8 reserved_124[0x2C];  /* TODO: verify listener fields 0x124..0x14F */
    Matrix4f orientation;   /* 0x150: listener orientation matrix */
    u8 reserved_190[0x398]; /* TODO: verify listener fields 0x190..0x527 */
    f32 hearing_radius_528; /* 0x528: audible falloff radius */
} HudAudioListener;

STATIC_ASSERT(offsetof(HudAudioListener, position) == 0x118U, "HudAudioListener position mismatch");
STATIC_ASSERT(offsetof(HudAudioListener, orientation) == 0x150U, "HudAudioListener orientation mismatch");
STATIC_ASSERT(offsetof(HudAudioListener, hearing_radius_528) == 0x528U,
              "HudAudioListener hearing_radius_528 mismatch");

/* Per-voice audio channel slot managed by HudAudioChannelPool. */
typedef struct HudAudioChannelSlot {
    s32 channel_index;          /* 0x00: hardware voice slot index (0..16) */
    s32 category_id;            /* 0x04: active category/request handle (-1 when stopped) */
    s32 active_id;              /* 0x08: active synthesizer voice ID (-1 when free) */
    s32 handle_id;              /* 0x0C: unique playback instance handle (-1 when free) */
    s32 start_frame;            /* 0x10: driver frame counter when channel started */
    s32 delay_frames;           /* 0x14: pre-start delay frames */
    s32 current_volume;         /* 0x18: current linear voice volume */
    s32 initial_volume;         /* 0x1C: initial linear voice volume */
    s16 reverb_mix_20;          /* 0x20: signed reverb/mix parameter */
    u16 reserved_22;            /* TODO: verify halfword at 0x22 */
    f32 pitch_ratio;            /* 0x24: evaluated pitch ratio */
    s16 pan;                    /* 0x28: stereo pan value (0x40 = center) */
    u16 reserved_2a;            /* TODO: verify halfword at 0x2A */
    f32 distance_atten_curr;    /* 0x2C: current distance attenuation factor */
    f32 distance_atten_init;    /* 0x30: initial distance attenuation factor */
    f32 doppler_pitch_scale;    /* 0x34: Doppler pitch multiplier */
    s16 priority;               /* 0x38: channel priority */
    s16 sound_id;               /* 0x3A: sound definition index */
    s16 category_short;         /* 0x3C: 16-bit category identifier copy */
    u16 reserved_3e;            /* TODO: verify halfword at 0x3E */
    s32 instance_id;            /* 0x40: active playback instance identifier */
    Vec3f position;             /* 0x44: 3D world-space emitter position */
    Vec3f *follow_position;     /* 0x50: optional tracked emitter position pointer */
    s8 falloff_mode;            /* 0x54: distance attenuation curve mode (0/1/2) */
    u8 reserved_55[3];          /* TODO: verify alignment bytes 0x55..0x57 */
    f32 curr_dist_sq;           /* 0x58: current squared distance to listener */
    f32 prev_dist_sq;           /* 0x5C: previous squared distance to listener */
    HudAudioEnvBlock pitch_env; /* 0x60: pitch envelope parameters */
    f32 pitch_env_current;      /* 0x6C: current pitch envelope value in cents */
    f32 pitch_env_delta;        /* 0x70: per-tick pitch envelope delta */
    HudAudioEnvBlock volume_env; /* 0x74: volume envelope parameters */
    f32 volume_env_current;     /* 0x80: current volume envelope multiplier */
    f32 volume_env_delta;       /* 0x84: per-tick volume envelope delta */
    s32 pan_env_active;         /* 0x88: nonzero when pan envelope is active */
    HudAudioEnvBlock pan_env;   /* 0x8C: pan envelope parameters */
    f32 pan_env_current;        /* 0x98: current pan envelope value */
    f32 pan_env_delta;          /* 0x9C: per-tick pan envelope delta */
    s32 start_delay_a0;         /* 0xA0: remaining pre-start ticks before launch */
    s32 channel_flags;          /* 0xA4: channel behavior bitmask flags */
    s32 owner_id;               /* 0xA8: owner/group identifier */
    s32 stop_requested;         /* 0xAC: nonzero when channel stop is requested */
    HudAudioDriver *driver;     /* 0xB0: owning audio driver */
    s32 tag_id;                 /* 0xB4: secondary tag identifier */
    f32 pitch_multiplier;       /* 0xB8: secondary pitch multiplier */
    s32 group_locked_bc;        /* 0xBC: group lock flag */
    s32 pan_locked_c0;          /* 0xC0: nonzero disables 3D attenuation and panning */
    s32 active_flag_c4;         /* 0xC4: nonzero allows driver ducking */
    s32 callback_enabled_c8;    /* 0xC8: nonzero bypasses distance attenuation */
    s32 callback_arg_cc;        /* 0xCC: argument forwarded to per-tick callback */
    f32 volume_scale;           /* 0xD0: per-channel output volume scale */
} HudAudioChannelSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(HudAudioChannelSlot) == 0xD4U, "HudAudioChannelSlot size mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, handle_id) == 0x0CU, "HudAudioChannelSlot handle_id mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, current_volume) == 0x18U, "HudAudioChannelSlot current_volume mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pitch_ratio) == 0x24U, "HudAudioChannelSlot pitch_ratio mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan) == 0x28U, "HudAudioChannelSlot pan mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, distance_atten_curr) == 0x2CU,
              "HudAudioChannelSlot distance_atten_curr mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, position) == 0x44U, "HudAudioChannelSlot position mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pitch_env) == 0x60U, "HudAudioChannelSlot pitch_env mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, volume_env) == 0x74U, "HudAudioChannelSlot volume_env mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan_env_active) == 0x88U, "HudAudioChannelSlot pan_env_active mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan_env) == 0x8CU, "HudAudioChannelSlot pan_env mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, driver) == 0xB0U, "HudAudioChannelSlot driver mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, volume_scale) == 0xD0U, "HudAudioChannelSlot volume_scale mismatch");
#endif

/* Pool of 17 audio channel slots embedded at offset 0x1EC8 of HudAudioDriver. */
typedef struct HudAudioChannelPool {
    HudAudioDriver *driver;                                   /* 0x00: owning audio driver */
    HudAudioChannelSlot slots[HUD_AUDIO_TOTAL_CHANNEL_COUNT]; /* 0x04: 17 voice channel slots */
} HudAudioChannelPool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(HudAudioChannelPool, slots) == 0x04U, "HudAudioChannelPool slots mismatch");
STATIC_ASSERT(sizeof(HudAudioChannelPool) == 0xE18U, "HudAudioChannelPool size mismatch");
#endif

/* Primary audio driver block managing voices, envelopes, channels, and listener state. */
struct HudAudioDriver {
    u8 reserved_0000[0x84];                        /* TODO: verify driver header fields 0x0000..0x0083 */
    u8 synth_player[0x58];                         /* 0x0084: libultra sound player state block */
    s16 voice_ids[HUD_AUDIO_ACTIVE_CHANNEL_COUNT]; /* 0x00DC: sound player voice ID per active slot */
    u16 voice_alloc_count;                         /* 0x00FC: cumulative allocated voice count */
    u16 reserved_00fe[2];                          /* TODO: verify halfwords at 0x00FE..0x0101 */
    s16 skipped_channel_index;                     /* 0x0102: channel index currently allocating (-1 idle) */
    s32 frame_counter;                             /* 0x0104: driver update frame counter */
    u8 reserved_0108[0x28];                        /* TODO: verify fields 0x0108..0x012F */
    s32 last_selected_130;                         /* 0x0130: previously selected weighted entry index */
    u8 reserved_0134[0x1D40];                      /* TODO: verify mixer pool fields 0x0134..0x1E73 */
    u8 fade_controller[0x54];                      /* 0x1E74: fade / envelope controller state */
    HudAudioChannelPool channel_pool;              /* 0x1EC8: 17 active audio channel slots */
    u32 reserved_2ce0;                             /* TODO: verify field at 0x2CE0 */
    SwarmOffsetTable *offset_table_2ce4;           /* 0x2CE4: nested offset table for group lookups */
    u32 reserved_2ce8;                             /* TODO: verify field at 0x2CE8 */
    s32 lookup_table_2cec;                         /* 0x2CEC: weighted group lookup table handle */
    s32 lookup_param_2cf0;                         /* 0x2CF0: weighted group lookup context parameter */
    s32 *entry_weights_2cf4;                       /* 0x2CF4: array of per-entry selection weights */
    u8 reserved_2cf8[0x28];                        /* TODO: verify parameter tables 0x2CF8..0x2D1F */
    HudAudioAttenConfig *atten_config_2d20;        /* 0x2D20: random volume range configuration */
    u8 reserved_2d24[0x0C];                        /* TODO: verify fields 0x2D24..0x2D2F */
    HudAudioListener *listener_2d30;               /* 0x2D30: active 3D listener reference */
    s32 scaled_level_2d34;                         /* 0x2D34: clamped level scaled to [0..40] */
    f32 master_volume_2d38;                        /* 0x2D38: master output volume multiplier */
    u8 reserved_2d3c[0x10];                        /* TODO: verify fields 0x2D3C..0x2D4B */
    s32 ducking_active_2d4c;                       /* 0x2D4C: nonzero halves master volume for duckable slots */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(HudAudioDriver, synth_player) == 0x0084U, "HudAudioDriver synth_player mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, voice_ids) == 0x00DCU, "HudAudioDriver voice_ids mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, skipped_channel_index) == 0x0102U,
              "HudAudioDriver skipped_channel_index mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, frame_counter) == 0x0104U, "HudAudioDriver frame_counter mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, last_selected_130) == 0x0130U, "HudAudioDriver last_selected_130 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, fade_controller) == 0x1E74U, "HudAudioDriver fade_controller mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, channel_pool) == 0x1EC8U, "HudAudioDriver channel_pool mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, offset_table_2ce4) == 0x2CE4U, "HudAudioDriver offset_table_2ce4 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, lookup_table_2cec) == 0x2CECU, "HudAudioDriver lookup_table_2cec mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, entry_weights_2cf4) == 0x2CF4U, "HudAudioDriver entry_weights_2cf4 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, atten_config_2d20) == 0x2D20U, "HudAudioDriver atten_config_2d20 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, listener_2d30) == 0x2D30U, "HudAudioDriver listener_2d30 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, scaled_level_2d34) == 0x2D34U, "HudAudioDriver scaled_level_2d34 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, master_volume_2d38) == 0x2D38U, "HudAudioDriver master_volume_2d38 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, ducking_active_2d4c) == 0x2D4CU, "HudAudioDriver ducking_active_2d4c mismatch");
#endif

#endif /* MENU_HUD_OVERLAY_PART04_H */
