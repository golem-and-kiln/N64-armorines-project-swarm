/* World event timers, actor angle/distance queries, decal triggers, and HUD sound dispatch. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/world_event_timers_decals.h"

/* Converts an IEEE-754 float value into its raw 32-bit integer representation. */
static s32 WorldEvt_FloatToBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

/* Populates a 0x44-byte event spawn descriptor from an actor's current world position. */
static void WorldEvt_InitSpawnInfo(WorldEvtSpawnInfo *info, const WorldEvtActor *actor) {
    info->kind_00 = WORLD_EVT_SPAWN_KIND_DEFAULT;
    info->target_bits_04 = 0;
    info->yaw_delta_bits_08 = 0;
    info->pos_0c = actor->pos;
    info->vel_18.x = 0.0f;
    info->vel_18.y = 0.0f;
    info->vel_18.z = 0.0f;
    info->dist_3d_bits_24 = 0;
    info->ground_pos_28.x = actor->pos.x;
    info->ground_pos_28.y = 0.0f;
    info->ground_pos_28.z = actor->pos.z;
    info->ground_vel_34.x = 0.0f;
    info->ground_vel_34.y = 0.0f;
    info->ground_vel_34.z = 0.0f;
    info->dist_xz_bits_40 = 0;
}

/* Resolves the HUD sound owner identifier from an actor's active_type tag. */
static s32 WorldEvt_ResolveSoundOwner(const WorldEvtActor *actor, s32 fallback) {
    if (actor->active_type == WORLD_EVT_ACTOR_TYPE_NONE) {
        return actor->owner_80;
    }
    if (actor->active_type < WORLD_EVT_ACTOR_TYPE_OBJ) {
        return (s32)(uintptr_t)actor;
    }
    return fallback;
}

void WorldEvt_Update_0037(void *actor_raw, void *state_raw, void *spawn_pair_raw,
                          s32 dispatch_secondary, s32 dispatch_primary, f32 y_offset) {
    WorldEvtActor *actor = actor_raw;
    WorldEvtPoseState *state = state_raw;
    WorldEvtSpawnPair *spawn_pair = spawn_pair_raw;
    const void *cam_timing_raw = kCameraTable_0008;
    const WorldEvtCameraTiming *cam_timing = cam_timing_raw;

    if (state->timer_80 > 0.0f) {
        f32 next_timer = state->timer_80 - cam_timing->delta_time;

        state->timer_80 = next_timer;
        if (next_timer <= 0.0f) {
            state->forced_target_7c = 0;
            state->timer_80 = 0.0f;
        }
    }

    if (dispatch_secondary != 0) {
        WorldEvt_Dispatch_0021(actor_raw, state_raw, state->evt_id_8c,
                               (s32)(uintptr_t)&spawn_pair->secondary);
    } else {
        WorldEvt_InitSpawnInfo(&spawn_pair->secondary, actor);
    }

    if (dispatch_primary != 0) {
        actor->pos.y += y_offset;
        WorldEvt_Dispatch_0022(actor_raw, state_raw, state->evt_id_84, &spawn_pair->primary);
        actor->pos.y -= y_offset;
        return;
    }

    WorldEvt_InitSpawnInfo(&spawn_pair->primary, actor);
}

void WorldEvt_Update_0038(s32 actor_addr, void *state_raw) {
    WorldEvtPoseState *state = state_raw;

    if (PlayerMove_Get_0097() != 0) {
        const WorldEvtPlayerTarget *target =
            PlayerMove_Update_0096(actor_addr + (s32)offsetof(WorldEvtActor, pos), 1);

        if (target != NULL) {
            state->target_x_dc = target->pos_x_04;
            state->target_y_e0 = target->pos_y_08;
            state->target_z_e4 = target->pos_z_0c;
            state->evt_id_8c = 0;
            state->evt_id_84 = 0;
            state->target_handle_e8 = target->handle_10;
            return;
        }
    }

    state->target_handle_e8 = 0;
}

f32 WorldEvt_Update_0039(void *actor_raw, f32 target_x, f32 target_y, f32 target_z) {
    const WorldEvtActor *actor = actor_raw;
    f32 dx = target_x - actor->pos.x;
    f32 dz = target_z - actor->pos.z;
    f32 dist = sqrtf((dx * dx) + (dz * dz));
    f32 angle = 0.0f;

    (void)target_y;

    if (dist != 0.0f) {
        f32 sin_yaw = sinf(actor->yaw_5c);
        f32 neg_cos_yaw = -cosf(actor->yaw_5c);
        f32 clamped_dot = ((dx * (-sin_yaw)) + (dz * neg_cos_yaw)) / dist;

        if (clamped_dot > 1.0f) {
            clamped_dot = 1.0f;
        } else if (clamped_dot < -1.0f) {
            clamped_dot = -1.0f;
        }

        angle = Math_Calc_0059(clamped_dot);
        if (((dx * neg_cos_yaw) + (dz * sin_yaw)) <= 0.0f) {
            angle = -angle;
        }
    }

    return angle;
}

void WorldEvt_Update_0040(void *actor_raw, f32 delta_yaw) {
    WorldEvtActor *actor = actor_raw;

    actor->yaw_5c += delta_yaw;
    Math_Calc_0051(&actor->yaw_5c);
}

void WorldEvt_Update_0041(void *actor_raw, void *flags_raw, s32 guard_mask, s32 event_mask) {
    const WorldEvtActor *actor = actor_raw;
    u32 *flags_ptr = flags_raw;
    u32 current_flags = *flags_ptr;

    if ((current_flags & (u32)guard_mask) == 0U) {
        const void *table_raw = kWorldTable_0013;
        const WorldEvtDecalEntry *entry = table_raw;

        *flags_ptr = current_flags | (u32)guard_mask;
        while (entry->mask != 0U) {
            if (((u32)event_mask & entry->mask) != 0U) {
                f32 scale = Math_Update_0064(WORLD_EVT_DECAL_SCALE_MIN, WORLD_EVT_DECAL_SCALE_MAX);
                s32 pos_x_bits = WorldEvt_FloatToBits(actor->pos.x);
                s32 pos_y_bits = WorldEvt_FloatToBits(actor->pos.y);
                s32 pos_z_bits = WorldEvt_FloatToBits(actor->pos.z);

                AnimPose_Update_0177(actor_raw, pos_x_bits, pos_y_bits, pos_z_bits,
                                     entry->decal_id, scale);
            }
            entry++;
        }
    }
}

void WorldEvt_Stub_0042(void *cursor_raw, s32 seq_addr) {
    WorldEvtScriptCursor *cursor = cursor_raw;
    const s16 *seq_ptr = (const s16 *)(uintptr_t)(u32)seq_addr;

    cursor->start_00 = seq_ptr;
    cursor->cursor_04 = seq_ptr;
}

s16 WorldEvt_Get_0043(void *cursor_raw) {
    WorldEvtScriptCursor *cursor = cursor_raw;
    const s16 *cur = cursor->cursor_04;
    s16 value = *cur;

    cur++;
    cursor->cursor_04 = cur;
    if (*cur == -1) {
        cursor->cursor_04 = cursor->start_00;
    }

    return value;
}

void WorldEvt_Get_0044(void *actor_raw, void *state_raw, void *evt_data_raw) {
    const WorldEvtPoseState *state = state_raw;
    WorldEvtCallbackFn callback = state->on_event_108;

    if (callback != NULL) {
        callback(actor_raw, state_raw, evt_data_raw);
    }
}

f32 WorldEvt_Update_0045(void *actor_raw, f32 target_x, f32 target_y, f32 target_z) {
    WorldEvtActor *actor = actor_raw;
    Vec3f delta;
    f32 adjusted_dy;

    delta.x = target_x;
    delta.y = target_y;
    delta.z = target_z;
    Math_Calc_0007(&delta, &delta, &actor->pos);
    adjusted_dy = delta.y - actor->offset_y_60;
    return (delta.x * delta.x) + (adjusted_dy * adjusted_dy) + (delta.z * delta.z);
}

f32 WorldEvt_Calc_0046(void *actor_raw, f32 target_x, s32 unused_y, f32 target_z) {
    const WorldEvtActor *actor = actor_raw;
    f32 dx = target_x - actor->pos.x;
    f32 dz = target_z - actor->pos.z;

    (void)unused_y;
    return (dx * dx) + (dz * dz);
}

void WorldEvt_Update_0047(void *actor_raw, s32 effect_group_id, s32 pos_x_bits,
                          s32 pos_y_bits, s32 pos_z_bits, s32 unused_param) {
    WorldEvtActor *actor = actor_raw;
    s32 rot_x_bits = 0;
    s32 rot_y_bits = 0;
    s32 rot_z_bits = 0;
    Quat4f orient_quat;
    s32 attach_actor = 0;
    s32 dl_mode = WORLD_EVT_DL_MODE_DEFAULT;

    (void)unused_param;

    orient_quat.x = 0.0f;
    orient_quat.y = 0.0f;
    orient_quat.z = 0.0f;
    orient_quat.w = 1.0f;

    switch (actor->active_type) {
    case WORLD_EVT_ACTOR_TYPE_NONE:
    case WORLD_EVT_ACTOR_TYPE_ALT:
        break;

    case WORLD_EVT_ACTOR_TYPE_MESH:
        rot_x_bits = actor->rot_bits_18[0];
        rot_y_bits = actor->rot_bits_18[1];
        rot_z_bits = actor->rot_bits_18[2];
        RenderMesh_Update_0028(&orient_quat, actor_raw);
        attach_actor = actor->attach_actor_1d4;
        if (RenderMesh_Update_0061(actor_raw) == WORLD_EVT_MESH_ALT_STATE) {
            dl_mode = WORLD_EVT_DL_MODE_ALT;
        }
        break;

    case WORLD_EVT_ACTOR_TYPE_OBJ:
        rot_x_bits = actor->rot_bits_18[0];
        rot_y_bits = actor->rot_bits_18[1];
        rot_z_bits = actor->rot_bits_18[2];
        WorldObj_Update_0022(&orient_quat, actor_raw);
        break;

    default:
        break;
    }

    RenderDl_Dispatch_0014(
        &gAnimState_0040,
        actor_raw,
        (s32)(uintptr_t)actor_raw,
        0,
        attach_actor,
        effect_group_id,
        rot_x_bits,
        rot_y_bits,
        rot_z_bits,
        WorldEvt_FloatToBits(orient_quat.x),
        WorldEvt_FloatToBits(orient_quat.y),
        WorldEvt_FloatToBits(orient_quat.z),
        WorldEvt_FloatToBits(orient_quat.w),
        pos_x_bits,
        pos_y_bits,
        pos_z_bits,
        actor->sector_10,
        -1,
        dl_mode
    );
}

void WorldEvt_Stub_0048(s32 unused_a, s32 unused_b) {
    (void)unused_a;
    (void)unused_b;
}

void WorldEvt_Update_0049(void *actor_raw, void *state_raw, s32 sound_id) {
    WorldEvtActor *actor = actor_raw;
    WorldEvtPoseState *state = state_raw;
    WorldEvtSoundHandle *handle = state->sound_handle_fc;
    s32 owner_param;

    if (handle != NULL) {
        if (handle->sound_id_0c == sound_id) {
            return;
        }
        Hud_Update_0145(SwarmAudio_GetStateBuffer(), (s32)(uintptr_t)handle);
    }

    owner_param = WorldEvt_ResolveSoundOwner(actor, -1);
    state->sound_handle_fc = Hud_Update_0143(
        SwarmAudio_GetStateBuffer(),
        sound_id,
        &actor->pos,
        &actor->pos,
        owner_param
    );
}

void WorldEvt_Update_0050(void *actor_raw, void *state_raw) {
    const WorldEvtActor *actor = actor_raw;
    WorldEvtPoseState *state = state_raw;
    s32 owner_param = WorldEvt_ResolveSoundOwner(actor, 0);

    if (state->sound_handle_fc != NULL) {
        Hud_Update_0120(owner_param);
        if (state->sound_handle_fc != NULL) {
            Hud_Update_0145(SwarmAudio_GetStateBuffer(), (s32)(uintptr_t)state->sound_handle_fc);
            state->sound_handle_fc = NULL;
        }
    }
}

void WorldEvt_Update_0051(s32 source_addr, s32 unused_param, s32 actor_addr,
                          s32 ref_addr, s32 out_pos_addr, s32 out_sector_addr) {
    void *source_raw = (WorldEvtActor *)(uintptr_t)(u32)source_addr;
    WorldEvtActor *actor = (WorldEvtActor *)(uintptr_t)(u32)actor_addr;
    WorldEvtActor *ref_actor = (WorldEvtActor *)(uintptr_t)(u32)ref_addr;
    void *out_pos_raw = (Vec3f *)(uintptr_t)(u32)out_pos_addr;
    void *out_sector_raw = (WorldEvtSectorSlot *)(uintptr_t)(u32)out_sector_addr;
    Vec3f push_dir;
    Vec3f target_pos;
    f32 push_dist;

    (void)unused_param;

    if (ref_actor != NULL) {
        Math_Calc_0007(&push_dir, &actor->pos, &ref_actor->pos);
        push_dir.y = 0.0f;
        Math_Update_0011(&push_dir);
    } else {
        push_dir.x = 0.0f;
        push_dir.y = 0.0f;
        push_dir.z = 0.0f;
    }

    push_dist = AnimPose_Dispatch_0120(actor) + AnimPose_Dispatch_0120(source_raw) +
                WORLD_EVT_PUSH_OFFSET;
    Math_Calc_0008(&push_dir, &push_dir, push_dist);
    Math_Calc_0006(&target_pos, &actor->pos, &push_dir);
    AnimPose_Update_0171(actor, target_pos.x, target_pos.y, target_pos.z,
                         out_pos_raw, out_sector_raw, 0, 0);
}

void WorldEvt_Get_0052(void *actor_raw, void *unused_state_raw, void *spawn_info_raw) {
    const WorldEvtActor *actor = actor_raw;
    WorldEvtSpawnInfo *spawn_info = spawn_info_raw;

    (void)unused_state_raw;
    WorldEvt_InitSpawnInfo(spawn_info, actor);
}
