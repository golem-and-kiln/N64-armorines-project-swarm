/* Lighting/collision ray queries against actor OBBs, candidate sorting, and camera flash/HUD triggers. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/ray_obb_sort_flash.h"

static const RenderLightBoxFaceSpec s_box_faces[RENDER_LIGHT_BOX_FACES] = {
    { { 7U, 6U, 5U, 4U }, 4U, 0U },
    { { 4U, 5U, 1U, 0U }, 0U, 3U },
    { { 7U, 4U, 0U, 3U }, 3U, 2U },
    { { 6U, 7U, 3U, 2U }, 2U, 1U },
    { { 5U, 6U, 2U, 1U }, 1U, 0U },
    { { 0U, 1U, 2U, 3U }, 3U, 7U },
};

static s32 RenderLight_FloatToBits(f32 value) {
    s32 bits = 0;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static f32 RenderLight_Dot3(const Vec3f *a, const Vec3f *b) {
    return (a->x * b->x) + (a->y * b->y) + (a->z * b->z);
}

static s32 RenderLight_BBoxOverlap(const BBox3f *a, const BBox3f *b) {
    return (a->min.x < b->max.x) &&
           (b->min.x < a->max.x) &&
           (a->min.z < b->max.z) &&
           (b->min.z < a->max.z) &&
           (a->min.y < b->max.y) &&
           (b->min.y < a->max.y);
}

static void RenderLight_ExpandBoxCorners(const BBox3f *bbox, Vec3f *corners) {
    corners[0].x = bbox->min.x;
    corners[0].y = bbox->min.y;
    corners[0].z = bbox->min.z;

    corners[1].x = bbox->max.x;
    corners[1].y = bbox->min.y;
    corners[1].z = bbox->min.z;

    corners[2].x = bbox->max.x;
    corners[2].y = bbox->min.y;
    corners[2].z = bbox->max.z;

    corners[3].x = bbox->min.x;
    corners[3].y = bbox->min.y;
    corners[3].z = bbox->max.z;

    corners[4].x = bbox->min.x;
    corners[4].y = bbox->max.y;
    corners[4].z = bbox->min.z;

    corners[5].x = bbox->max.x;
    corners[5].y = bbox->max.y;
    corners[5].z = bbox->min.z;

    corners[6].x = bbox->max.x;
    corners[6].y = bbox->max.y;
    corners[6].z = bbox->max.z;

    corners[7].x = bbox->min.x;
    corners[7].y = bbox->max.y;
    corners[7].z = bbox->max.z;
}

static void RenderLight_EmitAlert(
    const RenderLightActor *actor,
    void *text_id_ptr,
    s16 sound_id,
    s32 broadcast_all
) {
    Camera_Get_0019(
        actor->camera,
        RENDER_LIGHT_FLASH_ALPHA,
        RENDER_LIGHT_FLASH_R,
        RENDER_LIGHT_FLASH_G,
        RENDER_LIGHT_FLASH_B,
        RENDER_LIGHT_FLASH_PARAM,
        RENDER_LIGHT_FLASH_PARAM,
        RENDER_LIGHT_FLASH_FADE_OUT
    );

    if (text_id_ptr != NULL) {
        if (broadcast_all != 0) {
            ActorSlot_Update_0028(gRenderState_0108, text_id_ptr);
        } else {
            const RenderLightIntSlot *slot = text_id_ptr;

            Camera_Update_0036(gWorldState_0088, (s32)(uintptr_t)actor->camera, slot->value);
        }
    }

    if (sound_id != 0) {
        Hud_Update_0112(
            sound_id,
            RenderLight_FloatToBits(actor->pos.x),
            RenderLight_FloatToBits(actor->pos.y),
            RenderLight_FloatToBits(actor->pos.z),
            0,
            -1
        );
    }
}

s32 RenderLight_Update_0044(void *actor_raw, void *event_raw) {
    RenderLightActor *actor = actor_raw;
    const RenderLightEventMsg *event_msg = event_raw;

    switch (event_msg->event_id) {
    case RENDER_LIGHT_EVT_SET_FLAG:
        actor->alert_flag_79c = 1;
        break;
    case RENDER_LIGHT_EVT_SET_PARAM_630:
        actor->damage_boost_timer_630 = RENDER_LIGHT_FLASH_RANGE;
        break;
    case RENDER_LIGHT_EVT_SET_PARAM_634:
        actor->cloak_timer_634 = RENDER_LIGHT_FLASH_RANGE;
        break;
    default:
        break;
    }

    RenderLight_EmitAlert(actor, event_msg->text_id_ptr, event_msg->sound_id, 0);
    return 1;
}

void RenderLight_Update_0045(void *actor_raw, void *text_id_raw, s16 sound_id) {
    const RenderLightActor *actor = actor_raw;

    RenderLight_EmitAlert(actor, text_id_raw, sound_id, 0);
}

s32 RenderLight_Update_0046(s32 actor_addr, s32 text_id_addr, s32 sound_id) {
    const RenderLightActor *actor = (const RenderLightActor *)(uintptr_t)(u32)actor_addr;
    RenderLightIntSlot *text_id_ptr = (RenderLightIntSlot *)(uintptr_t)(u32)text_id_addr;

    RenderLight_EmitAlert(actor, text_id_ptr, (s16)sound_id, 1);
    return 0;
}

s32 RenderLight_Dispatch_0047(
    void *query_raw,
    void *bounds_raw,
    void *target_actor_raw,
    s32 ray_origin_addr,
    void *corners_raw,
    void *bone_meta_raw,
    s32 part_index
) {
    RenderLightRayQuery *query = query_raw;
    Vec3f *ray_origin = (Vec3f *)(uintptr_t)(u32)ray_origin_addr;
    Vec3f *corners = corners_raw;
    const RenderLightBoneMeta *bone_meta = bone_meta_raw;
    s32 hit_found = 0;
    s32 face_idx;

    (void)bounds_raw;

    for (face_idx = 0; face_idx < RENDER_LIGHT_BOX_FACES; face_idx++) {
        const RenderLightBoxFaceSpec *spec = &s_box_faces[face_idx];
        Vec3f *face_quad[RENDER_LIGHT_QUAD_VERTS];
        Vec3f face_normal;
        Vec3f origin_to_corner;
        Vec3f hit_pos;
        f32 denom;
        f32 num;
        f32 hit_t;
        s32 edge_idx;
        s32 inside;
        s8 hit_mode;

        face_quad[0] = &corners[spec->quad_indices[0]];
        face_quad[1] = &corners[spec->quad_indices[1]];
        face_quad[2] = &corners[spec->quad_indices[2]];
        face_quad[3] = &corners[spec->quad_indices[3]];

        Math_Calc_0007(&face_normal, &corners[spec->normal_pos_idx], &corners[spec->normal_neg_idx]);

        denom = RenderLight_Dot3(&face_normal, &query->dir);
        if (denom == 0.0f) {
            continue;
        }

        Math_Calc_0007(&origin_to_corner, ray_origin, face_quad[0]);
        num = RenderLight_Dot3(&origin_to_corner, &face_normal);
        if (num == 0.0f) {
            continue;
        }

        hit_t = -num / denom;
        if (!(hit_t < query->min_t)) {
            continue;
        }

        hit_pos.x = ray_origin->x + (hit_t * query->dir.x);
        hit_pos.y = ray_origin->y + (hit_t * query->dir.y);
        hit_pos.z = ray_origin->z + (hit_t * query->dir.z);

        inside = 1;
        for (edge_idx = 0; edge_idx < RENDER_LIGHT_QUAD_VERTS; edge_idx++) {
            s32 next_idx = (edge_idx == (RENDER_LIGHT_QUAD_VERTS - 1)) ? 0 : (edge_idx + 1);
            Vec3f edge_vec;
            Vec3f to_hit;

            Math_Calc_0007(&edge_vec, face_quad[next_idx], face_quad[edge_idx]);
            Math_Calc_0007(&to_hit, &hit_pos, face_quad[edge_idx]);
            if (RenderLight_Dot3(&edge_vec, &to_hit) < 0.0f) {
                inside = 0;
                break;
            }
        }

        if (inside == 0) {
            continue;
        }

        if (AnimPose_Get_0158(target_actor_raw) != 0) {
            hit_mode = query->config->alt_mode_05;
        } else {
            hit_mode = query->config->mode_04;
        }

        if (RenderFx_Dispatch_0081(
                query,
                &face_normal,
                face_quad[0],
                0,
                (s32)hit_mode,
                query->config->float_10,
                0) != 0) {
            RenderLightHitState *hit_state = (RenderLightHitState *)(uintptr_t)(u32)gAnimState_0031;

            query->part_index_40 = part_index;
            query->hit_sub_34 = &hit_state->hit_pos_08;
            query->hit_sub_38 = &hit_state->aux_hit_word_04;
            query->hit_sub_3c = &hit_state->hit_index_14;
            query->hit_state_44 = hit_state;
            query->hit_actor_48 = target_actor_raw;

            if (bone_meta != NULL) {
                hit_state->bone_meta_18 = *bone_meta;
            }

            hit_found = 1;
        }
    }

    return hit_found;
}

void RenderLight_Update_0048(void *query_raw, void *actor_raw, s32 ray_origin_addr, void *ray_bounds_raw) {
    RenderLightRayQuery *query = query_raw;
    RenderLightActor *actor = actor_raw;
    const BBox3f *ray_bounds = ray_bounds_raw;
    Vec3f box_corners[RENDER_LIGHT_BOX_CORNERS];
    s32 is_special_actor = 0;
    u32 expand_scale = 0U;
    s32 model_handle_addr = 0;

    if (query->config->flags_00 < 0) {
        s32 desc_kind = actor->desc->kind;

        if ((desc_kind == RENDER_LIGHT_DESC_KIND_1) || (desc_kind == RENDER_LIGHT_DESC_KIND_4)) {
            is_special_actor = 1;
        }
    }

    if (actor->pose_array != NULL) {
        model_handle_addr = RenderMesh_Update_0064(actor);
    }

    if (model_handle_addr != 0) {
        RenderLightModelHandle *model_handle =
            (RenderLightModelHandle *)(uintptr_t)(u32)model_handle_addr;
        f32 max_scale = (actor->scale.x <= actor->scale.y) ? actor->scale.y : actor->scale.x;
        SwarmOffsetTable *parts_table = SwarmOffsetTable_GetEntry(model_handle->table, 3);
        s32 part_count = (s32)parts_table->count;
        s32 part_idx;

        if (max_scale <= actor->scale.z) {
            max_scale = actor->scale.z;
        }

        for (part_idx = 0; part_idx < part_count; part_idx++) {
            SwarmOffsetTable *part_entry = SwarmOffsetTable_GetEntry(parts_table, part_idx);
            RenderLightBoneMeta *bone_meta = SwarmOffsetTable_GetEntry(part_entry, 1);
            RenderLightPoseMtx *pose;
            f32 center_x;
            f32 center_y;
            f32 center_z;
            f32 radius;
            BBox3f part_box;
            f32 hit_dist;

            if ((bone_meta->group_mask_6c & actor->group_mask_15c) == 0U) {
                continue;
            }

            if (is_special_actor != 0) {
                u32 low_bits = (u32)(bone_meta->flags_65 & 3U);

                expand_scale = (low_bits < 4U) ? ((~low_bits) >> 31) : 0U;
            }

            pose = &actor->pose_array[part_idx];
            center_x = (f32)pose->tx;
            center_y = (f32)pose->ty;
            center_z = (f32)pose->tz;

            radius = (bone_meta->radius_60 * max_scale) + RENDER_LIGHT_RADIUS_PAD;
            if (expand_scale != 0U) {
                radius = (f32)((f64)radius * RENDER_LIGHT_RADIUS_MULT);
            }

            part_box.min.x = center_x - radius;
            part_box.min.y = center_y - radius;
            part_box.min.z = center_z - radius;
            part_box.max.x = center_x + radius;
            part_box.max.y = center_y + radius;
            part_box.max.z = center_z + radius;

            if ((RenderLight_BBoxOverlap(ray_bounds, &part_box) != 0) &&
                (RenderFx_Calc_0079(query, &part_box, &hit_dist) != 0)) {
                Matrix4f pose_mtx;

                CoreCtx_Calc_0028(&pose_mtx, pose);
                if (expand_scale != 0U) {
                    Math_Calc_0037(
                        &pose_mtx,
                        RENDER_LIGHT_BONE_EXPAND_SCALE,
                        RENDER_LIGHT_BONE_EXPAND_SCALE,
                        RENDER_LIGHT_BONE_EXPAND_SCALE
                    );
                }

                Math_Calc_0023(&pose_mtx, bone_meta, box_corners, RENDER_LIGHT_BOX_CORNERS);
                RenderLight_Dispatch_0047(
                    query,
                    ray_bounds_raw,
                    actor,
                    ray_origin_addr,
                    box_corners,
                    bone_meta,
                    part_idx
                );
            }
        }

        Boot_Update_0015(0, model_handle);
        return;
    }

    {
        s32 info_handle_addr = Boot_Update_0003(
            0,
            actor->anim_info_rom_addr,
            actor->anim_info_rom_size,
            RENDER_LIGHT_INFO_CACHE_TAG,
            0,
            0,
            "anim object info",
            1
        );

        if (info_handle_addr != 0) {
            RenderLightModelHandle *info_handle =
                (RenderLightModelHandle *)(uintptr_t)(u32)info_handle_addr;
            const BBox3f *local_bbox = SwarmOffsetTable_GetEntry(info_handle->table, 0);
            Vec3f local_corners[RENDER_LIGHT_BOX_CORNERS];

            RenderLight_ExpandBoxCorners(local_bbox, local_corners);
            Math_Calc_0023(&actor->transform_mtx, local_corners, box_corners, RENDER_LIGHT_BOX_CORNERS);
            Boot_Update_0015(0, info_handle);
        } else {
            RenderLight_ExpandBoxCorners(&actor->world_bbox, box_corners);
        }
    }

    RenderLight_Dispatch_0047(query, ray_bounds_raw, actor, ray_origin_addr, box_corners, NULL, -1);
}

void RenderLight_Update_0049(void *query_raw) {
    RenderLightRayQuery *query = query_raw;
    const RenderLightQueryConfig *config = query->config;
    RenderLightActor *origin_obj;
    Vec3f *origin_pos;
    BBox3f ray_bounds;
    void *scene_raw = gSceneRegistry;
    RenderLightSceneRegistry *scene = scene_raw;
    void *world_raw = gWorldState_0093;
    const RenderLightWorldState *world_state = world_raw;
    RenderLightSortEntry candidates[RENDER_LIGHT_MAX_CANDIDATES];
    s32 cand_count = 0;
    s32 scene_idx;
    s32 cand_idx;

    if ((config->mode_04 == 0) || (((u32)config->flags_00 & RENDER_LIGHT_FLAG_QUERY_ACTIVE) == 0U)) {
        return;
    }

    origin_obj = query->origin_obj;
    origin_pos = &origin_obj->pos;

    ray_bounds.min.x = (query->end_pos.x <= origin_pos->x) ? query->end_pos.x : origin_pos->x;
    ray_bounds.max.x = (origin_pos->x <= query->end_pos.x) ? query->end_pos.x : origin_pos->x;
    ray_bounds.min.y = (query->end_pos.y <= origin_pos->y) ? query->end_pos.y : origin_pos->y;
    ray_bounds.max.y = (origin_pos->y <= query->end_pos.y) ? query->end_pos.y : origin_pos->y;
    ray_bounds.min.z = (query->end_pos.z <= origin_pos->z) ? query->end_pos.z : origin_pos->z;
    ray_bounds.max.z = (origin_pos->z <= query->end_pos.z) ? query->end_pos.z : origin_pos->z;

    for (scene_idx = 0;
         (scene_idx < scene->actor_count) && (cand_count < RENDER_LIGHT_MAX_CANDIDATES);
         scene_idx++) {
        RenderLightActor *candidate = scene->actors[scene_idx];
        f32 cand_dist;

        if (origin_obj == candidate) {
            continue;
        }

        if (config->mode_04 == RENDER_LIGHT_EVT_MODE_CHECK_00) {
            const RenderLightHitState *anim_state =
                (const RenderLightHitState *)(uintptr_t)(u32)gAnimState_0031;

            if (anim_state->actor_00 == candidate) {
                continue;
            }
        }

        if ((((u32)config->flags_00 & RENDER_LIGHT_FLAG_SKIP_TYPE_64F) != 0U) &&
            (candidate->actor_type_c4 == RENDER_LIGHT_ACTOR_TYPE_SKIP)) {
            continue;
        }

        if ((origin_obj->kind_00 == RENDER_LIGHT_ACTOR_KIND_ATTACH) &&
            (origin_obj->owner_114 == candidate)) {
            if ((*origin_obj->flags_ptr_100 & RENDER_LIGHT_OWNER_FLAG_64) != 0U) {
                continue;
            }
            if (gActorFreezeFlag != 0U) {
                continue;
            }
            if ((candidate->desc->kind == RENDER_LIGHT_DESC_KIND_1) ||
                (candidate->desc->kind == RENDER_LIGHT_DESC_KIND_4)) {
                continue;
            }
        }

        if (RenderLight_BBoxOverlap(&candidate->world_bbox, &ray_bounds) == 0) {
            continue;
        }

        if (RenderFx_Calc_0079(query, &candidate->world_bbox, &cand_dist) != 0) {
            candidates[cand_count].actor = candidate;
            candidates[cand_count].dist = cand_dist;
            cand_count++;
        }
    }

    if (cand_count == 0) {
        return;
    }

    Anim_Update_0031(
        candidates,
        cand_count,
        (s32)sizeof(RenderLightSortEntry),
        RenderLight_Calc_0051,
        RenderLight_Get_0050
    );

    for (cand_idx = 0; cand_idx < cand_count; cand_idx++) {
        RenderLightActor *candidate;

        if (!(candidates[cand_idx].dist < query->min_t)) {
            break;
        }

        candidate = candidates[cand_idx].actor;
        if (((candidate->flags_e0 & RENDER_LIGHT_FLAG_ORIENT_MASK) != 0U) &&
            (world_state->disable_orient_19 == 0U)) {
            RenderLightProbeCtx probe_ctx;

            RenderLight_Update_0034(query, &probe_ctx);
            RenderLight_Update_0032(query, &probe_ctx, candidate);
        } else {
            RenderLight_Update_0048(query, candidate, (s32)(uintptr_t)origin_pos, &ray_bounds);
        }
    }
}

void RenderLight_Get_0050(void *entry_a_raw, void *entry_b_raw) {
    RenderLightSortEntry *entry_a = entry_a_raw;
    RenderLightSortEntry *entry_b = entry_b_raw;
    RenderLightSortEntry saved = *entry_a;

    *entry_a = *entry_b;
    *entry_b = saved;
}

s32 RenderLight_Calc_0051(s32 entry_a_addr, s32 entry_b_addr) {
    const RenderLightSortEntry *entry_a = (const RenderLightSortEntry *)(uintptr_t)(u32)entry_a_addr;
    const RenderLightSortEntry *entry_b = (const RenderLightSortEntry *)(uintptr_t)(u32)entry_b_addr;

    return (entry_a->dist < entry_b->dist) ? -1 : 1;
}
