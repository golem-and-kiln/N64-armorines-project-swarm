#ifndef AI_CAMERA_POSE_PROJECTION_H
#define AI_CAMERA_POSE_PROJECTION_H

#include "common.h"
#include "types/swarm_structs.h"

#define AI_CAM_ACTOR_WOBBLE_FLAG       0x00000040U
#define AI_CAM_PLAYER_PAL_MASK         0x00FF00FFU
#define AI_CAM_PLAYER_PAL_VALUE        0x00020000U
#define AI_CAM_WORLD_MODE_ROTATE_LIGHT 3
#define AI_CAM_FRUSTUM_VERTEX_COUNT    5

#define AI_CAM_PI_RADIANS              3.1415927410125732f
#define AI_CAM_DEG_TO_RAD              0.01745329424738884f
#define AI_CAM_RAD_TO_DEG              57.2957763671875f
#define AI_CAM_FOV_TAN_SCALE           1.279279351234436f
#define AI_CAM_FOV_WIDE_THRESHOLD      90.0f
#define AI_CAM_FOV_SUPPLEMENT_DEG      180.0f
#define AI_CAM_FOV_PAL_SCALE           1.2000000476837158f
#define AI_CAM_NEAR_CLIP               16.0f
#define AI_CAM_AUX_FOV_DEG             47.5f
#define AI_CAM_AUX_FAR_CLIP            7168.0f

#define AI_CAM_WOBBLE_BASE_X           0.8
#define AI_CAM_WOBBLE_BASE_Y           0.9
#define AI_CAM_WOBBLE_SPEED_SCALE      2.5
#define AI_CAM_WOBBLE_AMP_TARGET_X     0.1f
#define AI_CAM_WOBBLE_AMP_TARGET_Y     0.05f
#define AI_CAM_WOBBLE_AMP_STEP         0.5f
#define AI_CAM_WOBBLE_RATE_FAST_X      0.10471976548433304f
#define AI_CAM_WOBBLE_RATE_SLOW_X      0.06981317698955536f
#define AI_CAM_WOBBLE_RATE_FAST_Y      0.0872664749622345f
#define AI_CAM_WOBBLE_RATE_SLOW_Y      0.03490658849477768f
#define AI_CAM_WOBBLE_RATE_STEP        0.1666666716337204f

#define AI_CAM_ZOOM_SCALE_WEIGHT       0.95
#define AI_CAM_LIGHT_ROT_RATE_X        0.010908308904618025
#define AI_CAM_LIGHT_ROT_RATE_Y        0.00872664712369442
#define AI_CAM_LOOKAT_SCALE            128.0f
#define AI_CAM_LOOKAT_MAX              127.0f
#define AI_CAM_LOOKAT_Y_COLOR_GREEN    0x80U

#define AI_CAM_CULL_RADIUS_EXTRA       0.125f
#define AI_CAM_CULL_Y_SCALE            1.5
#define AI_CAM_SURFACE_CLEARANCE_SCALE 0.09765625f
#define AI_CAM_SURFACE_CLEARANCE_MAX   11.0f
#define AI_CAM_SURFACE_CLEARANCE_MIN   5.0f

/* Bit-exact float/s32 reinterpretation for MIPS O32 integer-register float args. */
typedef union AiCameraFloatBits {
    s32 bits;
    f32 value;
} AiCameraFloatBits;

STATIC_ASSERT(sizeof(AiCameraFloatBits) == 0x04U, "AiCameraFloatBits size mismatch");

/* Signed 32-bit scalar slot for word globals declared as byte arrays. */
typedef struct AiCameraIntSlot {
    s32 value;
} AiCameraIntSlot;

STATIC_ASSERT(sizeof(AiCameraIntSlot) == 0x04U, "AiCameraIntSlot size mismatch");

/* Frame timing block stored in kCameraTable_0008. */
typedef struct AiCameraTimingTable {
    u32 pad_00;  /* 0x00: unreferenced padding */
    f32 frame_dt; /* 0x04: per-frame time delta */
} AiCameraTimingTable;

STATIC_ASSERT(offsetof(AiCameraTimingTable, frame_dt) == 0x04U,
              "AiCameraTimingTable frame_dt mismatch");

/* Camera mode dispatch table entry stored in kAiTable_0015. */
typedef void (*AiCameraModeUpdateFn)(void *camera);

typedef struct AiCameraModeEntry {
    AiCameraModeUpdateFn on_update; /* 0x00 */
    u32 flags;                      /* 0x04: unused camera mode flags */
} AiCameraModeEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(AiCameraModeEntry) == 0x08U, "AiCameraModeEntry size mismatch");
#endif

/* Intrusive global camera shake node linked via gCameraState_0062. */
typedef struct AiCameraShakeNode {
    u32 pad_00;                    /* 0x00: unreferenced padding */
    struct AiCameraShakeNode *next; /* 0x04 */
} AiCameraShakeNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AiCameraShakeNode, next) == 0x04U,
              "AiCameraShakeNode next mismatch");
#endif

/* World grid sector descriptor returned by WorldGrid_Update_0018. */
typedef struct AiCameraSector {
    u8 pad_00[0x1CU]; /* 0x00: unreferenced padding */
    s32 surface_type;      /* 0x1C */
} AiCameraSector;

STATIC_ASSERT(offsetof(AiCameraSector, surface_type) == 0x1CU,
              "AiCameraSector surface_type mismatch");

/* Player actor list node linked via gAnimState_0048. */
typedef struct AiCameraActorNode {
    u8 pad_00[0x574U];         /* 0x00: unreferenced padding */
    void *camera;                   /* 0x574: owned camera instance pointer */
    u8 pad_578[0xACU];         /* 0x578: unreferenced padding */
    u32 flags_624;                  /* 0x624: bit 0x40 enables camera wobble */
    u8 pad_628[0x60U];         /* 0x628: unreferenced padding */
    f32 move_speed_688;             /* 0x688: normalized speed scaling wobble rate */
    u8 pad_68c[0x684U];        /* 0x68C: unreferenced padding */
    struct AiCameraActorNode *next; /* 0xD10: intrusive player list next pointer */
} AiCameraActorNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AiCameraActorNode, camera) == 0x574U,
              "AiCameraActorNode camera mismatch");
STATIC_ASSERT(offsetof(AiCameraActorNode, flags_624) == 0x624U,
              "AiCameraActorNode flags_624 mismatch");
STATIC_ASSERT(offsetof(AiCameraActorNode, move_speed_688) == 0x688U,
              "AiCameraActorNode move_speed_688 mismatch");
STATIC_ASSERT(offsetof(AiCameraActorNode, next) == 0xD10U,
              "AiCameraActorNode next mismatch");
#endif

/* N64 RSP 4x4 fixed-point matrix storage (64 bytes). */
typedef struct AiCameraFixedMtx {
    u32 words[16];
} AiCameraFixedMtx;

STATIC_ASSERT(sizeof(AiCameraFixedMtx) == 0x40U, "AiCameraFixedMtx size mismatch");

/* N64 RSP 16-byte Light structure used inside a LookAt pair. */
typedef struct AiCameraLight {
    u8 col[4];     /* 0x00: light color bytes */
    u8 colc[4];    /* 0x04: duplicate light color bytes */
    s8 dir[3];     /* 0x08: signed normalized direction vector */
    u8 slot_0b;    /* 0x0B: alignment byte */
    u32 pad_0c;   /* 0x0C: unreferenced padding */
} AiCameraLight;

STATIC_ASSERT(sizeof(AiCameraLight) == 0x10U, "AiCameraLight size mismatch");
STATIC_ASSERT(offsetof(AiCameraLight, colc) == 0x04U, "AiCameraLight colc mismatch");
STATIC_ASSERT(offsetof(AiCameraLight, dir) == 0x08U, "AiCameraLight dir mismatch");

/* N64 RSP LookAt structure containing X and Y look-at directional light entries. */
typedef struct AiCameraLookAt {
    AiCameraLight light_x; /* 0x00 */
    AiCameraLight light_y; /* 0x10 */
} AiCameraLookAt;

STATIC_ASSERT(sizeof(AiCameraLookAt) == 0x20U, "AiCameraLookAt size mismatch");
STATIC_ASSERT(offsetof(AiCameraLookAt, light_y) == 0x10U,
              "AiCameraLookAt light_y mismatch");

/* Full camera state updated per frame by Ai_Update_0056. */
typedef struct AiCameraState {
    u8 pad_00[0x14U];            /* 0x00: unreferenced padding */
    s16 mode_id;                      /* 0x014: index into kAiTable_0015 */
    s16 pad_16;                  /* 0x16: unreferenced padding */
    f32 elapsed_time;                 /* 0x018: accumulated camera timer */
    u8 pad_1c[0x08U];            /* 0x1C: unreferenced padding */
    s32 wobble_disabled;              /* 0x024: nonzero suppresses wobble distortion */
    f32 yaw;                          /* 0x028 */
    f32 pitch;                        /* 0x02C */
    f32 yaw_offset;                   /* 0x030 */
    f32 roll;                         /* 0x034 */
    Vec3f pos;                        /* 0x038 */
    f32 eye_height;                   /* 0x044 */
    Quat4f extra_quat;                /* 0x048 */
    AiCameraSector *sector;           /* 0x058 */
    f32 zoom_blend;                   /* 0x05C */
    f32 zoom_fov;                     /* 0x060 */
    s32 ground_surface_id;            /* 0x064 */
    u16 persp_norm;                   /* 0x068 */
    u16 pad_6a;                  /* 0x6A: unreferenced padding */
    f32 fov_y_deg;                    /* 0x06C */
    f32 aspect_ratio;                 /* 0x070 */
    f32 wobble_scale_x;               /* 0x074 */
    f32 wobble_scale_y;               /* 0x078 */
    f32 wobble_amp_x;                 /* 0x07C */
    f32 wobble_amp_y;                 /* 0x080 */
    f32 wobble_phase_x;               /* 0x084 */
    f32 wobble_phase_y;               /* 0x088 */
    f32 wobble_rate_x;                /* 0x08C */
    f32 wobble_rate_y;                /* 0x090 */
    u8 shake_state_94[0x08U];         /* 0x094: local shake source header */
    Vec3f shake_origin;               /* 0x09C */
    u32 pad_a8;                  /* 0xA8: unreferenced padding */
    u8 shake_axis_x[0x14U];           /* 0x0AC: stepped by Ai_Update_0050 */
    u8 shake_axis_y[0x14U];           /* 0x0C0: stepped by Ai_Update_0050 */
    u8 shake_axis_z[0x14U];           /* 0x0D4: stepped by Ai_Update_0050 */
    u8 pad_e8[0x30U];            /* 0xE8: unreferenced padding */
    Vec3f resolved_pos;               /* 0x118 */
    f32 resolved_pitch;               /* 0x124 */
    f32 resolved_yaw;                 /* 0x128 */
    f32 resolved_roll;                /* 0x12C */
    Quat4f full_quat;                 /* 0x130 */
    Quat4f body_quat;                 /* 0x140 */
    Matrix4f world_mtx;               /* 0x150 */
    Matrix4f inv_world_mtx;           /* 0x190 */
    Matrix4f view_proj_mtx;           /* 0x1D0 */
    Matrix4f view_rot_mtx;            /* 0x210 */
    Vec3f frustum_pts[5];             /* 0x250 */
    f32 viewport_w;                   /* 0x28C */
    f32 viewport_h;                   /* 0x290 */
    u8 pad_294[0x4CU];           /* 0x294: unreferenced padding */
    Vec4f frustum_planes[6];          /* 0x2E0 */
    BBox3f frustum_bounds;            /* 0x340 */
    BBox3f cull_bounds;               /* 0x358 */
    u8 pad_370[0x10U];           /* 0x370: unreferenced padding */
    AiCameraFixedMtx proj_mtx[2];     /* 0x380 */
    AiCameraLookAt lookat[2];         /* 0x400 */
    u16 view_persp_norm;              /* 0x440 */
    u8 pad_442[0x06U];           /* 0x442: unreferenced padding */
    AiCameraFixedMtx aux_proj_mtx[2]; /* 0x448 */
    u8 pad_4c8[0x60U];           /* 0x4C8: unreferenced padding */
    f32 far_clip;                     /* 0x528 */
    u32 pad_52c;                 /* 0x52C: unreferenced padding */
    f32 base_fov;                     /* 0x530 */
    u8 pad_534[0x20U];           /* 0x534: unreferenced padding */
    u8 script_state_554[0x9CU];       /* 0x554: updated by MissionScript_Update_0029 */
    u8 cmd_state_5f0[0x8E4U];         /* 0x5F0: updated by CoreCmd_Update_0001 */
    Matrix4f body_rot_mtx;            /* 0xED4 */
    Matrix4f yaw_rot_mtx;             /* 0xF14 */
} AiCameraState;

STATIC_ASSERT(offsetof(AiCameraState, mode_id) == 0x014U, "AiCameraState mode_id mismatch");
STATIC_ASSERT(offsetof(AiCameraState, elapsed_time) == 0x018U, "AiCameraState elapsed_time mismatch");
STATIC_ASSERT(offsetof(AiCameraState, wobble_disabled) == 0x024U, "AiCameraState wobble_disabled mismatch");
STATIC_ASSERT(offsetof(AiCameraState, pos) == 0x038U, "AiCameraState pos mismatch");
STATIC_ASSERT(offsetof(AiCameraState, extra_quat) == 0x048U, "AiCameraState extra_quat mismatch");
STATIC_ASSERT(offsetof(AiCameraState, sector) == 0x058U, "AiCameraState sector mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AiCameraState, zoom_blend) == 0x05CU, "AiCameraState zoom_blend mismatch");
STATIC_ASSERT(offsetof(AiCameraState, ground_surface_id) == 0x064U, "AiCameraState ground_surface_id mismatch");
STATIC_ASSERT(offsetof(AiCameraState, persp_norm) == 0x068U, "AiCameraState persp_norm mismatch");
STATIC_ASSERT(offsetof(AiCameraState, wobble_scale_x) == 0x074U, "AiCameraState wobble_scale_x mismatch");
STATIC_ASSERT(offsetof(AiCameraState, shake_state_94) == 0x094U, "AiCameraState shake_state_94 mismatch");
STATIC_ASSERT(offsetof(AiCameraState, shake_origin) == 0x09CU, "AiCameraState shake_origin mismatch");
STATIC_ASSERT(offsetof(AiCameraState, shake_axis_x) == 0x0ACU, "AiCameraState shake_axis_x mismatch");
STATIC_ASSERT(offsetof(AiCameraState, shake_axis_y) == 0x0C0U, "AiCameraState shake_axis_y mismatch");
STATIC_ASSERT(offsetof(AiCameraState, shake_axis_z) == 0x0D4U, "AiCameraState shake_axis_z mismatch");
STATIC_ASSERT(offsetof(AiCameraState, resolved_pos) == 0x118U, "AiCameraState resolved_pos mismatch");
STATIC_ASSERT(offsetof(AiCameraState, full_quat) == 0x130U, "AiCameraState full_quat mismatch");
STATIC_ASSERT(offsetof(AiCameraState, body_quat) == 0x140U, "AiCameraState body_quat mismatch");
STATIC_ASSERT(offsetof(AiCameraState, world_mtx) == 0x150U, "AiCameraState world_mtx mismatch");
STATIC_ASSERT(offsetof(AiCameraState, inv_world_mtx) == 0x190U, "AiCameraState inv_world_mtx mismatch");
STATIC_ASSERT(offsetof(AiCameraState, view_proj_mtx) == 0x1D0U, "AiCameraState view_proj_mtx mismatch");
STATIC_ASSERT(offsetof(AiCameraState, view_rot_mtx) == 0x210U, "AiCameraState view_rot_mtx mismatch");
STATIC_ASSERT(offsetof(AiCameraState, frustum_pts) == 0x250U, "AiCameraState frustum_pts mismatch");
STATIC_ASSERT(offsetof(AiCameraState, viewport_w) == 0x28CU, "AiCameraState viewport_w mismatch");
STATIC_ASSERT(offsetof(AiCameraState, frustum_planes) == 0x2E0U, "AiCameraState frustum_planes mismatch");
STATIC_ASSERT(offsetof(AiCameraState, frustum_bounds) == 0x340U, "AiCameraState frustum_bounds mismatch");
STATIC_ASSERT(offsetof(AiCameraState, cull_bounds) == 0x358U, "AiCameraState cull_bounds mismatch");
STATIC_ASSERT(offsetof(AiCameraState, proj_mtx) == 0x380U, "AiCameraState proj_mtx mismatch");
STATIC_ASSERT(offsetof(AiCameraState, lookat) == 0x400U, "AiCameraState lookat mismatch");
STATIC_ASSERT(offsetof(AiCameraState, view_persp_norm) == 0x440U, "AiCameraState view_persp_norm mismatch");
STATIC_ASSERT(offsetof(AiCameraState, aux_proj_mtx) == 0x448U, "AiCameraState aux_proj_mtx mismatch");
STATIC_ASSERT(offsetof(AiCameraState, far_clip) == 0x528U, "AiCameraState far_clip mismatch");
STATIC_ASSERT(offsetof(AiCameraState, base_fov) == 0x530U, "AiCameraState base_fov mismatch");
STATIC_ASSERT(offsetof(AiCameraState, script_state_554) == 0x554U, "AiCameraState script_state_554 mismatch");
STATIC_ASSERT(offsetof(AiCameraState, cmd_state_5f0) == 0x5F0U, "AiCameraState cmd_state_5f0 mismatch");
STATIC_ASSERT(offsetof(AiCameraState, body_rot_mtx) == 0xED4U, "AiCameraState body_rot_mtx mismatch");
STATIC_ASSERT(offsetof(AiCameraState, yaw_rot_mtx) == 0xF14U, "AiCameraState yaw_rot_mtx mismatch");
#endif

#endif /* AI_CAMERA_POSE_PROJECTION_H */
