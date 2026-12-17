#ifndef CAMERA_CAMERA_PROJECTION_FRUSTUM_H
#define CAMERA_CAMERA_PROJECTION_FRUSTUM_H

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
    u32 flags; /* 0x04: camera mode flags in kCameraTable_0006 */
} CameraModeEntry;

/* World sector descriptor returned by WorldGrid_Update_0018. */
typedef struct CameraSector {
    u8 pad_00[0x1CU]; /* 0x00: unreferenced padding */
    s32 surface_type; /* 0x1C: floor surface type ID assigned to camera->ground_surface_id */
} CameraSector;

STATIC_ASSERT(offsetof(CameraSector, surface_type) == 0x1CU, "CameraSector surface_type offset mismatch");

/* Screen-space sprite node linked via gCameraState_0061. */
typedef struct CameraSpriteNode {
    u32 pad_00; /* 0x00: unreferenced padding */
    Vec3f pos;
    u8 pad_10[0x3CU]; /* 0x10: unreferenced padding */
    u32 visibility_mask;
    u8 pad_50[0xB0U]; /* 0x50: unreferenced padding */
    u32 *flags_ptr;
    u8 pad_104[0x78U]; /* 0x104: unreferenced padding */
    f32 alpha_raw;
    u8 pad_180[0x58U]; /* 0x180: unreferenced padding */
    struct CameraSpriteNode *next;
} CameraSpriteNode;

STATIC_ASSERT(offsetof(CameraSpriteNode, pos) == 0x04U, "CameraSpriteNode pos offset mismatch");
STATIC_ASSERT(offsetof(CameraSpriteNode, visibility_mask) == 0x4CU,
              "CameraSpriteNode visibility_mask offset mismatch");
STATIC_ASSERT(offsetof(CameraSpriteNode, flags_ptr) == 0x100U,
              "CameraSpriteNode flags_ptr offset mismatch");

/* Player/actor list entry linked from gAnimState_0048 and keyed by camera pointer/id. */
typedef struct CameraActorNode {
    u8 pad_00[0x574U]; /* 0x00: unreferenced padding */
    s32 camera_key;
    u8 pad_578[0x798U]; /* 0x578: unreferenced padding */
    struct CameraActorNode *next;
} CameraActorNode;

STATIC_ASSERT(offsetof(CameraActorNode, camera_key) == 0x574U,
              "CameraActorNode camera_key offset mismatch");
STATIC_ASSERT(offsetof(CameraActorNode, next) == 0xD10U, "CameraActorNode next offset mismatch");

/* Camera layer initialization block reset by Camera_Calc_0012. */
typedef struct CameraInitState {
    s32 active;
    s32 yaw_bits;           /* 0x04: initial yaw angle bit pattern (CameraInstance + 0x28), cleared to 0 */
    s32 player_index;
    s32 yaw_offset_bits;    /* 0x0C: initial yaw offset bit pattern (CameraInstance + 0x30), cleared to 0 */
    s32 roll_bits;          /* 0x10: initial roll angle bit pattern (CameraInstance + 0x34), cleared to 0 */
    s32 pos_x_bits;         /* 0x14: initial pos.x bit pattern (CameraInstance + 0x38), cleared to 0 */
    s32 pos_y_bits;         /* 0x18: initial pos.y bit pattern (CameraInstance + 0x3C), cleared to 0 */
    s32 pos_z_bits;         /* 0x1C: initial pos.z bit pattern (CameraInstance + 0x40), cleared to 0 */
    f32 eye_height;         /* 0x20: initial eye height offset (CameraInstance + 0x44), cleared to 0.0f */
    Vec3f origin;
    f32 scale;
    s32 sector_addr;        /* 0x34: initial sector address (CameraInstance + 0x58), cleared to 0 */
    f32 zoom_blend;         /* 0x38: initial zoom/underwater blend (CameraInstance + 0x5C), cleared to 0.0f */
    f32 default_angle_rad;
    s32 default_surface_id; /* 0x40: default ground surface ID loaded from kWorldTable_0028 */
} CameraInitState;

STATIC_ASSERT(offsetof(CameraInitState, origin) == 0x24U, "CameraInitState origin offset mismatch");
STATIC_ASSERT(offsetof(CameraInitState, scale) == 0x30U, "CameraInitState scale offset mismatch");
STATIC_ASSERT(offsetof(CameraInitState, default_angle_rad) == 0x3CU,
              "CameraInitState default_angle_rad offset mismatch");
STATIC_ASSERT(offsetof(CameraInitState, default_surface_id) == 0x40U,
              "CameraInitState default_surface_id offset mismatch");

/* Primary camera instance state accessed across camera_projection_frustum functions. */
typedef struct CameraInstance {
    s32 active;
    s32 next_addr;          /* 0x04: intrusive next link in camera list */
    s32 player_index;
    s32 pad_0c;             /* 0x0C: unreferenced padding */
    s32 pad_10;             /* 0x10: unreferenced padding */
    s16 mode_id;
    s16 pad_16; /* 0x16: unreferenced padding */
    s32 mode_state;
    s16 mode_substate;
    s16 pad_1e; /* 0x1E: unreferenced padding */
    s32 mode_timer;         /* 0x20: mode elapsed timer cleared on mode transition */
    s32 wobble_disabled;    /* 0x24: non-zero suppresses underwater wobble and enables orbit view */
    s32 yaw_bits;           /* 0x28: camera yaw angle bit pattern */
    s32 pitch_bits;         /* 0x2C: camera pitch angle bit pattern */
    f32 yaw_offset;         /* 0x30: camera yaw offset in radians */
    f32 roll;               /* 0x34: camera roll angle in radians */
    Vec3f pos;
    f32 height_offset;
    s32 extra_quat_x_bits;  /* 0x48: extra orientation quaternion X bit pattern */
    s32 extra_quat_y_bits;  /* 0x4C: extra orientation quaternion Y bit pattern */
    s32 extra_quat_z_bits;  /* 0x50: extra orientation quaternion Z bit pattern */
    s32 extra_quat_w_bits;  /* 0x54: extra orientation quaternion W bit pattern */
    CameraSector *sector;
    f32 underwater_timer;   /* 0x5C: underwater/zoom blend timer (suppresses floor surface when > 0) */
    f32 zoom_fov;           /* 0x60: target zoom FOV in degrees */
    s32 ground_surface_id;
    u8 pad_68[0x14U]; /* 0x68: unreferenced padding */
    f32 near_clip;
    f32 wobble_amp_y;       /* 0x80: Y-axis wobble amplitude */
    s32 wobble_phase_x;     /* 0x84: X-axis wobble phase bit pattern, cleared to 0 */
    s32 wobble_phase_y;     /* 0x88: Y-axis wobble phase bit pattern, cleared to 0 */
    f32 pitch_limit_rad;
    f32 fov_y_rad;
    u8 pad_94[0x08U]; /* 0x94: unreferenced padding */
    s32 shake_origin_x_bits;/* 0x9C: 32-bit float bit pattern of shake origin X */
    s32 shake_origin_y_bits;/* 0xA0: 32-bit float bit pattern of shake origin Y */
    s32 shake_origin_z_bits;/* 0xA4: 32-bit float bit pattern of shake origin Z */
    f32 shake_duration;
    s32 shake_mode_x;       /* 0xAC: X-axis shake oscillator mode (0=random, 1=sine) */
    f32 shake_amp_x;
    u8 pad_b4[0x0CU]; /* 0xB4: unreferenced padding */
    s32 shake_mode_y;       /* 0xC0: Y-axis shake oscillator mode (0=random, 1=sine) */
    f32 shake_amp_y;
    u8 pad_c8[0x0CU]; /* 0xC8: unreferenced padding */
    s32 shake_mode_z;       /* 0xD4: Z-axis shake oscillator mode (0=random, 1=sine) */
    f32 shake_amp_z;
    u8 pad_dc[0x18U]; /* 0xDC: unreferenced padding */
    s32 cam_param_f4;       /* 0xF4: cleared to 0 in Camera_Calc_0025; set to 1 or 2 in Camera_Get_0027/0028 */
    s32 cam_param_f8;       /* 0xF8: cleared to 0 in Camera_Calc_0025 and Camera_Get_0027/0028 */
    s32 cam_param_fc;       /* 0xFC: cleared to 0 in Camera_Calc_0025 */
    s32 cam_param_100;      /* 0x100: cleared to 0 in Camera_Calc_0025 */
    s32 cam_param_104;      /* 0x104: cleared to 0 in Camera_Calc_0025 */
    f32 scale_x;
    f32 scale_y;
    s32 cam_param_110;      /* 0x110: cleared to 0 in Camera_Calc_0025 */
    u8 pad_114[0xBCU]; /* 0x114: unreferenced padding */
    Matrix4f view_proj_mtx;
    u8 pad_210[0x40U]; /* 0x210: unreferenced padding */
    Vec3f world_pos;
    u8 pad_25c[0x30U]; /* 0x25C: unreferenced padding */
    f32 viewport_w;
    f32 viewport_h;
    f32 viewport_x;
    f32 viewport_y;
    u8 pad_29c[0x44U]; /* 0x29C: unreferenced padding */
    Vec4f frustum_planes[6];
    u8 pad_340[0x1E0U]; /* 0x340: unreferenced padding */
    u8 tint_r;
    u8 tint_g;
    u8 tint_b;
    u8 pad_523[0x15U]; /* 0x523: unreferenced padding */
    s32 flash_timer;        /* 0x538: screen flash/tint elapsed timer cleared on flash start */
    u8 pad_53c[0x08U]; /* 0x53C: unreferenced padding */
    s32 flash_state;
    s8 flash_alpha;         /* 0x548: flash overlay alpha intensity */
    s8 flash_decay_rate;    /* 0x549: flash overlay alpha decay rate */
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

#endif /* CAMERA_CAMERA_PROJECTION_FRUSTUM_H */
