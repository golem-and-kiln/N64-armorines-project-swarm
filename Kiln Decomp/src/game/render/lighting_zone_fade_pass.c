/* Scene lighting zone evaluation, proximity trigger dispatch, screen fade control, and mesh pass setup. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/lighting_zone_fade_pass.h"

#define RENDER_SET_MAX_ZONE_LIGHTS      10
#define RENDER_SET_MAX_LIGHT_INPUTS     128
#define RENDER_SET_ZONE_LIGHT_SECTION   2

#define RENDER_SET_INV_U8               0.003921568859368563f
#define RENDER_SET_HALF_F32             0.5f
#define RENDER_SET_UNIT_F32             1.0f
#define RENDER_SET_LIGHT_MIN            5.0f
#define RENDER_SET_LIGHT_MAX            255.0f
#define RENDER_SET_NORMAL_SCALE         127.0f
#define RENDER_SET_DEFAULT_DIR_X        0x7F

#define RENDER_SET_WORLD_MODE_ACTIVE    1U
#define RENDER_SET_WORLD_SUBMODE_PLAY   2U
#define RENDER_SET_WORLD_SPECIAL_TYPE   0x064FU
#define RENDER_SET_WAIT_CODE_SPECIAL    0x6BAU

#define RENDER_SET_ACTOR_TYPE_PLAYER    1
#define RENDER_SET_ACTOR_TYPE_ALT       11

#define RENDER_SET_ENTRY_TYPE_BAND      6
#define RENDER_SET_ENTRY_TYPE_PROX_A    7
#define RENDER_SET_ENTRY_TYPE_TOUCH     10
#define RENDER_SET_ENTRY_TYPE_PROX_B    13

#define RENDER_SET_MASK_ENTER_ALT       0x04U
#define RENDER_SET_MASK_ENTER_PLAYER    0x08U
#define RENDER_SET_MASK_EXIT_ALT        0x10U
#define RENDER_SET_MASK_EXIT_PLAYER     0x20U

#define RENDER_SET_EVT_EXIT             1
#define RENDER_SET_EVT_ENTER_TOUCH      1
#define RENDER_SET_EVT_ENTER_PROX       0xCA

#define RENDER_SET_FADE_MODE_IN         1
#define RENDER_SET_FADE_MODE_OUT        2
#define RENDER_SET_REQ_CODE_A           0x2AF8
#define RENDER_SET_REQ_CODE_B           0x2B5D

#define RENDER_SET_DL_CLIP_RNX          0xDB040004U
#define RENDER_SET_DL_CLIP_RNY          0xDB04000CU
#define RENDER_SET_DL_CLIP_RPX          0xDB040014U
#define RENDER_SET_DL_CLIP_RPY          0xDB04001CU
#define RENDER_SET_CLIP_POS_RATIO       0x00000005U
#define RENDER_SET_CLIP_NEG_RATIO       0x0000FFFBU

#define RENDER_SET_MESH_FLAG_DEFERRED   0x04U
#define RENDER_SET_DEFERRED_MESH_MAX    0x40

static u8 RenderSet_ClampAndBlendChannel(f32 value, f32 blend_factor) {
    f32 clamped = value;

    if (clamped > RENDER_SET_LIGHT_MAX) {
        clamped = RENDER_SET_LIGHT_MAX;
    }
    if (clamped < RENDER_SET_LIGHT_MIN) {
        clamped = RENDER_SET_LIGHT_MIN;
    }
    clamped = (clamped * (RENDER_SET_UNIT_F32 - blend_factor)) + (blend_factor * RENDER_SET_LIGHT_MAX);
    return (u8)(u32)clamped;
}

void RenderSet_Update_0001(void *registry_raw, void *pos_raw, void *out_entries_raw, void *out_count_raw) {
    RenderSetRegistry *registry = registry_raw;
    const Vec3f *pos = pos_raw;
    RenderSetLightEntry **out_entries = out_entries_raw;
    s32 *out_count = out_count_raw;
    const RenderSetZoneSlot *matched_slot = NULL;
    s32 zone_count = registry->zone_count;
    RenderSetLightSection *section;
    s32 matched_count = 0;
    s32 i;

    for (i = 0; i < zone_count; i++) {
        const RenderSetZoneBounds2D *bounds = registry->zone_slots[i].bounds;

        if ((bounds->max_x < pos->x) || (pos->x < bounds->min_x) ||
            (bounds->max_z < pos->z) || (pos->z < bounds->min_z)) {
            continue;
        }
        matched_slot = &registry->zone_slots[i];
        break;
    }

    if (matched_slot == NULL) {
        *out_count = 0;
        return;
    }

    section = SwarmOffsetTable_GetEntry(matched_slot->table_ref->table, RENDER_SET_ZONE_LIGHT_SECTION);
    for (i = 0; i < section->count; i++) {
        RenderSetLightEntry *entry = &section->entries[i];

        if ((pos->x < entry->bounds.max.x) &&
            (pos->y < entry->bounds.max.y) &&
            (pos->z < entry->bounds.max.z) &&
            (entry->bounds.min.x <= pos->x) &&
            (entry->bounds.min.y <= pos->y) &&
            (entry->bounds.min.z <= pos->z)) {
            out_entries[matched_count] = entry;
            matched_count++;
            if (matched_count == RENDER_SET_MAX_ZONE_LIGHTS) {
                break;
            }
        }
    }

    *out_count = matched_count;
}

void RenderSet_Update_0002(void *entries_raw, s32 entry_count, s32 pos_addr, void *out_light_raw) {
    RenderSetLightEntry *const *entries = entries_raw;
    Vec3f *query_pos = (Vec3f *)(uintptr_t)(u32)pos_addr;
    RenderSetLightOutput *out_light = out_light_raw;
    void *world_raw = gWorldState_0093;
    const RenderSetWorldState *world_state = world_raw;
    f32 blend_factor = (f32)world_state->blend_alpha_0c * RENDER_SET_INV_U8;
    RenderSetLightEntry *extra_entry = NULL;
    f32 weights[RENDER_SET_MAX_LIGHT_INPUTS];
    Vec3f dirs[RENDER_SET_MAX_LIGHT_INPUTS];
    Vec3f accum_dir = { 0.0f, 0.0f, 0.0f };
    Vec3f ambient_color = { 0.0f, 0.0f, 0.0f };
    Vec3f back_color = { 0.0f, 0.0f, 0.0f };
    Vec3f front_color = { 0.0f, 0.0f, 0.0f };
    s32 i;

    if (world_state->override_light_25c != 0) {
        void *fallback_raw = kWorldTable_0025;
        const u8 *fallback_rgb = fallback_raw;

        for (i = 0; i < 3; i++) {
            out_light->ambient_col[i] = fallback_rgb[i];
            out_light->ambient_colc[i] = fallback_rgb[i];
            out_light->dir_col[i] = fallback_rgb[i];
            out_light->dir_colc[i] = fallback_rgb[i];
        }
        out_light->dir_normal[0] = RENDER_SET_DEFAULT_DIR_X;
        out_light->dir_normal[1] = 0;
        out_light->dir_normal[2] = 0;
        return;
    }

    for (i = 0; i < entry_count; i++) {
        RenderSetLightEntry *entry = entries[i];
        Vec3f local_vec;
        Vec3f hit_pos;

        Math_Calc_0022(entry->local_mtx_20, query_pos, &local_vec);
        if (Math_Update_0071(entry, local_vec.x, local_vec.y, local_vec.z, &hit_pos, &weights[i]) != 0) {
            Vec3f delta_pos;
            Vec3f entry_color;
            Vec3f scaled_vec;
            f32 half_intensity;
            f32 rem_weight;
            f32 abs_r;
            f32 color_luma;

            Math_Calc_0006(&delta_pos, &hit_pos, &local_vec);
            Math_Calc_0024(entry->world_mtx_60, &delta_pos, &hit_pos);
            Math_Calc_0007(&dirs[i], query_pos, &hit_pos);
            Math_Update_0011(&dirs[i]);

            entry_color = entry->color;
            if (entry->extra_flag != 0U) {
                f32 extra_val = WorldObj_Get_0004(entry);
                Vec3f extra_color;

                extra_color.x = extra_val;
                extra_color.y = extra_val;
                extra_color.z = extra_val;
                Math_Calc_0008(&scaled_vec, &extra_color, weights[i] * entry->intensity);
                extra_entry = entry;
                if (entry->negate_flag != 0U) {
                    Math_Calc_0008(&scaled_vec, &scaled_vec, -RENDER_SET_UNIT_F32);
                }
                Math_Calc_0006(&ambient_color, &ambient_color, &scaled_vec);
            }

            half_intensity = entry->intensity * RENDER_SET_HALF_F32;
            rem_weight = RENDER_SET_UNIT_F32 - half_intensity;
            Math_Calc_0008(&scaled_vec, &entry_color, weights[i] * half_intensity);
            if (entry->negate_flag != 0U) {
                Math_Calc_0008(&scaled_vec, &scaled_vec, -RENDER_SET_UNIT_F32);
            }
            Math_Calc_0006(&ambient_color, &ambient_color, &scaled_vec);
            weights[i] *= rem_weight;

            abs_r = (entry_color.x < 0.0f) ? -entry_color.x : entry_color.x;
            color_luma = (entry_color.y < 0.0f) ? (abs_r - entry_color.y) : (abs_r + entry_color.y);
            color_luma = (entry_color.z < 0.0f) ? (color_luma - entry_color.z) : (color_luma + entry_color.z);

            Math_Calc_0008(&scaled_vec, &dirs[i], weights[i]);
            Math_Calc_0008(&scaled_vec, &scaled_vec, color_luma);
            Math_Calc_0006(&accum_dir, &accum_dir, &scaled_vec);
            if (entry->negate_flag != 0U) {
                weights[i] = -weights[i];
            }
        } else {
            dirs[i].x = 0.0f;
            dirs[i].y = 0.0f;
            dirs[i].z = 0.0f;
            weights[i] = 0.0f;
        }
    }

    Math_Update_0011(&accum_dir);

    for (i = 0; i < entry_count; i++) {
        RenderSetLightEntry *entry = entries[i];
        f32 dot = (accum_dir.x * dirs[i].x) + (accum_dir.y * dirs[i].y) + (accum_dir.z * dirs[i].z);
        f32 back_factor = (dot < 0.0f) ? RENDER_SET_UNIT_F32 : (RENDER_SET_UNIT_F32 - dot);
        f32 front_factor;
        Vec3f entry_color;
        Vec3f scaled_vec;

        back_factor *= RENDER_SET_HALF_F32;
        front_factor = RENDER_SET_UNIT_F32 - back_factor;
        entry_color = entry->color;

        if (entry == extra_entry) {
            f32 extra_val = WorldObj_Get_0004(entry);
            Vec3f extra_color;
            Vec3f extra_scaled;

            extra_color.x = extra_val;
            extra_color.y = extra_val;
            extra_color.z = extra_val;
            Math_Calc_0008(&extra_scaled, &extra_color, front_factor * weights[i]);
            Math_Calc_0006(&front_color, &front_color, &extra_scaled);
            Math_Calc_0008(&extra_scaled, &extra_color, back_factor * weights[i]);
            Math_Calc_0006(&back_color, &back_color, &extra_scaled);
        }

        Math_Calc_0008(&scaled_vec, &entry_color, front_factor * weights[i]);
        Math_Calc_0006(&front_color, &front_color, &scaled_vec);
        Math_Calc_0008(&scaled_vec, &entry_color, back_factor * weights[i]);
        Math_Calc_0006(&back_color, &back_color, &scaled_vec);
    }

    Math_Calc_0008(&back_color, &back_color, RENDER_SET_HALF_F32);
    Math_Calc_0006(&ambient_color, &ambient_color, &back_color);

    if (ambient_color.x < 0.0f) {
        front_color.x += ambient_color.x;
    }
    if (ambient_color.y < 0.0f) {
        front_color.y += ambient_color.y;
    }
    if (ambient_color.z < 0.0f) {
        front_color.z += ambient_color.z;
    }

    out_light->ambient_col[0] = RenderSet_ClampAndBlendChannel(ambient_color.x, blend_factor);
    out_light->ambient_colc[0] = out_light->ambient_col[0];
    out_light->ambient_col[1] = RenderSet_ClampAndBlendChannel(ambient_color.y, blend_factor);
    out_light->ambient_colc[1] = out_light->ambient_col[1];
    out_light->ambient_col[2] = RenderSet_ClampAndBlendChannel(ambient_color.z, blend_factor);
    out_light->ambient_colc[2] = out_light->ambient_col[2];

    out_light->dir_col[0] = RenderSet_ClampAndBlendChannel(front_color.x, blend_factor);
    out_light->dir_colc[0] = out_light->dir_col[0];
    out_light->dir_col[1] = RenderSet_ClampAndBlendChannel(front_color.y, blend_factor);
    out_light->dir_colc[1] = out_light->dir_col[1];
    out_light->dir_col[2] = RenderSet_ClampAndBlendChannel(front_color.z, blend_factor);
    out_light->dir_colc[2] = out_light->dir_col[2];

    out_light->dir_normal[0] = (s8)(s32)(accum_dir.x * RENDER_SET_NORMAL_SCALE);
    out_light->dir_normal[1] = (s8)(s32)(accum_dir.y * RENDER_SET_NORMAL_SCALE);
    out_light->dir_normal[2] = (s8)(s32)(accum_dir.z * RENDER_SET_NORMAL_SCALE);
}

void RenderSet_Update_0003(void *registry_raw) {
    RenderSetRegistry *registry = registry_raw;
    void *world_raw = gWorldState_0093;
    RenderSetWorldState *world_state = world_raw;
    RenderSetWorldTypeTable *type_table = (RenderSetWorldTypeTable *)(uintptr_t)(u32)gWorldState_0084;
    s32 trigger_a;
    s32 trigger_b;
    s32 half_count;
    s32 target_a;
    s32 target_b;
    s32 i;

    if ((world_state->mode_19 != RENDER_SET_WORLD_MODE_ACTIVE) ||
        (world_state->sub_mode_23 != RENDER_SET_WORLD_SUBMODE_PLAY)) {
        return;
    }

    trigger_a = world_state->trigger_a_224;
    trigger_b = world_state->trigger_b_228;
    target_a = Math_Update_0056() % (registry->count_104c / 2);
    half_count = registry->count_104c / 2;
    target_b = Math_Update_0056() % half_count;

    for (i = 0; i < registry->count_104c; i++) {
        RenderSetWorldEntry *entry = registry->list_100c[i];

        if (type_table->entries[entry->desc->type_id_28] == RENDER_SET_WAIT_CODE_SPECIAL) {
            if (target_a-- == 0 && trigger_a != 0) {
                PlayerWep_Update_0120(entry);
                world_state->trigger_a_224 = 0;
            }
        } else {
            if (target_b-- == 0 && trigger_b != 0) {
                PlayerWep_Update_0120(entry);
                world_state->trigger_b_228 = 0;
            }
        }
    }
}

void RenderSet_Update_0004(void *registry_raw, void *actor_raw, void *prev_pos_raw, void *cur_pos_raw) {
    RenderSetRegistry *registry = registry_raw;
    RenderSetWorldEntry *actor = actor_raw;
    const Vec3f *prev_pos = prev_pos_raw;
    const Vec3f *cur_pos = cur_pos_raw;
    s32 actor_type;
    s32 is_alt_actor;
    s32 is_player_actor;
    f32 actor_min_y;
    f32 actor_max_y;
    s32 i;

    if ((prev_pos->x == cur_pos->x) && (prev_pos->y == cur_pos->y) && (prev_pos->z == cur_pos->z)) {
        return;
    }

    actor_type = actor->desc->entry_type;
    is_alt_actor = (actor_type == RENDER_SET_ACTOR_TYPE_ALT);
    is_player_actor = (actor_type == RENDER_SET_ACTOR_TYPE_PLAYER);
    actor_min_y = actor->pos.y + AnimPose_Calc_0161(actor);
    actor_max_y = actor_min_y + AnimPose_Dispatch_0119(actor);

    for (i = 0; i < registry->count_f84; i++) {
        RenderSetWorldEntry *entry = registry->list_f04[i];
        const RenderSetWorldEntryDesc *desc;
        f32 entry_min_y;
        f32 entry_max_y;
        s32 is_crossing_band = 0;
        s32 check_y_overlap = 0;
        s32 enter_event = 0;
        s32 exit_event = 0;
        f32 enter_radius = 0.0f;
        f32 exit_radius = 0.0f;
        u32 enter_alt_mask = 0U;
        u32 enter_player_mask = 0U;
        u32 exit_alt_mask = 0U;
        u32 exit_player_mask = 0U;
        s32 can_enter = 0;
        s32 can_exit = 0;

        if (entry == actor) {
            continue;
        }

        entry_min_y = entry->pos.y + AnimPose_Calc_0161(entry);
        entry_max_y = entry_min_y + AnimPose_Dispatch_0119(entry);
        desc = entry->desc;

        switch (desc->entry_type) {
            case RENDER_SET_ENTRY_TYPE_BAND:
                is_crossing_band = 1;
                exit_event = RENDER_SET_EVT_EXIT;
                enter_radius = desc->enter_radius_20;
                exit_radius = desc->exit_radius_24;
                enter_alt_mask = desc->trigger_flags_14 & RENDER_SET_MASK_ENTER_ALT;
                enter_player_mask = desc->trigger_flags_14 & RENDER_SET_MASK_ENTER_PLAYER;
                exit_alt_mask = desc->trigger_flags_14 & RENDER_SET_MASK_EXIT_ALT;
                exit_player_mask = desc->trigger_flags_14 & RENDER_SET_MASK_EXIT_PLAYER;
                break;
            case RENDER_SET_ENTRY_TYPE_TOUCH:
                enter_event = RENDER_SET_EVT_ENTER_TOUCH;
                check_y_overlap = 1;
                enter_radius = desc->exit_radius_24;
                enter_alt_mask = desc->trigger_flags_14 & RENDER_SET_MASK_ENTER_ALT;
                enter_player_mask = desc->trigger_flags_14 & RENDER_SET_MASK_ENTER_PLAYER;
                break;
            case RENDER_SET_ENTRY_TYPE_PROX_A:
            case RENDER_SET_ENTRY_TYPE_PROX_B:
                enter_event = RENDER_SET_EVT_ENTER_PROX;
                check_y_overlap = 1;
                enter_radius = desc->alt_radius_50;
                enter_alt_mask = desc->alt_flags_3c & RENDER_SET_MASK_ENTER_PLAYER;
                enter_player_mask = desc->alt_flags_3c & RENDER_SET_MASK_EXIT_ALT;
                break;
            default:
                break;
        }

        if ((check_y_overlap == 0) || ((actor_max_y >= entry_min_y) && (entry_max_y >= actor_min_y))) {
            if (((is_alt_actor != 0) && (enter_alt_mask != 0U)) ||
                ((is_player_actor != 0) && (enter_player_mask != 0U))) {
                can_enter = 1;
            }
            if (((is_alt_actor != 0) && (exit_alt_mask != 0U)) ||
                ((is_player_actor != 0) && (exit_player_mask != 0U))) {
                can_exit = 1;
            }
        }

        if ((can_enter != 0) || (can_exit != 0)) {
            f32 dx_prev = prev_pos->x - entry->pos.x;
            f32 dz_prev = prev_pos->z - entry->pos.z;
            f32 dx_cur = cur_pos->x - entry->pos.x;
            f32 dz_cur = cur_pos->z - entry->pos.z;
            f32 dist_sq_prev = (dx_prev * dx_prev) + (dz_prev * dz_prev);
            f32 dist_sq_cur = (dx_cur * dx_cur) + (dz_cur * dz_cur);

            if (can_enter != 0) {
                f32 enter_r_sq = enter_radius * enter_radius;
                s32 entered = is_crossing_band ?
                    ((enter_r_sq < dist_sq_prev) && (dist_sq_cur <= enter_r_sq)) :
                    (dist_sq_cur <= enter_r_sq);

                if (entered != 0) {
                    if ((desc->entry_type == RENDER_SET_ENTRY_TYPE_TOUCH) && (enter_event == RENDER_SET_EVT_ENTER_TOUCH)) {
                        entered = AnimPose_Stub_0020();
                    }
                    if (entered != 0) {
                        WorldEvt_Update_0016(entry, &entry->pose_150, (u8)enter_event);
                    }
                }
            }

            if (can_exit != 0) {
                f32 exit_r_sq = exit_radius * exit_radius;
                s32 exited = is_crossing_band ?
                    ((dist_sq_prev <= exit_r_sq) && (exit_r_sq < dist_sq_cur)) :
                    (exit_r_sq < dist_sq_cur);

                if (exited != 0) {
                    WorldEvt_Update_0016(entry, &entry->pose_150, (u8)exit_event);
                }
            }
        }
    }
}

void RenderSet_Update_0005(void *registry_raw) {
    RenderSetRegistry *registry = registry_raw;
    void *fade_table_raw = kRenderTable_0003;
    const RenderSetFadeEntry *fade_table = fade_table_raw;
    const RenderSetFadeEntry *fade_entry = &fade_table[registry->fade_index_123e4];
    void *timing_raw = kCameraTable_0008;
    const RenderSetFrameTiming *timing = timing_raw;

    switch (registry->fade_mode_123e8) {
        case RENDER_SET_FADE_MODE_IN:
            if (registry->fade_timer_123ec == fade_entry->duration) {
                s32 req_code;

                CoreCmd_Update_0037();
                if ((registry->request_state_12418 != 0) && (registry->request_code_1240c > 0)) {
                    MissionText_Dispatch_0031(registry->prev_code_12408, &registry->request_code_1240c);
                }

                registry->fade_mode_123e8 = (registry->fade_index_123e4 == 0) ? 0 : RENDER_SET_FADE_MODE_OUT;
                req_code = registry->request_code_1240c;
                if (req_code == RENDER_SET_REQ_CODE_A) {
                    ActorSlot_Update_0039(&gRenderState_0108, registry->request_target_1241c);
                } else if (req_code == RENDER_SET_REQ_CODE_B) {
                    ActorSlot_Update_0040(&gRenderState_0108);
                } else {
                    s32 level_param = 0;

                    if (req_code < 0) {
                        level_param = ~req_code;
                        registry->request_code_1240c = level_param;
                        registry->load_result_123f0 = 0;
                    } else {
                        s32 loaded = LevelLoad_Update_0031(registry, -1, req_code, registry->level_ctx_123f4, 1);

                        registry->load_result_123f0 = loaded;
                        if (loaded != 0) {
                            level_param = (s32)registry->slot_12404;
                        }
                    }

                    registry->prev_code_12408 = registry->request_code_1240c;
                    if (SwarmContext_GetActiveMode() != 0U) {
                        CoreCmd_Update_0015();
                    }
                    LevelLoad_Update_0026(registry, level_param, registry->load_result_123f0);
                }
            } else {
                f32 next_timer = registry->fade_timer_123ec + timing->frame_step;

                registry->fade_timer_123ec = next_timer;
                if (fade_entry->duration < next_timer) {
                    registry->fade_timer_123ec = fade_entry->duration;
                }
            }
            break;
        case RENDER_SET_FADE_MODE_OUT:
            if (registry->fade_timer_123ec == 0.0f) {
                registry->fade_mode_123e8 = 0;
            } else {
                f32 next_timer = registry->fade_timer_123ec - timing->frame_step;

                registry->fade_timer_123ec = next_timer;
                if (next_timer < 0.0f) {
                    registry->fade_timer_123ec = 0.0f;
                }
            }
            break;
        default:
            break;
    }
}

void *RenderSet_Update_0006(void *registry_raw, s32 index) {
    RenderSetRegistry *registry = registry_raw;

    return SwarmOffsetTable_GetEntry(registry->offset_table_5c, index);
}

s32 RenderSet_Get_0007(void *registry_raw, s32 index) {
    RenderSetRegistry *registry = registry_raw;
    RenderSetPackedTable *table = registry->packed_table_80;
    void *entry = &table->data[index * table->stride];

    return (s32)(uintptr_t)entry;
}

void RenderSet_Update_0008(void *registry_raw, s32 camera_addr) {
    RenderSetRegistry *registry = registry_raw;
    RenderSetCameraArg *camera = (RenderSetCameraArg *)(uintptr_t)(u32)camera_addr;
    RenderSetRdpCommand *dl_cursor;
    s32 entry_count;
    s32 i;

    SwarmGlobals_ResetState();
    entry_count = registry->count_df8;

    dl_cursor = (RenderSetRdpCommand *)(uintptr_t)gBootState_0044;
    dl_cursor[0].w0 = RENDER_SET_DL_CLIP_RNX;
    dl_cursor[0].w1 = RENDER_SET_CLIP_POS_RATIO;
    dl_cursor[1].w0 = RENDER_SET_DL_CLIP_RNY;
    dl_cursor[1].w1 = RENDER_SET_CLIP_POS_RATIO;
    dl_cursor[2].w0 = RENDER_SET_DL_CLIP_RPX;
    dl_cursor[2].w1 = RENDER_SET_CLIP_NEG_RATIO;
    dl_cursor[3].w0 = RENDER_SET_DL_CLIP_RPY;
    dl_cursor[3].w1 = RENDER_SET_CLIP_NEG_RATIO;
    gBootState_0044 = (u32)(uintptr_t)(dl_cursor + 4);

    for (i = 0; i < entry_count; i++) {
        RenderSetWorldEntry *entry = registry->list_bf8[i];

        if ((entry->flags_e0 & RENDER_SET_MESH_FLAG_DEFERRED) != 0U) {
            if (registry->count_119c != RENDER_SET_DEFERRED_MESH_MAX) {
                registry->list_11a0[registry->count_119c] = entry;
                registry->count_119c++;
            }
        } else {
            RenderMesh_Update_0034(entry, camera);
        }
    }

    CoreCtx_Update_0014();
}
