/* Demo playback input/timing step helpers, 3-axis camera shake evaluation, screen flash/tint overlays, and sector environment/music blending. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/demo_playback_camera_shake.h"

static DemoPlaybackCameraShakeActorNode *AiPart05_FindCameraOwner(void *camera_raw) {
    void *actor_head_raw = gAnimState_0048;
    DemoPlaybackCameraShakeActorNode *const *actor_head_slot = actor_head_raw;
    DemoPlaybackCameraShakeActorNode *actor = *actor_head_slot;

    while ((actor != NULL) && (actor->camera != camera_raw)) {
        actor = actor->next;
    }
    return actor;
}

static f32 AiPart05_EvalShakeAxis(const DemoPlaybackCameraShakeShakeAxis *axis) {
    if (axis->mode == AI_PART05_SHAKE_MODE_RANDOM) {
        return Math_Update_0064(-axis->current_amp, axis->current_amp);
    }
    if (axis->mode == AI_PART05_SHAKE_MODE_SINE) {
        return sinf(axis->phase_deg * AI_PART05_DEG_TO_RAD) * axis->current_amp;
    }
    return 0.0f;
}

static s32 AiPart05_SelectMusicCue(s32 base_cue, s32 has_alert_enemy, s32 has_active_entities) {
    if (has_alert_enemy != 0) {
        switch (base_cue) {
            case 2:
            case 3:
                return 5;
            case 6:
            case 7:
                return 9;
            case 10:
            case 11:
                return 13;
            case 14:
            case 15:
                return 17;
            case 18:
            case 19:
                return 21;
            default:
                return base_cue;
        }
    }

    if (has_active_entities != 0) {
        switch (base_cue) {
            case 2:
            case 3:
                return 4;
            case 6:
            case 7:
                return 8;
            case 10:
            case 11:
                return 12;
            case 14:
            case 15:
                return 16;
            case 18:
            case 19:
                return 20;
            default:
                return base_cue;
        }
    }

    return base_cue;
}

void Ai_Update_0045(void) {
    if (SwarmSubsystem_GetActiveValue() != 0U) {
        void *slots_raw = gAiState_0037;
        DemoPlaybackCameraShakeInputSlot *slots = slots_raw;
        s32 i;

        CameraScript_Update_0005();
        for (i = 0; i < AI_PART05_MAX_PLAYERS; i++) {
            u32 curr_buttons = slots[i].curr_buttons;

            slots[i].released_buttons = 0U;
            slots[i].double_tap_buttons = 0U;
            slots[i].repeat_buttons = 0U;
            slots[i].pressed_buttons = (slots[i].prev_buttons ^ curr_buttons) & curr_buttons;
        }
    }
}

u32 SwarmSubsystem_GetActiveValue(void) {
    if (gSubsystemStatus.primary_active != 0U || gSubsystemStatus.secondary_active != 0U) {
        return gSubsystemStatus.active_value;
    }
    return 0U;
}

void Ai_Update_0046(void) {
    if (SwarmSubsystem_GetActiveValue() != 0U) {
        void *status_raw = &gSubsystemStatus;
        DemoPlaybackCameraShakePlaybackState *status = status_raw;
        DemoPlaybackCameraShakeBitStream *timing_stream = &status->timing_stream;

        Boot_Step_0029(AI_PART05_BOOT_STEP_PLAYBACK);
        if (status->first_frame_flag != 0) {
            timing_stream->on_step(timing_stream);
        } else {
            timing_stream->timer -= 1;
            if (timing_stream->timer <= 0) {
                timing_stream->on_step(timing_stream);
            }
        }
        gAiState_0054 = timing_stream->value;
    }
}

void Ai_Update_0047(void *playback_raw) {
    DemoPlaybackCameraShakePlaybackState *playback = playback_raw;

    playback->finished_flag = 1;
    CameraScript_Update_0032(gWorldState_0081);
    if (gAiState_0036 != 0) {
        Menu_Get_0005(gWorldState_0081, AI_PART05_MENU_EXIT_CODE);
    }
}

s32 Ai_Get_0048(void) {
    return (s32)(uintptr_t)&gSubsystemStatus;
}

void Ai_Get_0049(void *config_raw) {
    DemoPlaybackCameraShakeInitConfig *config = config_raw;

    config->flags_04 = 1;
    config->mode_00 = 0;
    config->init_state_0c = 0;
    config->active_0e = 0U;
    config->variant_12 = -1;
}

s32 Ai_Update_0050(void *axis_raw) {
    DemoPlaybackCameraShakeShakeAxis *axis = axis_raw;
    void *timing_raw = kCameraTable_0008;
    const DemoPlaybackCameraShakeTimingTable *timing = timing_raw;
    f32 doubled_peak;
    f32 decay_step;

    if (axis->peak_amp < axis->target_amp) {
        axis->peak_amp = axis->target_amp;
    }
    if (axis->current_amp == 0.0f) {
        axis->phase_deg = AI_PART05_SHAKE_INIT_PHASE_DEG;
    }

    doubled_peak = 2.0f * axis->peak_amp;
    if (axis->current_amp < doubled_peak) {
        axis->current_amp = doubled_peak;
    }

    decay_step = timing->frame_dt * AI_PART05_SHAKE_RATE_SCALE;
    axis->target_amp = Math_Calc_0061(axis->target_amp, decay_step);
    axis->peak_amp = Math_Calc_0061(axis->peak_amp, timing->frame_dt * AI_PART05_SHAKE_RATE_SCALE);

    switch (axis->mode) {
        case AI_PART05_SHAKE_MODE_SINE:
            if (axis->current_amp > 0.0f) {
                f32 phase_step = timing->frame_dt * AI_PART05_SHAKE_RATE_SCALE;

                axis->phase_deg += (2.0f * axis->current_amp) * phase_step;
                axis->current_amp = Math_Calc_0061(axis->current_amp, AI_PART05_SHAKE_AMP_DECAY);
            }
            break;
        case AI_PART05_SHAKE_MODE_RANDOM:
            if (axis->current_amp > 0.0f) {
                axis->current_amp = Math_Calc_0061(axis->current_amp, AI_PART05_SHAKE_AMP_DECAY);
            }
            break;
        default:
            break;
    }

    return (axis->current_amp == 0.0f) ? 1 : 0;
}

void Ai_Update_0051(void *source_raw, f32 pos_x, f32 pos_y, f32 pos_z, void *out_offset_raw) {
    DemoPlaybackCameraShakeShakeSource *source = source_raw;
    Vec3f *out_offset = out_offset_raw;
    Vec3f delta;
    f32 dist;

    delta.x = pos_x;
    delta.y = pos_y;
    delta.z = pos_z;
    Math_Calc_0007(&delta, &delta, &source->origin);

    dist = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
    if (dist < source->radius) {
        f32 falloff = AnimPose_Update_0100((f32)(1.0 - (f64)(dist / source->radius)));

        out_offset->x += AiPart05_EvalShakeAxis(&source->axes[0]) * falloff;
        out_offset->y += AiPart05_EvalShakeAxis(&source->axes[1]) * falloff;
        out_offset->z += AiPart05_EvalShakeAxis(&source->axes[2]) * falloff;
    }
}

void Ai_Update_0052(void *camera_raw) {
    DemoPlaybackCameraShakeCameraState *camera = camera_raw;
    void *timing_raw = kCameraTable_0008;
    const DemoPlaybackCameraShakeTimingTable *timing = timing_raw;

    if (camera->flash_decay_rate >= camera->flash_alpha) {
        camera->flash_alpha = 0U;
    } else {
        u32 decay_amount = (u32)((f32)camera->flash_decay_rate * timing->frame_dt);

        camera->flash_alpha = (u8)((u32)camera->flash_alpha - decay_amount);
    }

    if (camera->flash_alpha != 0U) {
        u8 flash_rgba[4];

        flash_rgba[0] = (u8)((Math_Update_0056() % AI_PART05_FLASH_RG_RANGE) + AI_PART05_FLASH_BASE_RGB);
        flash_rgba[1] = (u8)((Math_Update_0056() % AI_PART05_FLASH_RG_RANGE) + AI_PART05_FLASH_BASE_RGB);
        flash_rgba[2] = (u8)((Math_Update_0056() % AI_PART05_FLASH_B_RANGE) + AI_PART05_FLASH_BASE_RGB);
        flash_rgba[3] = camera->flash_alpha;

        CoreCmd_Update_0109(gWorldState_0081,
                            flash_rgba,
                            (s32)camera->viewport_x,
                            (s32)camera->viewport_y,
                            (s32)(camera->viewport_x + camera->viewport_w),
                            (s32)(camera->viewport_y + camera->viewport_h));
    }
}

void Ai_Calc_0053(void *camera_raw) {
    DemoPlaybackCameraShakeCameraState *camera = camera_raw;
    void *timing_raw = kCameraTable_0008;
    const DemoPlaybackCameraShakeTimingTable *timing = timing_raw;

    if (camera->tint_phase == AI_PART05_TINT_PHASE_FADE_IN) {
        if (camera->tint_timer < (f32)camera->tint_fade_in_dur) {
            f32 progress = camera->tint_timer / (f32)((s32)camera->tint_fade_in_dur + 1);
            f32 alpha = progress * (f32)camera->tint_target_alpha;

            camera->tint_rgba[3] = (u8)(u32)alpha;
            camera->tint_timer += timing->frame_dt;
            return;
        }
        camera->tint_phase = AI_PART05_TINT_PHASE_HOLD;
        camera->tint_timer = 0.0f;
    }

    if (camera->tint_phase == AI_PART05_TINT_PHASE_HOLD) {
        if (camera->tint_timer < (f32)camera->tint_hold_dur) {
            camera->tint_rgba[3] = camera->tint_target_alpha;
            camera->tint_timer += timing->frame_dt;
            return;
        }
        camera->tint_phase = AI_PART05_TINT_PHASE_FADE_OUT;
        camera->tint_timer = 0.0f;
    }

    if (camera->tint_phase == AI_PART05_TINT_PHASE_FADE_OUT) {
        if (camera->tint_timer < (f32)camera->tint_fade_out_dur) {
            f32 target = (f32)camera->tint_target_alpha;
            f32 progress = camera->tint_timer / (f32)((s32)camera->tint_fade_out_dur + 1);
            f32 alpha = target - (progress * target);

            camera->tint_rgba[3] = (u8)(u32)alpha;
        } else {
            camera->tint_phase = AI_PART05_TINT_PHASE_IDLE;
            camera->tint_timer = 0.0f;
        }
    }

    camera->tint_timer += timing->frame_dt;
}

void Ai_Update_0054(void *camera_raw) {
    DemoPlaybackCameraShakeCameraState *camera = camera_raw;
    DemoPlaybackCameraShakeActorNode *owner_actor = AiPart05_FindCameraOwner(camera_raw);
    void *hist_0_raw = kAiTable_0016;
    SwarmU32Slot *hist_0 = hist_0_raw;
    void *hist_1_raw = kAiTable_0017;
    SwarmU32Slot *hist_1 = hist_1_raw;
    void *hist_2_raw = kAiTable_0018;
    SwarmU32Slot *hist_2 = hist_2_raw;
    void *override_flag_raw = kActorTable_0040;
    const SwarmS32Slot *override_flag = override_flag_raw;
    void *sim_enabled_raw = gAiState_0053;
    const SwarmS32Slot *sim_enabled = sim_enabled_raw;
    void *world_mode_raw = gWorldState_0097;
    const SwarmS32Slot *world_mode = world_mode_raw;
    u32 actor_flags;
    u32 prev_hist_0;

    if (owner_actor == NULL) {
        return;
    }

    actor_flags = owner_actor->flags_150;
    prev_hist_0 = hist_0->value;
    hist_0->value = actor_flags;
    hist_2->value = hist_1->value;
    hist_1->value = prev_hist_0;

    if (((actor_flags & AI_PART05_ACTOR_FLAG_OVERLAY_ANY) != 0U) || (override_flag->value != 0)) {
        u8 overlay_rgba[4];
        s32 i;

        overlay_rgba[0] = (u8)(camera->fog_rgba[0] & AI_PART05_OVERLAY_CHANNEL_MASK);
        overlay_rgba[1] = (u8)(camera->fog_rgba[1] & AI_PART05_OVERLAY_CHANNEL_MASK);
        overlay_rgba[2] = (u8)(camera->fog_rgba[2] & AI_PART05_OVERLAY_CHANNEL_MASK);
        overlay_rgba[3] = (u8)(camera->fog_rgba[3] & AI_PART05_OVERLAY_CHANNEL_MASK);

        if (override_flag->value != 0) {
            for (i = 0; i < 4; i++) {
                overlay_rgba[i] = gActorState_0060[i];
            }
        }

        CoreCmd_Update_0109(gWorldState_0081,
                            overlay_rgba,
                            (s32)camera->viewport_x,
                            (s32)camera->viewport_y,
                            (s32)(camera->viewport_x + camera->viewport_w),
                            (s32)(camera->viewport_y + camera->viewport_h));
    }

    Ai_Calc_0053(camera);
    if (camera->tint_phase != AI_PART05_TINT_PHASE_IDLE) {
        CoreCmd_Update_0109(gWorldState_0081,
                            camera->tint_rgba,
                            (s32)camera->viewport_x,
                            (s32)camera->viewport_y,
                            (s32)(camera->viewport_x + camera->viewport_w),
                            (s32)(camera->viewport_y + camera->viewport_h));
    }

    Ai_Update_0052(camera);

    if ((CoreCmd_Calc_0019() == 0) &&
        (sim_enabled->value != 0) &&
        (world_mode->value == AI_PART05_WORLD_MODE_ACTIVE)) {
        ActorSlot_Update_0027(gRenderState_0108, (s32)(uintptr_t)camera);
    }

    CoreCmd_Update_0024(camera);
}

s32 Ai_Dispatch_0055(void *camera_raw) {
    DemoPlaybackCameraShakeCameraState *camera = camera_raw;
    DemoPlaybackCameraShakeSectorRef *sector = camera->sector;
    void *registry_raw = gSceneRegistry;
    DemoPlaybackCameraShakeSceneRegistry *registry = registry_raw;
    void *world_gate_raw = gWorldState_0098;
    const SwarmS32Slot *world_gate = world_gate_raw;
    void *world_mode_raw = gWorldState_0097;
    const SwarmS32Slot *world_mode = world_mode_raw;
    void *fog_enabled_raw = gAiState_0053;
    const SwarmS32Slot *fog_enabled = fog_enabled_raw;
    void *blend_enabled_raw = kBootTable_0028;
    const SwarmS32Slot *blend_enabled = blend_enabled_raw;
    void *timing_raw = kCameraTable_0008;
    const DemoPlaybackCameraShakeTimingTable *timing = timing_raw;
    DemoPlaybackCameraShakeSectorEnv *env;
    DemoPlaybackCameraShakeActorNode *owner_actor;
    u32 alt_env_flag = 0U;
    u32 raw_alt_flag = 0U;
    u8 target_rgba[4];
    u32 target_fog_near;
    f32 target_far_clip;
    f32 target_base_fov;
    f64 blend_t;
    f32 blend_weight;
    f32 prev_near;
    f32 blended_near;
    s32 i;

    if (sector == NULL) {
        return 0;
    }

    env = RenderSet_Update_0012(gSceneRegistry, sector);
    if (env == NULL) {
        return 0;
    }

    if ((world_gate->value == 0) &&
        ((uintptr_t)camera == (uintptr_t)gAiState_0050) &&
        (world_mode->value == AI_PART05_WORLD_MODE_ACTIVE) &&
        (gAiState_0052 == (u32)world_mode->value)) {
        if (CoreCmd_Get_0031() == NULL) {
            Hud_Update_0124((s32)env->track_id);
        }
        if (CoreCmd_Get_0030() == NULL) {
            s32 entity_count = registry->active_entity_count;
            s32 has_alert_enemy = 0;
            s32 music_cue;

            for (i = 0; i < entity_count; i++) {
                DemoPlaybackCameraShakeSceneEntity *entity = registry->active_entities[i];
                s32 category = entity->descriptor->category;

                if (((category == AI_PART05_ENTITY_CAT_PRIMARY) ||
                     (category == AI_PART05_ENTITY_CAT_SECONDARY)) &&
                    (entity->alert_state_187 == AI_PART05_ENTITY_ALERT_ACTIVE)) {
                    has_alert_enemy = 1;
                }
            }

            music_cue = AiPart05_SelectMusicCue((s32)env->music_cue,
                                                has_alert_enemy,
                                                (entity_count > 0) ? 1 : 0);
            Hud_Update_0127(music_cue);
        }
    }

    owner_actor = AiPart05_FindCameraOwner(camera_raw);
    if (owner_actor != NULL) {
        alt_env_flag = (owner_actor->flags_624 & AI_PART05_ACTOR_FLAG_WOBBLE) |
                       (owner_actor->flags_150 & AI_PART05_ACTOR_FLAG_SUBMERGED);
        raw_alt_flag = owner_actor->flags_150 & AI_PART05_ACTOR_FLAG_ALT_OVERLAY;
    }

    if (((s32)sector->env_id != camera->prev_env_id) ||
        (alt_env_flag != 0U) ||
        (raw_alt_flag != 0U)) {
        if ((camera->prev_env_id == -1) || (alt_env_flag != 0U) || (raw_alt_flag != 0U)) {
            camera->env_blend_t = 1.0f;
        } else {
            camera->env_blend_t = 0.0f;
        }

        camera->prev_env_id = (s32)sector->env_id;
        for (i = 0; i < 4; i++) {
            camera->prev_fog_rgba[i] = camera->fog_rgba[i];
        }
        camera->prev_far_clip = camera->far_clip;
        camera->prev_fog_near = camera->fog_near;
        camera->prev_base_fov = camera->base_fov;
    }

    if ((alt_env_flag != 0U) || (raw_alt_flag != 0U)) {
        if (raw_alt_flag != 0U) {
            for (i = 0; i < 3; i++) {
                target_rgba[i] = env->alt_fog_rgb[i];
            }
            target_rgba[3] = 0U;
        } else {
            f32 depth = (owner_actor != NULL) ? AnimPose_Update_0173(owner_actor) : env->default_depth;
            s32 depth_atten = (s32)depth / AI_PART05_DEPTH_ATTEN_DIVISOR;
            s32 alpha;

            for (i = 0; i < 3; i++) {
                s32 channel = (s32)env->alt_fog_rgb[i] - depth_atten;

                if (channel < 0) {
                    channel = 0;
                }
                target_rgba[i] = (u8)channel;
            }

            alpha = (s32)env->alt_fog_alpha + depth_atten;
            if (alpha > AI_PART05_ALT_ALPHA_MAX) {
                alpha = AI_PART05_ALT_ALPHA_MAX;
            }
            target_rgba[3] = (u8)alpha;
        }

        target_fog_near = env->alt_fog_near;
        target_far_clip = env->alt_far_clip;
        target_base_fov = env->alt_base_fov;
    } else {
        for (i = 0; i < 3; i++) {
            target_rgba[i] = env->dry_fog_rgb[i];
        }
        target_rgba[3] = 0U;
        target_fog_near = env->dry_fog_near;
        target_far_clip = env->dry_far_clip;
        target_base_fov = env->dry_base_fov;
    }

    if (fog_enabled->value == 0) {
        for (i = 0; i < 4; i++) {
            target_rgba[i] = kAiTable_0014[i];
        }
    }

    if ((blend_enabled->value == 0) || (env->blend_duration == 0.0f)) {
        camera->env_blend_t = 1.0f;
    } else {
        f32 next_t = camera->env_blend_t +
                     (timing->frame_dt / (env->blend_duration * AI_PART05_ENV_BLEND_TICK_RATE));

        if (next_t > 1.0f) {
            next_t = 1.0f;
        }
        camera->env_blend_t = next_t;
    }

    blend_t = (f64)camera->env_blend_t;
    blend_weight = (f32)((((-2.0 * blend_t) * blend_t) * blend_t) + ((3.0 * blend_t) * blend_t));

    for (i = 0; i < 4; i++) {
        f32 prev_channel = (f32)camera->prev_fog_rgba[i];
        f32 blended_channel = prev_channel + (blend_weight * ((f32)target_rgba[i] - prev_channel));

        if (blended_channel > AI_PART05_ENV_COLOR_MAX) {
            camera->fog_rgba[i] = 255U;
        } else if (blended_channel < 0.0f) {
            camera->fog_rgba[i] = 0U;
        } else {
            camera->fog_rgba[i] = (u8)(u32)blended_channel;
        }
    }

    prev_near = (f32)camera->prev_fog_near;
    blended_near = prev_near + (blend_weight * ((f32)target_fog_near - prev_near));
    if (blended_near < 0.0f) {
        camera->fog_near = 0U;
    } else if (blended_near > AI_PART05_FOG_NEAR_MAX_F) {
        camera->fog_near = AI_PART05_FOG_NEAR_MAX_U;
    } else {
        camera->fog_near = (u32)blended_near;
    }

    if (camera->zoom_blend > 0.0f) {
        target_far_clip += camera->zoom_blend * AI_PART05_ZOOM_FAR_CLIP_SCALE;
    }

    camera->far_clip = camera->prev_far_clip + (blend_weight * (target_far_clip - camera->prev_far_clip));
    camera->base_fov = camera->prev_base_fov + (blend_weight * (target_base_fov - camera->prev_base_fov));

    if (gWorldState_0100 != 0) {
        camera->fog_rgba[0] = kWorldTable_0025[0];
        camera->fog_rgba[1] = kWorldTable_0025[1];
        camera->fog_rgba[2] = kWorldTable_0025[2];
    }

    return 0;
}
