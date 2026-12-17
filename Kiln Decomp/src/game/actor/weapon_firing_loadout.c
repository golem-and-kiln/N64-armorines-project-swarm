/* Player weapon firing and ammo consumption, loadout initialization, spawn selection, damage/death handling, mesh rendering, and auto-aim target filtering. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/weapon_firing_loadout.h"

static s32 ActorState_FloatBits(f32 value) {
    s32 bits = 0;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void *ActorState_AddrToPtr(u32 addr) {
    ActorStateOpaqueView *view = (ActorStateOpaqueView *)(uintptr_t)addr;

    return view;
}

static u32 ActorState_ReadTextAddr(u32 slot_addr) {
    const ActorStateTextPtrSlot *slot = (const ActorStateTextPtrSlot *)(uintptr_t)slot_addr;

    return slot->text_addr;
}

static void ActorState_EmitRdpCmd(u32 w0, u32 w1) {
    ActorStateRdpCommand *dl_cmd = (ActorStateRdpCommand *)(uintptr_t)gBootState_0044;

    gBootState_0044 += (u32)sizeof(ActorStateRdpCommand);
    dl_cmd->w0 = w0;
    dl_cmd->w1 = w1;
}

static s16 ActorState_ResolveSpecialAmmoCost(s32 action_id, s16 base_cost) {
    switch (action_id) {
        case 0x08:
        case 0x09:
        case 0x0A:
        case 0x0B:
        case 0x0C:
        case 0x3E7:
            return 1;
        case 0xA4:
        case 0xA6:
        case 0xA8:
        case 0x3E6:
            return 2;
        case 0xA2:
        case 0xAA:
            return 3;
        case 0xA7:
        case 0x3E5:
            return 4;
        case 0xA9:
            return 5;
        case 0xA5:
        case 0xAB:
            return 6;
        case 0xA3:
            return 10;
        default:
            return base_cost;
    }
}

void ActorState_Update_0008(void *actor_raw, s32 action_id) {
    ActorStateEntity *actor = actor_raw;
    const ActorCameraState *camera = actor->camera_574;
    void *weapon_table_raw = kRenderTable_0017;
    const ActorWeaponDesc *const *weapon_table = weapon_table_raw;
    void *session_raw = gWorldState_0093;
    const ActorWorldSessionState *session = session_raw;
    Quat4f aim_quat;
    Vec3f origin_pos;
    Vec3f velocity;
    const ActorAmmoDesc *ammo_desc;
    void *lock_target = NULL;
    s32 spawn_flags;
    s16 weapon_id;

    if ((u16)actor->state_id_610 < 2U) {
        return;
    }

    aim_quat = actor->aim_quat_788;
    weapon_id = actor->weapon_id_5c0;
    ammo_desc = weapon_table[weapon_id]->ammo_desc_20;

    if ((ammo_desc != NULL) && (ActorState_Get_0007(weapon_id, action_id) != 0)) {
        s16 *ammo_slot = &actor->ammo_counts_590[ammo_desc->ammo_slot_00];

        if ((session->flags_00 & ACTOR_STATE_WORLD_FLAG_INF_AMMO) == 0U) {
            s16 cur_weapon = actor->weapon_id_5c0;

            if ((cur_weapon >= 0x0E) && (cur_weapon < 0x10)) {
                u8 energy_cost = ammo_desc->cost_06.bytes[1];

                if (actor->energy_564 < energy_cost) {
                    return;
                }
                actor->energy_564 = (u8)(actor->energy_564 - energy_cost);
            } else {
                s16 ammo_cost = ammo_desc->cost_06.cost_s16;
                s16 remaining;

                if (PlayerMove_Get_0093((u32)(s32)cur_weapon) != 0) {
                    ammo_cost = ActorState_ResolveSpecialAmmoCost(action_id, ammo_cost);
                }

                remaining = (s16)(*ammo_slot - ammo_cost);
                if (remaining < 0) {
                    remaining = 0;
                }
                *ammo_slot = remaining;
            }
        }

        if (PlayerMove_Get_0093((u32)(s32)actor->weapon_id_5c0) == 0) {
            action_id = (s32)ammo_desc->action_id_04;
        }

        switch (actor->anim_state_7fc) {
            case 0x01:
                actor->anim_state_7fc = 0x1130;
                break;
            case 0x3C:
                actor->anim_state_7fc = 0x1135;
                break;
            case 0x46:
                actor->anim_state_7fc = 0x113F;
                break;
            case 0x14:
                actor->anim_state_7fc = 0x1144;
                break;
            case 0x1130:
            case 0x1135:
            case 0x113F:
            case 0x1144:
                if (actor->anim_timer_e4 >= ACTOR_STATE_ANIM_STEP_F) {
                    actor->anim_timer_e4 -= ACTOR_STATE_ANIM_STEP_F;
                }
                break;
            default:
                break;
        }
    }

    if (camera != NULL) {
        origin_pos = camera->view_pos_118;
    } else {
        origin_pos = actor->pos;
    }

    velocity = actor->vel_18;
    if (actor->reticle_state_734 == 2) {
        lock_target = actor->lock_target_740;
    }

    gRenderFloat_0004 = ACTOR_STATE_UNIT_F;
    if (actor->damage_boost_timer_630 > 0.0f) {
        gRenderFloat_0004 = ACTOR_STATE_BOOST_SCALE_F;
    }

    spawn_flags = ((actor->flags_150 & ACTOR_STATE_FLAG_NO_HURT_SFX) != 0U) ? 5 : 1;
    RenderDl_Dispatch_0014(&gAnimState_0040,
                           actor_raw,
                           (s32)(uintptr_t)actor_raw,
                           0,
                           (s32)(uintptr_t)lock_target,
                           action_id,
                           ActorState_FloatBits(velocity.x),
                           ActorState_FloatBits(velocity.y),
                           ActorState_FloatBits(velocity.z),
                           ActorState_FloatBits(aim_quat.x),
                           ActorState_FloatBits(aim_quat.y),
                           ActorState_FloatBits(aim_quat.z),
                           ActorState_FloatBits(aim_quat.w),
                           ActorState_FloatBits(origin_pos.x),
                           ActorState_FloatBits(origin_pos.y),
                           ActorState_FloatBits(origin_pos.z),
                           0,
                           ACTOR_STATE_NONE,
                           spawn_flags);
    gRenderFloat_0004 = ACTOR_STATE_UNIT_F;
}

void ActorState_Update_0009(void *actor_raw) {
    ActorStateEntity *actor = actor_raw;
    void *session_raw = gWorldState_0093;
    const ActorWorldSessionState *session = session_raw;
    void *weapon_table_raw = kRenderTable_0017;
    const ActorWeaponDesc *const *weapon_table = weapon_table_raw;
    s32 level_id = gActorState_0077;
    s32 idx;

    for (idx = ACTOR_STATE_AMMO_SLOT_COUNT - 1; idx >= 0; idx--) {
        actor->ammo_counts_590[idx] = 0;
    }
    for (idx = ACTOR_STATE_WEAPON_OWNED_COUNT - 1; idx >= 0; idx--) {
        actor->weapon_owned_5ae[idx] = 0U;
    }

    if (actor->character_id_578 == 1) {
        actor->weapon_owned_5ae[2] = 1U;
        actor->weapon_owned_5ae[1] = 1U;
        actor->weapon_owned_5ae[4] = 1U;
        actor->prev_weapon_id_71c = 1;
        actor->weapon_id_5c0 = 1;
        actor->ammo_counts_590[10] = 5;
        actor->ammo_counts_590[8] = (s16)ActorSlot_Get_0060(actor_raw, 8, 1);
    } else {
        actor->weapon_owned_5ae[16] = 1U;
        actor->weapon_owned_5ae[0] = 1U;
        actor->weapon_owned_5ae[3] = 1U;
        actor->prev_weapon_id_71c = 0;
        actor->weapon_id_5c0 = 0;
        actor->ammo_counts_590[4] = 5;
        actor->ammo_counts_590[9] = (s16)ActorSlot_Get_0060(actor_raw, 9, 1);
    }

    actor->ammo_counts_590[1] = (s16)ActorSlot_Get_0060(actor_raw, 1, 1);
    actor->slot_79c = 0;

    if (gActorFreezeFlag != ACTOR_STATE_MODE_MP) {
        if (session->mission_active_274 != 0) {
            s32 mission_group;

            actor->slot_587 = session->mission_info_260.bytes[3];
            actor->slot_586 = session->slot_273;
            actor->slot_565 = session->slot_26f;

            mission_group = (ActorFx_Get_0108(session->mission_info_260.id_word) / 1000) * 1000;
            switch (mission_group) {
                case 1000:
                    actor->weapon_owned_5ae[9] = 1U;
                    actor->ammo_counts_590[7] = (s16)ActorSlot_Get_0060(actor_raw, 7, 1);
                    break;
                case 2000:
                    actor->weapon_owned_5ae[7] = 1U;
                    actor->ammo_counts_590[13] = (s16)ActorSlot_Get_0060(actor_raw, 13, 1);
                    break;
                case 3000:
                    actor->weapon_owned_5ae[10] = 1U;
                    actor->ammo_counts_590[6] = (s16)ActorSlot_Get_0060(actor_raw, 6, 1);
                    break;
                case 4000:
                    actor->weapon_owned_5ae[5] = 1U;
                    actor->ammo_counts_590[14] = (s16)ActorSlot_Get_0060(actor_raw, 14, 1);
                    break;
                case 5000:
                    actor->weapon_owned_5ae[6] = 1U;
                    actor->ammo_counts_590[11] = (s16)ActorSlot_Get_0060(actor_raw, 11, 1);
                    break;
                default:
                    break;
            }
        }

        if ((ActorFx_Dispatch_0109(level_id) == 0x0D) && (actor->ammo_counts_590[5] < 2)) {
            actor->ammo_counts_590[5] = 2;
        }
    }

    actor->slot_5c2 = 0x0D;
    actor->slot_5c4 = 0x0D;
    actor->slot_5c6 = 0x0E;
    actor->weapon_owned_5ae[13] = 1U;
    actor->weapon_owned_5ae[12] = 1U;
    actor->weapon_owned_5ae[11] = 1U;

    if (gActorFreezeFlag == ACTOR_STATE_MODE_MP) {
        actor->weapon_model_42c = weapon_table[actor->prev_weapon_id_71c]->weapon_data_40;
        actor->flag_carrier_798 = 0;
        actor->weapon_param_518 = weapon_table[actor->weapon_id_5c0]->weapon_param_44;
    }
}

void ActorState_Update_0010(void *actor_raw, s32 spawn_tag, s32 spawn_arg, s32 reset_flag) {
    ActorStateEntity *actor = actor_raw;
    ActorSpawnPoint single_spawn;
    ActorSpawnPoint mp_spawns[ACTOR_STATE_MP_SPAWN_MAX];

    if (actor->target_type_7c8 != 0) {
        gActorState_0082 |= 1;
    }

    LevelLoad_Update_0067(actor_raw);
    CoreCmd_Update_0051(actor->controller_658, 0);
    gActorState_0079 = (reset_flag == 0) ? 1 : 0;

    switch (spawn_tag) {
        case 0x044C:
            actor->checkpoint_mask_5c8 |= 0x01U;
            break;
        case 0x0834:
            actor->checkpoint_mask_5c8 |= 0x02U;
            break;
        case 0x0C1C:
            actor->checkpoint_mask_5c8 |= 0x04U;
            break;
        case 0x1004:
            actor->checkpoint_mask_5c8 |= 0x08U;
            break;
        case 0x13EC:
            actor->checkpoint_mask_5c8 |= 0x10U;
            break;
        default:
            break;
    }

    switch (gActorFreezeFlag) {
        case ACTOR_STATE_MODE_MP: {
            void *list_head_raw = gAnimState_0048;
            const ActorStatePtrSlot *list_head = list_head_raw;
            s32 spawn_count = LevelLoad_Update_0031(gSceneRegistry,
                                                    ACTOR_STATE_NONE,
                                                    spawn_tag,
                                                    mp_spawns,
                                                    ACTOR_STATE_MP_SPAWN_MAX);
            s32 best_idx = ACTOR_STATE_NONE;
            f32 best_dist_sum = 0.0f;
            s32 idx;

            for (idx = 0; idx < spawn_count; idx++) {
                ActorStateEntity *peer = list_head->ptr;
                f32 dist_sum = 0.0f;

                while (peer != NULL) {
                    if (peer->camera_574 != NULL) {
                        dist_sum += Math_Update_0018(&mp_spawns[idx].pos, &peer->pos);
                    }
                    peer = peer->next_d10;
                }

                if (best_dist_sum <= dist_sum) {
                    best_dist_sum = dist_sum;
                    best_idx = idx;
                }
            }

            if (best_idx != ACTOR_STATE_NONE) {
                void *sector_ptr;

                actor->weapon_view_pos_2b4 = mp_spawns[best_idx].pos;
                actor->pos = actor->weapon_view_pos_2b4;
                actor->weapon_view_yaw_30c = mp_spawns[best_idx].yaw;
                actor->yaw_5c = mp_spawns[best_idx].yaw;
                sector_ptr = RenderSet_Update_0014(gSceneRegistry, (s32)mp_spawns[best_idx].sector_id_12);
                actor->weapon_view_sector_2c0 = sector_ptr;
                actor->sector_10 = sector_ptr;
                LevelLoad_Update_0057(actor_raw);
                return;
            }

            LevelLoad_Get_0038(gSceneRegistry, spawn_tag, spawn_arg);
            return;
        }
        case ACTOR_STATE_MODE_COOP:
            if (actor->health_57c == 0) {
                actor->lives_568 = 5;
            }
            LevelLoad_Update_0031(gSceneRegistry, ACTOR_STATE_NONE, spawn_tag, &single_spawn, 1);
            LevelLoad_Get_0038(gSceneRegistry, spawn_tag, spawn_arg);
            return;
        default:
            LevelLoad_Update_0031(gSceneRegistry, ACTOR_STATE_NONE, spawn_tag, &single_spawn, 1);
            LevelLoad_Get_0038(gSceneRegistry, spawn_tag, spawn_arg);
            return;
    }
}

void ActorState_Update_0011(void *actor_raw, s32 attacker_param, s32 damage_flags, s32 forced_state) {
    ActorStateEntity *actor = actor_raw;
    const SwarmActorInstance *attacker = ActorState_AddrToPtr((u32)attacker_param);
    s32 next_state;

    CoreCmd_Update_0051(actor->controller_658, 0);
    ActorState_Update_0033(actor_raw, attacker_param);
    SwarmActor_DispatchEffectPrimary(attacker, 1U, (u32)attacker_param);
    LevelLoad_Update_0067(actor_raw);

    if (gActorFreezeFlag == ACTOR_STATE_MODE_MP) {
        actor->slot_c90 = 0;
        actor->flags_e0 &= ACTOR_STATE_FLAG_CLEAR_ON_MP_DEATH;
        if (actor->profile_570->special_role_40 == 1U) {
            Hud_Update_0114(0);
        }
        next_state = 0x1A;
    } else if (forced_state != ACTOR_STATE_NONE) {
        next_state = forced_state;
    } else if (actor->target_type_7c8 == 1) {
        next_state = 0x19;
    } else if (actor->slot_6cc == 2) {
        next_state = 0x15;
    } else {
        switch (actor->state_id_610) {
            case 0x0E:
                next_state = 0x18;
                break;
            case 0x08:
            case 0x09:
            case 0x0A:
            case 0x0B:
                next_state = 0x16;
                break;
            default:
                if ((damage_flags & ACTOR_STATE_DMG_FLAG_HEAVY) != 0) {
                    next_state = 0x16;
                } else if ((damage_flags & ACTOR_STATE_DMG_FLAG_ALT) != 0) {
                    next_state = 0x14;
                } else {
                    next_state = 0x13;
                }
                break;
        }
    }

    SwarmActor_SetState(actor_raw, attacker_param, next_state);
}

void ActorState_Update_0012(void *actor_raw, void *attacker_raw, s32 damage_amount, s32 damage_flags, s32 death_state) {
    ActorStateEntity *actor = actor_raw;
    const ActorSceneTarget *attacker = attacker_raw;
    void *session_raw = gWorldState_0093;
    ActorWorldSessionState *session = session_raw;
    s32 prev_health;
    s32 cur_health;
    s32 was_already_dead;
    s32 new_health;
    s32 is_dead;
    s32 flash_intensity;
    s32 flash_duration;

    if ((SwarmContext_GetActiveMode() != 0U) || (actor->weapon_id_5c0 == 0x10)) {
        return;
    }

    if ((actor->target_type_7c8 > 0) && (actor->target_type_7c8 < 3) && (actor->target_7c4->health_154 != 0)) {
        ActorMountedTarget *mounted = actor->target_7c4;
        ActorDamagePacket packet;

        packet.attacker_00 = 0U;
        packet.damage_04 = damage_amount;
        packet.extra_param_08 = 0U;
        packet.flags_0c = damage_flags;
        AnimPose_Update_0058(mounted, &mounted->substate_150, &packet);
        return;
    }

    prev_health = actor->health_57c;
    if ((ActorSlot_Get_0091(actor_raw) != 0) || (gRenderState_0106 != 0)) {
        return;
    }
    if (((session->flags_00 & ACTOR_STATE_WORLD_FLAG_SECTOR_GATE) != 0U) &&
        (death_state != 0x17) &&
        (ActorFx_Update_0056((s32)(uintptr_t)actor->sector_10) == NULL)) {
        return;
    }
    if ((u16)actor->state_id_610 < 2U) {
        return;
    }

    if (gActorFreezeFlag == ACTOR_STATE_MODE_MP) {
        u8 armor_level = actor->profile_570->armor_level_34;

        if (armor_level != 0U) {
            f32 scaled_damage = (f32)((f64)(f32)damage_amount * ACTOR_STATE_FIXED_INV_256_D);
            f32 armor_scale = (f32)((f64)(f32)((f64)(f32)armor_level + ACTOR_STATE_UNIT_D) *
                                    ACTOR_STATE_ARMOR_FACTOR_D);

            damage_amount = (s32)((f64)(scaled_damage / armor_scale) * ACTOR_STATE_FIXED_256_D);
        }
    }

    cur_health = actor->health_57c;
    was_already_dead = (cur_health == 0) ? 1 : 0;
    new_health = cur_health - damage_amount;
    if (new_health < 0) {
        new_health = 0;
    }

    actor->health_57c = new_health;
    is_dead = (new_health == 0) ? 1 : 0;
    actor->sub_health_154 = new_health;
    actor->alt_health_404 = new_health;

    if ((SwarmSubsystem_GetActiveValue() != 0U) && (is_dead != 0)) {
        is_dead = 0;
        Ai_Update_0047(ActorState_AddrToPtr((u32)Ai_Get_0048()));
    }

    if (is_dead == 0) {
        s32 whole_damage = damage_amount >> 8;
        s32 scaled_intensity = (whole_damage * 0xFF) / 20;

        if (scaled_intensity < ACTOR_STATE_FLASH_MIN) {
            flash_intensity = ACTOR_STATE_FLASH_MIN;
        } else if (scaled_intensity >= 0x100) {
            flash_intensity = ACTOR_STATE_FLASH_MAX;
        } else {
            flash_intensity = scaled_intensity;
        }
        flash_duration = ACTOR_STATE_FLASH_HIT_DURATION;

        if ((prev_health >= ACTOR_STATE_LOW_HEALTH_THRESHOLD) &&
            (actor->health_57c < ACTOR_STATE_LOW_HEALTH_THRESHOLD) &&
            (gActorFreezeFlag != ACTOR_STATE_MODE_MP)) {
            Camera_Update_0036(gWorldState_0088,
                               (s32)(uintptr_t)actor->camera_574,
                               (s32)ActorState_ReadTextAddr(ACTOR_STATE_TEXT_LOW_HEALTH_ADDR));
        }

        if (whole_damage != 0) {
            f32 shake_strength = (f32)whole_damage * ACTOR_STATE_DAMAGE_SHAKE_SCALE_F;

            if (shake_strength > ACTOR_STATE_UNIT_F) {
                shake_strength = ACTOR_STATE_UNIT_F;
            }
            RenderSet_Update_0059(gSceneRegistry,
                                  (s32)(uintptr_t)&actor->controller_658->rumble_slot_138,
                                  0x12U,
                                  0,
                                  0,
                                  0,
                                  ACTOR_STATE_DAMAGE_SHAKE_FREQ_F,
                                  shake_strength);
        }
    } else {
        flash_intensity = ACTOR_STATE_FLASH_MAX;
        flash_duration = ACTOR_STATE_FLASH_DEATH_DURATION;

        if (was_already_dead == 0) {
            ActorState_Update_0011(actor_raw, (s32)(uintptr_t)attacker_raw, damage_flags, death_state);
            if ((session->freeze_flag_19 == ACTOR_STATE_MODE_MP) &&
                (session->mp_mode_23 == ACTOR_STATE_MP_SUBMODE_CTF) &&
                (actor->flag_carrier_798 != 0)) {
                actor->flag_carrier_798 = 0;
                if (actor->team_id_7f0 == (s32)session->freeze_flag_19) {
                    session->team1_flag_held_21c = 0;
                    session->team1_flag_drop_228 = (s32)session->freeze_flag_19;
                } else {
                    session->team0_flag_held_220 = 0;
                    session->team0_flag_drop_224 = (s32)session->freeze_flag_19;
                }
            }
        }
    }

    if ((is_dead == 0) && (actor->state_id_610 != 0x0F)) {
        Camera_Stub_0018(actor->camera_574, (s8)(flash_intensity & 0xFF), (s8)flash_duration);
    }

    if (((prev_health >> 8) != (actor->health_57c >> 8)) &&
        ((actor->flags_150 & ACTOR_STATE_FLAG_NO_HURT_SFX) == 0U)) {
        s16 sfx_id = (actor->profile_570->voice_type_32 == 1) ? ACTOR_STATE_SFX_HURT_ALT
                                                              : ACTOR_STATE_SFX_HURT_STD;

        Hud_Update_0112(sfx_id,
                        ActorState_FloatBits(attacker->pos.x),
                        ActorState_FloatBits(attacker->pos.y),
                        ActorState_FloatBits(attacker->pos.z),
                        0,
                        ACTOR_STATE_NONE);
    }
}

void ActorState_Update_0013(void *actor_raw, s32 camera_param) {
    ActorStateEntity *actor = actor_raw;
    s32 model_id;

    if (gActorFreezeFlag != ACTOR_STATE_MODE_MP) {
        if (actor->profile_570->voice_type_32 == 0) {
            model_id = (SwarmContext_GetActiveMode() != 0U) ? 0x0066 : 0x03E8;
        } else {
            model_id = (SwarmContext_GetActiveMode() != 0U) ? 0x0067 : 0x03E9;
        }
    } else {
        void *model_table_raw = kActorTable_0009;
        const s32 *model_table = model_table_raw;

        if ((gActorState_0089 != 0) && (actor->profile_570->special_role_40 != 0U)) {
            model_id = model_table[0];
        } else {
            model_id = model_table[actor->meta_14->model_index_0c];
        }
    }

    /* Original assembly also places actor->anim_state_7fc in $a3, which RenderSet_Update_0011 ignores. */
    RenderSet_Update_0011(gSceneRegistry, actor_raw, (u16)model_id);

    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_RDP_PIPESYNC_HI, 0U);
    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_OTHERMODE_H_PERSP, ACTOR_STATE_GBI_PERSP_VAL);
    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_GEOMETRYMODE_HI, ACTOR_STATE_GBI_GEOM_CULL_VAL);
    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_CLIP_RNX, ACTOR_STATE_GBI_CLIP_RATIO_2_POS);
    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_CLIP_RNY, ACTOR_STATE_GBI_CLIP_RATIO_2_POS);
    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_CLIP_RPX, ACTOR_STATE_GBI_CLIP_RATIO_2_NEG);
    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_CLIP_RPY, ACTOR_STATE_GBI_CLIP_RATIO_2_NEG);

    if ((gActorFreezeFlag != ACTOR_STATE_MODE_COOP) || (SwarmContext_GetActiveMode() == 0U)) {
        RenderMesh_Update_0034(actor_raw, ActorState_AddrToPtr((u32)camera_param));
    }
}

void ActorState_Update_0014(void *actor_raw, void *viewport_raw) {
    ActorStateEntity *actor = actor_raw;
    const ActorStateViewport *viewport = viewport_raw;
    void *weapon_table_raw = kRenderTable_0017;
    const ActorWeaponDesc *const *weapon_table = weapon_table_raw;
    const ActorWeaponDesc *weapon_desc;
    f32 vp_w;
    f32 vp_h;
    f32 vp_x;
    f32 vp_y;

    if (actor->weapon_id_5c0 == ACTOR_STATE_NONE) {
        return;
    }

    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_OTHERMODE_H_TEXFILT, ACTOR_STATE_GBI_TEXFILT_VAL);
    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_OTHERMODE_H_CYCLE, ACTOR_STATE_GBI_CYCLE_VAL);
    SwarmGlobals_ClearIndices();

    weapon_desc = weapon_table[actor->weapon_id_5c0];
    vp_w = viewport->width_28c;
    vp_h = viewport->height_290;
    vp_x = viewport->origin_x_294;
    vp_y = viewport->origin_y_298;

    CoreCmd_Update_0110(gWorldState_0081,
                        (s32)((weapon_desc->view_left_30 * vp_w) + vp_x),
                        (s32)((weapon_desc->view_right_38 * vp_w) + vp_x),
                        (s32)((weapon_desc->view_top_34 * vp_h) + vp_y),
                        (s32)((weapon_desc->view_bottom_3c * vp_h) + vp_y));

    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_GEOMETRYMODE_HI, ACTOR_STATE_GBI_GEOM_CULL_VAL);
    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_CLIP_RNX, ACTOR_STATE_GBI_CLIP_RATIO_1_POS);
    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_CLIP_RNY, ACTOR_STATE_GBI_CLIP_RATIO_1_POS);
    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_CLIP_RPX, ACTOR_STATE_GBI_CLIP_RATIO_1_NEG);
    ActorState_EmitRdpCmd(ACTOR_STATE_GBI_CLIP_RPY, ACTOR_STATE_GBI_CLIP_RATIO_1_NEG);
    SwarmGlobals_ResetState();

    RenderMesh_Update_0034(&actor->weapon_model_sub_2b0, viewport_raw);
    CoreCtx_Update_0014();
}

s32 ActorState_Dispatch_0015(void *actor_raw, void *target_raw) {
    const ActorSceneTarget *target = target_raw;

    switch (target->meta_14->kind_00) {
        case 1:
            if (target->sub_states_290[target->sub_idx_293] == 2) {
                return 0;
            }

            switch (target->model_id_c4) {
                case 0x00CB:
                case 0x00D5:
                case 0x00D6:
                case 0x00DF:
                case 0x00E9:
                case 0x00F3:
                    return 0;
                default:
                    break;
            }

            if ((target->ai_state_184 == 0x35) ||
                (target->ai_state_184 == 0x3D) ||
                (target->ai_state_184 == 0x3E)) {
                return 0;
            }

            if (target->health_154 == 0) {
                return 0;
            }

            return (WorldEvt_Update_0034(actor_raw, target_raw) == 0) ? 1 : 0;

        case 4:
            if (target->health_154 == 0) {
                return 0;
            }

            return (WorldEvt_Update_0034(actor_raw, target_raw) == 0) ? 1 : 0;

        case 11: {
            const ActorCameraState *target_cam;

            if ((target->ai_state_184 == 0x20) || (target->ai_state_184 == 0x0F)) {
                return 0;
            }
            if (target->health_154 == 0) {
                return 0;
            }

            target_cam = target->actor_1bc->camera_574;
            if ((target_cam != NULL) && (target_cam->cloaked_flag_564 != 0U)) {
                return 0;
            }
            return 1;
        }

        default:
            return 0;
    }
}
