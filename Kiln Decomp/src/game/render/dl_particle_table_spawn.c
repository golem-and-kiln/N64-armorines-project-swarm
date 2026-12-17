/* Display-list particle/effect spawning from pool tables with orientation, randomization, and bone attachment. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/dl_particle_table_spawn.h"

static s32 RenderDl_FloatBits(f32 value) {
    s32 bits = 0;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static f32 RenderDl_BitsToFloat(s32 bits) {
    f32 value = 0.0f;

    memcpy(&value, &bits, sizeof(value));
    return value;
}

static u32 RenderDl_ReadWord(const void *buf) {
    const SwarmU32Slot *slot = buf;

    return slot->value;
}

static u8 RenderDl_ReadByte(const void *buf) {
    const DlParticleTableSpawnByteSlot *slot = buf;

    return slot->value;
}

static f32 RenderDl_SampleRange(const DlParticleTableSpawnRangePair *pair) {
    u32 packed = ((u32)pair->base << 16) | (u32)pair->rand_span;

    return ActorFx_Update_0064((s32)packed);
}

static s32 RenderDl_ResolveAnimMode(const DlParticleTableSpawnSubCfg *sub_cfg,
                                    s32 anim_mode_param,
                                    s32 *should_spawn) {
    switch ((RenderDlPart04AnimMode)sub_cfg->mode_0e) {
        case RENDER_DL_PART04_MODE_CFG_FIXED_A:
            return RENDER_DL_PART04_MODE_NEG4;
        case RENDER_DL_PART04_MODE_CFG_FIXED_B:
            return RENDER_DL_PART04_MODE_NEG5;
        case RENDER_DL_PART04_MODE_CFG_NONNEG:
            if (0.0f <= (f32)anim_mode_param) {
                return anim_mode_param;
            }
            *should_spawn = 0;
            return 0;
        case RENDER_DL_PART04_MODE_CFG_PASSTHRU:
            return anim_mode_param;
        case RENDER_DL_PART04_MODE_CFG_FIXED_C:
            return RENDER_DL_PART04_MODE_NEG6;
        case RENDER_DL_PART04_MODE_CFG_FIXED_D:
            return RENDER_DL_PART04_MODE_NEG7;
        case RENDER_DL_PART04_MODE_CFG_CLAMP:
        default:
            if (anim_mode_param == RENDER_DL_PART04_MODE_NEG5 ||
                anim_mode_param == RENDER_DL_PART04_MODE_NEG3 ||
                anim_mode_param == RENDER_DL_PART04_MODE_NEG2) {
                return anim_mode_param;
            }
            return RENDER_DL_PART04_MODE_NEG3;
    }
}

static s32 RenderDl_IsDuplicateOwner(const DlParticleTableSpawnPool *pool,
                                     const DlParticleTableSpawnEffectEntry *effect_entry,
                                     const void *dedup_owner) {
    s32 bucket_idx = (s32)effect_entry->sub_cfg_38->bucket_08;
    const DlParticleTableSpawnEntity *node =
        (const DlParticleTableSpawnEntity *)(uintptr_t)pool->bucket_lists[bucket_idx].head;

    while (node != NULL) {
        if (node->owner_10c == dedup_owner && node->entry_100 == effect_entry) {
            return 1;
        }
        node = node->bucket_next_1d0;
    }

    return 0;
}

static void RenderDl_BuildBasisMatrix(void *source_raw,
                                      DlParticleTableSpawnActor *owner_actor,
                                      const DlParticleTableSpawnEffectEntry *effect_entry,
                                      const Vec3f *spawn_pos,
                                      const Quat4f *orient_quat,
                                      Matrix4f *basis_mtx,
                                      u32 *extra_flags_out) {
    s32 attached_mode = 0;

    *extra_flags_out = 0U;

    if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_ATTACH_SRC) != 0U) {
        u8 source_kind = RenderDl_ReadByte(source_raw);

        if (source_kind == RENDER_DL_PART04_SOURCE_ACTOR) {
            const DlParticleTableSpawnActor *source_actor = source_raw;

            if ((source_actor->status_flags & RENDER_DL_PART04_ACTOR_FLAG_OWNER_MTX) != 0U) {
                *extra_flags_out = RENDER_DL_PART04_ENTITY_FLAG_ATTACH_MTX;
                attached_mode = 1;
                Math_Calc_0028(
                    basis_mtx,
                    RenderDl_FloatBits(RENDER_DL_PART04_NEG_ONE),
                    RenderDl_FloatBits(RENDER_DL_PART04_POS_ONE),
                    RenderDl_FloatBits(RENDER_DL_PART04_NEG_ONE)
                );
            }
        } else if (source_kind == RENDER_DL_PART04_SOURCE_ENTITY) {
            DlParticleTableSpawnSourceEntity *source_entity = source_raw;
            u32 frame_idx = RenderDl_ReadWord(kBootTable_0027);
            f32 scale_val;

            attached_mode = 1;
            if ((source_entity->flags & RENDER_DL_PART04_ENTITY_FLAG_RENDERED) == 0U) {
                s32 cam_ctx_addr = 0;
                f32 abs_depth = 0.0f;

                if (RenderDl_ReadWord(gRenderState_0111) == 1U) {
                    DlParticleTableSpawnCamera *world_cam =
                        (DlParticleTableSpawnCamera *)(uintptr_t)(u32)gWorldState_0089;
                    Vec3f view_pos;

                    cam_ctx_addr = gWorldState_0089;
                    Math_Calc_0022(&world_cam->view_mtx, &source_entity->header.pos, &view_pos);
                    abs_depth = (view_pos.z < 0.0f) ? -view_pos.z : view_pos.z;
                }
                RenderDl_Dispatch_0009(
                    source_entity,
                    &source_entity->mtx_slots[frame_idx],
                    cam_ctx_addr,
                    abs_depth
                );
                source_entity->flags |= RENDER_DL_PART04_ENTITY_FLAG_RENDERED;
            }

            CoreCtx_Calc_0028(basis_mtx, &source_entity->mtx_slots[frame_idx]);
            scale_val = (source_entity->type_desc_100->model_ctx != 0) ?
                        RENDER_DL_PART04_SCALE_MODEL :
                        RENDER_DL_PART04_SCALE_SPRITE;
            Math_Calc_0037(basis_mtx, scale_val, scale_val, scale_val);
            if ((source_entity->type_desc_100->flags & RENDER_DL_PART04_TYPE_FLAG_HEIGHT_SHIFT) != 0U) {
                Math_Calc_0036(
                    basis_mtx,
                    0.0f,
                    -(source_entity->scale_y_138 * source_entity->scale_factor_13c),
                    0.0f
                );
            }
        } else {
            const DlParticleTableSpawnHeader *source_hdr = source_raw;

            attached_mode = 1;
            Math_Calc_0027(
                basis_mtx,
                RenderDl_FloatBits(source_hdr->pos.x),
                RenderDl_FloatBits(source_hdr->pos.y),
                RenderDl_FloatBits(source_hdr->pos.z)
            );
        }
    }

    if (attached_mode != 0) {
        return;
    }

    if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_IDENTITY_MTX) != 0U) {
        Math_Calc_0020(basis_mtx);
    } else {
        Quat4f orient_local;

        if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_AIM_OWNER) != 0U) {
            s32 aim_steps = 0;

            if (owner_actor != NULL &&
                owner_actor->desc->kind == RENDER_DL_PART04_ACTOR_KIND_PLAYER &&
                AnimPose_Get_0128(owner_actor) != 0) {
                const void *cam_tick_raw = kCameraTable_0008;
                const SwarmCameraTick *cam_tick = cam_tick_raw;
                f32 speed_val = RenderDl_SampleRange(&effect_entry->vel_cfg_30->speed);

                aim_steps = (s32)((f32)(s32)speed_val *
                                  RENDER_DL_PART04_AIM_STEP_RATE *
                                  cam_tick->delta_time);
            }

            if (aim_steps != 0) {
                AnimPose_Update_0121(
                    &orient_local,
                    owner_actor,
                    spawn_pos->x,
                    spawn_pos->y,
                    spawn_pos->z,
                    aim_steps
                );
            } else {
                AnimPose_Update_0122(
                    &orient_local,
                    owner_actor,
                    spawn_pos->x,
                    spawn_pos->y,
                    spawn_pos->z
                );
            }
        } else {
            orient_local = *orient_quat;
        }

        Math_Calc_0054(&orient_local, basis_mtx);
    }
}

static DlParticleTableSpawnEntity *RenderDl_AllocEntity(DlParticleTableSpawnPool *pool, u8 bucket_idx) {
    DlParticleTableSpawnEntity *entity;
    SwarmListHeader *bucket_list;

    if (pool->free_list.head == 0U) {
        u32 idx;

        for (idx = 0U; idx <= (u32)bucket_idx; idx++) {
            if (pool->bucket_lists[idx].tail != 0U) {
                RenderDl_Update_0013(
                    pool,
                    (DlParticleTableSpawnEntity *)(uintptr_t)pool->bucket_lists[idx].tail
                );
                break;
            }
        }
    }

    entity = (DlParticleTableSpawnEntity *)(uintptr_t)pool->free_list.head;
    if (entity == NULL) {
        return NULL;
    }

    ListHead_Remove(&pool->free_list, entity);
    bucket_list = &pool->bucket_lists[bucket_idx];
    CoreList_Get_0001(bucket_list, (s32)(uintptr_t)entity);
    entity->owner_list_1c8 = bucket_list;
    entity->active_next_1d8 = NULL;
    entity->active_prev_1d4 = NULL;
    entity->flags = RENDER_DL_PART04_ENTITY_FLAG_POOL_ALLOC;
    return entity;
}

static void RenderDl_ApplyColorShift(const DlParticleTableSpawnColorCfg *color_cfg,
                                     DlParticleTableSpawnEntity *entity) {
    s32 hue_range = (s32)color_cfg->hue_rand_0c;
    s32 hue_shift = 0;
    s32 sat_range;
    s32 sat_shift = 0;
    s32 val_range;
    s32 val_shift = 0;
    s8 hue_s8;
    s32 sat_u8;
    s32 val_u8;
    u8 hue_rgb[3];
    u8 sat_rgb[3];
    u8 prim_rgb[3];
    u8 env_rgb[3];

    if (hue_range != 0) {
        hue_shift = (Math_Update_0056() % (hue_range * 2)) - (s32)(u8)color_cfg->hue_rand_0c;
    }
    sat_range = (s32)color_cfg->sat_rand_0d;
    if (sat_range != 0) {
        sat_shift = Math_Update_0056() % sat_range;
    }
    val_range = (s32)color_cfg->val_rand_0e;
    if (val_range != 0) {
        val_shift = Math_Update_0056() % val_range;
    }

    hue_s8 = (s8)hue_shift;
    sat_u8 = (s32)((u32)sat_shift & 0xFFU);
    val_u8 = (s32)((u32)val_shift & 0xFFU);

    Anim_Get_0060(
        hue_s8,
        (s8)color_cfg->base_prim_rgb[0],
        (s8)color_cfg->base_prim_rgb[1],
        (s8)color_cfg->base_prim_rgb[2],
        &hue_rgb[0],
        &hue_rgb[1],
        &hue_rgb[2]
    );
    Anim_Get_0061(
        sat_u8,
        (s8)hue_rgb[0],
        (s8)hue_rgb[1],
        (s8)hue_rgb[2],
        &sat_rgb[0],
        &sat_rgb[1],
        &sat_rgb[2]
    );
    Anim_Get_0062(
        val_u8,
        (s32)sat_rgb[0],
        (s32)sat_rgb[1],
        (s32)sat_rgb[2],
        &prim_rgb[0],
        &prim_rgb[1],
        &prim_rgb[2]
    );

    Anim_Get_0060(
        hue_s8,
        (s8)color_cfg->base_env_rgb[0],
        (s8)color_cfg->base_env_rgb[1],
        (s8)color_cfg->base_env_rgb[2],
        &hue_rgb[0],
        &hue_rgb[1],
        &hue_rgb[2]
    );
    Anim_Get_0061(
        sat_u8,
        (s8)hue_rgb[0],
        (s8)hue_rgb[1],
        (s8)hue_rgb[2],
        &sat_rgb[0],
        &sat_rgb[1],
        &sat_rgb[2]
    );
    Anim_Get_0062(
        val_u8,
        (s32)sat_rgb[0],
        (s32)sat_rgb[1],
        (s32)sat_rgb[2],
        &env_rgb[0],
        &env_rgb[1],
        &env_rgb[2]
    );

    entity->prim_rgb[0] = prim_rgb[0];
    entity->prim_rgb[1] = prim_rgb[1];
    entity->prim_rgb[2] = prim_rgb[2];
    entity->env_rgb[0] = env_rgb[0];
    entity->env_rgb[1] = env_rgb[1];
    entity->env_rgb[2] = env_rgb[2];
}

static void RenderDl_InsertActiveList(DlParticleTableSpawnPool *pool, DlParticleTableSpawnEntity *entity) {
    const DlParticleTableSpawnEntity *anchor =
        (const DlParticleTableSpawnEntity *)(uintptr_t)pool->active_list.head;

    while (anchor != NULL) {
        if (anchor->entry_100 == entity->entry_100) {
            break;
        }
        anchor = anchor->active_next_1d8;
    }

    if (anchor != NULL) {
        CoreList_Get_0003(&pool->active_list, (s32)(uintptr_t)anchor, (s32)(uintptr_t)entity);
    } else if ((entity->entry_100->flags & RENDER_DL_PART04_ENTRY_FLAG_HEAD_INSERT) != 0U) {
        CoreList_Get_0001(&pool->active_list, (s32)(uintptr_t)entity);
    } else {
        CoreList_Get_0002(&pool->active_list, (s32)(uintptr_t)entity);
    }

    entity->flags |= RENDER_DL_PART04_ENTITY_FLAG_ACTIVE_LIST;
}

static void RenderDl_AttachToHitBone(DlParticleTableSpawnEntity *entity) {
    void *hit_state_raw = gRenderState_0085;
    DlParticleTableSpawnHitState *hit_state = hit_state_raw;
    DlParticleTableSpawnActor *hit_actor = hit_state->primary_actor;
    s32 hit_bone_idx = hit_state->hit_bone_idx;
    u8 hit_mode;
    Matrix4f hit_bone_mtx;
    Matrix4f hit_inv_mtx;
    const void *hit_dir_raw = gAnimState_0038;
    const Vec3f *hit_dir_src = hit_dir_raw;
    Vec3f hit_dir_local;

    if (hit_actor == NULL || hit_bone_idx == -1) {
        return;
    }

    entity->anim_mode_1b4 = RENDER_DL_PART04_MODE_NEG4;
    hit_mode = RenderDl_ReadByte(&gRenderState_0090);

    CoreCtx_Calc_0028(&hit_bone_mtx, &hit_actor->bone_mtx_table[hit_bone_idx]);
    CoreCtx_Calc_0022(&hit_inv_mtx, &hit_bone_mtx);
    Math_Calc_0022(&hit_inv_mtx, &hit_state->primary_pos, &entity->attach_offset_40);

    hit_dir_local = *hit_dir_src;
    Math_Update_0011(&hit_dir_local);
    Math_Calc_0025(&hit_inv_mtx, &hit_dir_local, &entity->header.rot);

    entity->flags |= RENDER_DL_PART04_ENTITY_FLAG_ATTACH_BONE;
    entity->attach_actor_11c = hit_actor;
    entity->bone_index_1b5 = gRenderState_0088;

    if (hit_actor->desc->kind == RENDER_DL_PART04_ACTOR_KIND_PLAYER) {
        void *aim_target_raw;

        if (entity->parent_114 != NULL) {
            aim_target_raw = &entity->parent_114->pos;
        } else {
            aim_target_raw = &hit_state->primary_pos;
        }

        PlayerWep_Update_0006(
            (s32)(uintptr_t)hit_actor,
            &hit_actor->mtx_owner_150,
            aim_target_raw,
            3
        );
    }

    if (entity->header.instance_id == RENDER_DL_PART04_ID_BOUNCE_MARKER && hit_mode == 2U) {
        entity->flags |= RENDER_DL_PART04_ENTITY_FLAG_REVERSE_FN;
    }
}

s32 RenderDl_Dispatch_0014(void * p1,
                           void * p2,
                           s32 p3,
                           s32 p4,
                           s32 p5,
                           s32 p6,
                           s32 p7,
                           s32 p8,
                           s32 p9,
                           s32 p10,
                           s32 p11,
                           s32 p12,
                           s32 p13,
                           s32 p14,
                           s32 p15,
                           s32 p16,
                           s32 p17,
                           s32 p18,
                           s32 p19) {
    DlParticleTableSpawnPool *pool = p1;
    void *source_raw = p2;
    DlParticleTableSpawnActor *owner_actor = (DlParticleTableSpawnActor *)(uintptr_t)(u32)p3;
    void *ref_count_raw = (SwarmU32Slot *)(uintptr_t)(u32)p4;
    s32 *ref_count_ptr = ref_count_raw;
    void *attach_actor = (SwarmU32Slot *)(uintptr_t)(u32)p5;
    s32 effect_group_id = p6;
    Vec3f rot_offset;
    Quat4f orient_quat;
    Vec3f spawn_pos;
    void *surface_ptr = (SwarmU32Slot *)(uintptr_t)(u32)p17;
    s32 spawned_count = 0;
    u8 pose_scratch[0xF0];
    const DlParticleTableSpawnKeyLookup *key_table;
    const DlParticleTableSpawnEffectArray *effect_array;
    DlParticleTableSpawnActor *dist_actor;
    void *dedup_owner = NULL;
    u8 freeze_mask;
    s32 first_idx = 0;
    s32 last_idx = 0;
    s32 entry_idx;

    if (RenderDl_ReadWord(gWorldState_0098) != 0U) {
        return 0;
    }

    rot_offset.x = RenderDl_BitsToFloat(p7);
    rot_offset.y = RenderDl_BitsToFloat(p8);
    rot_offset.z = RenderDl_BitsToFloat(p9);
    orient_quat.x = RenderDl_BitsToFloat(p10);
    orient_quat.y = RenderDl_BitsToFloat(p11);
    orient_quat.z = RenderDl_BitsToFloat(p12);
    orient_quat.w = RenderDl_BitsToFloat(p13);
    spawn_pos.x = RenderDl_BitsToFloat(p14);
    spawn_pos.y = RenderDl_BitsToFloat(p15);
    spawn_pos.z = RenderDl_BitsToFloat(p16);

    gAnimState_0031 = (s32)(uintptr_t)pose_scratch;
    key_table = SwarmOffsetTable_GetEntry(pool->effect_table_7864, 1);
    if (AnimPose_Get_0099(
            (s32)(uintptr_t)key_table->keys,
            key_table->count,
            (u32)effect_group_id,
            &first_idx,
            &last_idx) == 0) {
        gAnimState_0031 = (s32)(uintptr_t)gRenderState_0085;
        return 0;
    }

    effect_array = SwarmOffsetTable_GetEntry(pool->effect_table_7864, 2);
    {
        void *player_slot_raw = gAnimState_0048;
        DlParticleTableSpawnActorSlot *player_slot = player_slot_raw;

        dist_actor = player_slot->actor;
    }

    if (owner_actor != NULL) {
        u8 owner_kind = owner_actor->kind_00;

        if (owner_kind == 0U) {
            dedup_owner = owner_actor->sub_80;
            owner_actor = NULL;
        } else if (owner_kind < RENDER_DL_PART04_SOURCE_ACTOR_MAX) {
            dedup_owner = owner_actor;
        }
    }

    freeze_mask = (gActorFreezeFlag == RENDER_DL_PART04_FREEZE_ACTIVE) ?
                  RENDER_DL_PART04_FREEZE_MASK_FROZEN :
                  RENDER_DL_PART04_FREEZE_MASK_NORMAL;

    for (entry_idx = first_idx; entry_idx <= last_idx; entry_idx++) {
        const DlParticleTableSpawnEffectEntry *effect_entry = &effect_array->entries[entry_idx];
        const DlParticleTableSpawnSubCfg *sub_cfg = effect_entry->sub_cfg_38;
        s32 should_spawn = ((effect_entry->freeze_mask_10 & freeze_mask) != 0U) ? 1 : 0;
        Vec3f cam_delta;
        f32 dist_sq;
        s32 anim_mode;
        Matrix4f basis_mtx;
        u32 extra_flags = 0U;
        s32 copy_count;
        s32 copy_idx;

        if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_DEDUP_OWNER) != 0U &&
            dedup_owner != NULL &&
            RenderDl_IsDuplicateOwner(pool, effect_entry, dedup_owner) != 0) {
            should_spawn = 0;
        }

        if (dist_actor != NULL) {
            Math_Calc_0007(&cam_delta, &spawn_pos, &dist_actor->pos);
        } else {
            cam_delta.x = 0.0f;
            cam_delta.y = 0.0f;
            cam_delta.z = 0.0f;
        }

        dist_sq = (cam_delta.x * cam_delta.x) +
                  (cam_delta.y * cam_delta.y) +
                  (cam_delta.z * cam_delta.z);

        if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_FAR_ONLY) != 0U) {
            if (RENDER_DL_PART04_DIST_CULL_SQ <= dist_sq) {
                should_spawn = 0;
            }
        } else if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_NEAR_ONLY) != 0U) {
            if (dist_sq <= RENDER_DL_PART04_DIST_CULL_SQ) {
                should_spawn = 0;
            }
        }

        anim_mode = RenderDl_ResolveAnimMode(sub_cfg, p18, &should_spawn);

        if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_SPLIT_REQ) != 0U) {
            if (gRenderState_0112 == 0U || (p19 & 1) == 0) {
                should_spawn = 0;
            }
        }
        if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_NON_SPLIT) != 0U) {
            if (gRenderState_0112 != 0U) {
                should_spawn = 0;
            }
        }

        if (sub_cfg->spawn_chance_04 != RENDER_DL_PART04_CHANCE_ALWAYS) {
            s32 roll = (Math_Update_0056() % RENDER_DL_PART04_CHANCE_ALWAYS) + 1;

            if ((s32)sub_cfg->spawn_chance_04 < roll) {
                should_spawn = 0;
            }
        }

        if (should_spawn == 0) {
            continue;
        }

        if (sub_cfg->scene_cmd_0f != 0U) {
            RenderSet_Update_0054(
                gSceneRegistry,
                (s32)sub_cfg->scene_cmd_0f,
                (s32)(uintptr_t)&spawn_pos
            );
        }

        RenderDl_BuildBasisMatrix(
            source_raw,
            owner_actor,
            effect_entry,
            &spawn_pos,
            &orient_quat,
            &basis_mtx,
            &extra_flags
        );

        {
            s32 count_rand = 0;

            if (sub_cfg->count_rand_07 != 0) {
                count_rand = Math_Update_0056() % ((s32)sub_cfg->count_rand_07 + 1);
            }
            copy_count = (s32)sub_cfg->count_base_06 + count_rand;
        }

        for (copy_idx = 0; copy_idx < copy_count; copy_idx++) {
            s32 life_rand = 0;
            s32 max_life;
            DlParticleTableSpawnEntity *entity;
            s32 init_age;
            Vec3f speed_dir;
            Vec3f velocity;
            Vec3f offset_local;
            f32 speed_scale;
            u32 tex_mode = 0U;

            if (sub_cfg->life_rand_02 != 0) {
                life_rand = Math_Update_0056() % ((s32)sub_cfg->life_rand_02 + 1);
            }
            max_life = (s32)sub_cfg->life_base_00 + life_rand;
            if (max_life == 0) {
                continue;
            }

            entity = RenderDl_AllocEntity(pool, (u8)sub_cfg->bucket_08);
            if (entity == NULL) {
                break;
            }

            spawned_count++;
            Boot_Update_0057(&entity->tex_desc_104, (s32)effect_entry->tex_id_04);

            entity->header.rot.x = 0.0f;
            entity->header.rot.y = 0.0f;
            entity->header.rot.z = 0.0f;
            entity->header.vel_24.x = 0.0f;
            entity->header.vel_24.y = 0.0f;
            entity->header.vel_24.z = 0.0f;
            entity->header.state_3c = 0U;

            entity->entry_100 = effect_entry;
            entity->anim_mode_1b4 = (s8)anim_mode;
            entity->header.instance_id = (u16)(u32)effect_group_id;
            entity->attached_110 = (RenderDl_ReadByte(source_raw) == RENDER_DL_PART04_SOURCE_ENTITY) ?
                                   source_raw :
                                   NULL;
            entity->owner_10c = dedup_owner;
            entity->parent_114 = owner_actor;
            entity->ref_count_118 = ref_count_ptr;
            if (ref_count_ptr != NULL) {
                *ref_count_ptr += 1;
            }

            entity->attach_actor_11c = attach_actor;
            entity->flags = (entity->flags & RENDER_DL_PART04_ENTITY_FLAG_PRESERVE) |
                            (u32)p19 |
                            extra_flags;

            if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_SPLIT_REQ) != 0U) {
                if ((entity->flags & RENDER_DL_PART04_ENTITY_FLAG_ALT_SWAP) != 0U) {
                    tex_mode = 2U;
                } else if (gRenderState_0112 == 2U) {
                    tex_mode = 1U;
                }
            }
            entity->tex_desc_104.word0 |= (tex_mode << 30);
            entity->fx_active_1bd = 0U;

            init_age = (s32)sub_cfg->init_age_0d;
            if (init_age < 0) {
                entity->age_124 = (f32)init_age;
            } else {
                s32 delay = (init_age != 0) ? (Math_Update_0056() % (init_age + 1)) : 0;

                entity->age_124 = -(f32)delay;
            }

            entity->osc_phase_x_180 = RenderDl_SampleRange(&effect_entry->osc_cfg_2c->pairs[2]) *
                                      RENDER_DL_PART04_TWO_PI;
            entity->osc_amp_x_188 = RenderDl_SampleRange(&effect_entry->osc_cfg_2c->pairs[1]) *
                                    RENDER_DL_PART04_OSC_AMP_SCALE;
            entity->osc_amp_base_x_190 = RenderDl_SampleRange(&effect_entry->osc_cfg_2c->pairs[0]);
            entity->osc_phase_y_184 = RenderDl_SampleRange(&effect_entry->osc_cfg_2c->pairs[5]) *
                                      RENDER_DL_PART04_TWO_PI;
            entity->osc_amp_y_18c = RenderDl_SampleRange(&effect_entry->osc_cfg_2c->pairs[4]) *
                                    RENDER_DL_PART04_OSC_AMP_SCALE;
            entity->osc_amp_base_y_194 = RenderDl_SampleRange(&effect_entry->osc_cfg_2c->pairs[3]);

            if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_RAND_FRAME) != 0U) {
                s32 rand_frame = (max_life != 0) ? (Math_Update_0056() % (max_life + 1)) : 0;

                entity->frame_pos_128 = (f32)rand_frame;
            } else {
                entity->frame_pos_128 = 0.0f;
            }

            entity->max_life_130 = (s16)max_life;
            entity->frame_idx_132 = 0;
            entity->cached_frame_133 = -1;
            entity->frame_rate_12c = (f32)sub_cfg->frame_rate_0b;

            speed_dir.x = RenderDl_SampleRange(&effect_entry->dir_cfg_28->x);
            speed_dir.y = RenderDl_SampleRange(&effect_entry->dir_cfg_28->y);
            speed_dir.z = RenderDl_SampleRange(&effect_entry->dir_cfg_28->z);
            Math_Update_0011(&speed_dir);

            if (speed_dir.x == 0.0f && speed_dir.y == 0.0f && speed_dir.z == 0.0f) {
                velocity = speed_dir;
            } else {
                Math_Calc_0022(&basis_mtx, &speed_dir, &velocity);
            }

            if (anim_mode == RENDER_DL_PART04_MODE_NEG8) {
                const void *hit_normal_raw = gRenderState_0096;
                const Vec3f *hit_normal_96 = hit_normal_raw;

                entity->dir_158 = *hit_normal_96;
                Math_Update_0011(&entity->dir_158);
            } else {
                entity->dir_158 = velocity;
            }

            entity->scale_x_134 = RenderDl_SampleRange(&effect_entry->scale_cfg_24->pairs[0]);
            entity->scale_y_138 = RenderDl_SampleRange(&effect_entry->scale_cfg_24->pairs[2]);
            entity->scale_factor_13c = RenderDl_SampleRange(&effect_entry->scale_cfg_24->pairs[4]);
            entity->scale_rate_x_140 = RenderDl_SampleRange(&effect_entry->scale_cfg_24->pairs[1]);
            entity->scale_rate_y_144 = RenderDl_SampleRange(&effect_entry->scale_cfg_24->pairs[3]);
            entity->scale_rate_z_148 = RenderDl_SampleRange(&effect_entry->scale_cfg_24->pairs[5]);

            entity->orient_164.x = RenderDl_SampleRange(&effect_entry->ang_cfg_20->pairs[0]);
            entity->orient_164.y = RenderDl_SampleRange(&effect_entry->ang_cfg_20->pairs[2]);
            entity->orient_164.z = RenderDl_SampleRange(&effect_entry->ang_cfg_20->pairs[4]);
            entity->ang_vel_170.x = RenderDl_SampleRange(&effect_entry->ang_cfg_20->pairs[1]);
            entity->ang_vel_170.y = RenderDl_SampleRange(&effect_entry->ang_cfg_20->pairs[3]);
            entity->ang_vel_170.z = RenderDl_SampleRange(&effect_entry->ang_cfg_20->pairs[5]);

            if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_LOS_ALPHA) != 0U &&
                effect_entry->anim_type_08 == 1) {
                entity->alpha_1bc = 0U;
                entity->alpha_f_17c = 0.0f;
            } else {
                entity->alpha_1bc = 0xFFU;
                entity->alpha_f_17c = RENDER_DL_PART04_ALPHA_MAX;
            }

            entity->header.surface = surface_ptr;
            entity->header.pos = spawn_pos;

            offset_local.x = RenderDl_SampleRange(&effect_entry->offset_cfg_1c->x);
            offset_local.y = RenderDl_SampleRange(&effect_entry->offset_cfg_1c->y);
            offset_local.z = RenderDl_SampleRange(&effect_entry->offset_cfg_1c->z);

            if (offset_local.x != 0.0f || offset_local.y != 0.0f || offset_local.z != 0.0f) {
                Vec3f world_offset;

                Math_Calc_0022(&basis_mtx, &offset_local, &world_offset);
                if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_ATTACH_SRC) == 0U) {
                    Math_Calc_0006(&world_offset, &spawn_pos, &world_offset);
                }

                if (entity->header.surface != NULL) {
                    AnimPose_Update_0171(
                        entity,
                        world_offset.x,
                        world_offset.y,
                        world_offset.z,
                        &entity->header.pos,
                        &entity->header.surface,
                        (s32)effect_entry->hit_flag_c_0b,
                        (s32)effect_entry->hit_flag_a_09
                    );
                } else {
                    entity->header.pos = world_offset;
                }
            }

            entity->prev_pos_14c = entity->header.pos;
            entity->attach_offset_40 = entity->header.pos;

            speed_scale = RenderDl_SampleRange(&effect_entry->vel_cfg_30->speed);
            Math_Calc_0008(&entity->header.rot, &velocity, speed_scale);
            if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_ADD_ROT_VEL) != 0U) {
                Math_Calc_0006(&entity->header.rot, &entity->header.rot, &rot_offset);
            }

            RenderDl_ApplyColorShift(effect_entry->color_cfg_34, entity);

            {
                const void *hit_cfg_raw = &gRenderState_0082;
                const DlParticleTableSpawnHitConfig *hit_cfg_src = hit_cfg_raw;

                entity->hit_cfg_198 = *hit_cfg_src;
            }
            entity->hit_cfg_198.hit_flag_b = effect_entry->hit_flag_b_0a;
            entity->hit_cfg_198.hit_flag_a = (u8)effect_entry->hit_flag_a_09;
            entity->hit_cfg_198.hit_flag_c = (u8)effect_entry->hit_flag_c_0b;
            entity->hit_cfg_198.val_1a0 = RenderDl_SampleRange(&effect_entry->vel_cfg_30->hit_val);
            entity->hit_cfg_198.val_1a4 = ActorFx_Calc_0066((s32)effect_entry->vel_cfg_30->fx_id_08);
            entity->hit_cfg_198.val_1a8 = ActorFx_Calc_0066((s32)effect_entry->vel_cfg_30->fx_id_0a);
            entity->hit_cfg_198.val_1ac = ActorFx_Calc_0066((s32)effect_entry->vel_cfg_30->fx_id_0c);
            entity->hit_cfg_198.val_1b0 = ActorFx_Calc_0066((s32)effect_entry->vel_cfg_30->fx_id_0e);

            if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_HIT_FLAG_A) != 0U) {
                entity->hit_cfg_198.flags |= RENDER_DL_PART04_HIT_FLAG_A;
            }
            if ((effect_entry->flags & RENDER_DL_PART04_ENTRY_FLAG_HIT_FLAG_B) != 0U) {
                entity->hit_cfg_198.flags |= RENDER_DL_PART04_HIT_FLAG_B;
            }

            if (sub_cfg->skip_active_05 != RENDER_DL_PART04_SUB_SKIP_ACTIVE_LIST) {
                RenderDl_InsertActiveList(pool, entity);
            }

            if (entity->header.instance_id == RENDER_DL_PART04_ID_PLAYER_LINK) {
                PlayerMove_Update_0095((s32)(uintptr_t)owner_actor, (s32)(uintptr_t)entity, 1);
            }

            if ((effect_group_id == RENDER_DL_PART04_ID_HIT_ATTACH_A ||
                 effect_group_id == RENDER_DL_PART04_ID_HIT_ATTACH_B ||
                 effect_group_id == RENDER_DL_PART04_ID_HIT_ATTACH_C) &&
                RenderDl_ReadByte(source_raw) == RENDER_DL_PART04_SOURCE_ENTITY) {
                RenderDl_AttachToHitBone(entity);
            }

            entity->fx_scale_1c4 = gRenderFloat_0004;
            RenderDl_Update_0008(entity, NULL, NULL);

            if (effect_entry->fx_id_06 != -1) {
                RenderFx_Update_0004(&gRenderState_0107, entity, (s32)effect_entry->fx_id_06);
            }

            if (effect_entry->light_flag_07 == -1) {
                entity->anim_node_120 = NULL;
            } else {
                entity->anim_node_120 = Anim_Update_0052(&gAnimState_0046);
            }

            if ((entity->flags & RENDER_DL_PART04_ENTITY_FLAG_NO_SOUND) == 0U &&
                effect_entry->sound_id_0c != 0) {
                Hud_Update_0112(
                    effect_entry->sound_id_0c,
                    RenderDl_FloatBits(entity->header.pos.x),
                    RenderDl_FloatBits(entity->header.pos.y),
                    RenderDl_FloatBits(entity->header.pos.z),
                    0,
                    -1
                );
            }
        }
    }

    gAnimState_0031 = (s32)(uintptr_t)gRenderState_0085;
    return spawned_count;
}
