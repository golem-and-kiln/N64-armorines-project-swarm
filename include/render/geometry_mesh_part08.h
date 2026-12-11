#ifndef RENDER_GEOMETRY_MESH_PART08_H
#define RENDER_GEOMETRY_MESH_PART08_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_MESH_FX_MARKER_TYPE_MIN 6U
#define RENDER_MESH_FX_MARKER_TYPE_MAX 8U
#define RENDER_MESH_ANIM_INFO_FLAG 0x40000U
#define RENDER_MESH_ANIM_INFO_CACHE_TAG 4

typedef struct RenderMeshActorTransform {
    u32 reserved_00[16]; /* TODO */
    Vec3f scale;
    u32 reserved_4C[4]; /* TODO */
    f32 yaw;
} RenderMeshActorTransform;

STATIC_ASSERT(offsetof(RenderMeshActorTransform, scale) == 0x40, "RenderMeshActorTransform scale mismatch");
STATIC_ASSERT(offsetof(RenderMeshActorTransform, yaw) == 0x5C, "RenderMeshActorTransform yaw mismatch");

typedef struct RenderMeshAnimParam {
    f32 time;
} RenderMeshAnimParam;

STATIC_ASSERT(offsetof(RenderMeshAnimParam, time) == 0x00, "RenderMeshAnimParam time mismatch");

typedef struct RenderMeshFxTarget {
    u32 reserved_00[25]; /* TODO */
    Matrix4f transform_mtx;
} RenderMeshFxTarget;

STATIC_ASSERT(offsetof(RenderMeshFxTarget, transform_mtx) == 0x64, "RenderMeshFxTarget transform_mtx mismatch");

typedef struct RenderMeshFxMarker {
    u16 slot_00; /* TODO */
    u16 marker_type;
    s16 slot_04; /* TODO */
    u16 reserved_06; /* TODO */
    Vec3f local_pos;
    s32 fx_param0;
    s32 fx_param1;
} RenderMeshFxMarker;

STATIC_ASSERT(sizeof(RenderMeshFxMarker) == 0x1C, "RenderMeshFxMarker size mismatch");
STATIC_ASSERT(offsetof(RenderMeshFxMarker, marker_type) == 0x02, "RenderMeshFxMarker marker_type mismatch");
STATIC_ASSERT(offsetof(RenderMeshFxMarker, local_pos) == 0x08, "RenderMeshFxMarker local_pos mismatch");
STATIC_ASSERT(offsetof(RenderMeshFxMarker, fx_param0) == 0x14, "RenderMeshFxMarker fx_param0 mismatch");
STATIC_ASSERT(offsetof(RenderMeshFxMarker, fx_param1) == 0x18, "RenderMeshFxMarker fx_param1 mismatch");

typedef struct RenderMeshAnimObject {
    u32 reserved_00[44]; /* TODO */
    s32 anim_info_rom_addr;
    u32 reserved_B4[2]; /* TODO */
    s32 anim_info_rom_size;
    u32 reserved_C0[8]; /* TODO */
    u32 flags;
} RenderMeshAnimObject;

STATIC_ASSERT(offsetof(RenderMeshAnimObject, anim_info_rom_addr) == 0xB0, "RenderMeshAnimObject anim_info_rom_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimObject, anim_info_rom_size) == 0xBC, "RenderMeshAnimObject anim_info_rom_size mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimObject, flags) == 0xE0, "RenderMeshAnimObject flags mismatch");

typedef struct RenderMeshCacheHandle {
    SwarmOffsetTable *table;
} RenderMeshCacheHandle;

typedef struct RenderMeshAnimInfoSpan {
    u32 reserved_words[2]; /* TODO */
    s32 values[1];
} RenderMeshAnimInfoSpan;

STATIC_ASSERT(offsetof(RenderMeshAnimInfoSpan, values) == 0x08, "RenderMeshAnimInfoSpan values mismatch");

#endif /* RENDER_GEOMETRY_MESH_PART08_H */
