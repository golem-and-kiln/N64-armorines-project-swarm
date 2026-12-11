#ifndef PLAYER_WEAPONS_PART07_H
#define PLAYER_WEAPONS_PART07_H

#include "common.h"
#include "types/swarm_structs.h"

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerWepFrameTiming {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    f32 frame_step;  /* 0x04: per-frame delta time */
} PlayerWepFrameTiming;

STATIC_ASSERT(offsetof(PlayerWepFrameTiming, frame_step) == 0x04U, "PlayerWepFrameTiming frame_step mismatch");

/* 20-byte world event packet initialized via WorldEvt_Get_0026. */
typedef struct PlayerWepWorldEvent {
    u32 words[5];
} PlayerWepWorldEvent;

STATIC_ASSERT(sizeof(PlayerWepWorldEvent) == 0x14U, "PlayerWepWorldEvent size mismatch");

/* Per-tick callback signature invoked from state entry slot 0x08. */
typedef void (*PlayerWepTickFn)(void *actor, void *state);

/* Active state table entry referenced by PlayerWepState::cur_state_30 (0x30). */
typedef struct PlayerWepStateEntry {
    u32 reserved_00[2];         /* TODO: identify state entry words 0x00-0x07 */
    PlayerWepTickFn on_tick_08; /* 0x08: per-tick state callback */
} PlayerWepStateEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepStateEntry, on_tick_08) == 0x08U, "PlayerWepStateEntry on_tick_08 mismatch");
#endif

/* Nested turret/rail descriptor embedded at offset 0x14 of PlayerWepDesc. */
typedef struct PlayerWepDescSub {
    u32 flags_14;          /* 0x00 (desc 0x14): capability bitflags */
    u32 reserved_04;       /* TODO: identify word at sub+0x04 */
    s32 slot_08;           /* 0x08 (desc 0x1C): non-zero descriptor id (fallback 0x2F44) */
    u8 reserved_0c[0x40];  /* TODO: identify fields sub+0x0C-0x4B */
    f32 turn_rate_4c;      /* 0x4C: yaw and pitch tracking rate */
    f32 yaw_arc_limit_50;  /* 0x50: total yaw arc limit (< 2*pi enables clamp) */
    f32 fire_range_54;     /* 0x54: max 2D distance for target-in-arc detection */
    f32 fire_arc_58;       /* 0x58: full firing cone angle in radians */
    f32 rail_height_5c;    /* 0x5C: rail vertical displacement */
    f32 rail_len_60;       /* 0x60: rail horizontal length */
    f32 rail_yaw_64;       /* 0x64: rail heading angle in radians */
    f32 rail_speed_68;     /* 0x68: linear rail travel speed */
    f32 init_track_pos_6c; /* 0x6C (desc 0x80): initial normalized rail position */
    u8 active_rail_mode_70;/* 0x70: rail mode while tracking a target */
    u8 idle_rail_mode_71;  /* 0x71: rail mode while idle */
    u8 reserved_72[0x02];  /* TODO: tail alignment bytes */
} PlayerWepDescSub;

STATIC_ASSERT(offsetof(PlayerWepDescSub, flags_14) == 0x00U, "PlayerWepDescSub flags_14 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, slot_08) == 0x08U, "PlayerWepDescSub slot_08 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, turn_rate_4c) == 0x4CU, "PlayerWepDescSub turn_rate_4c mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, yaw_arc_limit_50) == 0x50U, "PlayerWepDescSub yaw_arc_limit_50 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, fire_range_54) == 0x54U, "PlayerWepDescSub fire_range_54 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, fire_arc_58) == 0x58U, "PlayerWepDescSub fire_arc_58 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, rail_height_5c) == 0x5CU, "PlayerWepDescSub rail_height_5c mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, rail_len_60) == 0x60U, "PlayerWepDescSub rail_len_60 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, rail_yaw_64) == 0x64U, "PlayerWepDescSub rail_yaw_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, rail_speed_68) == 0x68U, "PlayerWepDescSub rail_speed_68 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, init_track_pos_6c) == 0x6CU, "PlayerWepDescSub init_track_pos_6c mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, active_rail_mode_70) == 0x70U, "PlayerWepDescSub active_rail_mode_70 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, idle_rail_mode_71) == 0x71U, "PlayerWepDescSub idle_rail_mode_71 mismatch");

/* Actor descriptor block referenced by PlayerWepActor::desc (0x14). */
typedef struct PlayerWepDesc {
    u8 reserved_00[0x14];    /* TODO: identify header fields 0x00-0x13 */
    PlayerWepDescSub sub_14; /* 0x14: nested weapon/turret descriptor */
} PlayerWepDesc;

STATIC_ASSERT(offsetof(PlayerWepDesc, sub_14) == 0x14U, "PlayerWepDesc sub_14 mismatch");

/* Actor instance fields accessed by player_weapons_part07 handlers. */
typedef struct PlayerWepActor {
    u32 reserved_00;          /* TODO: identify word at 0x00 */
    Vec3f pos;                /* 0x04: world position */
    u32 reserved_10;          /* TODO: identify word at 0x10 */
    PlayerWepDesc *desc;      /* 0x14: actor/weapon descriptor pointer */
    f32 reserved_18;          /* TODO: identify float at 0x18 */
    f32 vel_y_1c;             /* 0x1C: vertical velocity */
    u8 reserved_20[0x3C];     /* TODO: identify fields 0x20-0x5B */
    f32 yaw_5c;               /* 0x5C: current heading yaw angle */
    u8 reserved_60[0x80];     /* TODO: identify fields 0x60-0xDF */
    u32 status_flags;         /* 0xE0: actor status bitflags */
    u8 reserved_e4[0x6C];     /* TODO: identify fields 0xE4-0x14F */
    u8 inline_state_150[0x10];/* 0x150: embedded weapon/pose state block */
} PlayerWepActor;

STATIC_ASSERT(offsetof(PlayerWepActor, pos) == 0x04U, "PlayerWepActor pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepActor, desc) == 0x14U, "PlayerWepActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, vel_y_1c) == 0x1CU, "PlayerWepActor vel_y_1c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, yaw_5c) == 0x5CU, "PlayerWepActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, status_flags) == 0xE0U, "PlayerWepActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, inline_state_150) == 0x150U, "PlayerWepActor inline_state_150 mismatch");
#endif

/* Global actor pointer slot overlaid at gRenderState_0085. */
typedef struct PlayerWepActorPtrSlot {
    PlayerWepActor *actor;
} PlayerWepActorPtrSlot;

/* Per-actor weapon/flight/turret state block passed as p2. */
typedef struct PlayerWepState {
    u32 reserved_00;                  /* TODO: identify word at 0x00 */
    s32 slot_04;                      /* 0x04: active collision/trigger flag */
    u8 reserved_08[0x24];             /* TODO: identify fields 0x08-0x2B */
    void *state_table_2c;             /* 0x2C: state descriptor table pointer */
    PlayerWepStateEntry *cur_state_30;/* 0x30: current state entry pointer */
    s8 state_34;                      /* 0x34: active state code */
    s8 slot_35;                       /* 0x35: transition sub-state flag */
    u8 reserved_36;                   /* TODO: identify byte at 0x36 */
    s8 sub_flag_37;                   /* 0x37: boost/rail direction flag */
    u8 reserved_38[0x08];             /* TODO: identify fields 0x38-0x3F */
    f32 timer_40;                     /* 0x40: elapsed state timer */
    f32 timer_44;                     /* 0x44: countdown timer for boost flag */
    u8 reserved_48[0x0C];             /* TODO: identify fields 0x48-0x53 */
    Vec3f rail_world_pos_54;          /* 0x54: interpolated rail world position */
    u32 reserved_60;                  /* TODO: identify word at 0x60 */
    f32 track_pos_64;                 /* 0x64: normalized rail position [0, 1] */
    u8 reserved_68[0x08];             /* TODO: identify fields 0x68-0x6F */
    Vec3f jitter_70;                  /* 0x70: randomized 3D flight offset */
    u8 reserved_7c[0x08];             /* TODO: identify fields 0x7C-0x83 */
    void *target_entity_84;           /* 0x84: primary tracked target handle */
    u32 reserved_88;                  /* TODO: identify word at 0x88 */
    void *secondary_entity_8c;        /* 0x8C: secondary tracked target handle */
    u8 reserved_90[0x10];             /* TODO: identify fields 0x90-0x9F */
    f32 home_yaw_a0;                  /* 0xA0: turret home heading yaw */
    Vec3f home_pos_a4;                /* 0xA4: home/origin world position */
    u8 reserved_b0[0x08];             /* TODO: identify fields 0xB0-0xB7 */
    f32 base_y_b8;                    /* 0xB8: target hover/base altitude */
    u8 reserved_bc[0x13];             /* TODO: identify fields 0xBC-0xCE */
    s8 anim_done_flag;                /* 0xCF: sequence completion flag */
    u8 reserved_d0[0x30];             /* TODO: identify fields 0xD0-0xFF */
    void *fn_100;                     /* 0x100: per-tick dispatch callback */
    void *update_fn_104;              /* 0x104: secondary update callback */
    void *on_event_108;               /* 0x108: event receiver callback */
    void *on_hit_fn_10c;              /* 0x10C: hit/contact callback */
    u32 reserved_110;                 /* TODO: identify word at 0x110 */
    void *fn_114;                     /* 0x114: auxiliary callback slot A */
    void *fn_118;                     /* 0x118: auxiliary callback slot B */
    f32 pitch_11c;                    /* 0x11C: smoothed pitch/bank angle */
    f32 roll_120;                     /* 0x120: smoothed roll angle or rail velocity */
    u8 reserved_124[0x1F];            /* TODO: identify fields 0x124-0x142 */
    s8 flight_mode_143;               /* 0x143: 1 enables vertical/bank flight control */
} PlayerWepState;

STATIC_ASSERT(offsetof(PlayerWepState, slot_04) == 0x04U, "PlayerWepState slot_04 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepState, state_table_2c) == 0x2CU, "PlayerWepState state_table_2c mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, cur_state_30) == 0x30U, "PlayerWepState cur_state_30 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, state_34) == 0x34U, "PlayerWepState state_34 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_35) == 0x35U, "PlayerWepState slot_35 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, sub_flag_37) == 0x37U, "PlayerWepState sub_flag_37 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_40) == 0x40U, "PlayerWepState timer_40 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_44) == 0x44U, "PlayerWepState timer_44 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, rail_world_pos_54) == 0x54U, "PlayerWepState rail_world_pos_54 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, track_pos_64) == 0x64U, "PlayerWepState track_pos_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, jitter_70) == 0x70U, "PlayerWepState jitter_70 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, target_entity_84) == 0x84U, "PlayerWepState target_entity_84 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, secondary_entity_8c) == 0x8CU, "PlayerWepState secondary_entity_8c mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, home_yaw_a0) == 0xA0U, "PlayerWepState home_yaw_a0 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, home_pos_a4) == 0xA4U, "PlayerWepState home_pos_a4 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, base_y_b8) == 0xB8U, "PlayerWepState base_y_b8 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, anim_done_flag) == 0xCFU, "PlayerWepState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, fn_100) == 0x100U, "PlayerWepState fn_100 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, on_event_108) == 0x108U, "PlayerWepState on_event_108 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, on_hit_fn_10c) == 0x10CU, "PlayerWepState on_hit_fn_10c mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, fn_114) == 0x114U, "PlayerWepState fn_114 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, fn_118) == 0x118U, "PlayerWepState fn_118 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, pitch_11c) == 0x11CU, "PlayerWepState pitch_11c mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, roll_120) == 0x120U, "PlayerWepState roll_120 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, flight_mode_143) == 0x143U, "PlayerWepState flight_mode_143 mismatch");
#endif

/* Single target/sense block (0x44 bytes) populated by WorldEvt_Update_0036. */
typedef struct PlayerWepSenseBlock {
    s32 mode;             /* 0x00: sense result mode */
    void *entity;         /* 0x04: detected entity handle */
    f32 angle;            /* 0x08: target yaw/angle delta */
    Vec3f pos_0c;         /* 0x0C: target world position */
    Vec3f delta_18;       /* 0x18: 3D delta to target */
    f32 dist_24;          /* 0x24: 3D distance */
    Vec3f horiz_pos_28;   /* 0x28: flattened XZ position */
    Vec3f horiz_delta_34; /* 0x34: flattened XZ delta */
    f32 dist_2d_40;       /* 0x40: 2D horizontal distance */
} PlayerWepSenseBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerWepSenseBlock) == 0x44U, "PlayerWepSenseBlock size mismatch");
STATIC_ASSERT(offsetof(PlayerWepSenseBlock, angle) == 0x08U, "PlayerWepSenseBlock angle mismatch");
STATIC_ASSERT(offsetof(PlayerWepSenseBlock, delta_18) == 0x18U, "PlayerWepSenseBlock delta_18 mismatch");
STATIC_ASSERT(offsetof(PlayerWepSenseBlock, dist_2d_40) == 0x40U, "PlayerWepSenseBlock dist_2d_40 mismatch");
#endif

/* Paired sense result buffer (0x88 bytes) passed to WorldEvt_Update_0036. */
typedef struct PlayerWepSensePair {
    PlayerWepSenseBlock primary;   /* 0x00: primary sensor result */
    PlayerWepSenseBlock secondary; /* 0x44: secondary sensor result */
} PlayerWepSensePair;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerWepSensePair) == 0x88U, "PlayerWepSensePair size mismatch");
#endif

/* Target offset/distance summary (0x40 bytes) populated by WorldEvt_Update_0029. */
typedef struct PlayerWepTargetDelta {
    Vec3f delta_00;       /* 0x00: 3D delta to target */
    Vec3f dir_0c;         /* 0x0C: normalized 3D direction */
    f32 dist_18;          /* 0x18: 3D distance */
    Vec3f horiz_delta_1c; /* 0x1C: XZ horizontal delta */
    Vec3f horiz_dir_28;   /* 0x28: normalized XZ direction */
    f32 dist_2d_34;       /* 0x34: 2D horizontal distance */
    f32 height_diff_38;   /* 0x38: vertical offset difference */
    u32 reserved_3c;      /* TODO: alignment word at 0x3C */
} PlayerWepTargetDelta;

STATIC_ASSERT(sizeof(PlayerWepTargetDelta) == 0x40U, "PlayerWepTargetDelta size mismatch");

#endif /* PLAYER_WEAPONS_PART07_H */
