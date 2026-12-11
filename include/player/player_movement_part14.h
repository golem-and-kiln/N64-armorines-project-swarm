#ifndef PLAYER_MOVEMENT_PART14_H
#define PLAYER_MOVEMENT_PART14_H

#include "common.h"
#include "types/swarm_structs.h"

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerMoveFrameTiming {
    u32 word_00;    /* TODO: identify header word at 0x00 */
    f32 frame_step; /* 0x04: per-frame delta time */
} PlayerMoveFrameTiming;

STATIC_ASSERT(offsetof(PlayerMoveFrameTiming, frame_step) == 0x04U, "PlayerMoveFrameTiming frame_step mismatch");

/* Generic actor/state update callback signature. */
typedef void (*PlayerMoveCallbackFn)(void *actor, void *state);

/* Behavior mode handler entry indexed through kPlayerTable_0085. */
typedef struct PlayerMoveModeHandler {
    PlayerMoveCallbackFn on_enter;  /* 0x00: called when table_2c changes */
    PlayerMoveCallbackFn on_update; /* 0x04: called every frame */
    void *table_submode_0;          /* 0x08: dispatch table for sub-mode 0 */
    void *table_submode_1;          /* 0x0C: dispatch table for sub-mode 1 */
    void *table_submode_2;          /* 0x10: dispatch table for sub-mode 2 */
} PlayerMoveModeHandler;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveModeHandler, on_update) == 0x04U, "PlayerMoveModeHandler on_update mismatch");
STATIC_ASSERT(offsetof(PlayerMoveModeHandler, table_submode_0) == 0x08U, "PlayerMoveModeHandler table_submode_0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveModeHandler, table_submode_1) == 0x0CU, "PlayerMoveModeHandler table_submode_1 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveModeHandler, table_submode_2) == 0x10U, "PlayerMoveModeHandler table_submode_2 mismatch");
#endif

/* Active state descriptor referenced from PlayerMoveState::active_state_30 (0x30). */
typedef struct PlayerMoveStateDesc {
    u8 reserved_00[0x08];           /* TODO: identify fields 0x00-0x07 */
    PlayerMoveCallbackFn on_update; /* 0x08: per-frame active state callback */
    u8 reserved_0c[0x08];           /* TODO: identify fields 0x0C-0x13 */
    f32 duration_14;                /* 0x14: state timer/duration copied to timer_c8 */
} PlayerMoveStateDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveStateDesc, on_update) == 0x08U, "PlayerMoveStateDesc on_update mismatch");
STATIC_ASSERT(offsetof(PlayerMoveStateDesc, duration_14) == 0x14U, "PlayerMoveStateDesc duration_14 mismatch");
#endif

/* Patrol waypoint node descriptor returned by SwarmCommand_Dispatch. */
typedef struct PlayerMovePatrolNode {
    u8 reserved_00[0x14];        /* TODO: identify fields 0x00-0x13 */
    u16 flags_14;                /* 0x14: waypoint flags (bit 0 triggers event 0x0B) */
    u16 primary_event_mask_16;   /* 0x16: event mask for tables 0006-0008 */
    u16 secondary_event_mask_18; /* 0x18: event mask for tables 0009-0011 */
} PlayerMovePatrolNode;

STATIC_ASSERT(offsetof(PlayerMovePatrolNode, flags_14) == 0x14U, "PlayerMovePatrolNode flags_14 mismatch");
STATIC_ASSERT(offsetof(PlayerMovePatrolNode, primary_event_mask_16) == 0x16U, "PlayerMovePatrolNode primary_event_mask_16 mismatch");
STATIC_ASSERT(offsetof(PlayerMovePatrolNode, secondary_event_mask_18) == 0x18U, "PlayerMovePatrolNode secondary_event_mask_18 mismatch");

/* Actor descriptor block referenced from PlayerMoveActor::desc (0x14). */
typedef struct PlayerMoveDesc {
    u32 kind_id;           /* 0x00: actor kind identifier (1 = player) */
    u8 reserved_04[0x10];  /* TODO: identify fields 0x04-0x13 */
    u32 flags_14;          /* 0x14: descriptor capability bitflags */
    u8 reserved_18[0x10];  /* TODO: identify fields 0x18-0x27 */
    f32 arrival_radius_28; /* 0x28: base arrival radius scaled by 1/3 */
    u8 reserved_2c[0x2C];  /* TODO: identify fields 0x2C-0x57 */
    f32 attack_range_58;   /* 0x58: max secondary distance for event 0x0E */
    f32 attack_range_5c;   /* 0x5C: target secondary distance band for event 0x0F */
    f32 attack_range_60;   /* 0x60: target secondary distance band for event 0x10 */
    f32 attack_range_64;   /* 0x64: max primary distance for event 0x12 */
    f32 attack_range_68;   /* 0x68: max primary distance for event 0x11 */
    f32 turn_rate_6c;      /* 0x6C: base angular turn rate */
    u8 reserved_70[0x1C];  /* TODO: identify fields 0x70-0x8B */
    u16 mode_mask_8c;      /* 0x8C: 5-bit-per-submode mask enabling turn checks */
    u16 attack_mask_8e;    /* 0x8E: 5-bit-per-submode mask enabling event 0x0E */
    u16 attack_mask_90;    /* 0x90: 5-bit-per-submode mask enabling event 0x0F */
    u16 attack_mask_92;    /* 0x92: 5-bit-per-submode mask enabling event 0x10 */
    u16 attack_mask_94;    /* 0x94: 5-bit-per-submode mask enabling event 0x12 */
    u16 attack_mask_96;    /* 0x96: 5-bit-per-submode mask enabling event 0x11 */
    u16 override_mask_98;  /* 0x98: 5-bit-per-submode mask enabling event 0x13 */
} PlayerMoveDesc;

STATIC_ASSERT(offsetof(PlayerMoveDesc, kind_id) == 0x00U, "PlayerMoveDesc kind_id mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, flags_14) == 0x14U, "PlayerMoveDesc flags_14 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, arrival_radius_28) == 0x28U, "PlayerMoveDesc arrival_radius_28 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, attack_range_58) == 0x58U, "PlayerMoveDesc attack_range_58 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, attack_range_5c) == 0x5CU, "PlayerMoveDesc attack_range_5c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, attack_range_60) == 0x60U, "PlayerMoveDesc attack_range_60 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, attack_range_64) == 0x64U, "PlayerMoveDesc attack_range_64 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, attack_range_68) == 0x68U, "PlayerMoveDesc attack_range_68 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, turn_rate_6c) == 0x6CU, "PlayerMoveDesc turn_rate_6c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, mode_mask_8c) == 0x8CU, "PlayerMoveDesc mode_mask_8c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, attack_mask_8e) == 0x8EU, "PlayerMoveDesc attack_mask_8e mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, attack_mask_90) == 0x90U, "PlayerMoveDesc attack_mask_90 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, attack_mask_92) == 0x92U, "PlayerMoveDesc attack_mask_92 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, attack_mask_94) == 0x94U, "PlayerMoveDesc attack_mask_94 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, attack_mask_96) == 0x96U, "PlayerMoveDesc attack_mask_96 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveDesc, override_mask_98) == 0x98U, "PlayerMoveDesc override_mask_98 mismatch");

/* Actor instance fields accessed by player_movement_part14 routines. */
typedef struct PlayerMoveActor {
    u8 reserved_00[0x04];       /* TODO: identify bytes 0x00-0x03 */
    Vec3f pos;                  /* 0x04: world position */
    u32 reserved_10;            /* TODO: identify word at 0x10 */
    const PlayerMoveDesc *desc; /* 0x14: pointer to actor descriptor */
    u32 reserved_18;            /* TODO: identify word at 0x18 */
    f32 vel_y_1c;               /* 0x1C: vertical movement velocity */
    u8 reserved_20[0xC0];       /* TODO: identify fields 0x20-0xDF */
    u32 status_flags;           /* 0xE0: actor status bitflags */
    u8 reserved_e4[0xA0];       /* TODO: identify fields 0xE4-0x183 */
    s8 pose_state_184;          /* 0x184: embedded pose state code (0x3D = target inactive) */
    u8 reserved_185[0x4F];      /* TODO: identify fields 0x185-0x1D3 */
    s32 group_id_1d4;           /* 0x1D4: team/group identifier */
} PlayerMoveActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, pos) == 0x04U, "PlayerMoveActor pos mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, desc) == 0x14U, "PlayerMoveActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, vel_y_1c) == 0x1CU, "PlayerMoveActor vel_y_1c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, status_flags) == 0xE0U, "PlayerMoveActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, pose_state_184) == 0x184U, "PlayerMoveActor pose_state_184 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, group_id_1d4) == 0x1D4U, "PlayerMoveActor group_id_1d4 mismatch");
#endif

/* Entity header for a sound/alert source (direct entity or projectile with owner at 0x114). */
typedef struct PlayerMoveSourceEntity {
    u8 reserved_00[0x04];       /* TODO: identify bytes 0x00-0x03 */
    Vec3f pos;                  /* 0x04: source world position */
    u8 reserved_10[0x104];      /* TODO: identify fields 0x10-0x113 */
    PlayerMoveActor *owner_114; /* 0x114: owning actor when source is a projectile */
} PlayerMoveSourceEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveSourceEntity, pos) == 0x04U, "PlayerMoveSourceEntity pos mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSourceEntity, owner_114) == 0x114U, "PlayerMoveSourceEntity owner_114 mismatch");
#endif

/* Per-actor movement/AI state block passed as p2. */
typedef struct PlayerMoveState {
    u32 state_flags;                            /* 0x00: movement/combat state bitflags */
    s32 health_04;                              /* 0x04: current health points */
    u8 reserved_08[0x24];                       /* TODO: identify fields 0x08-0x2B */
    void *table_2c;                             /* 0x2C: behavior/state dispatch table pointer */
    const PlayerMoveStateDesc *active_state_30; /* 0x30: active state descriptor */
    s8 state_34;                                /* 0x34: current movement/AI state code */
    s8 blend_flag_35;                           /* 0x35: blend/previous-state slot */
    u8 reserved_36;                             /* TODO: identify byte at 0x36 */
    s8 alert_state_37;                          /* 0x37: alert tier (0 = idle, 1..2 = alerted) */
    u32 reserved_38;                            /* TODO: identify word at 0x38 */
    u32 flags_3c;                               /* 0x3C: secondary behavior bitflags */
    f32 timer_40;                               /* 0x40: state elapsed timer */
    f32 alert_timer_44;                         /* 0x44: alert duration countdown timer */
    u8 reserved_48[0x0C];                       /* TODO: identify fields 0x48-0x53 */
    f32 move_target_x_54;                       /* 0x54: movement target X coordinate */
    f32 reserved_58;                            /* TODO: identify float at 0x58 */
    f32 move_target_z_5c;                       /* 0x5C: movement target Z coordinate */
    u8 reserved_60[0x08];                       /* TODO: identify fields 0x60-0x67 */
    f32 chase_timer_68;                         /* 0x68: chase timeout elapsed timer */
    u8 reserved_6c[0x18];                       /* TODO: identify fields 0x6C-0x83 */
    PlayerMoveActor *target_entity_84;          /* 0x84: primary tracked target actor */
    u8 reserved_88[0x10];                       /* TODO: identify fields 0x88-0x97 */
    SwarmCommandPacket patrol_cmd_98;           /* 0x98: patrol route command packet */
    u8 reserved_9c[0x08];                       /* TODO: identify fields 0x9C-0xA3 */
    f32 saved_pos_x_a4;                         /* 0xA4: saved anchor X coordinate */
    f32 reserved_a8;                            /* TODO: identify float at 0xA8 */
    f32 saved_pos_z_ac;                         /* 0xAC: saved anchor Z coordinate */
    u8 reserved_b0[0x18];                       /* TODO: identify fields 0xB0-0xC7 */
    f32 timer_c8;                               /* 0xC8: override state timer */
    u16 anim_tag_cc;                            /* 0xCC: animation tag value */
    u8 reserved_ce;                             /* TODO: identify byte at 0xCE */
    s8 anim_done_flag;                          /* 0xCF: sequence completion flag / loop counter */
    u8 chance_weight_d0;                        /* 0xD0: byte weight for turn/loop scaling */
    u8 reserved_d1[0x02];                       /* TODO: identify bytes 0xD1-0xD2 */
    s8 sound_cooldown_d3;                       /* 0xD3: hit sound cooldown counter */
    u8 reserved_d4[0x24];                       /* TODO: identify fields 0xD4-0xF7 */
    s32 slot_f8;                                /* 0xF8: cleared engagement slot */
    u8 reserved_fc[0x20];                       /* TODO: identify fields 0xFC-0x11B */
    f32 pitch_11c;                              /* 0x11C: local tilt pitch angle */
    u8 reserved_120[0x10];                      /* TODO: identify fields 0x120-0x12F */
    f32 attack_cooldown_130;                    /* 0x130: attack selection cooldown timer */
    u8 reserved_134[0x0C];                      /* TODO: identify fields 0x134-0x13F */
    s8 submode_avail_140[3];                    /* 0x140: mode/availability codes for sub-modes 0..2 */
    s8 sub_mode_143;                            /* 0x143: active movement sub-mode (0..2) */
} PlayerMoveState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveState, table_2c) == 0x2CU, "PlayerMoveState table_2c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, active_state_30) == 0x30U, "PlayerMoveState active_state_30 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, state_34) == 0x34U, "PlayerMoveState state_34 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, blend_flag_35) == 0x35U, "PlayerMoveState blend_flag_35 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, alert_state_37) == 0x37U, "PlayerMoveState alert_state_37 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, flags_3c) == 0x3CU, "PlayerMoveState flags_3c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, timer_40) == 0x40U, "PlayerMoveState timer_40 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, alert_timer_44) == 0x44U, "PlayerMoveState alert_timer_44 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, move_target_x_54) == 0x54U, "PlayerMoveState move_target_x_54 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, move_target_z_5c) == 0x5CU, "PlayerMoveState move_target_z_5c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, chase_timer_68) == 0x68U, "PlayerMoveState chase_timer_68 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, target_entity_84) == 0x84U, "PlayerMoveState target_entity_84 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, patrol_cmd_98) == 0x98U, "PlayerMoveState patrol_cmd_98 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, saved_pos_x_a4) == 0xA4U, "PlayerMoveState saved_pos_x_a4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, saved_pos_z_ac) == 0xACU, "PlayerMoveState saved_pos_z_ac mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, timer_c8) == 0xC8U, "PlayerMoveState timer_c8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, anim_tag_cc) == 0xCCU, "PlayerMoveState anim_tag_cc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, anim_done_flag) == 0xCFU, "PlayerMoveState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, chance_weight_d0) == 0xD0U, "PlayerMoveState chance_weight_d0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, sound_cooldown_d3) == 0xD3U, "PlayerMoveState sound_cooldown_d3 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_f8) == 0xF8U, "PlayerMoveState slot_f8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, pitch_11c) == 0x11CU, "PlayerMoveState pitch_11c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, attack_cooldown_130) == 0x130U, "PlayerMoveState attack_cooldown_130 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, submode_avail_140) == 0x140U, "PlayerMoveState submode_avail_140 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, sub_mode_143) == 0x143U, "PlayerMoveState sub_mode_143 mismatch");
#endif

/* Single target/sense block (0x44 bytes) populated by WorldEvt_Update_0036. */
typedef struct PlayerMoveSenseBlock {
    s32 mode;             /* 0x00: sense result mode */
    void *entity;         /* 0x04: detected entity handle */
    f32 angle;            /* 0x08: target yaw/angle delta */
    u8 reserved_0c[0x0C]; /* TODO: identify fields 0x0C-0x17 */
    Vec3f delta_18;       /* 0x18: relative offset vector (y used as climb target) */
    f32 distance;         /* 0x24: distance to sensed target/waypoint */
    u8 reserved_28[0x1C]; /* TODO: identify fields 0x28-0x43 */
} PlayerMoveSenseBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerMoveSenseBlock) == 0x44U, "PlayerMoveSenseBlock size mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSenseBlock, entity) == 0x04U, "PlayerMoveSenseBlock entity mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSenseBlock, angle) == 0x08U, "PlayerMoveSenseBlock angle mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSenseBlock, delta_18) == 0x18U, "PlayerMoveSenseBlock delta_18 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSenseBlock, distance) == 0x24U, "PlayerMoveSenseBlock distance mismatch");
#endif

/* Paired sense result buffer (0x88 bytes) passed to WorldEvt_Update_0036. */
typedef struct PlayerMoveSensePair {
    PlayerMoveSenseBlock primary;   /* 0x00: primary sensor result */
    PlayerMoveSenseBlock secondary; /* 0x44: secondary sensor result */
} PlayerMoveSensePair;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerMoveSensePair) == 0x88U, "PlayerMoveSensePair size mismatch");
#endif

/* Target offset/distance summary (0x40 bytes) populated by WorldEvt_Update_0029. */
typedef struct PlayerMoveTargetDelta {
    Vec3f delta_00;       /* 0x00: 3D delta to target */
    Vec3f dir_0c;         /* 0x0C: normalized 3D direction */
    f32 dist_18;          /* 0x18: 3D distance */
    Vec3f horiz_delta_1c; /* 0x1C: XZ horizontal delta */
    Vec3f horiz_dir_28;   /* 0x28: normalized XZ direction */
    f32 dist_2d_34;       /* 0x34: 2D horizontal distance */
    f32 height_diff_38;   /* 0x38: vertical offset difference */
    u32 reserved_3c;      /* TODO: alignment/unused word at 0x3C */
} PlayerMoveTargetDelta;

STATIC_ASSERT(sizeof(PlayerMoveTargetDelta) == 0x40U, "PlayerMoveTargetDelta size mismatch");
STATIC_ASSERT(offsetof(PlayerMoveTargetDelta, dist_18) == 0x18U, "PlayerMoveTargetDelta dist_18 mismatch");

/* Weighted selection entry in an attack candidate pool. */
typedef struct PlayerMoveWeightedItem {
    s16 item_id;
    s16 weight;
} PlayerMoveWeightedItem;

STATIC_ASSERT(sizeof(PlayerMoveWeightedItem) == 0x04U, "PlayerMoveWeightedItem size mismatch");

/* Weighted random selection pool (max 24 entries + sentinel) for ActorFx_Stub_0074..0076. */
typedef struct PlayerMoveWeightedPool {
    s16 count;
    PlayerMoveWeightedItem entries[25];
    s16 end_sentinel;
} PlayerMoveWeightedPool;

STATIC_ASSERT(sizeof(PlayerMoveWeightedPool) == 0x68U, "PlayerMoveWeightedPool size mismatch");

#endif /* PLAYER_MOVEMENT_PART14_H */
