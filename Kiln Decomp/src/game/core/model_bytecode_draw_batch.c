/* Display-list setup, vertex morph interpolation, model bytecode compilation, and sorted draw batching. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/model_bytecode_draw_batch.h"

#define CORE_CTX_MIN_DL_HEADROOM       0xBB8U
#define CORE_CTX_MAX_MATERIAL_BUCKETS  0xC8U
#define CORE_CTX_MAX_DRAW_NODES        0x258U
#define CORE_CTX_BOOT_MODE_TEXTURE_ENV 0x1D

#define CORE_CTX_GEOM_MODE_BASE        0x00260404U
#define CORE_CTX_MAT_TRANSLUCENT_MASK  0x00000700U
#define CORE_CTX_SEG01_BASE            0x01000000U
#define CORE_CTX_SEG02_BASE            0x02000000U

#define CORE_RDP_CMD_SETTIMG_16        0xFD900000U
#define CORE_RDP_CMD_SETTILE_LOAD      0xF5900000U
#define CORE_RDP_CMD_LOADSYNC          0xE6000000U
#define CORE_RDP_CMD_LOADBLOCK         0xF3000000U
#define CORE_RDP_CMD_PIPESYNC          0xE7000000U
#define CORE_RDP_CMD_SETTILE_DRAW      0xF5800400U
#define CORE_RDP_CMD_SETTILESIZE       0xF2000000U
#define CORE_RDP_CMD_TEXTURE           0xD7000002U
#define CORE_RDP_CMD_OTHERMODE_H       0xE3001001U
#define CORE_RDP_CMD_GEOM_ALL_MASK     0xD9FFFFFFU

#define CORE_RSP_CMD_VTX               0x01000000U
#define CORE_RSP_CMD_MODIFYVTX         0x02140000U
#define CORE_RSP_CMD_TRI1              0x05000000U
#define CORE_RSP_CMD_TRI2              0x06000000U
#define CORE_RSP_CMD_TEX_SCALE         0xDA380003U
#define CORE_RSP_CMD_MTX_PUSH          0xDB060004U
#define CORE_RSP_CMD_SEGMENT_02        0xDB060008U
#define CORE_RSP_CMD_NUMLIGHT          0xDB020000U
#define CORE_RSP_CMD_LIGHT_0           0xDC08060AU
#define CORE_RSP_CMD_LIGHT_1           0xDC08090AU
#define CORE_RSP_CMD_DL                0xDE000000U
#define CORE_RSP_CMD_ENDDL             0xDF000000U

#define CORE_DL_BYTECODE_TRI_BIT       0x80U
#define CORE_DL_BYTECODE_OP_MASK       0x60U
#define CORE_DL_BYTECODE_OP_VTX        0x20U
#define CORE_DL_BYTECODE_OP_TEXTURE    0x40U
#define CORE_DL_BYTECODE_OP_MODVTX     0x60U
#define CORE_SUBMESH_HEADER_SIZE       0x30

static u32 CoreCtx_ReadWordGlobal(void *global_buf) {
    const CoreWordSlot *slot = global_buf;
    return slot->value;
}

static void CoreCtx_EmitRdpCmd(u32 w0, u32 w1) {
    CoreRdpCommand *cmd = (CoreRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static s32 CoreCtx_AlignTableSize(s32 entry_count) {
    return ((entry_count * 4) + 0xF) & ~7;
}

static s32 CoreCtx_MeasureCompiledDlBytes(const u8 *bytecode) {
    s32 dl_bytes = 0;

    while (*bytecode != 0U) {
        u8 op = *bytecode;

        if ((op & CORE_DL_BYTECODE_TRI_BIT) != 0U) {
            bytecode += 2;
            dl_bytes += 8;
            if ((*bytecode & CORE_DL_BYTECODE_TRI_BIT) != 0U) {
                bytecode += 2;
            }
        } else {
            switch (op & CORE_DL_BYTECODE_OP_MASK) {
            case CORE_DL_BYTECODE_OP_VTX:
            case CORE_DL_BYTECODE_OP_TEXTURE:
                bytecode += 2;
                dl_bytes += 8;
                break;
            case CORE_DL_BYTECODE_OP_MODVTX:
                bytecode += 5;
                dl_bytes += 8;
                break;
            default:
                break;
            }
        }
    }

    return dl_bytes;
}

static CoreRdpCommand *CoreCtx_CompileSubmeshDl(
    const u8 *bytecode,
    CoreRdpCommand *dl_cur,
    const u8 *vtx_base,
    const u8 *vtx_seg_base,
    s32 *vtx_cursor_io
) {
    while (*bytecode != 0U) {
        u8 op = *bytecode;

        if ((op & CORE_DL_BYTECODE_TRI_BIT) != 0U) {
            u32 tri0 = ((u32)bytecode[0] << 8) | (u32)bytecode[1];
            u32 v0 = (tri0 >> 10) & 0x1FU;
            u32 v1 = (tri0 >> 5) & 0x1FU;
            u32 v2 = tri0 & 0x1FU;

            bytecode += 2;
            if ((*bytecode & CORE_DL_BYTECODE_TRI_BIT) != 0U) {
                u32 tri1 = ((u32)bytecode[0] << 8) | (u32)bytecode[1];

                bytecode += 2;
                dl_cur->w0 = CORE_RSP_CMD_TRI2 | (v0 << 17) | (v1 << 9) | (v2 << 1);
                dl_cur->w1 = (((tri1 >> 9) & 0x3EU) << 16) | ((tri1 << 4) & 0x3E00U) | ((tri1 & 0x1FU) << 1);
            } else {
                dl_cur->w0 = CORE_RSP_CMD_TRI1 | (v0 << 17) | (v1 << 9) | (v2 << 1);
                dl_cur->w1 = 0U;
            }
            dl_cur++;
        } else {
            switch (op & CORE_DL_BYTECODE_OP_MASK) {
            case CORE_DL_BYTECODE_OP_VTX: {
                u32 vtx_op = ((u32)bytecode[0] << 8) | (u32)bytecode[1];
                s32 vtx_idx = (s32)((vtx_op >> 5) & 0x1FU);
                s32 vtx_num = (s32)(vtx_op & 0x1FU);
                u32 seg_offset;

                bytecode += 2;
                if (vtx_num == 0) {
                    vtx_num = 0x20;
                }
                seg_offset = (u32)((&vtx_base[*vtx_cursor_io * 0x10]) - vtx_seg_base);
                *vtx_cursor_io += vtx_num;
                dl_cur->w0 = CORE_RSP_CMD_VTX | ((u32)vtx_num << 12) | ((u32)(vtx_idx + vtx_num) << 1);
                dl_cur->w1 = CORE_CTX_SEG02_BASE + seg_offset;
                dl_cur++;
                break;
            }
            case CORE_DL_BYTECODE_OP_TEXTURE: {
                u32 tex_param = bytecode[1];

                bytecode += 2;
                dl_cur->w0 = CORE_RSP_CMD_TEX_SCALE;
                dl_cur->w1 = CORE_CTX_SEG01_BASE + (tex_param << 6);
                dl_cur++;
                break;
            }
            case CORE_DL_BYTECODE_OP_MODVTX: {
                u32 word_arg = ((u32)bytecode[1] << 24)
                             | ((u32)bytecode[2] << 16)
                             | ((u32)bytecode[3] << 8)
                             | (u32)bytecode[4];

                bytecode += 5;
                dl_cur->w0 = CORE_RSP_CMD_MODIFYVTX | ((u32)(op & 0x1FU) << 1);
                dl_cur->w1 = word_arg;
                dl_cur++;
                break;
            }
            default:
                break;
            }
        }
    }

    dl_cur->w0 = CORE_RSP_CMD_ENDDL;
    dl_cur->w1 = 0U;
    return dl_cur;
}

static CoreMaterialBucket *CoreCtx_FindOrParentBucket(u32 root_addr, u32 sort_key) {
    CoreMaterialBucket *cur = (CoreMaterialBucket *)(uintptr_t)root_addr;
    CoreMaterialBucket *parent = NULL;

    while (cur != NULL) {
        parent = cur;
        if (cur->sort_key == sort_key) {
            return cur;
        }
        if (sort_key < cur->sort_key) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }

    return parent;
}

static void CoreCtx_InsertMaterialBucket(
    u32 *root_addr,
    u32 *head_addr,
    CoreMaterialBucket *parent,
    CoreMaterialBucket *bucket
) {
    bucket->left = NULL;
    bucket->right = NULL;

    if (parent == NULL) {
        *root_addr = (u32)(uintptr_t)bucket;
        *head_addr = (u32)(uintptr_t)bucket;
        bucket->prev = NULL;
        bucket->next = NULL;
        return;
    }

    if (bucket->sort_key < parent->sort_key) {
        parent->left = bucket;
        bucket->next = parent;
        bucket->prev = parent->prev;
        if (parent->prev != NULL) {
            parent->prev->next = bucket;
        }
        parent->prev = bucket;
        if (*head_addr == (u32)(uintptr_t)parent) {
            *head_addr = (u32)(uintptr_t)bucket;
        }
    } else {
        parent->right = bucket;
        bucket->next = parent->next;
        if (parent->next != NULL) {
            parent->next->prev = bucket;
        }
        bucket->prev = parent;
        parent->next = bucket;
    }
}

void CoreCtx_Update_0001(void) {
    u32 geom_flags;

    Boot_Step_0061();

    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_SETTIMG_16, (u32)(uintptr_t)kCoreTable_0007);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_SETTILE_LOAD, 0x07014050U);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_LOADSYNC, 0U);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_LOADBLOCK, 0x070FF400U);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_PIPESYNC, 0U);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_SETTILE_DRAW, 0x00014050U);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_SETTILESIZE, 0x0007C07CU);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_TEXTURE, 0x08000800U);
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_OTHERMODE_H, 0U);

    geom_flags = CoreCtx_ReadWordGlobal(kBootTable_0015) | CORE_CTX_GEOM_MODE_BASE;
    CoreCtx_EmitRdpCmd(CORE_RDP_CMD_GEOM_ALL_MASK, geom_flags);

    Boot_Get_0063(CORE_CTX_BOOT_MODE_TEXTURE_ENV);
}

void CoreCtx_Update_0002(void *model_table_ptr, f32 anim_phase) {
    SwarmOffsetTable *model_table = model_table_ptr;
    CoreMorphAnimState *anim_state = SwarmOffsetTable_GetEntry(model_table, 6);
    u32 current_tag = CoreCtx_ReadWordGlobal(kCoreTable_0017);
    SwarmOffsetTable *vtx_table;
    s32 frame_count;
    s32 keyframe_count;
    f32 keyframe_span;
    s32 frame_buf_idx;
    CoreMorphVertexFrame *dst_frame;
    s32 vertex_count;
    s32 base_idx;
    f32 frac;
    s32 weight_color_next;
    s32 weight_color_prev;
    s32 weight_pos_next;
    s32 weight_pos_prev;
    s32 src_counts[2];
    const CoreMorphVertex *src_verts[2];
    s32 pair_idx;
    s32 vtx_idx;

    if (anim_state->frame_tag == current_tag) {
        return;
    }

    anim_state->frame_tag = current_tag;
    vtx_table = SwarmOffsetTable_GetEntry(model_table, 0);
    frame_count = (s32)vtx_table->count;
    if (frame_count < 3) {
        return;
    }

    frame_buf_idx = (s32)CoreCtx_ReadWordGlobal(kBootTable_0027);
    dst_frame = SwarmOffsetTable_GetEntry(vtx_table, frame_buf_idx);
    vertex_count = dst_frame->vertex_count;

    keyframe_count = frame_count - 2;
    keyframe_span = (f32)keyframe_count;
    while (anim_phase < 0.0f) {
        anim_phase += keyframe_span;
    }
    while (anim_phase >= keyframe_span) {
        anim_phase -= keyframe_span;
    }

    anim_state->phase = anim_phase;
    base_idx = (s32)anim_phase;
    frac = anim_phase - (f32)base_idx;
    weight_color_next = (s32)(frac * 256.0f);
    weight_color_prev = 0x100 - weight_color_next;
    weight_pos_next = (s32)(frac * 65536.0f);
    weight_pos_prev = 0x10000 - weight_pos_next;

    for (pair_idx = 0; pair_idx < 2; pair_idx++) {
        s32 key_idx = ((base_idx + pair_idx) % keyframe_count) + 2;
        const CoreMorphVertexFrame *src_frame = SwarmOffsetTable_GetEntry(vtx_table, key_idx);

        src_counts[pair_idx] = src_frame->vertex_count;
        src_verts[pair_idx] = src_frame->vertices;
    }

    if (src_counts[0] != vertex_count || src_counts[1] != vertex_count) {
        return;
    }

    for (vtx_idx = 0; vtx_idx < vertex_count; vtx_idx++) {
        const CoreMorphVertex *v_prev = &src_verts[0][vtx_idx];
        const CoreMorphVertex *v_next = &src_verts[1][vtx_idx];
        CoreMorphVertex *v_dst = &dst_frame->vertices[vtx_idx];

        v_dst->x = (s16)(((v_prev->x * weight_pos_prev) + (v_next->x * weight_pos_next)) >> 16);
        v_dst->y = (s16)(((v_prev->y * weight_pos_prev) + (v_next->y * weight_pos_next)) >> 16);
        v_dst->z = (s16)(((v_prev->z * weight_pos_prev) + (v_next->z * weight_pos_next)) >> 16);
        v_dst->nx = (s8)(((v_prev->nx * weight_color_prev) + (v_next->nx * weight_color_next)) >> 8);
        v_dst->ny = (s8)(((v_prev->ny * weight_color_prev) + (v_next->ny * weight_color_next)) >> 8);
        v_dst->nz = (s8)(((v_prev->nz * weight_color_prev) + (v_next->nz * weight_color_next)) >> 8);
    }
}

void CoreCtx_Update_0003(void *req_handle_ptr, s32 include_extra_tables, s32 append_sentinel) {
    CoreCtxAllocSlot **req_handle = req_handle_ptr;
    SwarmOffsetTable *src_root;
    SwarmOffsetTable *vtx_tables_src;
    void *mat_block_src;
    SwarmOffsetTable *mesh_groups_src;
    void *extra_src_0 = NULL;
    void *extra_src_1 = NULL;
    void *extra_src_2 = NULL;
    u32 vtx_tables_size = 0U;
    u32 mat_block_size = 0U;
    u32 extra_size_0 = 0U;
    u32 extra_size_1 = 0U;
    u32 extra_size_2 = 0U;
    s32 root_slot_count;
    s32 vtx_table_count;
    s32 group_count;
    s32 total_size;
    s32 group_idx;
    CoreCtxAllocSlot *dst_slot;

    if (CoreList_Update_0015(req_handle, 1) == 0) {
        return;
    }

    root_slot_count = (append_sentinel != 0 || include_extra_tables != 0) ? 7 : 3;
    src_root = (*req_handle)->data;

    vtx_tables_src = CoreTable_Get_0003((s32)(uintptr_t)src_root, 0, &vtx_tables_size);
    vtx_table_count = (s32)vtx_tables_src->count;
    mat_block_src = CoreTable_Get_0003((s32)(uintptr_t)src_root, 1, &mat_block_size);
    mesh_groups_src = SwarmOffsetTable_GetEntry(src_root, 2);
    group_count = (s32)mesh_groups_src->count;

    total_size = CoreCtx_AlignTableSize(root_slot_count)
               + (s32)vtx_tables_size
               + (s32)mat_block_size
               + CoreCtx_AlignTableSize(group_count);

    for (group_idx = 0; group_idx < group_count; group_idx++) {
        SwarmOffsetTable *group_src = SwarmOffsetTable_GetEntry(mesh_groups_src, group_idx);
        s32 submesh_count = (s32)group_src->count;
        s32 sub_idx;

        total_size += CoreCtx_AlignTableSize(submesh_count);
        for (sub_idx = 0; sub_idx < submesh_count; sub_idx++) {
            SwarmOffsetTable *sub_src = SwarmOffsetTable_GetEntry(group_src, sub_idx);
            const u8 *bytecode = SwarmOffsetTable_GetEntry(sub_src, 1);
            s32 dl_bytes = CoreCtx_MeasureCompiledDlBytes(bytecode);

            total_size += CORE_SUBMESH_HEADER_SIZE + ((dl_bytes + 0xF) & ~7);
        }
    }

    if (include_extra_tables != 0) {
        extra_src_0 = CoreTable_Get_0003((s32)(uintptr_t)src_root, 3, &extra_size_0);
        extra_src_1 = CoreTable_Get_0003((s32)(uintptr_t)src_root, 4, &extra_size_1);
        extra_src_2 = CoreTable_Get_0003((s32)(uintptr_t)src_root, 5, &extra_size_2);
        total_size += (s32)(extra_size_0 + extra_size_1 + extra_size_2);
    }
    if (append_sentinel != 0) {
        total_size += 8;
    }

    dst_slot = Boot_Update_0027(NULL, req_handle, total_size);
    if (dst_slot != NULL) {
        void *base_raw = dst_slot->data;
        u8 *base_bytes = base_raw;
        SwarmOffsetTable *root_dst = base_raw;
        s32 cursor = CoreCtx_AlignTableSize(root_slot_count);
        void *vtx_dst_raw = &base_bytes[cursor];
        SwarmOffsetTable *vtx_dst_table = vtx_dst_raw;
        u8 *vtx_dst_bytes = vtx_dst_raw;
        s32 vtx_offset = CoreCtx_AlignTableSize(vtx_table_count);
        s32 vtx_idx;
        void *groups_dst_raw;
        SwarmOffsetTable *groups_dst_table;
        u8 *groups_dst_bytes;
        s32 groups_offset;

        root_dst->count = 0U;
        root_dst->offsets[0] = (u32)cursor;

        vtx_dst_table->count = 0U;
        vtx_dst_table->offsets[0] = (u32)vtx_offset;
        for (vtx_idx = 0; vtx_idx < vtx_table_count; vtx_idx++) {
            u32 entry_size = 0U;
            void *src_entry = CoreTable_Get_0003((s32)(uintptr_t)vtx_tables_src, vtx_idx, &entry_size);

            CoreTable_Update_0010(src_entry, &vtx_dst_bytes[vtx_offset], 0);
            vtx_offset += (s32)entry_size;
            vtx_dst_table->count = (u32)(vtx_idx + 1);
            vtx_dst_table->offsets[vtx_idx + 1] = (u32)vtx_offset;
        }

        cursor += vtx_offset;
        root_dst->count = 1U;
        root_dst->offsets[1] = (u32)cursor;
        memcpy(&base_bytes[cursor], mat_block_src, mat_block_size);

        cursor += (s32)mat_block_size;
        root_dst->count = 2U;
        root_dst->offsets[2] = (u32)cursor;

        groups_dst_raw = &base_bytes[cursor];
        groups_dst_table = groups_dst_raw;
        groups_dst_bytes = groups_dst_raw;
        groups_offset = CoreCtx_AlignTableSize(group_count);
        groups_dst_table->count = 0U;
        groups_dst_table->offsets[0] = (u32)groups_offset;

        for (group_idx = 0; group_idx < group_count; group_idx++) {
            SwarmOffsetTable *group_src = SwarmOffsetTable_GetEntry(mesh_groups_src, group_idx);
            s32 submesh_count = (s32)group_src->count;
            void *group_dst_raw = &groups_dst_bytes[groups_offset];
            SwarmOffsetTable *group_dst_table = group_dst_raw;
            u8 *group_dst_bytes = group_dst_raw;
            s32 submesh_offset = CoreCtx_AlignTableSize(submesh_count);
            void *vtx_group_raw = SwarmOffsetTable_GetEntry(vtx_dst_table, group_idx);
            u8 *vtx_group_bytes = vtx_group_raw;
            const u8 *vtx_data_start = &vtx_group_bytes[8];
            s32 vtx_cursor = 0;
            s32 sub_idx;

            group_dst_table->count = 0U;
            group_dst_table->offsets[0] = (u32)submesh_offset;

            for (sub_idx = 0; sub_idx < submesh_count; sub_idx++) {
                SwarmOffsetTable *sub_src = SwarmOffsetTable_GetEntry(group_src, sub_idx);
                void *sub_dst_raw = &group_dst_bytes[submesh_offset];
                SwarmOffsetTable *sub_dst_table = sub_dst_raw;
                u8 *sub_dst_bytes = sub_dst_raw;
                void *dl_start_raw = &sub_dst_bytes[CORE_SUBMESH_HEADER_SIZE];
                CoreRdpCommand *dl_start = dl_start_raw;
                CoreRdpCommand *dl_end;
                s32 dl_bytes;
                s32 submesh_size;

                sub_dst_table->count = 0U;
                sub_dst_table->offsets[0] = 0x10U;
                ActorFx_Update_0063(&sub_dst_bytes[0x10], SwarmOffsetTable_GetEntry(sub_src, 0));

                sub_dst_table->count = 1U;
                sub_dst_table->offsets[1] = (u32)CORE_SUBMESH_HEADER_SIZE;

                dl_end = CoreCtx_CompileSubmeshDl(
                    SwarmOffsetTable_GetEntry(sub_src, 1),
                    dl_start,
                    vtx_data_start,
                    vtx_dst_bytes,
                    &vtx_cursor
                );

                dl_bytes = (s32)(((const u8 *)(const void *)dl_end) - ((const u8 *)dl_start_raw));
                submesh_size = ((dl_bytes + 0xF) & ~7) + CORE_SUBMESH_HEADER_SIZE;
                submesh_offset += submesh_size;

                sub_dst_table->count = 2U;
                sub_dst_table->offsets[2] = (u32)submesh_size;
                group_dst_table->count = (u32)(sub_idx + 1);
                group_dst_table->offsets[sub_idx + 1] = (u32)submesh_offset;
            }

            groups_offset += submesh_offset;
            groups_dst_table->count = (u32)(group_idx + 1);
            groups_dst_table->offsets[group_idx + 1] = (u32)groups_offset;
        }

        cursor += groups_offset;
        root_dst->count = 3U;
        root_dst->offsets[3] = (u32)cursor;

        if (include_extra_tables != 0) {
            memcpy(&base_bytes[cursor], extra_src_0, extra_size_0);
            cursor += (s32)extra_size_0;
            root_dst->count = 4U;
            root_dst->offsets[4] = (u32)cursor;

            memcpy(&base_bytes[cursor], extra_src_1, extra_size_1);
            cursor += (s32)extra_size_1;
            root_dst->count = 5U;
            root_dst->offsets[5] = (u32)cursor;

            memcpy(&base_bytes[cursor], extra_src_2, extra_size_2);
            cursor += (s32)extra_size_2;
            root_dst->count = 6U;
            root_dst->offsets[6] = (u32)cursor;
        }

        if (append_sentinel != 0) {
            void *sentinel_raw = &base_bytes[cursor];
            CoreRdpCommand *sentinel = sentinel_raw;

            sentinel->w0 = 0xFFFFFFFFU;
            sentinel->w1 = 0U;
            root_dst->count = 7U;
            root_dst->offsets[7] = (u32)cursor;
        }
    }

    Boot_Update_0022(NULL, req_handle, dst_slot);
}

void CoreCtx_Update_0004(
    void *model_handle_ptr,
    s32 mtx_addr,
    s32 push_mtx,
    s32 lights_addr,
    void *vtx_override,
    s32 group_index,
    s32 anim_frame
) {
    const CoreCtxRenderTarget *render_target = (const CoreCtxRenderTarget *)(uintptr_t)gCoreState_0112;
    u32 used_cmds = (gBootState_0044 - render_target->dl_base_addr) >> 3;
    u32 max_cmds = CoreCtx_ReadWordGlobal(kCoreTable_0034);
    SwarmOffsetTable **model_handle = model_handle_ptr;
    SwarmOffsetTable *model_table;
    SwarmOffsetTable *mesh_groups;
    SwarmOffsetTable *group_table;
    void *vtx_seg_base;
    s32 submesh_count;
    s32 sub_idx;

    if ((u32)(max_cmds - used_cmds) < CORE_CTX_MIN_DL_HEADROOM) {
        return;
    }

    model_table = *model_handle;
    mesh_groups = SwarmOffsetTable_GetEntry(model_table, 2);
    if (group_index < 0 || group_index >= (s32)mesh_groups->count) {
        return;
    }

    Boot_Update_0020(NULL, model_handle_ptr);

    CoreCtx_EmitRdpCmd((push_mtx != 0) ? CORE_RSP_CMD_MTX_PUSH : CORE_RSP_CMD_TEX_SCALE, (u32)mtx_addr);

    vtx_seg_base = (vtx_override != NULL) ? vtx_override : SwarmOffsetTable_GetEntry(model_table, 0);
    CoreCtx_EmitRdpCmd(CORE_RSP_CMD_SEGMENT_02, (u32)(uintptr_t)vtx_seg_base);

    if (lights_addr != 0) {
        CoreCtx_EmitRdpCmd(CORE_RSP_CMD_NUMLIGHT, 0x18U);
        CoreCtx_EmitRdpCmd(CORE_RSP_CMD_LIGHT_0, (u32)(lights_addr + 8));
        CoreCtx_EmitRdpCmd(CORE_RSP_CMD_LIGHT_1, (u32)lights_addr);
    }

    group_table = SwarmOffsetTable_GetEntry(mesh_groups, group_index);
    submesh_count = (s32)group_table->count;
    for (sub_idx = 0; sub_idx < submesh_count; sub_idx++) {
        SwarmOffsetTable *submesh = SwarmOffsetTable_GetEntry(group_table, sub_idx);
        void *mat_desc = SwarmOffsetTable_GetEntry(submesh, 0);

        if (Boot_Dispatch_0065(mat_desc, (s8)anim_frame, 0U) != 0) {
            void *dl_addr = SwarmOffsetTable_GetEntry(submesh, 1);

            CoreCtx_EmitRdpCmd(CORE_RSP_CMD_DL, (u32)(uintptr_t)dl_addr);
        }
    }
}

void CoreCtx_Update_0005(void) {
    s32 instance_count = (s32)gResetFlagG;
    SwarmOffsetTable **model_handle;
    SwarmOffsetTable *model_table;
    void *inst_pool_raw = &gCoreState_0076;
    CoreQueuedDrawInstance *inst_pool = inst_pool_raw;
    void *bucket_pool_raw = &gCoreState_0073;
    CoreMaterialBucket *bucket_pool = bucket_pool_raw;
    void *draw_pool_raw = &gCoreState_0072;
    CoreDrawNode *draw_pool = draw_pool_raw;
    SwarmOffsetTable *mesh_groups;
    SwarmOffsetTable *group_table;
    s32 submesh_count;
    s32 inst_idx;
    s32 sub_idx;

    if (instance_count == 0) {
        return;
    }

    model_handle = (SwarmOffsetTable **)(uintptr_t)gResetFlagD;
    model_table = *model_handle;

    for (inst_idx = 0; inst_idx < instance_count; inst_idx++) {
        if (inst_pool[inst_idx].vtx_base == NULL) {
            inst_pool[inst_idx].vtx_base = SwarmOffsetTable_GetEntry(model_table, 0);
        }
    }

    mesh_groups = SwarmOffsetTable_GetEntry(model_table, 2);
    group_table = SwarmOffsetTable_GetEntry(mesh_groups, gCoreState_0063);
    submesh_count = (s32)group_table->count;

    for (sub_idx = 0; sub_idx < submesh_count; sub_idx++) {
        SwarmOffsetTable *submesh = SwarmOffsetTable_GetEntry(group_table, sub_idx);
        CoreBucketMatDesc *mat_desc = SwarmOffsetTable_GetEntry(submesh, 0);
        u32 sort_key = (mat_desc->sort_id << 8) | (u32)gCoreState_0062;
        u32 is_translucent = mat_desc->flags & CORE_CTX_MAT_TRANSLUCENT_MASK;
        u32 *root_addr = (is_translucent != 0U) ? &gResetFlagF : &gResetFlagA;
        u32 *head_addr = (is_translucent != 0U) ? &gResetFlagH : &gResetFlagB;
        CoreMaterialBucket *parent = CoreCtx_FindOrParentBucket(*root_addr, sort_key);
        CoreMaterialBucket *bucket = parent;
        void *dl_addr;

        if (parent == NULL || parent->sort_key != sort_key) {
            if (gResetFlagE == CORE_CTX_MAX_MATERIAL_BUCKETS) {
                break;
            }
            bucket = &bucket_pool[gResetFlagE];
            gResetFlagE++;
            bucket->sort_key = sort_key;
            bucket->mat_desc = mat_desc;
            bucket->draw_head = NULL;
            bucket->draw_tail = NULL;
            CoreCtx_InsertMaterialBucket(root_addr, head_addr, parent, bucket);
        }

        dl_addr = SwarmOffsetTable_GetEntry(submesh, 1);
        for (inst_idx = 0; inst_idx < (s32)gResetFlagG; inst_idx++) {
            if (gResetFlagC != CORE_CTX_MAX_DRAW_NODES) {
                CoreQueuedDrawInstance *inst = &inst_pool[inst_idx];
                CoreDrawNode *node = &draw_pool[gResetFlagC];

                gResetFlagC++;
                node->dl_addr = (u32)(uintptr_t)dl_addr;
                node->mtx_addr = inst->mtx_addr;
                node->lights_addr = inst->lights_addr;
                node->vtx_base = (u32)(uintptr_t)inst->vtx_base;
                node->tex_s = mat_desc->tex_s;
                node->tex_t = mat_desc->tex_t;
                node->push_mtx = inst->push_mtx;
                node->next = NULL;

                if (bucket->draw_tail != NULL) {
                    bucket->draw_tail->next = node;
                } else {
                    bucket->draw_head = node;
                }
                bucket->draw_tail = node;
            }
        }
    }

    gResetFlagG = 0U;
}
