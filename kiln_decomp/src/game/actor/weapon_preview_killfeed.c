/* Player 3D weapon preview rendering, scope zoom controls, multiplayer killfeed/damage accounting, mesh tinting, actor reset, and weapon action matching. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/weapon_preview_killfeed.h"

/* N64 Lights1 lighting descriptor used when rendering the 3D weapon preview model. */
static const u32 kActorWeaponPreviewLight[6] = {
    0x38383800U,
    0x38383800U,
    0xFFFFFF00U,
    0xFFFFFF00U,
    0xD61EDC00U,
    0x00000000U,
};

static s32 ActorState_FloatBits(f32 value) {
    s32 bits = 0;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void *ActorState_AddrToPtr(u32 addr) {
    ActorStateOpaqueView *view = (ActorStateOpaqueView *)(uintptr_t)addr;

    return view;
}

static void *ActorState_ReadTextPtr(u32 slot_addr) {
    const ActorStateTextPtrSlot *slot = (const ActorStateTextPtrSlot *)(uintptr_t)slot_addr;

    return ActorState_AddrToPtr(slot->text_addr);
}

static void ActorState_EmitRdpCmd(u32 w0, u32 w1) {
    ActorStateRdpCommand *dl_cmd = (ActorStateRdpCommand *)(uintptr_t)gBootState_0044;

    gBootState_0044 += (u32)sizeof(ActorStateRdpCommand);
    dl_cmd->w0 = w0;
    dl_cmd->w1 = w1;
}

static void ActorState_ClosePreview(ActorStateWeaponPreview *preview) {
    if ((preview->state_b4 != ACTOR_STATE_PREVIEW_STATE_HIDDEN) &&
        (preview->state_b4 != ACTOR_STATE_PREVIEW_STATE_CLOSE)) {
        preview->state_b4 = ACTOR_STATE_PREVIEW_STATE_CLOSE;
        Hud_Update_0114(ACTOR_STATE_HUD_EVT_SCOPE_TOGGLE);
    }
}

static void ActorState_SubmitKillfeedMessage(ActorStateEntity *actor) {
    s32 slot_idx = actor->msg_ring_idx_ca4;

    Camera_Update_0037(gWorldState_0088,
                       (s32)(uintptr_t)actor->camera_574,
                       actor->msg_ring_ca8[slot_idx],
                       ACTOR_STATE_KILLFEED_DURATION_F);
    actor->msg_ring_idx_ca4 = (actor->msg_ring_idx_ca4 + 1) % ACTOR_STATE_MSG_RING_COUNT;
}

static void ActorState_SetTintRgb(ActorStateTintConfig *tint_cfg, f32 red, f32 green, f32 blue) {
    tint_cfg->color_r_04 = red;
    tint_cfg->color_g_08 = green;
    tint_cfg->color_b_0c = blue;
}

void ActorState_Update_0001(void *preview_raw, void *viewport_raw) {
    ActorStateWeaponPreview *preview = preview_raw;
    const ActorStateViewport *viewport = viewport_raw;
    void *split_mode_raw = kActorTable_0052;
    const ActorStateIntSlot *split_mode = split_mode_raw;
    void *frame_idx_raw = kBootTable_0027;
    const ActorStateIntSlot *frame_idx = frame_idx_raw;
    Matrix4f local_mtx;
    Matrix4f render_mtx;
    Vec3f transformed_offset;
    f32 view_x;
    f32 view_y;

    SwarmGlobals_ClearIndices();
    if ((preview->model_handle_08 == 0) || (preview->state_b4 == ACTOR_STATE_PREVIEW_STATE_HIDDEN)) {
        return;
    }

    kBootTable_0025[0] = 1U;
    kBootTable_0026[0] = ACTOR_STATE_PREVIEW_ALPHA_OVERRIDE;
    ActorState_EmitRdpCmd(ACTOR_STATE_RDP_SET_OTHERMODE_H_A, ACTOR_STATE_RDP_MODE_VAL_A);
    ActorState_EmitRdpCmd(ACTOR_STATE_RDP_SET_OTHERMODE_H_B, ACTOR_STATE_RDP_MODE_VAL_B);
    ActorState_EmitRdpCmd(ACTOR_STATE_RDP_SET_OTHERMODE_H_C, ACTOR_STATE_RDP_MODE_VAL_C);
    SwarmGlobals_ResetState();

    view_x = viewport->origin_x_294;
    view_y = viewport->origin_y_298;
    CoreCmd_Update_0110(gWorldState_0081,
                        (s32)view_x,
                        (s32)(viewport->width_28c + view_x),
                        (s32)view_y,
                        (s32)(viewport->height_290 + view_y));

    Math_Calc_0028(&local_mtx,
                   ActorState_FloatBits(preview->scale_90.x),
                   ActorState_FloatBits(preview->scale_90.y),
                   ActorState_FloatBits(preview->scale_90.z));
    Math_Update_0045(&local_mtx, ActorState_FloatBits(preview->yaw_a0));
    Math_Update_0043(&local_mtx, ActorState_FloatBits(preview->pitch_9c));
    Math_Calc_0036(&local_mtx, preview->offset_a8.x, preview->offset_a8.y, preview->offset_a8.z);
    Math_Calc_0048(&local_mtx);
    Math_Calc_0031(&render_mtx, &local_mtx);

    if (split_mode->value == ACTOR_STATE_SPLIT_MODE_DOUBLE_X) {
        Math_Calc_0038(&render_mtx, ACTOR_STATE_DOUBLE_X_SCALE_F, ACTOR_STATE_UNIT_F, ACTOR_STATE_UNIT_F);
    }

    CoreCtx_Calc_0026(&render_mtx, &preview->fixed_mtx_10[frame_idx->value]);
    Math_Calc_0022(&local_mtx, &preview->offset_a8, &transformed_offset);
    CoreCtx_Update_0016(preview->model_handle_08,
                        (s32)(uintptr_t)&preview->fixed_mtx_10[frame_idx->value],
                        (s32)(uintptr_t)kActorWeaponPreviewLight,
                        0,
                        ACTOR_STATE_NONE);
    CoreCtx_Update_0014();

    kBootTable_0025[0] = 0U;
    ActorState_EmitRdpCmd(ACTOR_STATE_RDP_SET_OTHERMODE_H_A, 0U);
}

void ActorState_Update_0002(void *actor_raw) {
    ActorStateEntity *actor = actor_raw;
    ActorStateWeaponPreview *preview = &actor->preview_808;
    void *item_table_raw = kRenderTable_0017;
    const ActorStateItemDesc *const *item_table = item_table_raw;
    f32 zoom_target = 0.0f;

    if ((item_table[actor->weapon_id_5c0]->preview_model_08 <= 0) ||
        (actor->zoom_flags_7a0 == 0U) ||
        (actor->profile_570->special_role_40 != 0U)) {
        actor->zoom_flags_7a0 = 0U;
        ActorState_ClosePreview(preview);
    }

    if ((actor->health_57c != 0) && (SwarmContext_GetActiveMode() == 0U)) {
        if (((actor->input_pressed_670 & ACTOR_STATE_INPUT_GROUP_TOGGLE) != 0U) &&
            (actor->slot_79c != 0) &&
            (item_table[actor->weapon_id_5c0]->preview_model_08 > 0)) {
            void *entity_slot_raw = gRenderState_0108;
            ActorStateEntity *peer = SwarmEntitySlot_GetFirstEntity(entity_slot_raw);

            while (peer != NULL) {
                u32 peer_flags = peer->zoom_flags_7a0;

                if ((peer_flags & ACTOR_STATE_ZOOM_FLAG_GROUP) != 0U) {
                    peer_flags &= ~ACTOR_STATE_ZOOM_FLAG_GROUP;
                    peer->zoom_flags_7a0 = peer_flags;
                    if (peer_flags == 0U) {
                        ActorState_ClosePreview(&peer->preview_808);
                    }
                } else {
                    if (peer_flags == 0U) {
                        ActorStateWeaponPreview *peer_preview = &peer->preview_808;
                        s32 model_id = (s32)(u16)item_table[peer->weapon_id_5c0]->preview_model_08;

                        if (peer_preview->item_model_id_04 == model_id) {
                            peer_preview->state_b4 = ACTOR_STATE_PREVIEW_STATE_OPEN;
                            Hud_Update_0114(ACTOR_STATE_HUD_EVT_SCOPE_TOGGLE);
                        }
                        peer_preview->item_model_id_04 = model_id;
                    }
                    peer->zoom_flags_7a0 |= ACTOR_STATE_ZOOM_FLAG_GROUP;
                }
                peer = peer->next_d10;
            }
        }

        if (((actor->input_pressed_670 & ACTOR_STATE_INPUT_SCOPE_TOGGLE) != 0U) &&
            ((actor->input_held_66c & ACTOR_STATE_INPUT_SCOPE_TOGGLE) != 0U)) {
            u32 cur_flags = actor->zoom_flags_7a0;

            if ((cur_flags & ACTOR_STATE_ZOOM_FLAG_MANUAL) != 0U) {
                cur_flags &= ~ACTOR_STATE_ZOOM_FLAG_MANUAL;
                actor->zoom_flags_7a0 = cur_flags;
                if (cur_flags == 0U) {
                    ActorState_ClosePreview(preview);
                }
            } else {
                u16 model_id = (u16)item_table[actor->weapon_id_5c0]->preview_model_08;

                if (model_id != 0U) {
                    if (cur_flags == 0U) {
                        if (preview->item_model_id_04 == (s32)model_id) {
                            preview->state_b4 = ACTOR_STATE_PREVIEW_STATE_OPEN;
                            Hud_Update_0114(ACTOR_STATE_HUD_EVT_SCOPE_TOGGLE);
                        }
                        preview->item_model_id_04 = (s32)model_id;
                    }
                    actor->zoom_flags_7a0 |= ACTOR_STATE_ZOOM_FLAG_MANUAL;
                    actor->zoom_target_7a8 = ACTOR_STATE_ZOOM_DEFAULT_F;
                }
            }
        }

        if ((actor->zoom_flags_7a0 & ACTOR_STATE_ZOOM_FLAG_MANUAL) != 0U) {
            u32 held = actor->input_held_66c;

            zoom_target = actor->zoom_target_7a8;
            actor->zoom_flags_7a0 &= ~ACTOR_STATE_ZOOM_FLAG_ADJUSTING;
            if ((held & ACTOR_STATE_INPUT_ZOOM_MOD) != 0U) {
                if ((held & ACTOR_STATE_INPUT_ZOOM_IN) != 0U) {
                    f64 next_zoom = (f64)zoom_target + ACTOR_STATE_ZOOM_STEP_D;

                    if (next_zoom > ACTOR_STATE_ZOOM_MAX_D) {
                        zoom_target = ACTOR_STATE_ZOOM_MAX_F;
                    } else {
                        zoom_target = (f32)next_zoom;
                    }
                    actor->zoom_flags_7a0 |= ACTOR_STATE_ZOOM_FLAG_ADJUSTING;
                }
                if ((actor->input_held_66c & ACTOR_STATE_INPUT_ZOOM_OUT) != 0U) {
                    f64 next_zoom = (f64)zoom_target - ACTOR_STATE_ZOOM_STEP_D;

                    if (next_zoom < ACTOR_STATE_ZOOM_MIN_D) {
                        zoom_target = ACTOR_STATE_ZOOM_MIN_F;
                    } else {
                        zoom_target = (f32)next_zoom;
                    }
                    actor->zoom_flags_7a0 |= ACTOR_STATE_ZOOM_FLAG_ADJUSTING;
                }
            }
        }
    }

    actor->zoom_target_7a8 = zoom_target;
    WorldEvt_Update_0057(preview, actor);
    if (preview->state_b4 != ACTOR_STATE_PREVIEW_STATE_OPEN) {
        Math_Calc_0063(&actor->zoom_current_7a4, zoom_target, ACTOR_STATE_HALF_F);
        if ((zoom_target == 0.0f) && (actor->zoom_current_7a4 < ACTOR_STATE_ZOOM_EPSILON_F)) {
            actor->zoom_current_7a4 = 0.0f;
        }
    }
}

void ActorState_Update_0003(void *victim_raw, void *attacker_raw, void *damage_raw) {
    ActorStateEntity *victim = victim_raw;
    ActorStateEntity *attacker = attacker_raw;
    const ActorStateDamageEvent *damage_event = damage_raw;

    if (gActorFreezeFlag != ACTOR_STATE_FREEZE_MODE_MP) {
        return;
    }

    if (victim == attacker) {
        AnimPose_Get_0114(attacker->msg_ring_ca8[attacker->msg_ring_idx_ca4],
                          ActorState_ReadTextPtr(ACTOR_STATE_TEXT_SUICIDE_ADDR));
    } else if (victim->profile_570->special_role_40 != 0U) {
        AnimPose_Get_0114(victim->msg_ring_ca8[victim->msg_ring_idx_ca4],
                          ActorState_ReadTextPtr(ACTOR_STATE_TEXT_VICTIM_ALT_ADDR));
        AnimPose_Get_0114(&victim->msg_ring_ca8[victim->msg_ring_idx_ca4][ACTOR_STATE_MSG_NAME_OFFSET_VICTIM],
                          attacker->profile_570->name_35);
        ActorState_SubmitKillfeedMessage(victim);

        AnimPose_Get_0114(attacker->msg_ring_ca8[attacker->msg_ring_idx_ca4],
                          ActorState_ReadTextPtr(ACTOR_STATE_TEXT_ATTACKER_ALT_ADDR));
        AnimPose_Get_0114(&attacker->msg_ring_ca8[attacker->msg_ring_idx_ca4][ACTOR_STATE_MSG_NAME_OFFSET_ATTACKER],
                          victim->profile_570->name_35);
    } else {
        const ActorStateWeaponHitInfo *hit_info;

        AnimPose_Get_0114(victim->msg_ring_ca8[victim->msg_ring_idx_ca4],
                          ActorState_ReadTextPtr(ACTOR_STATE_TEXT_VICTIM_STD_ADDR));
        AnimPose_Get_0114(&victim->msg_ring_ca8[victim->msg_ring_idx_ca4][ACTOR_STATE_MSG_NAME_OFFSET_VICTIM],
                          attacker->profile_570->name_35);
        ActorState_SubmitKillfeedMessage(victim);

        hit_info = damage_event->hit_info_10;
        if ((hit_info != NULL) && ((hit_info->flags_65 & ACTOR_STATE_HIT_INFO_MASK) == ACTOR_STATE_FREEZE_MODE_MP)) {
            AnimPose_Get_0114(attacker->msg_ring_ca8[attacker->msg_ring_idx_ca4],
                              ActorState_ReadTextPtr(ACTOR_STATE_TEXT_SPECIAL_KILL_ADDR));
        } else {
            AnimPose_Get_0114(attacker->msg_ring_ca8[attacker->msg_ring_idx_ca4],
                              ActorState_ReadTextPtr(ACTOR_STATE_TEXT_ATTACKER_STD_ADDR));
            AnimPose_Get_0114(
                &attacker->msg_ring_ca8[attacker->msg_ring_idx_ca4][ACTOR_STATE_MSG_NAME_OFFSET_ATTACKER],
                victim->profile_570->name_35);
        }
    }

    ActorState_SubmitKillfeedMessage(attacker);
}

void ActorState_Update_0004(void *target_obj_raw, void *damage_raw) {
    ActorStateSceneObject *target_obj = target_obj_raw;
    ActorStateDamageEvent *damage_event = damage_raw;
    void *world_flags_raw = gWorldState_0093;
    const ActorStateUintSlot *world_flags = world_flags_raw;
    void *world_mode_raw = gWorldState_0094;
    const ActorStateIntSlot *world_mode = world_mode_raw;
    ActorStateEntity *victim;
    ActorStateEntity *attacker = NULL;
    ActorStateSceneObject *source;
    void *victim_ptr;

    if (CoreCmd_Calc_0019() != 0) {
        return;
    }
    if (((world_flags->value & ACTOR_STATE_WORLD_FLAG_SECTOR_CHECK) != 0U) &&
        (ActorFx_Update_0056(target_obj->sector_10) == NULL)) {
        return;
    }
    if (SwarmContext_GetActiveMode() != 0U) {
        return;
    }

    victim = target_obj->actor_1bc;
    victim_ptr = victim;
    source = damage_event->source_00;

    if (source != NULL) {
        void *source_owner_ptr = source->owner_114;

        if ((source->kind_00 == ACTOR_STATE_OBJ_KIND_PROJECTILE) && (source_owner_ptr == victim_ptr)) {
            damage_event->amount_04 = (s32)((f32)damage_event->amount_04 * ACTOR_STATE_SELF_DAMAGE_SCALE_F);
            source = damage_event->source_00;
        }
        if (source != NULL) {
            ActorStateSceneObject *owner = source;

            if (owner->kind_00 == ACTOR_STATE_OBJ_KIND_PROJECTILE) {
                owner = owner->owner_114;
            }
            if ((owner != NULL) &&
                (owner->kind_00 == ACTOR_STATE_OBJ_KIND_PLAYER) &&
                ((owner->flags_e0 & ACTOR_STATE_OBJ_FLAG_PLAYER_MASK) != 0U)) {
                attacker = owner->actor_1bc;
            }
        } else {
            attacker = victim;
        }
    } else {
        attacker = victim;
    }

    if ((attacker != NULL) &&
        (attacker != victim) &&
        ((gMissionState_0702 & ACTOR_STATE_MP_FLAG_FRIENDLY_FIRE) == 0U) &&
        (gActorFreezeFlag != 0U)) {
        if ((gActorFreezeFlag == ACTOR_STATE_FREEZE_MODE_COOP) ||
            ((attacker->team_id_7f0 == victim->team_id_7f0) &&
             ((gMissionState_0702 & ACTOR_STATE_MP_FLAG_TEAM_MODE) != 0U))) {
            damage_event->amount_04 = 0;
        }
    }

    if (world_mode->value == ACTOR_STATE_DOUBLE_DAMAGE_MODE) {
        damage_event->amount_04 *= 2;
    }

    ActorState_Update_0012(victim, target_obj, damage_event->amount_04, damage_event->damage_type_0c, ACTOR_STATE_NONE);

    if ((attacker != NULL) && (victim->health_57c == 0) && (victim->profile_570->death_recorded_3e == 0U)) {
        s32 attacker_slot;
        s32 victim_slot;

        victim->profile_570->death_recorded_3e = 1U;
        attacker_slot = ActorSlot_Get_0033(gRenderState_0108, attacker);
        victim->profile_570->killed_by_counts_1a[attacker_slot] += 1U;
        victim_slot = ActorSlot_Get_0033(gRenderState_0108, victim);
        attacker->profile_570->kills_against_counts_22[victim_slot] += 1U;

        if (gWorldState_0096 != ACTOR_STATE_SCORE_MODE_SUPPRESS) {
            if ((gMissionState_0702 & ACTOR_STATE_MP_FLAG_TEAM_MODE) != 0U) {
                if (victim->team_id_7f0 == attacker->team_id_7f0) {
                    if (attacker->profile_570->score_08 != 0U) {
                        attacker->profile_570->score_08 -= 1U;
                    }
                } else {
                    attacker->profile_570->score_08 += 1U;
                }
            } else if (attacker_slot == victim_slot) {
                if (attacker->profile_570->score_08 != 0U) {
                    attacker->profile_570->score_08 -= 1U;
                }
            } else {
                attacker->profile_570->score_08 += 1U;
            }
        }

        ActorState_Update_0003(victim, attacker, damage_event);

        if (attacker_slot == victim_slot) {
            victim->profile_570->suicides_00 += 1U;
        } else {
            victim->profile_570->deaths_02 += 1U;
            if (victim->profile_570->special_role_40 == 1U) {
                attacker->profile_570->alt_kills_06 += 1U;
            } else {
                attacker->profile_570->kills_04 += 1U;
            }
        }
    }
}

void ActorState_Update_0005(void *scene_obj_raw, s32 render_arg, void *render_ctx_raw) {
    ActorStateSceneObject *scene_obj = scene_obj_raw;
    const ActorStateRenderCtx *render_ctx = render_ctx_raw;
    ActorStateEntity *actor = scene_obj->actor_1bc;
    void *render_token = ActorState_AddrToPtr((u32)render_arg);
    void *lod_limit_raw = SwarmOffsetTable_GetEntry(*render_ctx->table_slot_0c, 2);
    const ActorStateIntSlot *lod_limit = lod_limit_raw;
    void *tint_raw = kBootTable_0018;
    ActorStateTintConfig *tint_cfg = tint_raw;
    void *fade_raw = kBootTable_0020;
    ActorStateFadeConfig *fade_cfg = fade_raw;
    f32 cloak_timer;

    if (render_ctx->lod_index_18 >= lod_limit->value) {
        return;
    }
    if ((gActorFreezeFlag == ACTOR_STATE_FREEZE_MODE_MP) &&
        (actor->profile_570->special_role_40 != 0U) &&
        (actor->health_57c == 0)) {
        return;
    }

    cloak_timer = actor->cloak_timer_634;
    if (cloak_timer > 0.0f) {
        s32 alpha_int = ACTOR_STATE_CLOAK_MIN_ALPHA;

        if (cloak_timer < ACTOR_STATE_CLOAK_FADE_WINDOW_F) {
            f32 t = ACTOR_STATE_UNIT_F - (cloak_timer / ACTOR_STATE_CLOAK_FADE_WINDOW_F);

            alpha_int = (s32)((t * ACTOR_STATE_CLOAK_ALPHA_RANGE_F) + ACTOR_STATE_CLOAK_ALPHA_BASE_F);
        }
        if (cloak_timer > ACTOR_STATE_CLOAK_END_START_F) {
            f32 t = ACTOR_STATE_UNIT_F -
                    ((ACTOR_STATE_CLOAK_DURATION_F - cloak_timer) / ACTOR_STATE_CLOAK_FADE_WINDOW_F);

            alpha_int = (s32)((t * ACTOR_STATE_CLOAK_ALPHA_RANGE_F) + ACTOR_STATE_CLOAK_ALPHA_BASE_F);
        }

        tint_cfg->mode_00 = ACTOR_STATE_TINT_MODE_CLOAK;
        fade_cfg->alpha_00 = (f32)alpha_int;
        RenderMesh_Update_0052(scene_obj_raw, render_token, render_ctx_raw);
        tint_cfg->mode_00 = ACTOR_STATE_TINT_MODE_OFF;
        return;
    }

    if (gActorFreezeFlag != ACTOR_STATE_FREEZE_MODE_MP) {
        RenderMesh_Update_0051(scene_obj_raw, render_token, render_ctx_raw);
        if ((actor->profile_570->special_role_40 == 0U) && (actor->health_57c != 0)) {
            void *sub_limit_raw = SwarmOffsetTable_GetEntry(*render_ctx->table_slot_0c, 2);
            const ActorStateIntSlot *sub_limit = sub_limit_raw;

            if (sub_limit->value > ACTOR_STATE_MESH_SUBPASS_MIN_LOD) {
                void *frame_idx_raw = kBootTable_0027;
                const ActorStateIntSlot *frame_idx = frame_idx_raw;

                CoreCtx_Update_0015(render_ctx->table_slot_0c,
                                    scene_obj->slot_a4,
                                    1,
                                    (s32)(uintptr_t)&scene_obj->anim_buf_120[frame_idx->value],
                                    0,
                                    ACTOR_STATE_MESH_SUBPASS_MIN_LOD,
                                    (s32)scene_obj->slot_161);
            }
        }
        return;
    }

    tint_cfg->mode_00 = ACTOR_STATE_TINT_MODE_MP_COLOR;
    if (gMissionState_0713 == 0) {
        s32 player_slot = ActorSlot_Get_0033(gRenderState_0108, actor);

        switch (player_slot) {
            case 0:
                ActorState_SetTintRgb(tint_cfg, ACTOR_STATE_COLOR_128_F, ACTOR_STATE_COLOR_128_F, 0.0f);
                break;
            case 1:
                ActorState_SetTintRgb(tint_cfg, 0.0f, 0.0f, ACTOR_STATE_COLOR_192_F);
                break;
            case 2:
                ActorState_SetTintRgb(tint_cfg, ACTOR_STATE_COLOR_192_F, 0.0f, 0.0f);
                break;
            case 3:
                ActorState_SetTintRgb(tint_cfg, 0.0f, ACTOR_STATE_COLOR_192_F, 0.0f);
                break;
            default:
                break;
        }
    } else if (actor->team_id_7f0 == 1) {
        if (actor->flag_carrier_798 != 0) {
            ActorState_SetTintRgb(tint_cfg, ACTOR_STATE_COLOR_255_F, ACTOR_STATE_COLOR_64_F, 0.0f);
        } else {
            ActorState_SetTintRgb(tint_cfg, ACTOR_STATE_COLOR_192_F, ACTOR_STATE_COLOR_192_F, 0.0f);
        }
    } else {
        if (actor->flag_carrier_798 != 0) {
            ActorState_SetTintRgb(tint_cfg, ACTOR_STATE_COLOR_255_F, 0.0f, ACTOR_STATE_COLOR_192_F);
        } else {
            ActorState_SetTintRgb(tint_cfg, 0.0f, 0.0f, ACTOR_STATE_COLOR_192_F);
        }
    }

    fade_cfg->alpha_00 = ACTOR_STATE_TINT_ALPHA_MP_F;
    fade_cfg->scale_04 = ACTOR_STATE_TINT_SCALE_FULL_F;
    RenderMesh_Update_0052(scene_obj_raw, render_token, render_ctx_raw);
}

void ActorState_Update_0006(void *actor_raw) {
    ActorStateEntity *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;
    void *controller_slots_raw = &gActorState_0074;
    ActorStateControllerSlot *controller_slots = controller_slots_raw;
    void *screen_width_raw = kAnimTable_0016;
    const ActorStateIntSlot *screen_width = screen_width_raw;

    WorldEvt_Step_0055(actor->event_state_648, (s32)(uintptr_t)&controller_slots[actor->port_index_56c]);

    actor->move_speed_x_680 = 0.0f;
    actor->move_speed_z_684 = 0.0f;
    actor->horiz_speed_688 = 0.0f;
    actor->prev_vel_y_68c = 0.0f;
    actor->slot_690 = 1;
    actor->boost_fwd_694 = 0.0f;
    actor->boost_strafe_698 = 0.0f;
    actor->impulse_cooldown_69c = 0.0f;
    actor->jump_cooldown_6a4 = 0;
    actor->bob_amp_704 = 0;
    actor->bob_freq_708 = 0;
    actor->slot_c80 = 0;

    actor->cam_pitch_offset_6b8 = 0.0f;
    actor->cam_offset_6bc = 0.0f;
    actor->cam_offset_6c0 = 0.0f;
    actor->cam_offset_6c4 = 0.0f;
    actor->pitch_angle_6d0 = 0.0f;
    actor->tilt_angle_6d4 = 0.0f;
    actor->lean_angle_6d8 = 0.0f;
    actor->view_rot_x_6dc = 0.0f;
    actor->view_rot_y_6e0 = 0.0f;
    actor->view_rot_z_6e4 = 0.0f;
    actor->eye_offset_x_6e8 = 0.0f;

    actor->slot_6ec = ActorSlot_Calc_0064(actor_raw);
    actor->eye_offset_z_6f0 = 0.0f;
    actor->slot_vec_6f4.x = 0.0f;
    actor->slot_vec_6f4.y = 0.0f;
    actor->slot_vec_6f4.z = 0.0f;
    actor->eye_height_delta_72c = 0.0f;
    actor->slot_700 = ACTOR_STATE_UNIT_F;
    actor->slot_730 = ACTOR_STATE_UNIT_F;
    actor->saved_pos_6a8 = actor->pos;

    actor->state_timer_618 = 0;
    actor->init_word_628 = 0;
    actor->slot_62c = 0.0f;
    actor->eye_height_offset_6c8 = 0.0f;
    actor->stance_offset_6cc = 0.0f;
    actor->zoom_current_7a4 = 0.0f;
    actor->zoom_target_7a8 = 0.0f;
    actor->zoom_flags_7a0 = 0U;

    actor->reticle_state_734 = 0;
    actor->lock_timer_738 = 0.0f;
    actor->reticle_lock_param_73c = 0;
    actor->lock_target_740 = NULL;
    actor->reticle_icon_744 = ACTOR_STATE_NONE;
    actor->reticle_screen_mode_76c = 1;
    actor->reticle_pos_748.x = (f32)(screen_width->value / 2);
    actor->reticle_pos_748.y = 0.0f;
    actor->reticle_pos_748.z = 0.0f;
    actor->reticle_vel_754.x = 0.0f;
    actor->reticle_vel_754.y = 0.0f;
    actor->reticle_vel_754.z = 0.0f;

    actor->pending_target_760 = NULL;
    actor->aux_reticle_icon_764 = ACTOR_STATE_NONE;
    actor->aux_reticle_pos_770.x = 0.0f;
    actor->aux_reticle_pos_770.y = 0.0f;
    actor->aux_reticle_pos_770.z = 0.0f;
    actor->aux_reticle_vel_77c.x = 0.0f;
    actor->aux_reticle_vel_77c.y = 0.0f;
    actor->aux_reticle_vel_77c.z = 0.0f;

    actor->aim_quat_788.x = 0.0f;
    actor->aim_quat_788.y = 0.0f;
    actor->aim_quat_788.z = 0.0f;
    actor->aim_quat_788.w = ACTOR_STATE_UNIT_F;

    SwarmActor_SetState(actor_base, (s32)(uintptr_t)actor_raw, ACTOR_STATE_INIT_STATE_ID);

    actor->target_7c4 = NULL;
    actor->target_type_7c8 = 0;
    actor->slot_vec_7d8.x = 0.0f;
    actor->slot_vec_7d8.y = 0.0f;
    actor->slot_vec_7d8.z = 0.0f;
    actor->exit_alert_use_pos_7e8 = 0;
    actor->profile_570->death_recorded_3e = 0U;
    actor->mount_angle_6b4 = 0.0f;
}

s32 ActorState_Get_0007(s16 weapon_id, s32 action_id) {
    void *item_table_raw = kRenderTable_0017;
    const ActorStateItemDesc *const *item_table = item_table_raw;
    const ActorStateAmmoDesc *ammo_desc = item_table[weapon_id]->ammo_desc_20;

    if (ammo_desc == NULL) {
        return 0;
    }

    switch (weapon_id) {
        case 5:
            return ((action_id == 0x08) || (action_id == 0xA2) || (action_id == 0xA3)) ? 1 : 0;
        case 6:
            return ((action_id == 0x09) || (action_id == 0xA4) || (action_id == 0xA5)) ? 1 : 0;
        case 7:
            return ((u32)(action_id - 0x3E5) < 3U) ? 1 : 0;
        case 8:
            return ((action_id == 0x0A) || (action_id == 0xA6) || (action_id == 0xA7)) ? 1 : 0;
        case 9:
            return ((action_id == 0x0B) || (action_id == 0xA8) || (action_id == 0xA9)) ? 1 : 0;
        case 10:
            return ((action_id == 0x0C) || (action_id == 0xAA) || (action_id == 0xAB)) ? 1 : 0;
        default:
            return ((s32)ammo_desc->action_id_04 == action_id) ? 1 : 0;
    }
}
