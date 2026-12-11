#ifndef MENU_HUD_OVERLAY_PART06_H
#define MENU_HUD_OVERLAY_PART06_H

#include "common.h"
#include "types/swarm_structs.h"

#define HUD_AUDIO_INVALID_ID              (-1)
#define HUD_AUDIO_ACTIVE_CHANNEL_COUNT    16
#define HUD_AUDIO_TOTAL_CHANNEL_COUNT     17
#define HUD_AUDIO_PAN_CENTER              0x40
#define HUD_AUDIO_SPATIAL_OWNER_THRESHOLD 0x100

#define HUD_AUDIO_FALLOFF_OCTIC           0
#define HUD_AUDIO_FALLOFF_QUADRATIC       1
#define HUD_AUDIO_FALLOFF_LINEAR          2

#define HUD_AUDIO_PITCH_CENTS_OFFSET      6000.0f
#define HUD_AUDIO_PITCH_CENTS_INV_STEP    0.01666666753590107f
#define HUD_AUDIO_PERCENT_SCALE           0.009999999776482582f

/* Raw 32-bit float/integer bit-pattern punning helper for synth pitch messages. */
typedef union HudAudioFloatBits {
    f32 value;
    s32 bits;
} HudAudioFloatBits;

/* Global audio attenuation distance limit and per-tick active channel counter. */
typedef struct HudAudioStatsBlock {
    f32 max_distance_sq;      /* 0x00: squared maximum audible distance */
    s32 active_channel_count; /* 0x04: active channels serviced on current tick */
} HudAudioStatsBlock;

STATIC_ASSERT(offsetof(HudAudioStatsBlock, max_distance_sq) == 0x00U,
              "HudAudioStatsBlock max_distance_sq mismatch");
STATIC_ASSERT(offsetof(HudAudioStatsBlock, active_channel_count) == 0x04U,
              "HudAudioStatsBlock active_channel_count mismatch");

/* Global peak active audio channel counter. */
typedef struct HudAudioPeakRecord {
    s32 peak_channel_count; /* 0x00: maximum simultaneous active channels observed */
} HudAudioPeakRecord;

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

/* Owning audio driver block referenced by channel slots and channel pools. */
typedef struct HudAudioDriver {
    u8 reserved_0000[0x84];                         /* TODO: verify driver header fields 0x0000..0x0083 */
    u8 synth_player[0x58];                          /* 0x0084: libultra sound player state block */
    s16 voice_ids[HUD_AUDIO_TOTAL_CHANNEL_COUNT];   /* 0x00DC: sound player voice ID per channel slot */
    u16 reserved_00fe[2];                           /* TODO: verify halfwords at 0x00FE..0x0101 */
    s16 skipped_channel_index;                      /* 0x0102: reserved channel index skipped by pool loops */
    s32 protected_sound_id;                         /* 0x0104: sound ID excluded from immediate voice stop */
    u8 reserved_0108[0x2C24];                       /* TODO: verify driver fields 0x0108..0x2D2B */
    s8 default_pan_2d2c;                            /* 0x2D2C: fallback signed pan value for non-spatial sounds */
    u8 reserved_2d2d[3];                            /* TODO: verify alignment bytes 0x2D2D..0x2D2F */
    s32 listener_2d30;                              /* 0x2D30: listener reference passed to spatial pan calculation */
} HudAudioDriver;

STATIC_ASSERT(offsetof(HudAudioDriver, synth_player) == 0x0084U,
              "HudAudioDriver synth_player mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, voice_ids) == 0x00DCU,
              "HudAudioDriver voice_ids mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, skipped_channel_index) == 0x0102U,
              "HudAudioDriver skipped_channel_index mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, protected_sound_id) == 0x0104U,
              "HudAudioDriver protected_sound_id mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, default_pan_2d2c) == 0x2D2CU,
              "HudAudioDriver default_pan_2d2c mismatch");
STATIC_ASSERT(offsetof(HudAudioDriver, listener_2d30) == 0x2D30U,
              "HudAudioDriver listener_2d30 mismatch");

/* Per-voice audio channel slot managed by HudAudioChannelPool. */
typedef struct HudAudioChannelSlot {
    s32 channel_index;       /* 0x00: hardware voice slot index (0..16) */
    s32 category_id;         /* 0x04: active channel category (-1 when stopped) */
    s32 active_id;           /* 0x08: active playback slot state (-1 when free) */
    u32 reserved_0c;         /* TODO: verify channel slot word at 0x0C */
    s32 sound_id;            /* 0x10: sound identifier compared against protected_sound_id */
    u8 reserved_14[0x14];    /* TODO: verify channel slot fields 0x14..0x27 */
    s16 pan;                 /* 0x28: stereo pan value (0x40 = center) */
    u8 reserved_2a[0x0A];    /* TODO: verify channel slot fields 0x2A..0x33 */
    f32 base_pitch_scale;    /* 0x34: base pitch multiplier for channel */
    u8 reserved_38[0x0C];    /* TODO: verify channel slot fields 0x38..0x43 */
    u8 spatial_state_44[0x0C]; /* 0x44: spatial emitter block passed to Hud_Update_0057 */
    s32 active_state_50;     /* 0x50: cleared to 0 when channel stop is requested */
    u8 reserved_54[0x34];    /* TODO: verify channel slot fields 0x54..0x87 */
    s32 pan_env_active;      /* 0x88: nonzero while pan envelope ramp is active */
    HudAudioPanEnv pan_env;  /* 0x8C: copied 12-byte pan envelope parameters */
    f32 pan_env_current;     /* 0x98: current pan envelope floating-point value */
    f32 pan_env_delta;       /* 0x9C: per-step pan envelope delta */
    u32 reserved_a0;         /* TODO: verify channel slot word at 0xA0 */
    s32 channel_flags;       /* 0xA4: bitmask flags matched by Hud_Update_0084 */
    s32 owner_id;            /* 0xA8: owner/group identifier matched by Hud_Get_0081 & Hud_Update_0082 */
    s32 stop_requested;      /* 0xAC: set to 1 when channel stop is issued */
    HudAudioDriver *driver;  /* 0xB0: back-pointer to owning HudAudioDriver */
    s32 tag_id;              /* 0xB4: secondary tag identifier matched by Hud_Get_0081 & Hud_Update_0083 */
    f32 pitch_multiplier;    /* 0xB8: secondary pitch multiplier applied in Hud_Update_0090 */
    u32 reserved_bc;         /* TODO: verify channel slot word at 0xBC */
    s32 pan_locked_c0;       /* 0xC0: nonzero skips default/spatial pan override in Hud_Update_0078 */
    u32 reserved_c4;         /* TODO: verify channel slot word at 0xC4 */
    s32 callback_enabled_c8; /* 0xC8: nonzero invokes AnimPose_Calc_0072 during pool update */
    s32 callback_arg_cc;     /* 0xCC: argument passed to AnimPose_Calc_0072 */
    f32 volume_scale;        /* 0xD0: volume multiplier applied in Hud_Update_0080 */
} HudAudioChannelSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(HudAudioChannelSlot) == 0xD4U, "HudAudioChannelSlot size mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, active_id) == 0x08U, "HudAudioChannelSlot active_id mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, sound_id) == 0x10U, "HudAudioChannelSlot sound_id mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan) == 0x28U, "HudAudioChannelSlot pan mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, base_pitch_scale) == 0x34U, "HudAudioChannelSlot base_pitch_scale mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, spatial_state_44) == 0x44U, "HudAudioChannelSlot spatial_state_44 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, active_state_50) == 0x50U, "HudAudioChannelSlot active_state_50 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan_env_active) == 0x88U, "HudAudioChannelSlot pan_env_active mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan_env) == 0x8CU, "HudAudioChannelSlot pan_env mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan_env_current) == 0x98U, "HudAudioChannelSlot pan_env_current mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan_env_delta) == 0x9CU, "HudAudioChannelSlot pan_env_delta mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, channel_flags) == 0xA4U, "HudAudioChannelSlot channel_flags mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, owner_id) == 0xA8U, "HudAudioChannelSlot owner_id mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, stop_requested) == 0xACU, "HudAudioChannelSlot stop_requested mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, driver) == 0xB0U, "HudAudioChannelSlot driver mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, tag_id) == 0xB4U, "HudAudioChannelSlot tag_id mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pitch_multiplier) == 0xB8U, "HudAudioChannelSlot pitch_multiplier mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, pan_locked_c0) == 0xC0U, "HudAudioChannelSlot pan_locked_c0 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, callback_enabled_c8) == 0xC8U, "HudAudioChannelSlot callback_enabled_c8 mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, callback_arg_cc) == 0xCCU, "HudAudioChannelSlot callback_arg_cc mismatch");
STATIC_ASSERT(offsetof(HudAudioChannelSlot, volume_scale) == 0xD0U, "HudAudioChannelSlot volume_scale mismatch");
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

/* 3D sound emitter block used for distance falloff evaluation in Hud_Calc_0089. */
typedef struct HudAudioEmitter {
    u8 reserved_00[0x34]; /* TODO: verify emitter fields 0x00..0x33 */
    Vec3f position;       /* 0x34: world-space emitter coordinates */
    u32 reserved_40;      /* TODO: verify emitter word at 0x40 */
    s8 falloff_mode;      /* 0x44: attenuation curve selector (0=octic, 1=quadratic, 2=linear) */
} HudAudioEmitter;

STATIC_ASSERT(offsetof(HudAudioEmitter, position) == 0x34U,
              "HudAudioEmitter position mismatch");
STATIC_ASSERT(offsetof(HudAudioEmitter, falloff_mode) == 0x44U,
              "HudAudioEmitter falloff_mode mismatch");

/* 3D audio listener block used for distance falloff evaluation in Hud_Calc_0089. */
typedef struct HudAudioListener {
    u8 reserved_000[0x118]; /* TODO: verify listener fields 0x000..0x117 */
    Vec3f position;         /* 0x118: world-space listener coordinates */
} HudAudioListener;

STATIC_ASSERT(offsetof(HudAudioListener, position) == 0x118U,
              "HudAudioListener position mismatch");

#endif /* MENU_HUD_OVERLAY_PART06_H */
