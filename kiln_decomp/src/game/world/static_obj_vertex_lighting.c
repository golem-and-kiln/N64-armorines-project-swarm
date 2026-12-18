/* Static world object vertex lighting, spatial light volume queries, and placement initialization. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/static_obj_vertex_lighting.h"

static s32 WorldObj_ReadGlobalWord(const void *global_raw) {
    const WorldObjWordSlot *slot = global_raw;

    return slot->word;
}

static s32 WorldObj_FloatToBits(f32 value) {
    s32 bits = 0;

    memcpy(&bits, &value, sizeof(s32));
    return bits;
}

static u8 WorldObj_ClampByte(s32 value) {
    if (value >= 0x100) {
        return 0xFFU;
    }
    if (value < 0) {
        return 0U;
    }
    return (u8)value;
}

static f32 WorldObj_BlendLightChannel(f32 value, f32 inv_blend, f32 white_term) {
    if (value > WORLD_OBJ_MAX_LIGHT_CHANNEL) {
        value = WORLD_OBJ_MAX_LIGHT_CHANNEL;
    }
    if (value < WORLD_OBJ_MIN_LIGHT_CHANNEL) {
        value = WORLD_OBJ_MIN_LIGHT_CHANNEL;
    }
    return (value * inv_blend) + white_term;
}

static s32 WorldObj_BBoxOverlaps(const BBox3f *query_bounds, const BBox3f *entry_bounds) {
    return (entry_bounds->min.x < query_bounds->max.x) &&
           (query_bounds->min.x < entry_bounds->max.x) &&
           (entry_bounds->min.z < query_bounds->max.z) &&
           (query_bounds->min.z < entry_bounds->max.z) &&
           (entry_bounds->min.y < query_bounds->max.y) &&
           (query_bounds->min.y < entry_bounds->max.y);
}

static u32 WorldObj_AllocLightCacheId(void) {
    void *counter_raw = kWorldTable_0008;
    WorldObjWordSlot *counter = counter_raw;
    s32 next_id = counter->word + 1;

    counter->word = next_id;
    if (next_id == WORLD_OBJ_LIGHT_ID_MAX) {
        counter->word = WORLD_OBJ_LIGHT_ID_BASE;
    }
    return (u32)counter->word << WORLD_OBJ_LIGHT_ID_SHIFT;
}

void WorldObj_Update_0001(void *geom_table_raw, s32 vertex_count, void *out_colors_raw) {
    SwarmOffsetTable *geom_table = geom_table_raw;
    Vec3f *out_colors = out_colors_raw;
    SwarmOffsetTable *delta_table = SwarmOffsetTable_GetEntry(geom_table, 1);

    if (delta_table->count != 0U) {
        const WorldObjBakedDeltaBlock *delta_block = SwarmOffsetTable_GetEntry(delta_table, 0);
        s32 idx;

        for (idx = 0; idx < vertex_count; idx++) {
            u32 packed = delta_block->packed_rgb[idx];
            s32 delta_r = (s32)(s8)((packed >> 16) & 0xFFU) * 2;
            s32 delta_g = (s32)(s8)((packed >> 8) & 0xFFU) * 2;
            s32 delta_b = (s32)(s8)(packed & 0xFFU) * 2;

            out_colors[idx].x += (f32)delta_r;
            out_colors[idx].y += (f32)delta_g;
            out_colors[idx].z += (f32)delta_b;
        }
    }
}

void WorldObj_Update_0002(void *vtx_table_raw, s32 vertex_colors_addr) {
    SwarmOffsetTable *vtx_table = vtx_table_raw;
    const Vec3f *vertex_colors = (const Vec3f *)(uintptr_t)(u32)vertex_colors_addr;
    f32 blend_factor = (f32)(u32)gWorldState_0095 * WORLD_OBJ_INV_255;
    f32 white_term;
    f32 inv_blend;
    s32 chunk_count;
    s32 flat_idx = 0;
    s32 chunk_idx;

    if (blend_factor > 1.0f) {
        blend_factor = 1.0f;
    }

    white_term = blend_factor * WORLD_OBJ_MAX_LIGHT_CHANNEL;
    inv_blend = 1.0f - blend_factor;
    chunk_count = (s32)vtx_table->count;

    for (chunk_idx = 0; chunk_idx < chunk_count; chunk_idx++) {
        WorldObjLitVertexChunk *chunk = SwarmOffsetTable_GetEntry(vtx_table, chunk_idx);
        s32 vtx_idx;

        for (vtx_idx = 0; vtx_idx < chunk->count; vtx_idx++) {
            WorldObjLitVertex *vtx = &chunk->verts[vtx_idx];
            Vec3f color = vertex_colors[flat_idx++];
            f32 lit_r = WorldObj_BlendLightChannel(color.x, inv_blend, white_term);
            f32 lit_g = WorldObj_BlendLightChannel(color.y, inv_blend, white_term);
            f32 lit_b = WorldObj_BlendLightChannel(color.z, inv_blend, white_term);

            if ((vtx->flag & WORLD_OBJ_VTX_FLAG_SKIP_LIT) == 0U) {
                vtx->r = WorldObj_ClampByte((s32)lit_r);
                vtx->g = WorldObj_ClampByte((s32)lit_g);
                vtx->b = WorldObj_ClampByte((s32)lit_b);
            }
        }
    }
}

s32 WorldObj_Update_0003(s32 geom_table_addr, s32 section_table_addr, void *bounds_raw,
                         s32 transform_mtx_addr, s32 use_vertex_mtx) {
    SwarmOffsetTable *geom_table = (SwarmOffsetTable *)(uintptr_t)(u32)geom_table_addr;
    WorldObjLightEntry *matched_lights[WORLD_OBJ_MAX_MATCHED_LIGHTS];
    s32 matched_light_count = 0;
    s32 vtx_data_size = 0;
    void *base_colors_ptr = NULL;
    s32 has_flicker;
    SwarmOffsetTable *src_vtx_table;
    s32 total_verts;
    void *color_accum_raw = gWorldState_0031;
    Vec3f *color_accum = color_accum_raw;
    WorldObjCacheHandle *lit_handle;
    SwarmOffsetTable *dst_vtx_table;
    s32 idx;

    has_flicker = WorldObj_Update_0007(
        bounds_raw,
        section_table_addr,
        matched_lights,
        &matched_light_count
    );

    src_vtx_table = CoreTable_Get_0003(geom_table_addr, 0, &vtx_data_size);
    total_verts = WorldObj_Update_0005(src_vtx_table);

    for (idx = 0; idx < total_verts; idx++) {
        color_accum[idx].x = 0.0f;
        color_accum[idx].y = 0.0f;
        color_accum[idx].z = 0.0f;
    }

    if (has_flicker != 0) {
        s32 anim_vtx_count = WorldObj_Update_0005(src_vtx_table);
        /*
         * NOTE: In MIPS asm, Boot_Update_0012 receives (0, size, 0, "Lit Vertices").
         * game_api.h declares a 3-arg signature omitting the unused first zero argument.
         */
        s32 handle_addr = Boot_Update_0012(
            vtx_data_size + (anim_vtx_count * 4) + (s32)WORLD_OBJ_ANIM_HEADER_BYTES,
            0,
            (s32)(uintptr_t)"Lit Vertices"
        );
        WorldObjLitBuffer *lit_buf;
        void *dst_vtx_raw;

        lit_handle = (WorldObjCacheHandle *)(uintptr_t)(u32)handle_addr;
        if (lit_handle == NULL) {
            return 0;
        }

        lit_buf = lit_handle->data;
        lit_buf->anim.mode = WORLD_OBJ_LIT_MODE_ANIMATED;
        lit_buf->anim.vtx_table_off = WORLD_OBJ_ANIM_HEADER_BYTES;
        lit_buf->anim.sentinel = WORLD_OBJ_ANIM_SENTINEL;
        lit_buf->anim.base_colors_off = (u32)vtx_data_size + WORLD_OBJ_ANIM_HEADER_BYTES;

        dst_vtx_raw = &lit_buf->raw_bytes[lit_buf->anim.vtx_table_off];
        dst_vtx_table = dst_vtx_raw;
        base_colors_ptr = &lit_buf->raw_bytes[lit_buf->anim.base_colors_off];
    } else {
        s32 handle_addr = Boot_Update_0012(
            vtx_data_size + (s32)WORLD_OBJ_STATIC_HEADER_BYTES,
            0,
            (s32)(uintptr_t)"Lit Vertices"
        );
        WorldObjLitBuffer *lit_buf;

        lit_handle = (WorldObjCacheHandle *)(uintptr_t)(u32)handle_addr;
        if (lit_handle == NULL) {
            return 0;
        }

        lit_buf = lit_handle->data;
        lit_buf->static_buf.mode = WORLD_OBJ_LIT_MODE_STATIC;
        dst_vtx_table = &lit_buf->static_buf.inline_table;
    }

    memcpy(dst_vtx_table, src_vtx_table, (size_t)vtx_data_size);
    WorldObj_Update_0001(geom_table, total_verts, color_accum);

    if (gWorldState_0100 != 0) {
        WorldObj_Update_0006(dst_vtx_table, 0, color_accum);
    } else if (WorldObj_ReadGlobalWord(kWorldTable_0007) != 0) {
        if (matched_light_count == 0) {
            if (WorldObj_Update_0008() == 0) {
                Math_Update_0075(
                    dst_vtx_table,
                    transform_mtx_addr,
                    (s32)(uintptr_t)color_accum,
                    use_vertex_mtx
                );
            }
        } else {
            Math_Update_0073(
                matched_lights,
                matched_light_count,
                dst_vtx_table,
                transform_mtx_addr,
                (s32)(uintptr_t)color_accum,
                use_vertex_mtx
            );
        }
    } else {
        Math_Update_0075(
            dst_vtx_table,
            transform_mtx_addr,
            (s32)(uintptr_t)color_accum,
            use_vertex_mtx
        );
    }

    WorldObj_Update_0002(dst_vtx_table, (s32)(uintptr_t)color_accum);

    if (has_flicker != 0) {
        Math_Update_0074(dst_vtx_table, base_colors_ptr);
    }

    return (s32)(uintptr_t)lit_handle;
}

f32 WorldObj_Get_0004(void *light_raw) {
    const WorldObjLightEntry *light = light_raw;
    const void *flicker_lut_raw = kWorldTable_0009;
    const WorldObjFlickerLut *flicker_lut = flicker_lut_raw;
    s32 tick = WorldObj_ReadGlobalWord(kCoreTable_0017);
    s32 phase_offset =
        (((s32)light->color_index % WORLD_OBJ_FLICKER_PHASE_MOD) + 1) * WORLD_OBJ_FLICKER_PHASE_STEP;
    s32 lut_idx = (tick + phase_offset) % WORLD_OBJ_FLICKER_PERIOD;

    return (f32)flicker_lut->entries[lut_idx];
}

s32 WorldObj_Update_0005(void *vtx_table_raw) {
    SwarmOffsetTable *vtx_table = vtx_table_raw;
    s32 chunk_count = (s32)vtx_table->count;
    s32 total_verts = 0;
    s32 chunk_idx;

    for (chunk_idx = 0; chunk_idx < chunk_count; chunk_idx++) {
        const WorldObjLitVertexChunk *chunk = SwarmOffsetTable_GetEntry(vtx_table, chunk_idx);
        total_verts += chunk->count;
    }

    return total_verts;
}

void WorldObj_Update_0006(void *vtx_table_raw, s32 unused_param, void *out_colors_raw) {
    SwarmOffsetTable *vtx_table = vtx_table_raw;
    Vec3f *out_colors = out_colors_raw;
    const void *override_rgb_raw = kWorldTable_0025;
    const WorldObjRgbColor *override_rgb = override_rgb_raw;
    s32 chunk_count = (s32)vtx_table->count;
    s32 flat_idx = 0;
    s32 chunk_idx;

    (void)unused_param;

    for (chunk_idx = 0; chunk_idx < chunk_count; chunk_idx++) {
        const WorldObjLitVertexChunk *chunk = SwarmOffsetTable_GetEntry(vtx_table, chunk_idx);
        s32 vtx_idx;

        for (vtx_idx = 0; vtx_idx < chunk->count; vtx_idx++) {
            out_colors[flat_idx].x = (f32)override_rgb->r;
            out_colors[flat_idx].y = (f32)override_rgb->g;
            out_colors[flat_idx].z = (f32)override_rgb->b;
            flat_idx++;
        }
    }
}

s32 WorldObj_Update_0007(void *query_bounds_raw, s32 section_table_addr, void *out_entries_raw,
                         void *out_count_raw) {
    const BBox3f *query_bounds = query_bounds_raw;
    WorldObjLightEntry **out_entries = out_entries_raw;
    s32 *out_count = out_count_raw;
    SwarmOffsetTable *section_table;
    WorldObjLightTable *light_table;
    s32 match_count = 0;
    s32 has_flicker = 0;
    s32 entry_idx;

    if (section_table_addr == 0) {
        return Math_Update_0076(
            query_bounds_raw,
            (s32)(uintptr_t)out_entries_raw,
            out_count_raw
        );
    }

    section_table = (SwarmOffsetTable *)(uintptr_t)(u32)section_table_addr;
    light_table = SwarmOffsetTable_GetEntry(section_table, WORLD_OBJ_LIGHT_TABLE_INDEX);

    for (entry_idx = 0; entry_idx < light_table->count; entry_idx++) {
        WorldObjLightEntry *entry = &light_table->entries[entry_idx];

        if (WorldObj_BBoxOverlaps(query_bounds, &entry->bounds)) {
            out_entries[match_count] = entry;
            match_count++;
            if (entry->flicker_mode != 0U) {
                has_flicker = 1;
            }
            if (match_count == WORLD_OBJ_MAX_MATCHED_LIGHTS) {
                break;
            }
        }
    }

    *out_count = match_count;
    return has_flicker;
}

s32 WorldObj_Update_0008(void) {
    void *registry_raw = gSceneRegistry;
    const WorldObjSceneRegistry *registry = registry_raw;
    s32 total_lights = 0;
    s32 region_idx;

    for (region_idx = 0; region_idx < registry->region_count; region_idx++) {
        SwarmOffsetTable *region_table = *registry->regions[region_idx].table_handle;
        const WorldObjLightTable *light_table =
            SwarmOffsetTable_GetEntry(region_table, WORLD_OBJ_LIGHT_TABLE_INDEX);

        total_lights += light_table->count;
    }

    return total_lights;
}

void WorldObj_Update_0009(void *obj_raw, void *desc_raw, s32 rom_index_addr,
                          s32 sector_array_addr, f32 grid_cell_scale) {
    WorldObjStatic *obj = obj_raw;
    const WorldObjCompactStaticDesc *desc = desc_raw;
    Matrix4f model_mtx;
    Vec3f pos;
    f32 yaw = 0.0f;

    obj->type_id = 0U;
    obj->rom_index_addr = rom_index_addr;
    obj->geom_rom_addr = 0;
    obj->obj_id = desc->obj_id;
    obj->render_group_addr = RenderSet_Update_0060(gSceneRegistry, desc->group_id);

    pos.x = (f32)desc->pos_x_quantized * grid_cell_scale;
    if ((desc->orient_flags & WORLD_OBJ_ORIENT_NEG_X) != 0U) {
        pos.x = -pos.x;
    }

    pos.z = (f32)desc->pos_z_quantized * grid_cell_scale;
    if ((desc->orient_flags & WORLD_OBJ_ORIENT_NEG_Z) != 0U) {
        pos.z = -pos.z;
    }

    pos.y = (f32)((f64)desc->pos_y_quantized * WORLD_OBJ_COMPACT_Y_SCALE);

    switch (desc->orient_flags & WORLD_OBJ_ORIENT_YAW_MASK) {
    case 1U:
        yaw = WORLD_OBJ_HALF_PI;
        break;
    case 2U:
        yaw = WORLD_OBJ_PI;
        break;
    case 3U:
        yaw = WORLD_OBJ_THREE_HALF_PI;
        break;
    default:
        yaw = 0.0f;
        break;
    }

    obj->flags = desc->flags;
    Math_Update_0040(&model_mtx, WorldObj_FloatToBits(yaw));
    Math_Calc_0037(&model_mtx, desc->scale, desc->scale, desc->scale);
    Math_Calc_0036(&model_mtx, pos.x, pos.y, pos.z);
    Math_Calc_0048(&model_mtx);

    if ((obj->flags & WORLD_OBJ_FLAG_FLOAT_MTX) != 0U) {
        obj->bounds.min.x = pos.x - WORLD_OBJ_DEFAULT_BBOX_EXTENT;
        obj->bounds.min.y = pos.y - WORLD_OBJ_DEFAULT_BBOX_EXTENT;
        obj->bounds.min.z = pos.z - WORLD_OBJ_DEFAULT_BBOX_EXTENT;
        obj->bounds.max.x = pos.x + WORLD_OBJ_DEFAULT_BBOX_EXTENT;
        obj->bounds.max.y = pos.y + WORLD_OBJ_DEFAULT_BBOX_EXTENT;
        obj->bounds.max.z = pos.z + WORLD_OBJ_DEFAULT_BBOX_EXTENT;
        Math_Calc_0031(&obj->transform_mtx, &model_mtx);
        obj->surface_id = WorldObj_ReadGlobalWord(kWorldTable_0028);
    } else {
        obj->bounds.min.x =
            (f32)((f64)(pos.x + ((f32)desc->min_x_delta * WORLD_OBJ_COMPACT_BBOX_SCALE)) -
                  WORLD_OBJ_BBOX_MARGIN);
        obj->bounds.min.y =
            (f32)((f64)(pos.y + ((f32)desc->min_y_delta * WORLD_OBJ_COMPACT_BBOX_SCALE)) -
                  WORLD_OBJ_BBOX_MARGIN);
        obj->bounds.min.z =
            (f32)((f64)(pos.z + ((f32)desc->min_z_delta * WORLD_OBJ_COMPACT_BBOX_SCALE)) -
                  WORLD_OBJ_BBOX_MARGIN);
        obj->bounds.max.x =
            (f32)((f64)(pos.x + ((f32)desc->max_x_delta * WORLD_OBJ_COMPACT_BBOX_SCALE)) +
                  WORLD_OBJ_BBOX_MARGIN);
        obj->bounds.max.y =
            (f32)((f64)(pos.y + ((f32)desc->max_y_delta * WORLD_OBJ_COMPACT_BBOX_SCALE)) +
                  WORLD_OBJ_BBOX_MARGIN);
        obj->bounds.max.z =
            (f32)((f64)(pos.z + ((f32)desc->max_z_delta * WORLD_OBJ_COMPACT_BBOX_SCALE)) +
                  WORLD_OBJ_BBOX_MARGIN);
        CoreCtx_Calc_0026(&model_mtx, &obj->transform_mtx);
        obj->surface_id = desc->surface_id;
    }

    obj->pos = pos;

    if (desc->sector_idx == WORLD_OBJ_INVALID_INDEX) {
        obj->sector = NULL;
    } else {
        WorldObjSector *sectors = (WorldObjSector *)(uintptr_t)(u32)sector_array_addr;
        obj->sector = &sectors[desc->sector_idx];
    }

    obj->light_cache_id = WorldObj_AllocLightCacheId();
    obj->last_frame_tag = (u8)(kWorldTable_0029[0] - 1U);
}

void WorldObj_Update_0010(void *obj_raw, void *desc_raw, s32 rom_index_addr,
                          s32 sector_array_addr) {
    WorldObjStatic *obj = obj_raw;
    const WorldObjFullStaticDesc *desc = desc_raw;
    Quat4f orient_quat;
    Matrix4f model_mtx;

    obj->type_id = 0U;
    obj->rom_index_addr = rom_index_addr;
    obj->geom_rom_addr = 0;
    obj->obj_id = desc->obj_id;
    obj->render_group_addr = RenderSet_Update_0060(gSceneRegistry, desc->group_id);
    obj->flags = (u16)desc->flags;

    orient_quat.x = (f32)((f64)desc->quat_x * WORLD_OBJ_QUAT_INV_127);
    orient_quat.y = (f32)((f64)desc->quat_y * WORLD_OBJ_QUAT_INV_127);
    orient_quat.z = (f32)((f64)desc->quat_z * WORLD_OBJ_QUAT_INV_127);
    orient_quat.w = (f32)((f64)desc->quat_w * WORLD_OBJ_QUAT_INV_127);

    Math_Update_0053(&orient_quat);
    Math_Calc_0054(&orient_quat, &model_mtx);
    Math_Calc_0037(&model_mtx, desc->scale.x, desc->scale.y, desc->scale.z);
    Math_Calc_0036(&model_mtx, desc->pos.x, desc->pos.y, desc->pos.z);
    Math_Calc_0048(&model_mtx);

    if ((obj->flags & WORLD_OBJ_FLAG_FLOAT_MTX) != 0U) {
        obj->bounds.min.x = desc->pos.x - WORLD_OBJ_DEFAULT_BBOX_EXTENT;
        obj->bounds.min.y = desc->pos.y - WORLD_OBJ_DEFAULT_BBOX_EXTENT;
        obj->bounds.min.z = desc->pos.z - WORLD_OBJ_DEFAULT_BBOX_EXTENT;
        obj->bounds.max.x = desc->pos.x + WORLD_OBJ_DEFAULT_BBOX_EXTENT;
        obj->bounds.max.y = desc->pos.y + WORLD_OBJ_DEFAULT_BBOX_EXTENT;
        obj->bounds.max.z = desc->pos.z + WORLD_OBJ_DEFAULT_BBOX_EXTENT;
        Math_Calc_0031(&obj->transform_mtx, &model_mtx);
        obj->surface_id = WorldObj_ReadGlobalWord(kWorldTable_0028);
    } else {
        obj->bounds.min.x =
            (f32)((f64)(ActorFx_Calc_0066((s32)desc->min_x_half) + desc->pos.x) -
                  WORLD_OBJ_BBOX_MARGIN);
        obj->bounds.min.y =
            (f32)((f64)(ActorFx_Calc_0066((s32)desc->min_y_half) + desc->pos.y) -
                  WORLD_OBJ_BBOX_MARGIN);
        obj->bounds.min.z =
            (f32)((f64)(ActorFx_Calc_0066((s32)desc->min_z_half) + desc->pos.z) -
                  WORLD_OBJ_BBOX_MARGIN);
        obj->bounds.max.x =
            (f32)((f64)(ActorFx_Calc_0066((s32)desc->max_x_half) + desc->pos.x) +
                  WORLD_OBJ_BBOX_MARGIN);
        obj->bounds.max.y =
            (f32)((f64)(ActorFx_Calc_0066((s32)desc->max_y_half) + desc->pos.y) +
                  WORLD_OBJ_BBOX_MARGIN);
        obj->bounds.max.z =
            (f32)((f64)(ActorFx_Calc_0066((s32)desc->max_z_half) + desc->pos.z) +
                  WORLD_OBJ_BBOX_MARGIN);
        CoreCtx_Calc_0026(&model_mtx, &obj->transform_mtx);
        obj->surface_id = desc->surface_id;
    }

    obj->pos = desc->pos;

    if (desc->sector_idx == WORLD_OBJ_INVALID_INDEX) {
        obj->sector = NULL;
    } else {
        WorldObjSector *sectors = (WorldObjSector *)(uintptr_t)(u32)sector_array_addr;
        obj->sector = &sectors[desc->sector_idx];
    }

    obj->light_cache_id = WorldObj_AllocLightCacheId();
    obj->last_frame_tag = (u8)(kWorldTable_0029[0] - 1U);
}
