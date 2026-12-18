#ifndef CAMERA_SHAKE_RENDER_SCISSOR_H
#define CAMERA_SHAKE_RENDER_SCISSOR_H

#include "common.h"
#include "types/swarm_structs.h"

#define CAMERA_SHAKE_FLAG_WATER_TREMOR 0x00010000U
#define CAMERA_SHAKE_ROT_ACTIVE_VAL    0.5f
#define CAMERA_SHAKE_Y_ACTIVE_VAL      0.25f
#define CAMERA_SHAKE_LEVEL_ROT_SCALE   0.1
#define CAMERA_SHAKE_LEVEL_Y_SCALE     0.05
#define CAMERA_SHAKE_ROT_SMOOTH        0.2
#define CAMERA_SHAKE_Y_SMOOTH          0.1
#define CAMERA_DEG_TO_RAD              0.01745329424738884f
#define CAMERA_SHAKE_Y_RANGE_SCALE     10.239999771118164f

#define CAMERA_PROF_EMA_KEEP           0.9700000286102295f
#define CAMERA_PROF_EMA_NEW            0.029999999329447746f
#define CAMERA_COP0_TICKS_NUM          64ULL
#define CAMERA_COP0_TICKS_DEN          3000ULL

#define CAMERA_WORLD_MODE_PLAY         0xC
#define CAMERA_WORLD_FLAG_SCISSOR_BARS 0x0100U
#define CAMERA_BOOT_MODE_OVERLAY       0x16

#define CAMERA_RDP_PIPESYNC            0xE7000000U
#define CAMERA_RDP_SETOTHERMODE_H      0xE3000A01U
#define CAMERA_RDP_SETBLENDCOLOR       0xF9000000U
#define CAMERA_RDP_SETPRIMDEPTH        0xEE000000U
#define CAMERA_RDP_SETOTHERMODE_L      0xE2001D00U
#define CAMERA_RDP_FILLRECT            0xF6000000U

#define CAMERA_RECT_STEP               16.0f
#define CAMERA_RECT_ACTIVITY_TIMER     30.0f

/* 32-bit integer view over byte-typed global state arrays. */
typedef struct CameraIntSlot {
    s32 value;
} CameraIntSlot;

STATIC_ASSERT(sizeof(CameraIntSlot) == 0x04U, "CameraIntSlot size mismatch");

/* 32-bit unsigned flags view over byte-typed global state arrays. */
typedef struct CameraUIntSlot {
    u32 value;
} CameraUIntSlot;

STATIC_ASSERT(sizeof(CameraUIntSlot) == 0x04U, "CameraUIntSlot size mismatch");

/* 64-bit N64 RDP display list command entry. */
typedef struct CameraRdpCommand {
    u32 w0;
    u32 w1;
} CameraRdpCommand;

STATIC_ASSERT(sizeof(CameraRdpCommand) == 0x08U, "CameraRdpCommand size mismatch");

/* Scene sector entry returned by RenderSet_Update_0012. */
typedef struct CameraSceneSectorInfo {
    u8 pad_00[0x44U]; /* 0x00: unreferenced padding */
    u32 flags_44;          /* 0x44 */
} CameraSceneSectorInfo;

STATIC_ASSERT(offsetof(CameraSceneSectorInfo, flags_44) == 0x44U,
              "CameraSceneSectorInfo flags_44 mismatch");

/* Per-pass COP0 Count profiling accumulator (0x30 bytes). */
typedef struct CameraProfileTimer {
    s32 active;          /* 0x00 */
    u32 start_count;     /* 0x04 */
    u32 pad_08[2];  /* 0x08: unreferenced padding */
    s32 last_frame_tag;  /* 0x10 */
    s32 prev_call_count; /* 0x14 */
    s32 call_count;      /* 0x18 */
    u32 pad_1c;     /* 0x1C: unreferenced padding */
    f32 prev_accum_us;   /* 0x20 */
    f32 accum_us;        /* 0x24 */
    f32 smoothed_avg_us; /* 0x28 */
    u32 pad_2c;     /* 0x2C: unreferenced padding */
} CameraProfileTimer;

STATIC_ASSERT(sizeof(CameraProfileTimer) == 0x30U, "CameraProfileTimer size mismatch");
STATIC_ASSERT(offsetof(CameraProfileTimer, start_count) == 0x04U,
              "CameraProfileTimer start_count mismatch");
STATIC_ASSERT(offsetof(CameraProfileTimer, last_frame_tag) == 0x10U,
              "CameraProfileTimer last_frame_tag mismatch");
STATIC_ASSERT(offsetof(CameraProfileTimer, call_count) == 0x18U,
              "CameraProfileTimer call_count mismatch");
STATIC_ASSERT(offsetof(CameraProfileTimer, accum_us) == 0x24U,
              "CameraProfileTimer accum_us mismatch");
STATIC_ASSERT(offsetof(CameraProfileTimer, smoothed_avg_us) == 0x28U,
              "CameraProfileTimer smoothed_avg_us mismatch");

/* Opaque animation list context embedded at offset 0x9250 of CameraLevelContext. */
typedef struct CameraAnimContext {
    u32 pad_00; /* 0x00: unreferenced padding */
} CameraAnimContext;

/* Level/world render context passed into Camera_Update_0002. */
typedef struct CameraLevelContext {
    u8 pad_00[0x9250U];    /* 0x00: unreferenced padding */
    CameraAnimContext anim_ctx; /* 0x9250 */
} CameraLevelContext;

STATIC_ASSERT(offsetof(CameraLevelContext, anim_ctx) == 0x9250U,
              "CameraLevelContext anim_ctx mismatch");

/* Opaque effect manager sub-object embedded at offset 0x5F0 of CameraCoreInstance. */
typedef struct CameraEffectManager {
    u32 pad_00; /* 0x00: unreferenced padding */
} CameraEffectManager;

/* Opaque sector header passed to RenderSet_Update_0012. */
typedef struct CameraSectorRef {
    u16 sector_id; /* 0x00 */
} CameraSectorRef;

/* Camera instance state used by shake, pass dispatch, and viewport scissor stepping. */
typedef struct CameraCoreInstance {
    u8 pad_00[0x58U];              /* 0x00: unreferenced padding */
    u32 sector_addr;                    /* 0x58 */
    u8 pad_5c[0x8CU];              /* 0x5C: unreferenced padding */
    f32 shake_rot_amp;                  /* 0xE8 */
    f32 shake_y_amp;                    /* 0xEC */
    s32 shake_level;                    /* 0xF0 */
    u8 pad_f4[0x198U];             /* 0xF4: unreferenced padding */
    f32 viewport_w;                     /* 0x28C */
    f32 viewport_h;                     /* 0x290 */
    f32 viewport_x;                     /* 0x294 */
    f32 viewport_y;                     /* 0x298 */
    u8 pad_29c[0x354U];            /* 0x29C: unreferenced padding */
    CameraEffectManager effect_manager; /* 0x5F0 */
} CameraCoreInstance;

STATIC_ASSERT(offsetof(CameraCoreInstance, sector_addr) == 0x58U,
              "CameraCoreInstance sector_addr mismatch");
STATIC_ASSERT(offsetof(CameraCoreInstance, shake_rot_amp) == 0xE8U,
              "CameraCoreInstance shake_rot_amp mismatch");
STATIC_ASSERT(offsetof(CameraCoreInstance, shake_y_amp) == 0xECU,
              "CameraCoreInstance shake_y_amp mismatch");
STATIC_ASSERT(offsetof(CameraCoreInstance, shake_level) == 0xF0U,
              "CameraCoreInstance shake_level mismatch");
STATIC_ASSERT(offsetof(CameraCoreInstance, viewport_w) == 0x28CU,
              "CameraCoreInstance viewport_w mismatch");
STATIC_ASSERT(offsetof(CameraCoreInstance, viewport_y) == 0x298U,
              "CameraCoreInstance viewport_y mismatch");
STATIC_ASSERT(offsetof(CameraCoreInstance, effect_manager) == 0x5F0U,
              "CameraCoreInstance effect_manager mismatch");

#endif /* CAMERA_SHAKE_RENDER_SCISSOR_H */
