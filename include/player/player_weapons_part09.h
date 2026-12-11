#ifndef PLAYER_WEAPONS_PART09_H
#define PLAYER_WEAPONS_PART09_H

#include "common.h"
#include "types/swarm_structs.h"

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerWepFrameTiming {
    u32 word_00;    /* TODO: identify header word at 0x00 */
    f32 frame_step; /* 0x04: per-frame delta time */
} PlayerWepFrameTiming;

STATIC_ASSERT(offsetof(PlayerWepFrameTiming, frame_step) == 0x04U, "PlayerWepFrameTiming frame_step mismatch");

/* Render-set toggle descriptor passed to PlayerWep_Update_0129 and PlayerWep_Update_0131. */
typedef struct PlayerWepRenderSlot {
    u32 reserved_00;    /* TODO: identify word at 0x00 */
    u16 bit_index;      /* 0x04: render-set bit index */
    u16 reserved_06[2]; /* TODO: identify halfwords at 0x06-0x09 */
    u16 group_index;    /* 0x0A: render-set group index */
} PlayerWepRenderSlot;

STATIC_ASSERT(offsetof(PlayerWepRenderSlot, bit_index) == 0x04U, "PlayerWepRenderSlot bit_index mismatch");
STATIC_ASSERT(offsetof(PlayerWepRenderSlot, group_index) == 0x0AU, "PlayerWepRenderSlot group_index mismatch");

/* Platform/mover action configuration block embedded at offset 0x14 of PlayerWepDesc. */
typedef struct PlayerWepActionConfig {
    u32 flags_00;         /* 0x00: base descriptor flags (bit 0x04 clears actor flag 0x2000) */
    u16 mode_04;          /* 0x04: nonzero enables horizontal travel, zero adjusts sector floor height */
    u16 reserved_06;      /* TODO: identify halfword at 0x06 */
    u32 reserved_08[7];   /* TODO: identify words 0x08-0x23 */
    u32 flags_24;         /* 0x24: platform/event behavior flags */
    u8 bob_mode_28;       /* 0x28: vertical bobbing mode (0=single sine, 1=4-harmonic wave) */
    u8 linear_flag_29;    /* 0x29: zero applies smoothstep easing to progress_64 */
    u8 rot_mode_2a;       /* 0x2A: yaw update mode (0=lerp, 1=gated spin, 2=continuous spin) */
    u8 reserved_2b;       /* TODO: identify byte at 0x2B */
    f32 height_offset_2c; /* 0x2C: vertical endpoint offset from origin */
    f32 horiz_dist_30;    /* 0x30: horizontal travel distance when mode_04 != 0 */
    f32 horiz_angle_34;   /* 0x34: horizontal travel heading angle (radians) */
    f32 duration_38;      /* 0x38: progress normalization duration */
    f32 yaw_delta_3c;     /* 0x3C: yaw delta or spin rate */
    f32 init_phase_40;    /* 0x40: initial progress and normalized bob phase */
    f32 bob_amp_44;       /* 0x44: vertical bobbing amplitude */
    f32 bob_freq_48;      /* 0x48: per-second bob phase increment */
    f32 threshold_4c;     /* 0x4C: primary timer threshold */
    f32 threshold_50;     /* 0x50: secondary timer threshold */
    f32 drop_delay_54;    /* 0x54: delay before drop/shake transition */
    f32 drop_depth_58;    /* 0x58: downward drop displacement magnitude */
    f32 drop_duration_5c; /* 0x5C: drop/return easing duration */
} PlayerWepActionConfig;

STATIC_ASSERT(offsetof(PlayerWepActionConfig, flags_00) == 0x00U, "PlayerWepActionConfig flags_00 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, mode_04) == 0x04U, "PlayerWepActionConfig mode_04 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, flags_24) == 0x24U, "PlayerWepActionConfig flags_24 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, bob_mode_28) == 0x28U, "PlayerWepActionConfig bob_mode_28 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, linear_flag_29) == 0x29U, "PlayerWepActionConfig linear_flag_29 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, rot_mode_2a) == 0x2AU, "PlayerWepActionConfig rot_mode_2a mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, height_offset_2c) == 0x2CU, "PlayerWepActionConfig height_offset_2c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, horiz_dist_30) == 0x30U, "PlayerWepActionConfig horiz_dist_30 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, horiz_angle_34) == 0x34U, "PlayerWepActionConfig horiz_angle_34 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, yaw_delta_3c) == 0x3CU, "PlayerWepActionConfig yaw_delta_3c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, init_phase_40) == 0x40U, "PlayerWepActionConfig init_phase_40 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, bob_amp_44) == 0x44U, "PlayerWepActionConfig bob_amp_44 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, bob_freq_48) == 0x48U, "PlayerWepActionConfig bob_freq_48 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, drop_delay_54) == 0x54U, "PlayerWepActionConfig drop_delay_54 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, drop_depth_58) == 0x58U, "PlayerWepActionConfig drop_depth_58 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActionConfig, drop_duration_5c) == 0x5CU, "PlayerWepActionConfig drop_duration_5c mismatch");

/* Actor descriptor block referenced from PlayerWepActor::desc (0x14). */
typedef struct PlayerWepDesc {
    u32 reserved_00[5];           /* TODO: identify fields 0x00-0x13 */
    PlayerWepActionConfig config; /* 0x14: embedded platform/action configuration block */
} PlayerWepDesc;

STATIC_ASSERT(offsetof(PlayerWepDesc, config) == 0x14U, "PlayerWepDesc config mismatch");

typedef void (*PlayerWepCallbackFn)(void *actor_raw, void *state_raw);

/* Active state descriptor entry referenced by PlayerWepPlatformState::cur_state_30. */
typedef struct PlayerWepStateEntry {
    u32 reserved_00[2];            /* TODO: identify header words 0x00-0x07 */
    PlayerWepCallbackFn on_update; /* 0x08: per-frame state update callback */
} PlayerWepStateEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepStateEntry, on_update) == 0x08U, "PlayerWepStateEntry on_update mismatch");
#endif

/* Waypoint node returned by SwarmCommand_Dispatch for platform path following. */
typedef struct PlayerWepPathNode {
    Vec3f pos_00;            /* 0x00: waypoint target world position */
    u32 reserved_0c;         /* TODO: identify word at 0x0C */
    f32 target_yaw_deg_10;   /* 0x10: target yaw angle in degrees (when flag 0x08 set) */
    u16 flags_14;            /* 0x14: waypoint steering/rotation flags */
    u16 reserved_16;         /* TODO: identify halfword at 0x16 */
    u32 reserved_18;         /* TODO: identify word at 0x18 */
    f32 radius_1c;           /* 0x1C: arrival radius base factor */
    f32 turn_rate_20;        /* 0x20: steering blend rate per step */
    f32 speed_24;            /* 0x24: step speed toward waypoint */
    f32 target_pitch_deg_28; /* 0x28: target pitch angle in degrees (when flag 0x04 set) */
    f32 target_roll_deg_2c;  /* 0x2C: target roll angle in degrees (when flag 0x10 set) */
} PlayerWepPathNode;

STATIC_ASSERT(offsetof(PlayerWepPathNode, pos_00) == 0x00U, "PlayerWepPathNode pos_00 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPathNode, target_yaw_deg_10) == 0x10U, "PlayerWepPathNode target_yaw_deg_10 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPathNode, flags_14) == 0x14U, "PlayerWepPathNode flags_14 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPathNode, radius_1c) == 0x1CU, "PlayerWepPathNode radius_1c mismatch");
STATIC_ASSERT(offsetof(PlayerWepPathNode, turn_rate_20) == 0x20U, "PlayerWepPathNode turn_rate_20 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPathNode, speed_24) == 0x24U, "PlayerWepPathNode speed_24 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPathNode, target_pitch_deg_28) == 0x28U, "PlayerWepPathNode target_pitch_deg_28 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPathNode, target_roll_deg_2c) == 0x2CU, "PlayerWepPathNode target_roll_deg_2c mismatch");

/* Spawner state block passed to PlayerWep_Update_0132, 0133, and 0134. */
typedef struct PlayerWepSpawnerState {
    u8 reserved_00[0x11C]; /* TODO: identify spawner state prefix 0x00-0x11B */
    s32 active_count_11c;  /* 0x11C: active spawned entity counter */
    s32 remaining_120;     /* 0x120: remaining spawn budget */
} PlayerWepSpawnerState;

STATIC_ASSERT(offsetof(PlayerWepSpawnerState, active_count_11c) == 0x11CU, "PlayerWepSpawnerState active_count_11c mismatch");
STATIC_ASSERT(offsetof(PlayerWepSpawnerState, remaining_120) == 0x120U, "PlayerWepSpawnerState remaining_120 mismatch");

/* Platform/mover state block passed to PlayerWep_Dispatch_0135..PlayerWep_Update_0144. */
typedef struct PlayerWepPlatformState {
    u32 state_flags;                         /* 0x00: active state bitflags */
    u8 reserved_04[0x28];                    /* TODO: identify fields 0x04-0x2B */
    void *state_table_2c;                    /* 0x2C: state transition table pointer */
    const PlayerWepStateEntry *cur_state_30; /* 0x30: active state descriptor */
    s8 state_34;                             /* 0x34: primary state index */
    s8 anim_dirty_35;                        /* 0x35: set to -1 when sub_state_37 changes */
    u8 reserved_36;                          /* TODO: identify byte at 0x36 */
    s8 sub_state_37;                         /* 0x37: drop/shake sub-state index (0..4) */
    u32 reserved_38;                         /* TODO: identify word at 0x38 */
    u32 flags_3c;                            /* 0x3C: runtime behavior flags (bit 0x400 pauses spin) */
    f32 timer_40;                            /* 0x40: primary state timer */
    f32 sub_timer_44;                        /* 0x44: shake/drop/return elapsed timer */
    u8 reserved_48[0x0C];                    /* TODO: identify fields 0x48-0x53 */
    Vec3f target_pos_54;                     /* 0x54: computed target world position */
    u32 reserved_60;                         /* TODO: identify word at 0x60 */
    f32 progress_64;                         /* 0x64: normalized travel progress [0, 1] */
    u8 reserved_68[0x30];                    /* TODO: identify fields 0x68-0x97 */
    SwarmCommandPacket path_cmd_98;          /* 0x98: waypoint path command state */
    u32 reserved_9c;                         /* TODO: identify word at 0x9C */
    f32 base_yaw_a0;                         /* 0xA0: initial base yaw angle */
    Vec3f origin_pos_a4;                     /* 0xA4: initial origin world position */
    u8 reserved_b0[0x50];                    /* TODO: identify fields 0xB0-0xFF */
    PlayerWepCallbackFn update_fn_100;       /* 0x100: per-frame update callback */
    u8 reserved_104[0x10];                   /* TODO: identify fields 0x104-0x113 */
    PlayerWepCallbackFn xform_fn_114;        /* 0x114: transform matrix builder callback */
    u32 reserved_118;                        /* TODO: identify word at 0x118 */
    f32 drop_timer_11c;                      /* 0x11C: accumulated trigger timer before drop */
    Vec3f shake_offset_120;                  /* 0x120: shake/drop displacement offset */
    f32 pitch_12c;                           /* 0x12C: current pitch angle (radians) */
    f32 roll_130;                            /* 0x130: current roll angle (radians) */
    f32 bob_phase_134;                       /* 0x134: vertical bobbing phase (radians) */
    Vec3f move_dir_138;                      /* 0x138: current unit movement direction */
    f32 blend_t_144;                         /* 0x144: smooth steering blend factor [0, 1] */
    Vec3f blend_dir_148;                     /* 0x148: latest blended steering direction */
} PlayerWepPlatformState;

STATIC_ASSERT(offsetof(PlayerWepPlatformState, state_flags) == 0x00U, "PlayerWepPlatformState state_flags mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepPlatformState, state_table_2c) == 0x2CU, "PlayerWepPlatformState state_table_2c mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, cur_state_30) == 0x30U, "PlayerWepPlatformState cur_state_30 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, state_34) == 0x34U, "PlayerWepPlatformState state_34 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, anim_dirty_35) == 0x35U, "PlayerWepPlatformState anim_dirty_35 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, sub_state_37) == 0x37U, "PlayerWepPlatformState sub_state_37 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, flags_3c) == 0x3CU, "PlayerWepPlatformState flags_3c mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, sub_timer_44) == 0x44U, "PlayerWepPlatformState sub_timer_44 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, target_pos_54) == 0x54U, "PlayerWepPlatformState target_pos_54 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, progress_64) == 0x64U, "PlayerWepPlatformState progress_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, path_cmd_98) == 0x98U, "PlayerWepPlatformState path_cmd_98 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, base_yaw_a0) == 0xA0U, "PlayerWepPlatformState base_yaw_a0 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, origin_pos_a4) == 0xA4U, "PlayerWepPlatformState origin_pos_a4 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, update_fn_100) == 0x100U, "PlayerWepPlatformState update_fn_100 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, xform_fn_114) == 0x114U, "PlayerWepPlatformState xform_fn_114 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, drop_timer_11c) == 0x11CU, "PlayerWepPlatformState drop_timer_11c mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, shake_offset_120) == 0x120U, "PlayerWepPlatformState shake_offset_120 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, pitch_12c) == 0x12CU, "PlayerWepPlatformState pitch_12c mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, roll_130) == 0x130U, "PlayerWepPlatformState roll_130 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, bob_phase_134) == 0x134U, "PlayerWepPlatformState bob_phase_134 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, move_dir_138) == 0x138U, "PlayerWepPlatformState move_dir_138 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, blend_t_144) == 0x144U, "PlayerWepPlatformState blend_t_144 mismatch");
STATIC_ASSERT(offsetof(PlayerWepPlatformState, blend_dir_148) == 0x148U, "PlayerWepPlatformState blend_dir_148 mismatch");
#endif

/* Actor instance layout accessed by player_weapons_part09 routines. */
typedef struct PlayerWepActor {
    u32 reserved_00;           /* TODO: identify header word at 0x00 */
    Vec3f pos_04;              /* 0x04: world position */
    void *sector_10;           /* 0x10: current world sector pointer */
    const PlayerWepDesc *desc; /* 0x14: pointer to platform/action descriptor */
    Vec3f vel_18;              /* 0x18: velocity / launch vector */
    u8 reserved_24[0x1C];      /* TODO: identify fields 0x24-0x3F */
    Vec3f scale_40;            /* 0x40: local scale vector */
    Quat4f orient_4c;          /* 0x4C: base orientation quaternion */
    f32 yaw_5c;                /* 0x5C: actor yaw angle */
    u32 reserved_60;           /* TODO: identify word at 0x60 */
    Matrix4f world_mtx_64;     /* 0x64: composed world transform matrix */
    u8 reserved_a4[0x3C];      /* TODO: identify fields 0xA4-0xDF */
    u32 status_flags;          /* 0xE0: actor status bitflags */
    u8 reserved_e4[0x105];     /* TODO: identify fields 0xE4-0x1E8 */
    s8 life_param_1e9;         /* 0x1E9: spawned mesh life parameter */
} PlayerWepActor;

STATIC_ASSERT(offsetof(PlayerWepActor, pos_04) == 0x04U, "PlayerWepActor pos_04 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepActor, sector_10) == 0x10U, "PlayerWepActor sector_10 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, desc) == 0x14U, "PlayerWepActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, vel_18) == 0x18U, "PlayerWepActor vel_18 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, scale_40) == 0x40U, "PlayerWepActor scale_40 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, orient_4c) == 0x4CU, "PlayerWepActor orient_4c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, yaw_5c) == 0x5CU, "PlayerWepActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, world_mtx_64) == 0x64U, "PlayerWepActor world_mtx_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, status_flags) == 0xE0U, "PlayerWepActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, life_param_1e9) == 0x1E9U, "PlayerWepActor life_param_1e9 mismatch");
#endif

#endif /* PLAYER_WEAPONS_PART09_H */
