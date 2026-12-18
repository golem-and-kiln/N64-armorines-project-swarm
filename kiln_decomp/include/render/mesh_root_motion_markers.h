#ifndef RENDER_MESH_ROOT_MOTION_MARKERS_H
#define RENDER_MESH_ROOT_MOTION_MARKERS_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_MESH_FX_MARKER_TYPE_MIN 6U
#define RENDER_MESH_FX_MARKER_TYPE_MAX 8U
#define RENDER_MESH_ANIM_INFO_FLAG 0x40000U
#define RENDER_MESH_ANIM_INFO_CACHE_TAG 4

typedef struct RenderMeshActorTransform {
    u32 pad_00[16]; /* 0x00: unreferenced padding */
    Vec3f scale;
    u32 pad_4c[4]; /* 0x4C: unreferenced padding */
    f32 yaw;
} RenderMeshActorTransform;

STATIC_ASSERT(offsetof(RenderMeshActorTransform, scale) == 0x40, "RenderMeshActorTransform scale mismatch");
STATIC_ASSERT(offsetof(RenderMeshActorTransform, yaw) == 0x5C, "RenderMeshActorTransform yaw mismatch");

typedef struct RenderMeshAnimParam {
    f32 time;
} RenderMeshAnimParam;

STATIC_ASSERT(offsetof(RenderMeshAnimParam, time) == 0x00, "RenderMeshAnimParam time mismatch");

typedef struct RenderMeshFxTarget {
    u32 pad_00[25]; /* 0x00: unreferenced padding */
    Matrix4f transform_mtx;
} RenderMeshFxTarget;

STATIC_ASSERT(offsetof(RenderMeshFxTarget, transform_mtx) == 0x64, "RenderMeshFxTarget transform_mtx mismatch");

typedef struct RenderMeshFxMarker {
    u16 pad_00; /* 0x00: unreferenced padding */
    u16 marker_type;
    s16 pad_04; /* 0x04: unreferenced padding */
    u16 pad_06; /* 0x06: unreferenced padding */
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
    u32 pad_00[44]; /* 0x00: unreferenced padding */
    s32 anim_info_rom_addr;
    u32 pad_b4[2]; /* 0xB4: unreferenced padding */
    s32 anim_info_rom_size;
    u32 pad_c0[8]; /* 0xC0: unreferenced padding */
    u32 flags;
} RenderMeshAnimObject;

STATIC_ASSERT(offsetof(RenderMeshAnimObject, anim_info_rom_addr) == 0xB0, "RenderMeshAnimObject anim_info_rom_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimObject, anim_info_rom_size) == 0xBC, "RenderMeshAnimObject anim_info_rom_size mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimObject, flags) == 0xE0, "RenderMeshAnimObject flags mismatch");

typedef struct RenderMeshCacheHandle {
    SwarmOffsetTable *table;
} RenderMeshCacheHandle;

typedef struct RenderMeshAnimInfoSpan {
    u32 pad_00[2]; /* 0x00: unreferenced padding */
    s32 values[1];
} RenderMeshAnimInfoSpan;

STATIC_ASSERT(offsetof(RenderMeshAnimInfoSpan, values) == 0x08, "RenderMeshAnimInfoSpan values mismatch");

#endif /* RENDER_MESH_ROOT_MOTION_MARKERS_H */
