#ifndef PLAYER_WEAPONS_PART11_H
#define PLAYER_WEAPONS_PART11_H

#include "common.h"
#include "types/swarm_structs.h"

/* Callback signature stored in PlayerWepDescEntry::on_enter. */
typedef void (*PlayerWepEnterFn)(void *actor, void *state);

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct PlayerWepFrameTiming {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    f32 frame_step;  /* 0x04: per-frame delta time */
} PlayerWepFrameTiming;

STATIC_ASSERT(offsetof(PlayerWepFrameTiming, frame_step) == 0x04U, "PlayerWepFrameTiming frame_step mismatch");

/* Global active target/partner slot overlaid at gRenderState_0085. */
typedef struct PlayerWepGlobalActorSlot {
    void *actor; /* 0x00: active actor pointer */
} PlayerWepGlobalActorSlot;

STATIC_ASSERT(offsetof(PlayerWepGlobalActorSlot, actor) == 0x00U, "PlayerWepGlobalActorSlot actor mismatch");

/* Global actor physics block overlaid at gActorState_0058. */
typedef struct PlayerWepGlobalPhysics {
    u32 reserved_00[34]; /* TODO: identify fields 0x00-0x87 */
    f32 gravity_88;      /* 0x88: gravity constant used for ballistic arc vertical velocity */
} PlayerWepGlobalPhysics;

STATIC_ASSERT(offsetof(PlayerWepGlobalPhysics, gravity_88) == 0x88U, "PlayerWepGlobalPhysics gravity_88 mismatch");

/* 20-byte world event packet initialized via WorldEvt_Get_0026. */
typedef struct PlayerWepWorldEvent {
    u32 words[5];
} PlayerWepWorldEvent;

STATIC_ASSERT(sizeof(PlayerWepWorldEvent) == 0x14U, "PlayerWepWorldEvent size mismatch");

/* Active state descriptor entry referenced by PlayerWepState::cur_desc_30. */
typedef struct PlayerWepDescEntry {
    s32 anim_id;
    u32 slot_04; /* TODO: identify word at 0x04 */
    PlayerWepEnterFn on_enter;
} PlayerWepDescEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepDescEntry, on_enter) == 0x08U, "PlayerWepDescEntry on_enter mismatch");
#endif

/* Nested weapon/effect sub-descriptor embedded at offset 0x14 of PlayerWepDesc. */
typedef struct PlayerWepDescSub {
    u32 flags_00;     /* 0x00: sub-descriptor flags (bit 0 gates timer reload) */
    f32 timer_04;     /* 0x04: target threshold/progress value */
    s8 step_08;       /* 0x08: primary step FX byte threshold (-1 disables) */
    s8 step_09;       /* 0x09: secondary step FX byte threshold (-1 disables) */
    u8 reserved_0a[2]; /* TODO: identify bytes at 0x0A-0x0B */
} PlayerWepDescSub;

STATIC_ASSERT(offsetof(PlayerWepDescSub, flags_00) == 0x00U, "PlayerWepDescSub flags_00 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, timer_04) == 0x04U, "PlayerWepDescSub timer_04 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, step_08) == 0x08U, "PlayerWepDescSub step_08 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDescSub, step_09) == 0x09U, "PlayerWepDescSub step_09 mismatch");
STATIC_ASSERT(sizeof(PlayerWepDescSub) == 0x0CU, "PlayerWepDescSub size mismatch");

/* Actor descriptor referenced by PlayerWepActor::desc (0x14). */
typedef struct PlayerWepDesc {
    u32 reserved_00[5];      /* TODO: identify fields 0x00-0x13 */
    PlayerWepDescSub sub_14; /* 0x14: nested weapon/effect descriptor */
} PlayerWepDesc;

STATIC_ASSERT(offsetof(PlayerWepDesc, sub_14) == 0x14U, "PlayerWepDesc sub_14 mismatch");

/* Per-actor weapon/pose state block passed as p2. */
typedef struct PlayerWepState {
    u32 state_flags;                  /* 0x00: active state bitflags */
    u32 reserved_04[10];              /* TODO: identify fields 0x04-0x2B */
    void *anim_table_2c;              /* 0x2C: state transition table pointer */
    const PlayerWepDescEntry *cur_desc_30; /* 0x30: active state descriptor entry */
    s8 cur_state_34;                  /* 0x34: active state ID */
    u8 reserved_35[3];                /* TODO: identify bytes 0x35-0x37 */
    u32 reserved_38[2];               /* TODO: identify words 0x38-0x3F */
    f32 timer_40;                     /* 0x40: elapsed state timer */
    u32 reserved_44[4];               /* TODO: identify fields 0x44-0x53 */
    Vec3f interp_pos_54;              /* 0x54: interpolated position vector */
    u32 reserved_60;                  /* TODO: identify word at 0x60 */
    f32 progress_64;                  /* 0x64: normalized interpolation/timer progress */
    u8 reserved_68[0x66];             /* TODO: identify fields 0x68-0xCD */
    u8 slot_ce;                       /* 0xCE: pose slot byte compared against actor slots */
    s8 anim_done_flag;                /* 0xCF: non-zero when current sequence finishes */
    u32 reserved_d0[12];              /* TODO: identify fields 0xD0-0xFF */
    void *on_enter_100;               /* 0x100: state enter dispatch callback */
    u32 reserved_104[2];              /* TODO: identify fields 0x104-0x10B */
    void *on_event_10c;               /* 0x10C: state event callback */
    u32 reserved_110;                 /* TODO: identify word at 0x110 */
    void *on_post_update_114;         /* 0x114: post-update matrix build callback */
    u32 reserved_118;                 /* TODO: identify word at 0x118 */
    void *target_11c;                 /* 0x11C: attached/linked target actor */
    f32 angle_120;                    /* 0x120: spin/roll angle */
    f32 pitch_124;                    /* 0x124: pitch/yaw delta angle */
} PlayerWepState;

STATIC_ASSERT(offsetof(PlayerWepState, state_flags) == 0x00U, "PlayerWepState state_flags mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepState, anim_table_2c) == 0x2CU, "PlayerWepState anim_table_2c mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, cur_desc_30) == 0x30U, "PlayerWepState cur_desc_30 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, cur_state_34) == 0x34U, "PlayerWepState cur_state_34 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_40) == 0x40U, "PlayerWepState timer_40 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, interp_pos_54) == 0x54U, "PlayerWepState interp_pos_54 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, progress_64) == 0x64U, "PlayerWepState progress_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, slot_ce) == 0xCEU, "PlayerWepState slot_ce mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, anim_done_flag) == 0xCFU, "PlayerWepState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, on_enter_100) == 0x100U, "PlayerWepState on_enter_100 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, on_event_10c) == 0x10CU, "PlayerWepState on_event_10c mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, on_post_update_114) == 0x114U, "PlayerWepState on_post_update_114 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, target_11c) == 0x11CU, "PlayerWepState target_11c mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, angle_120) == 0x120U, "PlayerWepState angle_120 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, pitch_124) == 0x124U, "PlayerWepState pitch_124 mismatch");
#endif

/* Actor instance fields accessed by player_weapons_part11 callbacks. */
typedef struct PlayerWepActor {
    u8 kind_00;                  /* 0x00: actor kind byte */
    u8 reserved_01[3];           /* TODO: identify bytes 0x01-0x03 */
    Vec3f pos;                   /* 0x04: world position */
    u32 reserved_10;             /* TODO: identify word at 0x10 */
    const PlayerWepDesc *desc;   /* 0x14: actor descriptor pointer */
    Vec3f vel;                   /* 0x18: linear velocity */
    u32 reserved_24[7];          /* TODO: identify fields 0x24-0x3F */
    Vec3f scale;                 /* 0x40: actor scale vector */
    Quat4f orient_quat_4c;       /* 0x4C: base orientation quaternion */
    f32 yaw_5c;                  /* 0x5C: heading/yaw angle in radians */
    u32 reserved_60;             /* TODO: identify word at 0x60 */
    Matrix4f world_mtx_64;       /* 0x64: world transform matrix */
    u8 reserved_a4[0x22];        /* TODO: identify fields 0xA4-0xC5 */
    s16 flag_c6;                 /* 0xC6: override flag forcing step FX when 1 */
    u32 reserved_c8[6];          /* TODO: identify fields 0xC8-0xDF */
    u32 status_flags;            /* 0xE0: actor status bitflags */
    f32 slot_e4;                 /* 0xE4: primary animation timer/weight */
    s16 slot_e8;                 /* 0xE8: primary animation slot ID */
    s16 slot_ea;                 /* 0xEA: secondary animation slot ID */
    s16 slot_ec;                 /* 0xEC: animation frame/duration parameter */
    u16 reserved_ee;             /* TODO: identify halfword at 0xEE */
    u32 reserved_f0[7];          /* TODO: identify fields 0xF0-0x10B */
    s16 slot_10c;                /* 0x10C: alternate animation duration parameter */
    u16 reserved_10e;            /* TODO: identify halfword at 0x10E */
    u32 reserved_110;            /* TODO: identify word at 0x110 */
    f32 slot_114;                /* 0x114: alternate animation timer */
    u32 reserved_118[14];        /* TODO: identify fields 0x118-0x14F */
    u8 pose_150[0x34];           /* 0x150: inline pose state block header */
    s8 state_184;                /* 0x184: inline pose state ID (offset 0x34 within pose_150) */
    u8 reserved_185[0x4F];       /* TODO: identify fields 0x185-0x1D3 */
    void *sub_target_1d4;        /* 0x1D4: linked sub-target actor */
    u32 reserved_1d8[21];        /* TODO: identify fields 0x1D8-0x22B */
    Vec3f anchor_pos_22c;        /* 0x22C: saved anchor world position */
} PlayerWepActor;

STATIC_ASSERT(offsetof(PlayerWepActor, pos) == 0x04U, "PlayerWepActor pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepActor, desc) == 0x14U, "PlayerWepActor desc mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, vel) == 0x18U, "PlayerWepActor vel mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, scale) == 0x40U, "PlayerWepActor scale mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, orient_quat_4c) == 0x4CU, "PlayerWepActor orient_quat_4c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, yaw_5c) == 0x5CU, "PlayerWepActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, world_mtx_64) == 0x64U, "PlayerWepActor world_mtx_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, flag_c6) == 0xC6U, "PlayerWepActor flag_c6 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, status_flags) == 0xE0U, "PlayerWepActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, slot_e4) == 0xE4U, "PlayerWepActor slot_e4 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, slot_e8) == 0xE8U, "PlayerWepActor slot_e8 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, slot_ea) == 0xEAU, "PlayerWepActor slot_ea mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, slot_ec) == 0xECU, "PlayerWepActor slot_ec mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, slot_10c) == 0x10CU, "PlayerWepActor slot_10c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, slot_114) == 0x114U, "PlayerWepActor slot_114 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, pose_150) == 0x150U, "PlayerWepActor pose_150 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, state_184) == 0x184U, "PlayerWepActor state_184 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, sub_target_1d4) == 0x1D4U, "PlayerWepActor sub_target_1d4 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, anchor_pos_22c) == 0x22CU, "PlayerWepActor anchor_pos_22c mismatch");
#endif

#endif /* PLAYER_WEAPONS_PART11_H */
