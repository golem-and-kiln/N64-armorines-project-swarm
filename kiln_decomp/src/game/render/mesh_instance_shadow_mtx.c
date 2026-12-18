/* Mesh instance rendering, shadow matrix emission, bone/point transforms, and anim geometry cache helpers. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/mesh_instance_shadow_mtx.h"

static u32 RenderMesh_GetFrameBufIndex(void) {
    void *idx_raw = kBootTable_0027;
    const RenderMeshWordSlot *slot = idx_raw;

    return slot->value;
}

static void RenderMesh_EmitRdpCmd(u32 w0, u32 w1) {
    RenderMeshRdpCmd *cmd = (RenderMeshRdpCmd *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static void RenderMesh_SubmitInstance(void *actor_raw, void *pose_raw, void *event_desc_raw) {
    RenderMeshActor *actor = actor_raw;
    RenderMeshEventDesc *event_desc = event_desc_raw;

    if ((actor->flags_18c & RENDER_MESH_FLAG_OVERRIDE_GROUP) == 0U) {
        event_desc->group_idx = (s32)actor->desc->primary_group;
        event_desc->shadow_group_idx = (s32)actor->desc->primary_frame;
    }

    actor->group_mask_15c = 1U << (u32)event_desc->group_idx;

    if (event_desc->render_flag != 0) {
        RenderMesh_Update_0035(actor_raw, pose_raw, event_desc_raw);
    }

    if (event_desc->ctx_flag != 0) {
        u32 frame_idx = RenderMesh_GetFrameBufIndex();

        CoreCtx_Update_0015(
            event_desc->model_handle,
            actor->mtx_addr,
            1,
            (s32)(uintptr_t)&actor->frame_lights[frame_idx],
            0,
            event_desc->group_idx,
            (s32)actor->anim_state_161
        );
    }
}

void RenderMesh_Get_0050(void *actor_raw) {
    RenderMeshActor *actor = actor_raw;
    s32 prev_mtx = actor->mtx_addr;

    actor->mtx_addr = 0;
    actor->bone_mtx_state_ac = 0;
    actor->status_flags &= ~RENDER_MESH_FLAG_0200;
    actor->prev_mtx_addr = prev_mtx;
}

void RenderMesh_Update_0051(void *actor_raw, void *pose_raw, void *event_desc_raw) {
    RenderMesh_SubmitInstance(actor_raw, pose_raw, event_desc_raw);
}

void RenderMesh_Update_0052(void *actor_raw, void *pose_raw, void *event_desc_raw) {
    RenderMeshActor *actor = actor_raw;
    RenderMeshEventDesc *event_desc = event_desc_raw;
    void *fog_raw = kBootTable_0018;
    RenderMeshWordSlot *fog_mode = fog_raw;

    event_desc->group_idx = (s32)actor->desc->primary_group;
    event_desc->shadow_group_idx = (s32)actor->desc->primary_frame;

    if (event_desc->render_flag != 0) {
        RenderMesh_Update_0035(actor_raw, pose_raw, event_desc_raw);
    }

    if (event_desc->ctx_flag != 0) {
        u32 frame_idx = RenderMesh_GetFrameBufIndex();

        CoreCtx_Update_0004(
            event_desc->model_handle,
            actor->mtx_addr,
            1,
            (s32)(uintptr_t)&actor->frame_lights[frame_idx],
            NULL,
            event_desc->group_idx,
            (s32)actor->anim_state_161
        );
    }

    fog_mode->value = 0U;
}

void RenderMesh_Update_0053(void *actor_raw, void *pose_raw, void *event_desc_raw, void *light_slot_raw) {
    RenderMeshActor *actor = actor_raw;
    const RenderMeshLightSlot *src_light = light_slot_raw;
    u32 frame_idx = RenderMesh_GetFrameBufIndex();

    actor->frame_lights[frame_idx] = *src_light;
    RenderMesh_SubmitInstance(actor_raw, pose_raw, event_desc_raw);
}

void RenderMesh_Update_0054(void *actor_raw, void *event_desc_raw, s32 shadow_pos_addr, s32 prim_alpha) {
    RenderMeshActor *actor = actor_raw;
    const RenderMeshEventDesc *event_desc = event_desc_raw;
    s32 shadow_mtx_addr;

    if (actor->mtx_addr == 0) {
        return;
    }

    shadow_mtx_addr = Boot_Get_0054(&gRenderState_0100, 1);
    if (shadow_mtx_addr != 0) {
        Matrix4f shadow_mtx;
        s32 base_obj_addr = event_desc->base_obj_addr;
        RenderMeshByteSlot *shadow_pos_ptr = (RenderMeshByteSlot *)(uintptr_t)(u32)shadow_pos_addr;
        RenderMeshByteSlot *base_offset_ptr =
            (RenderMeshByteSlot *)(uintptr_t)(u32)(base_obj_addr + RENDER_MESH_SHADOW_OFFSET);
        RenderMeshByteSlot *shadow_mtx_ptr = (RenderMeshByteSlot *)(uintptr_t)(u32)shadow_mtx_addr;
        u32 frame_idx = RenderMesh_GetFrameBufIndex();

        CoreCtx_Calc_0024(&shadow_mtx, shadow_pos_ptr, base_offset_ptr);
        Math_Calc_0021(&shadow_mtx);
        CoreCtx_Calc_0025(&shadow_mtx, shadow_mtx_ptr);

        RenderMesh_EmitRdpCmd(RENDER_MESH_SHADOW_MTX_CMD, (u32)shadow_mtx_addr);

        CoreCtx_Update_0007(
            prim_alpha & 0xFF,
            event_desc->model_handle,
            actor->mtx_addr,
            1,
            (s32)(uintptr_t)&actor->frame_lights[frame_idx],
            NULL,
            event_desc->shadow_group_idx
        );

        frame_idx = RenderMesh_GetFrameBufIndex();
        RenderMesh_EmitRdpCmd(
            RENDER_MESH_SHADOW_MTX_CMD,
            (u32)(base_obj_addr + (s32)(frame_idx << 6) + RENDER_MESH_FRAME_MTX_BASE)
        );
    }
}

void RenderMesh_Update_0055(void *actor_raw, void *model_table_raw, s32 fx_param_addr) {
    const RenderMeshActor *actor = actor_raw;
    SwarmOffsetTable *model_table = model_table_raw;
    const SwarmOffsetTable *counts_table = SwarmOffsetTable_GetEntry(model_table, 2);
    s32 group_count = (s32)counts_table->count;
    SwarmOffsetTable *fx_groups_table = SwarmOffsetTable_GetEntry(model_table, 4);
    RenderMeshByteSlot *fx_arg = (RenderMeshByteSlot *)(uintptr_t)(u32)fx_param_addr;
    s32 group_idx;

    for (group_idx = 0; group_idx < group_count; group_idx++) {
        if ((actor->group_mask_15c & (1U << (u32)group_idx)) != 0U) {
            RenderMeshFxGroupEntry *fx_entry = SwarmOffsetTable_GetEntry(fx_groups_table, group_idx);
            s32 fx_count = fx_entry->fx_count;

            if (fx_count != 0) {
                ActorFx_Update_0077(
                    fx_entry->fx_data,
                    fx_count,
                    fx_arg,
                    actor_raw,
                    SwarmOffsetTable_GetEntry(model_table, 3)
                );
            }
        }
    }
}

void RenderMesh_Update_0056(void *actor_raw, f32 offset_x, s32 offset_y_bits, f32 offset_z, s32 anim_param_a, s32 anim_param_b) {
    RenderMeshActor *actor = actor_raw;
    Vec3f world_pos;
    RenderMeshByteSlot *param_a_ptr;
    RenderMeshByteSlot *param_b_ptr;

    if ((actor->status_flags & RENDER_MESH_FLAG_ORIENT_LOCKED) != 0U) {
        Vec3f local_offset;

        local_offset.x = -offset_x;
        memcpy(&local_offset.y, &offset_y_bits, sizeof(local_offset.y));
        local_offset.z = -offset_z;
        Math_Calc_0022(&actor->sub_obj_1bc->mtx_owner->mtx_150, &local_offset, &world_pos);
    } else {
        Vec3f rotated_offset;
        s32 offset_x_bits;
        s32 offset_z_bits;

        memcpy(&offset_x_bits, &offset_x, sizeof(offset_x_bits));
        memcpy(&offset_z_bits, &offset_z, sizeof(offset_z_bits));
        RenderMesh_Update_0057(&rotated_offset, actor_raw, offset_x_bits, offset_y_bits, offset_z_bits);
        Math_Calc_0006(&world_pos, &actor->pos, &rotated_offset);
    }

    param_a_ptr = (RenderMeshByteSlot *)(uintptr_t)(u32)anim_param_a;
    param_b_ptr = (RenderMeshByteSlot *)(uintptr_t)(u32)anim_param_b;

    AnimPose_Update_0171(actor_raw, world_pos.x, world_pos.y, world_pos.z, param_a_ptr, param_b_ptr, 1, 1);
}

s32 RenderMesh_Update_0057(void *out_pos_raw, void *actor_raw, s32 offset_x_bits, s32 offset_y_bits, s32 offset_z_bits) {
    Vec3f *out_pos = out_pos_raw;
    Quat4f orient_quat;
    Matrix4f rot_mtx;
    Vec3f local_offset;
    Vec3f rotated_offset;

    memcpy(&local_offset.x, &offset_x_bits, sizeof(local_offset.x));
    memcpy(&local_offset.y, &offset_y_bits, sizeof(local_offset.y));
    memcpy(&local_offset.z, &offset_z_bits, sizeof(local_offset.z));

    RenderMesh_Update_0028(&orient_quat, actor_raw);
    Math_Calc_0054(&orient_quat, &rot_mtx);
    Math_Calc_0022(&rot_mtx, &local_offset, &rotated_offset);

    *out_pos = rotated_offset;
    return (s32)(uintptr_t)out_pos_raw;
}

s32 RenderMesh_Update_0058(void *actor_raw) {
    const RenderMeshActor *actor = actor_raw;
    const RenderMeshTriRef *tri = actor->tri_10;
    f32 y0;
    f32 y1;
    f32 y2;
    f32 max_y;
    f32 min_y;
    f32 actor_y;
    f32 sin_yaw;
    f32 cos_yaw;
    Vec3f normal;
    f32 dot;

    if (tri == NULL) {
        return 0;
    }

    y0 = tri->v0->y;
    y1 = tri->v1->y;
    y2 = tri->v2->y;

    max_y = (y0 > y1) ? y0 : y1;
    if (y2 > max_y) {
        max_y = y2;
    }

    min_y = (y1 < y0) ? y1 : y0;
    if (y2 < min_y) {
        min_y = y2;
    }

    actor_y = actor->pos.y;
    if (actor_y > max_y || actor_y < min_y) {
        return 0;
    }

    sin_yaw = sinf(actor->yaw);
    cos_yaw = cosf(actor->yaw);
    ActorFx_Update_0025(&normal, actor->tri_10);

    dot = (normal.x * (-sin_yaw)) + (normal.z * (-cos_yaw));
    if ((f64)dot < 0.0) {
        return 1;
    }
    return 0;
}

f32 RenderMesh_Calc_0059(void) {
    return 1.0f;
}

void RenderMesh_Update_0060(s32 actor_addr) {
    RenderMeshActor *actor = (RenderMeshActor *)(uintptr_t)(u32)actor_addr;

    WorldEvt_Update_0028(actor, actor->world_evt_150);
}

u8 RenderMesh_Update_0061(void *anim_obj_raw) {
    s32 handle_addr = RenderMesh_Update_0064(anim_obj_raw);
    u8 result = 0xFFU;

    if (handle_addr != 0) {
        SwarmOffsetTable **handle = (SwarmOffsetTable **)(uintptr_t)(u32)handle_addr;
        SwarmOffsetTable *slot3 = SwarmOffsetTable_GetEntry(*handle, 3);
        SwarmOffsetTable *slot0 = SwarmOffsetTable_GetEntry(slot3, 0);
        const RenderMeshModelMeta *meta = SwarmOffsetTable_GetEntry(slot0, 1);

        result = meta->meta_byte_66;
        Boot_Update_0015(0, handle);
    }

    return result;
}

f32 RenderMesh_Update_0062(void *transform_raw) {
    const RenderMeshActorTransform *transform = transform_raw;
    f32 sx = transform->scale.x;
    f32 sy = transform->scale.y;
    f32 sz = transform->scale.z;

    return sqrtf(((sx * sx) + (sy * sy) + (sz * sz)) * RENDER_MESH_INV_THREE);
}

f32 RenderMesh_Update_0063(void *anim_obj_raw) {
    const RenderMeshAnimObject *anim_obj = anim_obj_raw;
    f32 result = 1.0f;

    if ((anim_obj->flags & RENDER_MESH_FLAG_ANIM_INFO) != 0U) {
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

        if (handle_addr != 0) {
            SwarmOffsetTable **handle = (SwarmOffsetTable **)(uintptr_t)(u32)handle_addr;
            const RenderMeshAnimInfoHeader *info = SwarmOffsetTable_GetEntry(*handle, 0);

            result = ActorFx_Calc_0066((s32)info->anim_fx_id);
            Boot_Update_0015(0, handle);
        }
    }

    return result;
}

s32 RenderMesh_Update_0064(void *anim_obj_raw) {
    const RenderMeshAnimObject *anim_obj = anim_obj_raw;

    return Boot_Update_0003(
        0,
        anim_obj->geom_rom_addr,
        anim_obj->geom_rom_size,
        0,
        0,
        (s32)(uintptr_t)&CoreCtx_Update_0011,
        "anim geometry",
        0
    );
}

void RenderMesh_Update_0065(void *anim_obj_raw) {
    const RenderMeshAnimObject *anim_obj = anim_obj_raw;
    s32 handle_addr = Boot_Update_0003(
        0,
        anim_obj->geom_rom_addr,
        anim_obj->geom_rom_size,
        0,
        0,
        (s32)(uintptr_t)&CoreCtx_Update_0011,
        "anim geometry",
        0
    );

    if (handle_addr != 0) {
        SwarmOffsetTable **handle = (SwarmOffsetTable **)(uintptr_t)(u32)handle_addr;

        CoreCtx_Update_0020(handle);
        Boot_Update_0015(0, handle);
    }
}
