#ifndef AI_BEHAVIOR_PART05_H
#define AI_BEHAVIOR_PART05_H

#include "common.h"
#include "types/swarm_structs.h"

#define AI_PART05_MAX_PLAYERS            4
#define AI_PART05_MAX_SCENE_ENTITIES     128
#define AI_PART05_BOOT_STEP_PLAYBACK     8
#define AI_PART05_MENU_EXIT_CODE         7

#define AI_PART05_WORLD_MODE_ACTIVE      0x0C
#define AI_PART05_ENTITY_CAT_PRIMARY     1
#define AI_PART05_ENTITY_CAT_SECONDARY   4
#define AI_PART05_ENTITY_ALERT_ACTIVE    1

#define AI_PART05_SHAKE_MODE_RANDOM      0
#define AI_PART05_SHAKE_MODE_SINE        1
#define AI_PART05_SHAKE_INIT_PHASE_DEG   90.0f
#define AI_PART05_SHAKE_RATE_SCALE       3.0f
#define AI_PART05_SHAKE_AMP_DECAY        6.0f
#define AI_PART05_DEG_TO_RAD             0.01745329424738884f

#define AI_PART05_FLASH_BASE_RGB         200
#define AI_PART05_FLASH_RG_RANGE         55
#define AI_PART05_FLASH_B_RANGE          25

#define AI_PART05_TINT_PHASE_IDLE        0
#define AI_PART05_TINT_PHASE_FADE_IN     1
#define AI_PART05_TINT_PHASE_HOLD        2
#define AI_PART05_TINT_PHASE_FADE_OUT    3

#define AI_PART05_ACTOR_FLAG_WOBBLE      0x00000040U
#define AI_PART05_ACTOR_FLAG_SUBMERGED   0x00000080U
#define AI_PART05_ACTOR_FLAG_ALT_OVERLAY 0x00000800U
#define AI_PART05_ACTOR_FLAG_OVERLAY_ANY 0x00000880U
#define AI_PART05_OVERLAY_CHANNEL_MASK   0xE0U

#define AI_PART05_ALT_ALPHA_MAX          0xC0
#define AI_PART05_DEPTH_ATTEN_DIVISOR    16
#define AI_PART05_ENV_BLEND_TICK_RATE    15.0f
#define AI_PART05_ENV_COLOR_MAX          255.0f
#define AI_PART05_FOG_NEAR_MAX_F         995.0f
#define AI_PART05_FOG_NEAR_MAX_U         995U
#define AI_PART05_ZOOM_FAR_CLIP_SCALE    1024.0f

/* Signed 32-bit scalar slot for word globals declared as byte arrays. */
typedef struct AiPart05IntSlot {
    s32 value;
} AiPart05IntSlot;

STATIC_ASSERT(sizeof(AiPart05IntSlot) == 0x04U, "AiPart05IntSlot size mismatch");

/* Unsigned 32-bit scalar slot for word globals declared as byte arrays. */
typedef struct AiPart05U32Slot {
    u32 value;
} AiPart05U32Slot;

STATIC_ASSERT(sizeof(AiPart05U32Slot) == 0x04U, "AiPart05U32Slot size mismatch");

/* Frame timing header overlaid on kCameraTable_0008. */
typedef struct AiPart05TimingTable {
    u32 slot_00;  /* TODO */
    f32 frame_dt; /* 0x04: per-frame time delta */
} AiPart05TimingTable;

STATIC_ASSERT(offsetof(AiPart05TimingTable, frame_dt) == 0x04U,
              "AiPart05TimingTable frame_dt mismatch");

/* Per-player controller input edge-tracking slot overlaid on gAiState_0037 (stride 0x218). */
typedef struct AiPart05InputSlot {
    u32 prev_buttons;        /* 0x000 */
    u32 curr_buttons;        /* 0x004 */
    u32 pressed_buttons;     /* 0x008 */
    u32 slot_0c;             /* 0x00C: TODO */
    u32 slot_10;             /* 0x010: TODO */
    u32 slot_14;             /* 0x014: TODO */
    u8 reserved_18[0x200U];  /* 0x018: TODO */
} AiPart05InputSlot;

STATIC_ASSERT(sizeof(AiPart05InputSlot) == 0x218U, "AiPart05InputSlot size mismatch");
STATIC_ASSERT(offsetof(AiPart05InputSlot, curr_buttons) == 0x04U,
              "AiPart05InputSlot curr_buttons mismatch");
STATIC_ASSERT(offsetof(AiPart05InputSlot, pressed_buttons) == 0x08U,
              "AiPart05InputSlot pressed_buttons mismatch");
STATIC_ASSERT(offsetof(AiPart05InputSlot, slot_14) == 0x14U,
              "AiPart05InputSlot slot_14 mismatch");

typedef void (*AiPart05StreamStepFn)(void *stream);
typedef s32 (*AiPart05StreamReadFn)(void *stream);

/* Bitstream decoder channel embedded inside gSubsystemStatus (0x20 bytes on N64). */
typedef struct AiPart05BitStream {
    s32 value;
    const void *data;
    u32 bit_pos;
    s32 timer;
    s32 channel_id;
    AiPart05StreamStepFn on_step;
    s32 extra_18; /* TODO */
    AiPart05StreamReadFn on_read;
} AiPart05BitStream;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(AiPart05BitStream) == 0x20U, "AiPart05BitStream size mismatch");
STATIC_ASSERT(offsetof(AiPart05BitStream, timer) == 0x0CU,
              "AiPart05BitStream timer mismatch");
STATIC_ASSERT(offsetof(AiPart05BitStream, on_step) == 0x14U,
              "AiPart05BitStream on_step mismatch");
#endif

/* Recorded demo/camera playback state overlaid onto gSubsystemStatus. */
typedef struct AiPart05PlaybackState {
    u32 header_word;
    u32 primary_active;
    u32 secondary_active;
    s32 first_frame_flag;
    s32 finished_flag;
    AiPart05BitStream button_streams[AI_PART05_MAX_PLAYERS];
    AiPart05BitStream stick_x_streams[AI_PART05_MAX_PLAYERS];
    AiPart05BitStream stick_y_streams[AI_PART05_MAX_PLAYERS];
    AiPart05BitStream timing_stream;
    u32 active_value;
} AiPart05PlaybackState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AiPart05PlaybackState, first_frame_flag) == 0x0CU,
              "AiPart05PlaybackState first_frame_flag mismatch");
STATIC_ASSERT(offsetof(AiPart05PlaybackState, finished_flag) == 0x10U,
              "AiPart05PlaybackState finished_flag mismatch");
STATIC_ASSERT(offsetof(AiPart05PlaybackState, timing_stream) == 0x194U,
              "AiPart05PlaybackState timing_stream mismatch");
STATIC_ASSERT(offsetof(AiPart05PlaybackState, active_value) == 0x1B4U,
              "AiPart05PlaybackState active_value mismatch");
#endif

/* Small state header initialized by Ai_Get_0049. */
typedef struct AiPart05InitConfig {
    s32 slot_00;        /* 0x00: TODO */
    s32 slot_04;        /* 0x04: TODO */
    u32 reserved_08;    /* 0x08: TODO */
    s16 slot_0c;        /* 0x0C: TODO */
    u8 slot_0e;         /* 0x0E: TODO */
    u8 reserved_0f[3];  /* 0x0F: TODO */
    s8 slot_12;         /* 0x12: TODO */
    u8 reserved_13;     /* 0x13: TODO */
} AiPart05InitConfig;

STATIC_ASSERT(offsetof(AiPart05InitConfig, slot_04) == 0x04U,
              "AiPart05InitConfig slot_04 mismatch");
STATIC_ASSERT(offsetof(AiPart05InitConfig, slot_0c) == 0x0CU,
              "AiPart05InitConfig slot_0c mismatch");
STATIC_ASSERT(offsetof(AiPart05InitConfig, slot_0e) == 0x0EU,
              "AiPart05InitConfig slot_0e mismatch");
STATIC_ASSERT(offsetof(AiPart05InitConfig, slot_12) == 0x12U,
              "AiPart05InitConfig slot_12 mismatch");

/* Single-axis camera shake oscillator/jitter state (0x14 bytes). */
typedef struct AiPart05ShakeAxis {
    s32 mode;        /* 0x00: 0 = random jitter, 1 = sine wave */
    f32 target_amp;  /* 0x04 */
    f32 peak_amp;    /* 0x08 */
    f32 current_amp; /* 0x0C */
    f32 phase_deg;   /* 0x10 */
} AiPart05ShakeAxis;

STATIC_ASSERT(sizeof(AiPart05ShakeAxis) == 0x14U, "AiPart05ShakeAxis size mismatch");
STATIC_ASSERT(offsetof(AiPart05ShakeAxis, phase_deg) == 0x10U,
              "AiPart05ShakeAxis phase_deg mismatch");

/* Positional 3-axis camera shake source evaluated by Ai_Update_0051. */
typedef struct AiPart05ShakeSource {
    u32 slot_00;                      /* 0x00: TODO */
    struct AiPart05ShakeSource *next; /* 0x04 */
    Vec3f origin;                     /* 0x08 */
    f32 radius;                       /* 0x14 */
    AiPart05ShakeAxis axes[3];        /* 0x18: X, Y, Z shake axes */
} AiPart05ShakeSource;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AiPart05ShakeSource, origin) == 0x08U,
              "AiPart05ShakeSource origin mismatch");
STATIC_ASSERT(offsetof(AiPart05ShakeSource, radius) == 0x14U,
              "AiPart05ShakeSource radius mismatch");
STATIC_ASSERT(offsetof(AiPart05ShakeSource, axes) == 0x18U,
              "AiPart05ShakeSource axes mismatch");
#endif

/* Entity descriptor header carrying actor category ID at offset 0x00. */
typedef struct AiPart05EntityDescriptor {
    s32 category; /* 0x00 */
} AiPart05EntityDescriptor;

/* Active scene entity inspected for combat-music escalation. */
typedef struct AiPart05SceneEntity {
    u8 reserved_00[0x14U];                /* 0x000: TODO */
    AiPart05EntityDescriptor *descriptor; /* 0x014 */
    u8 reserved_18[0x16FU];               /* 0x018: TODO */
    s8 alert_state_187;                   /* 0x187: 1 when alert/engaging */
} AiPart05SceneEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AiPart05SceneEntity, descriptor) == 0x14U,
              "AiPart05SceneEntity descriptor mismatch");
STATIC_ASSERT(offsetof(AiPart05SceneEntity, alert_state_187) == 0x187U,
              "AiPart05SceneEntity alert_state_187 mismatch");
#endif

/* Active entity array view inside gSceneRegistry. */
typedef struct AiPart05SceneRegistry {
    u8 reserved_00[0xBF8U];                                       /* 0x000: TODO */
    AiPart05SceneEntity *active_entities[AI_PART05_MAX_SCENE_ENTITIES]; /* 0xBF8 */
    s32 active_entity_count;                                      /* 0xDF8 */
} AiPart05SceneRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AiPart05SceneRegistry, active_entities) == 0xBF8U,
              "AiPart05SceneRegistry active_entities mismatch");
STATIC_ASSERT(offsetof(AiPart05SceneRegistry, active_entity_count) == 0xDF8U,
              "AiPart05SceneRegistry active_entity_count mismatch");
#endif

/* Sector reference header stored in camera->sector. */
typedef struct AiPart05SectorRef {
    u16 env_id; /* 0x00 */
} AiPart05SectorRef;

/* Sector environment & audio parameters returned by RenderSet_Update_0012. */
typedef struct AiPart05SectorEnv {
    u8 dry_fog_rgb[3];     /* 0x00 */
    u8 reserved_03;        /* 0x03: TODO */
    u8 alt_fog_rgb[3];     /* 0x04 */
    u8 alt_fog_alpha;      /* 0x07 */
    u32 dry_fog_near;      /* 0x08 */
    u32 alt_fog_near;      /* 0x0C */
    f32 dry_far_clip;      /* 0x10 */
    f32 dry_base_fov;      /* 0x14 */
    f32 alt_far_clip;      /* 0x18 */
    f32 alt_base_fov;      /* 0x1C */
    f32 default_depth;     /* 0x20 */
    f32 blend_duration;    /* 0x24 */
    u8 reserved_28[0x32U]; /* 0x28: TODO */
    u8 music_cue;          /* 0x5A */
    u8 reserved_5b[0x05U]; /* 0x5B: TODO */
    u16 track_id;          /* 0x60 */
} AiPart05SectorEnv;

STATIC_ASSERT(offsetof(AiPart05SectorEnv, alt_fog_rgb) == 0x04U,
              "AiPart05SectorEnv alt_fog_rgb mismatch");
STATIC_ASSERT(offsetof(AiPart05SectorEnv, dry_fog_near) == 0x08U,
              "AiPart05SectorEnv dry_fog_near mismatch");
STATIC_ASSERT(offsetof(AiPart05SectorEnv, alt_fog_near) == 0x0CU,
              "AiPart05SectorEnv alt_fog_near mismatch");
STATIC_ASSERT(offsetof(AiPart05SectorEnv, dry_far_clip) == 0x10U,
              "AiPart05SectorEnv dry_far_clip mismatch");
STATIC_ASSERT(offsetof(AiPart05SectorEnv, alt_base_fov) == 0x1CU,
              "AiPart05SectorEnv alt_base_fov mismatch");
STATIC_ASSERT(offsetof(AiPart05SectorEnv, blend_duration) == 0x24U,
              "AiPart05SectorEnv blend_duration mismatch");
STATIC_ASSERT(offsetof(AiPart05SectorEnv, music_cue) == 0x5AU,
              "AiPart05SectorEnv music_cue mismatch");
STATIC_ASSERT(offsetof(AiPart05SectorEnv, track_id) == 0x60U,
              "AiPart05SectorEnv track_id mismatch");

/* Intrusive player actor list node linked via gAnimState_0048. */
typedef struct AiPart05ActorNode {
    u8 reserved_00[0x150U];         /* 0x000: TODO */
    u32 flags_150;                  /* 0x150: bit 0x80/0x800 underwater/overlay flags */
    u8 reserved_154[0x420U];        /* 0x154: TODO */
    void *camera;                   /* 0x574: owned camera instance pointer */
    u8 reserved_578[0xACU];         /* 0x578: TODO */
    u32 flags_624;                  /* 0x624: bit 0x40 underwater wobble/env flag */
    u8 reserved_628[0x6E8U];        /* 0x628: TODO */
    struct AiPart05ActorNode *next; /* 0xD10: intrusive player list next pointer */
} AiPart05ActorNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AiPart05ActorNode, flags_150) == 0x150U,
              "AiPart05ActorNode flags_150 mismatch");
STATIC_ASSERT(offsetof(AiPart05ActorNode, camera) == 0x574U,
              "AiPart05ActorNode camera mismatch");
STATIC_ASSERT(offsetof(AiPart05ActorNode, flags_624) == 0x624U,
              "AiPart05ActorNode flags_624 mismatch");
STATIC_ASSERT(offsetof(AiPart05ActorNode, next) == 0xD10U,
              "AiPart05ActorNode next mismatch");
#endif

/* Camera viewport, fog blend, screen-tint envelope, and flash overlay state. */
typedef struct AiPart05CameraState {
    u8 reserved_00[0x58U];    /* 0x000: TODO */
    AiPart05SectorRef *sector;/* 0x058 */
    f32 zoom_blend;           /* 0x05C */
    u8 reserved_60[0x22CU];   /* 0x060: TODO */
    f32 viewport_w;           /* 0x28C */
    f32 viewport_h;           /* 0x290 */
    f32 viewport_x;           /* 0x294 */
    f32 viewport_y;           /* 0x298 */
    u8 reserved_29c[0x27CU];  /* 0x29C: TODO */
    s32 prev_env_id;          /* 0x518 */
    f32 env_blend_t;          /* 0x51C */
    u8 fog_rgba[4];           /* 0x520 */
    u8 prev_fog_rgba[4];      /* 0x524 */
    f32 far_clip;             /* 0x528 */
    f32 prev_far_clip;        /* 0x52C */
    f32 base_fov;             /* 0x530 */
    f32 prev_base_fov;        /* 0x534 */
    f32 tint_timer;           /* 0x538 */
    u32 fog_near;             /* 0x53C */
    u32 prev_fog_near;        /* 0x540 */
    s32 tint_phase;           /* 0x544 */
    u8 flash_alpha;           /* 0x548 */
    u8 flash_decay_rate;      /* 0x549 */
    u8 tint_target_alpha;     /* 0x54A */
    u8 tint_fade_in_dur;      /* 0x54B */
    u8 tint_hold_dur;         /* 0x54C */
    u8 tint_fade_out_dur;     /* 0x54D */
    u8 tint_rgba[4];          /* 0x54E */
} AiPart05CameraState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AiPart05CameraState, sector) == 0x058U,
              "AiPart05CameraState sector mismatch");
STATIC_ASSERT(offsetof(AiPart05CameraState, zoom_blend) == 0x05CU,
              "AiPart05CameraState zoom_blend mismatch");
STATIC_ASSERT(offsetof(AiPart05CameraState, viewport_w) == 0x28CU,
              "AiPart05CameraState viewport_w mismatch");
STATIC_ASSERT(offsetof(AiPart05CameraState, viewport_x) == 0x294U,
              "AiPart05CameraState viewport_x mismatch");
STATIC_ASSERT(offsetof(AiPart05CameraState, prev_env_id) == 0x518U,
              "AiPart05CameraState prev_env_id mismatch");
STATIC_ASSERT(offsetof(AiPart05CameraState, fog_rgba) == 0x520U,
              "AiPart05CameraState fog_rgba mismatch");
STATIC_ASSERT(offsetof(AiPart05CameraState, far_clip) == 0x528U,
              "AiPart05CameraState far_clip mismatch");
STATIC_ASSERT(offsetof(AiPart05CameraState, base_fov) == 0x530U,
              "AiPart05CameraState base_fov mismatch");
STATIC_ASSERT(offsetof(AiPart05CameraState, tint_timer) == 0x538U,
              "AiPart05CameraState tint_timer mismatch");
STATIC_ASSERT(offsetof(AiPart05CameraState, fog_near) == 0x53CU,
              "AiPart05CameraState fog_near mismatch");
STATIC_ASSERT(offsetof(AiPart05CameraState, tint_phase) == 0x544U,
              "AiPart05CameraState tint_phase mismatch");
STATIC_ASSERT(offsetof(AiPart05CameraState, flash_alpha) == 0x548U,
              "AiPart05CameraState flash_alpha mismatch");
STATIC_ASSERT(offsetof(AiPart05CameraState, tint_rgba) == 0x54EU,
              "AiPart05CameraState tint_rgba mismatch");
#endif

#endif /* AI_BEHAVIOR_PART05_H */
