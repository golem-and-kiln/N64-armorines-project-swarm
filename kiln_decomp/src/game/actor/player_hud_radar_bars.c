/* Player HUD rendering (radar, weapon banner, ammo/health bars), camera sync, and zone weapon switching. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/player_hud_radar_bars.h"

static s32 ActorState_FloatBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void ActorState_EmitEnvColor(u32 rgb_mask, u8 alpha) {
    ActorStateRdpCommand *dl_cmd = (ActorStateRdpCommand *)(uintptr_t)gBootState_0044;

    gBootState_0044 += (u32)sizeof(ActorStateRdpCommand);
    dl_cmd->w0 = ACTOR_STATE_RDP_SET_ENV_COLOR;
    dl_cmd->w1 = rgb_mask | (u32)alpha;
}

static s32 ActorState_IsWeaponAllowedInZone(s32 zone, s16 weapon_id) {
    void *table_raw = kRenderTable_0017;
    const ActorStateItemDesc *const *item_table = table_raw;

    switch (zone) {
        case ACTOR_STATE_ZONE_LAND:
            return ((item_table[weapon_id]->zone_flags_14 & ACTOR_STATE_ZONE_FLAG_LAND) != 0U) ? 1 : 0;
        case ACTOR_STATE_ZONE_WATER:
            return ((item_table[weapon_id]->zone_flags_14 & ACTOR_STATE_ZONE_FLAG_WATER) != 0U) ? 1 : 0;
        case ACTOR_STATE_ZONE_MOUNT:
            return ((u32)((u16)weapon_id - (u16)ACTOR_STATE_WEAPON_MOUNT_A) < ACTOR_STATE_WEAPON_MOUNT_SPAN)
                       ? 1
                       : 0;
        default:
            return 0;
    }
}

void ActorState_Update_0027(void *actor_raw, void *viewport_raw, f32 scale_x, f32 scale_y) {
    ActorStateEntity *actor = actor_raw;
    const ActorStateViewport *viewport = viewport_raw;
    void *registry_raw = gSceneRegistry;
    const ActorStateSceneRegistry *registry = registry_raw;
    f32 radar_x;
    f32 radar_y;
    f32 center_x;
    f32 center_y;
    s32 actor_count;
    s32 i;

    radar_x = (actor->hud_elem_b0c.offset_x * scale_x) + viewport->origin_x_294;
    radar_y = (actor->hud_elem_b0c.offset_y * scale_y) + viewport->origin_y_298 + viewport->height_290;
    Ai_Update_0034(ACTOR_STATE_RADAR_BG_SPRITE,
                   0,
                   (s16)(s32)radar_x,
                   (s16)(s32)radar_y,
                   scale_x,
                   scale_y,
                   1);

    center_x = radar_x + ACTOR_STATE_RADAR_CENTER_X;
    center_y = radar_y + ACTOR_STATE_RADAR_CENTER_Y;
    actor_count = gRenderState_0101;

    for (i = 0; i < actor_count; i++) {
        ActorStateSceneActor *entry = registry->actors_ec[i];
        Vec3f delta;
        s32 blip_sprite;
        f32 dist_sq;

        if ((entry->desc_14->kind_00 == ACTOR_STATE_SCENE_KIND_ACTOR) && (entry->health_154 != 0)) {
            Math_Calc_0007(&delta, &entry->pos, &actor->pos);
            blip_sprite = ACTOR_STATE_RADAR_ENEMY_SPRITE;
            if ((entry->desc_14->kind_00 == ACTOR_STATE_SCENE_KIND_ACTOR) &&
                (entry->radar_kind_290[(s32)entry->radar_kind_idx_293] == ACTOR_STATE_RADAR_SUBTYPE_ALT)) {
                blip_sprite = ACTOR_STATE_RADAR_ALLY_SPRITE;
            }
        } else if ((entry->desc_14->kind_00 == ACTOR_STATE_SCENE_KIND_TARGET) &&
                   (RenderSet_Update_0023(gSceneRegistry, entry) == 0)) {
            Math_Calc_0007(&delta, &entry->pos, &actor->pos);
            blip_sprite = ACTOR_STATE_RADAR_TARGET_SPRITE;
        } else {
            continue;
        }

        dist_sq = (delta.x * delta.x) + (delta.z * delta.z);
        if (dist_sq < ACTOR_STATE_RADAR_RANGE_SQ) {
            f32 sin_yaw = sinf(actor->yaw_5c);
            f32 cos_yaw = cosf(actor->yaw_5c);
            f32 scaled_x = delta.x * ACTOR_STATE_RADAR_BLIP_SCALE;
            f32 scaled_z = delta.z * ACTOR_STATE_RADAR_BLIP_SCALE;
            f32 rot_x = (sin_yaw * scaled_z) - (cos_yaw * scaled_x);
            f32 rot_y = (sin_yaw * scaled_x) + (cos_yaw * scaled_z);

            Ai_Update_0034(blip_sprite,
                           0,
                           (s16)(s32)(center_x + rot_x),
                           (s16)(s32)(center_y + rot_y),
                           scale_x,
                           scale_y,
                           1);
        }
    }
}

void ActorState_Update_0028(void *actor_raw, void *viewport_raw) {
    ActorStateEntity *actor = actor_raw;
    ActorStateViewport *viewport = viewport_raw;
    void *world_gate_raw = gWorldState_0098;
    const ActorStateWorldGate *world_gate = world_gate_raw;
    void *width_raw = kAnimTable_0016;
    const s32 *screen_width_ptr = width_raw;
    void *height_raw = kAnimTable_0017;
    const s32 *screen_height_ptr = height_raw;
    void *table_raw = kRenderTable_0017;
    const ActorStateItemDesc *const *item_table = table_raw;
    void *boot_flags_raw = kBootTable_0028;
    const ActorStateBootFlags *boot_flags = boot_flags_raw;
    s32 show_empty_prompt = 0;
    f32 scale_x;
    f32 scale_y;
    s32 ammo_count;
    s32 ammo_sprite;
    f32 health_x;
    f32 health_y;
    s32 cur_health;
    s32 max_health;
    s32 mount_type;

    AudioMix_Calc_0035((s32)(uintptr_t)&actor->hud_elem_a94);
    AudioMix_Calc_0035((s32)(uintptr_t)&actor->hud_elem_ad0);
    AudioMix_Calc_0035((s32)(uintptr_t)&actor->hud_elem_b0c);
    AudioMix_Calc_0035((s32)(uintptr_t)&actor->hud_elem_bfc);
    AudioMix_Calc_0035((s32)(uintptr_t)&actor->hud_elem_c38);

    if (world_gate->active_00 != 0) {
        Ai_Update_0015(&actor->hud_elem_a94, kActorTable_0013);
        Ai_Update_0015(&actor->hud_elem_ad0, kActorTable_0011);
        Ai_Update_0015(&actor->hud_elem_b0c, kActorTable_0015);
    } else {
        Ai_Update_0015(&actor->hud_elem_a94, kActorTable_0012);
        Ai_Update_0015(&actor->hud_elem_ad0, kActorTable_0010);
        Ai_Update_0015(&actor->hud_elem_b0c, kActorTable_0014);
    }

    if (MissionScript_Get_0031(viewport->mission_state_554) == 0) {
        ActorState_Update_0017(actor);
        ActorState_Update_0018(actor, viewport);
    }

    if (viewport->slot_24 == 0) {
        ActorState_Update_0001(actor->slot_808, viewport);
    }

    Ai_Update_0006((s32)gActorState_0084[0]);

    scale_x = viewport->width_28c / (f32)(*screen_width_ptr);
    scale_y = viewport->height_290 / (f32)(*screen_height_ptr);

    if (actor->banner_timer_c74 > 0) {
        f32 next_alpha = actor->banner_alpha_c78 + ACTOR_STATE_BANNER_FADE_STEP;

        if (next_alpha > ACTOR_STATE_UNIT_SCALE_F) {
            next_alpha = ACTOR_STATE_UNIT_SCALE_F;
        }
        actor->banner_alpha_c78 = next_alpha;
        actor->banner_timer_c74 -= 1;
    } else if (actor->banner_alpha_c78 > 0.0f) {
        f32 next_alpha = actor->banner_alpha_c78 - ACTOR_STATE_BANNER_FADE_STEP;

        if (next_alpha < 0.0f) {
            next_alpha = 0.0f;
        }
        actor->banner_alpha_c78 = next_alpha;
    } else {
        actor->banner_alpha_c78 = 0.0f;
    }

    if (actor->banner_alpha_c78 != 0.0f) {
        f32 banner_scale_x = actor->banner_alpha_c78 * scale_x;
        f32 banner_scale_y = actor->banner_alpha_c78 * scale_y;
        s32 icon_id = (s32)item_table[actor->equipped_slot_71c]->icon_id_06;
        s32 sprite_w;
        s32 sprite_h;
        f32 draw_x;
        f32 draw_y;

        if (icon_id != ACTOR_STATE_NONE) {
            Ai_Update_0025(icon_id, 0, &sprite_w, &sprite_h);
            draw_x = (viewport->origin_x_294 + (viewport->width_28c * ACTOR_STATE_HALF_F)) -
                     ((f32)sprite_w * banner_scale_x * ACTOR_STATE_HALF_F);
            draw_y = viewport->origin_y_298 + ACTOR_STATE_BANNER_Y_OFFSET;
            Ai_Update_0034(icon_id,
                           0,
                           (s16)(s32)draw_x,
                           (s16)(s32)draw_y,
                           banner_scale_x,
                           ACTOR_STATE_UNIT_SCALE_F,
                           1);
        }

        Ai_Update_0025(ACTOR_STATE_BANNER_BG_SPRITE, 0, &sprite_w, &sprite_h);
        draw_x = (viewport->origin_x_294 + (viewport->width_28c * ACTOR_STATE_HALF_F)) -
                 ((f32)sprite_w * banner_scale_x * ACTOR_STATE_HALF_F);
        draw_y = viewport->origin_y_298 + ACTOR_STATE_BANNER_Y_OFFSET;
        Ai_Update_0034(ACTOR_STATE_BANNER_BG_SPRITE,
                       0,
                       (s16)(s32)draw_x,
                       (s16)(s32)draw_y,
                       banner_scale_x,
                       banner_scale_y,
                       1);

        if ((ActorSlot_Update_0058(actor, (s32)actor->weapon_id_5c0) == 0) &&
            (PlayerMove_Stub_0094((u32)(s32)actor->equipped_slot_71c) != 0) &&
            ((boot_flags->flags_00 & ACTOR_STATE_BOOT_FLAG_BLINK) != 0U) &&
            (actor->banner_alpha_c78 == ACTOR_STATE_UNIT_SCALE_F)) {
            show_empty_prompt = 1;
        }
    }

    if (gActorFreezeFlag != 0U) {
        s32 icon_id = (s32)item_table[actor->equipped_slot_71c]->icon_id_06;

        if (icon_id != ACTOR_STATE_NONE) {
            s32 freeze_w;
            s32 freeze_h;
            f32 draw_x;
            f32 draw_y;

            Ai_Update_0025(icon_id, 0, &freeze_w, &freeze_h);
            draw_x = (viewport->origin_x_294 + viewport->width_28c) -
                     ((f32)(freeze_w + ACTOR_STATE_FREEZE_ICON_PAD_X) * scale_x);
            draw_y = (viewport->origin_y_298 + viewport->height_290) -
                     ((f32)(freeze_h + ACTOR_STATE_FREEZE_ICON_PAD_Y) * scale_y);
            Ai_Update_0034(icon_id,
                           0,
                           (s16)(s32)draw_x,
                           (s16)(s32)draw_y,
                           scale_x,
                           scale_y,
                           1);
        }
    }

    ammo_count = ActorSlot_Update_0058(actor, (s32)actor->weapon_id_5c0);
    if (actor->hud_elem_a94.value_38 != ammo_count) {
        actor->hud_elem_a94.value_38 = ammo_count;
    }

    ammo_sprite = ActorSlot_Get_0059(actor);
    if ((actor->hud_elem_a94.active_00 != 0) &&
        (actor->hud_elem_a94.state_08 != 0) &&
        (ammo_sprite != ACTOR_STATE_NONE)) {
        f32 ammo_y = (actor->hud_elem_a94.offset_y * scale_y) + viewport->origin_y_298;
        f32 ammo_x = (actor->hud_elem_a94.offset_x * scale_x) + viewport->origin_x_294 + viewport->width_28c;
        s16 weapon_id;

        if ((gActorFreezeFlag == 0U) && (AnimPose_Get_0094() != ACTOR_STATE_POSE_MODE_SUPPRESS_BAR)) {
            const ActorStateAmmoDesc *ammo_desc = item_table[actor->weapon_id_5c0]->ammo_desc;
            s32 ammo_type = (ammo_desc != NULL) ? (s32)ammo_desc->ammo_type : ACTOR_STATE_NONE;
            s32 max_frame = (s32)Ai_Update_0026(ammo_sprite) - 1;
            s32 max_ammo = (s32)(f32)ActorSlot_Get_0060(actor, ammo_type, 1);
            s32 frame_idx = 0;

            if (max_ammo != 0) {
                f32 ratio = (f32)(ammo_count * max_frame) / (f32)max_ammo;

                frame_idx = (s32)ratio;
                if ((f32)frame_idx < ratio) {
                    frame_idx += 1;
                }
            }

            Ai_Update_0034(ammo_sprite,
                           frame_idx,
                           (s16)(s32)ammo_x,
                           (s16)(s32)ammo_y,
                           scale_x,
                           scale_y,
                           1);
        }

        weapon_id = actor->weapon_id_5c0;
        if ((weapon_id >= ACTOR_STATE_WEAPON_RANGE_UPPER) || (weapon_id < ACTOR_STATE_WEAPON_MOUNT_A)) {
            if (gActorFreezeFlag != 0U) {
                ammo_x -= ACTOR_STATE_AMMO_FREEZE_SHIFT_X;
            }
            AudioMix_Update_0038(actor->hud_elem_a94.value_38,
                                 ammo_x + (scale_x * ACTOR_STATE_AMMO_NUM_OFFSET_X),
                                 ammo_y + (scale_y * ACTOR_STATE_AMMO_NUM_OFFSET_Y),
                                 ACTOR_STATE_UNIT_SCALE_F,
                                 ACTOR_STATE_UNIT_SCALE_F,
                                 1,
                                 0,
                                 0);
        }
    }

    if (gActorFreezeFlag == 0U) {
        ActorState_Update_0027(actor, viewport, scale_x, scale_y);
    }

    health_x = (actor->hud_elem_ad0.offset_x * scale_x) + viewport->origin_x_294;
    health_y = (actor->hud_elem_ad0.offset_y * scale_y) + viewport->origin_y_298;
    mount_type = actor->target_type_7c8;

    if ((mount_type > 0) && (mount_type < ACTOR_STATE_MOUNT_TYPE_LIMIT)) {
        max_health = ACTOR_STATE_MOUNT_MAX_HEALTH;
        ActorState_EmitEnvColor(ACTOR_STATE_RDP_ENV_CYAN_RGB, gActorState_0084[0]);
        cur_health = actor->target_7c4->health_154 >> 8;
    } else {
        cur_health = (actor->health_57c + 0xFF) >> 8;
        max_health = actor->desc_14->max_health_18;
    }

    if ((gActorFreezeFlag == 0U) && (AnimPose_Get_0094() != ACTOR_STATE_POSE_MODE_SUPPRESS_BAR)) {
        s32 health_frames = (s32)Ai_Update_0026(ACTOR_STATE_HEALTH_BAR_SPRITE) - 1;

        Ai_Update_0034(ACTOR_STATE_HEALTH_BAR_SPRITE,
                       (cur_health * health_frames) / max_health,
                       (s16)(s32)health_x,
                       (s16)(s32)health_y,
                       scale_x,
                       scale_y,
                       1);
    } else {
        AudioMix_Update_0038(cur_health,
                             health_x + (scale_x * ACTOR_STATE_HEALTH_NUM_OFFSET_X),
                             health_y + (scale_y * ACTOR_STATE_HEALTH_NUM_OFFSET_Y),
                             ACTOR_STATE_UNIT_SCALE_F,
                             ACTOR_STATE_UNIT_SCALE_F,
                             1,
                             0,
                             0);
    }

    ActorState_EmitEnvColor(ACTOR_STATE_RDP_ENV_WHITE_RGB, gActorState_0084[0]);

    if (gActorFreezeFlag == ACTOR_STATE_FREEZE_HUD_MODE) {
        f32 score_x = ((actor->hud_elem_a94.offset_x + ACTOR_STATE_SCORE_OFFSET_X) * scale_x) +
                      viewport->origin_x_294 + viewport->width_28c;
        f32 score_y = ((actor->hud_elem_a94.offset_y + ACTOR_STATE_SCORE_OFFSET_Y) * scale_y) +
                      viewport->origin_y_298;

        AudioMix_Update_0038((s32)actor->desc_570->score_08,
                             score_x,
                             score_y,
                             ACTOR_STATE_UNIT_SCALE_F,
                             ACTOR_STATE_UNIT_SCALE_F,
                             1,
                             0,
                             0);
    }

    if (actor->desc_570->special_role_40 == ACTOR_STATE_PROFILE_FLAG_ACTIVE) {
        ActorSlot_Update_0089();
    }

    if (show_empty_prompt != 0) {
        const ActorStateTextPtrSlot *text_slot =
            (const ActorStateTextPtrSlot *)(uintptr_t)ACTOR_STATE_EMPTY_AMMO_TEXT_PTR_ADDR;
        f32 view_w = viewport->width_28c;
        f32 view_x = viewport->origin_x_294;
        f32 view_y = viewport->origin_y_298;

        AudioMix_Update_0039();
        AudioMix_Update_0041();
        Ai_Update_0004(text_slot->text_addr,
                       (s32)(view_x + (view_w * ACTOR_STATE_HALF_F)),
                       (s32)((view_y + ACTOR_STATE_PROMPT_Y_STEP) + ACTOR_STATE_PROMPT_Y_STEP),
                       0xFF,
                       1,
                       0,
                       (f32)(*screen_width_ptr) * ACTOR_STATE_PROMPT_INV_480,
                       (f32)(*screen_height_ptr) * ACTOR_STATE_PROMPT_INV_360);
    }
}

void ActorState_Update_0029(void *actor_raw, void *pose_raw) {
    ActorStateEntity *actor = actor_raw;
    const ActorStatePose *pose = pose_raw;
    void *camera = actor->camera_574;

    if (camera == NULL) {
        return;
    }

    if (actor->cam_mode_568 != ACTOR_STATE_CAM_MODE_ORBIT) {
        f32 height_offset;
        f32 pitch_angle;

        if (actor->target_type_7c8 != 0) {
            height_offset = 0.0f;
        } else {
            height_offset = (actor->slot_6ec + actor->slot_72c) - actor->stance_height_6c8;
            if (height_offset < ACTOR_STATE_CAM_MIN_HEIGHT) {
                height_offset = ACTOR_STATE_CAM_MIN_HEIGHT;
            }
        }

        pitch_angle = (actor->pitch_angle_6d0 + actor->view_rot_x_6dc) - actor->cam_pitch_offset_6b8;
        Camera_Update_0013(camera,
                           0,
                           ActorState_FloatBits(pose->yaw_5c),
                           ActorState_FloatBits(pitch_angle),
                           actor->tilt_angle_6d4 + actor->view_rot_y_6e0,
                           actor->lean_angle_6d8 + actor->view_rot_z_6e4,
                           pose->pos.x + actor->slot_6e8,
                           pose->pos.y,
                           pose->pos.z + actor->slot_6f0,
                           height_offset,
                           pose->orient_quat_x_4c,
                           pose->orient_quat_y_50,
                           pose->orient_quat_z_54,
                           pose->orient_quat_w_58,
                           pose->sector_10,
                           actor->slot_7a4,
                           ACTOR_STATE_CAM_SLOT_60_VAL);
    } else {
        void *orbit_raw = gActorFloat_0039;
        ActorStateOrbitCam *orbit = orbit_raw;
        u32 input_bits = actor->input_bits_66c;
        f32 orbit_yaw;
        f32 cam_x;
        f32 cam_y;
        f32 cam_z;

        if ((input_bits & ACTOR_STATE_INPUT_ORBIT_LEFT) != 0U) {
            orbit->angle_00 += ACTOR_STATE_ORBIT_ANGLE_STEP;
        } else if ((input_bits & ACTOR_STATE_INPUT_ORBIT_RIGHT) != 0U) {
            orbit->angle_00 -= ACTOR_STATE_ORBIT_ANGLE_STEP;
        } else if ((input_bits & ACTOR_STATE_INPUT_ORBIT_IN) != 0U) {
            orbit->radius_04 = (f32)((f64)orbit->radius_04 - ACTOR_STATE_ORBIT_RADIUS_STEP_D);
        } else if ((input_bits & ACTOR_STATE_INPUT_ORBIT_OUT) != 0U) {
            orbit->radius_04 = (f32)((f64)orbit->radius_04 + ACTOR_STATE_ORBIT_RADIUS_STEP_D);
        }

        orbit_yaw = pose->yaw_5c + orbit->angle_00;
        cam_x = pose->pos.x + (orbit->radius_04 * sinf(orbit_yaw));
        cam_y = pose->pos.y + ACTOR_STATE_ORBIT_CAM_Y_OFFSET;
        cam_z = pose->pos.z + (orbit->radius_04 * cosf(orbit_yaw));

        Camera_Update_0013(camera,
                           1,
                           ActorState_FloatBits(orbit_yaw),
                           ActorState_FloatBits(0.0f),
                           0.0f,
                           0.0f,
                           cam_x,
                           cam_y,
                           cam_z,
                           0.0f,
                           pose->orient_quat_x_4c,
                           pose->orient_quat_y_50,
                           pose->orient_quat_z_54,
                           pose->orient_quat_w_58,
                           pose->sector_10,
                           0.0f,
                           ACTOR_STATE_CAM_SLOT_60_VAL);
    }
}

void ActorState_Update_0030(void *actor_raw) {
    ActorStateEntity *actor = actor_raw;
    s16 current_weapon = actor->weapon_id_5c0;
    s32 mount_type;

    if (((actor->input_bits_66c & ACTOR_STATE_INPUT_SPECIAL) != 0U) && (actor->slot_5be != 0)) {
        if (current_weapon == ACTOR_STATE_WEAPON_SPECIAL) {
            if (actor->special_ammo_564 < ACTOR_STATE_SPECIAL_AMMO_MIN) {
                actor->equipped_slot_71c = (s16)actor->saved_weapon_560;
            }
        } else if (((u32)((u16)current_weapon - (u16)ACTOR_STATE_WEAPON_MOUNT_A) >=
                    ACTOR_STATE_WEAPON_MOUNT_SPAN) &&
                   (actor->special_ammo_564 >= ACTOR_STATE_SPECIAL_AMMO_ENTER)) {
            actor->saved_weapon_560 = (s32)current_weapon;
            actor->equipped_slot_71c = ACTOR_STATE_WEAPON_SPECIAL;
        }
    } else {
        if (current_weapon == ACTOR_STATE_WEAPON_SPECIAL) {
            actor->equipped_slot_71c = (s16)actor->saved_weapon_560;
        }

        actor->weapon_zone_prev_c94 = actor->weapon_zone_cur_c98;
        if ((u32)(actor->state_id_610 - ACTOR_STATE_SWIM_STATE_MIN) < ACTOR_STATE_SWIM_STATE_SPAN) {
            actor->weapon_zone_cur_c98 = ACTOR_STATE_ZONE_WATER;
        } else if ((actor->flags_624 & ACTOR_STATE_FLAG_ACTIVE_MOUNT) != 0U) {
            actor->weapon_zone_cur_c98 = ACTOR_STATE_ZONE_MOUNT;
        } else {
            actor->weapon_zone_cur_c98 = ACTOR_STATE_ZONE_LAND;
        }

        if (actor->weapon_zone_prev_c94 != actor->weapon_zone_cur_c98) {
            if (ActorState_IsWeaponAllowedInZone(actor->weapon_zone_prev_c94, actor->weapon_id_5c0) != 0) {
                actor->zone_weapons_5c2[actor->weapon_zone_prev_c94] = actor->weapon_id_5c0;
            }
            if (ActorState_IsWeaponAllowedInZone(actor->weapon_zone_cur_c98, actor->weapon_id_5c0) == 0) {
                actor->equipped_slot_71c = actor->zone_weapons_5c2[actor->weapon_zone_cur_c98];
            }
        }
    }

    mount_type = actor->target_type_7c8;
    if (mount_type == ACTOR_STATE_MOUNT_TYPE_A) {
        actor->equipped_slot_71c = ACTOR_STATE_WEAPON_MOUNT_A;
    } else if (mount_type == ACTOR_STATE_MOUNT_TYPE_B) {
        actor->equipped_slot_71c = ACTOR_STATE_WEAPON_MOUNT_B;
    } else if ((actor->weapon_id_5c0 >= ACTOR_STATE_WEAPON_MOUNT_A) &&
               (actor->weapon_id_5c0 < ACTOR_STATE_WEAPON_SPECIAL)) {
        actor->equipped_slot_71c = actor->zone_weapons_5c2[ACTOR_STATE_ZONE_LAND];
    }

    if (((u32)((u16)actor->equipped_slot_71c - (u16)ACTOR_STATE_WEAPON_MOUNT_A) <
         ACTOR_STATE_WEAPON_MOUNT_SPAN) ||
        (actor->weapon_id_5c0 == ACTOR_STATE_WEAPON_MOUNT_B) ||
        (actor->weapon_id_5c0 == ACTOR_STATE_WEAPON_MOUNT_A)) {
        PlayerMove_Update_0090(actor->mesh_mirror_2b0, actor->slot_400);
    }
}
