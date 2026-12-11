#ifndef PLAYER_WEAPONS_PART08_H
#define PLAYER_WEAPONS_PART08_H

#include "common.h"
#include "types/swarm_structs.h"

/* Scene registry header overlay for reading the active scene mode word. */
typedef struct PlayerWepSceneHeader {
    s32 mode_00; /* 0x00: active scene mode (4 skips setting actor flag 0x08000000) */
} PlayerWepSceneHeader;

STATIC_ASSERT(offsetof(PlayerWepSceneHeader, mode_00) == 0x00U, "PlayerWepSceneHeader mode_00 mismatch");

/* Render-set entry header returned by RenderSet_Update_0060. */
typedef struct PlayerWepRenderSetEntry {
    s32 entry_type; /* 0x00: asset/render entry type code (1..13) */
} PlayerWepRenderSetEntry;

STATIC_ASSERT(offsetof(PlayerWepRenderSetEntry, entry_type) == 0x00U, "PlayerWepRenderSetEntry entry_type mismatch");

/* Weighted random selection entry in kPlayerTable_0090..0096 tables. */
typedef struct PlayerWepWeightedItem {
    s16 item_id;
    s16 weight;
} PlayerWepWeightedItem;

STATIC_ASSERT(sizeof(PlayerWepWeightedItem) == 0x04U, "PlayerWepWeightedItem size mismatch");

/* Weighted random selection pool used with ActorFx_Stub_0074/Get_0075/Update_0076. */
typedef struct PlayerWepWeightedPool {
    s16 count;
    PlayerWepWeightedItem entries[25];
    s16 end_sentinel;
} PlayerWepWeightedPool;

STATIC_ASSERT(sizeof(PlayerWepWeightedPool) == 0x68U, "PlayerWepWeightedPool size mismatch");

/* Weapon/turret actor descriptor referenced by PlayerWepActor::desc_14. */
typedef struct PlayerWepDesc {
    u8 reserved_00[0x20]; /* TODO: identify fields 0x00-0x1F */
    s32 evt_flags_20;     /* 0x20: world event bitmask passed to WorldEvt_Update_0041 */
    s32 evt_extra_24;     /* 0x24: auxiliary descriptor word */
    u8 reserved_28[0x30]; /* TODO: identify fields 0x28-0x57 */
    s32 bone_id_58;       /* 0x58: primary pitch/pivot bone node ID */
    s32 bone_id_5c;       /* 0x5C: secondary yaw/turret bone node ID (-1 if none) */
} PlayerWepDesc;

STATIC_ASSERT(offsetof(PlayerWepDesc, evt_flags_20) == 0x20U, "PlayerWepDesc evt_flags_20 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, evt_extra_24) == 0x24U, "PlayerWepDesc evt_extra_24 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, bone_id_58) == 0x58U, "PlayerWepDesc bone_id_58 mismatch");
STATIC_ASSERT(offsetof(PlayerWepDesc, bone_id_5c) == 0x5CU, "PlayerWepDesc bone_id_5c mismatch");

/* Spawner actor descriptor layout referenced by PlayerWepActor::desc_14. */
typedef struct PlayerWepSpawnerDesc {
    u8 reserved_00[0x14]; /* TODO: identify fields 0x00-0x13 */
    u32 flags_14;         /* 0x14: spawner behavior bitflags */
    s32 spawn_mode_18;    /* 0x18: spawn dispatch mode (0=asset, 1=fx group, 2=weighted drop) */
    s16 init_count_1c;    /* 0x1C: initial remaining spawn budget */
    s16 max_active_1e;    /* 0x1E: maximum concurrent active spawned entities */
    f32 cooldown_min_20;  /* 0x20: minimum respawn cooldown seconds */
    f32 cooldown_max_24;  /* 0x24: maximum respawn cooldown seconds */
    s16 span_id_28;       /* 0x28: mesh container span / pickup table index (-1 if none) */
    s16 render_set_id_2a; /* 0x2A: render-set table lookup index (-1 if none) */
    Vec3f spawn_scale_2c; /* 0x2C: spawned mesh scale vector */
    s16 fx_group_38;      /* 0x38: display-list effect group ID for mode 1 */
} PlayerWepSpawnerDesc;

STATIC_ASSERT(offsetof(PlayerWepSpawnerDesc, flags_14) == 0x14U, "PlayerWepSpawnerDesc flags_14 mismatch");
STATIC_ASSERT(offsetof(PlayerWepSpawnerDesc, spawn_mode_18) == 0x18U, "PlayerWepSpawnerDesc spawn_mode_18 mismatch");
STATIC_ASSERT(offsetof(PlayerWepSpawnerDesc, init_count_1c) == 0x1CU, "PlayerWepSpawnerDesc init_count_1c mismatch");
STATIC_ASSERT(offsetof(PlayerWepSpawnerDesc, max_active_1e) == 0x1EU, "PlayerWepSpawnerDesc max_active_1e mismatch");
STATIC_ASSERT(offsetof(PlayerWepSpawnerDesc, cooldown_min_20) == 0x20U, "PlayerWepSpawnerDesc cooldown_min_20 mismatch");
STATIC_ASSERT(offsetof(PlayerWepSpawnerDesc, cooldown_max_24) == 0x24U, "PlayerWepSpawnerDesc cooldown_max_24 mismatch");
STATIC_ASSERT(offsetof(PlayerWepSpawnerDesc, span_id_28) == 0x28U, "PlayerWepSpawnerDesc span_id_28 mismatch");
STATIC_ASSERT(offsetof(PlayerWepSpawnerDesc, render_set_id_2a) == 0x2AU, "PlayerWepSpawnerDesc render_set_id_2a mismatch");
STATIC_ASSERT(offsetof(PlayerWepSpawnerDesc, spawn_scale_2c) == 0x2CU, "PlayerWepSpawnerDesc spawn_scale_2c mismatch");
STATIC_ASSERT(offsetof(PlayerWepSpawnerDesc, fx_group_38) == 0x38U, "PlayerWepSpawnerDesc fx_group_38 mismatch");

typedef void (*PlayerWepStateUpdateFn)(void *actor_raw, void *state_raw);

/* Active state descriptor entry referenced by PlayerWepState::cur_state_30. */
typedef struct PlayerWepStateEntry {
    u32 reserved_00[2];               /* TODO: identify header words 0x00-0x07 */
    PlayerWepStateUpdateFn on_update; /* 0x08: per-frame state update callback */
} PlayerWepStateEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepStateEntry, on_update) == 0x08U, "PlayerWepStateEntry on_update mismatch");
#endif

/* Damage event payload passed as p3 to PlayerWep_Update_0118. */
typedef struct PlayerWepDamageInfo {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    s32 damage_04;   /* 0x04: incoming health damage amount */
} PlayerWepDamageInfo;

STATIC_ASSERT(offsetof(PlayerWepDamageInfo, damage_04) == 0x04U, "PlayerWepDamageInfo damage_04 mismatch");

/* Per-actor weapon/spawner state block (passed as p2 or embedded at actor + 0x150). */
typedef struct PlayerWepState {
    u32 reserved_00;                  /* TODO: identify word at 0x00 */
    s32 health_04;                    /* 0x04: current health value */
    u8 reserved_08[0x24];             /* TODO: identify fields 0x08-0x2B */
    void *state_table_2c;             /* 0x2C: state transition table pointer */
    PlayerWepStateEntry *cur_state_30; /* 0x30: active state descriptor */
    s8 state_34;                      /* 0x34: current state index */
    u8 reserved_35[0x0B];             /* TODO: identify fields 0x35-0x3F */
    f32 timer_40;                     /* 0x40: elapsed state/spawn timer */
    u8 reserved_44[0x20];             /* TODO: identify fields 0x44-0x63 */
    f32 cooldown_64;                  /* 0x64: target cooldown threshold */
    u8 reserved_68[0x31];             /* TODO: identify fields 0x68-0x98 */
    s8 life_param_99;                 /* 0x99 (actor + 0x1E9): mesh spawn life parameter */
    u8 reserved_9a[0x06];             /* TODO: identify fields 0x9A-0x9F */
    f32 yaw_a0;                       /* 0xA0 (actor + 0x1F0): target/turret yaw angle */
    u8 reserved_a4[0x2B];             /* TODO: identify fields 0xA4-0xCE */
    s8 anim_done_flag;                /* 0xCF: animation completion flag */
    u8 reserved_d0[0x30];             /* TODO: identify fields 0xD0-0xFF */
    void *update_fn_100;              /* 0x100: per-frame actor update callback */
    u32 reserved_104;                 /* TODO: identify word at 0x104 */
    void *damage_fn_108;              /* 0x108: incoming damage callback */
    u8 reserved_10c[0x10];            /* TODO: identify fields 0x10C-0x11B */
    s32 active_count_11c;             /* 0x11C (actor + 0x26C): active spawned count / pitch bits */
    s32 remaining_120;                /* 0x120 (actor + 0x270): remaining spawn count */
} PlayerWepState;

STATIC_ASSERT(offsetof(PlayerWepState, health_04) == 0x04U, "PlayerWepState health_04 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepState, state_table_2c) == 0x2CU, "PlayerWepState state_table_2c mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, cur_state_30) == 0x30U, "PlayerWepState cur_state_30 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, state_34) == 0x34U, "PlayerWepState state_34 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, timer_40) == 0x40U, "PlayerWepState timer_40 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, cooldown_64) == 0x64U, "PlayerWepState cooldown_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, life_param_99) == 0x99U, "PlayerWepState life_param_99 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, yaw_a0) == 0xA0U, "PlayerWepState yaw_a0 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, anim_done_flag) == 0xCFU, "PlayerWepState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, update_fn_100) == 0x100U, "PlayerWepState update_fn_100 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, damage_fn_108) == 0x108U, "PlayerWepState damage_fn_108 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, active_count_11c) == 0x11CU, "PlayerWepState active_count_11c mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, remaining_120) == 0x120U, "PlayerWepState remaining_120 mismatch");
#endif

/* Actor instance layout accessed by player_weapons_part08 routines. */
typedef struct PlayerWepActor {
    u32 reserved_00;             /* TODO: identify header word at 0x00 */
    Vec3f pos_04;                /* 0x04: world position */
    void *sector_10;             /* 0x10: current world sector/cell pointer */
    void *desc_14;               /* 0x14: pointer to weapon or spawner descriptor */
    Vec3f vel_18;                /* 0x18: velocity / launch vector */
    u8 reserved_24[0x1C];        /* TODO: identify fields 0x24-0x3F */
    Vec3f scale_40;              /* 0x40: local scale vector */
    Quat4f orient_4c;            /* 0x4C: base orientation quaternion */
    f32 yaw_5c;                  /* 0x5C: actor yaw angle */
    u32 reserved_60;             /* TODO: identify word at 0x60 */
    Matrix4f world_mtx_64;       /* 0x64: composed world transform matrix */
    u8 reserved_a4[0x20];        /* TODO: identify fields 0xA4-0xC3 */
    u16 type_c4;                 /* 0xC4: actor type identifier */
    u8 reserved_c6[0x1A];        /* TODO: identify fields 0xC6-0xDF */
    u32 status_flags;            /* 0xE0: actor status bitflags */
    u8 reserved_e4[0x6C];        /* TODO: identify fields 0xE4-0x14F */
    PlayerWepState inline_state; /* 0x150: inline weapon/spawner state block */
} PlayerWepActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepActor, pos_04) == 0x04U, "PlayerWepActor pos_04 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, sector_10) == 0x10U, "PlayerWepActor sector_10 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, desc_14) == 0x14U, "PlayerWepActor desc_14 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, vel_18) == 0x18U, "PlayerWepActor vel_18 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, scale_40) == 0x40U, "PlayerWepActor scale_40 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, orient_4c) == 0x4CU, "PlayerWepActor orient_4c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, yaw_5c) == 0x5CU, "PlayerWepActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, world_mtx_64) == 0x64U, "PlayerWepActor world_mtx_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, type_c4) == 0xC4U, "PlayerWepActor type_c4 mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, status_flags) == 0xE0U, "PlayerWepActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, inline_state) == 0x150U, "PlayerWepActor inline_state mismatch");
#endif

/* Bone matrix callback context passed as p2 to PlayerWep_Update_0117. */
typedef struct PlayerWepBoneCallbackCtx {
    PlayerWepActor *actor; /* 0x00: owning actor instance */
    u8 reserved_04[0x8C];  /* TODO: identify fields 0x04-0x8F */
    s32 bone_id_90;        /* 0x90: bone node ID currently being evaluated */
} PlayerWepBoneCallbackCtx;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepBoneCallbackCtx, actor) == 0x00U, "PlayerWepBoneCallbackCtx actor mismatch");
STATIC_ASSERT(offsetof(PlayerWepBoneCallbackCtx, bone_id_90) == 0x90U, "PlayerWepBoneCallbackCtx bone_id_90 mismatch");
#endif

#endif /* PLAYER_WEAPONS_PART08_H */
