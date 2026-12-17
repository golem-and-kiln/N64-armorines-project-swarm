/* Ribbon trail node lifecycle, billboard orientation, vertex ring interpolation, and proximity alert helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/ribbon_trail_node_ring.h"

#include <string.h>

static s32 RenderDl_FloatToBits(f32 value) {
    s32 bits = 0;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static f32 RenderDl_Vec3DistSq(Vec3f *pos_a, Vec3f *pos_b) {
    Vec3f delta;

    Math_Calc_0007(&delta, pos_a, pos_b);
    return (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z);
}

static f32 RenderDl_CalcNodeBlend(const RenderDlTrailInstance *trail, const RenderDlTrailNode *node) {
    f32 fade = RENDER_DL_HALF -
               (cosf((node->life / trail->config->node_life) * RENDER_DL_PI) * RENDER_DL_HALF);
    f32 trail_life = trail->life;
    f32 min_life = trail->config->min_life;

    if (trail_life <= min_life) {
        fade *= RENDER_DL_HALF - (cosf((trail_life / min_life) * RENDER_DL_PI) * RENDER_DL_HALF);
    }
    return (f32)(1.0 - (f64)fade);
}

static void RenderDl_LerpRingVertex(RenderDlVtx *out_vtx,
                                    const RenderDlMeshParams *mesh_params,
                                    const RenderDlRingVertexDesc *desc,
                                    f32 blend) {
    Vec3f vec_a_base = mesh_params->ring_vecs_a[desc->idx_a].pos;
    Vec3f vec_b_base = mesh_params->ring_vecs_b[desc->idx_b].pos;
    Vec3f pos_a;
    Vec3f pos_b;
    s32 chan;

    Math_Calc_0008(&pos_a, &vec_a_base, mesh_params->radius_a);
    Math_Calc_0008(&pos_b, &vec_b_base, mesh_params->radius_b);

    out_vtx->ob[0] = (s16)(s32)(pos_a.x + (blend * (pos_b.x - pos_a.x)));
    out_vtx->ob[1] = (s16)(s32)(pos_a.y + (blend * (pos_b.y - pos_a.y)));
    out_vtx->ob[2] = (s16)(s32)(pos_a.z + (blend * (pos_b.z - pos_a.z)));

    for (chan = 0; chan < 4; chan++) {
        u8 base_val = desc->color_a[3 - chan];
        u8 target_val = desc->color_b[3 - chan];
        f32 lerped = (f32)base_val + (blend * (f32)((s32)target_val - (s32)base_val));

        out_vtx->cn[chan] = (u8)(u32)lerped;
    }
}

void RenderDl_Update_0047(s32 unused_p1, void *entity_raw) {
    RenderDlAlertEntity *entity = entity_raw;
    void *registry_raw = gSceneRegistry;
    RenderDlSceneRegistry *registry = registry_raw;
    void *actor_head_raw = gAnimState_0048;
    RenderDlPlayerActor * const *actor_head = actor_head_raw;
    RenderDlPlayerActor *actor;
    s32 entry_idx;

    (void)unused_p1;

    for (entry_idx = 0; entry_idx < registry->entry_count_efc; entry_idx++) {
        RenderDlWorldEntry *entry = registry->entries_dfc[entry_idx];

        if (entry->active > 0) {
            if (RenderDl_Vec3DistSq(&entry->pos, &entity->pos) <= RENDER_DL_PROXIMITY_SQ_THRESHOLD) {
                entity->proximity_flag = 1;
                return;
            }
        }
    }

    actor = *actor_head;
    while (actor != NULL) {
        if ((entity->owner != actor) && (actor->active > 0)) {
            if (RenderDl_Vec3DistSq(&actor->pos, &entity->pos) <= RENDER_DL_PROXIMITY_SQ_THRESHOLD) {
                entity->proximity_flag = 1;
                return;
            }
        }
        actor = actor->next;
    }
}

s32 RenderDl_Update_0048(void *ctx_raw, void *trail_raw, void *world_mtx_raw) {
    RenderDlTrailInstance *trail = trail_raw;
    s32 node_addr = RenderFx_Update_0013((s32)(uintptr_t)ctx_raw, (s32)(uintptr_t)trail_raw);
    RenderDlTrailNode *node = (RenderDlTrailNode *)(uintptr_t)(u32)node_addr;

    if (node != NULL) {
        RenderDlTrailNode *prev_node;

        trail->idle_frames = 0;
        node->attach_entity = NULL;
        node->life = trail->config->node_life;
        Math_Calc_0033(world_mtx_raw, &node->pos);

        if ((trail->flags & RENDER_DL_TRAIL_FLAG_STORE_SCALES) != 0U) {
            Math_Update_0034(world_mtx_raw, &node->scales);
        } else {
            CoreCtx_Calc_0026(world_mtx_raw, &node->mtx_buffers[0]);
            CoreCtx_Calc_0026(world_mtx_raw, &node->mtx_buffers[1]);
        }

        prev_node = node->prev;
        node->segment_len = 0.0f;
        node->arc_fraction = 0.0f;
        if (prev_node != NULL) {
            f32 seg_len = sqrtf(RenderDl_Vec3DistSq(&node->pos, &prev_node->pos));

            prev_node->segment_len = seg_len;
            trail->total_length += seg_len;
        }

        if (trail->config->uv_mode == RENDER_DL_UV_MODE_NORMALIZED) {
            if (trail->total_length > 0.0f) {
                f32 accum_len = 0.0f;
                RenderDlTrailNode *iter = trail->head;

                while (iter != NULL) {
                    iter->arc_fraction = accum_len / trail->total_length;
                    accum_len += iter->segment_len;
                    iter = iter->next;
                }
            }
        } else {
            if (prev_node != NULL) {
                trail->uv_scroll += prev_node->segment_len * RENDER_DL_ARC_SCROLL_STEP;
            }
            node->arc_fraction = trail->uv_scroll;
        }
    }

    return node_addr;
}

void RenderDl_Update_0049(void *trail_raw, void *node_raw, void *out_vtx_raw, void *mesh_params_raw) {
    const RenderDlTrailInstance *trail = trail_raw;
    const RenderDlTrailNode *node = node_raw;
    RenderDlVtx *out_vtx = out_vtx_raw;
    const RenderDlMeshParams *mesh_params = mesh_params_raw;
    f32 blend = RenderDl_CalcNodeBlend(trail, node);
    s32 i;

    for (i = 0; i < mesh_params->ring_verts; i++) {
        RenderDl_LerpRingVertex(&out_vtx[i], mesh_params, &mesh_params->ring_profile[i], blend);
    }
}

void RenderDl_Update_0050(void *trail_raw,
                          void *node_raw,
                          void *out_vtx_raw,
                          f32 u_coord,
                          void *mesh_params_raw) {
    const RenderDlTrailInstance *trail = trail_raw;
    const RenderDlTrailNode *node = node_raw;
    RenderDlVtx *out_vtx = out_vtx_raw;
    const RenderDlMeshParams *mesh_params = mesh_params_raw;
    f32 blend = RenderDl_CalcNodeBlend(trail, node);
    f32 v_coord = 0.0f;
    s32 i;

    for (i = 0; i < mesh_params->ring_verts; i++) {
        RenderDl_LerpRingVertex(&out_vtx[i], mesh_params, &mesh_params->ring_profile[i], blend);
        out_vtx[i].tc[0] = (s16)(s32)(mesh_params->tex_u_scale * u_coord);
        out_vtx[i].tc[1] = (s16)(s32)(mesh_params->tex_v_scale * v_coord);
        v_coord += mesh_params->v_step;
    }
}

s32 RenderDl_Update_0051(s32 ctx_addr, void *trail_raw) {
    RenderDlTrailInstance *trail = trail_raw;
    void *timing_raw = kCameraTable_0008;
    RenderDlFrameTiming *timing = timing_raw;
    f32 saved_dt = timing->frame_step;
    RenderDlTrailNode *node;
    RenderDlTrailOwner *owner;

    if ((trail->flags & RENDER_DL_TRAIL_FLAG_ANIM_TIMESCALE) != 0U) {
        timing->frame_step = saved_dt * gAnimFloat_0013;
    }
    if ((trail->flags & RENDER_DL_TRAIL_FLAG_USE_OWNER_ALPHA) != 0U) {
        timing->frame_step *= gRenderFloat_0019;
    }
    if ((trail->flags & RENDER_DL_TRAIL_FLAG_DETACH_TIMEOUT) != 0U) {
        trail->idle_frames++;
        if (trail->idle_frames >= RENDER_DL_DETACH_TIMEOUT_FRAMES) {
            trail->owner = NULL;
        }
    }
    if (trail->frame_limit_2c >= 0.0f) {
        trail->timer_30 += timing->frame_step;
    }

    trail->life -= timing->frame_step;
    if (trail->life < 0.0f) {
        trail->life = 0.0f;
    }

    node = trail->head;
    while (node != NULL) {
        RenderDlTrailNode *next = node->next;

        if ((trail->life <= 0.0f) && (node->life > 0.0f)) {
            node->life = 0.0f;
        }
        if (node->life <= 0.0f) {
            node->life -= 1.0f;
            if (node->life < RENDER_DL_NODE_RETIRE_LIFE) {
                RenderFx_Update_0014(ctx_addr, trail, node);
            }
        } else {
            node->life -= timing->frame_step;
            if (node->life < 0.0f) {
                node->life = 0.0f;
            }
        }

        node = next;
    }

    owner = trail->owner;
    if ((owner != NULL) &&
        ((trail->flags & RENDER_DL_TRAIL_FLAG_USE_OWNER_ALPHA) != 0U) &&
        ((owner->flags & RENDER_DL_OWNER_FLAG_SKIP_DETACH) == 0U)) {
        RenderFx_Calc_0026(trail);
    }

    timing->frame_step = saved_dt;

    if (trail->node_count != 0) {
        return 1;
    }
    if ((trail->life != 0.0f) && (trail->owner != NULL)) {
        return 1;
    }
    return 0;
}

void RenderDl_Update_0052(void *curr_node_raw, s32 next_node_addr, s32 camera_ctx_addr, void *out_mtx_raw) {
    RenderDlTrailNode *curr_node = curr_node_raw;
    RenderDlTrailNode *next_node = (RenderDlTrailNode *)(uintptr_t)(u32)next_node_addr;
    RenderDlCameraView *cam_view = (RenderDlCameraView *)(uintptr_t)(u32)camera_ctx_addr;
    Matrix4f *out_mtx = out_mtx_raw;
    Vec3f seg_dir;
    Vec3f local_fwd;
    Vec3f view_fwd;
    Vec3f up_vec;
    Vec3f right_vec;
    f32 proj_dot;

    Math_Calc_0007(&seg_dir, &curr_node->pos, &next_node->pos);
    Math_Update_0011(&seg_dir);

    local_fwd.x = 0.0f;
    local_fwd.y = 0.0f;
    local_fwd.z = 1.0f;
    Math_Calc_0025(&cam_view->view_mtx, &local_fwd, &view_fwd);

    view_fwd.y = -view_fwd.y;
    view_fwd.z = -view_fwd.z;
    proj_dot = (view_fwd.x * seg_dir.x) + (view_fwd.y * seg_dir.y) + (view_fwd.z * seg_dir.z);

    Math_Calc_0008(&up_vec, &view_fwd, proj_dot);
    Math_Calc_0007(&up_vec, &seg_dir, &up_vec);
    Math_Update_0011(&up_vec);

    Math_Calc_0010(&right_vec, &view_fwd, &up_vec);
    Math_Update_0011(&right_vec);

    Math_Calc_0008(&right_vec, &right_vec, curr_node->scales.x);
    Math_Calc_0008(&up_vec, &up_vec, curr_node->scales.y);
    Math_Calc_0008(&view_fwd, &view_fwd, curr_node->scales.z);

    Math_Calc_0020(out_mtx);
    out_mtx->m[0][0] = right_vec.x;
    out_mtx->m[0][1] = right_vec.y;
    out_mtx->m[0][2] = right_vec.z;
    out_mtx->m[1][0] = up_vec.x;
    out_mtx->m[1][1] = up_vec.y;
    out_mtx->m[1][2] = up_vec.z;
    out_mtx->m[2][0] = view_fwd.x;
    out_mtx->m[2][1] = view_fwd.y;
    out_mtx->m[2][2] = view_fwd.z;
    out_mtx->m[3][0] = curr_node->pos.x;
    out_mtx->m[3][1] = curr_node->pos.y;
    out_mtx->m[3][2] = curr_node->pos.z;
}

void RenderDl_Update_0053(void *trail_raw, s32 camera_ctx_addr) {
    const RenderDlTrailInstance *trail = trail_raw;
    void *frame_idx_raw = kBootTable_0027;
    const u32 *frame_buf_idx = frame_idx_raw;
    Matrix4f mtx;
    RenderDlTrailNode *curr;
    RenderDlTrailNode *next;

    if (trail->node_count < 2) {
        return;
    }

    curr = trail->head;
    next = curr->next;
    if (curr != NULL) {
        Math_Calc_0028(&mtx,
                       RenderDl_FloatToBits(curr->scales.x),
                       RenderDl_FloatToBits(curr->scales.y),
                       RenderDl_FloatToBits(curr->scales.z));
    } else {
        Math_Calc_0020(&mtx);
    }

    while ((curr != NULL) && (next != NULL)) {
        RenderDlTrailNode *node_a = curr;
        RenderDlTrailNode *node_b = next;

        while ((node_a != NULL) && (node_b != NULL) &&
               (node_a->pos.x == node_b->pos.x) &&
               (node_a->pos.y == node_b->pos.y) &&
               (node_a->pos.z == node_b->pos.z)) {
            node_a = node_b;
            node_b = node_b->next;
        }

        if ((node_a != NULL) && (node_b != NULL)) {
            RenderDl_Update_0052(node_a, (s32)(uintptr_t)node_b, camera_ctx_addr, &mtx);
        } else {
            mtx.m[3][0] = curr->pos.x;
            mtx.m[3][1] = curr->pos.y;
            mtx.m[3][2] = curr->pos.z;
        }

        CoreCtx_Calc_0026(&mtx, &curr->mtx_buffers[*frame_buf_idx]);
        curr = next;
        next = curr->next;
    }

    if (curr != NULL) {
        mtx.m[3][0] = curr->pos.x;
        mtx.m[3][1] = curr->pos.y;
        mtx.m[3][2] = curr->pos.z;
        CoreCtx_Calc_0026(&mtx, &curr->mtx_buffers[*frame_buf_idx]);
    }
}

void RenderDl_Update_0054(void *trail_raw) {
    RenderDlTrailInstance *trail = trail_raw;
    void *frame_idx_raw = kBootTable_0027;
    const u32 *frame_buf_idx = frame_idx_raw;
    RenderDlTrailNode *node = trail->head;
    s32 updated = 0;

    trail->total_length = 0.0f;

    while (node != NULL) {
        RenderDlAttachEntity *attach_ent = node->attach_entity;

        if (attach_ent != NULL) {
            if ((uintptr_t)attach_ent == RENDER_DL_DETACH_COPY_SENTINEL) {
                node->mtx_buffers[*frame_buf_idx] = node->mtx_buffers[*frame_buf_idx ^ 1U];
                node->attach_entity = NULL;
            } else {
                Matrix4f mtx;
                f32 scale = (attach_ent->type_desc->use_alt_scale != 0)
                                ? RENDER_DL_MESH_SCALE_ALT
                                : RENDER_DL_MESH_SCALE_BASE;

                CoreCtx_Calc_0028(&mtx, &attach_ent->mtx_slots[*frame_buf_idx]);
                Math_Calc_0037(&mtx, scale, scale, scale);
                Math_Calc_0021(&mtx);
                Math_Calc_0033(&mtx, &node->pos);

                if ((trail->flags & RENDER_DL_TRAIL_FLAG_STORE_SCALES) != 0U) {
                    Math_Update_0034(&mtx, &node->scales);
                } else {
                    CoreCtx_Calc_0026(&mtx, &node->mtx_buffers[*frame_buf_idx]);
                }
            }

            updated = 1;
            node->life = trail->config->node_life;
        }

        if (node->prev != NULL) {
            f32 seg_len = sqrtf(RenderDl_Vec3DistSq(&node->pos, &node->prev->pos));

            node->prev->segment_len = seg_len;
            trail->total_length += seg_len;
        }

        node = node->next;
    }

    if (updated != 0) {
        trail->life = trail->config->init_life;
    }
}
