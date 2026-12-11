#ifndef PLAYER_MOVEMENT_PART13_H
#define PLAYER_MOVEMENT_PART13_H

#include "common.h"
#include "types/swarm_structs.h"

/* Scalar u32 slot overlay for globals declared as u8[0x400] in swarm_globals.h. */
typedef struct PlayerMoveWordSlot {
    u32 value;
} PlayerMoveWordSlot;

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerMoveFrameTiming {
    u32 header_word; /* TODO: identify header word at 0x00 */
    f32 frame_step;  /* 0x04: per-frame delta time */
} PlayerMoveFrameTiming;

STATIC_ASSERT(offsetof(PlayerMoveFrameTiming, frame_step) == 0x04U, "PlayerMoveFrameTiming frame_step mismatch");

/* Global player input/status table overlaid at gPlayerState_0105. */
typedef struct PlayerMoveInputState {
    u16 slot_00;        /* 0x00: active trigger mask 0 */
    u16 reserved_02[2]; /* TODO: identify halfwords 0x02-0x05 */
    u16 slot_06;        /* 0x06: active trigger mask 1 */
    u16 reserved_08[2]; /* TODO: identify halfwords 0x08-0x0B */
    u16 slot_0c;        /* 0x0C: active trigger mask 2 */
} PlayerMoveInputState;

STATIC_ASSERT(offsetof(PlayerMoveInputState, slot_00) == 0x00U, "PlayerMoveInputState slot_00 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveInputState, slot_06) == 0x06U, "PlayerMoveInputState slot_06 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveInputState, slot_0c) == 0x0CU, "PlayerMoveInputState slot_0c mismatch");

/* Animation object info entry returned by SwarmOffsetTable_GetEntry(*handle, 0). */
typedef struct PlayerMoveAnimInfo {
    u8 reserved_00[0x18]; /* TODO: identify fields 0x00-0x17 */
    s8 joint_a_18;        /* 0x18: primary look-at joint index (-1 if none) */
    s8 joint_b_19;        /* 0x19: secondary look-at joint index (-1 if none) */
    s8 joint_count_1a;    /* 0x1A: look-at joint blend count */
} PlayerMoveAnimInfo;

STATIC_ASSERT(offsetof(PlayerMoveAnimInfo, joint_a_18) == 0x18U, "PlayerMoveAnimInfo joint_a_18 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveAnimInfo, joint_b_19) == 0x19U, "PlayerMoveAnimInfo joint_b_19 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveAnimInfo, joint_count_1a) == 0x1AU, "PlayerMoveAnimInfo joint_count_1a mismatch");

/* Shared 3D vector / raw 32-bit word view at actor offset 0x04. */
typedef union PlayerMovePos {
    Vec3f f;
    s32 raw[3];
} PlayerMovePos;

STATIC_ASSERT(sizeof(PlayerMovePos) == 0x0CU, "PlayerMovePos size mismatch");

/* Actor descriptor block referenced from PlayerMoveActor::desc (0x14). */
typedef struct PlayerMoveDesc {
    u32 kind_id;           /* 0x00: actor kind identifier */
    u8 reserved_04[0x10];  /* TODO: identify fields 0x04-0x13 */
    u32 flags_14;          /* 0x14: descriptor capability bitflags */
    u8 reserved_18[0x36];  /* TODO: identify fields 0x18-0x4D */
    u8 low_health_pct_4e;  /* 0x4E: health percentage threshold for state 6 */
    u8 reserved_4f[0x03];  /* TODO: identify bytes 0x4F-0x51 */
    u16 hit_sound_id_52;   /* 0x52: HUD/audio effect ID played on hit */
    u8 reserved_54[0x1C];  /* TODO: identify fields 0x54-0x6F */
    u8 submode_cfg_70[3];  /* 0x70: initial availability flags for sub-modes 0..2 */
    u8 reserved_73[0x13];  /* TODO: identify fields 0x73-0x85 */
    u16 event_mask_86;     /* 0x86: fallback event mask for table 0006 */
    u16 event_mask_88;     /* 0x88: event mask for tables 0076-0078 */
    u8 reserved_8a[0x18];  /* TODO: identify fields 0x8A-0xA1 */
    u16 alert_mode_mask_a2;/* 0xA2: 5-bit-per-submode mask enabling alert event 0x0C */
    u16 reserved_a4;       /* TODO: identify halfword at 0xA4 */
    u16 reaction_mask_a6;  /* 0xA6: 5-bit-per-submode mask enabling reaction event 0x25 */
    u16 reaction_mask_a8;  /* 0xA8: 5-bit-per-submode mask enabling reaction event 0x26 */
} PlayerMoveDesc;

STATIC_ASSERT(offsetof(PlayerMoveDesc, kind_id) == 0x00U, "PlayerMoveDesc kind_id mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, flags_14) == 0x14U, "PlayerMoveDesc flags_14 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, low_health_pct_4e) == 0x4EU, "PlayerMoveDesc low_health_pct_4e mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, hit_sound_id_52) == 0x52U, "PlayerMoveDesc hit_sound_id_52 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, submode_cfg_70) == 0x70U, "PlayerMoveDesc submode_cfg_70 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, event_mask_86) == 0x86U, "PlayerMoveDesc event_mask_86 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, event_mask_88) == 0x88U, "PlayerMoveDesc event_mask_88 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, alert_mode_mask_a2) == 0xA2U, "PlayerMoveDesc alert_mode_mask_a2 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, reaction_mask_a6) == 0xA6U, "PlayerMoveDesc reaction_mask_a6 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, reaction_mask_a8) == 0xA8U, "PlayerMoveDesc reaction_mask_a8 mismatch");

/* Hit zone descriptor referenced at PlayerMoveHitInfo::zone_10 (0x10). */
typedef struct PlayerMoveHitZone {
    u8 reserved_00[0x65]; /* TODO: identify fields 0x00-0x64 */
    u8 flags_65;          /* 0x65: zone hit flags (bits 0..1 type, bit 2 variant) */
} PlayerMoveHitZone;

STATIC_ASSERT(offsetof(PlayerMoveHitZone, flags_65) == 0x65U, "PlayerMoveHitZone flags_65 mismatch");

struct PlayerMoveActor;

/* Entity header for a damage source (direct actor or projectile with owner at 0x114). */
typedef struct PlayerMoveSourceEntity {
    u8 entity_type_00;             /* 0x00: entity class (1 = actor, 2 = projectile) */
    u8 reserved_01[0x03];          /* TODO: identify bytes 0x01-0x03 */
    PlayerMovePos pos;             /* 0x04: world position */
    u8 reserved_10[0x104];         /* TODO: identify fields 0x10-0x113 */
    struct PlayerMoveActor *owner_114; /* 0x114: owning actor for projectile sources */
} PlayerMoveSourceEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveSourceEntity, pos) == 0x04U, "PlayerMoveSourceEntity pos mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSourceEntity, owner_114) == 0x114U, "PlayerMoveSourceEntity owner_114 mismatch");
#endif

/* Damage/hit event packet passed as p3 to PlayerMove_Update_0198. */
typedef struct PlayerMoveHitInfo {
    PlayerMoveSourceEntity *source_00; /* 0x00: attacking entity or projectile */
    s32 damage_04;                     /* 0x04: health damage amount */
    f32 knockback_range_08;            /* 0x08: max distance for knockback vector normalization */
    u32 flags_0c;                      /* 0x0C: damage/dismemberment bitflags */
    const PlayerMoveHitZone *zone_10;  /* 0x10: optional hit zone descriptor */
} PlayerMoveHitInfo;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveHitInfo, damage_04) == 0x04U, "PlayerMoveHitInfo damage_04 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveHitInfo, knockback_range_08) == 0x08U, "PlayerMoveHitInfo knockback_range_08 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveHitInfo, flags_0c) == 0x0CU, "PlayerMoveHitInfo flags_0c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveHitInfo, zone_10) == 0x10U, "PlayerMoveHitInfo zone_10 mismatch");
#endif

/* Alternate actor body fields sharing offset range 0x150-0x2A3 with inline_pose. */
typedef struct PlayerMoveActorExtra {
    u8 reserved_00[0x6C];  /* TODO: identify fields 0x150-0x1BB */
    s32 group_id_1bc;      /* 0x1BC: attacker team/group identifier */
    u8 reserved_70[0x14];  /* TODO: identify fields 0x1C0-0x1D3 */
    s32 group_id_1d4;      /* 0x1D4: defender team/group identifier */
    u8 reserved_88[0xB8];  /* TODO: identify fields 0x1D8-0x28F */
    s8 slot_bytes_290[3];  /* 0x290: per-slot status bytes indexed by slot_idx_293 */
    s8 slot_idx_293;       /* 0x293: active slot index into slot_bytes_290 */
    u8 reserved_144[0x10]; /* TODO: identify fields 0x294-0x2A3 */
} PlayerMoveActorExtra;

STATIC_ASSERT(sizeof(PlayerMoveActorExtra) == 0x154U, "PlayerMoveActorExtra size mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActorExtra, group_id_1bc) == 0x6CU, "PlayerMoveActorExtra group_id_1bc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActorExtra, group_id_1d4) == 0x84U, "PlayerMoveActorExtra group_id_1d4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActorExtra, slot_bytes_290) == 0x140U, "PlayerMoveActorExtra slot_bytes_290 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActorExtra, slot_idx_293) == 0x143U, "PlayerMoveActorExtra slot_idx_293 mismatch");

/* Actor instance fields accessed by player_movement_part13 routines. */
typedef struct PlayerMoveActor {
    u8 entity_type_00;       /* 0x00: entity class identifier */
    u8 reserved_01[0x03];    /* TODO: identify bytes 0x01-0x03 */
    PlayerMovePos pos;       /* 0x04: world position */
    u32 reserved_10;         /* TODO: identify word at 0x10 */
    const PlayerMoveDesc *desc; /* 0x14: pointer to actor descriptor */
    u8 reserved_18[0x18];    /* TODO: identify fields 0x18-0x2F */
    Vec3f vel_30;            /* 0x30: linear velocity cleared in Update_0202 */
    u32 reserved_3c;         /* TODO: identify word at 0x3C */
    Vec3f scale_40;          /* 0x40: world transform scale vector */
    Quat4f orient_quat_4c;   /* 0x4C: base orientation quaternion */
    f32 yaw_5c;              /* 0x5C: heading/yaw angle in radians */
    f32 height_offset_60;    /* 0x60: vertical eye/height offset */
    Matrix4f world_mtx_64;   /* 0x64: world transform matrix */
    u8 reserved_a4[0x0C];    /* TODO: identify fields 0xA4-0xAF */
    s32 anim_rom_addr_b0;    /* 0xB0: ROM address of anim object info table */
    u8 reserved_b4[0x08];    /* TODO: identify fields 0xB4-0xBB */
    s32 anim_rom_size_bc;    /* 0xBC: byte size of anim object info table */
    u32 reserved_c0;         /* TODO: identify word at 0xC0 */
    u16 actor_type_c4;       /* 0xC4: actor type/class ID */
    u8 reserved_c6[0x1A];    /* TODO: identify fields 0xC6-0xDF */
    u32 status_flags;        /* 0xE0: actor status bitflags */
    u8 reserved_e4[0x6C];    /* TODO: identify fields 0xE4-0x14F */
    union {
        u8 inline_pose[0x154];    /* 0x150: embedded pose/movement state block */
        PlayerMoveActorExtra extra; /* 0x150: actor-specific team/slot fields */
    } body;
    u32 flags_2a4;           /* 0x2A4: auxiliary actor flags */
} PlayerMoveActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, pos) == 0x04U, "PlayerMoveActor pos mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, desc) == 0x14U, "PlayerMoveActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, vel_30) == 0x30U, "PlayerMoveActor vel_30 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, scale_40) == 0x40U, "PlayerMoveActor scale_40 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, orient_quat_4c) == 0x4CU, "PlayerMoveActor orient_quat_4c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, yaw_5c) == 0x5CU, "PlayerMoveActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, height_offset_60) == 0x60U, "PlayerMoveActor height_offset_60 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, world_mtx_64) == 0x64U, "PlayerMoveActor world_mtx_64 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, anim_rom_addr_b0) == 0xB0U, "PlayerMoveActor anim_rom_addr_b0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, anim_rom_size_bc) == 0xBCU, "PlayerMoveActor anim_rom_size_bc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, actor_type_c4) == 0xC4U, "PlayerMoveActor actor_type_c4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, status_flags) == 0xE0U, "PlayerMoveActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, body) == 0x150U, "PlayerMoveActor body mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, flags_2a4) == 0x2A4U, "PlayerMoveActor flags_2a4 mismatch");
#endif

/* Per-actor movement/AI state block passed as p2. */
typedef struct PlayerMoveState {
    u32 state_flags;                    /* 0x00: movement/combat state bitflags */
    s32 health_04;                      /* 0x04: current health points */
    s32 max_health_08;                  /* 0x08: maximum health points */
    u8 reserved_0c[0x18];               /* TODO: identify fields 0x0C-0x23 */
    f32 look_yaw_24;                    /* 0x24: smoothed per-joint look-at yaw */
    f32 look_pitch_28;                  /* 0x28: smoothed per-joint look-at pitch */
    void *table_2c;                     /* 0x2C: behavior/state dispatch table pointer */
    u32 reserved_30;                    /* TODO: identify word at 0x30 */
    s8 state_34;                        /* 0x34: current movement/AI state code */
    u8 reserved_35[0x02];               /* TODO: identify bytes 0x35-0x36 */
    s8 alert_state_37;                  /* 0x37: alert tier (0 = idle, 1..2 = alerted) */
    u32 reserved_38;                    /* TODO: identify word at 0x38 */
    u32 flags_3c;                       /* 0x3C: secondary behavior bitflags */
    f32 timer_40;                       /* 0x40: state elapsed timer */
    f32 alert_timer_44;                 /* 0x44: alert duration countdown timer */
    u8 reserved_48[0x3C];               /* TODO: identify fields 0x48-0x83 */
    PlayerMoveActor *target_entity_84;  /* 0x84: primary tracked target actor */
    u32 reserved_88;                    /* TODO: identify word at 0x88 */
    PlayerMoveActor *secondary_target_8c; /* 0x8C: secondary tracked target actor */
    u8 reserved_90[0x08];               /* TODO: identify fields 0x90-0x97 */
    s8 patrol_active_98;                /* 0x98: non-zero when patrol waypoint lookup is active */
    u8 patrol_group_99;                 /* 0x99: patrol route group index */
    s16 patrol_node_9a;                 /* 0x9A: current patrol waypoint node index */
    u8 reserved_9c[0x33];               /* TODO: identify fields 0x9C-0xCE */
    s8 anim_done_flag;                  /* 0xCF: non-zero when active sequence finished */
    u8 damage_accum_d0;                 /* 0xD0: accumulated hit damage byte */
    u8 reserved_d1[0x02];               /* TODO: identify bytes 0xD1-0xD2 */
    s8 sound_cooldown_d3;               /* 0xD3: hit sound cooldown counter */
    u8 reserved_d4[0x2C];               /* TODO: identify fields 0xD4-0xFF */
    void *update_fn_100;                /* 0x100: primary update callback */
    void *post_update_fn_104;           /* 0x104: actor-type post-update callback */
    void *hit_fn_108;                   /* 0x108: damage reaction callback */
    void *cleanup_fn_10c;               /* 0x10C: cleanup/death callback */
    void *action_fn_110;                /* 0x110: action dispatch callback */
    void *matrix_fn_114;                /* 0x114: world matrix build callback */
    void *keyframe_fn_118;              /* 0x118: animation keyframe callback */
    f32 pitch_11c;                      /* 0x11C: local tilt pitch angle */
    f32 roll_120;                       /* 0x120: local tilt roll angle */
    void *partner_actor_124;            /* 0x124: linked partner actor handle */
    s32 slot_128;                       /* 0x128: cleared state word */
    f32 scale_12c;                      /* 0x12C: initialized to 1.0f */
    s32 slot_130;                       /* 0x130: cleared state word */
    s32 slot_134;                       /* 0x134: cleared state word */
    s32 slot_138;                       /* 0x138: cleared state word */
    f32 idle_timer_13c;                 /* 0x13C: sub-mode transition countdown timer */
    s8 submode_avail_140[3];            /* 0x140: availability flags for sub-modes 0..2 */
    s8 sub_mode_143;                    /* 0x143: active movement sub-mode (0..2) */
    f32 timer_144;                      /* 0x144: auxiliary timer 0 */
    f32 timer_148;                      /* 0x148: auxiliary timer 1 */
    u8 reserved_14c[0x08];              /* TODO: identify fields 0x14C-0x153 */
} PlayerMoveState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerMoveState) == 0x154U, "PlayerMoveState size mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, look_yaw_24) == 0x24U, "PlayerMoveState look_yaw_24 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, table_2c) == 0x2CU, "PlayerMoveState table_2c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, state_34) == 0x34U, "PlayerMoveState state_34 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, alert_state_37) == 0x37U, "PlayerMoveState alert_state_37 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, flags_3c) == 0x3CU, "PlayerMoveState flags_3c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, alert_timer_44) == 0x44U, "PlayerMoveState alert_timer_44 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, target_entity_84) == 0x84U, "PlayerMoveState target_entity_84 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, secondary_target_8c) == 0x8CU, "PlayerMoveState secondary_target_8c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, patrol_active_98) == 0x98U, "PlayerMoveState patrol_active_98 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, anim_done_flag) == 0xCFU, "PlayerMoveState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, sound_cooldown_d3) == 0xD3U, "PlayerMoveState sound_cooldown_d3 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, update_fn_100) == 0x100U, "PlayerMoveState update_fn_100 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, keyframe_fn_118) == 0x118U, "PlayerMoveState keyframe_fn_118 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, idle_timer_13c) == 0x13CU, "PlayerMoveState idle_timer_13c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, sub_mode_143) == 0x143U, "PlayerMoveState sub_mode_143 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, timer_148) == 0x148U, "PlayerMoveState timer_148 mismatch");
#endif

#endif /* PLAYER_MOVEMENT_PART13_H */
