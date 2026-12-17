/* Scene registry clip/DL setup, span/sector table lookups, and visibility bitset accessors. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/scene_reg_span_vis_bitset.h"

#define RENDER_SET_DL_CLIP_RNX          0xDB040004U
#define RENDER_SET_DL_CLIP_RNY          0xDB04000CU
#define RENDER_SET_DL_CLIP_RPX          0xDB040014U
#define RENDER_SET_DL_CLIP_RPY          0xDB04001CU
#define RENDER_SET_CLIP_POS_RATIO       0x00000001U
#define RENDER_SET_CLIP_NEG_RATIO       0x0000FFFFU

#define RENDER_SET_ALIAS_ID_1002        0x03EAU
#define RENDER_SET_ALIAS_ID_1003        0x03EBU
#define RENDER_SET_CANONICAL_ID_1000    0x03E8U
#define RENDER_SET_CANONICAL_ID_1001    0x03E9U

#define RENDER_SET_MODE_LOCKED          2
#define RENDER_SET_DESC_TYPE_A          9
#define RENDER_SET_DESC_TYPE_B          10
#define RENDER_SET_DESC_FLAG_PROTECTED  0x200U

static u8 *RenderSet_GetBitsetPtr(SwarmOffsetTable *root_table, s32 group_index, s32 layer_index) {
    SwarmOffsetTable *group_table = SwarmOffsetTable_GetEntry(root_table, 0);
    SwarmOffsetTable *layer_table = SwarmOffsetTable_GetEntry(group_table, group_index);
    SwarmOffsetTable *bitset_table = SwarmOffsetTable_GetEntry(layer_table, layer_index);

    SwarmOffsetTable_GetEntry(bitset_table, 0);
    SwarmOffsetTable_GetEntrySize(bitset_table, 1);
    return SwarmOffsetTable_GetEntry(bitset_table, 1);
}

static void RenderSet_SetBit(u8 *bits, s32 bit_index, s32 enable) {
    u8 bit_mask = (u8)(1U << ((u32)bit_index & 7U));
    s32 byte_index = bit_index / 8;

    if (enable != 0) {
        bits[byte_index] |= bit_mask;
    } else {
        bits[byte_index] &= (u8)~bit_mask;
    }
}

static s32 RenderSet_TestBit(const u8 *bits, s32 bit_index) {
    u8 bit_mask = (u8)(1U << ((u32)bit_index & 7U));
    s32 byte_index = bit_index / 8;

    return ((bits[byte_index] & bit_mask) != 0U) ? 1 : 0;
}

void RenderSet_Update_0009(s32 ctx_addr, s32 trail_addr) {
    RenderSetRdpCommand *dl_cursor = (RenderSetRdpCommand *)(uintptr_t)gBootState_0044;
    RenderSetClipContext *ctx = (RenderSetClipContext *)(uintptr_t)(u32)ctx_addr;
    RenderSetTrailContext *trail_ctx = (RenderSetTrailContext *)(uintptr_t)(u32)trail_addr;

    dl_cursor[0].w0 = RENDER_SET_DL_CLIP_RNX;
    dl_cursor[0].w1 = RENDER_SET_CLIP_POS_RATIO;
    dl_cursor[1].w0 = RENDER_SET_DL_CLIP_RNY;
    dl_cursor[1].w1 = RENDER_SET_CLIP_POS_RATIO;
    dl_cursor[2].w0 = RENDER_SET_DL_CLIP_RPX;
    dl_cursor[2].w1 = RENDER_SET_CLIP_NEG_RATIO;
    dl_cursor[3].w0 = RENDER_SET_DL_CLIP_RPY;
    dl_cursor[3].w1 = RENDER_SET_CLIP_NEG_RATIO;
    gBootState_0044 = (u32)(uintptr_t)(dl_cursor + 4);

    SwarmGlobals_ResetState();
    RenderDl_Update_0016(&ctx->dl_target, trail_ctx);
    CoreCtx_Update_0014();
}

s32 RenderSet_Get_0010(void *registry_raw, s32 target_id) {
    RenderSetContext *registry = registry_raw;
    const RenderSetIdSpan *id_span = registry->id_span_74;
    s32 count = id_span->count;
    u16 key = (u16)((u32)target_id & 0xFFFFU);
    s32 i;

    for (i = 0; i < count; i++) {
        if (id_span->values[i] == key) {
            return i;
        }
    }

    return -1;
}

u32 SwarmMeshContainer_GetSpanValue(const SwarmMeshContainer *container, s32 index) {
    return container->index_span->values[index];
}

void RenderSet_Update_0011(void *registry_raw, void *item_raw, u16 model_id) {
    RenderSetContext *registry = registry_raw;
    RenderSetMeshItem *item = item_raw;
    u16 resolved_id = model_id;

    if (resolved_id == RENDER_SET_ALIAS_ID_1002) {
        resolved_id = RENDER_SET_CANONICAL_ID_1000;
    } else if (resolved_id == RENDER_SET_ALIAS_ID_1003) {
        resolved_id = RENDER_SET_CANONICAL_ID_1001;
    }

    if (item->model_id_c4 != resolved_id) {
        s32 found_idx = RenderSet_Get_0010(registry_raw, (s32)resolved_id);

        if (found_idx != -1) {
            item->span_index_02 = (s16)found_idx;
            item->model_id_c4 = resolved_id;
            /* Note: callers in asm pass a 4th s16 arg in $a3, which game_api.h omits here. */
            RenderMesh_Update_0022(item, registry->slot_40, registry->slot_14, 0);
        }
    }
}

void *RenderSet_Update_0012(void *registry_raw, void *index_ref_raw) {
    RenderSetContext *registry = registry_raw;
    const RenderSetIndexRef *index_ref = index_ref_raw;
    RenderSetTable00 *table;

    if (index_ref == NULL) {
        return NULL;
    }

    table = SwarmOffsetTable_GetEntry(registry->offset_table_58, 0);
    return &table->entries[index_ref->index];
}

void *RenderSet_Update_0013(void *registry_raw, s32 sector_addr) {
    RenderSetContext *registry = registry_raw;
    RenderSetSectorTable *sector_table;
    RenderSetSectorEntry *sector_entry;
    ptrdiff_t sector_index;
    RenderSetSectorEntry *result;

    if (sector_addr == 0) {
        result = (RenderSetSectorEntry *)(uintptr_t)0xFFFFFFFFU;
        return result;
    }

    sector_table = SwarmOffsetTable_GetEntry(registry->offset_table_58, 2);
    sector_entry = (RenderSetSectorEntry *)(uintptr_t)(u32)sector_addr;
    sector_index = sector_entry - sector_table->entries;
    result = (RenderSetSectorEntry *)(uintptr_t)(u32)sector_index;
    return result;
}

void *RenderSet_Update_0014(void *registry_raw, s32 sector_index) {
    RenderSetContext *registry = registry_raw;
    RenderSetSectorTable *sector_table = SwarmOffsetTable_GetEntry(registry->offset_table_58, 2);

    return &sector_table->entries[sector_index];
}

void *RenderSet_Update_0015(void *registry_raw) {
    RenderSetContext *registry = registry_raw;
    const RenderSetSectorTable *sector_table = SwarmOffsetTable_GetEntry(registry->offset_table_58, 2);
    RenderSetSectorEntry *count_as_ptr = (RenderSetSectorEntry *)(uintptr_t)(u32)sector_table->count;

    return count_as_ptr;
}

void RenderSet_Update_0016(void *registry_raw, s32 group_index, s32 bit_index, s32 enable) {
    RenderSetContext *registry = registry_raw;
    u8 *bits = RenderSet_GetBitsetPtr(registry->offset_table_70, group_index, 0);

    RenderSet_SetBit(bits, bit_index, enable);
}

void RenderSet_Stub_0017(void) {
}

void RenderSet_Update_0018(void *registry_raw, s32 bit_index, s32 enable) {
    RenderSetContext *registry = registry_raw;
    u8 *bits = RenderSet_GetBitsetPtr(registry->offset_table_70, registry->active_group_123e0, 0);

    RenderSet_SetBit(bits, bit_index, enable);
}

s32 RenderSet_Update_0019(void *registry_raw, s32 bit_index) {
    RenderSetContext *registry = registry_raw;
    const u8 *bits = RenderSet_GetBitsetPtr(registry->offset_table_70, registry->active_group_123e0, 0);

    return RenderSet_TestBit(bits, bit_index);
}

void RenderSet_Update_0020(void *registry_raw, s32 group_index, s32 bit_index, s32 enable) {
    RenderSetContext *registry = registry_raw;
    u8 *bits;

    if (registry->mode_00 == RENDER_SET_MODE_LOCKED) {
        return;
    }

    if (registry->active_group_123e0 == group_index) {
        const RenderSetWorldDesc *desc = registry->world_entries[bit_index].desc;

        if ((desc->entry_type == RENDER_SET_DESC_TYPE_A || desc->entry_type == RENDER_SET_DESC_TYPE_B) &&
            (desc->flags_04 & RENDER_SET_DESC_FLAG_PROTECTED) != 0U) {
            return;
        }
    }

    bits = RenderSet_GetBitsetPtr(registry->offset_table_6c, group_index, 0);
    RenderSet_SetBit(bits, bit_index, enable);
}

void RenderSet_Update_0021(void *registry_raw, s32 group_index, s32 bit_index, s32 enable) {
    RenderSetContext *registry = registry_raw;
    u8 *bits = RenderSet_GetBitsetPtr(registry->offset_table_6c, group_index, 1);

    RenderSet_SetBit(bits, bit_index, enable);
}

void RenderSet_Update_0022(void *registry_raw, void *item_raw, s32 enable) {
    RenderSetContext *registry = registry_raw;
    const RenderSetMeshItem *item = item_raw;
    u8 *bits = RenderSet_GetBitsetPtr(registry->offset_table_6c, registry->active_group_123e0, 1);

    RenderSet_SetBit(bits, (s32)item->bit_index_17e, enable);
}

s32 RenderSet_Update_0023(void *registry_raw, void *item_raw) {
    RenderSetContext *registry = registry_raw;
    const RenderSetMeshItem *item = item_raw;
    const u8 *bits = RenderSet_GetBitsetPtr(registry->offset_table_6c, registry->active_group_123e0, 1);

    return RenderSet_TestBit(bits, (s32)item->bit_index_17e);
}
