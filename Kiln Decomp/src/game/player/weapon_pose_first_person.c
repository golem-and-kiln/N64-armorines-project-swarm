/* Player weapon pose dispatch, firing transitions, first-person view transforms, and tracked-slot queries. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/weapon_pose_first_person.h"

typedef union PlayerMoveFloatBits {
    f32 f;
    s32 i;
} PlayerMoveFloatBits;

static s32 PlayerMove_F32ToBits(f32 value) {
    PlayerMoveFloatBits bits;

    bits.f = value;
    return bits.i;
}

static s32 PlayerMove_HasAltVariantGroup(s16 weapon_slot) {
    return (weapon_slot == 5) || ((weapon_slot >= 7) && (weapon_slot < 0xE));
}

static s32 PlayerMove_HasMuzzleOverlay(s16 weapon_slot) {
    switch (weapon_slot) {
        case 1:
        case 2:
        case 9:
        case 10:
        case 15:
            return 1;
        default:
            return 0;
    }
}

static s32 PlayerMove_IsSpecialWeaponPair(s16 weapon_slot) {
    u32 slot_u = (u32)(s32)weapon_slot;

    return (slot_u >= PLAYER_MOVE_SLOT_SPECIAL_MIN) && (slot_u < PLAYER_MOVE_SLOT_SPECIAL_MAX);
}

s32 PlayerMove_Get_0081(s32 buffer_addr, s32 length) {
    const PlayerMoveTextBuffer *text = (const PlayerMoveTextBuffer *)(uintptr_t)(u32)buffer_addr;
    s32 index = length;
    s32 trailing_spaces = 0;

    do {
        index--;
        if (text->bytes[index] != PLAYER_MOVE_ASCII_SPACE) {
            break;
        }
        trailing_spaces++;
    } while (index > 0);

    return trailing_spaces;
}

s32 PlayerMove_Dispatch_0082(s32 actor_addr, s32 pose_addr, s32 render_ctx_addr) {
    PlayerMoveActor *actor = (PlayerMoveActor *)(uintptr_t)(u32)actor_addr;
    PlayerMoveState *pose = (PlayerMoveState *)(uintptr_t)(u32)pose_addr;
    const PlayerMoveRenderCtx *render_ctx = (const PlayerMoveRenderCtx *)(uintptr_t)(u32)render_ctx_addr;
    PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    void *frame_idx_raw = kBootTable_0027;
    const PlayerMoveS32Slot *frame_idx_slot = frame_idx_raw;
    void *fog_flag_raw = kBootTable_0018;
    PlayerMoveWordSlot *fog_flag = fog_flag_raw;
    void *fog_depth_raw = kBootTable_0020;
    PlayerMoveFloatSlot *fog_depth = fog_depth_raw;
    void *lights_ptr;
    s16 weapon_slot = sub_actor->weapon_slot_5c0;

    if (weapon_slot == PLAYER_MOVE_WEAPON_ALT_LIGHT) {
        lights_ptr = kPlayerTable_0003;
    } else {
        lights_ptr = &actor->frame_lights_120[frame_idx_slot->value];
    }

    weapon_slot = sub_actor->weapon_slot_5c0;
    if ((weapon_slot == PLAYER_MOVE_WEAPON_MESH_FORCE) || (sub_actor->blend_timer_634 > 0.0f)) {
        fog_flag->value = 1U;
        fog_depth->value = PLAYER_MOVE_RENDER_FOG_DEPTH;
        RenderMesh_Update_0052(actor, pose, (PlayerMoveRenderCtx *)(uintptr_t)(u32)render_ctx_addr);
        fog_flag->value = 0U;
    } else {
        s32 group_index;

        if (PlayerMove_HasAltVariantGroup(weapon_slot) && (sub_actor->variant_id_578 == 1)) {
            group_index = 1;
        } else {
            group_index = pose->slot_138;
        }

        CoreCtx_Update_0015(
            render_ctx->model_handle_0c,
            actor->mtx_addr_a4,
            1,
            (s32)(uintptr_t)lights_ptr,
            0,
            group_index,
            -1
        );
    }

    if (PlayerMove_HasMuzzleOverlay(sub_actor->weapon_slot_5c0)) {
        s32 overlay_group = 1;

        if (PlayerMove_HasAltVariantGroup(sub_actor->weapon_slot_5c0)) {
            overlay_group++;
        }

        if ((sub_actor->weapon_slot_5c0 == PLAYER_MOVE_WEAPON_OVERLAY_TWO) || (pose->slot_13c != 0)) {
            CoreCtx_Update_0015(
                render_ctx->model_handle_0c,
                actor->mtx_addr_a4,
                1,
                (s32)(uintptr_t)kPlayerTable_0004,
                0,
                overlay_group,
                -1
            );
            pose->slot_13c = 0;
        }
    }

    return 0;
}

u32 PlayerMove_Update_0083(void *sub_actor_raw) {
    PlayerMoveSubActor *sub_actor = sub_actor_raw;
    void *item_table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = item_table_raw;
    s32 slot;

    if ((s32)sub_actor->weapon_slot_5c0 < gActorState_0081) {
        for (slot = (s32)sub_actor->weapon_slot_5c0 + 1; slot < gActorState_0081; slot++) {
            if (((ActorSlot_Update_0058(sub_actor, slot) != 0) ||
                 ((u32)slot < PLAYER_MOVE_SLOT_PAIR_LIMIT)) &&
                (sub_actor->owned_slots_5ae[slot] != 0)) {
                u32 mode_mask = ((sub_actor->flags_150 & PLAYER_MOVE_ACTOR_ALT_MODE_FLAG) != 0U)
                                    ? PLAYER_MOVE_ITEM_FLAG_ALT
                                    : PLAYER_MOVE_ITEM_FLAG_NORMAL;

                if ((item_table[slot]->flags_14 & mode_mask) != 0U) {
                    return (u32)slot;
                }
            }
        }
    }

    for (slot = (s32)sub_actor->weapon_slot_5c0 - 1; slot > gActorState_0080; slot--) {
        if (((ActorSlot_Update_0058(sub_actor, slot) != 0) ||
             ((u32)slot < PLAYER_MOVE_SLOT_PAIR_LIMIT)) &&
            (sub_actor->owned_slots_5ae[slot] != 0)) {
            u32 mode_mask = ((sub_actor->flags_150 & PLAYER_MOVE_ACTOR_ALT_MODE_FLAG) != 0U)
                                ? PLAYER_MOVE_ITEM_FLAG_ALT
                                : PLAYER_MOVE_ITEM_FLAG_NORMAL;

            if ((item_table[slot]->flags_14 & mode_mask) != 0U) {
                return (u32)slot;
            }
        }
    }

    return 0U;
}

void PlayerMove_Update_0084(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *pose = pose_raw;
    PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    void *camera_timing_raw = kCameraTable_0008;
    const PlayerMoveCameraTiming *camera_timing = camera_timing_raw;
    void *action_table_raw = kPlayerTable_0002;
    const PlayerMoveActionEntry *action_table = action_table_raw;
    void *item_table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = item_table_raw;
    void *world_flag_raw = gWorldState_0098;
    const PlayerMoveS32Slot *world_flag = world_flag_raw;
    void (*weapon_update)(void *, void *);

    if (pose->timer_128 > 0.0f) {
        pose->timer_128 -= camera_timing->delta_time_04;
    }

    if (action_table[sub_actor->action_state_610].event_mode_00 == (s16)PLAYER_MOVE_EVT_SWITCH) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_MOVE_EVT_SWITCH);
    }

    if (sub_actor->equipped_weapon_71c != sub_actor->weapon_slot_5c0) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_MOVE_EVT_SWITCH);
    }

    if ((pose->state_handler_30 != NULL) && (pose->state_handler_30->on_update_08 != NULL)) {
        pose->state_handler_30->on_update_08(actor_raw, pose_raw);
    }

    weapon_update = item_table[sub_actor->weapon_slot_5c0]->on_update_48;
    if (weapon_update != NULL) {
        weapon_update(actor_raw, pose_raw);
    }

    if ((world_flag->value != 0) && !PlayerMove_IsSpecialWeaponPair(sub_actor->weapon_slot_5c0)) {
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_MOVE_EVT_SWITCH);
    }

    /* Note: asm also loads pose->slot_2c+0x10 into $a3, which game_api.h omits for RenderSet_Update_0011. */
    RenderSet_Update_0011(
        gSceneRegistry,
        actor_raw,
        item_table[sub_actor->weapon_slot_5c0]->model_id_04
    );
}

s32 PlayerMove_Update_0085(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *pose = pose_raw;
    PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    void *item_table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = item_table_raw;
    s16 weapon_slot;
    u32 fire_pressed;
    s32 ammo_count;

    if (sub_actor->slot_7f4 != 0) {
        return 0;
    }

    if ((sub_actor->flags_66c & PLAYER_MOVE_ACTOR_FLAG_LOCKED) != 0U) {
        return 0;
    }

    if ((pose->slot_11c != 0) &&
        ((item_table[sub_actor->weapon_slot_5c0]->flags_14 & PLAYER_MOVE_ITEM_FLAG_RAPID) == 0U)) {
        return 0;
    }

    if (pose->timer_128 > 0.0f) {
        return 0;
    }

    ammo_count = ActorSlot_Update_0058(sub_actor, (s32)sub_actor->weapon_slot_5c0);
    weapon_slot = sub_actor->weapon_slot_5c0;
    fire_pressed = sub_actor->flags_66c & PLAYER_MOVE_ACTOR_FLAG_FIRE;

    if (ammo_count < (s32)item_table[weapon_slot]->ammo_desc_20->min_ammo_06) {
        if (fire_pressed != 0U) {
            if (pose->slot_11c == 0) {
                Hud_Update_0112(
                    PLAYER_MOVE_HUD_DRY_FIRE_ID,
                    PlayerMove_F32ToBits(actor->pos_04.x),
                    PlayerMove_F32ToBits(actor->pos_04.y),
                    PlayerMove_F32ToBits(actor->pos_04.z),
                    0,
                    -1
                );
                sub_actor->dry_fire_timer_c74 = PLAYER_MOVE_DRY_FIRE_DELAY;
                pose->slot_11c = 1;
            } else if ((f64)sub_actor->dry_fire_timer_c74 < PLAYER_MOVE_DRY_FIRE_RETRIGGER) {
                Hud_Update_0112(
                    PLAYER_MOVE_HUD_DRY_FIRE_ID,
                    PlayerMove_F32ToBits(actor->pos_04.x),
                    PlayerMove_F32ToBits(actor->pos_04.y),
                    PlayerMove_F32ToBits(actor->pos_04.z),
                    0,
                    -1
                );
                sub_actor->dry_fire_timer_c74 = PLAYER_MOVE_DRY_FIRE_DELAY;
            }
        }
        return 0;
    }

    if ((sub_actor->sub_info_570->special_role_40 == 1U) || (sub_actor->slot_c80 != 0)) {
        return 0;
    }

    if (fire_pressed != 0U) {
        s32 can_fire = 1;

        if (weapon_slot == PLAYER_MOVE_WEAPON_SPECIAL_CHECK) {
            can_fire = PlayerMove_Update_0111(sub_actor);
        }

        if (can_fire != 0) {
            WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_MOVE_EVT_FIRE);
            pose->slot_35 = -1;
            return 1;
        }
    }

    return 0;
}

void PlayerMove_Update_0086(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *pose = pose_raw;
    PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    void *action_table_raw = kPlayerTable_0002;
    const PlayerMoveActionEntry *action_table = action_table_raw;
    s16 next_event = action_table[sub_actor->action_state_610].event_mode_00;

    if (ActorSlot_Update_0058(sub_actor, (s32)sub_actor->weapon_slot_5c0) == 0) {
        s16 weapon_slot = sub_actor->weapon_slot_5c0;

        if (!PlayerMove_IsSpecialWeaponPair(weapon_slot) &&
            ((u32)(s32)weapon_slot >= PLAYER_MOVE_SLOT_PAIR_LIMIT)) {
            s8 sub_mode = sub_actor->sub_info_570->slot_32;

            if ((sub_mode != 1) || ((s32)gActorFreezeFlag == (s32)sub_mode)) {
                sub_actor->equipped_weapon_71c = 0;
            } else {
                sub_actor->equipped_weapon_71c = (s16)sub_mode;
            }
        }
    }

    if (((sub_actor->flags_66c & PLAYER_MOVE_ACTOR_FLAG_LOCKED) != 0U) &&
        ((u32)(s32)sub_actor->weapon_slot_5c0 < PLAYER_MOVE_SLOT_PAIR_LIMIT)) {
        next_event = (s16)PLAYER_MOVE_EVT_ALT_ACTION;
    }

    if ((sub_actor->flags_66c & PLAYER_MOVE_ACTOR_FLAG_FIRE) == 0U) {
        pose->slot_11c = 0;
    }

    if ((PlayerMove_Update_0085(actor_raw, pose_raw) == 0) &&
        ((actor->status_flags_e0 & PLAYER_MOVE_STATUS_FLAG_BUSY) == 0U)) {
        WorldEvt_Update_0016(actor_raw, pose_raw, (u8)next_event);
    }
}

void PlayerMove_Update_0087(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *pose = pose_raw;
    PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    void *item_table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = item_table_raw;
    s16 weapon_slot;
    u8 next_event;

    if (pose->anim_done_flag == 0) {
        return;
    }

    if ((pose->timer_128 <= 0.0f) &&
        ((item_table[sub_actor->weapon_slot_5c0]->flags_14 & PLAYER_MOVE_ITEM_FLAG_RAPID) != 0U) &&
        (PlayerMove_Update_0085(actor_raw, pose_raw) != 0) &&
        (ActorSlot_Update_0058(sub_actor, (s32)sub_actor->weapon_slot_5c0) != 0) &&
        ((sub_actor->flags_66c & PLAYER_MOVE_ACTOR_FLAG_FIRE) != 0U) &&
        (sub_actor->sub_info_570->special_role_40 == 0U)) {
        pose->anim_done_flag = 0;
        pose->slot_35 = -1;
        pose->slot_34 = -1;
        WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_MOVE_EVT_FIRE);
        pose->slot_13c = 1;
        pose->slot_11c = 1;
        pose->timer_128 = item_table[actor->sub_actor_1bc->weapon_slot_5c0]->speed_scale_18 *
                          PLAYER_MOVE_RAPID_FIRE_SCALE;
        return;
    }

    weapon_slot = sub_actor->weapon_slot_5c0;
    if (((weapon_slot == PLAYER_MOVE_WEAPON_RELOAD_NINE) &&
         (pose->anim_id_cc == PLAYER_MOVE_ANIM_RELOAD_9)) ||
        ((weapon_slot == PLAYER_MOVE_WEAPON_RELOAD_SEVEN) &&
         (pose->anim_id_cc == PLAYER_MOVE_ANIM_RELOAD_7))) {
        next_event = PLAYER_MOVE_EVT_ALT_ACTION;
    } else {
        next_event = PLAYER_MOVE_EVT_IDLE;
    }

    WorldEvt_Update_0016(actor_raw, pose_raw, next_event);
}

void PlayerMove_Update_0088(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;
    const PlayerMoveState *pose = pose_raw;
    const PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    s32 item_count;
    s32 sector_id;
    s32 sector_clear;

    if (pose->anim_done_flag == 0) {
        return;
    }

    item_count = (s32)(uintptr_t)CoreCmd_Stub_0101(gWorldState_0099);
    sector_id = sub_actor->sector_10;

    if (ActorFx_Update_0051(sector_id) == NULL) {
        sector_clear = 1;
    } else {
        sector_clear = (ActorFx_Update_0020(
                            sector_id,
                            (s32)(uintptr_t)ActorFx_Update_0051,
                            (s32)(uintptr_t)PlayerMove_Update_0116
                        ) == 0);
    }

    if ((sector_clear != 0) && (item_count < PLAYER_MOVE_CLOCK_ITEM_LIMIT)) {
        s32 spawn_sector = sub_actor->sector_10;

        Anim_Update_0033(
            &gPlayerState_0106,
            0,
            PLAYER_MOVE_DECAL_ANIM_ID,
            0.0f,
            0,
            0,
            PlayerMove_F32ToBits(sub_actor->pos_04.x),
            PlayerMove_F32ToBits(sub_actor->pos_04.y),
            PlayerMove_F32ToBits(sub_actor->pos_04.z),
            spawn_sector,
            0.0f
        );
        CoreCmd_Get_0100(gWorldState_0099, spawn_sector);
        SwarmActor_DispatchEffectSecondary(
            actor->sector_10,
            PLAYER_MOVE_EFFECT_FLAGS_4000,
            (u32)(uintptr_t)actor_raw
        );

        if (CoreCmd_Stub_0098(gWorldState_0099) == NULL) {
            if ((gActorState_0077 == PLAYER_MOVE_STAGE_ID_CEB) ||
                (gActorState_0077 == PLAYER_MOVE_STAGE_ID_106E)) {
                CoreCmd_Get_0097(gWorldState_0099, PLAYER_MOVE_CLOCK_TIMER_SECS);
            }
        }
    }

    WorldEvt_Update_0016(actor_raw, pose_raw, PLAYER_MOVE_EVT_IDLE);
}

void PlayerMove_Update_0089(void) {
    /*
     * Assembly is a direct forwarding call to WorldEvt_Update_0016($a0, $a1, $a2);
     * game_api.h declares (void) with no direct callers in the binary.
     */
    WorldEvt_Update_0016(NULL, NULL, 0U);
}

void PlayerMove_Update_0090(void *actor_raw, void *pose_raw) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *pose = pose_raw;
    PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    void *scene_raw = gSceneRegistry;
    const PlayerMoveS32Slot *scene_mode = scene_raw;
    void *item_table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = item_table_raw;
    s16 next_weapon = sub_actor->equipped_weapon_71c;

    if ((sub_actor->weapon_slot_5c0 != next_weapon) ||
        (scene_mode->value != PLAYER_MOVE_SCENE_MODE_KEEP)) {
        sub_actor->weapon_slot_5c0 = next_weapon;
        pose->slot_2c = item_table[next_weapon]->slot_40;
        pose->slot_138 = 0;
        pose->slot_11c = 0;
        pose->timer_128 = 0.0f;
        pose->slot_118 = item_table[sub_actor->weapon_slot_5c0]->slot_44;

        if ((u32)(s32)next_weapon < PLAYER_MOVE_SLOT_PAIR_LIMIT) {
            PlayerMove_Update_0104(actor_raw);
        }
    }
}

void PlayerMove_Update_0091(void *actor_raw) {
    PlayerMoveActor *actor = actor_raw;
    const PlayerMoveSubActor *sub_actor = actor->sub_actor_1bc;
    void *item_table_raw = kRenderTable_0017;
    const PlayerMoveItemDesc *const *item_table = item_table_raw;
    const PlayerMoveItemDesc *item_desc = item_table[sub_actor->weapon_slot_5c0];
    Vec3f view_offset = item_desc->view_offset_24;
    Vec3f scaled_vec;
    Vec3f cam_pos;
    Matrix4f cam_rot_mtx;
    Matrix4f weapon_mtx;

    Math_Calc_0008(&scaled_vec, &actor->scale_40, PLAYER_MOVE_VIEW_SCALE_FACTOR);
    Math_Calc_0028(
        &weapon_mtx,
        PlayerMove_F32ToBits(scaled_vec.x),
        PlayerMove_F32ToBits(scaled_vec.y),
        PlayerMove_F32ToBits(scaled_vec.z)
    );
    Math_Calc_0008(&view_offset, &view_offset, PLAYER_MOVE_VIEW_OFFSET_SCALE);
    Math_Calc_0033(&sub_actor->cam_transform_574->transform_150, &cam_pos);
    Math_Calc_0054(&sub_actor->cam_transform_574->orient_130, &cam_rot_mtx);
    Math_Calc_0036(&weapon_mtx, view_offset.x, view_offset.y, view_offset.z);
    Math_Calc_0048(&weapon_mtx);
    CoreCtx_Calc_0023(&actor->world_mtx_64, &weapon_mtx, &cam_rot_mtx);
    Math_Calc_0036(&actor->world_mtx_64, cam_pos.x, cam_pos.y, cam_pos.z);
}

void PlayerMove_Update_0092(void *actor_raw, void *unused_pose, s32 state_arg) {
    const PlayerMoveActor *actor = actor_raw;

    (void)unused_pose;
    ActorState_Update_0008(actor->sub_actor_1bc, state_arg);
}

s32 PlayerMove_Get_0093(u32 weapon_id) {
    if ((weapon_id >= PLAYER_MOVE_SLOT_RANGE_MIN) && (weapon_id < PLAYER_MOVE_SLOT_RANGE_MAX)) {
        return 1;
    }

    return 0;
}

s32 PlayerMove_Stub_0094(u32 weapon_id) {
    return (s32)(weapon_id < PLAYER_MOVE_SLOT_PAIR_LIMIT);
}

s32 PlayerMove_Update_0095(s32 owner_addr, s32 entity_addr, s32 slot_type) {
    void *slots_raw = gPlayerState_0103;
    PlayerMoveTrackedSlot *slots = slots_raw;
    PlayerMoveTrackedEntity *owner = (PlayerMoveTrackedEntity *)(uintptr_t)(u32)owner_addr;
    u16 slot_index = (u16)ActorSlot_Get_0033(gRenderState_0108, owner);
    PlayerMoveTrackedSlot *slot = &slots[slot_index];

    if (slot->active_00 != 0U) {
        return 0;
    }

    slot->active_00 = (u16)slot_type;
    slot->entity_18 = (PlayerMoveTrackedEntity *)(uintptr_t)(u32)entity_addr;
    slot->timer_14 = PLAYER_MOVE_TRACKED_INIT_TIMER;
    return (s32)(uintptr_t)slot;
}

void *PlayerMove_Update_0096(s32 target_pos_addr, s32 slot_type) {
    void *slots_raw = gPlayerState_0103;
    PlayerMoveTrackedSlot *slots = slots_raw;
    Vec3f *target_pos = (Vec3f *)(uintptr_t)(u32)target_pos_addr;
    u16 target_type = (u16)slot_type;
    PlayerMoveTrackedSlot *best_slot = NULL;
    f32 max_dist_sq = PLAYER_MOVE_TRACKED_MAX_DIST_SQ;

    if (target_type != 0U) {
        u16 index;

        for (index = 0U; index < PLAYER_MOVE_TRACKED_SLOT_COUNT; index++) {
            PlayerMoveTrackedSlot *slot = &slots[index];

            if (slot->active_00 == target_type) {
                Vec3f delta;
                f32 dist_sq;

                Math_Calc_0007(&delta, &slot->entity_18->pos_04, target_pos);
                dist_sq = (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z);
                if (dist_sq < max_dist_sq) {
                    best_slot = slot;
                }
            }
        }
    }

    return best_slot;
}
