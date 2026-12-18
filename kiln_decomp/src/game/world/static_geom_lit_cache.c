/* Static world geometry rendering, lit-vertex caching, static events, and simple prop updates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/static_geom_lit_cache.h"

#include <string.h>

static const WorldObjLightSlot sDefaultPropLights = {
    { 0x38383800U, 0x38383800U, 0xFFFFFF00U, 0xFFFFFF00U, 0xD61EDC00U, 0x00000000U }
};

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
        value = 0xFF;
    }
    if (value < 0) {
        value = 0;
    }
    return (u8)value;
}

void WorldObj_Update_0011(void *obj_raw) {
    WorldObjStatic *obj = obj_raw;
    WorldObjCacheHandle *geom_handle;
    WorldObjCacheHandle *lit_handle;
    s32 group_index;
    s32 anim_frame;
    u32 light_key_base;
    s32 lit_handle_addr;

    if ((obj->flags & WORLD_OBJ_FLAG_DISABLED) != 0U) {
        return;
    }

    group_index = (s32)obj->render_group->group_index;
    anim_frame = (s32)obj->render_group->anim_frame;
    geom_handle = WorldObj_Update_0015(obj);
    if (geom_handle == NULL) {
        return;
    }

    light_key_base = (u32)WorldObj_ReadGlobalWord(kWorldTable_0005);
    lit_handle_addr = Boot_Update_0004(
        0,
        (s32)(obj->light_cache_id | light_key_base),
        (s32)(uintptr_t)geom_handle,
        (s32)(uintptr_t)obj->section_handle,
        8,
        obj,
        WorldObj_Update_0013,
        "lit vertices",
        0
    );
    lit_handle = (WorldObjCacheHandle *)(uintptr_t)(u32)lit_handle_addr;
    if (lit_handle != NULL) {
        WorldObjLitBuffer *lit_buf;
        void *vtx_override;

        Boot_Update_0020(NULL, lit_handle);
        lit_buf = lit_handle->data;
        if (lit_buf->anim.mode == WORLD_OBJ_LIT_MODE_ANIMATED) {
            void *vtx_table_raw = &lit_buf->raw_bytes[lit_buf->anim.vtx_table_off];
            void *base_colors_raw = &lit_buf->raw_bytes[lit_buf->anim.base_colors_off];

            if (obj->last_frame_tag != kWorldTable_0029[0]) {
                WorldObj_Update_0018(vtx_table_raw, base_colors_raw);
            }
            vtx_override = vtx_table_raw;
        } else {
            vtx_override = &lit_buf->static_buf.inline_table;
        }

        CoreCtx_Update_0015(
            geom_handle,
            (s32)(uintptr_t)&obj->transform_mtx,
            0,
            0,
            (s32)(uintptr_t)vtx_override,
            group_index,
            anim_frame
        );
        Boot_Update_0015(0, lit_handle);
    }

    Boot_Update_0015(0, geom_handle);
    obj->last_frame_tag = kWorldTable_0029[0];
}

void WorldObj_Update_0012(void *obj_raw, s32 trigger_all) {
    WorldObjStatic *obj = obj_raw;
    s32 index_handle_addr;
    WorldObjCacheHandle *index_handle;
    void *events_rom_ptr;
    u32 events_size = 0U;
    s32 events_handle_addr;
    WorldObjCacheHandle *events_handle;

    index_handle_addr = Boot_Update_0003(
        0,
        (s32)(uintptr_t)obj->rom_index_base,
        WORLD_OBJ_INDEX_BLOCK_BYTES,
        4,
        0,
        0,
        "stat object index",
        0
    );
    index_handle = (WorldObjCacheHandle *)(uintptr_t)(u32)index_handle_addr;
    if (index_handle == NULL) {
        return;
    }

    events_rom_ptr = SwarmOffsetTable_GetEntryWithSize(
        index_handle->data,
        obj->rom_index_base,
        3,
        &events_size
    );
    events_handle_addr = Boot_Update_0003(
        0,
        (s32)(uintptr_t)events_rom_ptr,
        (s32)events_size,
        0,
        0,
        0,
        "static events",
        0
    );
    events_handle = (WorldObjCacheHandle *)(uintptr_t)(u32)events_handle_addr;
    if (events_handle != NULL) {
        WorldObjEventTable *event_table = events_handle->data;
        Matrix4f converted_mtx;
        s32 need_mtx_convert = TRUE;
        s32 event_idx;

        for (event_idx = 0; event_idx < event_table->count; event_idx++) {
            WorldObjStaticEvent *event = &event_table->events[event_idx];

            if ((trigger_all != 0) || (event->event_type == WORLD_OBJ_EVENT_ALWAYS_SPAWN)) {
                void *mtx_ptr = &obj->transform_mtx;
                Vec3f world_pos;

                if ((obj->flags & WORLD_OBJ_FLAG_DISABLED) == 0U) {
                    if (need_mtx_convert != FALSE) {
                        need_mtx_convert = FALSE;
                        CoreCtx_Calc_0028(&converted_mtx, &obj->transform_mtx);
                    }
                    mtx_ptr = &converted_mtx;
                }

                Math_Calc_0022(mtx_ptr, &event->local_pos, &world_pos);
                RenderFx_Get_0031(
                    (s32)(uintptr_t)obj,
                    (s32)(uintptr_t)obj,
                    (s32)event->event_type,
                    -1,
                    world_pos.x,
                    world_pos.y,
                    world_pos.z,
                    event->event_arg_a,
                    event->event_arg_b
                );
            }
        }

        Boot_Update_0015(0, events_handle);
    }

    Boot_Update_0015(0, index_handle);
}

void WorldObj_Update_0013(void *obj_raw, void *req_slot_raw) {
    WorldObjStatic *obj = obj_raw;
    WorldObjCacheSlot *req_slot = req_slot_raw;
    SwarmOffsetTable *section_table = *obj->section_handle;
    SwarmOffsetTable *light_list = SwarmOffsetTable_GetEntry(section_table, 3);
    const WorldObjPackedLightBlock *light_block =
        SwarmOffsetTable_GetEntry(light_list, obj->light_entry_index);
    void *geom_table = req_slot->entry->data;
    s32 vtx_data_size = 0;
    void *src_vtx_data = CoreTable_Get_0003((s32)(uintptr_t)geom_table, 0, &vtx_data_size);
    WorldObjCacheHandle *lit_handle = NULL;

    if (light_block->color_count != 0) {
        s32 lit_handle_addr = Boot_Update_0012(
            vtx_data_size + 8,
            0,
            (s32)(uintptr_t)"Lit Vertices"
        );

        lit_handle = (WorldObjCacheHandle *)(uintptr_t)(u32)lit_handle_addr;
        if (lit_handle != NULL) {
            WorldObjLitBuffer *lit_buf = lit_handle->data;
            SwarmOffsetTable *inline_table = &lit_buf->static_buf.inline_table;
            const u16 *packed_ptr = light_block->packed_colors;
            const void *world_flags_raw = gWorldState_0099;
            const WorldObjWorldFlags *world_flags = world_flags_raw;
            const void *override_rgb_raw = kWorldTable_0025;
            const WorldObjRgbColor *override_rgb = override_rgb_raw;
            s32 chunk_idx;

            lit_buf->static_buf.mode = WORLD_OBJ_LIT_MODE_STATIC;
            memcpy(inline_table, src_vtx_data, (size_t)vtx_data_size);

            for (chunk_idx = 0; chunk_idx < (s32)inline_table->count; chunk_idx++) {
                WorldObjLitVertexChunk *chunk =
                    SwarmOffsetTable_GetEntry(inline_table, chunk_idx);
                s32 vtx_idx;

                for (vtx_idx = 0; vtx_idx < chunk->count; vtx_idx++) {
                    u16 packed = *packed_ptr++;
                    u8 r = (u8)((packed & 0x7C00U) >> 7);
                    u8 g = (u8)((packed & 0x03E0U) >> 2);
                    u8 b = (u8)((packed & 0x001FU) << 3);

                    if (world_flags->override_lit_color != 0) {
                        r = override_rgb->r;
                        g = override_rgb->g;
                        b = override_rgb->b;
                    }

                    chunk->verts[vtx_idx].r = r;
                    chunk->verts[vtx_idx].g = g;
                    chunk->verts[vtx_idx].b = b;
                }
            }
        }
    } else {
        s32 lit_handle_addr = WorldObj_Update_0003(
            (s32)(uintptr_t)geom_table,
            (s32)(uintptr_t)(*obj->section_handle),
            &obj->bounds,
            (s32)(uintptr_t)&obj->transform_mtx,
            0
        );

        lit_handle = (WorldObjCacheHandle *)(uintptr_t)(u32)lit_handle_addr;
    }

    Boot_Update_0023(req_slot, lit_handle);
}

void *WorldObj_Update_0014(void *obj_raw) {
    WorldObjStatic *obj = obj_raw;
    WorldObjCacheHandle *geom_handle;

    if ((obj->flags & WORLD_OBJ_FLAG_DISABLED) == 0U) {
        geom_handle = WorldObj_Update_0015(obj);
        if (geom_handle != NULL) {
            u32 light_key_base = (u32)WorldObj_ReadGlobalWord(kWorldTable_0005);
            s32 lit_handle_addr;
            WorldObjCacheHandle *lit_handle;

            CoreCtx_Update_0019(geom_handle);
            lit_handle_addr = Boot_Update_0004(
                0,
                (s32)(obj->light_cache_id | light_key_base),
                (s32)(uintptr_t)geom_handle,
                (s32)(uintptr_t)obj->section_handle,
                8,
                obj,
                WorldObj_Update_0013,
                "lit vertices",
                0
            );
            lit_handle = (WorldObjCacheHandle *)(uintptr_t)(u32)lit_handle_addr;
            if (lit_handle != NULL) {
                Boot_Update_0015(0, lit_handle);
            }
            Boot_Update_0015(0, geom_handle);
        }
    }

    return NULL;
}

void *WorldObj_Update_0015(void *obj_raw) {
    WorldObjStatic *obj = obj_raw;
    s32 geom_handle_addr;

    if (obj->geom_rom_addr == 0) {
        s32 index_handle_addr = Boot_Update_0003(
            0,
            (s32)(uintptr_t)obj->rom_index_base,
            WORLD_OBJ_INDEX_BLOCK_BYTES,
            4,
            0,
            0,
            "stat object index",
            0
        );
        WorldObjCacheHandle *index_handle =
            (WorldObjCacheHandle *)(uintptr_t)(u32)index_handle_addr;

        if (index_handle != NULL) {
            void *geom_rom_ptr = SwarmOffsetTable_GetEntryWithSize(
                index_handle->data,
                obj->rom_index_base,
                1,
                &obj->geom_size
            );

            obj->geom_rom_addr = (s32)(uintptr_t)geom_rom_ptr;
            Boot_Update_0015(0, index_handle);
        }

        if (obj->geom_rom_addr == 0) {
            return NULL;
        }
    }

    geom_handle_addr = Boot_Update_0003(
        0,
        obj->geom_rom_addr,
        (s32)obj->geom_size,
        8,
        0,
        (s32)(uintptr_t)CoreCtx_Update_0009,
        "stat geometry",
        0
    );
    return (WorldObjCacheHandle *)(uintptr_t)(u32)geom_handle_addr;
}

void WorldObj_Update_0016(void *obj_raw) {
    WorldObjStatic *obj = obj_raw;

    if (((obj->flags & WORLD_OBJ_FLAG_DISABLED) == 0U) &&
        (obj->last_frame_tag != kWorldTable_0029[0])) {
        u32 light_key_base = (u32)WorldObj_ReadGlobalWord(kWorldTable_0005);

        Boot_Update_0024(obj->light_cache_id | light_key_base);
    }
}

s32 WorldObj_Get_0017(void) {
    void *counter_raw = kWorldTable_0008;
    WorldObjWordSlot *counter = counter_raw;
    s32 next_id = counter->word + 1;

    counter->word = next_id;
    if (next_id == WORLD_OBJ_LIGHT_ID_MAX) {
        counter->word = WORLD_OBJ_LIGHT_ID_BASE;
    }
    return counter->word;
}

s32 WorldObj_Update_0018(void *vtx_table_raw, void *base_colors_raw) {
    SwarmOffsetTable *vtx_table = vtx_table_raw;
    const WorldObjColor4 *base_colors = base_colors_raw;
    const void *flicker_lut_raw = kWorldTable_0009;
    const WorldObjFlickerLut *flicker_lut = flicker_lut_raw;
    s32 tick = WorldObj_ReadGlobalWord(kCoreTable_0017);
    s32 color_idx = 0;
    s32 chunk_count;
    s32 chunk_idx;

    if ((tick & 1) != 0) {
        return 0;
    }

    chunk_count = (s32)vtx_table->count;
    for (chunk_idx = 0; chunk_idx < chunk_count; chunk_idx++) {
        WorldObjLitVertexChunk *chunk = SwarmOffsetTable_GetEntry(vtx_table, chunk_idx);
        s32 vtx_idx;

        for (vtx_idx = 0; vtx_idx < chunk->count; vtx_idx++) {
            WorldObjLitVertex *vtx = &chunk->verts[vtx_idx];
            u16 flag = vtx->flag;
            u32 phase_bits = (u32)(flag & WORLD_OBJ_VTX_FLICKER_MASK);

            if (phase_bits != 0U) {
                u32 lut_idx = ((u32)tick + (phase_bits >> 2)) & WORLD_OBJ_FLICKER_LUT_MASK;
                u32 shift = (u32)(flag & WORLD_OBJ_VTX_SHIFT_MASK) >> 2;
                s32 delta = (s32)flicker_lut->entries[lut_idx] >> shift;
                const WorldObjColor4 *base_color = &base_colors[color_idx];

                vtx->r = WorldObj_ClampByte(delta + (s32)base_color->r);
                vtx->g = WorldObj_ClampByte(delta + (s32)base_color->g);
                vtx->b = WorldObj_ClampByte(delta + (s32)base_color->b);
            }

            color_idx++;
        }
    }

    return 0;
}

void WorldObj_Update_0019(void *prop_raw, void *desc_raw, s32 rom_index_addr,
                          s32 sector_array_addr) {
    WorldObjSimpleProp *prop = prop_raw;
    const WorldObjSimplePropDesc *desc = desc_raw;
    u8 prev_frame_tag;

    prop->type_id = WORLD_OBJ_SIMPLE_PROP_TYPE;
    prop->prop_id = desc->prop_id;
    prop->surface_id = desc->surface_id;
    prop->pos = desc->pos;
    prop->y_offset = 0.0f;
    prop->scale = WORLD_OBJ_DEFAULT_SCALE;
    prop->yaw = (f32)desc->yaw_byte * WORLD_OBJ_YAW_BYTE_TO_RAD;

    prop->bounds.min.x = desc->pos.x - desc->radius;
    prop->bounds.min.y = desc->pos.y - desc->radius;
    prop->bounds.min.z = desc->pos.z - desc->radius;
    prop->bounds.max.x = desc->pos.x + desc->radius;
    prop->bounds.max.y = desc->pos.y + desc->radius;
    prop->bounds.max.z = desc->pos.z + desc->radius;

    prop->rom_index_base = (WorldObjCacheHandle *)(uintptr_t)(u32)rom_index_addr;

    if (desc->group_id == WORLD_OBJ_INVALID_INDEX) {
        void *default_group_raw = gWorldState_0076;
        prop->render_group = default_group_raw;
    } else {
        s32 group_addr = RenderSet_Update_0060(gSceneRegistry, desc->group_id);
        prop->render_group = (WorldObjRenderGroup *)(uintptr_t)(u32)group_addr;
    }

    if (desc->sector_idx == WORLD_OBJ_INVALID_INDEX) {
        prop->sector = NULL;
    } else {
        WorldObjSector *sectors = (WorldObjSector *)(uintptr_t)(u32)sector_array_addr;
        prop->sector = &sectors[desc->sector_idx];
    }

    prop->grow_timer = 0.0f;
    prop->flags = (u16)(desc->flags | WORLD_OBJ_PROP_FLAG_ACTIVE);
    prop->aux_17e = desc->aux_1a;

    (void)AnimPose_Dispatch_0119(prop);

    prev_frame_tag = (u8)(kWorldTable_0029[0] - 1U);
    prop->lights = sDefaultPropLights;
    prop->update_frame_tag = prev_frame_tag;
    prop->render_frame_tag = prev_frame_tag;
}

void WorldObj_Update_0020(void *prop_raw) {
    WorldObjSimpleProp *prop = prop_raw;
    f32 ground_y = ActorFx_Update_0027(prop->sector, prop->pos.x, prop->pos.z);
    f32 height_above_ground = prop->pos.y - ground_y;
    f64 base_radius = (f64)AnimPose_Calc_0159(prop) * WORLD_OBJ_SHADOW_RADIUS_SCALE;
    f64 shrunk_radius = base_radius - ((f64)height_above_ground * WORLD_OBJ_SHADOW_HEIGHT_FALLOFF);
    f64 shadow_radius = (base_radius < shrunk_radius) ? base_radius : shrunk_radius;
    f32 shadow_scale = (shadow_radius < 0.0) ? 0.0f : (f32)shadow_radius;
    Quat4f orient_quat;
    Vec3f shadow_pos;
    Matrix4f shadow_mtx_f;
    s32 buf_idx;

    AnimPose_Update_0125(&orient_quat, prop);
    shadow_pos.x = prop->pos.x;
    shadow_pos.y = ground_y;
    shadow_pos.z = prop->pos.z;
    Math_Update_0016(&shadow_pos, WORLD_OBJ_POS_WRAP_LIMIT);

    Math_Calc_0054(&orient_quat, &shadow_mtx_f);
    Math_Calc_0037(&shadow_mtx_f, shadow_scale, 1.0f, shadow_scale);
    Math_Calc_0036(&shadow_mtx_f, shadow_pos.x, shadow_pos.y, shadow_pos.z);

    buf_idx = WorldObj_ReadGlobalWord(kBootTable_0027);
    CoreCtx_Calc_0026(&shadow_mtx_f, &prop->shadow_mtx[buf_idx]);
    Boot_Update_0064((s32)(uintptr_t)&prop->shadow_mtx[buf_idx], 1, WORLD_OBJ_SHADOW_ALPHA);
}

void WorldObj_Update_0021(void *prop_raw) {
    WorldObjSimpleProp *prop = prop_raw;
    WorldObjCacheHandle *geom_handle = WorldObj_Update_0025(prop);
    u8 frame_tag;
    s32 buf_idx;

    if (geom_handle == NULL) {
        return;
    }

    frame_tag = kWorldTable_0029[0];
    if (prop->render_frame_tag != frame_tag) {
        WorldObj_Update_0024(prop);
    }

    buf_idx = WorldObj_ReadGlobalWord(kBootTable_0027);
    CoreCtx_Update_0015(
        geom_handle,
        (s32)(uintptr_t)&prop->model_mtx[buf_idx],
        0,
        (s32)(uintptr_t)&prop->lights,
        0,
        (s32)prop->render_group->group_index,
        (s32)prop->render_group->anim_frame
    );
    Boot_Update_0015(0, geom_handle);
    prop->render_frame_tag = frame_tag;
}

void *WorldObj_Update_0022(void *out_quat_raw, void *prop_raw) {
    AnimPose_Update_0125(out_quat_raw, prop_raw);
    return out_quat_raw;
}

void WorldObj_Calc_0023(void *prop_raw) {
    WorldObjSimpleProp *prop = prop_raw;
    u8 frame_tag = kWorldTable_0029[0];

    if ((prop->update_frame_tag != frame_tag) &&
        (WorldObj_ReadGlobalWord(gWorldState_0098) == 0)) {
        if ((prop->flags & WORLD_OBJ_PROP_FLAG_GROWING) != 0U) {
            const void *timing_raw = kCameraTable_0008;
            const WorldObjTimingGlobals *timing = timing_raw;
            f32 next_timer = (f32)((f64)prop->grow_timer +
                                   ((f64)timing->frame_delta * WORLD_OBJ_GROW_TIME_STEP));

            prop->grow_timer = next_timer;
            if ((f64)next_timer < WORLD_OBJ_GROW_DURATION) {
                prop->scale = next_timer * WORLD_OBJ_GROW_SCALE_RATE;
            } else {
                prop->flags &= (u16)~WORLD_OBJ_PROP_FLAG_GROWING;
                prop->scale = WORLD_OBJ_DEFAULT_SCALE;
            }
        }

        if (prop->sector != NULL) {
            prop->surface_id = prop->sector->surface_id;
        } else {
            prop->surface_id = WorldObj_ReadGlobalWord(kWorldTable_0028);
        }

        prop->update_frame_tag = frame_tag;
    }
}

void WorldObj_Update_0024(void *prop_raw) {
    WorldObjSimpleProp *prop = prop_raw;
    Matrix4f model_mtx_f;
    s32 buf_idx;

    Math_Update_0040(&model_mtx_f, WorldObj_FloatToBits(prop->yaw));
    Math_Calc_0037(&model_mtx_f, prop->scale, prop->scale, prop->scale);
    Math_Update_0016(&prop->pos, WORLD_OBJ_POS_WRAP_LIMIT);
    Math_Calc_0036(&model_mtx_f, prop->pos.x, prop->pos.y + prop->y_offset, prop->pos.z);
    Math_Calc_0048(&model_mtx_f);

    buf_idx = WorldObj_ReadGlobalWord(kBootTable_0027);
    CoreCtx_Calc_0026(&model_mtx_f, &prop->model_mtx[buf_idx]);
}

void *WorldObj_Update_0025(void *prop_raw) {
    WorldObjSimpleProp *prop = prop_raw;
    s32 index_handle_addr;
    WorldObjCacheHandle *index_handle;
    void *geom_rom_ptr;
    u32 geom_size = 0U;
    s32 geom_handle_addr;
    WorldObjCacheHandle *geom_handle;

    index_handle_addr = Boot_Update_0003(
        0,
        (s32)(uintptr_t)prop->rom_index_base,
        WORLD_OBJ_INDEX_BLOCK_BYTES,
        4,
        0,
        0,
        "simp object index",
        0
    );
    index_handle = (WorldObjCacheHandle *)(uintptr_t)(u32)index_handle_addr;
    if (index_handle == NULL) {
        return NULL;
    }

    geom_rom_ptr = SwarmOffsetTable_GetEntryWithSize(
        index_handle->data,
        prop->rom_index_base,
        1,
        &geom_size
    );
    Boot_Update_0015(0, index_handle);

    geom_handle_addr = Boot_Update_0003(
        0,
        (s32)(uintptr_t)geom_rom_ptr,
        (s32)geom_size,
        4,
        0,
        (s32)(uintptr_t)CoreCtx_Update_0010,
        "simp geometry",
        0
    );
    geom_handle = (WorldObjCacheHandle *)(uintptr_t)(u32)geom_handle_addr;
    return geom_handle;
}

s32 WorldObj_Update_0026(s32 prop_addr) {
    WorldObjSimpleProp *prop = (WorldObjSimpleProp *)(uintptr_t)(u32)prop_addr;
    WorldObjCacheHandle *geom_handle = WorldObj_Update_0025(prop);

    if (geom_handle != NULL) {
        CoreCtx_Update_0020(geom_handle);
        Boot_Update_0015(0, geom_handle);
    }

    return 0;
}
