#ifndef ANIM_POSE_GROUND_SECTOR_BOUNDS_H
#define ANIM_POSE_GROUND_SECTOR_BOUNDS_H

#include "common.h"
#include "types/swarm_structs.h"

typedef struct AnimPoseSector {
    u16 flags_00;       /* 0x00: sector attribute bitflags */
    u16 flags_02;       /* 0x02: bit 0 enables scene registry lookup */
    const Vec3f *vert_a; /* 0x04: first sector vertex */
    const Vec3f *vert_b; /* 0x08: second sector vertex */
    const Vec3f *vert_c; /* 0x0C: third sector vertex */
} AnimPoseSector;

STATIC_ASSERT(offsetof(AnimPoseSector, flags_02) == 0x02, "AnimPoseSector flags_02 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseSector, vert_a) == 0x04, "AnimPoseSector vert_a mismatch");
STATIC_ASSERT(offsetof(AnimPoseSector, vert_b) == 0x08, "AnimPoseSector vert_b mismatch");
STATIC_ASSERT(offsetof(AnimPoseSector, vert_c) == 0x0C, "AnimPoseSector vert_c mismatch");
#endif

typedef struct AnimPoseSceneResource {
    u32 pad_00[8]; /* 0x00: unreferenced padding */
    f32 surface_height; /* 0x20: sector resource height value */
} AnimPoseSceneResource;

STATIC_ASSERT(offsetof(AnimPoseSceneResource, surface_height) == 0x20, "AnimPoseSceneResource surface_height mismatch");

typedef struct AnimPoseDesc {
    s32 kind;              /* 0x00: descriptor variant kind */
    u32 pad_04[5];         /* 0x04: unreferenced padding */
    union {
        f32 float_18;      /* 0x18: float value for kind 5 */
        struct {
            u16 mode_18;   /* 0x18: mode selector for kind 2 */
            u16 pad_1a;    /* 0x1A: unreferenced padding */
        } mode;
    } payload_18;
    u32 pad_1c[4];         /* 0x1C: unreferenced padding */
    f32 param_2c;          /* 0x2C: descriptor float parameter returned by AnimPose_Update_0162 */
    f32 param_30;          /* 0x30: descriptor float parameter returned by AnimPose_Calc_0161 when inactive */
    u32 pad_34[2];         /* 0x34: unreferenced padding */
    f32 param_3c;          /* 0x3C: descriptor float parameter returned by AnimPose_Calc_0163 */
} AnimPoseDesc;

STATIC_ASSERT(offsetof(AnimPoseDesc, kind) == 0x00, "AnimPoseDesc kind mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, payload_18) == 0x18, "AnimPoseDesc payload_18 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, param_2c) == 0x2C, "AnimPoseDesc param_2c mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, param_30) == 0x30, "AnimPoseDesc param_30 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, param_3c) == 0x3C, "AnimPoseDesc param_3c mismatch");

typedef struct AnimPoseDetailSub {
    u32 pad_00[149]; /* 0x00: unreferenced padding */
    f32 height_offset;    /* 0x254: vertical height offset subtracted from sector surface height */
} AnimPoseDetailSub;

STATIC_ASSERT(offsetof(AnimPoseDetailSub, height_offset) == 0x254, "AnimPoseDetailSub height_offset mismatch");

typedef struct AnimPoseDetail {
    u32 pad_00[349];       /* 0x00: unreferenced padding */
    AnimPoseDetailSub *sub_574; /* 0x574: secondary detail sub-struct */
    u32 pad_578[147];      /* 0x578: unreferenced padding */
    void *linked_pose;          /* 0x7C4: linked pose queried for kind 11 */
} AnimPoseDetail;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseDetail, sub_574) == 0x574, "AnimPoseDetail sub_574 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetail, linked_pose) == 0x7C4, "AnimPoseDetail linked_pose mismatch");
#endif

typedef struct AnimPoseActor {
    u8 active_type;            /* 0x00: active state tag (1 = active) */
    u8 header_sub_bytes_01[3]; /* 0x01: actor header bytes 0x01-0x03 saved/restored around ground probe */
    f32 pos_x;                 /* 0x04: world X position */
    f32 pos_y;                 /* 0x08: world Y position */
    f32 pos_z;                 /* 0x0C: world Z position */
    AnimPoseSector *sector;    /* 0x10: current ground sector / handle */
    AnimPoseDesc *desc;        /* 0x14: pose descriptor */
    u32 pad_18[18];            /* 0x18: unreferenced padding */
    f32 aim_height_offset_60;  /* 0x60: vertical offset returned by AnimPose_Calc_0161 when active */
    u32 pad_64[31];    /* 0x64: unreferenced padding */
    u32 status_flags;       /* 0xE0: actor status bitflags */
    u32 pad_e4[27];    /* 0xE4: unreferenced padding */
    u32 flags_150;          /* 0x150: secondary flags / world-event block */
    u32 pad_154[26];   /* 0x154: unreferenced padding */
    AnimPoseDetail *detail; /* 0x1BC: detail state pointer */
} AnimPoseActor;

STATIC_ASSERT(offsetof(AnimPoseActor, active_type) == 0x00, "AnimPoseActor active_type mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, pos_x) == 0x04, "AnimPoseActor pos_x mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, pos_y) == 0x08, "AnimPoseActor pos_y mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, pos_z) == 0x0C, "AnimPoseActor pos_z mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseActor, sector) == 0x10, "AnimPoseActor sector mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, desc) == 0x14, "AnimPoseActor desc mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, aim_height_offset_60) == 0x60, "AnimPoseActor aim_height_offset_60 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, status_flags) == 0xE0, "AnimPoseActor status_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, flags_150) == 0x150, "AnimPoseActor flags_150 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, detail) == 0x1BC, "AnimPoseActor detail mismatch");
#endif

typedef struct AnimPoseWorldEvtResult {
    Vec3f pos;             /* 0x00: output world position */
    u32 pad_0c[11];   /* 0x0C: unreferenced padding */
    f32 result_38;         /* 0x38: scalar query output */
    u32 pad_3c;       /* 0x3C: unreferenced padding */
} AnimPoseWorldEvtResult;

STATIC_ASSERT(sizeof(AnimPoseWorldEvtResult) == 0x40, "AnimPoseWorldEvtResult size mismatch");
STATIC_ASSERT(offsetof(AnimPoseWorldEvtResult, pos) == 0x00, "AnimPoseWorldEvtResult pos mismatch");
STATIC_ASSERT(offsetof(AnimPoseWorldEvtResult, result_38) == 0x38, "AnimPoseWorldEvtResult result_38 mismatch");

#endif /* ANIM_POSE_GROUND_SECTOR_BOUNDS_H */
