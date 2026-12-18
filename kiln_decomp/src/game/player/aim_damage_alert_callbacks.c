/* Player movement event wrappers, look-at aiming, damage handling, callback initialization, and matrix/alert updates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/aim_damage_alert_callbacks.h"

#define PLAYER_MOVE_HALF_PI              1.5707964897155762f
#define PLAYER_MOVE_LOOK_STEP            0.25f
#define PLAYER_MOVE_TILT_DECAY_RAD       0.0872664749622345f
#define PLAYER_MOVE_HEIGHT_THRESH        102.39999389648438f
#define PLAYER_MOVE_POS_CLAMP            20000.0f
#define PLAYER_MOVE_ALERT_TIMEOUT_BASE   60.0f
#define PLAYER_MOVE_ALERT_TIMEOUT_LOW_HP 150.0f
#define PLAYER_MOVE_IDLE_RESET_TIME      30.0f
#define PLAYER_MOVE_IDLE_MAX_TIME        75.0f
#define PLAYER_MOVE_INIT_IDLE_MIN        60.0f
#define PLAYER_MOVE_INIT_IDLE_MAX        120.0f
#define PLAYER_MOVE_ALERT_TRIGGER_THRESH 30.0f

static s32 PlayerMove_F32ToBits(f32 value) {
    union {
        f32 f;
        s32 i;
    } cvt;

    cvt.f = value;
    return cvt.i;
}

static void *PlayerMove_AddrToHandle(u32 addr) {
    union {
        uintptr_t raw;
        void *handle;
    } cvt;

    cvt.raw = (uintptr_t)addr;
    return cvt.handle;
}

static u32 PlayerMove_HandleToAddr(const void *handle) {
    union {
        uintptr_t raw;
        const void *handle;
    } cvt;

    cvt.handle = handle;
    return (u32)cvt.raw;
}

static f32 PlayerMove_ClampSymmetric(f32 value, f32 limit) {
    if (value < -limit) {
        return -limit;
    }
    if (value > limit) {
        return limit;
    }
    return value;
}

static s32 PlayerMove_SubModeMaskActive(u16 mask, s8 sub_mode) {
    if (sub_mode == 0) {
        return (mask & 0x001FU) != 0U;
    }
    if (sub_mode == 1) {
        return (mask & 0x03E0U) != 0U;
    }
    if (sub_mode == 2) {
        return (mask & 0x7C00U) != 0U;
    }
    return 0;
}

void PlayerMove_Update_0193(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0076, (s32)actor->desc->event_mask_88);
}

void *PlayerMove_Update_0194(void *actor_raw) {
    void *input_raw = gPlayerState_0105;
    const PlayerMoveInputState *input = input_raw;
    const PlayerMoveActor *actor = actor_raw;
    s32 result;

    if (input->slot_00 != 0U) {
        result = (s32)WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0079, (s32)input->slot_00);
    } else if (input->slot_06 != 0U) {
        result = (s32)WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0079, (s32)input->slot_06) + 0x64;
    } else if (input->slot_0c == 0U) {
        result = (s32)WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0006, (s32)actor->desc->event_mask_86);
    } else {
        result = (s32)WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0079, (s32)input->slot_0c) + 0xC8;
    }

    return PlayerMove_AddrToHandle((u32)result);
}

void PlayerMove_Update_0195(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0077, (s32)actor->desc->event_mask_88);
}

void PlayerMove_Update_0196(void *actor_raw) {
    const PlayerMoveActor *actor = actor_raw;

    WorldEvt_Update_0030(actor_raw, NULL, kPlayerTable_0078, (s32)actor->desc->event_mask_88);
}

void PlayerMove_Update_0197(void *actor_raw, void *state_raw, f32 pitch_offset) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *state = state_raw;
    s32 info_handle_addr = Boot_Update_0003(
        0,
        actor->anim_rom_addr_b0,
        actor->anim_rom_size_bc,
        0,
        0,
        0,
        "anim object info",
        1
    );

    if (info_handle_addr != 0) {
        SwarmOffsetTable **info_handle = PlayerMove_AddrToHandle((u32)info_handle_addr);
        const PlayerMoveAnimInfo *anim_info = SwarmOffsetTable_GetEntry(*info_handle, 0);

        if ((anim_info->joint_b_19 != -1) && (anim_info->joint_a_18 != -1) && (anim_info->joint_count_1a != 0)) {
            f32 joint_scale = (f32)anim_info->joint_count_1a;
            f32 target_yaw = 0.0f;
            f32 target_pitch = 0.0f;
            f32 blended_angle;

            if (((state->flags_3c & 0x2U) != 0U) &&
                (state->health_04 != 0) &&
                ((state->target_entity_84 != NULL) || (state->state_34 == 0x0C))) {
                Vec3f self_eye;
                Vec3f target_eye;
                Vec3f eye_delta;
                f32 self_height;

                self_eye.x = actor->pos.f.x;
                self_height = AnimPose_Dispatch_0119(actor_raw);
                self_eye.y = (f32)((f64)actor->pos.f.y + ((f64)self_height * 0.9) + (f64)actor->height_offset_60);
                self_eye.z = actor->pos.f.z;

                if (state->state_34 == 0x0C) {
                    void *alert_origin_raw = kPlayerTable_0080;
                    const Vec3f *alert_origin = alert_origin_raw;

                    target_eye = *alert_origin;
                } else {
                    PlayerMoveActor *target = state->target_entity_84;
                    f32 target_height;

                    target_eye.x = target->pos.f.x;
                    target_height = AnimPose_Dispatch_0119(target);
                    target_eye.y = (f32)((f64)target->pos.f.y + ((f64)target_height * 0.9) + (f64)target->height_offset_60);
                    target_eye.z = target->pos.f.z;
                }

                target_yaw = -WorldEvt_Update_0039(actor_raw, target_eye.x, target_eye.y, target_eye.z);
                target_yaw = PlayerMove_ClampSymmetric(target_yaw, PLAYER_MOVE_HALF_PI);

                Math_Calc_0007(&eye_delta, &target_eye, &self_eye);
                target_pitch = Math_Update_0017(&eye_delta);
                target_pitch = PlayerMove_ClampSymmetric(target_pitch, PLAYER_MOVE_HALF_PI);
            }

            blended_angle = state->look_yaw_24 * joint_scale;
            Math_Calc_0063(&blended_angle, target_yaw, PLAYER_MOVE_LOOK_STEP);
            state->look_yaw_24 = blended_angle / joint_scale;

            blended_angle = state->look_pitch_28 * joint_scale;
            Math_Calc_0063(&blended_angle, target_pitch + pitch_offset, PLAYER_MOVE_LOOK_STEP);
            state->look_pitch_28 = blended_angle / joint_scale;
        }

        Boot_Update_0015(0, info_handle);
    }
}

void PlayerMove_Update_0198(void *actor_raw, void *state_raw, void *hit_raw) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *state = state_raw;
    PlayerMoveHitInfo *hit = hit_raw;
    const PlayerMoveDesc *desc = actor->desc;
    PlayerMoveSourceEntity *hit_source;
    PlayerMoveActor *attacker = NULL;
    s8 sub_mode = state->sub_mode_143;
    s32 should_apply_knockback = 0;
    f32 sound_scale = 1.0f;
    s32 prev_health;
    s32 new_health;
    s32 is_dead;
    s32 just_died;

    if (state->state_34 == 0x3E) {
        PlayerWep_Update_0089(actor_raw, state_raw);
        return;
    }

    hit_source = hit->source_00;
    if (hit_source != NULL) {
        if (hit_source->entity_type_00 == 1U) {
            void *source_as_actor = hit_source;

            attacker = source_as_actor;
        } else if (hit_source->entity_type_00 == 2U) {
            PlayerMoveActor *owner = hit_source->owner_114;

            if ((owner != NULL) && (owner->entity_type_00 == 1U)) {
                attacker = owner;
            }
        }

        if ((desc->kind_id != 1U) ||
            (actor->body.extra.slot_bytes_290[(s32)actor->body.extra.slot_idx_293] != 2)) {
            if ((attacker != NULL) && ((attacker->status_flags & 0x00300000U) != 0U)) {
                s32 attacker_group = attacker->body.extra.group_id_1bc;

                if (actor->body.extra.group_id_1d4 != attacker_group) {
                    WorldEvt_Stub_0035(state_raw, attacker_group, PlayerMove_F32ToBits(PLAYER_MOVE_ALERT_TIMEOUT_BASE));
                    state->state_flags &= ~0x40000000U;
                }
            }

            state->alert_state_37 = 1;
            state->alert_timer_44 = PLAYER_MOVE_ALERT_TIMEOUT_BASE;

            if ((attacker != NULL) && (AnimPose_Get_0132(actor_raw) != NULL)) {
                if (attacker->desc->kind_id != 1U) {
                    state->state_flags &= ~(0x20000000U | 0x40000000U);
                } else if (state->health_04 < ((state->max_health_08 * 2) / 3)) {
                    state->target_entity_84 = attacker;
                    state->secondary_target_8c = attacker;
                    state->state_flags |= (0x20000000U | 0x40000000U);
                }
            }
        }
    } else {
        PlayerWep_Update_0006((s32)PlayerMove_HandleToAddr(actor_raw), state_raw, kPlayerTable_0080, 3);
    }

    prev_health = state->health_04;
    new_health = prev_health - hit->damage_04;
    if (new_health < 0) {
        new_health = 0;
    }
    state->health_04 = new_health;

    is_dead = (new_health == 0);
    just_died = (is_dead != 0) && ((u32)prev_health > 0U);

    if ((prev_health != 0) || ((state->state_34 != 0x3D) && (state->anim_done_flag == 0))) {
        u16 sound_id = desc->hit_sound_id_52;

        if ((sound_id != 0U) && (state->sound_cooldown_d3 >= 0x0B)) {
            void *world_flags_raw = gWorldState_0093;
            const PlayerMoveWordSlot *world_flags = world_flags_raw;

            if ((world_flags->value & 0x80U) != 0U) {
                sound_scale = 2.5f;
            }
            Hud_Update_0113(
                (s16)sound_id,
                actor->pos.raw[0],
                actor->pos.raw[1],
                actor->pos.raw[2],
                0,
                -1,
                sound_scale
            );
            state->sound_cooldown_d3 = 0;
        }
    }

    {
        u8 prev_accum = state->damage_accum_d0;

        if (((s32)prev_accum + hit->damage_04) < 0xFF) {
            state->damage_accum_d0 = 0xFFU;
        } else {
            state->damage_accum_d0 = (u8)(prev_accum + (u8)hit->damage_04);
        }
    }

    if (((hit->flags_0c & 0x00400000U) != 0U) && ((Math_Update_0056() % 1000) < 500)) {
        hit->flags_0c = 0x00800000U;
    }

    if (gRenderState_0112 == 0U) {
        if (hit->flags_0c == 0x00800000U) {
            hit->flags_0c = 0x00400000U;
        } else if (hit->flags_0c == 0x00200000U) {
            hit->flags_0c = 0x00100000U;
        }
    }

    state->state_flags = (state->state_flags & 0xFC0FFFFFU) | hit->flags_0c;

    if (just_died != 0) {
        PlayerMoveActor *partner;
        u8 death_evt = 0x37U;

        WorldEvt_Update_0050(actor_raw, state_raw);
        partner = PlayerWep_Stub_0003(actor_raw, state_raw);
        if (partner != NULL) {
            void *partner_pose = partner->body.inline_pose;

            WorldEvt_Update_0016(partner, partner_pose, 2U);
            PlayerWep_Update_0004(actor_raw, state_raw, 0);
            PlayerWep_Stub_0167(partner, partner_pose, NULL);
        }

        if ((hit->flags_0c & 0x00100000U) != 0U) {
            death_evt = 0x35U;
        }
        if ((death_evt == 0x35U) && ((hit->flags_0c & 0x00400000U) != 0U)) {
            should_apply_knockback = 1;
        }
        WorldEvt_Update_0016(actor_raw, state_raw, death_evt);
    } else if (is_dead != 0) {
        WorldEvt_Update_0050(actor_raw, state_raw);
    } else {
        const PlayerMoveHitZone *zone;

        if (((desc->flags_14 & 0x4000U) != 0U) &&
            (state->health_04 < ((state->max_health_08 * (s32)desc->low_health_pct_4e) / 100))) {
            WorldEvt_Update_0016(actor_raw, state_raw, 6U);
            state->alert_state_37 = 2;
            state->alert_timer_44 = PLAYER_MOVE_ALERT_TIMEOUT_LOW_HP;
        }

        zone = hit->zone_10;
        if ((zone != NULL) && ((u32)((u8)state->state_34 - 0x1DU) >= 7U)) {
            u8 zone_flags = zone->flags_65;

            if ((zone_flags & 0x03U) == 2U) {
                if ((zone_flags & 0x04U) == 0U) {
                    if (PlayerMove_SubModeMaskActive(desc->reaction_mask_a6, sub_mode) != 0) {
                        WorldEvt_Update_0016(actor_raw, state_raw, 0x25U);
                        return;
                    }
                } else {
                    if (PlayerMove_SubModeMaskActive(desc->reaction_mask_a8, sub_mode) != 0) {
                        WorldEvt_Update_0016(actor_raw, state_raw, 0x26U);
                        return;
                    }
                }
            }
        }

        if ((state->anim_done_flag != 0) && ((u32)((u8)state->state_34 - 0x11U) < 2U)) {
            WorldEvt_Update_0016(actor_raw, state_raw, 4U);
        } else if ((state->state_34 != 0x34) &&
                   ((hit->flags_0c & 0x00C00000U) != 0U) &&
                   ((desc->flags_14 & 0x20000U) != 0U)) {
            WorldEvt_Update_0016(actor_raw, state_raw, 0x34U);
            should_apply_knockback = 1;
        }
    }

    if ((should_apply_knockback != 0) && (hit_source != NULL) && (hit->knockback_range_08 > 0.0f)) {
        Vec3f delta;
        Vec3f actor_pos = actor->pos.f;
        Vec3f source_pos = hit_source->pos.f;

        Math_Calc_0007(&delta, &actor_pos, &source_pos);
        if (sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z)) < hit->knockback_range_08) {
            Math_Update_0005(&delta);
        }
    }
}

s32 PlayerMove_Dispatch_0199(s32 actor_addr, s32 state_addr) {
    PlayerMoveActor *actor = PlayerMove_AddrToHandle((u32)actor_addr);
    PlayerMoveState *state = PlayerMove_AddrToHandle((u32)state_addr);
    const PlayerMoveDesc *desc = actor->desc;

    actor->status_flags |= (0x02000000U | 0x04000000U);
    if (gActorFreezeFlag != 1U) {
        actor->status_flags |= 0x10000000U;
    }

    switch (actor->actor_type_c4) {
        case 0xCBU:
        case 0xD5U:
        case 0xD6U:
        case 0xDFU:
        case 0xF3U:
            return 0;
        default:
            break;
    }

    state->table_2c = kPlayerTable_0084;
    state->update_fn_100 = PlayerMove_Update_0203;
    state->matrix_fn_114 = PlayerMove_Update_0200;

    switch (actor->actor_type_c4) {
        case 0xCCU:
        case 0xD9U:
            state->post_update_fn_104 = AnimPose_Update_0087;
            break;
        case 0x98U:
            state->post_update_fn_104 = AnimPose_Update_0093;
            break;
        case 0xCDU:
            state->post_update_fn_104 = MissionCore_Update_0001;
            break;
        default:
            state->post_update_fn_104 = PlayerWep_Update_0090;
            break;
    }

    state->action_fn_110 = PlayerMove_Update_0204;
    state->cleanup_fn_10c = PlayerWep_Update_0039;
    state->hit_fn_108 = PlayerMove_Update_0198;
    state->pitch_11c = 0.0f;
    state->roll_120 = 0.0f;
    state->partner_actor_124 = NULL;
    state->slot_128 = 0;
    state->scale_12c = 1.0f;
    state->slot_130 = 0;
    state->slot_134 = 0;
    state->slot_138 = 0;
    state->idle_timer_13c = Math_Update_0064(PLAYER_MOVE_INIT_IDLE_MIN, PLAYER_MOVE_INIT_IDLE_MAX);
    state->timer_144 = 0.0f;
    /* Original binary writes 150.0f then immediately zeroes timer_148. */
    state->timer_148 = 0.0f;

    state->submode_avail_140[0] = (s8)desc->submode_cfg_70[0];
    state->submode_avail_140[1] = (s8)desc->submode_cfg_70[1];
    state->submode_avail_140[2] = (s8)desc->submode_cfg_70[2];

    if (state->submode_avail_140[0] != 0) {
        state->sub_mode_143 = 0;
    } else if (state->submode_avail_140[1] != 0) {
        state->sub_mode_143 = 1;
    } else if (state->submode_avail_140[2] != 0) {
        state->sub_mode_143 = 2;
    } else {
        state->sub_mode_143 = 0;
    }

    state->keyframe_fn_118 = PlayerWep_Update_0005;

    if (((actor->status_flags & 0x00080000U) == 0U) && ((desc->flags_14 & 0x1000U) != 0U)) {
        actor->status_flags &= ~(0x2000U | 0x0100U);
    }
    if ((desc->flags_14 & 0x00080000U) == 0U) {
        actor->status_flags |= 0x01000000U;
    }

    return 0;
}

void PlayerMove_Update_0200(void *actor_raw, void *state_raw) {
    PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *state = state_raw;
    void *world_flags_raw = gWorldState_0093;
    const PlayerMoveWordSlot *world_flags = world_flags_raw;
    Matrix4f tilt_mtx;
    Matrix4f orient_mtx;
    Quat4f yaw_quat;
    Quat4f combined_quat;
    f32 half_yaw;
    f32 sin_half;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;

    if (state->health_04 == 0) {
        state->pitch_11c = Math_Calc_0061(state->pitch_11c, PLAYER_MOVE_TILT_DECAY_RAD);
        state->roll_120 = Math_Calc_0061(state->roll_120, PLAYER_MOVE_TILT_DECAY_RAD);
    }

    Math_Update_0041(&tilt_mtx, PlayerMove_F32ToBits(state->roll_120));
    Math_Update_0043(&tilt_mtx, PlayerMove_F32ToBits(state->pitch_11c));

    half_yaw = actor->yaw_5c * 0.5f;
    sin_half = sinf(half_yaw);
    yaw_quat.x = 0.0f;
    yaw_quat.y = sin_half;
    yaw_quat.z = 0.0f;
    gMathFloat_0003 = sin_half;
    yaw_quat.w = cosf(half_yaw);

    Math_Calc_0052(&combined_quat, &yaw_quat, &actor->orient_quat_4c);
    Math_Calc_0054(&combined_quat, &orient_mtx);
    CoreCtx_Calc_0023(&actor->world_mtx_64, &tilt_mtx, &orient_mtx);

    if ((world_flags->value & 0x80U) != 0U) {
        scale_x = (f32)((f64)actor->scale_40.x * 0.5);
        scale_y = (f32)((f64)actor->scale_40.y * 0.5);
        scale_z = (f32)((f64)actor->scale_40.z * 0.5);
    } else {
        scale_x = actor->scale_40.x;
        scale_y = actor->scale_40.y;
        scale_z = actor->scale_40.z;
    }

    Math_Calc_0037(&actor->world_mtx_64, scale_x, scale_y, scale_z);
    Math_Update_0016(&actor->pos.f, PLAYER_MOVE_POS_CLAMP);
    Math_Calc_0036(&actor->world_mtx_64, actor->pos.f.x, actor->pos.f.y, actor->pos.f.z);
    Math_Calc_0048(&actor->world_mtx_64);
}

void PlayerMove_Update_0201(void *actor_raw, void *state_raw, void *target_raw) {
    const PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *state = state_raw;
    const PlayerMoveActor *target = target_raw;
    s8 sub_mode = state->sub_mode_143;

    if (((state->flags_3c & 0x10000U) != 0U) || ((actor->status_flags & 0x400U) == 0U)) {
        f32 height_val = target->height_offset_60;
        f32 abs_height = (height_val < 0.0f) ? -height_val : height_val;

        if (abs_height > PLAYER_MOVE_HEIGHT_THRESH) {
            state->idle_timer_13c = PLAYER_MOVE_IDLE_RESET_TIME;
            if ((state->submode_avail_140[1] != 0) && (sub_mode == 0)) {
                WorldEvt_Update_0016(actor_raw, state_raw, 0x27U);
            }
        } else {
            void *timing_raw = kCameraTable_0008;
            const PlayerMoveFrameTiming *timing = timing_raw;
            f32 next_timer = state->idle_timer_13c - timing->frame_step;

            if (next_timer < 0.0f) {
                next_timer = 0.0f;
            }
            state->idle_timer_13c = next_timer;

            if ((state->health_04 != 0) && (state->state_34 == 4) && (state->idle_timer_13c == 0.0f)) {
                state->idle_timer_13c = Math_Update_0064(PLAYER_MOVE_IDLE_RESET_TIME, PLAYER_MOVE_IDLE_MAX_TIME);
                if (sub_mode == 0) {
                    if (state->submode_avail_140[1] != 0) {
                        WorldEvt_Update_0016(actor_raw, state_raw, 0x27U);
                    }
                } else if ((sub_mode == 1) &&
                           (state->submode_avail_140[0] != 0) &&
                           (RenderMesh_Update_0021(actor_raw, 0x44C, -1) != -1)) {
                    WorldEvt_Update_0016(actor_raw, state_raw, 0x29U);
                }
            }
        }
    }
}

void PlayerMove_Update_0202(void *actor_raw, void *state_raw) {
    PlayerMoveActor *actor = actor_raw;
    PlayerMoveState *state = state_raw;
    void *timing_raw = kCameraTable_0008;
    const PlayerMoveFrameTiming *timing = timing_raw;
    s8 alert_state;

    if ((state->health_04 == 0) || (state->state_34 == 0)) {
        return;
    }

    actor->vel_30.x = 0.0f;
    actor->vel_30.y = 0.0f;
    actor->vel_30.z = 0.0f;
    actor->flags_2a4 |= 0x2U;

    alert_state = state->alert_state_37;
    if ((alert_state <= 0) || (alert_state >= 3)) {
        f32 alert_timer = state->alert_timer_44;

        if (alert_timer > PLAYER_MOVE_ALERT_TRIGGER_THRESH) {
            void *dst_origin_raw = kPlayerTable_0080;
            void *src_origin_raw = kPlayerTable_0083;
            Vec3f *dst_origin = dst_origin_raw;
            const Vec3f *src_origin = src_origin_raw;
            s32 can_alert = 0;

            if ((state->state_34 != 0x21) && (state->state_34 != 0x3E)) {
                can_alert = PlayerMove_SubModeMaskActive(actor->desc->alert_mode_mask_a2, state->sub_mode_143);
            }
            if (can_alert != 0) {
                WorldEvt_Update_0016(actor_raw, state_raw, 0x0CU);
            }

            *dst_origin = *src_origin;
            state->alert_state_37 = 1;
        } else if (alert_timer > 0.0f) {
            f32 next_timer = alert_timer - timing->frame_step;

            if (next_timer < 0.0f) {
                next_timer = 0.0f;
            }
            state->alert_timer_44 = next_timer;
        }

        state->slot_130 = 0;
        return;
    }

    state->alert_timer_44 -= timing->frame_step;
    if (state->alert_timer_44 <= 0.0f) {
        state->alert_timer_44 = 0.0f;
        state->alert_state_37 = 0;
        if (state->patrol_active_98 != 0) {
            state->patrol_node_9a = (s16)Anim_Update_0005(
                gSceneRegistry,
                (s32)state->patrol_group_99,
                &actor->pos.f
            );
        }
    }
}
