/*
 * Boss encounter phase/render callbacks and cutscene/cinema natural cubic
 * spline solver, track builder, asset cooker, and playback initializer.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/cinema_cubic_spline_solver.h"

static SwarmAiBossState *SwarmAi_GetBossState(void) {
    void *raw_state = gAiState_0062;
    return raw_state;
}

static f32 SwarmAi_GetFrameDelta(void) {
    const void *raw_timing = kCameraTable_0008;
    const SwarmAiCameraTiming *timing = raw_timing;
    return timing->frame_delta;
}

static s32 SwarmAi_GetFrameBufIndex(void) {
    const void *raw_index = kBootTable_0027;
    const SwarmAiIntSlot *slot = raw_index;
    return slot->value;
}

static void SwarmAi_ResetFogMode(void) {
    void *raw_fog = kBootTable_0018;
    SwarmAiWordSlot *slot = raw_fog;
    slot->value = 0U;
}

static SwarmCinemaWorkBlock *SwarmCinema_AllocWorkBlock(s32 float_count) {
    s32 byte_size = (float_count * (s32)sizeof(f32)) + SWARM_CINEMA_WORK_HEADER_SIZE;
    s32 handle_addr;
    SwarmCinemaWorkHandle *handle;
    SwarmCinemaWorkBlock *block;

    /*
     * In MIPS asm, Boot_Update_0012 receives (0, byte_size, 0x13, "Cinema temp alloc").
     * game_api.h declares a 3-arg signature omitting the unused leading zero argument.
     */
    handle_addr = Boot_Update_0012(
        byte_size,
        SWARM_CINEMA_ALLOC_FLAGS,
        (s32)(uintptr_t)"Cinema temp alloc"
    );
    handle = (SwarmCinemaWorkHandle *)(uintptr_t)(u32)handle_addr;
    if (handle == NULL) {
        return NULL;
    }

    block = handle->block;
    block->alloc_handle = handle;
    return block;
}

static void SwarmCinema_FreeWorkBlock(SwarmCinemaWorkBlock *block) {
    if (block != NULL) {
        Boot_Update_0016(0, block->alloc_handle);
    }
}

static const SwarmCinemaTrack *SwarmCinema_GetShotEyeTrack(
    const SwarmCinemaConfig *config,
    s32 shot_index
) {
    SwarmOffsetTable *shot_list = SwarmOffsetTable_GetEntry(
        config->track_table,
        SWARM_CINEMA_TABLE_SHOTS
    );
    SwarmOffsetTable *shot_table = SwarmOffsetTable_GetEntry(shot_list, shot_index);

    return SwarmOffsetTable_GetEntry(shot_table, SWARM_CINEMA_CHANNEL_EYE);
}

f32 SwarmAi_Calc_0058(void) {
    SwarmAiBossState *boss_state = SwarmAi_GetBossState();
    f32 next_timer;

    if (boss_state->state_word_9c == 1) {
        next_timer = SWARM_AI_PHASE_TIMER_LONG_F;
    } else {
        next_timer = SWARM_AI_PHASE_TIMER_SHORT_F;
    }
    boss_state->phase_timer_a8 = next_timer;
    boss_state->state_word_9c = 0;
    return next_timer;
}

s32 SwarmAi_Dispatch_0059(s32 actor_addr, s32 ai_state_addr) {
    SwarmAiActor *actor = (SwarmAiActor *)(uintptr_t)(u32)actor_addr;
    SwarmAiState *ai_state = (SwarmAiState *)(uintptr_t)(u32)ai_state_addr;
    SwarmAiBossState *boss_state = SwarmAi_GetBossState();
    f32 frame_delta = SwarmAi_GetFrameDelta();

    boss_state->phase_timer_a8 -= frame_delta;

    switch (boss_state->phase_08) {
    case SWARM_AI_BOSS_PHASE_1:
    case SWARM_AI_BOSS_PHASE_3:
    case SWARM_AI_BOSS_PHASE_5:
        if (boss_state->phase_timer_a8 <= 0.0f) {
            boss_state->active_anchor_idx_f8 = SwarmAi_Update_0038(actor);
            WorldEvt_Update_0016(actor, ai_state, SWARM_AI_EVT_02);
        }
        break;

    case SWARM_AI_BOSS_PHASE_0:
    case SWARM_AI_BOSS_PHASE_2:
    case SWARM_AI_BOSS_PHASE_4:
        if (boss_state->spawn_timer_ec < 0.0f) {
            boss_state->spawn_timer_ec = SWARM_AI_MINION_SPAWN_COOLDOWN_F;
            if ((boss_state->spawned_minion_total_e4 < SWARM_AI_MAX_MINION_SPAWNS) &&
                (boss_state->active_minion_count_e0 < SWARM_AI_MAX_ACTIVE_MINIONS)) {
                /*
                 * In MIPS asm, SwarmAi_Update_0041 receives (actor, 3, 3) and uses
                 * only $a2 (spawn_count); game_api.h declares a 1-arg signature.
                 */
                SwarmAi_Update_0041(SWARM_AI_MINION_WAVE_COUNT);
            }
        } else {
            boss_state->spawn_timer_ec -= frame_delta;
        }
        break;

    default:
        break;
    }

    if (ai_state->phase_ready_cf != 0) {
        return (s32)(uintptr_t)WorldEvt_Update_0016(actor, ai_state, SWARM_AI_EVT_0D);
    }
    return 0;
}

void SwarmAi_Update_0060(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1) and
     * ignores $a0; game_api.h declares a 1-arg signature carrying ai_state.
     */
    SwarmAiState *ai_state = ai_state_raw;

    ai_state->timer_108 = 0;
    ai_state->state_flags_00 |= SWARM_AI_STATE_FLAG_20;
    Ai_Stub_0020(gAiState_0045);
}

void SwarmAi_Update_0061(void *actor_raw, void *ai_state_raw) {
    const SwarmAiActor *actor = actor_raw;
    SwarmAiState *ai_state = ai_state_raw;
    s16 target_anim_slot = RenderMesh_Update_0021(
        actor_raw,
        SWARM_AI_ANIM_ID_5653,
        SWARM_AI_ANIM_EXCLUDE_NONE
    );

    if ((actor->anim_slot_e8 == target_anim_slot) &&
        (SWARM_AI_ANIM_TRIGGER_FRAME_F <= actor->anim_frame_e4)) {
        ai_state->part_mask_0c &= ~SWARM_AI_PART_MASK_BIT_200;
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_0F);
    }
}

s32 SwarmAi_Update_0062(void) {
    gAiState_0067 = SWARM_AI_STATE_0067_VAL_2;
    return (s32)(uintptr_t)SwarmAi_Update_0080(SWARM_AI_CINEMA_ID_9F);
}

void SwarmAi_Update_0063(s32 actor_addr, void *ai_state_raw) {
    SwarmAiActor *actor = (SwarmAiActor *)(uintptr_t)(u32)actor_addr;
    SwarmAiState *ai_state = ai_state_raw;

    if (CoreCmd_Update_0021() != 0) {
        void *slot_raw = gRenderState_0108;
        const SwarmEntitySlot *slot = slot_raw;
        void *target_entity;

        ai_state->slot_100 = 0;
        /* In MIPS asm, PlayerWep_Update_0022 receives (actor, ai_state) and uses only actor. */
        PlayerWep_Update_0022(actor);

        target_entity = SwarmEntitySlot_GetFirstEntity(slot);
        if (target_entity != NULL) {
            ActorState_Update_0010(
                target_entity,
                SWARM_AI_ACTOR_STATE_ID_1004,
                SWARM_AI_ACTOR_STATE_ARG_2,
                0
            );
        }
    }
}

void SwarmAi_Update_0064(void *actor_raw, void *ai_state_raw, void *render_desc_raw) {
    SwarmAiActor *actor = actor_raw;
    const SwarmAiState *ai_state = ai_state_raw;
    SwarmAiRenderDesc *render_desc = render_desc_raw;

    if (ai_state->state_id_34 != SWARM_AI_STATE_ID_0D) {
        SwarmAiBossState *boss_state = SwarmAi_GetBossState();
        u32 part_mask = boss_state->owner_00->ai_state_150.part_mask_0c;
        u32 part_idx;

        for (part_idx = 0U; part_idx < SWARM_AI_BOSS_PART_COUNT; part_idx++) {
            if ((part_mask & (1U << part_idx)) != 0U) {
                s32 frame_idx;

                render_desc->group_idx_18 = (s32)part_idx;
                render_desc->shadow_group_idx_1c = (s32)part_idx;
                RenderFx_Calc_0019(boss_state->parts_170[part_idx].fx_state_04);
                RenderFx_Calc_0007();

                frame_idx = SwarmAi_GetFrameBufIndex();
                CoreCtx_Update_0004(
                    render_desc->model_handle_0c,
                    actor->mtx_addr_a4,
                    1,
                    (s32)(uintptr_t)&actor->frame_lights_120[frame_idx],
                    NULL,
                    (s32)part_idx,
                    (s32)actor->ai_state_150.anim_state_11
                );
                SwarmAi_ResetFogMode();
            }
        }
    }
}

void SwarmAi_Update_0065(s32 point_count, s32 values_addr, void *params_raw, void *out_derivs_raw) {
    const SwarmSplineFloatArray *y_array = (const SwarmSplineFloatArray *)(uintptr_t)(u32)values_addr;
    const f32 *y_vals = y_array->values;
    const f32 *x_params = params_raw;
    f32 *out_derivs = out_derivs_raw;
    SwarmCinemaWorkBlock *diag_block;
    SwarmCinemaWorkBlock *rhs_block;
    SwarmCinemaWorkBlock *step_block;
    f32 *diag;
    f32 *rhs;
    f32 *step;
    s32 singular = 0;
    s32 idx;

    if (point_count == 1) {
        out_derivs[0] = 0.0f;
        return;
    }

    diag_block = SwarmCinema_AllocWorkBlock(point_count);
    rhs_block = SwarmCinema_AllocWorkBlock(point_count);
    step_block = SwarmCinema_AllocWorkBlock(point_count);
    diag = (diag_block != NULL) ? diag_block->values : NULL;
    rhs = (rhs_block != NULL) ? rhs_block->values : NULL;
    step = (step_block != NULL) ? step_block->values : NULL;

    for (idx = 1; idx < (point_count - 1); idx++) {
        f32 diag_val = 2.0f * (x_params[idx + 1] - x_params[idx - 1]);

        diag[idx] = diag_val;
        if (diag_val == 0.0f) {
            diag[idx] = SWARM_CINEMA_SINGULAR_FALLBACK_F;
            singular = 1;
        }
    }

    for (idx = 0; idx < (point_count - 1); idx++) {
        f32 span = x_params[idx + 1] - x_params[idx];

        step[idx] = span;
        if (span == 0.0f) {
            step[idx] = SWARM_CINEMA_SINGULAR_FALLBACK_F;
            singular = 1;
        }
    }

    for (idx = 1; idx < (point_count - 1); idx++) {
        f32 slope_next = (y_vals[idx + 1] - y_vals[idx]) / step[idx];
        f32 slope_prev = (y_vals[idx] - y_vals[idx - 1]) / step[idx - 1];

        rhs[idx] = (slope_next - slope_prev) * SWARM_CINEMA_SPLINE_RHS_SCALE_F;
    }

    for (idx = 1; idx < (point_count - 2); idx++) {
        rhs[idx + 1] -= (rhs[idx] * step[idx]) / diag[idx];
        diag[idx + 1] -= (step[idx] * step[idx]) / diag[idx];
    }

    for (idx = 0; idx < point_count; idx++) {
        out_derivs[idx] = 0.0f;
    }

    if (singular == 0) {
        for (idx = point_count - 2; idx > 0; idx--) {
            out_derivs[idx] = (rhs[idx] - (step[idx] * out_derivs[idx + 1])) / diag[idx];
        }
    }

    SwarmCinema_FreeWorkBlock(diag_block);
    SwarmCinema_FreeWorkBlock(rhs_block);
    SwarmCinema_FreeWorkBlock(step_block);
}

void SwarmAi_Update_0066(s32 keyframe_count, void *positions_raw, void *times_raw, void *out_track_raw) {
    const Vec3f *positions = positions_raw;
    const f32 *times = times_raw;
    SwarmCinemaTrack *out_track = out_track_raw;
    SwarmCinemaKeyframe *keyframes = out_track->keyframes;
    SwarmCinemaWorkBlock *vals_block;
    SwarmCinemaWorkBlock *params_block;
    SwarmCinemaWorkBlock *derivs_block;
    f32 *vals;
    f32 *params;
    f32 *derivs;
    f32 total_arc = 0.0f;
    s32 idx;

    vals_block = SwarmCinema_AllocWorkBlock(keyframe_count);
    params_block = SwarmCinema_AllocWorkBlock(keyframe_count);
    derivs_block = SwarmCinema_AllocWorkBlock(keyframe_count);
    vals = (vals_block != NULL) ? vals_block->values : NULL;
    params = (params_block != NULL) ? params_block->values : NULL;
    derivs = (derivs_block != NULL) ? derivs_block->values : NULL;

    out_track->stride_00 = SWARM_CINEMA_KEYFRAME_STRIDE;
    out_track->keyframe_count = keyframe_count;

    if (keyframe_count == 1) {
        keyframes[0].pos = positions[0];
        keyframes[0].second_deriv.x = 0.0f;
        keyframes[0].second_deriv.y = 0.0f;
        keyframes[0].second_deriv.z = 0.0f;
        keyframes[0].arc_second_deriv = 0.0f;
        keyframes[0].time = 0.0f;
        /* Original binary returns early here without releasing scratch buffers. */
        return;
    }

    for (idx = 0; idx < keyframe_count; idx++) {
        keyframes[idx].pos = positions[idx];
        keyframes[idx].time = times[idx];
    }

    for (idx = 0; idx < keyframe_count; idx++) {
        keyframes[idx].arc_length = total_arc;
        if (idx != (keyframe_count - 1)) {
            Vec3f delta;

            Math_Calc_0007(&delta, &keyframes[idx].pos, &keyframes[idx + 1].pos);
            total_arc += sqrtf(
                (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z)
            );
        }
    }

    for (idx = 0; idx < keyframe_count; idx++) {
        vals[idx] = keyframes[idx].pos.x;
        params[idx] = keyframes[idx].arc_length;
    }
    SwarmAi_Update_0065(keyframe_count, (s32)(uintptr_t)vals, params, derivs);
    for (idx = 0; idx < keyframe_count; idx++) {
        keyframes[idx].second_deriv.x = derivs[idx];
    }

    for (idx = 0; idx < keyframe_count; idx++) {
        vals[idx] = keyframes[idx].pos.y;
        params[idx] = keyframes[idx].arc_length;
    }
    SwarmAi_Update_0065(keyframe_count, (s32)(uintptr_t)vals, params, derivs);
    for (idx = 0; idx < keyframe_count; idx++) {
        keyframes[idx].second_deriv.y = derivs[idx];
    }

    for (idx = 0; idx < keyframe_count; idx++) {
        vals[idx] = keyframes[idx].pos.z;
        params[idx] = keyframes[idx].arc_length;
    }
    SwarmAi_Update_0065(keyframe_count, (s32)(uintptr_t)vals, params, derivs);
    for (idx = 0; idx < keyframe_count; idx++) {
        keyframes[idx].second_deriv.z = derivs[idx];
    }

    for (idx = 0; idx < keyframe_count; idx++) {
        vals[idx] = keyframes[idx].arc_length;
        params[idx] = keyframes[idx].time;
    }
    SwarmAi_Update_0065(keyframe_count, (s32)(uintptr_t)vals, params, derivs);
    for (idx = 0; idx < keyframe_count; idx++) {
        keyframes[idx].arc_second_deriv = derivs[idx];
    }

    SwarmCinema_FreeWorkBlock(vals_block);
    SwarmCinema_FreeWorkBlock(params_block);
    SwarmCinema_FreeWorkBlock(derivs_block);
}

void SwarmAi_Update_0067(void *entry_slot_raw) {
    /*
     * In MIPS asm this post-load callback receives (unused_ctx, entry_slot) in ($a0, $a1)
     * and ignores $a0; game_api.h declares a 1-arg signature carrying entry_slot.
     */
    SwarmCinemaAssetSlot *entry_slot = entry_slot_raw;
    SwarmOffsetTable *root_table;
    SwarmOffsetTable *shot_list;
    void *fade_table;
    void *event_table;
    void *fov_table;
    SwarmCinemaCacheHandle *cooked_handle;
    SwarmOffsetTable *cooked_root;
    s32 cooked_shots_addr;
    SwarmOffsetTable *cooked_shots;
    s32 shot_count;
    s32 shots_table_size;
    s32 fov_size;
    s32 fade_size;
    s32 event_size;
    s32 total_size;
    s32 shot_idx;

    if (CoreList_Update_0015(entry_slot_raw, 1) == 0) {
        return;
    }

    root_table = entry_slot->handle->root_table;
    shot_list = SwarmOffsetTable_GetEntry(root_table, SWARM_CINEMA_TABLE_SHOTS);
    fade_table = SwarmOffsetTable_GetEntry(root_table, SWARM_CINEMA_TABLE_TIMELINE);
    event_table = SwarmOffsetTable_GetEntry(root_table, SWARM_CINEMA_TABLE_EVENTS);
    fov_table = SwarmOffsetTable_GetEntry(root_table, SWARM_CINEMA_TABLE_FOV);

    shot_count = (s32)shot_list->count;
    shots_table_size = ((shot_count * 4) + 0x0F) & ~7;
    for (shot_idx = 0; shot_idx < (s32)shot_list->count; shot_idx++) {
        SwarmOffsetTable *raw_shot = SwarmOffsetTable_GetEntry(shot_list, shot_idx);
        const SwarmCinemaRawVec3Table *eye_positions = SwarmOffsetTable_GetEntry(
            raw_shot,
            SWARM_CINEMA_RAW_EYE_POS
        );
        const SwarmCinemaRawVec3Table *target_positions = SwarmOffsetTable_GetEntry(
            raw_shot,
            SWARM_CINEMA_RAW_TARGET_POS
        );

        shots_table_size +=
            ((target_positions->count + eye_positions->count) * SWARM_CINEMA_KEYFRAME_STRIDE) +
            SWARM_CINEMA_SHOT_OVERHEAD;
    }

    fov_size = (s32)(uintptr_t)CoreTable_Get_0007(fov_table);
    fade_size = (s32)(uintptr_t)CoreTable_Get_0007(fade_table);
    event_size = (s32)(uintptr_t)CoreTable_Get_0007(event_table);
    total_size = shots_table_size + fade_size + event_size + fov_size + SWARM_CINEMA_TABLE_HEADER_TOP;

    cooked_handle = Boot_Update_0027(NULL, entry_slot_raw, total_size);
    if (cooked_handle == NULL) {
        return;
    }

    cooked_root = cooked_handle->root_table;
    RenderMesh_Get_0003(cooked_root, SWARM_CINEMA_TOP_ENTRY_COUNT);
    cooked_shots_addr = RenderMesh_Update_0004((s32)(uintptr_t)cooked_root, NULL, shots_table_size);
    RenderMesh_Update_0004((s32)(uintptr_t)cooked_root, fade_table, fade_size);
    RenderMesh_Update_0004((s32)(uintptr_t)cooked_root, event_table, event_size);
    RenderMesh_Update_0004((s32)(uintptr_t)cooked_root, fov_table, fov_size);

    cooked_shots = (SwarmOffsetTable *)(uintptr_t)(u32)cooked_shots_addr;
    RenderMesh_Get_0003(cooked_shots, shot_count);

    for (shot_idx = 0; shot_idx < shot_count; shot_idx++) {
        SwarmOffsetTable *raw_shot = SwarmOffsetTable_GetEntry(shot_list, shot_idx);
        SwarmCinemaRawVec3Table *eye_positions = SwarmOffsetTable_GetEntry(
            raw_shot,
            SWARM_CINEMA_RAW_EYE_POS
        );
        SwarmCinemaRawFloatTable *eye_times;
        SwarmCinemaRawVec3Table *target_positions = SwarmOffsetTable_GetEntry(
            raw_shot,
            SWARM_CINEMA_RAW_TARGET_POS
        );
        SwarmCinemaRawFloatTable *target_times;
        void *shot_flags;
        s32 shot_bytes =
            ((target_positions->count + eye_positions->count) * SWARM_CINEMA_KEYFRAME_STRIDE) +
            SWARM_CINEMA_SHOT_OVERHEAD;
        s32 cooked_shot_addr = RenderMesh_Update_0004(cooked_shots_addr, NULL, shot_bytes);
        SwarmOffsetTable *cooked_shot = (SwarmOffsetTable *)(uintptr_t)(u32)cooked_shot_addr;
        s32 eye_count;
        s32 target_count;
        s32 eye_track_addr;
        s32 target_track_addr;
        SwarmCinemaTrack *eye_track;
        SwarmCinemaTrack *target_track;

        RenderMesh_Get_0003(cooked_shot, SWARM_CINEMA_SHOT_ENTRY_COUNT);
        eye_positions = SwarmOffsetTable_GetEntry(raw_shot, SWARM_CINEMA_RAW_EYE_POS);
        eye_times = SwarmOffsetTable_GetEntry(raw_shot, SWARM_CINEMA_RAW_EYE_TIME);
        target_positions = SwarmOffsetTable_GetEntry(raw_shot, SWARM_CINEMA_RAW_TARGET_POS);
        target_times = SwarmOffsetTable_GetEntry(raw_shot, SWARM_CINEMA_RAW_TARGET_TIME);
        shot_flags = SwarmOffsetTable_GetEntry(raw_shot, SWARM_CINEMA_RAW_SHOT_FLAGS);

        eye_count = eye_positions->count;
        target_count = target_positions->count;
        eye_track_addr = RenderMesh_Update_0004(
            cooked_shot_addr,
            NULL,
            (eye_count * SWARM_CINEMA_KEYFRAME_STRIDE) + SWARM_CINEMA_TRACK_HEADER_SIZE
        );
        target_track_addr = RenderMesh_Update_0004(
            cooked_shot_addr,
            NULL,
            (target_count * SWARM_CINEMA_KEYFRAME_STRIDE) + SWARM_CINEMA_TRACK_HEADER_SIZE
        );
        RenderMesh_Update_0004(cooked_shot_addr, shot_flags, SWARM_CINEMA_SHOT_FLAGS_SIZE);

        eye_track = (SwarmCinemaTrack *)(uintptr_t)(u32)eye_track_addr;
        target_track = (SwarmCinemaTrack *)(uintptr_t)(u32)target_track_addr;
        SwarmAi_Update_0066(eye_count, eye_positions->values, eye_times->values, eye_track);
        SwarmAi_Update_0066(target_count, target_positions->values, target_times->values, target_track);
    }

    Boot_Update_0022(NULL, entry_slot_raw, cooked_handle);
}

s32 SwarmAi_Update_0068(s32 cinema_index) {
    void *player_slot_raw = gAnimState_0048;
    const SwarmCinemaPlayerSlot *player_slot = player_slot_raw;
    const SwarmCinemaAnchorActor *player_actor = player_slot->head;
    void *config_raw = gEngineConfig;
    SwarmCinemaConfig *config = config_raw;
    void *registry_raw = gSceneRegistry;
    const SwarmCinemaSceneRegistry *registry = registry_raw;
    s32 saved_pending = config->cinema_pending;
    void *rom_entry;
    u32 rom_size = 0U;
    s32 alloc_handle_addr;
    SwarmCinemaCacheHandle *alloc_handle;
    const SwarmCinemaFadeTable *fade_table;
    const SwarmCinemaFadeKey *fade_keys;
    s32 fade_count;
    s32 shot_count;
    s32 shot_idx;
    s32 fade_idx;
    f32 total_duration = 0.0f;
    f32 start_time;
    s32 saved_cinema_id;
    const SwarmOffsetTable *dir_table;
    SwarmCinemaOpaqueHandle *dir_base;
    void *dir_rom_ptr;
    u32 dir_size = 0U;
    SwarmCinemaDirHandle *dir_handle;

    if ((registry->cinema_base_data_24 == NULL) || (registry->cinema_table_60 == NULL)) {
        return 0;
    }

    if (config->active_mode != 0U) {
        CoreCmd_Update_0037();
    }

    rom_entry = SwarmOffsetTable_GetEntryWithSize(
        registry->cinema_table_60,
        registry->cinema_base_data_24,
        cinema_index + 1,
        &rom_size
    );
    alloc_handle_addr = Boot_Update_0003(
        0,
        (s32)(uintptr_t)rom_entry,
        (s32)rom_size,
        SWARM_CINEMA_ALLOC_FLAGS,
        0,
        (s32)(uintptr_t)SwarmAi_Update_0067,
        "Cinema",
        1
    );
    alloc_handle = (SwarmCinemaCacheHandle *)(uintptr_t)(u32)alloc_handle_addr;
    if (alloc_handle == NULL) {
        return 0;
    }

    config->alloc_block = alloc_handle;
    config->track_table = alloc_handle->root_table;

    fade_table = (const SwarmCinemaFadeTable *)(uintptr_t)(u32)SwarmAi_Update_0092();
    fade_keys = fade_table->keys;
    fade_count = fade_table->count;

    shot_count = (s32)(uintptr_t)SwarmAi_Update_0090();
    for (shot_idx = 0; shot_idx < shot_count; shot_idx++) {
        /*
         * In MIPS asm this loop calls SwarmAi_Update_0091(shot_idx) to obtain the shot's
         * eye track pointer; game_api.h declares SwarmAi_Update_0091 returning void, so
         * SwarmCinema_GetShotEyeTrack performs the identical offset-table lookup.
         */
        const SwarmCinemaTrack *eye_track = SwarmCinema_GetShotEyeTrack(config, shot_idx);

        if (eye_track->keyframe_count > 0) {
            total_duration += eye_track->keyframes[eye_track->keyframe_count - 1].time;
        }
    }

    config->range_min = 0.0f;
    config->range_max = total_duration;
    config->timeline_min_28 = 0.0f;
    config->timeline_max_2c = total_duration;

    for (fade_idx = 0; fade_idx < fade_count; fade_idx++) {
        f32 key_time = fade_keys[fade_idx].time;

        if (key_time < config->timeline_min_28) {
            config->timeline_min_28 = key_time;
        }
        if (config->timeline_max_2c < key_time) {
            config->timeline_max_2c = key_time;
        }
    }

    start_time = config->timeline_min_28;
    config->current_time = start_time;
    config->prev_time_20 = start_time;
    config->target_time_24 = start_time;
    saved_cinema_id = config->dir_entry_68.cinema_id;

    dir_table = (const SwarmOffsetTable *)(uintptr_t)(u32)gAiState_0044;
    dir_base = (SwarmCinemaOpaqueHandle *)(uintptr_t)(u32)gAiState_0043;
    dir_rom_ptr = SwarmOffsetTable_GetEntryWithSize(dir_table, dir_base, 0, &dir_size);
    if (dir_rom_ptr == NULL) {
        dir_handle = NULL;
    } else {
        s32 dir_handle_addr = Boot_Update_0003(
            0,
            (s32)(uintptr_t)dir_rom_ptr,
            (s32)dir_size,
            SWARM_CINEMA_ALLOC_FLAGS,
            0,
            0,
            "Cinema",
            1
        );
        dir_handle = (SwarmCinemaDirHandle *)(uintptr_t)(u32)dir_handle_addr;
    }

    config->state_54 = saved_pending;
    config->active_mode = 1U;
    config->dir_entry_68 = dir_handle->directory->entries[cinema_index];

    config->events_enabled = 0;
    config->slot_40 = 0;
    config->slot_44 = 0;
    config->slot_48 = 0;
    config->pending_cinema_id = config->dir_entry_68.cinema_id;

    if ((config->dir_entry_68.flags_0c & SWARM_CINEMA_ANCHOR_ACTOR_FLAG) != 0U) {
        if (config->anchor_actor_18 != NULL) {
            config->anchor_origin_108 = config->anchor_actor_18->pos;
            config->anchor_yaw_114 = (f32)(
                (f64)config->anchor_actor_18->yaw_5c + SWARM_CINEMA_HALF_PI_D
            );
        }
    }

    if ((config->dir_entry_68.flags_0c & SWARM_CINEMA_ANCHOR_PLAYER_FLAG) != 0U) {
        if (player_actor == NULL) {
            config->anchor_origin_108.x = 0.0f;
            config->anchor_origin_108.y = 0.0f;
            config->anchor_origin_108.z = 0.0f;
            config->anchor_yaw_114 = 0.0f;
        } else {
            config->anchor_origin_108 = player_actor->pos;
            config->anchor_yaw_114 = player_actor->yaw_5c;
        }
    }

    Boot_Update_0015(0, dir_handle);

    if (saved_pending != 0) {
        s32 queued_word_a = config->queued_word_fc;
        s32 queued_word_b = config->queued_word_100;

        config->slot_4c = 0;
        config->state_54 = 1;
        config->queued_word_fc = 0;
        config->queued_word_100 = 0;
        config->dir_entry_flag_08_b8 = (s32)(config->dir_entry_68.flags_0c & SWARM_CINEMA_DIR_FLAG_08);
        config->slot_0c = queued_word_a;
        config->slot_10 = queued_word_b;
    } else {
        if (config->dir_entry_68.cinema_id < SWARM_CINEMA_RESTORE_ID_LIMIT) {
            config->pending_cinema_id = saved_cinema_id;
        }
        config->state_54 = 0;
        config->current_time = config->range_min;
    }

    return 1;
}
