/* Sorted draw-bucket flushing, direct and queued model rendering, state resets, and texture preloading. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/draw_bucket_model_flush.h"

#define CORE_CTX_MIN_DL_HEADROOM       0xBB8U
#define CORE_CTX_MAX_QUEUED_INSTANCES  0x20U
#define CORE_CTX_MAX_QUEUED_MODELS     0x100U
#define CORE_CTX_SIMP_INDEX_BYTES      0x18

#define CORE_CTX_MAT_FLAG_CLAMP_OTHER  0x2000U
#define CORE_CTX_MAT_FLAG_DEFERRED     0x4000U

#define CORE_CTX_GEOM_MODE_OUTLINE     0x00220404U
#define CORE_CTX_OTHERMODE_L_OUTLINE   0x00104E50U
#define CORE_CTX_OTHERMODE_L_OVERLAY   0x0C184F50U
#define CORE_CTX_COMBINE_OUTLINE_W0    0xFCFFFFFFU
#define CORE_CTX_COMBINE_OUTLINE_W1    0xFFFDF6FBU

#define CORE_RDP_CMD_PIPESYNC          0xE7000000U
#define CORE_RDP_CMD_OTHERMODE_H_CLR   0xE3000F00U
#define CORE_RDP_CMD_OTHERMODE_H_SET   0xE3001001U
#define CORE_RDP_CMD_OTHERMODE_L       0xE200001CU
#define CORE_RDP_CMD_SETPRIMCOLOR      0xFA000000U
#define CORE_RDP_CMD_GEOM_CLEAR_MASK   0xD9D8FBFBU
#define CORE_RDP_CMD_GEOM_ALL_MASK     0xD9FFFFFFU

#define CORE_RSP_CMD_TEXTURE_OFF       0xD7000002U
#define CORE_RSP_CMD_TEXTURE_WRAP      0xD7002802U
#define CORE_RSP_CMD_TEXTURE_HALF      0xD7FF0002U
#define CORE_RSP_CMD_MTX_LOAD          0xDA380003U
#define CORE_RSP_CMD_NUMLIGHT          0xDB020000U
#define CORE_RSP_CMD_MTX_PUSH          0xDB060004U
#define CORE_RSP_CMD_SEGMENT_02        0xDB060008U
#define CORE_RSP_CMD_LIGHT_0           0xDC08060AU
#define CORE_RSP_CMD_LIGHT_1           0xDC08090AU
#define CORE_RSP_CMD_DL                0xDE000000U

static u32 CoreCtx_ReadWordGlobal(void *global_buf) {
    const CoreCtxWordSlot *slot = global_buf;
    return slot->value;
}

static void CoreCtx_WriteWordGlobal(void *global_buf, u32 value) {
    CoreCtxWordSlot *slot = global_buf;
    slot->value = value;
}

static void CoreCtx_EmitRdpCmd(u32 w0, u32 w1) {
    CoreCtxRdpCommand *cmd = (CoreCtxRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static s32 CoreCtx_HasDlHeadroom(void) {
    const CoreCtxRenderTarget *render_target = (const CoreCtxRenderTarget *)(uintptr_t)gCoreState_0112;
    u32 used_cmds = (gBootState_0044 - render_target->dl_base_addr) >> 3;
    u32 max_cmds = CoreCtx_ReadWordGlobal(kCoreTable_0034);

    return (u32)(max_cmds - used_cmds) >= CORE_CTX_MIN_DL_HEADROOM;
}

static void CoreCtx_EmitMatrixAndLights(u32 mtx_addr, u32 push_mtx, u32 lights_addr) {
    if (lights_addr != 0U) {
        CoreCtx_EmitRdpCmd(CORE_RSP_CMD_NUMLIGHT, 0x18U);
        CoreCtx_EmitRdpCmd(CORE_RSP_CMD_LIGHT_0, lights_addr + 8U);
        CoreCtx_EmitRdpCmd(CORE_RSP_CMD_LIGHT_1, lights_addr);
    }
    CoreCtx_EmitRdpCmd((push_mtx != 0U) ? CORE_RSP_CMD_MTX_PUSH : CORE_RSP_CMD_MTX_LOAD, mtx_addr);
}

static void CoreCtx_EmitMatrixThenLights(u32 mtx_addr, u32 push_mtx, u32 lights_addr) {
    CoreCtx_EmitRdpCmd((push_mtx != 0U) ? CORE_RSP_CMD_MTX_PUSH : CORE_RSP_CMD_MTX_LOAD, mtx_addr);
    if (lights_addr != 0U) {
        CoreCtx_EmitRdpCmd(CORE_RSP_CMD_NUMLIGHT, 0x18U);
        CoreCtx_EmitRdpCmd(CORE_RSP_CMD_LIGHT_0, lights_addr + 8U);
        CoreCtx_EmitRdpCmd(CORE_RSP_CMD_LIGHT_1, lights_addr);
    }
}

static void CoreCtx_EmitBucketDrawNodes(const CoreCtxMaterialBucket *bucket, s32 emit_tex_scale) {
    const CoreCtxDrawNode *node = bucket->draw_head;
    u16 prev_tex_s = 0U;
    u16 prev_tex_t = 0U;

    while (node != NULL) {
        CoreCtx_EmitMatrixAndLights(node->mtx_addr, node->push_mtx, node->lights_addr);
        CoreCtx_EmitRdpCmd(CORE_RSP_CMD_SEGMENT_02, node->vtx_base);

        if (emit_tex_scale != 0 && node->tex_s != 0U) {
            if (prev_tex_s != node->tex_s || prev_tex_t != node->tex_t) {
                u32 tex_cmd = ((bucket->mat_desc->flags & CORE_CTX_MAT_FLAG_CLAMP_OTHER) != 0U)
                                  ? CORE_RSP_CMD_TEXTURE_WRAP
                                  : CORE_RSP_CMD_TEXTURE_OFF;

                CoreCtx_EmitRdpCmd(tex_cmd, ((u32)node->tex_s << 16) | (u32)node->tex_t);
            }
            prev_tex_s = node->tex_s;
            prev_tex_t = node->tex_t;
        }

        CoreCtx_EmitRdpCmd(CORE_RSP_CMD_DL, node->dl_addr);
        node = node->next;
    }

    if (emit_tex_scale != 0 && (bucket->mat_desc->flags & CORE_CTX_MAT_FLAG_CLAMP_OTHER) != 0U) {
        CoreCtx_EmitRdpCmd(CORE_RDP_CMD_OTHERMODE_H_CLR, 0U);
    }
}

static void CoreCtx_EmitGroupDisplayLists(SwarmOffsetTable *group_table) {
    s32 submesh_count = (s32)group_table->count;
    s32 sub_idx;

    for (sub_idx = 0; sub_idx < submesh_count; sub_idx++) {
        SwarmOffsetTable *submesh = SwarmOffsetTable_GetEntry(group_table, sub_idx);
        void *dl_addr;

        (void)SwarmOffsetTable_GetEntry(submesh, 0);
        dl_addr = SwarmOffsetTable_GetEntry(submesh, 1);
        CoreCtx_EmitRdpCmd(CORE_RSP_CMD_DL, (u32)(uintptr_t)dl_addr);
    }
}

static void CoreCtx_QueueModelInstance(
    void *model_handle_ptr,
    s32 mtx_addr,
    s32 push_mtx,
    s32 lights_addr,
    s32 vtx_override,
    s32 group_index,
    s32 anim_frame
) {
    SwarmOffsetTable **model_handle = model_handle_ptr;
    SwarmOffsetTable **prev_handle = (SwarmOffsetTable **)(uintptr_t)gResetFlagD;
    SwarmOffsetTable *mesh_groups = SwarmOffsetTable_GetEntry(*model_handle, 2);
    void *inst_pool_raw = &gCoreState_0076;
    CoreCtxQueuedDrawInstance *inst_pool = inst_pool_raw;
    CoreCtxQueuedDrawInstance *inst;

    if (group_index < 0 || group_index >= (s32)mesh_groups->count) {
        return;
    }

    if (prev_handle != model_handle
        || gCoreState_0063 != group_index
        || gCoreState_0061 != anim_frame
        || gResetFlagG == CORE_CTX_MAX_QUEUED_INSTANCES) {
        void *handles_raw = gCoreState_0075;
        u32 *handles = handles_raw;

        CoreCtx_Update_0005();
        if (gResetFlagI == CORE_CTX_MAX_QUEUED_MODELS) {
            return;
        }
        Boot_Update_0014(model_handle_ptr);
        handles[gResetFlagI] = (u32)(uintptr_t)model_handle_ptr;
        gResetFlagI++;
    }

    gResetFlagD = (u32)(uintptr_t)model_handle_ptr;
    gCoreState_0063 = group_index;
    gCoreState_0061 = anim_frame;

    inst = &inst_pool[gResetFlagG];
    gResetFlagG++;
    inst->mtx_addr = (u32)mtx_addr;
    inst->push_mtx = (u32)push_mtx;
    inst->lights_addr = (u32)lights_addr;
    inst->vtx_base = (u32)vtx_override;
}

static void CoreCtx_QueueSimpObject(
    s32 object_rom_addr,
    s32 mtx_addr,
    s32 lights_addr,
    s32 group_index,
    s32 anim_frame,
    s32 load_flags
) {
    SwarmOffsetTable **index_handle = (SwarmOffsetTable **)(uintptr_t)(u32)Boot_Update_0003(
        0,
        object_rom_addr,
        CORE_CTX_SIMP_INDEX_BYTES,
        0,
        0,
        0,
        "simp object index",
        load_flags
    );

    if (index_handle != NULL) {
        u32 geom_size = 0U;
        CoreCtxByteSlot *rom_base_ptr = (CoreCtxByteSlot *)(uintptr_t)(u32)object_rom_addr;
        void *geom_rom_ptr = SwarmOffsetTable_GetEntryWithSize(*index_handle, rom_base_ptr, 1, &geom_size);
        SwarmOffsetTable **geom_handle = (SwarmOffsetTable **)(uintptr_t)(u32)Boot_Update_0003(
            0,
            (s32)(uintptr_t)geom_rom_ptr,
            (s32)geom_size,
            0,
            0,
            (s32)(uintptr_t)&CoreCtx_Update_0010,
            "geometry",
            load_flags
        );

        if (geom_handle != NULL) {
            CoreCtx_QueueModelInstance(geom_handle, mtx_addr, 0, lights_addr, 0, group_index, anim_frame);
            Boot_Update_0015(0, geom_handle);
        }
        Boot_Update_0015(0, index_handle);
    }
}

void CoreCtx_Update_0006(u16 unused_mode) {
    CoreCtxMaterialBucket *bucket = (CoreCtxMaterialBucket *)(uintptr_t)gResetFlagB;
    CoreCtxMaterialBucket *deferred_head = NULL;

    (void)unused_mode;

    while (bucket != NULL) {
        CoreCtxMaterialBucket *next_bucket = bucket->next;

        if (bucket->draw_head != NULL
            && Boot_Dispatch_0065(bucket->mat_desc, (s8)(bucket->sort_key & 0xFFU), 0U) != 0) {
            CoreCtx_EmitBucketDrawNodes(bucket, 1);

            if ((bucket->mat_desc->flags & CORE_CTX_MAT_FLAG_DEFERRED) != 0U) {
                bucket->next = deferred_head;
                deferred_head = bucket;
            }
        }
        bucket = next_bucket;
    }

    if (deferred_head != NULL) {
        CoreCtx_Update_0001();
        for (bucket = deferred_head; bucket != NULL; bucket = bucket->next) {
            if (bucket->draw_head != NULL) {
                CoreCtx_EmitRdpCmd(CORE_RDP_CMD_SETPRIMCOLOR, (u32)bucket->mat_desc->env_a);
                CoreCtx_EmitBucketDrawNodes(bucket, 0);
            }
        }
    }

    for (bucket = (CoreCtxMaterialBucket *)(uintptr_t)gResetFlagH; bucket != NULL; bucket = bucket->next) {
        if (bucket->draw_head != NULL
            && Boot_Dispatch_0065(bucket->mat_desc, (s8)(bucket->sort_key & 0xFFU), 0U) != 0) {
            CoreCtx_EmitBucketDrawNodes(bucket, 1);
        }
    }
}

void CoreCtx_Update_0007(
    s32 prim_alpha,
    void *model_handle_ptr,
    s32 mtx_addr,
    s32 push_mtx,
    s32 lights_addr,
    void *vtx_override,
    s32 group_index
) {
    SwarmOffsetTable **model_handle = model_handle_ptr;
    SwarmOffsetTable *model_table;
    SwarmOffsetTable *mesh_groups;
    SwarmOffsetTable *group_table;
    void *vtx_seg_base;

    if (CoreCtx_HasDlHeadroom() == 0) {
        return;
    }

    model_table = *model_handle;
    mesh_groups = SwarmOffsetTable_GetEntry(model_table, 2);
    if (group_index < 0 || group_index >= (s32)mesh_groups->count) {
        return;
    }

    Boot_Update_0020(NULL, model_handle_ptr);
    CoreCtx_EmitMatrixThenLights((u32)mtx_addr, (u32)push_mtx, (u32)lights_addr);

    vtx_seg_base = (vtx_override != NULL) ? vtx_override : SwarmOffsetTable_GetEntry(model_table, 0);
    CoreCtx_EmitRdpCmd(CORE_RSP_CMD_SEGMENT_02, (u32)(uintptr_t)vtx_seg_base);

    group_table = SwarmOffsetTable_GetEntry(mesh_groups, group_index);
    gStageClearIndexB = -1;
    gStageClearIndexA = -1;

    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_PIPESYNC, 0U);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_OTHERMODE_H_SET, 0U);
    CoreCtx_EmitRdpCmd(CORE_RSP_CMD_TEXTURE_HALF, 0x80008000U);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_SETPRIMCOLOR, (u32)(prim_alpha & 0xFF));
    CoreCtx_EmitRdpCmd(CORE_CTX_COMBINE_OUTLINE_W0, CORE_CTX_COMBINE_OUTLINE_W1);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_OTHERMODE_L,
                       CoreCtx_ReadWordGlobal(kBootTable_0017) | CORE_CTX_OTHERMODE_L_OUTLINE);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_GEOM_CLEAR_MASK, 0U);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_GEOM_ALL_MASK,
                       CoreCtx_ReadWordGlobal(kBootTable_0015) | CORE_CTX_GEOM_MODE_OUTLINE);

    CoreCtx_EmitGroupDisplayLists(group_table);

    gStageClearIndexA = -1;
    gStageClearIndexB = -1;
}

void CoreCtx_Update_0008(
    void *model_handle_ptr,
    s32 mtx_addr,
    s32 push_mtx,
    s32 lights_addr,
    void *vtx_override,
    s32 group_index,
    s32 anim_frame
) {
    SwarmOffsetTable **model_handle = model_handle_ptr;
    SwarmOffsetTable *model_table;
    SwarmOffsetTable *mesh_groups;
    SwarmOffsetTable *group_table;
    void *vtx_seg_base;

    if (CoreCtx_HasDlHeadroom() == 0) {
        return;
    }

    if (Boot_Dispatch_0065(&gCoreState_0116, (s8)anim_frame, 0U) == 0) {
        return;
    }

    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_OTHERMODE_L, CORE_CTX_OTHERMODE_L_OVERLAY);
    Boot_Get_0062(2);

    CoreCtx_EmitMatrixThenLights((u32)mtx_addr, (u32)push_mtx, (u32)lights_addr);
    Boot_Update_0020(NULL, model_handle_ptr);

    model_table = *model_handle;
    vtx_seg_base = (vtx_override != NULL) ? vtx_override : SwarmOffsetTable_GetEntry(model_table, 0);
    CoreCtx_EmitRdpCmd(CORE_RSP_CMD_SEGMENT_02, (u32)(uintptr_t)vtx_seg_base);

    mesh_groups = SwarmOffsetTable_GetEntry(model_table, 2);
    group_table = SwarmOffsetTable_GetEntry(mesh_groups, group_index);
    CoreCtx_EmitGroupDisplayLists(group_table);
}

void CoreCtx_Update_0009(void *unused_ctx, void *req_handle_ptr) {
    (void)unused_ctx;
    CoreCtx_Update_0003(req_handle_ptr, 0, 0);
}

void CoreCtx_Update_0010(void *unused_ctx, void *req_handle_ptr) {
    (void)unused_ctx;
    CoreCtx_Update_0003(req_handle_ptr, 0, 0);
}

void CoreCtx_Update_0011(void *unused_ctx, void *req_handle_ptr) {
    (void)unused_ctx;
    CoreCtx_Update_0003(req_handle_ptr, 1, 1);
}

void CoreCtx_Update_0012(void *model_handle_ptr, f32 phase_delta) {
    SwarmOffsetTable **model_handle = model_handle_ptr;
    SwarmOffsetTable *model_table = *model_handle;
    CoreCtxMorphAnimState *anim_state = SwarmOffsetTable_GetEntry(model_table, 6);
    u32 current_tag = CoreCtx_ReadWordGlobal(kCoreTable_0017);

    if (anim_state->frame_tag != current_tag) {
        anim_state->phase += phase_delta;
        CoreCtx_Update_0002(model_table, anim_state->phase);
    }
}

void CoreCtx_Update_0013(void) {
    SwarmGlobals_ClearIndices();
    if (CoreCtx_ReadWordGlobal(kCoreTable_0008) != 0U) {
        CoreCtx_WriteWordGlobal(kBootTable_0015, 0x00010000U);
        CoreCtx_WriteWordGlobal(kBootTable_0016, 0xC4000000U);
        CoreCtx_WriteWordGlobal(kBootTable_0017, 0xC8000000U);
    } else {
        CoreCtx_WriteWordGlobal(kBootTable_0015, 0U);
        CoreCtx_WriteWordGlobal(kBootTable_0016, 0x0C080000U);
        CoreCtx_WriteWordGlobal(kBootTable_0017, 0x0C080000U);
    }
}

void SwarmGlobals_ClearIndices(void) {
    gStageClearIndexA = -1;
    gStageClearIndexB = -1;
}

void SwarmGlobals_ResetState(void) {
    gResetFlagD = 0U;
    gResetFlagG = 0U;
    gResetFlagE = 0U;
    gResetFlagC = 0U;
    gResetFlagI = 0U;
    gResetFlagB = 0U;
    gResetFlagA = 0U;
    gResetFlagH = 0U;
    gResetFlagF = 0U;
}

void CoreCtx_Update_0014(void) {
    void *handles_raw = gCoreState_0075;
    const u32 *handles = handles_raw;
    s32 i;

    CoreCtx_Update_0005();
    CoreCtx_Update_0006(0U);

    for (i = 0; i < (s32)gResetFlagI; i++) {
        SwarmOffsetTable **model_handle = (SwarmOffsetTable **)(uintptr_t)handles[i];

        Boot_Update_0020(NULL, model_handle);
        Boot_Update_0015(0, model_handle);
    }
}

void CoreCtx_Update_0015(
    void *model_handle_ptr,
    s32 mtx_addr,
    s32 push_mtx,
    s32 lights_addr,
    s32 vtx_override,
    s32 group_index,
    s32 anim_frame
) {
    CoreCtx_QueueModelInstance(model_handle_ptr, mtx_addr, push_mtx, lights_addr, vtx_override, group_index, anim_frame);
}

void CoreCtx_Update_0016(s32 object_rom_addr, s32 mtx_addr, s32 lights_addr, s32 group_index, s32 anim_frame) {
    CoreCtx_QueueSimpObject(object_rom_addr, mtx_addr, lights_addr, group_index, anim_frame, 1);
}

void CoreCtx_Update_0017(s32 object_rom_addr, s32 mtx_addr, s32 lights_addr, s32 group_index, s32 anim_frame) {
    CoreCtx_QueueSimpObject(object_rom_addr, mtx_addr, lights_addr, group_index, anim_frame, 0);
}

void CoreCtx_Update_0018(
    void *mat_desc,
    s32 other_mode,
    void *model_handle_ptr,
    s32 mtx_addr,
    s32 push_mtx,
    s32 lights_addr,
    void *vtx_override,
    s32 group_index,
    s32 anim_frame
) {
    SwarmOffsetTable **model_handle = model_handle_ptr;
    SwarmOffsetTable *model_table;
    SwarmOffsetTable *mesh_groups;
    SwarmOffsetTable *group_table;
    void *vtx_seg_base;

    if (CoreCtx_HasDlHeadroom() == 0) {
        return;
    }

    if (Boot_Dispatch_0065(mat_desc, (s8)anim_frame, 0U) == 0) {
        return;
    }

    CoreCtx_EmitMatrixThenLights((u32)mtx_addr, (u32)push_mtx, (u32)lights_addr);
    if (other_mode != -1) {
        Boot_Get_0063(other_mode);
    }
    Boot_Update_0020(NULL, model_handle_ptr);

    model_table = *model_handle;
    vtx_seg_base = (vtx_override != NULL) ? vtx_override : SwarmOffsetTable_GetEntry(model_table, 0);
    CoreCtx_EmitRdpCmd(CORE_RSP_CMD_SEGMENT_02, (u32)(uintptr_t)vtx_seg_base);

    mesh_groups = SwarmOffsetTable_GetEntry(model_table, 2);
    group_table = SwarmOffsetTable_GetEntry(mesh_groups, group_index);
    CoreCtx_EmitGroupDisplayLists(group_table);
}

void CoreCtx_Update_0019(void *model_handle_ptr) {
    SwarmOffsetTable **model_handle = model_handle_ptr;
    SwarmOffsetTable *mesh_groups = SwarmOffsetTable_GetEntry(*model_handle, 2);
    s32 group_count = (s32)mesh_groups->count;
    s32 group_idx;

    for (group_idx = 0; group_idx < group_count; group_idx++) {
        SwarmOffsetTable *group_table = SwarmOffsetTable_GetEntry(mesh_groups, group_idx);
        s32 submesh_count = (s32)group_table->count;
        s32 sub_idx;

        for (sub_idx = 0; sub_idx < submesh_count; sub_idx++) {
            SwarmOffsetTable *submesh = SwarmOffsetTable_GetEntry(group_table, sub_idx);
            CoreCtxBucketMatDesc *mat_desc = SwarmOffsetTable_GetEntry(submesh, 0);

            if (mat_desc->tex_id_hi != 0U) {
                void *tex_handle = Boot_Update_0058(&mat_desc->tex_id_hi);

                if (tex_handle != NULL) {
                    Boot_Update_0015(0, tex_handle);
                }
            }
        }
    }
}
