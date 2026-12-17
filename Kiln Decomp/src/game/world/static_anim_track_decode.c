/* Animation track sampling, quantized stream decoding, and track decompression for world objects. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/static_anim_track_decode.h"

#include <string.h>

typedef void (*WorldObjTrackDecodeFn)(void *bit_cursor_raw, void *samples_raw, s32 sample_count);

static s32 WorldObj_FloorToInt(f32 value) {
    s32 trunc_val = (s32)value;

    if (value >= 0.0f) {
        return trunc_val;
    }
    return ((f32)trunc_val == value) ? trunc_val : (trunc_val - 1);
}

static s32 WorldObj_CeilToInt(f32 value) {
    s32 trunc_val = (s32)value;

    if (value <= 0.0f) {
        return trunc_val;
    }
    return ((f32)trunc_val == value) ? trunc_val : (trunc_val + 1);
}

static const WorldObjRestPose *WorldObj_GetRestPose(SwarmOffsetTable *anim_table, s32 bone_idx) {
    const WorldObjRestPoseTable *rest_table = SwarmOffsetTable_GetEntry(anim_table, 2);
    const void *rest_raw = &rest_table->data[bone_idx * (s32)rest_table->stride];

    return rest_raw;
}

static void WorldObj_DecodeRawSamples(void *bit_cursor_raw, void *samples_raw, s32 sample_count) {
    RenderMesh_Update_0006((s32)(uintptr_t)bit_cursor_raw, samples_raw, sample_count);
}

void WorldObj_Update_0027(void *slot_raw, s32 bone_idx, f32 frame, void *out_pos_raw) {
    const WorldObjAnimSlot *slot = slot_raw;
    Vec3f *out_pos = out_pos_raw;
    SwarmOffsetTable *anim_table = *slot->cache_handle;
    SwarmOffsetTable *track_group = SwarmOffsetTable_GetEntry(anim_table, 5);
    const WorldObjAnimTrackHeader *track_hdr = SwarmOffsetTable_GetEntry(track_group, 0);
    const WorldObjBoneTrackTable *track_table = SwarmOffsetTable_GetEntry(anim_table, 1);
    s16 pos_track_idx = track_table->refs[bone_idx].pos_track_idx;
    f32 sample_rate = track_hdr->sample_rate;
    f32 sample_count_f = track_hdr->sample_count_f;
    f32 sample_pos = frame * sample_rate;
    SwarmOffsetTable *pos_table;
    const Vec4f *samples;
    f32 frac;
    f32 inv_frac;
    u32 loop_frame;
    s32 idx0;
    s32 idx1;

    if (pos_track_idx == -1) {
        const WorldObjRestPose *rest_pose = WorldObj_GetRestPose(anim_table, bone_idx);

        *out_pos = rest_pose->pos;
        return;
    }

    pos_table = SwarmOffsetTable_GetEntry(track_group, 1);
    samples = SwarmOffsetTable_GetEntry(pos_table, (s32)pos_track_idx);

    idx0 = WorldObj_FloorToInt(sample_pos);
    frac = sample_pos - (f32)idx0;

    loop_frame = slot->loop_start_frame;
    if (loop_frame == WORLD_OBJ_LOOP_START_DEFAULT) {
        loop_frame = 0U;
    }

    idx1 = idx0 + 1;
    if ((f32)idx0 >= sample_count_f) {
        idx0 = WorldObj_CeilToInt((f32)loop_frame * sample_rate);
        idx1 = idx0 + 1;
    }
    if ((f32)idx1 >= sample_count_f) {
        idx1 = WorldObj_CeilToInt((f32)loop_frame * sample_rate);
    }

    inv_frac = 1.0f - frac;
    out_pos->x = (inv_frac * samples[idx0].x) + (frac * samples[idx1].x);
    out_pos->y = (inv_frac * samples[idx0].y) + (frac * samples[idx1].y);
    out_pos->z = (inv_frac * samples[idx0].z) + (frac * samples[idx1].z);
}

void WorldObj_Update_0028(void *slot_raw, s32 bone_idx, f32 frame, void *out_quat_raw) {
    const WorldObjAnimSlot *slot = slot_raw;
    Quat4f *out_quat = out_quat_raw;
    SwarmOffsetTable *anim_table = *slot->cache_handle;
    SwarmOffsetTable *track_group = SwarmOffsetTable_GetEntry(anim_table, 5);
    const WorldObjAnimTrackHeader *track_hdr = SwarmOffsetTable_GetEntry(track_group, 0);
    const WorldObjBoneTrackTable *track_table = SwarmOffsetTable_GetEntry(anim_table, 1);
    s16 rot_track_idx = track_table->refs[bone_idx].rot_track_idx;
    f32 sample_rate = track_hdr->sample_rate;
    f32 sample_count_f = track_hdr->sample_count_f;
    f32 sample_pos = frame * sample_rate;
    SwarmOffsetTable *rot_table;
    Quat4f *samples;
    f32 frac;
    s32 idx0;
    s32 idx1;

    if (rot_track_idx == -1) {
        const WorldObjRestPose *rest_pose = WorldObj_GetRestPose(anim_table, bone_idx);

        out_quat->x = (f32)rest_pose->quat_raw[0] * WORLD_OBJ_QUAT_FIXED_SCALE;
        out_quat->y = (f32)rest_pose->quat_raw[1] * WORLD_OBJ_QUAT_FIXED_SCALE;
        out_quat->z = (f32)rest_pose->quat_raw[2] * WORLD_OBJ_QUAT_FIXED_SCALE;
        out_quat->w = (f32)rest_pose->quat_raw[3] * WORLD_OBJ_QUAT_FIXED_SCALE;
        return;
    }

    rot_table = SwarmOffsetTable_GetEntry(track_group, 2);
    samples = SwarmOffsetTable_GetEntry(rot_table, (s32)rot_track_idx);

    idx0 = WorldObj_FloorToInt(sample_pos);
    if (slot->loop_start_frame == WORLD_OBJ_LOOP_START_DEFAULT) {
        if ((f32)idx0 >= sample_count_f) {
            idx0 = 0;
        }
        idx1 = idx0 + 1;
        if ((f32)idx1 >= sample_count_f) {
            idx1 = 0;
        }
    } else {
        if ((f32)idx0 >= (sample_count_f - 1.0f)) {
            idx0 = WorldObj_CeilToInt((f32)slot->loop_start_frame * sample_rate);
        }
        idx1 = idx0 + 1;
        if ((f32)idx1 >= (sample_count_f - 1.0f)) {
            idx1 = WorldObj_CeilToInt((f32)slot->loop_start_frame * sample_rate);
        }
    }

    frac = sample_pos - (f32)WorldObj_FloorToInt(sample_pos);
    CoreCtx_Update_0029(out_quat, frac, &samples[idx0], &samples[idx1]);
}

void WorldObj_Update_0029(void *bit_cursor_raw, void *samples_raw, s32 sample_count) {
    u32 *bit_cursor_ptr = bit_cursor_raw;
    WorldObjSampleChannel *samples = samples_raw;
    u32 bit_cursor = *bit_cursor_ptr;
    f32 min_val;
    f32 max_val;
    f32 range_val;
    u32 bit_width;
    s32 sample_idx;

    if (gWorldState_0036 != 0) {
        u32 min_bits = WorldObj_Get_0043(&bit_cursor, 0x20U);
        u32 max_bits = WorldObj_Get_0043(&bit_cursor, 0x20U);

        memcpy(&min_val, &min_bits, sizeof(f32));
        memcpy(&max_val, &max_bits, sizeof(f32));
    } else {
        u32 min_bits = WorldObj_Get_0043(&bit_cursor, 6U);
        u32 max_bits = WorldObj_Get_0043(&bit_cursor, 6U);
        f32 min_raw = WorldObj_Get_0039((f32)min_bits, 6);
        f32 max_raw = WorldObj_Get_0039((f32)max_bits, 6);

        min_val = WorldObj_Calc_0040(min_raw, gWorldFloat_0037, gWorldState_0038);
        max_val = WorldObj_Calc_0040(max_raw, gWorldFloat_0037, gWorldState_0038);
    }

    range_val = max_val - min_val;
    bit_width = WorldObj_Get_0043(&bit_cursor, 6U);

    for (sample_idx = 0; sample_idx < sample_count; sample_idx++) {
        samples[sample_idx].value = WorldObj_Calc_0045(&bit_cursor, bit_width, min_val, range_val);
    }

    *bit_cursor_ptr = bit_cursor;
}

s32 WorldObj_Update_0030(
    void *src_track_raw,
    void *dst_table_raw,
    s32 entry_count,
    s32 component_count,
    s32 filter_radius,
    s32 decode_mode
) {
    SwarmOffsetTable *dst_table = dst_table_raw;
    WorldObjTrackDecodeFn decode_fn = NULL;
    u32 bit_cursor;
    s32 entry_idx;

    switch (decode_mode) {
        case WORLD_OBJ_DECODE_SPLINE:
            decode_fn = RenderMesh_Update_0005;
            break;
        case WORLD_OBJ_DECODE_QUANT:
            decode_fn = WorldObj_Update_0029;
            break;
        case WORLD_OBJ_DECODE_RAW:
            decode_fn = WorldObj_DecodeRawSamples;
            break;
        default:
            break;
    }

    dst_table->count = (u32)entry_count;
    dst_table->offsets[0] = (u32)(((entry_count * 4) + 0xF) & ~7);

    for (entry_idx = 1; entry_idx <= entry_count; entry_idx++) {
        dst_table->offsets[entry_idx] = WORLD_OBJ_UNINIT_OFFSET;
    }

    for (entry_idx = 0; entry_idx < entry_count; entry_idx++) {
        s32 table_count = (s32)dst_table->count;
        s32 slot_idx = 0;

        if (table_count >= 0) {
            while (slot_idx <= table_count) {
                if (dst_table->offsets[slot_idx] == WORLD_OBJ_UNINIT_OFFSET) {
                    slot_idx--;
                    break;
                }
                slot_idx++;
            }
            if (slot_idx > table_count) {
                slot_idx--;
            }
        } else {
            slot_idx = -1;
        }

        dst_table->offsets[slot_idx + 1] =
            dst_table->offsets[slot_idx] + (u32)(gWorldState_0040 * 0x10);
    }

    bit_cursor = (u32)WorldObj_Get_0041((s32)(uintptr_t)src_track_raw);
    for (entry_idx = 0; entry_idx < entry_count; entry_idx++) {
        f32 *entry_floats = SwarmOffsetTable_GetEntry(dst_table, entry_idx);
        s32 comp_idx;

        for (comp_idx = 0; comp_idx < component_count; comp_idx++) {
            (void)WorldObj_Get_0043(&bit_cursor, 0x1FU);
            if (decode_fn != NULL) {
                decode_fn(&bit_cursor, &entry_floats[comp_idx], gWorldState_0039);
            }
        }
    }

    if ((component_count == WORLD_OBJ_QUAT_COMPONENTS) && (filter_radius != 0)) {
        for (entry_idx = 0; entry_idx < entry_count; entry_idx++) {
            f32 *entry_floats = SwarmOffsetTable_GetEntry(dst_table, entry_idx);
            s32 frame_count = gWorldState_0040;
            s32 comp_idx;

            for (comp_idx = 0; comp_idx < component_count; comp_idx++) {
                s32 dst_idx = comp_idx;
                s32 frame_idx;

                for (frame_idx = 0; frame_idx < frame_count; frame_idx++) {
                    f32 sum = 0.0f;
                    f32 weight_sum = 0.0f;
                    s32 offset;

                    for (offset = -filter_radius; offset <= filter_radius; offset++) {
                        s32 wrapped_frame = (frame_idx + offset + frame_count) % frame_count;

                        weight_sum += 1.0f;
                        sum += entry_floats[(wrapped_frame * 4) + comp_idx];
                    }

                    entry_floats[dst_idx] = sum / weight_sum;
                    dst_idx += 4;
                }
            }
        }
    }

    if (component_count == WORLD_OBJ_QUAT_COMPONENTS) {
        for (entry_idx = 0; entry_idx < entry_count; entry_idx++) {
            Quat4f *quats = SwarmOffsetTable_GetEntry(dst_table, entry_idx);
            s32 frame_idx;

            for (frame_idx = 0; frame_idx < gWorldState_0040; frame_idx++) {
                Math_Update_0053(&quats[frame_idx]);
            }
        }
    }

    return 1;
}
