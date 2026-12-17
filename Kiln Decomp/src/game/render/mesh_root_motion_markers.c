/* Mesh animation root-motion transform, marker effect dispatch, and anim object info lookup. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/mesh_root_motion_markers.h"

s32 RenderMesh_Update_0066(s32 out_pos_addr, s32 actor_addr, s32 anim_param_addr) {
    Vec3f *out_pos = (Vec3f *)(uintptr_t)(u32)out_pos_addr;
    const RenderMeshActorTransform *actor = (const RenderMeshActorTransform *)(uintptr_t)(u32)actor_addr;
    RenderMeshAnimParam *anim_param = (RenderMeshAnimParam *)(uintptr_t)(u32)anim_param_addr;
    Matrix4f rot_mtx;
    Vec3f raw_offset;
    Vec3f swapped_offset;
    Vec3f scaled_offset;
    s32 yaw_bits;

    WorldObj_Update_0027(anim_param, 0, anim_param->time, &raw_offset);
    swapped_offset.x = raw_offset.x;
    swapped_offset.y = raw_offset.z;
    swapped_offset.z = raw_offset.y;

    memcpy(&yaw_bits, &actor->yaw, sizeof(yaw_bits));
    Math_Update_0040(&rot_mtx, yaw_bits);
    Math_Calc_0022(&rot_mtx, &swapped_offset, &scaled_offset);

    scaled_offset.x *= actor->scale.x;
    scaled_offset.y *= actor->scale.y;
    scaled_offset.z *= actor->scale.z;

    out_pos->x = scaled_offset.x;
    out_pos->y = scaled_offset.y;
    out_pos->z = scaled_offset.z;
    return out_pos_addr;
}

void RenderMesh_Stub_0067(void) {
}

void RenderMesh_Stub_0068(void) {
}

void RenderMesh_Update_0069(s32 target_addr, s32 anim_handle_addr) {
    RenderMeshFxTarget *target = (RenderMeshFxTarget *)(uintptr_t)(u32)target_addr;
    SwarmAnimHandle *anim_handle = (SwarmAnimHandle *)(uintptr_t)(u32)anim_handle_addr;
    const RenderMeshFxMarker *markers = RenderMesh_Update_0016(anim_handle);
    s32 marker_count = RenderMesh_Update_0017(anim_handle);
    s32 index;

    for (index = 0; index < marker_count; index++) {
        const RenderMeshFxMarker *marker = &markers[index];

        if ((marker->marker_type >= RENDER_MESH_FX_MARKER_TYPE_MIN) &&
            (marker->marker_type < RENDER_MESH_FX_MARKER_TYPE_MAX)) {
            Vec3f local_pos = marker->local_pos;
            Vec3f world_pos;

            Math_Calc_0022(&target->transform_mtx, &local_pos, &world_pos);
            RenderFx_Get_0031(
                target_addr,
                target_addr,
                (s32)marker->marker_type,
                -1,
                world_pos.x,
                world_pos.y,
                world_pos.z,
                marker->fx_param0,
                marker->fx_param1
            );
        }
    }
}

s32 RenderMesh_Update_0070(void *anim_obj_ptr, s32 entry_index) {
    const RenderMeshAnimObject *anim_obj = anim_obj_ptr;

    if ((anim_obj->flags & RENDER_MESH_ANIM_INFO_FLAG) != 0U) {
        s32 handle_addr = Boot_Update_0003(
            0,
            anim_obj->anim_info_rom_addr,
            anim_obj->anim_info_rom_size,
            RENDER_MESH_ANIM_INFO_CACHE_TAG,
            0,
            0,
            "anim object info",
            1
        );
        RenderMeshCacheHandle *cache_handle = (RenderMeshCacheHandle *)(uintptr_t)(u32)handle_addr;

        if (cache_handle != NULL) {
            const RenderMeshAnimInfoSpan *info_span = SwarmOffsetTable_GetEntry(cache_handle->table, 1);
            s32 entry_val = info_span->values[entry_index];

            Boot_Update_0015(0, cache_handle);
            return entry_val;
        }
    }

    return -1;
}
