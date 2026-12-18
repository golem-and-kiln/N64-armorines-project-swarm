/* Player loadout snapshot/restore, HUD sprite projection, dynamic light attach, and angle/sort helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/loadout_snapshot_hud_proj.h"

static void PlayerMove_DrawProjectedSprite(
    void *camera_raw,
    void *world_pos_raw,
    s32 sprite_id,
    f32 frame_idx,
    f32 offset_x,
    f32 offset_y,
    f32 scale_x,
    f32 scale_y,
    s32 apply_axis_override
) {
    const PlayerMoveCamera *camera = camera_raw;
    const Vec3f *world_pos = world_pos_raw;
    f32 plane_dot;
    f32 screen_x;
    f32 screen_y;
    const void *width_raw = kAnimTable_0016;
    const void *height_raw = kAnimTable_0017;
    const PlayerMoveS32Slot *width_slot = width_raw;
    const PlayerMoveS32Slot *height_slot = height_raw;
    s32 screen_w;
    s32 screen_h;
    s16 draw_x;
    s16 draw_y;

    plane_dot = (camera->frustum_plane_330.x * world_pos->x) +
                (camera->frustum_plane_330.y * world_pos->y) +
                (camera->frustum_plane_330.z * world_pos->z);
    if (camera->frustum_plane_330.w < plane_dot) {
        return;
    }

    Camera_Update_0021(camera_raw, world_pos_raw, &screen_x, &screen_y);

    if (apply_axis_override != 0) {
        if (sprite_id == PLAYER_MOVE_SPRITE_ZERO_X) {
            screen_x = 0.0f;
        } else if (sprite_id == PLAYER_MOVE_SPRITE_ZERO_Y) {
            screen_y = 0.0f;
        }
    }

    screen_w = width_slot->value;
    screen_h = height_slot->value;
    if ((screen_x < PLAYER_MOVE_SCREEN_MIN) ||
        ((f32)(screen_w + PLAYER_MOVE_SCREEN_MARGIN) < screen_x) ||
        (screen_y < PLAYER_MOVE_SCREEN_MIN) ||
        ((f32)(screen_h + PLAYER_MOVE_SCREEN_MARGIN) < screen_y)) {
        return;
    }

    if (gActorFreezeFlag != 0U) {
        screen_x = camera->viewport_x + ((screen_x / (f32)screen_w) * camera->viewport_w);
        screen_y = camera->viewport_y + ((screen_y / (f32)screen_h) * camera->viewport_h);
    }

    draw_x = (s16)(s32)(screen_x - ((offset_x * scale_x) - PLAYER_MOVE_SCREEN_BIAS));
    draw_y = (s16)(s32)(screen_y - ((offset_y * scale_y) - PLAYER_MOVE_SCREEN_BIAS));
    Ai_Update_0034(sprite_id, (s32)frame_idx, draw_x, draw_y, scale_x, scale_y, 1);
}

s32 PlayerMove_Update_0049(void *actor_raw, void *target_pos_raw) {
    PlayerMoveActor *actor = actor_raw;
    Vec3f *target_pos = target_pos_raw;
    u32 saved_prefix[16];
    f32 half_height;
    s32 moved = 0;

    memcpy(saved_prefix, actor, sizeof(saved_prefix));

    half_height = AnimPose_Dispatch_0119(actor_raw) * PLAYER_MOVE_HALF_HEIGHT_SCALE;
    actor->pos.y += half_height;
    actor->pos.y += actor->slot_60;

    RenderFx_Update_0078(actor_raw, target_pos->x, target_pos->y, target_pos->z, &gRenderState_0081);

    if ((target_pos->x != actor->pos.x) ||
        (target_pos->y != actor->pos.y) ||
        (target_pos->z != actor->pos.z)) {
        moved = 1;
    }

    *target_pos = actor->pos;
    memcpy(actor, saved_prefix, sizeof(saved_prefix));
    return moved;
}

void PlayerMove_Get_0050(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;
    s32 idx;

    actor->saved_health_5cc = actor->health_57c;
    actor->saved_5d0 = actor->max_health_580;
    actor->saved_5d4 = actor->stage_kills_584;

    for (idx = 0; idx < PLAYER_MOVE_AMMO_SLOT_COUNT; idx++) {
        actor->saved_ammo_5d6[idx] = actor->ammo_counts_590[idx];
    }
    for (idx = 0; idx < PLAYER_MOVE_WEAPON_SLOT_COUNT; idx++) {
        actor->saved_weapons_5f4[idx] = actor->weapon_unlocked_5ae[idx];
    }
    for (idx = 0; idx < PLAYER_MOVE_EXTRA_SLOT_COUNT; idx++) {
        actor->saved_extra_slots_608[idx] = actor->zone_weapons_5c2[idx];
    }

    actor->saved_weapon_slot_606 = actor->weapon_slot_5c0;
}

void PlayerMove_Get_0051(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;
    s32 idx;

    actor->health_57c = actor->saved_health_5cc;
    actor->max_health_580 = actor->saved_5d0;
    actor->stage_kills_584 = actor->saved_5d4;

    for (idx = 0; idx < PLAYER_MOVE_AMMO_SLOT_COUNT; idx++) {
        actor->ammo_counts_590[idx] = actor->saved_ammo_5d6[idx];
    }
    for (idx = 0; idx < PLAYER_MOVE_WEAPON_SLOT_COUNT; idx++) {
        actor->weapon_unlocked_5ae[idx] = actor->saved_weapons_5f4[idx];
    }
    for (idx = 0; idx < PLAYER_MOVE_EXTRA_SLOT_COUNT; idx++) {
        actor->zone_weapons_5c2[idx] = actor->saved_extra_slots_608[idx];
    }

    actor->equipped_weapon_71c = actor->saved_weapon_slot_606;
}

void PlayerMove_Update_0052(void *actor_raw, s32 run_update) {
    PlayerMoveActor *actor = actor_raw;
    const void *world_raw = gWorldState_0094;
    const PlayerMoveWorldState94 *world_state = world_raw;

    if (world_state->active_mask != PLAYER_MOVE_WORLD_MODE_32) {
        actor->health_57c = PLAYER_MOVE_HEALTH_FULL;
    }
    if (run_update != 0) {
        ActorState_Update_0009(actor_raw);
    }
}

f32 PlayerMove_Update_0053(void *slot_raw, s32 target_pos_addr) {
    const SwarmEntitySlot *slot = slot_raw;
    Vec3f *target_pos = (Vec3f *)(uintptr_t)(u32)target_pos_addr;
    PlayerMoveListEntity *entity;
    f32 total_dist = 0.0f;

    for (entity = slot->first_entity; entity != NULL; entity = entity->next_d10) {
        if (entity->active_574 != 0) {
            total_dist += Math_Update_0018(target_pos, &entity->pos);
        }
    }

    return total_dist;
}

s32 PlayerMove_Get_0054(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    if ((actor->state_id_610 == PLAYER_MOVE_STATE_3) &&
        (actor->action_code_7fc >= PLAYER_MOVE_ACTION_MIN) &&
        (actor->action_code_7fc < PLAYER_MOVE_ACTION_MAX)) {
        return 1;
    }

    return 0;
}

s32 PlayerMove_Get_0055(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    return (actor->state_id_610 == PLAYER_MOVE_STATE_0E) ? 1 : 0;
}

void PlayerMove_Update_0056(void *context_raw, void *handle_raw) {
    PlayerMoveAnimHandle *handle = handle_raw;
    const PlayerMoveResourceInfo *res = SwarmAnimHandle_QueryResource(handle_raw);

    (void)context_raw;

    if ((res != NULL) && ((res->flags_44 & PLAYER_MOVE_RESOURCE_FLAG_CLAMP) != 0U)) {
        f32 x_sq = handle->pos.x * handle->pos.x;
        f32 y = handle->pos.y;
        f32 z_sq = handle->pos.z * handle->pos.z;

        if (PLAYER_MOVE_MAX_VEL_SQ < (x_sq + (y * y) + z_sq)) {
            f32 rem_sq = (PLAYER_MOVE_MAX_VEL_SQ - x_sq) - z_sq;
            f32 clamped_y;

            if (rem_sq < 0.0f) {
                rem_sq = 0.0f;
            }
            clamped_y = sqrtf(rem_sq);
            if (handle->pos.y < 0.0f) {
                clamped_y = -clamped_y;
            }
            handle->pos.y = clamped_y;

            if ((res->flags_44 & PLAYER_MOVE_RESOURCE_FLAG_CLAMP) != 0U) {
                f32 floor_y = AnimPose_Update_0167(handle_raw, NULL);

                handle->pos.y = (f32)((f64)floor_y - PLAYER_MOVE_UNIT_ONE_F64);
            }
        }
    }
}

void PlayerMove_Update_0057(
    void *camera_raw,
    void *world_pos_raw,
    s32 sprite_id,
    f32 frame_idx,
    f32 offset_x,
    f32 offset_y,
    f32 scale
) {
    PlayerMove_DrawProjectedSprite(
        camera_raw,
        world_pos_raw,
        sprite_id,
        frame_idx,
        offset_x,
        offset_y,
        scale,
        scale,
        0
    );
}

void PlayerMove_Update_0058(
    void *camera_raw,
    void *world_pos_raw,
    s32 sprite_id,
    f32 frame_idx,
    f32 offset_x,
    f32 offset_y,
    f32 scale_x,
    f32 scale_y
) {
    PlayerMove_DrawProjectedSprite(
        camera_raw,
        world_pos_raw,
        sprite_id,
        frame_idx,
        offset_x,
        offset_y,
        scale_x,
        scale_y,
        1
    );
}

s32 PlayerMove_Get_0059(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    if ((gActorFreezeFlag == PLAYER_MOVE_FREEZE_MODE_1) && (actor->slot_7f4 != 0)) {
        return 0;
    }

    return 1;
}

void PlayerMove_Update_0060(void *actor_raw, void *light_slot_raw, s32 light_desc_addr, s32 offset_z_bits) {
    PlayerMoveActor *actor = actor_raw;
    s32 *light_slot = light_slot_raw;
    s32 node_addr = *light_slot;
    PlayerMoveLightNode *node;
    Vec3f world_pos;
    f32 pose_height;

    if (node_addr == 0) {
        node_addr = Anim_Update_0053((s32)(uintptr_t)&gAnimState_0046, light_desc_addr);
        if (node_addr == 0) {
            return;
        }
    }

    *light_slot = node_addr;
    node = (PlayerMoveLightNode *)(uintptr_t)(u32)node_addr;

    RenderMesh_Update_0057(&world_pos, actor_raw, 0, 0, offset_z_bits);
    Math_Calc_0006(&world_pos, &world_pos, &actor->pos);

    node->active = 1;
    node->pos_x = (s16)(s32)world_pos.x;
    pose_height = AnimPose_Dispatch_0119(actor_raw);
    node->pos_y = (s16)(s32)((f64)world_pos.y + ((f64)pose_height * PLAYER_MOVE_LIGHT_HEIGHT_WEIGHT));
    node->intensity = PLAYER_MOVE_LIGHT_INTENSITY_ONE;
    node->pos_z = (s16)(s32)world_pos.z;
}

void PlayerMove_Update_0061(void *context_raw, void *light_slot_raw) {
    s32 *light_slot = light_slot_raw;
    s32 node_addr = *light_slot;

    (void)context_raw;

    if (node_addr != 0) {
        PlayerMoveLightNode *node = (PlayerMoveLightNode *)(uintptr_t)(u32)node_addr;

        Anim_Update_0054((s32)(uintptr_t)&gAnimState_0046, node);
        *light_slot = 0;
    }
}

f32 PlayerMove_Update_0062(f32 cur_angle, f32 target_angle, s32 turn_dir, f32 turn_rate) {
    const void *cam_timing_raw = kCameraTable_0008;
    const PlayerMoveFrameTiming *cam_timing = cam_timing_raw;
    f32 delta;
    f32 step;
    f32 abs_step;

    Math_Calc_0051(&cur_angle);
    Math_Calc_0051(&target_angle);

    if (turn_dir > 0) {
        if (target_angle < cur_angle) {
            target_angle += PLAYER_MOVE_TWO_PI_F32;
        }
    } else if (cur_angle < target_angle) {
        target_angle -= PLAYER_MOVE_TWO_PI_F32;
    }

    delta = target_angle - cur_angle;
    step = delta * turn_rate * cam_timing->frame_step;
    abs_step = (step < 0.0f) ? -step : step;

    if (delta < 0.0f) {
        if (-delta < abs_step) {
            step = delta;
        }
    } else if (delta < abs_step) {
        step = delta;
    }

    return step;
}

void PlayerMove_Get_0063(void *lhs_raw, void *rhs_raw) {
    PlayerMoveSortEntry *lhs = lhs_raw;
    PlayerMoveSortEntry *rhs = rhs_raw;
    PlayerMoveSortEntry saved_entry = *lhs;

    *lhs = *rhs;
    *rhs = saved_entry;
}

s32 PlayerMove_Calc_0064(void *lhs_raw, void *rhs_raw) {
    const PlayerMoveSortEntry *lhs = lhs_raw;
    const PlayerMoveSortEntry *rhs = rhs_raw;

    return (lhs->sort_key_0c < rhs->sort_key_0c) ? -1 : 1;
}
