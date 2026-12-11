#ifndef PLAYER_WEAPONS_PART01_H
#define PLAYER_WEAPONS_PART01_H

#include "common.h"
#include "types/swarm_structs.h"

/* Callback signature for post-update pose handlers stored at offset 0x104. */
typedef void (*PlayerWepPostUpdateFn)(void *actor, void *pose, void *ctx);

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerWepFrameTiming {
    u32 header_word; /* TODO: identify header word at 0x00 */
    f32 frame_step;  /* 0x04: per-frame delta time */
} PlayerWepFrameTiming;

STATIC_ASSERT(offsetof(PlayerWepFrameTiming, frame_step) == 0x04U, "PlayerWepFrameTiming frame_step mismatch");

/* Scene registry entry returned by RenderSet_Update_0012. */
typedef struct PlayerWepSceneEntry {
    u8 reserved_00[0x44]; /* TODO: identify fields 0x00-0x43 */
    u32 flags_44;         /* 0x44: primary scene entry flags */
    u8 reserved_48[0x0A]; /* TODO: identify fields 0x48-0x51 */
    u16 flags_52;         /* 0x52: secondary scene entry flags */
} PlayerWepSceneEntry;

STATIC_ASSERT(offsetof(PlayerWepSceneEntry, flags_44) == 0x44U, "PlayerWepSceneEntry flags_44 mismatch");
STATIC_ASSERT(offsetof(PlayerWepSceneEntry, flags_52) == 0x52U, "PlayerWepSceneEntry flags_52 mismatch");

/* Shared 3D vector / raw 32-bit word view at actor offset 0x04. */
typedef union PlayerWepPos {
    Vec3f f;
    s32 raw[3];
} PlayerWepPos;

STATIC_ASSERT(sizeof(PlayerWepPos) == 0x0CU, "PlayerWepPos size mismatch");

/* Actor descriptor block referenced from PlayerWepActor::desc (0x14). */
typedef struct PlayerWepDesc {
    u32 kind_id;          /* 0x00: actor kind identifier */
    u8 reserved_04[0x10]; /* TODO: identify fields 0x04-0x13 */
    u32 flags_14;         /* 0x14: descriptor capability flags (bit 5 skips grid update) */
    u8 reserved_18[0x04]; /* TODO: identify fields 0x18-0x1B */
    void *field_1c;       /* 0x1C: gate/lock handle checked by Update_0011 and Update_0013 */
    s32 evt_flags_20;     /* 0x20: event bitmask forwarded to WorldEvt_Update_0041 */
    u8 reserved_24[0x2C]; /* TODO: identify fields 0x24-0x4F */
    u16 effect_id_50;     /* 0x50: HUD/effect ID dispatched by Update_0012 */
    u8 reserved_52[0x4A]; /* TODO: identify fields 0x52-0x9B */
    u16 event_mask_9c;    /* 0x9C: base-phase animation bitmask */
    u16 event_mask_9e;    /* 0x9E: mid-phase animation bitmask */
    u16 event_mask_a0;    /* 0xA0: upper-phase animation bitmask */
} PlayerWepDesc;

STATIC_ASSERT(offsetof(PlayerWepDesc, kind_id) == 0x00U, "PlayerWepDesc kind_id mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, flags_14) == 0x14U, "PlayerWepDesc flags_14 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepDesc, field_1c) == 0x1CU, "PlayerWepDesc field_1c mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, evt_flags_20) == 0x20U, "PlayerWepDesc evt_flags_20 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, effect_id_50) == 0x50U, "PlayerWepDesc effect_id_50 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, event_mask_9c) == 0x9CU, "PlayerWepDesc event_mask_9c mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, event_mask_9e) == 0x9EU, "PlayerWepDesc event_mask_9e mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, event_mask_a0) == 0xA0U, "PlayerWepDesc event_mask_a0 mismatch");
#endif

/* Per-actor weapon/pose state block passed as p2 (0x154 bytes when inline at actor+0x150). */
typedef struct PlayerWepState {
    u32 state_flags;                        /* 0x00: pose/weapon state bitflags */
    s32 slot_04;                            /* 0x04: active state/slot word */
    u8 reserved_08[0x2C];                   /* TODO: identify fields 0x08-0x33 */
    s8 state_34;                            /* 0x34: weapon/pose state code */
    s8 slot_35;                             /* 0x35: sub-state byte reset to -1 in Update_0014 */
    u8 reserved_36[0x0A];                   /* TODO: identify fields 0x36-0x3F */
    f32 timer_40;                           /* 0x40: pose timer / state duration */
    f32 alert_level_44;                     /* 0x44: proximity alert accumulator */
    u8 reserved_48[0x1C];                   /* TODO: identify fields 0x48-0x63 */
    f32 timer_64;                           /* 0x64: phase countdown timer */
    u8 reserved_68[0x64];                   /* TODO: identify fields 0x68-0xCB */
    s16 anim_tag_cc;                        /* 0xCC: current animation tag */
    s8 anim_slot_ce;                        /* 0xCE: mesh animation slot returned by RenderMesh_Update_0021 */
    s8 anim_done_flag;                      /* 0xCF: non-zero when sequence completes */
    u8 reserved_d0[0x08];                   /* TODO: identify fields 0xD0-0xD7 */
    s32 slot_d8;                            /* 0xD8: counter cleared in Update_0016 */
    u8 reserved_dc[0x28];                   /* TODO: identify fields 0xDC-0x103 */
    PlayerWepPostUpdateFn post_update_fn_104; /* 0x104: post-update callback */
    u8 reserved_108[0x1C];                  /* TODO: identify fields 0x108-0x123 */
    void *partner_actor_124;                /* 0x124: linked partner actor handle */
    u8 reserved_128[0x18];                  /* TODO: identify fields 0x128-0x13F */
    s8 slot_bytes_140[3];                   /* 0x140: per-submode state bytes */
    s8 sub_mode_143;                        /* 0x143: active sub-mode index (0..2) */
    u8 reserved_144[0x10];                  /* TODO: identify fields 0x144-0x153 */
} PlayerWepState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerWepState) == 0x154U, "PlayerWepState size mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, state_flags) == 0x00U, "PlayerWepState state_flags mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_04) == 0x04U, "PlayerWepState slot_04 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, state_34) == 0x34U, "PlayerWepState state_34 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_35) == 0x35U, "PlayerWepState slot_35 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_40) == 0x40U, "PlayerWepState timer_40 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, alert_level_44) == 0x44U, "PlayerWepState alert_level_44 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_64) == 0x64U, "PlayerWepState timer_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, anim_tag_cc) == 0xCCU, "PlayerWepState anim_tag_cc mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, anim_slot_ce) == 0xCEU, "PlayerWepState anim_slot_ce mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, anim_done_flag) == 0xCFU, "PlayerWepState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_d8) == 0xD8U, "PlayerWepState slot_d8 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, post_update_fn_104) == 0x104U, "PlayerWepState post_update_fn_104 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, partner_actor_124) == 0x124U, "PlayerWepState partner_actor_124 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_bytes_140) == 0x140U, "PlayerWepState slot_bytes_140 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, sub_mode_143) == 0x143U, "PlayerWepState sub_mode_143 mismatch");
#endif

/* Actor instance fields accessed by player_weapons_part01 callbacks. */
typedef struct PlayerWepActor {
    u32 reserved_00;          /* TODO: identify header word at 0x00 */
    PlayerWepPos pos;         /* 0x04: world position */
    void *parent_10;          /* 0x10: parent/sector handle */
    PlayerWepDesc *desc;      /* 0x14: actor descriptor pointer */
    u8 reserved_18[0xC8];     /* TODO: identify fields 0x18-0xDF */
    u32 status_flags;         /* 0xE0: actor status bitflags */
    u8 reserved_e4[0x6C];     /* TODO: identify fields 0xE4-0x14F */
    PlayerWepState inline_pose; /* 0x150: inline pose state block */
    u32 flags_2a4;            /* 0x2A4: auxiliary partner/interaction flags */
} PlayerWepActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepActor, pos) == 0x04U, "PlayerWepActor pos mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, parent_10) == 0x10U, "PlayerWepActor parent_10 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, desc) == 0x14U, "PlayerWepActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, status_flags) == 0xE0U, "PlayerWepActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, inline_pose) == 0x150U, "PlayerWepActor inline_pose mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, flags_2a4) == 0x2A4U, "PlayerWepActor flags_2a4 mismatch");
#endif

/* Owner block referenced at offset 0x00 of PlayerWepLightEntry. */
typedef struct PlayerWepLightOwner {
    u8 reserved_00[0x174]; /* TODO: identify fields 0x00-0x173 */
    s32 slot_174;          /* 0x174: primary math parameter passed to Math_Update_0047 */
    s32 slot_178;          /* 0x178: secondary math parameter passed to Math_Update_0043 */
} PlayerWepLightOwner;

STATIC_ASSERT(offsetof(PlayerWepLightOwner, slot_174) == 0x174U, "PlayerWepLightOwner slot_174 mismatch");
STATIC_ASSERT(offsetof(PlayerWepLightOwner, slot_178) == 0x178U, "PlayerWepLightOwner slot_178 mismatch");

/* Frame range descriptor referenced at offset 0x14 of PlayerWepLightEntry. */
typedef struct PlayerWepLightDesc {
    u8 reserved_00[0x18]; /* TODO: identify fields 0x00-0x17 */
    s8 start_frame_18;    /* 0x18: inclusive start frame */
    s8 end_frame_19;      /* 0x19: inclusive end frame */
} PlayerWepLightDesc;

STATIC_ASSERT(offsetof(PlayerWepLightDesc, start_frame_18) == 0x18U, "PlayerWepLightDesc start_frame_18 mismatch");
STATIC_ASSERT(offsetof(PlayerWepLightDesc, end_frame_19) == 0x19U, "PlayerWepLightDesc end_frame_19 mismatch");

/* Keyframe callback context passed as p2 to PlayerWep_Update_0005. */
typedef struct PlayerWepLightEntry {
    PlayerWepLightOwner *owner_00; /* 0x00: owner block holding parameter slots */
    u8 reserved_04[0x10];          /* TODO: identify fields 0x04-0x13 */
    PlayerWepLightDesc *desc_14;   /* 0x14: active frame range descriptor */
    u8 reserved_18[0x78];          /* TODO: identify fields 0x18-0x8F */
    s32 frame_90;                  /* 0x90: current frame index */
} PlayerWepLightEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepLightEntry, owner_00) == 0x00U, "PlayerWepLightEntry owner_00 mismatch");
STATIC_ASSERT(offsetof(PlayerWepLightEntry, desc_14) == 0x14U, "PlayerWepLightEntry desc_14 mismatch");
STATIC_ASSERT(offsetof(PlayerWepLightEntry, frame_90) == 0x90U, "PlayerWepLightEntry frame_90 mismatch");
#endif

#endif /* PLAYER_WEAPONS_PART01_H */
