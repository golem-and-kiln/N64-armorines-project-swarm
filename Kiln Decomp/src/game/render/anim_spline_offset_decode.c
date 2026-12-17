/* Bit-packed animation spline decoding, offset-table packing, slot loading, and root motion evaluation. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/anim_spline_offset_decode.h"

#include <string.h>

static s32 RenderMesh_FloorToS32(f32 value) {
    s32 trunc_val = (s32)value;

    if ((value >= 0.0f) || ((f32)trunc_val == value)) {
        return trunc_val;
    }
    return trunc_val - 1;
}

static s32 RenderMesh_CeilToS32(f32 value) {
    s32 trunc_val = (s32)value;

    if ((value <= 0.0f) || ((f32)trunc_val == value)) {
        return trunc_val;
    }
    return trunc_val + 1;
}

static s32 RenderMesh_LoadAnimSlot(
    RenderMeshSlotState *slot,
    const SwarmOffsetTable *table,
    void *base_data,
    s16 anim_id
) {
    u32 entry_size = 0U;
    void *rom_addr;
    s32 handle_addr;
    SwarmOffsetTable **cache_handle;

    if (anim_id == -1) {
        slot->cache_handle = NULL;
        return 0;
    }

    rom_addr = SwarmOffsetTable_GetEntryWithSize(table, base_data, (s32)anim_id, &entry_size);
    handle_addr = Boot_Update_0003(
        0,
        (s32)(uintptr_t)rom_addr,
        (s32)entry_size,
        RENDER_MESH_PART01_ANIM_CACHE_TAG,
        (s32)(uintptr_t)slot,
        (s32)(uintptr_t)WorldObj_Update_0031,
        "animation",
        0
    );
    cache_handle = (SwarmOffsetTable **)(uintptr_t)(u32)handle_addr;
    slot->cache_handle = cache_handle;

    if (RenderMesh_Update_0014(slot) != 0) {
        SwarmOffsetTable *anim_table = WorldObj_Get_0036(slot);
        const RenderMeshAngleTable *angle_hdr = SwarmOffsetTable_GetEntry(anim_table, 0);
        SwarmOffsetTable *group_table = SwarmOffsetTable_GetEntry(anim_table, 3);
        const RenderMeshAnimMeta *anim_meta = SwarmOffsetTable_GetEntry(group_table, 0);

        slot->anim_id = anim_id;
        slot->frame_count = (s16)angle_hdr->frame_count;
        slot->loop_start_frame = (s32)anim_meta->loop_start_frame;
        return 1;
    }

    return 0;
}

static f32 RenderMesh_SampleSlotYaw(RenderMeshSlotState *slot, f32 frame) {
    SwarmOffsetTable *anim_table = WorldObj_Get_0036(slot);
    const RenderMeshAngleTable *angle_hdr = SwarmOffsetTable_GetEntry(anim_table, 0);
    s32 clamped_next = (s32)slot->frame_count - 1;
    s32 frame_idx = (s32)frame;
    s32 next_idx = frame_idx + 1;
    f32 from_angle;
    f32 to_angle;

    if (next_idx < clamped_next) {
        clamped_next = next_idx;
    }

    from_angle = (f32)angle_hdr->angles[frame_idx] * RENDER_MESH_PART01_SHORT_ANGLE_TO_RAD;
    to_angle = (f32)angle_hdr->angles[clamped_next] * RENDER_MESH_PART01_SHORT_ANGLE_TO_RAD;
    return Math_Update_0049(frame - (f32)frame_idx, from_angle, to_angle);
}

f32 RenderMesh_Calc_0001(void *stream_raw) {
    RenderMeshQuantBitStream *stream = stream_raw;
    u32 bit_width = stream->bit_width;
    f32 min_value = stream->min_value;
    f32 range_value = stream->range_value;
    u32 bit_cursor = stream->bit_cursor;
    u32 word_addr = (bit_cursor & 0xF0000000U) | ((bit_cursor & 0x0FFFFFE0U) >> 3);
    u32 bit_shift = bit_cursor & 0x1FU;
    const RenderMeshBitWordPair *word_pair = (const RenderMeshBitWordPair *)(uintptr_t)word_addr;
    u32 raw_bits = word_pair->low;
    u32 max_quant;

    if (bit_shift != 0U) {
        raw_bits = (raw_bits >> bit_shift) | (word_pair->high << (32U - bit_shift));
    }
    if (bit_width < 32U) {
        raw_bits &= (1U << bit_width) - 1U;
    }

    max_quant = (1U << (bit_width & 31U)) - 1U;
    stream->bit_cursor = bit_cursor + bit_width;
    return (((f32)(f64)raw_bits / (f32)(s32)max_quant) * range_value) + min_value;
}

f32 RenderMesh_Update_0002(void *spline_raw, f32 sample_pos) {
    return WorldObj_Update_0034(spline_raw, sample_pos);
}

void RenderMesh_Get_0003(void *table_raw, s32 entry_count) {
    SwarmOffsetTable *table = table_raw;
    s32 slot_idx;

    table->count = (u32)entry_count;
    table->offsets[0] = (u32)(((entry_count * 4) + 0xF) & ~7);
    for (slot_idx = 1; slot_idx <= entry_count; slot_idx++) {
        table->offsets[slot_idx] = RENDER_MESH_PART01_UNINIT_OFFSET;
    }
}

s32 RenderMesh_Update_0004(s32 table_addr, void *src_data, s32 byte_size) {
    SwarmOffsetTable *table = (SwarmOffsetTable *)(uintptr_t)(u32)table_addr;
    void *table_raw = table;
    RenderMeshByteBuffer *bytes = table_raw;
    s32 max_slots = (s32)table->count;
    s32 slot_idx = 0;
    u32 start_offset;
    void *dst_ptr;

    while (slot_idx <= max_slots) {
        if (table->offsets[slot_idx] == RENDER_MESH_PART01_UNINIT_OFFSET) {
            break;
        }
        slot_idx++;
    }

    slot_idx--;
    start_offset = table->offsets[slot_idx];
    table->offsets[slot_idx + 1] = start_offset + (u32)byte_size;
    dst_ptr = &bytes->data[start_offset];

    if (src_data != NULL) {
        memcpy(dst_ptr, src_data, (size_t)byte_size);
    }
    return (s32)(uintptr_t)dst_ptr;
}

void RenderMesh_Update_0005(void *bit_cursor_raw, void *samples_raw, s32 sample_count) {
    u32 *bit_cursor_ptr = bit_cursor_raw;
    RenderMeshSampleChannel *samples = samples_raw;
    RenderMeshSplineState spline;
    u32 bit_cursor = *bit_cursor_ptr;
    s32 sample_idx;

    WorldObj_Update_0033(&spline, &bit_cursor);
    for (sample_idx = 0; sample_idx < sample_count; sample_idx++) {
        samples[sample_idx].value = RenderMesh_Update_0002(&spline, (f32)sample_idx);
    }

    bit_cursor += spline.bits_per_ctrl * ((spline.degree * 4U) + 6U);
    *bit_cursor_ptr = bit_cursor;
}

void RenderMesh_Update_0006(s32 bit_cursor_addr, void *samples_raw, s32 sample_count) {
    RenderMeshBitCursor *bit_cursor = (RenderMeshBitCursor *)(uintptr_t)(u32)bit_cursor_addr;
    RenderMeshSampleChannel *samples = samples_raw;
    s32 sample_idx;

    for (sample_idx = 0; sample_idx < sample_count; sample_idx++) {
        u32 raw_bits = WorldObj_Get_0043(bit_cursor, 0x20U);

        memcpy(&samples[sample_idx].value, &raw_bits, sizeof(f32));
    }
}

s32 RenderMesh_Update_0007(s32 src_table_addr, s32 dst_table_addr) {
    SwarmOffsetTable *src_table = (SwarmOffsetTable *)(uintptr_t)(u32)src_table_addr;
    SwarmOffsetTable *dst_table = (SwarmOffsetTable *)(uintptr_t)(u32)dst_table_addr;
    const RenderMeshTrackHeader *hdr = SwarmOffsetTable_GetEntry(src_table, 0);
    void *src_track_a = SwarmOffsetTable_GetEntry(src_table, 1);
    void *src_track_b = SwarmOffsetTable_GetEntry(src_table, 2);
    void *dst_track_a = SwarmOffsetTable_GetEntry(dst_table, 1);
    void *dst_track_b = SwarmOffsetTable_GetEntry(dst_table, 2);

    gWorldState_0036 = 1;
    gWorldState_0035 = 0;
    gWorldFloat_0037 = RENDER_MESH_PART01_TRACK_MIN_POS;
    gWorldState_0038 = RENDER_MESH_PART01_TRACK_MAX_POS;
    gWorldState_0034 = hdr->scale_0c;

    if (WorldObj_Update_0030(src_track_a, dst_track_a, hdr->count_14, 3, hdr->filter_radius, hdr->decode_mode) != 0) {
        gWorldState_0036 = 0;
        gWorldState_0035 = 1;
        gWorldFloat_0037 = RENDER_MESH_PART01_TRACK_MIN_NORM;
        gWorldState_0038 = RENDER_MESH_PART01_TRACK_MAX_NORM;
        gWorldState_0034 = hdr->scale_0c;

        return WorldObj_Update_0030(src_track_b, dst_track_b, hdr->count_10, 4, hdr->filter_radius, hdr->decode_mode) != 0;
    }

    return 0;
}

s32 RenderMesh_Update_0008(s32 spline_addr, s32 target_pos_raw) {
    RenderMeshSplineState *spline = (RenderMeshSplineState *)(uintptr_t)(u32)spline_addr;
    u32 target_pos = (u32)target_pos_raw;
    u32 stride_bits = (spline->degree * 4U) + 6U;
    u32 curr_start = spline->curr_span_start;
    u32 too_early = (target_pos < curr_start) ? 1U : 0U;

    if ((too_early != 0U) || (target_pos >= (curr_start + spline->span_count))) {
        u32 seg_idx = spline->curr_segment_idx;
        u32 seg_start = curr_start;
        u32 seg_end = seg_start + spline->span_count;
        u32 bit_cursor = spline->base_bit_cursor;

        if (too_early == 0U) {
            bit_cursor += seg_idx * stride_bits;
        } else {
            seg_idx = 0U;
            seg_start = 0U;
            seg_end = WorldObj_Get_0042((s32)bit_cursor, 6U);
        }

        while ((target_pos < seg_start) || (target_pos >= seg_end)) {
            u32 span;

            bit_cursor += stride_bits;
            seg_idx++;
            seg_start = seg_end;
            span = WorldObj_Get_0042((s32)bit_cursor, 6U);
            seg_end += span;
        }

        if (seg_idx != spline->curr_segment_idx) {
            spline->curr_span_start = seg_start;
            spline->curr_segment_idx = seg_idx;
            WorldObj_Update_0032(spline);
        }
    }

    return 0;
}

void RenderMesh_Update_0009(
    void *slot_raw,
    s32 table_addr,
    s32 base_addr,
    s32 allow_transition,
    void *transitioned_raw,
    void *prev_slot_raw
) {
    RenderMeshSlotState *slot = slot_raw;
    const SwarmOffsetTable *table = (const SwarmOffsetTable *)(uintptr_t)(u32)table_addr;
    SwarmOffsetTable *base_view = (SwarmOffsetTable *)(uintptr_t)(u32)base_addr;
    void *base_data = base_view;
    s32 *out_transitioned = transitioned_raw;
    RenderMeshSlotState *prev_slot = prev_slot_raw;
    s16 cur_anim_id = slot->anim_id;
    s16 target_anim_id = slot->target_id;

    if ((target_anim_id != cur_anim_id) && (allow_transition != 0)) {
        RenderMeshSlotState saved_slot = *slot;

        slot->dirty_flag = 1U;
        if (RenderMesh_LoadAnimSlot(slot, table, base_data, target_anim_id) != 0) {
            if (prev_slot != NULL) {
                *prev_slot = saved_slot;
                prev_slot->anim_id = cur_anim_id;
                prev_slot->target_id = cur_anim_id;
                prev_slot->dirty_flag = 1U;
            }

            slot->anim_id = target_anim_id;
            slot->target_id = target_anim_id;
            slot->frame = 0.0f;
            slot->loop_flag = 0U;
            slot->dirty_flag = 1U;
            if (out_transitioned != NULL) {
                *out_transitioned = 1;
            }
            return;
        }
    }

    if (out_transitioned != NULL) {
        *out_transitioned = 0;
    }
    (void)RenderMesh_LoadAnimSlot(slot, table, base_data, cur_anim_id);
}

void RenderMesh_Update_0010(void *slot_raw, void *out_delta_raw, void *out_yaw_delta_raw, void *actor_raw) {
    RenderMeshSlotState *slot = slot_raw;
    Vec3f *out_delta = out_delta_raw;
    f32 *out_yaw_delta = out_yaw_delta_raw;
    RenderMeshActorView *actor = actor_raw;
    SwarmOffsetTable *anim_table = WorldObj_Get_0036(slot);
    SwarmOffsetTable *group_table;
    const RenderMeshAnimMeta *anim_meta;
    Vec3f start_pos;
    Vec3f end_pos;
    f32 start_yaw;
    f32 end_yaw;
    f32 prev_frame;
    u32 last_frame_idx;
    f32 last_frame;

    out_delta->x = 0.0f;
    out_delta->y = 0.0f;
    out_delta->z = 0.0f;
    *out_yaw_delta = 0.0f;

    if ((actor->status_flags & RENDER_MESH_PART01_FLAG_FORCE_END) != 0U) {
        f32 force_frame = (f32)((s32)slot->frame_count - 1);

        slot->frame = force_frame;
        RenderMesh_Dispatch_0027(actor_raw, slot_raw, 0.0f, force_frame);
        actor->status_flags &= ~RENDER_MESH_PART01_FLAG_FORCE_END;
    }

    group_table = SwarmOffsetTable_GetEntry(anim_table, 3);
    anim_meta = SwarmOffsetTable_GetEntry(group_table, 0);

    WorldObj_Update_0027(slot_raw, 0, slot->frame, &start_pos);
    start_yaw = RenderMesh_SampleSlotYaw(slot, slot->frame);

    prev_frame = slot->frame;
    if ((actor->status_flags & RENDER_MESH_PART01_FLAG_FORCE_END) == 0U) {
        void *cam_raw = kCameraTable_0008;
        const RenderMeshTimingStep *timing = cam_raw;
        f64 frame_advance = (f64)(timing->frame_step * anim_meta->anim_speed) * RENDER_MESH_PART01_FRAME_RATE_SCALE;

        slot->frame = (f32)((f64)prev_frame + frame_advance);
    }

    RenderMesh_Dispatch_0027(actor_raw, slot_raw, prev_frame, slot->frame);

    last_frame_idx = (u32)(s32)slot->frame_count - 1U;
    last_frame = (f32)(s32)last_frame_idx;
    if (last_frame < slot->frame) {
        u16 loop_start = anim_meta->loop_start_frame;
        u32 wrap_frame_idx = (loop_start == 0xFFFFU) ? 0U : (u32)loop_start;
        f32 wrap_frame = (f32)(f64)wrap_frame_idx;

        WorldObj_Update_0027(slot_raw, 0, last_frame, &end_pos);
        end_yaw = RenderMesh_SampleSlotYaw(slot, last_frame);
        Math_Calc_0006(out_delta, out_delta, &end_pos);
        Math_Calc_0007(out_delta, out_delta, &start_pos);
        *out_yaw_delta += Math_Update_0050(end_yaw, start_yaw);

        slot->frame = (wrap_frame + slot->frame) - last_frame;
        if (last_frame < slot->frame) {
            slot->frame = wrap_frame;
        }
        if ((wrap_frame_idx >= last_frame_idx) &&
            (slot->anim_id == slot->target_id) &&
            (RenderMesh_Update_0017(slot_raw) == 0)) {
            slot->dirty_flag = 0U;
        }

        RenderMesh_Dispatch_0027(actor_raw, slot_raw, wrap_frame, slot->frame);
        WorldObj_Update_0027(slot_raw, 0, wrap_frame, &start_pos);
        start_yaw = RenderMesh_SampleSlotYaw(slot, wrap_frame);
        slot->loop_flag = 1U;
    }

    WorldObj_Update_0027(slot_raw, 0, slot->frame, &end_pos);
    end_yaw = RenderMesh_SampleSlotYaw(slot, slot->frame);
    Math_Calc_0006(out_delta, out_delta, &end_pos);
    Math_Calc_0007(out_delta, out_delta, &start_pos);
    *out_yaw_delta += Math_Update_0050(end_yaw, start_yaw);
}

void RenderMesh_Update_0011(void *slot_raw, void *eval_out_raw) {
    RenderMeshSlotState *slot = slot_raw;
    RenderMeshEvalState *eval_out = eval_out_raw;
    SwarmOffsetTable *anim_table;
    RenderMeshStreamBlock *rot_block;
    RenderMeshStreamBlock *pos_block;
    SwarmOffsetTable *fx_table;
    s32 loop_start;
    f32 frame;
    f32 frame_count;
    s32 idx_a;
    s32 idx_b;
    s32 idx_a_alt;
    s32 idx_b_alt;

    if ((slot->cache_handle == NULL) || (Boot_Stub_0008(slot->cache_handle) == 0)) {
        return;
    }

    anim_table = *slot->cache_handle;
    rot_block = SwarmOffsetTable_GetEntry(anim_table, 1);
    fx_table = SwarmOffsetTable_GetEntry(anim_table, 5);
    (void)SwarmOffsetTable_GetEntry(fx_table, 0);
    pos_block = SwarmOffsetTable_GetEntry(anim_table, 2);

    loop_start = slot->loop_start_frame;
    frame = slot->frame;
    frame_count = (f32)slot->frame_count;

    eval_out->rot_data = rot_block->data;
    eval_out->pos_data = pos_block->data;
    eval_out->scale_data_a = SwarmOffsetTable_GetEntry(fx_table, 1);
    eval_out->scale_data_b = SwarmOffsetTable_GetEntry(fx_table, 2);
    eval_out->frac = frame - (f32)RenderMesh_FloorToS32(frame);

    idx_a = RenderMesh_FloorToS32(frame);
    if (loop_start == 0xFFFF) {
        loop_start = 0;
        if (frame_count <= (f32)idx_a) {
            idx_a = 0;
        }
        idx_b = idx_a + 1;
        if (frame_count <= (f32)idx_b) {
            idx_b = 0;
        }
    } else {
        if ((frame_count - 1.0f) <= (f32)idx_a) {
            idx_a = RenderMesh_CeilToS32((f32)(u32)slot->loop_start_frame);
        }
        idx_b = idx_a + 1;
        if ((frame_count - 1.0f) <= (f32)idx_b) {
            idx_b = RenderMesh_CeilToS32((f32)(u32)slot->loop_start_frame);
        }
    }

    eval_out->frame_a_offset = idx_a * 4;
    eval_out->frame_b_offset = idx_b * 4;

    idx_a_alt = RenderMesh_FloorToS32(frame);
    if (frame_count <= (f32)idx_a_alt) {
        idx_a_alt = RenderMesh_CeilToS32((f32)loop_start);
    }
    idx_b_alt = idx_a_alt + 1;
    if (frame_count <= (f32)idx_b_alt) {
        idx_b_alt = RenderMesh_CeilToS32((f32)loop_start);
    }

    eval_out->frame_a_offset_alt = idx_a_alt * 4;
    eval_out->frame_b_offset_alt = idx_b_alt * 4;
}
