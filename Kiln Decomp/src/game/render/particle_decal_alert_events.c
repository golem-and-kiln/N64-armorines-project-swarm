/* Particle effect event callbacks for camera messages, decals, HUD alerts, world events, and animations. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/particle_decal_alert_events.h"

#define RENDER_FX_SCALE_A_FACTOR   10.239999771118164f
#define RENDER_FX_SCALE_B_FACTOR   0.003921568859368563f
#define RENDER_FX_HUD_SCALE_BASE   1.0f
#define RENDER_FX_HUD_SCALE_BOOST  2.5f
#define RENDER_FX_Y_RANGE_LIMIT    76.79999828338623
#define RENDER_FX_ANIM_SCALE_ONE   1.0f

void RenderFx_Update_0056(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 table_index
) {
    const RenderFxActor *source = source_raw;
    void *world_raw = gWorldState_0088;
    RenderFxCameraWorldState *cam_world = world_raw;
    void *table_raw = kRenderTable_0018;
    const RenderFxTextTableEntry *const *text_table = table_raw;
    void *camera_target;
    s32 text_val;

    (void)target_raw;
    (void)evt_kind;
    (void)pos_x;
    (void)pos_y;
    (void)pos_z;

    if ((source->kind == RENDER_FX_ACTOR_KIND_PLAYER) &&
        ((source->flags_e0 & RENDER_FX_PLAYER_FLAGS_MASK) != 0U)) {
        camera_target = source->player_ctx->camera_target_574;
    } else {
        camera_target = cam_world->fallback_target;
    }

    text_val = text_table[table_index]->value;
    Camera_Update_0036(gWorldState_0088, (s32)(uintptr_t)camera_target, text_val);
}

void RenderFx_Update_0057(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_arg0,
    s32 fx_arg1
) {
    RenderFx_Update_0033(target_raw, source_raw, evt_kind, pos_x, pos_y, pos_z, fx_arg0, fx_arg1, 1, 0, RENDER_FX_MASK_20);
}

void RenderFx_Update_0058(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_arg0,
    s32 fx_arg1
) {
    RenderFx_Update_0033(target_raw, source_raw, evt_kind, pos_x, pos_y, pos_z, fx_arg0, fx_arg1, 1, 1, RENDER_FX_MASK_20);
}

void RenderFx_Update_0059(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_arg0,
    s32 fx_arg1
) {
    RenderFx_Update_0033(target_raw, source_raw, evt_kind, pos_x, pos_y, pos_z, fx_arg0, fx_arg1, 1, 0, RENDER_FX_MASK_40);
}

void RenderFx_Update_0060(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_arg0,
    s32 fx_arg1
) {
    RenderFx_Update_0033(target_raw, source_raw, evt_kind, pos_x, pos_y, pos_z, fx_arg0, fx_arg1, 1, 1, RENDER_FX_MASK_40);
}

void RenderFx_Update_0061(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_arg0,
    s32 fx_arg1
) {
    RenderFx_Update_0033(target_raw, source_raw, evt_kind, pos_x, pos_y, pos_z, fx_arg0, fx_arg1, 1, 0, RENDER_FX_MASK_80);
}

void RenderFx_Update_0062(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_arg0,
    s32 fx_arg1
) {
    RenderFx_Update_0033(target_raw, source_raw, evt_kind, pos_x, pos_y, pos_z, fx_arg0, fx_arg1, 1, 1, RENDER_FX_MASK_80);
}

void RenderFx_Update_0063(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    u32 lookup_key,
    s32 fx_arg1
) {
    const RenderFxActor *target = target_raw;
    const RenderFxActor *source = source_raw;
    void *fx_pool;
    s16 scale_a_raw;
    u8 scale_b_raw;
    f32 scale_a;
    f32 scale_b;

    (void)evt_kind;

    if ((target->kind == RENDER_FX_ACTOR_KIND_PLAYER) &&
        ((target->flags_e0 & RENDER_FX_PLAYER_FLAGS_MASK) != 0U)) {
        pos_x = 0;
        pos_y = 0;
        pos_z = 0;
        fx_pool = source->player_ctx->fx_state_658->fx_pool;
    } else {
        fx_pool = &gRenderState_0099;
    }

    scale_a_raw = (s16)((u32)fx_arg1 >> 16);
    scale_b_raw = (u8)(((u32)fx_arg1 >> 8) & 0xFFU);
    scale_a = (f32)scale_a_raw * RENDER_FX_SCALE_A_FACTOR;
    scale_b = (f32)scale_b_raw * RENDER_FX_SCALE_B_FACTOR;

    RenderSet_Update_0059(gSceneRegistry, (s32)(uintptr_t)fx_pool, lookup_key, pos_x, pos_y, pos_z, scale_a, scale_b);
}

void RenderFx_Stub_0064(s32 unused) {
    (void)unused;
}

void RenderFx_Update_0065(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    s16 hud_id,
    s32 bit_index
) {
    const RenderFxActor *target = target_raw;
    const RenderFxActor *source = source_raw;
    void *world_raw = gWorldState_0098;
    const RenderFxWorldGate *world_gate = world_raw;
    void *session_raw = gWorldState_0093;
    const RenderFxSessionFlags *session = session_raw;
    f32 hud_scale = RENDER_FX_HUD_SCALE_BASE;
    s32 hud_arg = -1;

    (void)evt_kind;

    if (world_gate->disabled != 0) {
        return;
    }

    switch (source->kind) {
    case RENDER_FX_ACTOR_KIND_NONE:
        if ((s32)target->desc->slot_0e != bit_index) {
            return;
        }
        hud_arg = source->slot_80;
        break;
    case RENDER_FX_ACTOR_KIND_PLAYER:
        if ((source->desc->type_id == (s32)RENDER_FX_ACTOR_KIND_PLAYER) &&
            ((session->flags_00 & RENDER_FX_SESSION_BOOST_BIT) != 0U)) {
            hud_scale = RENDER_FX_HUD_SCALE_BOOST;
        }
        if ((source->mask_15c & (1U << bit_index)) == 0U) {
            return;
        }
        break;
    default:
        break;
    }

    Hud_Update_0113(hud_id, pos_x, pos_y, pos_z, 0, hud_arg, hud_scale);
}

void RenderFx_Update_0066(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    s32 evt_id,
    s32 bit_index
) {
    const RenderFxActor *target = target_raw;
    const RenderFxActor *source = source_raw;

    (void)evt_kind;

    switch (source->kind) {
    case RENDER_FX_ACTOR_KIND_NONE:
        if ((s32)target->sub_kind != bit_index) {
            return;
        }
        break;
    case RENDER_FX_ACTOR_KIND_PLAYER:
        if ((source->mask_15c & (1U << bit_index)) == 0U) {
            return;
        }
        break;
    default:
        break;
    }

    WorldEvt_Update_0047(target_raw, evt_id, pos_x, pos_y, pos_z, 0);
}

void RenderFx_Update_0067(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 fx_arg0,
    s32 fx_arg1
) {
    const RenderFxActor *target = target_raw;
    f32 y_delta = target->pos.y - pos_y;

    if (y_delta < 0.0f) {
        y_delta = -y_delta;
    }

    if ((f64)y_delta <= RENDER_FX_Y_RANGE_LIMIT) {
        RenderFx_Update_0033(target_raw, source_raw, evt_kind, pos_x, pos_y, pos_z, fx_arg0, fx_arg1, 1, 0, RENDER_FX_MASK_40);
    }
}

void RenderFx_Get_0068(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    s32 bit_index
) {
    RenderFxActor *target = target_raw;

    (void)source_raw;
    (void)evt_kind;
    (void)pos_x;
    (void)pos_y;
    (void)pos_z;

    if (target->kind == RENDER_FX_ACTOR_KIND_PLAYER) {
        target->flags_2a4 |= (1U << bit_index);
    }
}

void RenderFx_Get_0069(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    s32 bit_index
) {
    RenderFxActor *target = target_raw;

    (void)source_raw;
    (void)evt_kind;
    (void)pos_x;
    (void)pos_y;
    (void)pos_z;

    if (target->kind == RENDER_FX_ACTOR_KIND_PLAYER) {
        target->flags_2a4 &= ~(1U << bit_index);
    }
}

void RenderFx_Update_0070(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    s32 anim_id,
    f32 scale
) {
    const RenderFxActor *target = target_raw;
    void *attach_ptr = NULL;
    s32 rot_x;
    s32 rot_y;
    s32 rot_z;
    s32 pos_x_bits;
    s32 pos_y_bits;
    s32 pos_z_bits;
    f32 anim_scale;

    (void)source_raw;
    (void)evt_kind;
    (void)pos_x;
    (void)pos_y;
    (void)pos_z;

    if (target->kind == RENDER_FX_ACTOR_KIND_NONE) {
        rot_x = 0;
        rot_y = 0;
        rot_z = 0;
    } else {
        rot_x = target->rot_words[0];
        rot_y = target->rot_words[1];
        rot_z = target->rot_words[2];
    }

    anim_scale = (scale == 0.0f) ? RENDER_FX_ANIM_SCALE_ONE : scale;

    if (target->kind == RENDER_FX_ACTOR_KIND_ATTACH) {
        RenderFxActor *owner = target->owner_114;

        if (owner->desc->type_id == (s32)RENDER_FX_ACTOR_KIND_PLAYER) {
            attach_ptr = owner->attach_298;
        }
    }

    memcpy(&pos_x_bits, &target->pos.x, sizeof(pos_x_bits));
    memcpy(&pos_y_bits, &target->pos.y, sizeof(pos_y_bits));
    memcpy(&pos_z_bits, &target->pos.z, sizeof(pos_z_bits));

    Anim_Update_0042(
        &gRenderState_0105,
        anim_id,
        target->slot_10,
        pos_x_bits,
        pos_y_bits,
        pos_z_bits,
        0,
        rot_x,
        rot_y,
        rot_z,
        anim_scale,
        anim_scale,
        anim_scale,
        attach_ptr
    );
}

void RenderFx_Update_0071(
    void *target_raw,
    void *source_raw,
    s32 evt_kind,
    s32 pos_x,
    s32 pos_y,
    s32 pos_z,
    s16 hud_id,
    s32 pose_state
) {
    const RenderFxActor *target = target_raw;
    const RenderFxActor *source = source_raw;
    void *world_raw = gWorldState_0098;
    const RenderFxWorldGate *world_gate = world_raw;
    void *session_raw = gWorldState_0093;
    const RenderFxSessionFlags *session = session_raw;
    f32 hud_scale = RENDER_FX_HUD_SCALE_BASE;
    s32 hud_arg = -1;

    (void)evt_kind;

    if ((world_gate->disabled != 0) || ((s32)AnimPose_Update_0178(target_raw) != pose_state)) {
        return;
    }

    switch (source->kind) {
    case RENDER_FX_ACTOR_KIND_NONE:
        hud_arg = source->slot_80;
        break;
    case RENDER_FX_ACTOR_KIND_PLAYER:
        if ((target->desc->type_id == (s32)RENDER_FX_ACTOR_KIND_PLAYER) &&
            ((session->flags_00 & RENDER_FX_SESSION_BOOST_BIT) != 0U)) {
            hud_scale = RENDER_FX_HUD_SCALE_BOOST;
        }
        break;
    default:
        break;
    }

    Hud_Update_0113(hud_id, pos_x, pos_y, pos_z, 0, hud_arg, hud_scale);
}
