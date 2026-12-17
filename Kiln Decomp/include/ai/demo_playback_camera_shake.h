#ifndef AI_DEMO_PLAYBACK_CAMERA_SHAKE_H
#define AI_DEMO_PLAYBACK_CAMERA_SHAKE_H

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

/* Frame timing header overlaid on kCameraTable_0008. */
typedef struct DemoPlaybackCameraShakeTimingTable {
    u32 pad_00;   /* 0x00: unreferenced padding */
    f32 frame_dt; /* 0x04: per-frame time delta */
} DemoPlaybackCameraShakeTimingTable;

STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeTimingTable, frame_dt) == 0x04U,
              "DemoPlaybackCameraShakeTimingTable frame_dt mismatch");

/* Per-player controller input edge-tracking slot overlaid on gAiState_0037 (stride 0x218). */
typedef struct DemoPlaybackCameraShakeInputSlot {
    u32 prev_buttons;        /* 0x000 */
    u32 curr_buttons;        /* 0x004 */
    u32 pressed_buttons;     /* 0x008 */
    u32 released_buttons;    /* 0x00C: released button bitmask cleared during demo playback */
    u32 double_tap_buttons;  /* 0x010: double-tap button bitmask cleared during demo playback */
    u32 repeat_buttons;      /* 0x014: auto-repeat button bitmask cleared during demo playback */
    u8 pad_18[0x200U];  /* 0x18: unreferenced padding */
} DemoPlaybackCameraShakeInputSlot;

STATIC_ASSERT(sizeof(DemoPlaybackCameraShakeInputSlot) == 0x218U, "DemoPlaybackCameraShakeInputSlot size mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeInputSlot, curr_buttons) == 0x04U,
              "DemoPlaybackCameraShakeInputSlot curr_buttons mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeInputSlot, pressed_buttons) == 0x08U,
              "DemoPlaybackCameraShakeInputSlot pressed_buttons mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeInputSlot, repeat_buttons) == 0x14U,
              "DemoPlaybackCameraShakeInputSlot repeat_buttons mismatch");

typedef void (*AiPart05StreamStepFn)(void *stream);
typedef s32 (*AiPart05StreamReadFn)(void *stream);

/* Bitstream decoder channel embedded inside gSubsystemStatus (0x20 bytes on N64). */
typedef struct DemoPlaybackCameraShakeBitStream {
    s32 value;
    const void *data;
    u32 bit_pos;
    s32 timer;
    s32 channel_id;
    AiPart05StreamStepFn on_step;
    s32 pad_18; /* 0x18: unreferenced padding */
    AiPart05StreamReadFn on_read;
} DemoPlaybackCameraShakeBitStream;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(DemoPlaybackCameraShakeBitStream) == 0x20U, "DemoPlaybackCameraShakeBitStream size mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeBitStream, timer) == 0x0CU,
              "DemoPlaybackCameraShakeBitStream timer mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeBitStream, on_step) == 0x14U,
              "DemoPlaybackCameraShakeBitStream on_step mismatch");
#endif

/* Recorded demo/camera playback state overlaid onto gSubsystemStatus. */
typedef struct DemoPlaybackCameraShakePlaybackState {
    u32 header_word;
    u32 primary_active;
    u32 secondary_active;
    s32 first_frame_flag;
    s32 finished_flag;
    DemoPlaybackCameraShakeBitStream button_streams[AI_PART05_MAX_PLAYERS];
    DemoPlaybackCameraShakeBitStream stick_x_streams[AI_PART05_MAX_PLAYERS];
    DemoPlaybackCameraShakeBitStream stick_y_streams[AI_PART05_MAX_PLAYERS];
    DemoPlaybackCameraShakeBitStream timing_stream;
    u32 active_value;
} DemoPlaybackCameraShakePlaybackState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakePlaybackState, first_frame_flag) == 0x0CU,
              "DemoPlaybackCameraShakePlaybackState first_frame_flag mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakePlaybackState, finished_flag) == 0x10U,
              "DemoPlaybackCameraShakePlaybackState finished_flag mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakePlaybackState, timing_stream) == 0x194U,
              "DemoPlaybackCameraShakePlaybackState timing_stream mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakePlaybackState, active_value) == 0x1B4U,
              "DemoPlaybackCameraShakePlaybackState active_value mismatch");
#endif

/* Small state header initialized by Ai_Get_0049. */
typedef struct DemoPlaybackCameraShakeInitConfig {
    s32 mode_00;        /* 0x00: render/material mode cleared to 0 */
    s32 flags_04;       /* 0x04: render/material flags initialized to 1 */
    u32 pad_08;    /* 0x08: unreferenced padding */
    s16 init_state_0c;  /* 0x0C: halfword state cleared to 0 */
    u8 active_0e;       /* 0x0E: active sub-mode byte cleared to 0 */
    u8 pad_0f[3];  /* 0x0F: unreferenced padding */
    s8 variant_12;      /* 0x12: variant byte initialized to -1 */
    u8 pad_13;     /* 0x13: unreferenced padding */
} DemoPlaybackCameraShakeInitConfig;

STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeInitConfig, flags_04) == 0x04U,
              "DemoPlaybackCameraShakeInitConfig flags_04 mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeInitConfig, init_state_0c) == 0x0CU,
              "DemoPlaybackCameraShakeInitConfig init_state_0c mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeInitConfig, active_0e) == 0x0EU,
              "DemoPlaybackCameraShakeInitConfig active_0e mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeInitConfig, variant_12) == 0x12U,
              "DemoPlaybackCameraShakeInitConfig variant_12 mismatch");

/* Single-axis camera shake oscillator/jitter state (0x14 bytes). */
typedef struct DemoPlaybackCameraShakeShakeAxis {
    s32 mode;        /* 0x00: 0 = random jitter, 1 = sine wave */
    f32 target_amp;  /* 0x04 */
    f32 peak_amp;    /* 0x08 */
    f32 current_amp; /* 0x0C */
    f32 phase_deg;   /* 0x10 */
} DemoPlaybackCameraShakeShakeAxis;

STATIC_ASSERT(sizeof(DemoPlaybackCameraShakeShakeAxis) == 0x14U, "DemoPlaybackCameraShakeShakeAxis size mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeShakeAxis, phase_deg) == 0x10U,
              "DemoPlaybackCameraShakeShakeAxis phase_deg mismatch");

/* Positional 3-axis camera shake source evaluated by Ai_Update_0051. */
typedef struct DemoPlaybackCameraShakeShakeSource {
    u32 pad_00;                       /* 0x00: unreferenced padding */
    struct DemoPlaybackCameraShakeShakeSource *next; /* 0x04 */
    Vec3f origin;                     /* 0x08 */
    f32 radius;                       /* 0x14 */
    DemoPlaybackCameraShakeShakeAxis axes[3];        /* 0x18: X, Y, Z shake axes */
} DemoPlaybackCameraShakeShakeSource;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeShakeSource, origin) == 0x08U,
              "DemoPlaybackCameraShakeShakeSource origin mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeShakeSource, radius) == 0x14U,
              "DemoPlaybackCameraShakeShakeSource radius mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeShakeSource, axes) == 0x18U,
              "DemoPlaybackCameraShakeShakeSource axes mismatch");
#endif

/* Entity descriptor header carrying actor category ID at offset 0x00. */
typedef struct DemoPlaybackCameraShakeEntityDescriptor {
    s32 category; /* 0x00 */
} DemoPlaybackCameraShakeEntityDescriptor;

/* Active scene entity inspected for combat-music escalation. */
typedef struct DemoPlaybackCameraShakeSceneEntity {
    u8 pad_00[0x14U];                /* 0x00: unreferenced padding */
    DemoPlaybackCameraShakeEntityDescriptor *descriptor; /* 0x014 */
    u8 pad_18[0x16FU];               /* 0x18: unreferenced padding */
    s8 alert_state_187;                   /* 0x187: 1 when alert/engaging */
} DemoPlaybackCameraShakeSceneEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeSceneEntity, descriptor) == 0x14U,
              "DemoPlaybackCameraShakeSceneEntity descriptor mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeSceneEntity, alert_state_187) == 0x187U,
              "DemoPlaybackCameraShakeSceneEntity alert_state_187 mismatch");
#endif

/* Active entity array view inside gSceneRegistry. */
typedef struct DemoPlaybackCameraShakeSceneRegistry {
    u8 pad_00[0xBF8U];                                       /* 0x00: unreferenced padding */
    DemoPlaybackCameraShakeSceneEntity *active_entities[AI_PART05_MAX_SCENE_ENTITIES]; /* 0xBF8 */
    s32 active_entity_count;                                      /* 0xDF8 */
} DemoPlaybackCameraShakeSceneRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeSceneRegistry, active_entities) == 0xBF8U,
              "DemoPlaybackCameraShakeSceneRegistry active_entities mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeSceneRegistry, active_entity_count) == 0xDF8U,
              "DemoPlaybackCameraShakeSceneRegistry active_entity_count mismatch");
#endif

/* Sector reference header stored in camera->sector. */
typedef struct DemoPlaybackCameraShakeSectorRef {
    u16 env_id; /* 0x00 */
} DemoPlaybackCameraShakeSectorRef;

/* Sector environment & audio parameters returned by RenderSet_Update_0012. */
typedef struct DemoPlaybackCameraShakeSectorEnv {
    u8 dry_fog_rgb[3];     /* 0x00 */
    u8 pad_03;        /* 0x03: unreferenced padding */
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
    u8 pad_28[0x32U]; /* 0x28: unreferenced padding */
    u8 music_cue;          /* 0x5A */
    u8 pad_5b[0x05U]; /* 0x5B: unreferenced padding */
    u16 track_id;          /* 0x60 */
} DemoPlaybackCameraShakeSectorEnv;

STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeSectorEnv, alt_fog_rgb) == 0x04U,
              "DemoPlaybackCameraShakeSectorEnv alt_fog_rgb mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeSectorEnv, dry_fog_near) == 0x08U,
              "DemoPlaybackCameraShakeSectorEnv dry_fog_near mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeSectorEnv, alt_fog_near) == 0x0CU,
              "DemoPlaybackCameraShakeSectorEnv alt_fog_near mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeSectorEnv, dry_far_clip) == 0x10U,
              "DemoPlaybackCameraShakeSectorEnv dry_far_clip mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeSectorEnv, alt_base_fov) == 0x1CU,
              "DemoPlaybackCameraShakeSectorEnv alt_base_fov mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeSectorEnv, blend_duration) == 0x24U,
              "DemoPlaybackCameraShakeSectorEnv blend_duration mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeSectorEnv, music_cue) == 0x5AU,
              "DemoPlaybackCameraShakeSectorEnv music_cue mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeSectorEnv, track_id) == 0x60U,
              "DemoPlaybackCameraShakeSectorEnv track_id mismatch");

/* Intrusive player actor list node linked via gAnimState_0048. */
typedef struct DemoPlaybackCameraShakeActorNode {
    u8 pad_00[0x150U];         /* 0x00: unreferenced padding */
    u32 flags_150;                  /* 0x150: bit 0x80/0x800 underwater/overlay flags */
    u8 pad_154[0x420U];        /* 0x154: unreferenced padding */
    void *camera;                   /* 0x574: owned camera instance pointer */
    u8 pad_578[0xACU];         /* 0x578: unreferenced padding */
    u32 flags_624;                  /* 0x624: bit 0x40 underwater wobble/env flag */
    u8 pad_628[0x6E8U];        /* 0x628: unreferenced padding */
    struct DemoPlaybackCameraShakeActorNode *next; /* 0xD10: intrusive player list next pointer */
} DemoPlaybackCameraShakeActorNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeActorNode, flags_150) == 0x150U,
              "DemoPlaybackCameraShakeActorNode flags_150 mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeActorNode, camera) == 0x574U,
              "DemoPlaybackCameraShakeActorNode camera mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeActorNode, flags_624) == 0x624U,
              "DemoPlaybackCameraShakeActorNode flags_624 mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeActorNode, next) == 0xD10U,
              "DemoPlaybackCameraShakeActorNode next mismatch");
#endif

/* Camera viewport, fog blend, screen-tint envelope, and flash overlay state. */
typedef struct DemoPlaybackCameraShakeCameraState {
    u8 pad_00[0x58U];    /* 0x00: unreferenced padding */
    DemoPlaybackCameraShakeSectorRef *sector;/* 0x058 */
    f32 zoom_blend;           /* 0x05C */
    u8 pad_60[0x22CU];   /* 0x60: unreferenced padding */
    f32 viewport_w;           /* 0x28C */
    f32 viewport_h;           /* 0x290 */
    f32 viewport_x;           /* 0x294 */
    f32 viewport_y;           /* 0x298 */
    u8 pad_29c[0x27CU];  /* 0x29C: unreferenced padding */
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
} DemoPlaybackCameraShakeCameraState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, sector) == 0x058U,
              "DemoPlaybackCameraShakeCameraState sector mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, zoom_blend) == 0x05CU,
              "DemoPlaybackCameraShakeCameraState zoom_blend mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, viewport_w) == 0x28CU,
              "DemoPlaybackCameraShakeCameraState viewport_w mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, viewport_x) == 0x294U,
              "DemoPlaybackCameraShakeCameraState viewport_x mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, prev_env_id) == 0x518U,
              "DemoPlaybackCameraShakeCameraState prev_env_id mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, fog_rgba) == 0x520U,
              "DemoPlaybackCameraShakeCameraState fog_rgba mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, far_clip) == 0x528U,
              "DemoPlaybackCameraShakeCameraState far_clip mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, base_fov) == 0x530U,
              "DemoPlaybackCameraShakeCameraState base_fov mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, tint_timer) == 0x538U,
              "DemoPlaybackCameraShakeCameraState tint_timer mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, fog_near) == 0x53CU,
              "DemoPlaybackCameraShakeCameraState fog_near mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, tint_phase) == 0x544U,
              "DemoPlaybackCameraShakeCameraState tint_phase mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, flash_alpha) == 0x548U,
              "DemoPlaybackCameraShakeCameraState flash_alpha mismatch");
STATIC_ASSERT(offsetof(DemoPlaybackCameraShakeCameraState, tint_rgba) == 0x54EU,
              "DemoPlaybackCameraShakeCameraState tint_rgba mismatch");
#endif

#endif /* AI_DEMO_PLAYBACK_CAMERA_SHAKE_H */
