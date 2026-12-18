#ifndef MATH_PLANE_HSV_FORCE_FIELD_H
#define MATH_PLANE_HSV_FORCE_FIELD_H

#include "common.h"
#include "types/swarm_structs.h"

/* Directional entity with position, velocity/direction, and normalized direction. */
typedef struct MathDirEntity {
    Vec3f pos;
    u32 pad_0c[3]; /* 0x0C: unreferenced padding */
    Vec3f dir;
    Vec3f norm_dir;
} MathDirEntity;

STATIC_ASSERT(sizeof(MathDirEntity) == 0x30, "MathDirEntity size mismatch");
STATIC_ASSERT(offsetof(MathDirEntity, dir) == 0x18, "MathDirEntity dir mismatch");
STATIC_ASSERT(offsetof(MathDirEntity, norm_dir) == 0x24, "MathDirEntity norm_dir mismatch");

/* Plane / halfspace entity with origin and surface normal. */
typedef struct MathPlaneEntity {
    Vec3f pos;
    u32 pad_0c[9]; /* 0x0C: unreferenced padding */
    Vec3f normal;
} MathPlaneEntity;

STATIC_ASSERT(sizeof(MathPlaneEntity) == 0x3C, "MathPlaneEntity size mismatch");
STATIC_ASSERT(offsetof(MathPlaneEntity, normal) == 0x30, "MathPlaneEntity normal mismatch");

/* Fixed-point source definition consumed by Math_Update_0070 (0x48 bytes). */
typedef struct MathSpatialFieldDef {
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    s32 rot_x;
    s32 rot_y;
    s32 rot_z;
    s32 scale_x;
    s32 scale_y;
    s32 scale_z;
    s32 inner_radius;
    s32 falloff;
    u8 pad_2c[3]; /* 0x2C: unreferenced padding */
    u8 shape_type;
    u8 pad_30[7]; /* 0x30: unreferenced padding */
    u8 invert_flag;
    u8 pad_38[3]; /* 0x38: unreferenced padding */
    u8 mode_flag;
    u32 force_x;
    u32 force_y;
    u32 force_z;
} MathSpatialFieldDef;

STATIC_ASSERT(sizeof(MathSpatialFieldDef) == 0x48, "MathSpatialFieldDef size mismatch");
STATIC_ASSERT(offsetof(MathSpatialFieldDef, shape_type) == 0x2F, "MathSpatialFieldDef shape_type mismatch");
STATIC_ASSERT(offsetof(MathSpatialFieldDef, invert_flag) == 0x37, "MathSpatialFieldDef invert_flag mismatch");
STATIC_ASSERT(offsetof(MathSpatialFieldDef, mode_flag) == 0x3B, "MathSpatialFieldDef mode_flag mismatch");
STATIC_ASSERT(offsetof(MathSpatialFieldDef, force_x) == 0x3C, "MathSpatialFieldDef force_x mismatch");

/* Compiled spatial force-field volume (0xC0 bytes, matches SceneSpatialEntry layout). */
typedef struct MathSpatialField {
    f32 inner_radius;
    f32 falloff_scale;
    Vec3f force;
    Vec3f box_dir;
    Matrix4f inv_mtx;
    Matrix4f world_mtx;
    BBox3f bounds;
    u8 invert_flag;
    u8 axis_aligned;
    u8 mode_flag;
    u8 shape_type;
    u8 color_index;
    u8 pad_bd[3]; /* 0xBD: unreferenced padding */
} MathSpatialField;

STATIC_ASSERT(sizeof(MathSpatialField) == 0xC0, "MathSpatialField size mismatch");
STATIC_ASSERT(offsetof(MathSpatialField, box_dir) == 0x14, "MathSpatialField box_dir mismatch");
STATIC_ASSERT(offsetof(MathSpatialField, inv_mtx) == 0x20, "MathSpatialField inv_mtx mismatch");
STATIC_ASSERT(offsetof(MathSpatialField, world_mtx) == 0x60, "MathSpatialField world_mtx mismatch");
STATIC_ASSERT(offsetof(MathSpatialField, bounds) == 0xA0, "MathSpatialField bounds mismatch");
STATIC_ASSERT(offsetof(MathSpatialField, invert_flag) == 0xB8, "MathSpatialField invert_flag mismatch");
STATIC_ASSERT(offsetof(MathSpatialField, axis_aligned) == 0xB9, "MathSpatialField axis_aligned mismatch");
STATIC_ASSERT(offsetof(MathSpatialField, mode_flag) == 0xBA, "MathSpatialField mode_flag mismatch");
STATIC_ASSERT(offsetof(MathSpatialField, shape_type) == 0xBB, "MathSpatialField shape_type mismatch");
STATIC_ASSERT(offsetof(MathSpatialField, color_index) == 0xBC, "MathSpatialField color_index mismatch");

/* Fixed-point 4x4 bone/node transform matrix (0x40 bytes). */
typedef struct MathFixedMtx {
    u32 int_part[8];
    u32 frac_part[8];
} MathFixedMtx;

STATIC_ASSERT(sizeof(MathFixedMtx) == 0x40, "MathFixedMtx size mismatch");

/* Mesh vertex record stored inside mesh offset-table chunks (0x10 bytes). */
typedef struct MathMeshVertex {
    s16 x;
    s16 y;
    s16 z;
    u16 flags;
    u32 pad_08; /* 0x08: unreferenced padding */
    union {
        struct {
            s8 nx;
            s8 ny;
            s8 nz;
            s8 pad_0f; /* 0x0F: unreferenced padding */
        } normal;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 a;
        } color;
    } attr;
} MathMeshVertex;

STATIC_ASSERT(sizeof(MathMeshVertex) == 0x10, "MathMeshVertex size mismatch");
STATIC_ASSERT(offsetof(MathMeshVertex, flags) == 0x06, "MathMeshVertex flags mismatch");
STATIC_ASSERT(offsetof(MathMeshVertex, attr) == 0x0C, "MathMeshVertex attr mismatch");

/* Offset-table chunk header followed by packed MathMeshVertex records. */
typedef struct MathMeshChunk {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 vertex_count;
    MathMeshVertex vertices[1];
} MathMeshChunk;

STATIC_ASSERT(offsetof(MathMeshChunk, vertex_count) == 0x04, "MathMeshChunk vertex_count mismatch");
STATIC_ASSERT(offsetof(MathMeshChunk, vertices) == 0x08, "MathMeshChunk vertices mismatch");

/* Packed 4-byte vertex color record updated by Math_Update_0074. */
typedef struct MathVertexColor4 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} MathVertexColor4;

STATIC_ASSERT(sizeof(MathVertexColor4) == 0x04, "MathVertexColor4 size mismatch");

/* Global directional lighting state pointed to by gMathState_0004. */
typedef struct MathLightState {
    u8 pad_00[0x11]; /* 0x00: unreferenced padding */
    s8 dir_x;
    s8 dir_y;
    s8 dir_z;
} MathLightState;

STATIC_ASSERT(offsetof(MathLightState, dir_x) == 0x11, "MathLightState dir_x mismatch");
STATIC_ASSERT(offsetof(MathLightState, dir_y) == 0x12, "MathLightState dir_y mismatch");
STATIC_ASSERT(offsetof(MathLightState, dir_z) == 0x13, "MathLightState dir_z mismatch");

#endif /* MATH_PLANE_HSV_FORCE_FIELD_H */
