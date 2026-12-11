#ifndef CAMERA_CORE_PART04_H
#define CAMERA_CORE_PART04_H

#include "common.h"
#include "types/swarm_structs.h"

/* 64-bit N64 RDP display list command entry. */
typedef struct CameraRdpCommand {
    u32 w0;
    u32 w1;
} CameraRdpCommand;

STATIC_ASSERT(sizeof(CameraRdpCommand) == 0x08U, "CameraRdpCommand size mismatch");

/* Camera mode jump-table entry stored in kCameraTable_0006. */
typedef void (*CameraModeEnterFn)(void *camera);

typedef struct CameraModeEntry {
    CameraModeEnterFn on_enter;
    u32 flags; /* TODO */
} CameraModeEntry;

/* World sector descriptor returned by WorldGrid_Update_0018. */
typedef struct CameraSector {
    u8 reserved_00[0x1CU]; /* TODO */
    s32 surface_type; /* TODO */
} CameraSector;

STATIC_ASSERT(offsetof(CameraSector, surface_type) == 0x1CU, "CameraSector surface_type offset mismatch");

/* Screen-space sprite node linked via gCameraState_0061. */
typedef struct CameraSpriteNode {
    u32 reserved_00; /* TODO */
    Vec3f pos;
    u8 reserved_10[0x3CU]; /* TODO */
    u32 visibility_mask;
    u8 reserved_50[0xB0U]; /* TODO */
    u32 *flags_ptr;
    u8 reserved_104[0x78U]; /* TODO */
    f32 alpha_raw;
    u8 reserved_180[0x58U]; /* TODO */
    struct CameraSpriteNode *next;
} CameraSpriteNode;

STATIC_ASSERT(offsetof(CameraSpriteNode, pos) == 0x04U, "CameraSpriteNode pos offset mismatch");
STATIC_ASSERT(offsetof(CameraSpriteNode, visibility_mask) == 0x4CU,
              "CameraSpriteNode visibility_mask offset mismatch");
STATIC_ASSERT(offsetof(CameraSpriteNode, flags_ptr) == 0x100U,
              "CameraSpriteNode flags_ptr offset mismatch");

/* Player/actor list entry linked from gAnimState_0048 and keyed by camera pointer/id. */
typedef struct CameraActorNode {
    u8 reserved_00[0x574U]; /* TODO */
    s32 camera_key;
    u8 reserved_578[0x798U]; /* TODO */
    struct CameraActorNode *next;
} CameraActorNode;

STATIC_ASSERT(offsetof(CameraActorNode, camera_key) == 0x574U,
              "CameraActorNode camera_key offset mismatch");
STATIC_ASSERT(offsetof(CameraActorNode, next) == 0xD10U, "CameraActorNode next offset mismatch");

/* Camera layer initialization block reset by Camera_Calc_0012. */
typedef struct CameraInitState {
    s32 active;
    s32 slot_04; /* TODO */
    s32 player_index;
    s32 slot_0c; /* TODO */
    s32 slot_10; /* TODO */
    s32 slot_14; /* TODO */
    s32 slot_18; /* TODO */
    s32 slot_1c; /* TODO */
    f32 slot_20; /* TODO */
    Vec3f origin;
    f32 scale;
    s32 slot_34; /* TODO */
    f32 slot_38; /* TODO */
    f32 default_angle_rad;
    s32 default_surface_id; /* TODO */
} CameraInitState;

STATIC_ASSERT(offsetof(CameraInitState, origin) == 0x24U, "CameraInitState origin offset mismatch");
STATIC_ASSERT(offsetof(CameraInitState, scale) == 0x30U, "CameraInitState scale offset mismatch");
STATIC_ASSERT(offsetof(CameraInitState, default_angle_rad) == 0x3CU,
              "CameraInitState default_angle_rad offset mismatch");
STATIC_ASSERT(offsetof(CameraInitState, default_surface_id) == 0x40U,
              "CameraInitState default_surface_id offset mismatch");

/* Primary camera instance state accessed across camera_core_part04 functions. */
typedef struct CameraInstance {
    s32 active;
    s32 slot_04; /* TODO */
    s32 player_index;
    s32 slot_0c; /* TODO */
    s32 slot_10; /* TODO */
    s16 mode_id;
    s16 slot_16; /* TODO */
    s32 mode_state;
    s16 mode_substate;
    s16 slot_1e; /* TODO */
    s32 mode_timer; /* TODO */
    s32 slot_24; /* TODO */
    s32 slot_28; /* TODO */
    s32 slot_2c; /* TODO */
    f32 slot_30; /* TODO */
    f32 slot_34; /* TODO */
    Vec3f pos;
    f32 height_offset;
    s32 slot_48; /* TODO */
    s32 slot_4c; /* TODO */
    s32 slot_50; /* TODO */
    s32 slot_54; /* TODO */
    CameraSector *sector;
    f32 underwater_timer; /* TODO */
    f32 slot_60; /* TODO */
    s32 ground_surface_id;
    u8 reserved_68[0x14U]; /* TODO */
    f32 near_clip;
    f32 slot_80; /* TODO */
    s32 slot_84; /* TODO */
    s32 slot_88; /* TODO */
    f32 pitch_limit_rad;
    f32 fov_y_rad;
    u8 reserved_94[0x08U]; /* TODO */
    s32 shake_flag_x; /* TODO */
    s32 shake_flag_y; /* TODO */
    s32 shake_flag_z; /* TODO */
    f32 shake_duration;
    s32 shake_mode_x; /* TODO */
    f32 shake_amp_x;
    u8 reserved_b4[0x0CU]; /* TODO */
    s32 shake_mode_y; /* TODO */
    f32 shake_amp_y;
    u8 reserved_c8[0x0CU]; /* TODO */
    s32 shake_mode_z; /* TODO */
    f32 shake_amp_z;
    u8 reserved_dc[0x18U]; /* TODO */
    s32 slot_f4; /* TODO */
    s32 slot_f8; /* TODO */
    s32 slot_fc; /* TODO */
    s32 slot_100; /* TODO */
    s32 slot_104; /* TODO */
    f32 scale_x;
    f32 scale_y;
    s32 slot_110; /* TODO */
    u8 reserved_114[0xBCU]; /* TODO */
    Matrix4f view_proj_mtx;
    u8 reserved_210[0x40U]; /* TODO */
    Vec3f world_pos;
    u8 reserved_25c[0x30U]; /* TODO */
    f32 viewport_w;
    f32 viewport_h;
    f32 viewport_x;
    f32 viewport_y;
    u8 reserved_29c[0x44U]; /* TODO */
    Vec4f frustum_planes[6];
    u8 reserved_340[0x1E0U]; /* TODO */
    u8 tint_r;
    u8 tint_g;
    u8 tint_b;
    u8 reserved_523[0x15U]; /* TODO */
    s32 flash_timer; /* TODO */
    u8 reserved_53c[0x08U]; /* TODO */
    s32 flash_state;
    s8 slot_548; /* TODO */
    s8 slot_549; /* TODO */
    s8 flash_target_alpha;
    s8 flash_fade_in_dur;
    s8 flash_hold_dur;
    s8 flash_fade_out_dur;
    u8 flash_rgba[4];
} CameraInstance;

STATIC_ASSERT(offsetof(CameraInstance, player_index) == 0x08U, "CameraInstance player_index offset mismatch");
STATIC_ASSERT(offsetof(CameraInstance, mode_id) == 0x14U, "CameraInstance mode_id offset mismatch");
STATIC_ASSERT(offsetof(CameraInstance, pos) == 0x38U, "CameraInstance pos offset mismatch");
STATIC_ASSERT(offsetof(CameraInstance, sector) == 0x58U, "CameraInstance sector offset mismatch");

#endif /* CAMERA_CORE_PART04_H */
