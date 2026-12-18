/* Mesh FX event dispatch, actor orientation/aiming quaternions, bone chains, and matrix wobble. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/mesh_fx_bone_wobble.h"

static const f32 s_wobble_table[RENDER_MESH_WOBBLE_TABLE_LEN] = {
    0.5117999911308289f, 0.6133000254631042f, 0.7257000207901001f, 0.8108999729156494f,
    0.8370000123977661f, 0.739799976348877f, 0.6093000173568726f, 0.4077000021934509f,
    0.21690000593662262f, 0.07850000262260437f, 0.039500001817941666f, 0.0f,
    0.04969999939203262f, 0.14949999749660492f, 0.2897000014781952f, 0.40799999237060547f,
    0.5863999724388123f, 0.7829999923706055f, 0.9405999779701233f, 0.9868999719619751f,
    1.0f, 0.9337999820709229f, 0.7957000136375427f, 0.6597999930381775f,
    0.5745000243186951f, 0.508899986743927f, 0.4424000084400177f, 0.34850001335144043f,
    0.27239999175071716f, 0.23250000178813934f, 0.24869999289512634f, 0.34709998965263367f,
    0.4945000112056732f, 0.6424000263214111f, 0.7669000029563904f, 0.7894999980926514f,
    0.7017999887466431f, 0.6104999780654907f, 0.4797999858856201f, 0.31060001254081726f,
    0.21979999542236328f, 0.22450000047683716f, 0.24089999496936798f, 0.30630001425743103f,
    0.43309998512268066f, 0.5551000237464905f, 0.6211000084877014f, 0.6632999777793884f,
    0.676800012588501f, 0.6399000287055969f, 0.5756000280380249f, 0.499099999666214f,
    0.4357999861240387f, 0.35100001096725464f, 0.3122999966144562f, 0.24560000002384186f,
    0.2393999993801117f, 0.23499999940395355f, 0.323199987411499f, 0.41200000047683716f,
    0.5515999794006348f, 0.6491000056266785f, 0.7533000111579895f, 0.7432000041007996f,
    0.7246999740600586f, 0.6708999872207642f, 0.6104000210762024f, 0.5112000107765198f,
    0.4537999927997589f, 0.336899995803833f, 0.26510000228881836f, 0.2295999974012375f,
    0.2547999918460846f, 0.3407000005245209f, 0.47780001163482666f, 0.5774999856948853f,
    0.6625999808311462f, 0.7249000072479248f, 0.6948000192642212f, 0.638700008392334f,
    0.5679000020027161f, 0.47920000553131104f, 0.32739999890327454f, 0.20080000162124634f,
    0.12880000472068787f, 0.12039999663829803f, 0.12870000302791595f, 0.21170000731945038f,
    0.38089999556541443f, 0.4986000061035156f, 0.5626000165939331f, 0.6308000087738037f,
    0.7093999981880188f, 0.6510999798774719f, 0.5878999829292297f, 0.5249999761581421f,
    0.43140000104904175f, 0.27000001072883606f, 0.1671999990940094f, 0.11569999903440475f,
    0.12449999898672104f, 0.17710000276565552f, 0.2849000096321106f, 0.45419999957084656f,
    0.5866000056266785f, 0.6452000141143799f, 0.6868000030517578f, 0.7077000141143799f,
    0.6341000199317932f, 0.5422999858856201f, 0.47440001368522644f, 0.388700008392334f,
    0.2937999963760376f, 0.2680000066757202f, 0.29649999737739563f, 0.33180001378059387f,
    0.3901999890804291f, 0.47209998965263367f, 0.5217000246047974f, 0.5552999973297119f
};

s32 RenderMesh_Dispatch_0027(void *actor_raw, void *anim_handle, f32 min_frame, f32 max_frame) {
    RenderMeshActor *actor = actor_raw;
    void *fx_table_raw = kRenderTable_0009;
    const RenderMeshFxTableEntry *fx_table = fx_table_raw;
    void *fx_counter_raw = kRenderTable_0002;
    RenderMeshCounterSlot *fx_counter = fx_counter_raw;
    s32 check_group_mask;
    const RenderMeshFxMarker *markers;
    s32 marker_count;
    SwarmOffsetTable **model_handle = NULL;
    SwarmOffsetTable *fx_groups_table = NULL;
    s32 index;

    if (((actor->status_flags & RENDER_MESH_FLAG_FORCE_FX) == 0U) &&
        (anim_handle != actor->anim_slot_e4)) {
        return 0;
    }

    switch (actor->actor_type_c4) {
    case 203:
    case 213:
    case 214:
    case 223:
    case 233:
    case 243:
        check_group_mask = TRUE;
        break;
    default:
        check_group_mask = FALSE;
        break;
    }

    markers = RenderMesh_Update_0016(anim_handle);
    marker_count = RenderMesh_Update_0017(anim_handle);

    for (index = 0; index < marker_count; index++) {
        const RenderMeshFxMarker *marker = &markers[index];
        f32 trigger_frame = (f32)marker->trigger_frame;

        if ((trigger_frame >= min_frame) && (trigger_frame < max_frame)) {
            Vec3f world_pos;
            s32 should_emit = 1;

            if (marker->bone_index == -1) {
                Vec3f swapped_pos;

                swapped_pos.x = marker->local_pos.x;
                swapped_pos.y = marker->local_pos.z;
                swapped_pos.z = marker->local_pos.y;
                Math_Calc_0022(&actor->transform_mtx, &swapped_pos, &world_pos);
            } else {
                if (check_group_mask != FALSE) {
                    if ((fx_table[marker->marker_type].flags & RENDER_MESH_FX_FLAG_GROUP_MASK) != 0U) {
                        if (model_handle == NULL) {
                            s32 handle_addr = RenderMesh_Update_0064(actor_raw);

                            if (handle_addr != 0) {
                                model_handle = (SwarmOffsetTable **)(uintptr_t)(u32)handle_addr;
                                fx_groups_table = SwarmOffsetTable_GetEntry(*model_handle, 3);
                            }
                        }

                        if (model_handle != NULL) {
                            SwarmOffsetTable *group_entry =
                                SwarmOffsetTable_GetEntry(fx_groups_table, (s32)marker->bone_index);
                            const RenderMeshBoneMeta *bone_meta =
                                SwarmOffsetTable_GetEntry(group_entry, 1);

                            should_emit = (s32)(bone_meta->group_mask_6c & actor->group_mask_15c);
                        }
                    }
                }

                if (should_emit == 0) {
                    continue;
                }

                if (actor->mtx_addr != 0) {
                    RenderMeshFixedMtx *fixed_mtx_table =
                        (RenderMeshFixedMtx *)(uintptr_t)(u32)actor->mtx_addr;
                    Matrix4f bone_mtx;
                    Vec3f local_pos = marker->local_pos;

                    CoreCtx_Calc_0028(&bone_mtx, &fixed_mtx_table[marker->bone_index]);
                    Math_Calc_0022(&bone_mtx, &local_pos, &world_pos);
                } else {
                    world_pos = actor->pos;
                }
            }

            if (should_emit != 0) {
                s32 actor_addr = (s32)(uintptr_t)actor_raw;

                RenderFx_Get_0031(
                    actor_addr,
                    actor_addr,
                    (s32)marker->marker_type,
                    -1,
                    world_pos.x,
                    world_pos.y,
                    world_pos.z,
                    marker->fx_param0,
                    marker->fx_param1
                );
                fx_counter->value++;
            }
        }
    }

    if (model_handle != NULL) {
        Boot_Update_0015(0, model_handle);
    }

    return 0;
}

s32 RenderMesh_Update_0028(void *out_quat_raw, void *actor_raw) {
    Quat4f *out_quat = out_quat_raw;
    RenderMeshActor *actor = actor_raw;
    Quat4f lhs_quat;
    Quat4f rhs_quat;
    Quat4f result_quat;
    void *lhs_ptr;
    void *rhs_ptr;

    if (((actor->status_flags & RENDER_MESH_FLAG_ORIENT_LOCKED) != 0U) &&
        (actor->sub_obj_1bc->mtx_owner != NULL)) {
        f32 sin_half_pi = sinf(RENDER_MESH_HALF_PI_F);

        gMathFloat_0003 = sin_half_pi;
        rhs_quat.x = 0.0f;
        rhs_quat.y = sin_half_pi;
        rhs_quat.z = 0.0f;
        rhs_quat.w = cosf(RENDER_MESH_HALF_PI_F);
        lhs_ptr = &rhs_quat;
        rhs_ptr = &actor->sub_obj_1bc->mtx_owner->quat_130;
    } else if (actor->desc->actor_kind == 4) {
        f32 half_pitch = actor->pitch_26c * 0.5f;
        f32 sin_pitch = sinf(half_pitch);
        f32 half_yaw = (actor->yaw + RENDER_MESH_PI_F) * 0.5f;
        f32 sin_yaw = sinf(half_yaw);

        lhs_quat.x = sin_pitch;
        lhs_quat.y = 0.0f;
        lhs_quat.z = 0.0f;
        gMathFloat_0003 = sin_pitch;
        lhs_quat.w = cosf(half_pitch);

        rhs_quat.x = 0.0f;
        rhs_quat.y = sin_yaw;
        rhs_quat.z = 0.0f;
        gMathFloat_0003 = sin_yaw;
        rhs_quat.w = cosf(half_yaw);

        lhs_ptr = &lhs_quat;
        rhs_ptr = &rhs_quat;
    } else {
        f32 half_yaw = (actor->yaw + RENDER_MESH_PI_F) * 0.5f;
        f32 sin_yaw = sinf(half_yaw);

        rhs_quat.x = 0.0f;
        rhs_quat.y = sin_yaw;
        rhs_quat.z = 0.0f;
        gMathFloat_0003 = sin_yaw;
        rhs_quat.w = cosf(half_yaw);

        lhs_ptr = &rhs_quat;
        rhs_ptr = &actor->orient_quat_4c;
    }

    Math_Calc_0052(&result_quat, lhs_ptr, rhs_ptr);
    *out_quat = result_quat;
    return (s32)(uintptr_t)out_quat_raw;
}

void *RenderMesh_Update_0029(
    void *out_quat_raw,
    void *actor_raw,
    Vec3f origin_pos,
    void *out_delta_quat_raw,
    f32 max_angle_deg
) {
    Quat4f *out_quat = out_quat_raw;
    Quat4f *out_delta_quat = out_delta_quat_raw;
    Vec3f forward_axis = { 0.0f, 0.0f, 1.0f };
    Quat4f base_quat;
    Matrix4f base_mtx;
    Vec3f forward_dir;
    f32 best_dot;
    RenderMeshActor *best_target = NULL;
    Vec3f best_dir;
    void *actor_list_raw = gRenderState_0102;
    RenderMeshActor * const *actor_list = actor_list_raw;
    s32 actor_count;
    s32 index;

    RenderMesh_Update_0028(&base_quat, actor_raw);
    if (max_angle_deg == 0.0f) {
        if (out_delta_quat != NULL) {
            out_delta_quat->z = 0.0f;
            out_delta_quat->y = 0.0f;
            out_delta_quat->x = 0.0f;
            out_delta_quat->w = 1.0f;
        }
        *out_quat = base_quat;
        return out_quat_raw;
    }

    Math_Calc_0054(&base_quat, &base_mtx);
    Math_Calc_0022(&base_mtx, &forward_axis, &forward_dir);

    best_dot = cosf(max_angle_deg * RENDER_MESH_HALF_DEG_TO_RAD_F);
    actor_count = gRenderState_0103;

    for (index = 0; index < actor_count; index++) {
        RenderMeshActor *candidate = actor_list[index];

        if ((candidate == actor_raw) ||
            ((candidate->status_flags & RENDER_MESH_FLAG_SKIP_TARGET) != 0U) ||
            (candidate->active_154 == 0)) {
            continue;
        }

        {
            Vec3f cand_pos = candidate->pos;
            f32 pose_height;
            Vec3f to_cand;
            f32 dot;

            cand_pos.y += candidate->height_offset_60;
            pose_height = AnimPose_Dispatch_0119(candidate);
            cand_pos.y = (f32)((f64)cand_pos.y + ((f64)pose_height * 0.5));
            Math_Calc_0007(&to_cand, &cand_pos, &origin_pos);
            Math_Update_0011(&to_cand);

            dot = (forward_dir.x * to_cand.x) + (forward_dir.y * to_cand.y) + (forward_dir.z * to_cand.z);
            if (dot > best_dot) {
                best_dot = dot;
                best_dir = to_cand;
                best_target = candidate;
            }
        }
    }

    if (best_target != NULL) {
        Vec3f rot_axis;
        f32 angle;
        f32 half_rot_angle;
        f32 sin_half;
        Quat4f delta_quat;
        Quat4f combined_quat;

        Math_Calc_0010(&rot_axis, &forward_dir, &best_dir);
        Math_Update_0011(&rot_axis);
        angle = Math_Calc_0059(best_dot);
        half_rot_angle =
            angle * sqrtf(sqrtf(1.0f - (angle / (max_angle_deg * RENDER_MESH_HALF_DEG_TO_RAD_F)))) * 0.5f;
        sin_half = sinf(half_rot_angle);
        gMathFloat_0003 = sin_half;
        delta_quat.x = rot_axis.x * sin_half;
        delta_quat.y = rot_axis.y * sin_half;
        delta_quat.z = rot_axis.z * sin_half;
        delta_quat.w = cosf(half_rot_angle);
        Math_Calc_0052(&combined_quat, &base_quat, &delta_quat);

        if (out_delta_quat != NULL) {
            *out_delta_quat = delta_quat;
        }
        *out_quat = combined_quat;
        return out_quat_raw;
    }

    if (out_delta_quat != NULL) {
        out_delta_quat->z = 0.0f;
        out_delta_quat->y = 0.0f;
        out_delta_quat->x = 0.0f;
        out_delta_quat->w = 1.0f;
    }
    *out_quat = base_quat;
    return out_quat_raw;
}

void RenderMesh_Update_0030(
    void *anim_obj_raw,
    void *chain_state_raw,
    void *target_mtx_raw,
    Vec3f target_pos,
    Vec3f ref_dir,
    s32 start_node_idx
) {
    RenderMeshBoneChainState *chain_state = chain_state_raw;
    const RenderMeshTargetTransform *target_mtx = target_mtx_raw;
    s32 model_handle_addr;
    SwarmOffsetTable **model_handle;
    SwarmOffsetTable *nodes_table;
    void *node_entry;
    const RenderMeshBoneMeta *node_meta;
    s32 node_idx;
    s32 index;
    Vec3f mtx_pos;
    Vec3f side_axis;
    Vec3f cross_vec;
    f32 dot;

    if ((chain_state->type_34 == 0x3D) || (chain_state->count_12 >= 0x17)) {
        return;
    }

    model_handle_addr = RenderMesh_Update_0064(anim_obj_raw);
    if (model_handle_addr == 0) {
        return;
    }

    model_handle = (SwarmOffsetTable **)(uintptr_t)(u32)model_handle_addr;
    nodes_table = SwarmOffsetTable_GetEntry(*model_handle, 3);
    node_entry = SwarmOffsetTable_GetEntry(nodes_table, start_node_idx);
    node_meta = SwarmOffsetTable_GetEntry(node_entry, 1);

    if ((node_meta->flags_65 & 3U) == 3U) {
        Boot_Update_0015(0, model_handle);
        return;
    }

    node_idx = start_node_idx;
    for (index = 0; index < 4; index++) {
        chain_state->chain_ids_14[index] = (s8)node_idx;
        node_idx = (s32)node_meta->next_node_64;
        if (node_idx != -1) {
            node_entry = SwarmOffsetTable_GetEntry(nodes_table, node_idx);
            node_meta = SwarmOffsetTable_GetEntry(node_entry, 1);
        }
    }

    Boot_Update_0015(0, model_handle);
    chain_state->count_12 = 0x19;

    mtx_pos = target_mtx->pos_30;
    Math_Calc_0007(&target_pos, &target_pos, &mtx_pos);
    Math_Calc_0010(&side_axis, &target_pos, &ref_dir);
    Math_Update_0011(&side_axis);
    Math_Update_0011(&target_pos);
    Math_Update_0011(&ref_dir);
    Math_Calc_0010(&cross_vec, &side_axis, &target_pos);

    dot = (cross_vec.x * ref_dir.x) + (cross_vec.y * ref_dir.y) + (cross_vec.z * ref_dir.z);
    Math_Calc_0008(&side_axis, &side_axis, dot);
    Math_Update_0011(&side_axis);
    chain_state->dir_18 = side_axis;
}

void RenderMesh_Update_0031(s32 frame_seed, s32 mode_flags, s32 mtx_addr) {
    Matrix4f *mtx = (Matrix4f *)(uintptr_t)(u32)mtx_addr;
    void *frame_counter_raw = kCoreTable_0017;
    const RenderMeshCounterSlot *frame_counter = frame_counter_raw;
    u32 phase_idx;
    Vec3f axis;
    f32 angle = 0.0f;
    Vec3f pos;
    Matrix4f base_mtx;
    Matrix4f rot_mtx;
    s32 angle_bits;

    phase_idx = frame_counter->value +
        ((u32)(mode_flags & RENDER_MESH_WOBBLE_PHASE_MASK) * 50U) +
        (((u32)frame_seed & 0xFFFFU) / 113U);
    if ((mode_flags & RENDER_MESH_WOBBLE_ALT_FLAG) == 0) {
        phase_idx += 40U;
    }

    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;

    switch (mode_flags & RENDER_MESH_WOBBLE_MASK) {
    case RENDER_MESH_WOBBLE_MODE_02:
        axis.x = 0.0f;
        axis.y = s_wobble_table[(phase_idx + 12U) % RENDER_MESH_WOBBLE_TABLE_LEN];
        axis.z = 1.0f;
        angle = s_wobble_table[phase_idx % RENDER_MESH_WOBBLE_TABLE_LEN] - 0.5f;
        break;
    case RENDER_MESH_WOBBLE_MODE_82:
        axis.x = 1.0f;
        axis.y = s_wobble_table[(phase_idx + 12U) % RENDER_MESH_WOBBLE_TABLE_LEN];
        axis.z = 0.0f;
        angle = 2.0f * (s_wobble_table[phase_idx % RENDER_MESH_WOBBLE_TABLE_LEN] - 0.5f);
        break;
    case RENDER_MESH_WOBBLE_MODE_40:
        axis.x = s_wobble_table[(phase_idx + 12U) % RENDER_MESH_WOBBLE_TABLE_LEN];
        axis.y = s_wobble_table[(phase_idx + 42U) % RENDER_MESH_WOBBLE_TABLE_LEN];
        axis.z = s_wobble_table[(phase_idx + 110U) % RENDER_MESH_WOBBLE_TABLE_LEN];
        angle = 2.0f * (s_wobble_table[(phase_idx + 30U) % RENDER_MESH_WOBBLE_TABLE_LEN] - 0.5f);
        break;
    case RENDER_MESH_WOBBLE_MODE_01:
        angle = (s_wobble_table[(phase_idx + 70U) % RENDER_MESH_WOBBLE_TABLE_LEN] - 0.5f) *
            RENDER_MESH_WOBBLE_01_SCALE_F;
        break;
    default:
        return;
    }

    Math_Update_0011(&axis);
    pos.x = mtx->m[3][0];
    pos.y = mtx->m[3][1];
    pos.z = mtx->m[3][2];
    Math_Calc_0031(&base_mtx, mtx);
    Math_Calc_0008(&pos, &pos, -1.0f);
    Math_Calc_0036(&base_mtx, pos.x, pos.y, pos.z);

    memcpy(&angle_bits, &angle, sizeof(angle_bits));
    Math_Update_0029(&rot_mtx, angle_bits, axis.x, axis.y, axis.z);
    CoreCtx_Calc_0023(mtx, &base_mtx, &rot_mtx);

    Math_Calc_0008(&pos, &pos, -1.0f);
    Math_Calc_0036(mtx, pos.x, pos.y, pos.z);
}
