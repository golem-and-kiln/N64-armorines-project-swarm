/* Actor weighted effect pools, bone event dispatchers, and HUD/AI effect callbacks. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/weighted_effect_dispatch.h"

static s32 ActorFx_LookupEventId(u32 mask) {
    switch (mask) {
        case 0x00000001U: return 0x459;
        case 0x00000004U: return 0x456;
        case 0x00000008U: return 0x457;
        case 0x00000010U: return 0x458;
        case 0x00000040U: return 0x07A;
        case 0x00000080U: return 0x07B;
        case 0x00000100U: return 0x07C;
        case 0x00000200U: return 0x07D;
        case 0x00000400U: return 0x07E;
        case 0x00000800U: return 0x07F;
        case 0x00001000U: return 0x080;
        case 0x00002000U: return 0x081;
        case 0x00004000U: return 0x082;
        case 0x00008000U: return 0x083;
        case 0x00010000U: return 0x084;
        case 0x00020000U: return 0x085;
        case 0x00040000U: return 0x086;
        case 0x00080000U: return 0x087;
        case 0x00100000U: return 0x088;
        case 0x00200000U: return 0x089;
        case 0x00400000U: return 0x44C;
        case 0x00800000U: return 0x44D;
        case 0x01000000U: return 0x44E;
        case 0x02000000U: return 0x44F;
        case 0x04000000U: return 0x450;
        case 0x08000000U: return 0x451;
        case 0x10000000U: return 0x452;
        case 0x20000000U: return 0x453;
        case 0x40000000U: return 0x454;
        case 0x80000000U: return 0x455;
        default:          return 0;
    }
}

void ActorFx_Stub_0074(void *pool_raw) {
    ActorFxWeightedPool *pool = pool_raw;

    pool->count = 0;
}

s32 ActorFx_Get_0075(void *pool_raw, s16 item_id, s16 weight) {
    ActorFxWeightedPool *pool = pool_raw;
    s16 count = pool->count;

    if (count == ACTOR_FX_POOL_CAPACITY) {
        return 0;
    }

    pool->entries[count].item_id = item_id;
    pool->entries[pool->count].weight = weight;
    pool->count = (s16)((u16)pool->count + 1U);
    return 1;
}

s16 ActorFx_Update_0076(void *pool_raw) {
    ActorFxWeightedPool *pool = pool_raw;
    s16 count = pool->count;
    ActorFxWeightedItem *entry;
    s32 total_weight;
    s32 target_weight;
    s32 accum_weight;

    if (count == 0) {
        return ACTOR_FX_POOL_END;
    }

    total_weight = 0;
    pool->entries[count].item_id = ACTOR_FX_POOL_END;
    for (entry = pool->entries; entry->item_id != ACTOR_FX_POOL_END; entry++) {
        total_weight += entry->weight;
    }

    target_weight = Math_Update_0056() % total_weight;
    accum_weight = 0;
    entry = pool->entries;
    while (entry->item_id != ACTOR_FX_POOL_END) {
        accum_weight += entry->weight;
        if (accum_weight >= target_weight) {
            break;
        }
        entry++;
    }

    return entry->item_id;
}

s32 ActorFx_Update_0077(void *entries_raw, s32 count, void *matrices_raw, void *actor_raw, void *anim_subtable_raw) {
    const ActorFxEventEntry *entries = entries_raw;
    Matrix4f *bone_matrices = matrices_raw;
    ActorFxEventActor *actor = actor_raw;
    SwarmOffsetTable *anim_subtable = anim_subtable_raw;
    s32 i;

    for (i = 0; i < count; i++) {
        const ActorFxEventEntry *entry = &entries[i];

        if ((entry->mask & actor->event_mask_2a4) != 0U) {
            SwarmOffsetTable *bone_table = SwarmOffsetTable_GetEntry(anim_subtable, (s32)entry->bone_idx);
            const ActorFxBoneMeta *bone_meta = SwarmOffsetTable_GetEntry(bone_table, 1);
            s32 flag_mode = (bone_meta->mode_66 == ACTOR_FX_SUB_MODE_ALT) ? 2 : 0;
            Vec3f local_offset = entry->local_offset;
            Vec3f world_pos;
            s32 evt_id = 0;

            Math_Calc_0022(&bone_matrices[entry->bone_idx], &local_offset, &world_pos);
            Math_Calc_0008(&world_pos, &world_pos, ACTOR_FX_POS_SCALE);

            if (entry->mask == ACTOR_FX_EVENT_MASK_POS) {
                actor->pos = world_pos;
            } else if (entry->mask == ACTOR_FX_EVENT_MASK_WEAPON) {
                ActorFxWeaponAttachment *weapon = PlayerWep_Stub_0003(actor, actor->weapon_state_150);

                if (weapon != NULL) {
                    if (actor->kind_184 != ACTOR_FX_SPECIAL_ACTOR_KIND) {
                        weapon->pos_04 = world_pos;
                    } else {
                        weapon->alt_pos_22c = world_pos;
                    }
                    weapon->active_flag_1c = 0U;
                }
            } else {
                evt_id = ActorFx_LookupEventId(entry->mask);
            }

            if (evt_id != 0) {
                s32 pos_x_bits;
                s32 pos_y_bits;
                s32 pos_z_bits;

                memcpy(&pos_x_bits, &world_pos.x, sizeof(pos_x_bits));
                memcpy(&pos_y_bits, &world_pos.y, sizeof(pos_y_bits));
                memcpy(&pos_z_bits, &world_pos.z, sizeof(pos_z_bits));
                WorldEvt_Update_0047(actor, evt_id, pos_x_bits, pos_y_bits, pos_z_bits, flag_mode);
            }
        }
    }

    return 0;
}

void ActorFx_Update_0078(void *fx_raw) {
    const ActorFxDesc *fx = fx_raw;
    void *actor_table_raw = kActorTable_0048;
    const ActorFxHandlerPair *const *actor_table = actor_table_raw;
    const ActorFxHandlerPair *handlers = actor_table[fx->table_idx_15];
    void *scene_raw = gSceneRegistry;
    const ActorFxSceneRegistry *scene_reg = scene_raw;
    void *camera_target;
    const ActorFxHandlerPair *pair;

    if (handlers == NULL) {
        return;
    }

    camera_target = gAiState_0051;
    if (gActorFreezeFlag == 0U) {
        ActorFxOpaque *alt_target = (ActorFxOpaque *)(uintptr_t)(u32)gWorldState_0089;

        if (alt_target != NULL) {
            camera_target = alt_target;
        }
    }

    if (scene_reg->mode == ACTOR_FX_SCENE_MODE_ACTIVE) {
        if (fx->render_idx_14 != 0U) {
            void *render_table_raw = kRenderTable_0018;
            const ActorFxRenderEntry *const *render_table = render_table_raw;
            void *boot_table_raw = kBootTable_0028;
            const ActorFxBootSlot *boot_slot = boot_table_raw;
            s32 cam_msg_addr = Camera_Update_0038(
                gWorldState_0088,
                camera_target,
                render_table[fx->render_idx_14]->value,
                boot_slot->value,
                ACTOR_FX_CAM_FOLLOW_DIST
            );

            if (cam_msg_addr != 0) {
                ActorFxCameraMsg *cam_msg = (ActorFxCameraMsg *)(uintptr_t)(u32)cam_msg_addr;

                switch ((u32)fx->flags_0e & ACTOR_FX_FLAG_MSG_MASK) {
                    case ACTOR_FX_MSG_TYPE_1:
                        if (((gActorState_0077 / ACTOR_FX_TIME_DIVISOR_MS) * ACTOR_FX_TIME_DIVISOR_MS) ==
                            ACTOR_FX_TIME_THRESHOLD_MS) {
                            cam_msg->msg_id_40 = ACTOR_FX_MSG_ID_TYPE_1_ALT;
                        } else {
                            cam_msg->msg_id_40 = ACTOR_FX_MSG_ID_TYPE_1_BASE;
                        }
                        break;
                    case ACTOR_FX_MSG_TYPE_2:
                        cam_msg->msg_id_40 = ACTOR_FX_MSG_ID_TYPE_2;
                        break;
                    case ACTOR_FX_MSG_TYPE_3:
                        cam_msg->msg_id_40 = ACTOR_FX_MSG_ID_TYPE_3;
                        break;
                    case ACTOR_FX_MSG_TYPE_4:
                        cam_msg->msg_id_40 = ACTOR_FX_MSG_ID_TYPE_4;
                        break;
                    case ACTOR_FX_MSG_TYPE_5:
                        cam_msg->msg_id_40 = ACTOR_FX_MSG_ID_TYPE_5;
                        break;
                    case ACTOR_FX_MSG_TYPE_6:
                        cam_msg->msg_id_40 = ACTOR_FX_MSG_ID_TYPE_6;
                        break;
                    default:
                        cam_msg->msg_id_40 = 0;
                        break;
                }

                Hud_Update_0114(ACTOR_FX_HUD_ALERT_ID);
            }
        }

        if (fx->ai_id_08 >= 2U) {
            SwarmAi_Update_0080((s32)fx->ai_id_08);
        }
    }

    pair = &handlers[fx->handler_idx_16];
    if ((s32)fx->world_id_0a == gActorState_0076) {
        if (pair->on_match != NULL) {
            ActorFxEventActor *actors = (ActorFxEventActor *)(uintptr_t)(u32)gActorState_0075;
            ActorFxEventActor *actor = &actors[fx->actor_idx_04];

            pair->on_match(actor, actor->weapon_state_150, fx_raw);
        }
    } else if (pair->on_other != NULL) {
        pair->on_other(fx_raw);
    }
}

void SwarmActor_DispatchEffectPrimary(const SwarmActorInstance *actor, u32 flags, u32 extra_param) {
    void *first_handle;
    u32 second_handle;

    if ((actor->status_flags & 0x00080000U) != 0U) {
        return;
    }

    RenderSet_Update_0037(gSceneRegistry, actor, &first_handle, &second_handle);
    if (second_handle != 0U) {
        ActorFx_Update_0094(first_handle, (s32)second_handle, 0, (s32)(flags & 0x00BFDFFFU), (s32)(flags & 0x00400000U), 0x00400000, (s32)extra_param);
    }
}

void SwarmActor_DispatchEffectSecondary(void *target, u32 flags, u32 extra_param) {
    void *first_handle;
    u32 second_handle;

    RenderSet_Update_0036(gSceneRegistry, target, &first_handle, &second_handle);
    if (second_handle != 0U) {
        ActorFx_Update_0094(first_handle, (s32)second_handle, 0, (s32)(flags & 0xC7FFU), (s32)(flags & 0x3800U), 0x3800, (s32)extra_param);
    }
}

void ActorFx_Update_0079(void *fx_raw) {
    ActorFxDesc *fx = fx_raw;
    void *scene_raw = gSceneRegistry;
    const ActorFxSceneRegistry *scene_reg = scene_raw;

    fx->flags_0e = (u16)(fx->flags_0e | ACTOR_FX_FLAG_ACTIVE);
    RenderSet_Update_0025(gSceneRegistry, fx_raw, 1);
    if ((scene_reg->mode == ACTOR_FX_SCENE_MODE_ACTIVE) &&
        ((fx->flags_0e & ACTOR_FX_FLAG_BIT_1) != 0U)) {
        RenderSet_Update_0041(gSceneRegistry, fx_raw);
        return;
    }

    ActorFx_Update_0078(fx_raw);
}

void ActorFx_Get_0080(void *actor_raw) {
    SwarmActorInstance *actor = actor_raw;

    actor->status_flags &= ~ACTOR_FX_STATUS_TOGGLE_MASK;
}

void ActorFx_Update_0081(void *actor_raw) {
    SwarmActorInstance *actor = actor_raw;

    RenderMesh_Update_0026(actor_raw);
    actor->status_flags |= ACTOR_FX_STATUS_TOGGLE_MASK;
}

void ActorFx_Update_0082(s32 actor_addr, void *weapon_state_raw, void *fx_raw) {
    void *scene_raw = gSceneRegistry;
    const ActorFxSceneRegistry *scene_reg = scene_raw;

    (void)weapon_state_raw;
    if (scene_reg->mode == ACTOR_FX_SCENE_MODE_ACTIVE) {
        SwarmAi_Update_0079(actor_addr, fx_raw);
    }
}

void ActorFx_Update_0083(s32 fx_addr) {
    void *scene_raw = gSceneRegistry;
    const ActorFxSceneRegistry *scene_reg = scene_raw;

    if (scene_reg->mode == ACTOR_FX_SCENE_MODE_ACTIVE) {
        ActorFxDesc *fx = (ActorFxDesc *)(uintptr_t)(u32)fx_addr;

        SwarmAi_Update_0079(0, fx);
    }
}

void ActorFx_Update_0084(void *actor_raw, void *weapon_state_raw, void *fx_raw) {
    const ActorFxDesc *fx = fx_raw;

    (void)actor_raw;
    (void)weapon_state_raw;
    Hud_Update_0127((s32)fx->param_06);
    Hud_Update_0131();
}

void ActorFx_Update_0085(void *actor_raw, void *weapon_state_raw, void *fx_raw) {
    const ActorFxDesc *fx = fx_raw;

    (void)actor_raw;
    (void)weapon_state_raw;
    Hud_Update_0114((s16)fx->param_06);
}

void ActorFx_Update_0086(void *actor_raw, void *weapon_state_raw, void *fx_raw) {
    const ActorFxDesc *fx = fx_raw;

    (void)actor_raw;
    (void)weapon_state_raw;
    Hud_Update_0119((s32)fx->param_06);
}

void ActorFx_Update_0087(void *fx_raw) {
    const ActorFxDesc *fx = fx_raw;

    Hud_Update_0127((s32)fx->param_06);
    Hud_Update_0131();
}
