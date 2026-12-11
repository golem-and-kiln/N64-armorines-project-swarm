#ifndef MISSION_MISSION_CORE_PART05_H
#define MISSION_MISSION_CORE_PART05_H

#include "common.h"
#include "types/swarm_structs.h"

/* Boss health scaling, limb charge, and cooldown constants. */
#define MISSION_CORE_WORLD_MODE_ALT          0x20
#define MISSION_CORE_HP_SCALE_STD_F          1.0f
#define MISSION_CORE_HP_SCALE_ALT_F          1.5f
#define MISSION_CORE_CORE_BASE_HP_F          256000.0f
#define MISSION_CORE_LIMB_BASE_HP_F          19200.0f
#define MISSION_CORE_INIT_SPAWN_TIMER        60
#define MISSION_CORE_SPAWN_DELAY_STD         4
#define MISSION_CORE_SPAWN_DELAY_ALT         2
#define MISSION_CORE_MAX_MINIONS_STD         5
#define MISSION_CORE_MAX_MINIONS_ALT         8
#define MISSION_CORE_SPAWN_TICKS_PER_UNIT    15
#define MISSION_CORE_SPAWN_HP_BONUS_TICKS    45

/* Attack slot initial values, damage steps, and regeneration limits. */
#define MISSION_CORE_SLOT_CHARGE_MAX_F       512.0f
#define MISSION_CORE_SLOT_CHARGE_STEP_F      170.0f
#define MISSION_CORE_SLOT_FX_TIMER_INIT_F    150.0f
#define MISSION_CORE_SLOT_FX_TIMER_MIN_F     1.0f
#define MISSION_CORE_SLOT_COOLDOWN_READY_F   1.0f
#define MISSION_CORE_SLOT_COOLDOWN_SET_F     3.0f
#define MISSION_CORE_SLOT_REGEN_RATE_F       3.0f

/* Angular, distance, and forward-probe math constants. */
#define MISSION_CORE_PI_F                    3.1415927410125732f
#define MISSION_CORE_PROBE_OFFSET_D          100.0
#define MISSION_CORE_NO_TARGET_RANGE_F       (-1.0f)
#define MISSION_CORE_ALIGN_TOL_5_DEG_F       0.0872664749622345f
#define MISSION_CORE_ALIGN_TOL_3_DEG_F       0.05235988274216652f
#define MISSION_CORE_MELEE_RANGE_F           563.2000122070312f
#define MISSION_CORE_CHARGE_MIN_RANGE_F      2048.0f
#define MISSION_CORE_CHARGE_CLOSE_DIST_F     1433.5999755859375f

/* Scene resource and linked actor identifiers for MissionCore_Update_0057. */
#define MISSION_CORE_ACTOR_MODEL_TAG         0x1590
#define MISSION_CORE_SPAWN_RSET_ID           0x1393
#define MISSION_CORE_AUX_ACTOR_A_ID          0x157D
#define MISSION_CORE_AUX_ACTOR_B_ID          0x157E
#define MISSION_CORE_MINION_TAG_D9           0xD9U
#define MISSION_CORE_ACTOR_KIND_1            1
#define MISSION_CORE_RENDER_LIST_CAP         128U

/* Boss phase IDs, slot counts, and health-bar percentage scaling. */
#define MISSION_CORE_PHASE_LIMBS             1
#define MISSION_CORE_PHASE_CORE              2
#define MISSION_CORE_ATTACK_SLOT_COUNT       3
#define MISSION_CORE_PART_GROUP_COUNT        13U
#define MISSION_CORE_PART_SLOT_LIMB_BASE     10U
#define MISSION_CORE_HP_SHIFT                8
#define MISSION_CORE_HP_PCT_MAX              100
#define MISSION_CORE_INIT_AI_HP              0xFF00
#define MISSION_CORE_INIT_ACTION_FLAGS       0x1FFFU
#define MISSION_CORE_PROGRESS_INIT_STD       0x80U
#define MISSION_CORE_PROGRESS_INIT_ALT       0xFFU
#define MISSION_CORE_PROGRESS_MAX            0xFFU
#define MISSION_CORE_PROGRESS_CHECK_OFFSET   5
#define MISSION_CORE_PROGRESS_LIMIT          0x100
#define MISSION_CORE_RAND_MOD                255
#define MISSION_CORE_RAND_PCT_DIV            100
#define MISSION_CORE_CHANCE_NUM_RANGED       6
#define MISSION_CORE_CHANCE_NUM_MELEE        12

/* State ID range during which limb expose/recover triggers are suppressed. */
#define MISSION_CORE_BUSY_STATE_MIN          6U
#define MISSION_CORE_BUSY_STATE_SPAN         9U

/* Attack slot bitflags in MissionCoreAttackSlot::flags_00. */
#define MISSION_CORE_SLOT_FLAG_ACTIVE        0x00000001U
#define MISSION_CORE_SLOT_FLAG_BUSY          0x00000002U
#define MISSION_CORE_SLOT_FLAG_MASK          (MISSION_CORE_SLOT_FLAG_ACTIVE | MISSION_CORE_SLOT_FLAG_BUSY)

/* Actor and AI bitflags updated by boss setup and per-frame tick. */
#define MISSION_CORE_AI_FLAG_NO_TARGET       0x20000000U
#define MISSION_CORE_ACTOR_FLAG_2000         0x00002000U
#define MISSION_CORE_ACTOR_FLAG_10000        0x00010000U
#define MISSION_CORE_ACTOR_FLAG_10000000     0x10000000U
#define MISSION_CORE_DESC_FLAG_400000        0x00400000U
#define MISSION_CORE_PART_FLAG_SLOT0         0x00020000U
#define MISSION_CORE_PART_FLAG_SLOT2         0x00040000U
#define MISSION_CORE_PART_FLAG_SLOT1         0x00080000U

/* WorldEvt_Update_0016 transition event IDs used by boss controller callbacks. */
#define MISSION_CORE_EVT_INIT                0x00U
#define MISSION_CORE_EVT_IDLE                0x03U
#define MISSION_CORE_EVT_ADVANCE             0x04U
#define MISSION_CORE_EVT_TURN                0x05U
#define MISSION_CORE_EVT_SLOT0_ATTACK        0x06
#define MISSION_CORE_EVT_SLOT1_ATTACK        0x07
#define MISSION_CORE_EVT_SLOT2_ATTACK        0x08
#define MISSION_CORE_EVT_SLOT0_EXPOSE        0x09U
#define MISSION_CORE_EVT_SLOT1_EXPOSE        0x0AU
#define MISSION_CORE_EVT_SLOT2_EXPOSE        0x0BU
#define MISSION_CORE_EVT_SLOT0_RECOVER       0x0C
#define MISSION_CORE_EVT_SLOT1_RECOVER       0x0D
#define MISSION_CORE_EVT_SLOT2_RECOVER       0x0E
#define MISSION_CORE_EVT_RANGED_ATTACK       0x0FU
#define MISSION_CORE_EVT_MELEE_ATTACK        0x10U
#define MISSION_CORE_EVT_SPAWN_MINION        0x11U
#define MISSION_CORE_EVT_DEATH_HIT           0x12U
#define MISSION_CORE_EVT_DEATH_TICK          0x13U

/* Callback function pointer types installed on MissionCoreAiState. */
typedef void (*MissionCoreStateTickFn)(void *actor, void *ai_state);
typedef s32 (*MissionCoreUpdateFn)(s32 actor_addr, s32 ai_state_addr);
typedef void (*MissionCoreRenderFn)(void *actor, s32 pose_param, void *render_desc);
typedef void (*MissionCoreDamageFn)(s32 actor_addr, void *ai_state, void *hit_info);
typedef void (*MissionCoreCleanupFn)(s32 param_a, void *param_b);

/* Signed 32-bit word view overlaid on byte-array globals such as gWorldState_0094. */
typedef struct MissionCoreIntSlot {
    s32 value;
} MissionCoreIntSlot;

STATIC_ASSERT(sizeof(MissionCoreIntSlot) == 0x04U,
              "MissionCoreIntSlot size mismatch");

/* Frame timing block overlaid on kCameraTable_0008. */
typedef struct MissionCoreFrameTiming {
    f32 reserved_00;   /* TODO: identify frame timing word at 0x00 */
    f32 frame_step_04; /* 0x04: per-frame time step */
} MissionCoreFrameTiming;

STATIC_ASSERT(offsetof(MissionCoreFrameTiming, frame_step_04) == 0x04U,
              "MissionCoreFrameTiming frame_step_04 mismatch");

/* Static actor descriptor referenced at MissionCoreActor::desc_14. */
typedef struct MissionCoreActorDesc {
    s32 kind_00;           /* 0x00: actor class/kind identifier (1 = active enemy) */
    u8 reserved_04[0x10U]; /* TODO: identify descriptor fields 0x04-0x13 */
    u32 flags_14;          /* 0x14: descriptor flags (bit 0x400000 set on boss init) */
} MissionCoreActorDesc;

STATIC_ASSERT(offsetof(MissionCoreActorDesc, kind_00) == 0x00U,
              "MissionCoreActorDesc kind_00 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActorDesc, flags_14) == 0x14U,
              "MissionCoreActorDesc flags_14 mismatch");

/* Actor instance fields accessed by boss setup, target tracking, and damage hooks. */
typedef struct MissionCoreActor {
    u32 reserved_00;               /* TODO: identify header word at 0x00 */
    Vec3f pos;                     /* 0x04: world-space position */
    u32 reserved_10;               /* TODO: identify word at 0x10 */
    MissionCoreActorDesc *desc_14; /* 0x14: static actor descriptor */
    u8 reserved_18[0x44U];         /* TODO: identify fields 0x18-0x5B */
    f32 yaw_5c;                    /* 0x5C: facing yaw angle in radians */
    u8 reserved_60[0x64U];         /* TODO: identify fields 0x60-0xC3 */
    u16 group_tag_c4;              /* 0xC4: actor group/tag identifier */
    u8 reserved_c6[0x1AU];         /* TODO: identify fields 0xC6-0xDF */
    u32 flags_e0;                  /* 0xE0: actor visibility and sensor bitflags */
    u8 reserved_e4[0x1C0U];        /* TODO: identify fields 0xE4-0x2A3 */
    u32 part_flags_2a4;            /* 0x2A4: boss part effect/damage bitflags */
} MissionCoreActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreActor, pos) == 0x04U,
              "MissionCoreActor pos mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, desc_14) == 0x14U,
              "MissionCoreActor desc_14 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, yaw_5c) == 0x5CU,
              "MissionCoreActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, group_tag_c4) == 0xC4U,
              "MissionCoreActor group_tag_c4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, flags_e0) == 0xE0U,
              "MissionCoreActor flags_e0 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, part_flags_2a4) == 0x2A4U,
              "MissionCoreActor part_flags_2a4 mismatch");
#endif

/* Active render actor pointer list overlaid at gRenderState_0102. */
typedef struct MissionCoreRenderList {
    MissionCoreActor *entries[MISSION_CORE_RENDER_LIST_CAP]; /* 0x000: active actor pointers */
} MissionCoreRenderList;

/* Damage target metadata referenced by MissionCoreHitInfo::target_10. */
typedef struct MissionCoreHitTarget {
    u8 reserved_00[0x6CU]; /* TODO: identify fields 0x00-0x6B */
    u32 part_mask_6c;      /* 0x6C: bitmask of struck boss part slots (bits 0..12) */
} MissionCoreHitTarget;

STATIC_ASSERT(offsetof(MissionCoreHitTarget, part_mask_6c) == 0x6CU,
              "MissionCoreHitTarget part_mask_6c mismatch");

/* Hit/damage event block passed as the third parameter to MissionCore_Update_0058. */
typedef struct MissionCoreHitInfo {
    u32 reserved_00;               /* TODO: identify header word at 0x00 */
    s32 damage_04;                 /* 0x04: incoming hit damage */
    u8 reserved_08[0x08U];         /* TODO: identify fields 0x08-0x0F */
    MissionCoreHitTarget *target_10; /* 0x10: hit target descriptor with part bitmask */
} MissionCoreHitInfo;

STATIC_ASSERT(offsetof(MissionCoreHitInfo, damage_04) == 0x04U,
              "MissionCoreHitInfo damage_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreHitInfo, target_10) == 0x10U,
              "MissionCoreHitInfo target_10 mismatch");

/* Active state descriptor referenced at MissionCoreAiState::state_desc_30. */
typedef struct MissionCoreStateDesc {
    u8 reserved_00[0x08U];            /* TODO: identify state descriptor header 0x00-0x07 */
    MissionCoreStateTickFn on_tick_08; /* 0x08: per-frame state tick callback */
} MissionCoreStateDesc;

STATIC_ASSERT(offsetof(MissionCoreStateDesc, on_tick_08) == 0x08U,
              "MissionCoreStateDesc on_tick_08 mismatch");

/* 16-byte navigation goal snapshot stored at offsets 0xA4 and 0xB4 of MissionCoreAiState. */
typedef struct MissionCoreGoalRecord {
    Vec3f pos;    /* 0x00: world-space goal position */
    u32 meta_0c;  /* 0x0C: TODO: identify 4th word of goal record */
} MissionCoreGoalRecord;

STATIC_ASSERT(sizeof(MissionCoreGoalRecord) == 0x10U,
              "MissionCoreGoalRecord size mismatch");

/* AI state controller block passed to boss callbacks. */
typedef struct MissionCoreAiState {
    u32 flags_00;                         /* 0x00: AI status flags (bit 0x20000000 = no target) */
    s32 cur_hp_04;                        /* 0x04: AI health value */
    s32 max_hp_08;                        /* 0x08: AI max health value */
    u32 action_flags_0c;                  /* 0x0C: enabled attack/action bitflags */
    u8 reserved_10[0x1CU];                /* TODO: identify fields 0x10-0x2B */
    void *state_table_2c;                 /* 0x2C: boss state table pointer */
    MissionCoreStateDesc *state_desc_30;  /* 0x30: current state descriptor */
    u8 state_id_34;                       /* 0x34: current state index */
    u8 reserved_35[0x57U];                /* TODO: identify fields 0x35-0x8B */
    s32 timer_8c;                         /* 0x8C: target-loss timer cleared when target is NULL */
    u8 reserved_90[0x14U];                /* TODO: identify fields 0x90-0xA3 */
    MissionCoreGoalRecord goal_a4;        /* 0xA4: current navigation goal snapshot */
    MissionCoreGoalRecord prev_goal_b4;   /* 0xB4: previous frame navigation goal snapshot */
    u8 reserved_c4[0x0BU];                /* TODO: identify fields 0xC4-0xCE */
    s8 phase_ready_cf;                    /* 0xCF: non-zero when state animation/phase finished */
    u8 progress_d0;                       /* 0xD0: unsigned boss aggression/progress byte */
    u8 reserved_d1[0x2FU];                /* TODO: identify fields 0xD1-0xFF */
    MissionCoreUpdateFn on_update_100;    /* 0x100: main per-frame update callback */
    MissionCoreRenderFn on_render_104;    /* 0x104: custom render callback */
    MissionCoreDamageFn on_damage_108;    /* 0x108: hit/damage callback */
    u8 reserved_10c[0x0CU];               /* TODO: identify fields 0x10C-0x117 */
    MissionCoreCleanupFn on_cleanup_118;  /* 0x118: cleanup/despawn callback */
} MissionCoreAiState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreAiState, flags_00) == 0x00U,
              "MissionCoreAiState flags_00 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, action_flags_0c) == 0x0CU,
              "MissionCoreAiState action_flags_0c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, state_table_2c) == 0x2CU,
              "MissionCoreAiState state_table_2c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, state_desc_30) == 0x30U,
              "MissionCoreAiState state_desc_30 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, state_id_34) == 0x34U,
              "MissionCoreAiState state_id_34 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, timer_8c) == 0x8CU,
              "MissionCoreAiState timer_8c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, goal_a4) == 0xA4U,
              "MissionCoreAiState goal_a4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, prev_goal_b4) == 0xB4U,
              "MissionCoreAiState prev_goal_b4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, phase_ready_cf) == 0xCFU,
              "MissionCoreAiState phase_ready_cf mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, progress_d0) == 0xD0U,
              "MissionCoreAiState progress_d0 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, on_update_100) == 0x100U,
              "MissionCoreAiState on_update_100 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, on_render_104) == 0x104U,
              "MissionCoreAiState on_render_104 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, on_damage_108) == 0x108U,
              "MissionCoreAiState on_damage_108 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, on_cleanup_118) == 0x118U,
              "MissionCoreAiState on_cleanup_118 mismatch");
#endif

/* Target sensor sub-record at offset 0x04 of MissionCoreBossState. */
typedef struct MissionCoreTargetSensor {
    u32 reserved_00;        /* TODO: identify sensor header word at 0x00 */
    void *target_actor_04;  /* 0x04 (boss 0x08): locked target actor pointer (NULL if lost) */
    f32 target_yaw_08;      /* 0x08 (boss 0x0C): signed yaw delta to locked target */
    u8 reserved_0c[0x18U];  /* TODO: identify sensor fields 0x0C-0x23 */
    f32 target_dist_24;     /* 0x24 (boss 0x28): sensor-reported distance to locked target */
    u8 reserved_28[0x60U];  /* TODO: identify sensor fields 0x28-0x87 */
} MissionCoreTargetSensor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionCoreTargetSensor) == 0x88U,
              "MissionCoreTargetSensor size mismatch");
STATIC_ASSERT(offsetof(MissionCoreTargetSensor, target_actor_04) == 0x04U,
              "MissionCoreTargetSensor target_actor_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreTargetSensor, target_yaw_08) == 0x08U,
              "MissionCoreTargetSensor target_yaw_08 mismatch");
STATIC_ASSERT(offsetof(MissionCoreTargetSensor, target_dist_24) == 0x24U,
              "MissionCoreTargetSensor target_dist_24 mismatch");
#endif

/* Stride-0x18 attack/limb slot entry at MissionCoreBossState::attack_slots_90. */
typedef struct MissionCoreAttackSlot {
    u32 flags_00;             /* 0x00: bit 0=active/intact, bit 1=busy/exposed */
    f32 charge_04;            /* 0x04: shield/charge meter (0..512.0f) */
    f32 destroyed_fx_timer_08; /* 0x08: post-destruction part-flag effect timer */
    f32 hit_cooldown_0c;      /* 0x0C: per-slot hit-accept cooldown timer */
    s32 recover_event_10;     /* 0x10: WorldEvt_Update_0016 event ID when charge refills */
    s32 event_id_14;          /* 0x14: attack event ID selected by MissionCore_Update_0093 */
} MissionCoreAttackSlot;

STATIC_ASSERT(sizeof(MissionCoreAttackSlot) == 0x18U,
              "MissionCoreAttackSlot size mismatch");
STATIC_ASSERT(offsetof(MissionCoreAttackSlot, charge_04) == 0x04U,
              "MissionCoreAttackSlot charge_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAttackSlot, destroyed_fx_timer_08) == 0x08U,
              "MissionCoreAttackSlot destroyed_fx_timer_08 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAttackSlot, hit_cooldown_0c) == 0x0CU,
              "MissionCoreAttackSlot hit_cooldown_0c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAttackSlot, recover_event_10) == 0x10U,
              "MissionCoreAttackSlot recover_event_10 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAttackSlot, event_id_14) == 0x14U,
              "MissionCoreAttackSlot event_id_14 mismatch");

/* Stride-0x68 per-part health and RenderFx record at MissionCoreBossState::part_slots_120. */
typedef struct MissionCorePartSlot {
    s32 hp_00;               /* 0x00: remaining part hit points */
    u8 fx_state_04[0x64U];   /* 0x04: RenderFx state passed to RenderFx_* helpers */
} MissionCorePartSlot;

STATIC_ASSERT(sizeof(MissionCorePartSlot) == 0x68U,
              "MissionCorePartSlot size mismatch");
STATIC_ASSERT(offsetof(MissionCorePartSlot, fx_state_04) == 0x04U,
              "MissionCorePartSlot fx_state_04 mismatch");

/* Global boss mission controller state overlaid at gMissionState_0725. */
typedef struct MissionCoreBossState {
    MissionCoreActor *owner_actor_00;                                     /* 0x00: boss root actor pointer */
    MissionCoreTargetSensor sensor_04;                                    /* 0x04: target sensor block */
    s32 phase_8c;                                                         /* 0x8C: 1=limb phase, 2=core phase */
    MissionCoreAttackSlot attack_slots_90[MISSION_CORE_ATTACK_SLOT_COUNT]; /* 0x90: 3 destructible limb/attack slots */
    s32 max_minions_d8;                                                   /* 0xD8: max concurrent spawned minions */
    s32 active_minions_dc;                                                /* 0xDC: current active minion count */
    u8 reserved_e0[0x0CU];                                                /* TODO: identify fields 0xE0-0xEB */
    s32 spawn_timer_ec;                                                   /* 0xEC: phase-2 minion spawn countdown */
    s32 spawn_base_delay_f0;                                              /* 0xF0: base spawn delay multiplier */
    s32 cur_hp_f4;                                                        /* 0xF4: sum of all part HP */
    s32 max_hp_f8;                                                        /* 0xF8: initial total boss HP */
    s32 core_max_hp_fc;                                                   /* 0xFC: initial core part[0] HP */
    Vec3f cached_pos_100;                                                 /* 0x100: cached boss world position */
    s32 target_visible_10c;                                               /* 0x10C: 1 when locked onto target, 0 otherwise */
    f32 target_dist_110;                                                  /* 0x110: 3D distance from actor to prev_goal_b4 */
    f32 target_range_114;                                                 /* 0x114: distance to locked or nearest target */
    f32 ref_dist_118;                                                     /* 0x118: distance from 100-unit forward probe to prev_goal_b4 */
    s32 phase_tier_11c;                                                   /* 0x11C: attack combo tier set by MissionCore_Get_0092 */
    MissionCorePartSlot part_slots_120[MISSION_CORE_PART_GROUP_COUNT];    /* 0x120: 13 per-part HP/FX slots */
    MissionCoreActor *aux_actor_a_668;                                    /* 0x668: linked auxiliary actor A */
    MissionCoreActor *aux_actor_b_66c;                                    /* 0x66C: linked auxiliary actor B */
    s32 spawn_set_670;                                                    /* 0x670: render set handle for minion spawns */
} MissionCoreBossState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreBossState, sensor_04) == 0x04U,
              "MissionCoreBossState sensor_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, phase_8c) == 0x8CU,
              "MissionCoreBossState phase_8c mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, attack_slots_90) == 0x90U,
              "MissionCoreBossState attack_slots_90 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, max_minions_d8) == 0xD8U,
              "MissionCoreBossState max_minions_d8 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, active_minions_dc) == 0xDCU,
              "MissionCoreBossState active_minions_dc mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, spawn_timer_ec) == 0xECU,
              "MissionCoreBossState spawn_timer_ec mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, spawn_base_delay_f0) == 0xF0U,
              "MissionCoreBossState spawn_base_delay_f0 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, cur_hp_f4) == 0xF4U,
              "MissionCoreBossState cur_hp_f4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, max_hp_f8) == 0xF8U,
              "MissionCoreBossState max_hp_f8 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, core_max_hp_fc) == 0xFCU,
              "MissionCoreBossState core_max_hp_fc mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, cached_pos_100) == 0x100U,
              "MissionCoreBossState cached_pos_100 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, target_visible_10c) == 0x10CU,
              "MissionCoreBossState target_visible_10c mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, target_dist_110) == 0x110U,
              "MissionCoreBossState target_dist_110 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, target_range_114) == 0x114U,
              "MissionCoreBossState target_range_114 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, ref_dist_118) == 0x118U,
              "MissionCoreBossState ref_dist_118 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, part_slots_120) == 0x120U,
              "MissionCoreBossState part_slots_120 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, aux_actor_a_668) == 0x668U,
              "MissionCoreBossState aux_actor_a_668 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, aux_actor_b_66c) == 0x66CU,
              "MissionCoreBossState aux_actor_b_66c mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, spawn_set_670) == 0x670U,
              "MissionCoreBossState spawn_set_670 mismatch");
#endif

#endif /* MISSION_MISSION_CORE_PART05_H */
