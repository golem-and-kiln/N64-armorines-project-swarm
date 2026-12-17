/* Animation cache unpacking, cubic-spline bitstream decoding, bone pose evaluation, and packed bit-address I/O. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/static_cubic_spline_io.h"

static void WorldObj_InitOffsetTable(SwarmOffsetTable *table, s32 entry_count, u32 initial_offset) {
    s32 idx;

    table->count = (u32)entry_count;
    table->offsets[0] = initial_offset;
    for (idx = 1; idx <= entry_count; idx++) {
        table->offsets[idx] = WORLD_OBJ_UNINIT_OFFSET;
    }
}

static void *WorldObj_AppendTableEntry(SwarmOffsetTable *table, const void *src_data, u32 entry_size) {
    void *table_raw = table;
    u8 *table_bytes = table_raw;
    s32 table_count = (s32)table->count;
    s32 slot_idx = 0;
    u32 entry_offset;
    void *entry_dst;

    if (table_count >= 0) {
        while (slot_idx <= table_count) {
            if (table->offsets[slot_idx] == WORLD_OBJ_UNINIT_OFFSET) {
                break;
            }
            slot_idx++;
        }
    }
    slot_idx--;

    entry_offset = table->offsets[slot_idx];
    table->offsets[slot_idx + 1] = entry_offset + entry_size;
    entry_dst = &table_bytes[entry_offset];
    if (src_data != NULL) {
        memcpy(entry_dst, src_data, (size_t)entry_size);
    }
    return entry_dst;
}

static u32 WorldObj_ReadBitsAt(u32 bit_addr, u32 bit_width) {
    u32 word_addr = (bit_addr & WORLD_OBJ_BITADDR_SEG_MASK)
                  | ((bit_addr & WORLD_OBJ_BITADDR_WORD_MASK) >> 3);
    u32 bit_shift = bit_addr & WORLD_OBJ_BITADDR_SHIFT_MASK;
    const WorldObjBitWordPair *word_pair = (const WorldObjBitWordPair *)(uintptr_t)word_addr;
    u32 value = word_pair->low;

    if (bit_shift != 0U) {
        value = (value >> bit_shift) | (word_pair->high << (32U - bit_shift));
    }
    if (bit_width < 32U) {
        value &= (1U << bit_width) - 1U;
    }
    return value;
}

void WorldObj_Update_0031(void *handle_slot_raw) {
    /*
     * Note: the binary cache callback receives (unused_ctx, handle_slot) in ($a0, $a1)
     * and ignores $a0; game_api.h declares a 1-arg signature carrying handle_slot.
     */
    WorldObjAnimCacheEntry **handle_slot = handle_slot_raw;
    WorldObjAnimCacheEntry *src_entry;
    SwarmOffsetTable *src_root;
    s32 src_total_size;
    void *sec0_data;
    void *sec1_data;
    void *sec2_data;
    SwarmOffsetTable *sec3_table;
    void *sec4_data;
    SwarmOffsetTable *src_track_group;
    WorldObjAnimTrackDesc *src_track_hdr;
    s32 sec0_size = 0;
    s32 sec1_size = 0;
    s32 sec2_size = 0;
    s32 sec3_size = 0;
    s32 sec4_size = 0;
    s32 sec5_size = 0;
    s32 pos_src_size = 0;
    s32 rot_src_size = 0;
    s32 frame_count;
    s32 pos_track_count;
    s32 rot_track_count;
    s32 pos_table_bytes;
    s32 rot_table_bytes;
    s32 track_group_bytes;
    s32 alloc_bytes;
    WorldObjAnimCacheEntry *dst_entry;
    WorldObjAnimCacheEntry *result_entry;

    if (CoreList_Update_0015(handle_slot, 1) == 0) {
        return;
    }

    src_entry = *handle_slot;
    src_root = src_entry->data;
    src_total_size = src_entry->size;

    sec0_data = CoreTable_Get_0003((s32)(uintptr_t)src_root, 0, &sec0_size);
    sec1_data = CoreTable_Get_0003((s32)(uintptr_t)src_root, 1, &sec1_size);
    sec2_data = CoreTable_Get_0003((s32)(uintptr_t)src_root, 2, &sec2_size);
    sec3_table = CoreTable_Get_0003((s32)(uintptr_t)src_root, 3, &sec3_size);
    sec4_data = CoreTable_Get_0003((s32)(uintptr_t)src_root, 4, &sec4_size);
    src_track_group = CoreTable_Get_0003((s32)(uintptr_t)src_root, 5, &sec5_size);

    src_track_hdr = SwarmOffsetTable_GetEntry(src_track_group, 0);
    (void)CoreTable_Get_0003((s32)(uintptr_t)src_track_group, 1, &pos_src_size);
    (void)CoreTable_Get_0003((s32)(uintptr_t)src_track_group, 2, &rot_src_size);
    (void)SwarmOffsetTable_GetEntry(sec3_table, 0);

    frame_count = src_track_hdr->frame_count;
    gWorldState_0039 = frame_count;
    gWorldState_0040 = frame_count;
    src_track_hdr->sample_count_f = (f32)frame_count;
    src_track_hdr->sample_rate = 1.0f;
    if (frame_count >= 2) {
        f32 frame_span = (f32)(frame_count - 1);

        src_track_hdr->sample_rate = frame_span / frame_span;
    }

    pos_track_count = src_track_hdr->pos_track_count;
    rot_track_count = src_track_hdr->rot_track_count;
    pos_table_bytes = (pos_track_count * WORLD_OBJ_SAMPLE_STRIDE * gWorldState_0040)
                    + (((pos_track_count * 4) + 0xF) & ~7);
    rot_table_bytes = (rot_track_count * WORLD_OBJ_SAMPLE_STRIDE * gWorldState_0040)
                    + (((rot_track_count * 4) + 0xF) & ~7);
    track_group_bytes = rot_table_bytes + pos_table_bytes + WORLD_OBJ_TRACK_GROUP_OVERHEAD;
    alloc_bytes = (src_total_size - sec5_size) + track_group_bytes;

    dst_entry = Boot_Update_0027(NULL, handle_slot, alloc_bytes);
    if (dst_entry != NULL) {
        SwarmOffsetTable *dst_root = dst_entry->data;
        SwarmOffsetTable *dst_track_group;
        WorldObjAnimTrackDesc *decode_hdr;
        void *src_pos_stream;
        void *src_rot_stream;
        void *dst_pos_table;
        void *dst_rot_table;
        s32 decode_ok;

        WorldObj_InitOffsetTable(dst_root, WORLD_OBJ_ROOT_TABLE_ENTRIES, WORLD_OBJ_ROOT_TABLE_INIT_OFF);
        (void)WorldObj_AppendTableEntry(dst_root, sec0_data, (u32)sec0_size);
        (void)WorldObj_AppendTableEntry(dst_root, sec1_data, (u32)sec1_size);
        (void)WorldObj_AppendTableEntry(dst_root, sec2_data, (u32)sec2_size);
        (void)WorldObj_AppendTableEntry(dst_root, sec3_table, (u32)sec3_size);
        (void)WorldObj_AppendTableEntry(dst_root, sec4_data, (u32)sec4_size);
        dst_track_group = WorldObj_AppendTableEntry(dst_root, NULL, (u32)track_group_bytes);

        WorldObj_InitOffsetTable(dst_track_group, WORLD_OBJ_TRACK_TABLE_ENTRIES, WORLD_OBJ_TRACK_TABLE_INIT_OFF);
        (void)WorldObj_AppendTableEntry(dst_track_group, src_track_hdr, WORLD_OBJ_TRACK_HEADER_BYTES);
        (void)WorldObj_AppendTableEntry(dst_track_group, NULL, (u32)pos_table_bytes);
        (void)WorldObj_AppendTableEntry(dst_track_group, NULL, (u32)rot_table_bytes);

        decode_hdr = SwarmOffsetTable_GetEntry(src_track_group, 0);
        src_pos_stream = SwarmOffsetTable_GetEntry(src_track_group, 1);
        src_rot_stream = SwarmOffsetTable_GetEntry(src_track_group, 2);
        dst_pos_table = SwarmOffsetTable_GetEntry(dst_track_group, 1);
        dst_rot_table = SwarmOffsetTable_GetEntry(dst_track_group, 2);

        gWorldState_0036 = 1;
        gWorldState_0035 = 0;
        gWorldFloat_0037 = WORLD_OBJ_POS_RANGE_MIN;
        gWorldState_0038 = WORLD_OBJ_POS_RANGE_MAX;
        gWorldState_0034 = decode_hdr->quant_tolerance;

        decode_ok = WorldObj_Update_0030(
            src_pos_stream,
            dst_pos_table,
            decode_hdr->pos_track_count,
            WORLD_OBJ_POS_COMPONENTS,
            decode_hdr->filter_radius,
            decode_hdr->decode_mode);

        if (decode_ok != 0) {
            gWorldState_0036 = 0;
            gWorldState_0035 = 1;
            gWorldFloat_0037 = WORLD_OBJ_ROT_RANGE_MIN;
            gWorldState_0038 = WORLD_OBJ_ROT_RANGE_MAX;
            gWorldState_0034 = decode_hdr->quant_tolerance;

            decode_ok = WorldObj_Update_0030(
                src_rot_stream,
                dst_rot_table,
                decode_hdr->rot_track_count,
                WORLD_OBJ_ROT_COMPONENTS,
                decode_hdr->filter_radius,
                decode_hdr->decode_mode) != 0;
        }

        if (decode_ok == 0) {
            Boot_Update_0016(0, dst_entry);
            result_entry = NULL;
        } else {
            result_entry = dst_entry;
        }
    } else {
        result_entry = NULL;
    }

    Boot_Update_0022(NULL, handle_slot, result_entry);
}

void WorldObj_Update_0032(void *spline_raw) {
    WorldObjSplineState *spline = spline_raw;
    u32 bit_width = spline->bit_width;
    s32 seg_bit_stride = ((s32)bit_width * 4) + 6;
    u32 bit_cursor = spline->data_bit_cursor + (u32)(spline->seg_index * seg_bit_stride);
    u32 seg_duration;
    s32 p0;
    s32 p1;
    s32 p2;
    s32 p3;
    f32 c0;
    f32 c1;
    f32 c2;
    f32 c3;
    f32 quant_scale;
    f32 inv_span;
    f32 scale1;
    f32 scale2;
    f32 scale3;

    seg_duration = WorldObj_Get_0043(&bit_cursor, 6U);
    p0 = (s32)WorldObj_Get_0043(&bit_cursor, bit_width);
    p1 = (s32)WorldObj_Get_0043(&bit_cursor, bit_width);
    p2 = (s32)WorldObj_Get_0043(&bit_cursor, bit_width);
    p3 = (s32)WorldObj_Get_0043(&bit_cursor, bit_width);

    /* 4-point Lagrange cubic basis through u = 0, 1/4, 3/4, 1. */
    c0 = (f32)p0;
    c1 = (f32)(((p1 * 32) - (p0 * 21) - (p2 * 12)) + p3) * WORLD_OBJ_ONE_THIRD;
    c2 = (f32)(((p0 * 14) - (p1 * 32) + (p2 * 20)) - (p3 * 2));
    c3 = (f32)(((p1 * 64) - (p0 * 24) - (p2 * 48)) + (p3 * 8)) * WORLD_OBJ_ONE_THIRD;

    if (bit_width != 0U) {
        u32 max_quant = (1U << (bit_width & 31U)) - 1U;

        quant_scale = spline->range_value / (f32)(s32)max_quant;
    } else {
        f32 half_range = spline->range_value * 0.5f;

        spline->range_value = 0.0f;
        spline->min_value += half_range;
        quant_scale = 0.0f;
    }

    c0 *= quant_scale;
    if (seg_duration >= 2U) {
        inv_span = 1.0f / ((f32)seg_duration - 1.0f);
    } else {
        inv_span = 1.0f;
    }

    scale1 = inv_span * quant_scale;
    scale2 = scale1 * inv_span;
    scale3 = scale2 * inv_span;

    spline->seg_duration = seg_duration;
    spline->coeff0 = c0 + spline->min_value;
    spline->coeff1 = c1 * scale1;
    spline->coeff2 = c2 * scale2;
    spline->coeff3 = c3 * scale3;
}

void WorldObj_Update_0033(void *spline_raw, void *bit_cursor_raw) {
    WorldObjSplineState *spline = spline_raw;
    u32 *bit_cursor_ptr = bit_cursor_raw;
    u32 bit_cursor = *bit_cursor_ptr;
    f32 min_value;
    f32 max_value;
    f32 range_value;

    spline->seg_count = WorldObj_Get_0043(&bit_cursor, 6U);
    if (gWorldState_0036 != 0) {
        u32 min_bits = WorldObj_Get_0043(&bit_cursor, 32U);
        u32 max_bits = WorldObj_Get_0043(&bit_cursor, 32U);

        memcpy(&min_value, &min_bits, sizeof(f32));
        memcpy(&max_value, &max_bits, sizeof(f32));
        range_value = max_value - min_value;
    } else {
        u32 min_quant = WorldObj_Get_0043(&bit_cursor, 6U);
        u32 max_quant = WorldObj_Get_0043(&bit_cursor, 6U);
        f32 min_norm = WorldObj_Get_0039((f32)min_quant, 6);
        f32 max_norm = WorldObj_Get_0039((f32)max_quant, 6);

        min_value = WorldObj_Calc_0040(min_norm, gWorldFloat_0037, gWorldState_0038);
        max_value = WorldObj_Calc_0040(max_norm, gWorldFloat_0037, gWorldState_0038);
        range_value = max_value - min_value;
    }

    spline->min_value = min_value;
    spline->range_value = range_value;
    spline->bit_width = WorldObj_Get_0043(&bit_cursor, 6U);
    spline->seg_index = 0;
    spline->seg_start_frame = 0U;
    spline->data_bit_cursor = bit_cursor;

    WorldObj_Update_0032(spline);
    *bit_cursor_ptr = bit_cursor;
}

f32 WorldObj_Update_0034(void *spline_raw, f32 frame_time) {
    WorldObjSplineState *spline = spline_raw;
    u32 target_frame = (u32)frame_time;
    u32 cur_start = spline->seg_start_frame;
    s32 seg_bit_stride = ((s32)spline->bit_width * 4) + 6;
    s32 needs_rewind = (target_frame < cur_start);
    f32 dt;

    if (needs_rewind || (target_frame >= (cur_start + spline->seg_duration))) {
        s32 seg_idx = spline->seg_index;
        u32 seg_start = cur_start;
        u32 seg_end = seg_start + spline->seg_duration;
        u32 seg_bit_addr = spline->data_bit_cursor + (u32)(seg_idx * seg_bit_stride);

        if (needs_rewind) {
            seg_bit_addr = spline->data_bit_cursor;
            seg_idx = 0;
            seg_start = 0U;
            seg_end = WorldObj_Get_0042((s32)seg_bit_addr, 6U);
        }

        while ((target_frame < seg_start) || (target_frame >= seg_end)) {
            u32 seg_len;

            seg_bit_addr += (u32)seg_bit_stride;
            seg_idx++;
            seg_start = seg_end;
            seg_len = WorldObj_Get_0042((s32)seg_bit_addr, 6U);
            seg_end += seg_len;
        }

        if (seg_idx != spline->seg_index) {
            spline->seg_start_frame = seg_start;
            spline->seg_index = seg_idx;
            WorldObj_Update_0032(spline);
        }
    }

    dt = frame_time - (f32)spline->seg_start_frame;
    return spline->coeff0
         + (spline->coeff1 * dt)
         + (spline->coeff2 * dt * dt)
         + (spline->coeff3 * dt * dt * dt);
}

void WorldObj_Calc_0035(void *bit_cursor_raw, s32 bit_width, f32 min_val, f32 range_val, f32 value) {
    u32 *bit_cursor_ptr = bit_cursor_raw;
    u32 bit_addr = *bit_cursor_ptr;
    u32 mask = (1U << ((u32)bit_width & 31U)) - 1U;
    f32 scaled = (((value - min_val) / range_val) * (f32)(s32)mask) + 0.5f;
    s32 quant_val;
    u32 packed_bits;
    u32 bit_shift;
    u32 mask_low;
    u32 mask_high;
    u32 val_low;
    u32 val_high;
    u32 word_addr;
    WorldObjBitWordPair *word_pair;

    if (scaled >= 0.0f) {
        quant_val = (s32)scaled;
    } else {
        s32 trunc_val = (s32)scaled;

        quant_val = ((f32)trunc_val == scaled) ? trunc_val : (trunc_val - 1);
    }

    packed_bits = (u32)quant_val & mask;
    bit_shift = bit_addr & WORLD_OBJ_BITADDR_SHIFT_MASK;
    if (bit_shift == 0U) {
        mask_low = mask;
        mask_high = 0U;
        val_low = packed_bits;
        val_high = 0U;
    } else {
        u32 high_shift = 32U - bit_shift;

        mask_low = mask << bit_shift;
        mask_high = mask >> high_shift;
        val_low = packed_bits << bit_shift;
        val_high = packed_bits >> high_shift;
    }

    word_addr = (bit_addr & WORLD_OBJ_BITADDR_SEG_MASK)
              | ((bit_addr & WORLD_OBJ_BITADDR_WORD_MASK) >> 3);
    word_pair = (WorldObjBitWordPair *)(uintptr_t)word_addr;
    word_pair->low = (word_pair->low & ~mask_low) | val_low;
    word_pair->high = (word_pair->high & ~mask_high) | val_high;
    *bit_cursor_ptr = bit_addr + (u32)bit_width;
}

void *WorldObj_Get_0036(void *anim_slot_raw) {
    const WorldObjAnimSlotView *anim_slot = anim_slot_raw;

    return *anim_slot->cache_handle;
}

void WorldObj_Update_0037(void *eval_ctx_raw, s32 bone_idx, void *out_pos_raw) {
    const WorldObjAnimEvalCtx *eval_ctx = eval_ctx_raw;
    Vec3f *out_pos = out_pos_raw;
    s16 pos_track_idx = eval_ctx->bone_refs[bone_idx].pos_track_idx;
    f32 *pos_samples;

    if (pos_track_idx == -1) {
        *out_pos = eval_ctx->rest_poses[bone_idx].pos;
        return;
    }

    pos_samples = SwarmOffsetTable_GetEntry(eval_ctx->pos_tracks, (s32)pos_track_idx);
    Math_Calc_0009(
        out_pos,
        eval_ctx->blend_alpha,
        &pos_samples[eval_ctx->pos_offset_0],
        &pos_samples[eval_ctx->pos_offset_1]);
}

void WorldObj_Update_0038(void *eval_ctx_raw, s32 bone_idx, void *out_quat_raw) {
    const WorldObjAnimEvalCtx *eval_ctx = eval_ctx_raw;
    Quat4f *out_quat = out_quat_raw;
    s16 rot_track_idx = eval_ctx->bone_refs[bone_idx].rot_track_idx;
    f32 *rot_samples;

    if (rot_track_idx == -1) {
        const WorldObjBoneRestPose *rest_pose = &eval_ctx->rest_poses[bone_idx];

        out_quat->x = (f32)rest_pose->quat_raw[0] * WORLD_OBJ_QUAT_FIXED_SCALE;
        out_quat->y = (f32)rest_pose->quat_raw[1] * WORLD_OBJ_QUAT_FIXED_SCALE;
        out_quat->z = (f32)rest_pose->quat_raw[2] * WORLD_OBJ_QUAT_FIXED_SCALE;
        out_quat->w = (f32)rest_pose->quat_raw[3] * WORLD_OBJ_QUAT_FIXED_SCALE;
        return;
    }

    rot_samples = SwarmOffsetTable_GetEntry(eval_ctx->rot_tracks, (s32)rot_track_idx);
    CoreCtx_Update_0029(
        out_quat,
        eval_ctx->blend_alpha,
        &rot_samples[eval_ctx->rot_offset_0],
        &rot_samples[eval_ctx->rot_offset_1]);
}

f32 WorldObj_Get_0039(f32 raw_value, s32 bit_width) {
    u32 max_quant = (1U << ((u32)bit_width & 31U)) - 1U;

    return raw_value / (f32)(s32)max_quant;
}

f32 WorldObj_Calc_0040(f32 alpha, f32 min_val, f32 max_val) {
    return (alpha * (max_val - min_val)) + min_val;
}

s32 WorldObj_Get_0041(s32 byte_addr) {
    u32 raw = (u32)byte_addr;

    return (s32)((raw & WORLD_OBJ_BITADDR_SEG_MASK) | ((raw & WORLD_OBJ_BITADDR_OFF_MASK) << 3));
}

u32 WorldObj_Get_0042(s32 bit_addr, u32 bit_width) {
    return WorldObj_ReadBitsAt((u32)bit_addr, bit_width);
}

u32 WorldObj_Get_0043(void *bit_cursor_raw, u32 bit_width) {
    u32 *bit_cursor_ptr = bit_cursor_raw;
    u32 bit_addr = *bit_cursor_ptr;
    u32 value = WorldObj_ReadBitsAt(bit_addr, bit_width);

    *bit_cursor_ptr = bit_addr + bit_width;
    return value;
}
