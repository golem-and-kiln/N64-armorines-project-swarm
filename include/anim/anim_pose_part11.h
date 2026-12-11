#ifndef ANIM_POSE_PART11_H
#define ANIM_POSE_PART11_H

#include "common.h"
#include "types/swarm_structs.h"

typedef struct AnimPoseSector {
    u16 flags_00;       /* TODO: identify flags at 0x00 */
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
    u32 reserved_00[8]; /* TODO: identify fields 0x00-0x1F */
    f32 surface_height; /* 0x20: sector resource height value */
} AnimPoseSceneResource;

STATIC_ASSERT(offsetof(AnimPoseSceneResource, surface_height) == 0x20, "AnimPoseSceneResource surface_height mismatch");

typedef struct AnimPoseDesc {
    s32 kind;              /* 0x00: descriptor variant kind */
    u32 reserved_04[5];    /* TODO: identify fields 0x04-0x17 */
    union {
        f32 float_18;      /* 0x18: float value for kind 5 */
        struct {
            u16 mode_18;   /* 0x18: mode selector for kind 2 */
            u16 reserved_1a; /* TODO: identify halfword at 0x1A */
        } mode;
    } payload_18;
    u32 reserved_1c[4];    /* TODO: identify fields 0x1C-0x2B */
    f32 param_2c;          /* TODO: confirm semantic name of 0x2C float parameter */
    f32 param_30;          /* TODO: confirm semantic name of 0x30 float parameter */
    u32 reserved_34[2];    /* TODO: identify fields 0x34-0x3B */
    f32 param_3c;          /* TODO: confirm semantic name of 0x3C float parameter */
} AnimPoseDesc;

STATIC_ASSERT(offsetof(AnimPoseDesc, kind) == 0x00, "AnimPoseDesc kind mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, payload_18) == 0x18, "AnimPoseDesc payload_18 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, param_2c) == 0x2C, "AnimPoseDesc param_2c mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, param_30) == 0x30, "AnimPoseDesc param_30 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, param_3c) == 0x3C, "AnimPoseDesc param_3c mismatch");

typedef struct AnimPoseDetailSub {
    u32 reserved_00[149]; /* TODO: identify fields 0x000-0x253 */
    f32 height_offset;    /* TODO: confirm exact role of 0x254 height offset */
} AnimPoseDetailSub;

STATIC_ASSERT(offsetof(AnimPoseDetailSub, height_offset) == 0x254, "AnimPoseDetailSub height_offset mismatch");

typedef struct AnimPoseDetail {
    u32 reserved_00[349];       /* TODO: identify fields 0x000-0x573 */
    AnimPoseDetailSub *sub_574; /* 0x574: secondary detail sub-struct */
    u32 reserved_578[147];      /* TODO: identify fields 0x578-0x7C3 */
    void *linked_pose;          /* 0x7C4: linked pose queried for kind 11 */
} AnimPoseDetail;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseDetail, sub_574) == 0x574, "AnimPoseDetail sub_574 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetail, linked_pose) == 0x7C4, "AnimPoseDetail linked_pose mismatch");
#endif

typedef struct AnimPoseActor {
    u8 active_type;         /* 0x00: active state tag (1 = active) */
    u8 reserved_01[3];      /* TODO: identify bytes 0x01-0x03 */
    f32 pos_x;              /* 0x04: world X position */
    f32 pos_y;              /* 0x08: world Y position */
    f32 pos_z;              /* 0x0C: world Z position */
    AnimPoseSector *sector; /* 0x10: current ground sector / handle */
    AnimPoseDesc *desc;     /* 0x14: pose descriptor */
    u32 reserved_18[18];    /* TODO: identify fields 0x18-0x5F */
    f32 field_60;           /* TODO: confirm semantic name of 0x60 float */
    u32 reserved_64[31];    /* TODO: identify fields 0x64-0xDF */
    u32 status_flags;       /* 0xE0: actor status bitflags */
    u32 reserved_e4[27];    /* TODO: identify fields 0xE4-0x14F */
    u32 flags_150;          /* 0x150: secondary flags / world-event block */
    u32 reserved_154[26];   /* TODO: identify fields 0x154-0x1BB */
    AnimPoseDetail *detail; /* 0x1BC: detail state pointer */
} AnimPoseActor;

STATIC_ASSERT(offsetof(AnimPoseActor, active_type) == 0x00, "AnimPoseActor active_type mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, pos_x) == 0x04, "AnimPoseActor pos_x mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, pos_y) == 0x08, "AnimPoseActor pos_y mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, pos_z) == 0x0C, "AnimPoseActor pos_z mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseActor, sector) == 0x10, "AnimPoseActor sector mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, desc) == 0x14, "AnimPoseActor desc mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, field_60) == 0x60, "AnimPoseActor field_60 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, status_flags) == 0xE0, "AnimPoseActor status_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, flags_150) == 0x150, "AnimPoseActor flags_150 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, detail) == 0x1BC, "AnimPoseActor detail mismatch");
#endif

typedef struct AnimPoseWorldEvtResult {
    Vec3f pos;             /* 0x00: output world position */
    u32 reserved_0c[11];   /* TODO: identify fields 0x0C-0x37 */
    f32 result_38;         /* 0x38: scalar query output */
    u32 reserved_3c;       /* TODO: identify field 0x3C */
} AnimPoseWorldEvtResult;

STATIC_ASSERT(sizeof(AnimPoseWorldEvtResult) == 0x40, "AnimPoseWorldEvtResult size mismatch");
STATIC_ASSERT(offsetof(AnimPoseWorldEvtResult, pos) == 0x00, "AnimPoseWorldEvtResult pos mismatch");
STATIC_ASSERT(offsetof(AnimPoseWorldEvtResult, result_38) == 0x38, "AnimPoseWorldEvtResult result_38 mismatch");

#endif /* ANIM_POSE_PART11_H */
