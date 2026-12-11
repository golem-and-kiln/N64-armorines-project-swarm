#ifndef ANIM_POSE_PART12_H
#define ANIM_POSE_PART12_H

#include "common.h"
#include "types/swarm_structs.h"

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct AnimPoseFrameTiming {
    u32 word_00;    /* TODO: identify header word at 0x00 */
    f32 frame_step; /* 0x04: per-frame delta time */
} AnimPoseFrameTiming;

STATIC_ASSERT(offsetof(AnimPoseFrameTiming, frame_step) == 0x04, "AnimPoseFrameTiming frame_step mismatch");

/* Scalar view allowing raw 32-bit IEEE-754 bit forwarding and f32 access. */
typedef union AnimPoseFloatBits {
    s32 bits;
    f32 val;
} AnimPoseFloatBits;

/* Vector view allowing raw 32-bit IEEE-754 bit forwarding and Vec3f access. */
typedef union AnimPoseVecBits {
    Vec3f vec;
    s32 bits[3];
} AnimPoseVecBits;

/* Sub-mesh header referenced at offset 0x3C of AnimPoseActor. */
typedef struct AnimPoseSubMesh {
    u8 active_type; /* 0x00: active state tag matched against parent actor */
} AnimPoseSubMesh;

STATIC_ASSERT(offsetof(AnimPoseSubMesh, active_type) == 0x00, "AnimPoseSubMesh active_type mismatch");

/* Sector surface/flow resource returned by RenderSet_Update_0012. */
typedef struct AnimPoseSectorResource {
    u32 reserved_00[17]; /* TODO: identify fields 0x00-0x43 */
    u32 flags_44;        /* 0x44: surface capability bitflags */
    u32 reserved_48[2];  /* TODO: identify fields 0x48-0x4F */
    u16 reserved_50;     /* TODO: identify halfword at 0x50 */
    u16 flags_52;        /* 0x52: push/flow/alignment bitflags */
    u32 reserved_54;     /* TODO: identify word at 0x54 */
    u8 surface_type_58;  /* 0x58: fallback surface type byte */
    u8 reserved_59;      /* TODO: identify byte at 0x59 */
    u8 reserved_5a;      /* TODO: identify byte at 0x5A */
    u8 push_speed_5b;    /* 0x5B: flow/push speed byte */
    u8 reserved_5c;      /* TODO: identify byte at 0x5C */
    s8 push_dir_x;       /* 0x5D: quantized push X direction */
    s8 push_dir_y;       /* 0x5E: quantized push Y direction */
    s8 push_dir_z;       /* 0x5F: quantized push Z direction */
} AnimPoseSectorResource;

STATIC_ASSERT(offsetof(AnimPoseSectorResource, flags_44) == 0x44, "AnimPoseSectorResource flags_44 mismatch");
STATIC_ASSERT(offsetof(AnimPoseSectorResource, flags_52) == 0x52, "AnimPoseSectorResource flags_52 mismatch");
STATIC_ASSERT(offsetof(AnimPoseSectorResource, surface_type_58) == 0x58, "AnimPoseSectorResource surface_type_58 mismatch");
STATIC_ASSERT(offsetof(AnimPoseSectorResource, push_speed_5b) == 0x5B, "AnimPoseSectorResource push_speed_5b mismatch");
STATIC_ASSERT(offsetof(AnimPoseSectorResource, push_dir_x) == 0x5D, "AnimPoseSectorResource push_dir_x mismatch");
STATIC_ASSERT(offsetof(AnimPoseSectorResource, push_dir_y) == 0x5E, "AnimPoseSectorResource push_dir_y mismatch");
STATIC_ASSERT(offsetof(AnimPoseSectorResource, push_dir_z) == 0x5F, "AnimPoseSectorResource push_dir_z mismatch");

/* Actor pose state block accessed by anim_pose_part12 routines. */
typedef struct AnimPoseActor {
    u8 active_type;               /* 0x00: active state tag (1 = active) */
    u8 reserved_01;               /* TODO: identify byte at 0x01 */
    u16 span_index;               /* 0x02: span table index when inactive */
    AnimPoseVecBits pos;          /* 0x04: world position */
    void *sector;                 /* 0x10: current ground sector / handle */
    void *desc;                   /* 0x14: pose descriptor pointer */
    u32 reserved_18;              /* TODO: identify word at 0x18 */
    f32 float_1c;                 /* TODO: confirm semantic name of 0x1C accumulator */
    u32 reserved_20;              /* TODO: identify word at 0x20 */
    Vec3f vel;                    /* 0x24: smoothed push/surface velocity */
    u32 reserved_30[3];           /* TODO: identify fields 0x30-0x3B */
    AnimPoseSubMesh *sub_mesh_3c; /* 0x3C: optional sub-mesh handle */
    u32 reserved_40[7];           /* TODO: identify fields 0x40-0x5B */
    f32 yaw;                      /* 0x5C: actor facing yaw angle in radians */
    u32 reserved_60[25];          /* TODO: identify fields 0x60-0xC3 */
    u16 type_id_c4;               /* 0xC4: direct type ID when active */
    u16 reserved_c6;              /* TODO: identify halfword at 0xC6 */
    u32 reserved_c8[34];          /* TODO: identify fields 0xC8-0x14F */
    u32 flags_150;                /* 0x150: secondary actor state bitflags */
} AnimPoseActor;

STATIC_ASSERT(offsetof(AnimPoseActor, active_type) == 0x00, "AnimPoseActor active_type mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, span_index) == 0x02, "AnimPoseActor span_index mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, pos) == 0x04, "AnimPoseActor pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseActor, sector) == 0x10, "AnimPoseActor sector mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, desc) == 0x14, "AnimPoseActor desc mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, float_1c) == 0x1C, "AnimPoseActor float_1c mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, vel) == 0x24, "AnimPoseActor vel mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, sub_mesh_3c) == 0x3C, "AnimPoseActor sub_mesh_3c mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, yaw) == 0x5C, "AnimPoseActor yaw mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, type_id_c4) == 0xC4, "AnimPoseActor type_id_c4 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, flags_150) == 0x150, "AnimPoseActor flags_150 mismatch");
#endif

#endif /* ANIM_POSE_PART12_H */
