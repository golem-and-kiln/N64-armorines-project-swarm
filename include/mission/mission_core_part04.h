#ifndef MISSION_MISSION_CORE_PART04_H
#define MISSION_MISSION_CORE_PART04_H

#include "common.h"
#include "types/swarm_structs.h"

/* World mode and Hive Queen encounter tuning constants. */
#define MISSION_CORE_WORLD_MODE_ALT         0x20
#define MISSION_CORE_QUEEN_PART_COUNT       11U
#define MISSION_CORE_QUEEN_CORE_PART_IDX    1U
#define MISSION_CORE_QUEEN_PART_FX_BYTES    0x64U
#define MISSION_CORE_QUEEN_ACTOR_ID         0x1590
#define MISSION_CORE_QUEEN_INIT_HP_MASK     0xFF00
#define MISSION_CORE_QUEEN_INIT_PART_MASK   0x000007FBU
#define MISSION_CORE_QUEEN_MAX_MINIONS      8
#define MISSION_CORE_QUEEN_AGGRO_DEFAULT    0x80U
#define MISSION_CORE_QUEEN_AGGRO_ALT        0xFFU
#define MISSION_CORE_HIVE_QUEEN_LABEL       "Hive Queen"

/* Spawn tags, render-set resource IDs, and animation lookup tags. */
#define MISSION_CORE_MINION_TAG_D2          0xD2
#define MISSION_CORE_MINION_TAG_D3          0xD3
#define MISSION_CORE_LINKED_ACTOR_TAG_D6    0xD6
#define MISSION_CORE_MINION_TAG_D7          0xD7
#define MISSION_CORE_SPAWN_TAG_D9           0xD9
#define MISSION_CORE_RSET_SPAWN_A           0x1519
#define MISSION_CORE_RSET_SPAWN_B           0x151A
#define MISSION_CORE_RSET_SPAWN_C           0x151B
#define MISSION_CORE_LINKED_ID_A            0x157D
#define MISSION_CORE_LINKED_ID_B            0x157E
#define MISSION_CORE_ANIM_TAG_5603          0x5603
#define MISSION_CORE_ANIM_TAG_5605          0x5605
#define MISSION_CORE_INVALID_ID             (-1)

/* Actor status flags and part-mask transitions. */
#define MISSION_CORE_ACTOR_FLAG_2000        0x00002000U
#define MISSION_CORE_ACTOR_FLAG_01000000    0x01000000U
#define MISSION_CORE_ACTOR_FLAG_10000000    0x10000000U
#define MISSION_CORE_PART_MASK_BIT_1        0x00000002U
#define MISSION_CORE_PART_MASK_BIT_2        0x00000004U

/* WorldEvt_Update_0016 event IDs used by Hive Queen state callbacks. */
#define MISSION_CORE_EVT_00                 0x00U
#define MISSION_CORE_EVT_01                 0x01U
#define MISSION_CORE_EVT_02                 0x02U
#define MISSION_CORE_EVT_03                 0x03U
#define MISSION_CORE_EVT_04                 0x04U
#define MISSION_CORE_EVT_05                 0x05U

/* Active actor list and health percentage clamping constants. */
#define MISSION_CORE_RENDER_LIST_CAP        128U
#define MISSION_CORE_ACTOR_KIND_1           1
#define MISSION_CORE_LIGHT_SLOT_COUNT       2U
#define MISSION_CORE_HP_SHIFT               8
#define MISSION_CORE_HP_PCT_MAX             100
#define MISSION_CORE_SPAWN_JITTER_MOD       45
#define MISSION_CORE_SPAWN_ROLL_MOD         1000
#define MISSION_CORE_SPAWN_ROLL_HALF        500
#define MISSION_CORE_STATE_ACTIVE_MIN       0
#define MISSION_CORE_STATE_ACTIVE_MAX       3

/* Floating-point math, timing, and spawn layout constants. */
#define MISSION_CORE_YAW_MIN_F              (-3.1415929794311523f)
#define MISSION_CORE_YAW_MAX_F              3.1415929794311523f
#define MISSION_CORE_PI_F                   3.1415927410125732f
#define MISSION_CORE_SCALE_DEFAULT_F        1.0f
#define MISSION_CORE_SCALE_D3_F             0.4000000059604645f
#define MISSION_CORE_SCALE_D2_F             0.8999999761581421f
#define MISSION_CORE_SPAWN_HEIGHT_F         800.0f
#define MISSION_CORE_HP_SCALE_DEFAULT_F     1.0f
#define MISSION_CORE_HP_SCALE_ALT_F         1.5f
#define MISSION_CORE_QUEEN_BASE_HP_F        76800.0f
#define MISSION_CORE_INIT_SPAWN_TIMER_F     60.0f
#define MISSION_CORE_INTERVAL_SCALE_ALT_F   1.0f
#define MISSION_CORE_INTERVAL_SCALE_STD_F   3.0f
#define MISSION_CORE_SPAWN_INTERVAL_BASE_F  15.0f
#define MISSION_CORE_ANIM_TRIGGER_FRAME_F   8.0f
#define MISSION_CORE_SECONDARY_OFFSET_Z_F   (-520.0f)

/* Callback signatures stored on MissionCoreAiState and MissionCoreStateDesc. */
typedef void (*MissionCoreStateTickFn)(void *actor, void *ai_state);
typedef void (*MissionCoreUpdateFn)(void *actor, void *ai_state);
typedef void (*MissionCoreRenderFn)(void *actor, void *render_desc);
typedef void (*MissionCoreDamageFn)(void *actor, void *ai_state, void *hit_info);
typedef void (*MissionCoreWeaponFn)(s32 param, void *actor);

/* Unsigned 32-bit word view overlaid on byte-array globals (fog mode). */
typedef struct MissionCoreWordSlot {
    u32 value; /* 0x00: control word */
} MissionCoreWordSlot;

STATIC_ASSERT(sizeof(MissionCoreWordSlot) == 0x04U,
              "MissionCoreWordSlot size mismatch");

/* Signed 32-bit word view overlaid on byte-array globals (mode / frame index). */
typedef struct MissionCoreIntSlot {
    s32 value; /* 0x00: signed 32-bit state word */
} MissionCoreIntSlot;

STATIC_ASSERT(sizeof(MissionCoreIntSlot) == 0x04U,
              "MissionCoreIntSlot size mismatch");

/* Frame-step timing view overlaid on kCameraTable_0008. */
typedef struct MissionCoreFrameTiming {
    u32 word_00;        /* TODO: identify timing header word at 0x00 */
    f32 frame_step_04;  /* 0x04: per-frame step delta */
} MissionCoreFrameTiming;

STATIC_ASSERT(offsetof(MissionCoreFrameTiming, frame_step_04) == 0x04U,
              "MissionCoreFrameTiming frame_step_04 mismatch");

/* Per-frame lighting slot stored inline on MissionCoreActor at 0x120. */
typedef struct MissionCoreLightSlot {
    u32 words[6]; /* TODO: identify light slot fields */
} MissionCoreLightSlot;

STATIC_ASSERT(sizeof(MissionCoreLightSlot) == 0x18U,
              "MissionCoreLightSlot size mismatch");

/* Static actor descriptor referenced at MissionCoreActor::desc_14. */
typedef struct MissionCoreActorDesc {
    s32 kind_00; /* 0x00: actor class/kind identifier (1 for active minions) */
} MissionCoreActorDesc;

STATIC_ASSERT(offsetof(MissionCoreActorDesc, kind_00) == 0x00U,
              "MissionCoreActorDesc kind_00 mismatch");

/* Active state descriptor referenced at MissionCoreAiState::state_desc_30. */
typedef struct MissionCoreStateDesc {
    u32 word_00;                      /* TODO: identify state descriptor word at 0x00 */
    u32 word_04;                      /* TODO: identify state descriptor word at 0x04 */
    MissionCoreStateTickFn on_tick_08; /* 0x08: per-frame state tick callback */
} MissionCoreStateDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreStateDesc, on_tick_08) == 0x08U,
              "MissionCoreStateDesc on_tick_08 mismatch");
#endif

/* Actor AI / state-machine block embedded at MissionCoreActor offset 0x150. */
typedef struct MissionCoreAiState {
    u32 word_00;                              /* TODO: identify AI state word at 0x00 */
    s32 health_cur_04;                        /* 0x04: initial/current AI health word */
    s32 health_max_08;                        /* 0x08: max AI health word */
    u32 part_mask_0c;                         /* 0x0C: active mesh part bitmask (actor offset 0x15C) */
    u8 byte_10;                               /* TODO: identify byte at 0x10 */
    s8 anim_state_11;                         /* 0x11: animation state byte (actor offset 0x161) */
    u8 reserved_12[0x1AU];                    /* TODO: identify AI state fields 0x12-0x2B */
    void *state_table_2c;                     /* 0x2C: boss state transition table pointer */
    const MissionCoreStateDesc *state_desc_30; /* 0x30: current active state descriptor */
    s8 state_id_34;                           /* 0x34: current state ID */
    u8 reserved_35[0x9AU];                    /* TODO: identify AI state fields 0x35-0xCE */
    s8 phase_ready_cf;                        /* 0xCF: non-zero when current phase finishes */
    u8 aggression_d0;                         /* 0xD0: aggression / difficulty byte */
    u8 reserved_d1[0x2FU];                    /* TODO: identify AI state fields 0xD1-0xFF */
    MissionCoreUpdateFn update_cb_100;        /* 0x100: per-frame boss update callback */
    MissionCoreRenderFn render_cb_104;        /* 0x104: multi-part mesh render callback */
    MissionCoreDamageFn damage_cb_108;        /* 0x108: damage reaction callback */
    u8 reserved_10c[0x0CU];                   /* TODO: identify AI state fields 0x10C-0x117 */
    MissionCoreWeaponFn weapon_cb_118;        /* 0x118: weapon / hit interaction callback */
} MissionCoreAiState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreAiState, health_cur_04) == 0x04U,
              "MissionCoreAiState health_cur_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, health_max_08) == 0x08U,
              "MissionCoreAiState health_max_08 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, part_mask_0c) == 0x0CU,
              "MissionCoreAiState part_mask_0c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, anim_state_11) == 0x11U,
              "MissionCoreAiState anim_state_11 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, state_table_2c) == 0x2CU,
              "MissionCoreAiState state_table_2c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, state_desc_30) == 0x30U,
              "MissionCoreAiState state_desc_30 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, state_id_34) == 0x34U,
              "MissionCoreAiState state_id_34 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, phase_ready_cf) == 0xCFU,
              "MissionCoreAiState phase_ready_cf mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, aggression_d0) == 0xD0U,
              "MissionCoreAiState aggression_d0 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, update_cb_100) == 0x100U,
              "MissionCoreAiState update_cb_100 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, render_cb_104) == 0x104U,
              "MissionCoreAiState render_cb_104 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, damage_cb_108) == 0x108U,
              "MissionCoreAiState damage_cb_108 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, weapon_cb_118) == 0x118U,
              "MissionCoreAiState weapon_cb_118 mismatch");
#endif

/* Actor instance fields accessed by Hive Queen and secondary boss routines. */
typedef struct MissionCoreActor {
    u32 word_00;                                                 /* TODO: identify header word at 0x00 */
    Vec3f pos_04;                                                /* 0x04: world-space position */
    u32 word_10;                                                 /* TODO: identify word at 0x10 */
    MissionCoreActorDesc *desc_14;                               /* 0x14: static actor descriptor */
    u8 reserved_18[0x44U];                                       /* TODO: identify actor fields 0x18-0x5B */
    f32 yaw_5c;                                                  /* 0x5C: facing yaw angle in radians */
    u8 reserved_60[0x44U];                                       /* TODO: identify actor fields 0x60-0xA3 */
    s32 mtx_addr_a4;                                             /* 0xA4: current transform matrix handle */
    u8 reserved_a8[0x1CU];                                       /* TODO: identify actor fields 0xA8-0xC3 */
    u16 group_tag_c4;                                            /* 0xC4: actor type/group tag ID */
    u8 reserved_c6[0x1AU];                                       /* TODO: identify actor fields 0xC6-0xDF */
    u32 status_flags_e0;                                         /* 0xE0: actor status bitfield */
    f32 anim_frame_e4;                                           /* 0xE4: current animation frame counter */
    s16 anim_id_e8;                                              /* 0xE8: current animation clip index */
    u8 reserved_ea[0x36U];                                       /* TODO: identify actor fields 0xEA-0x11F */
    MissionCoreLightSlot frame_lights_120[MISSION_CORE_LIGHT_SLOT_COUNT]; /* 0x120: double-buffered lighting slots */
    MissionCoreAiState ai_state_150;                             /* 0x150: embedded AI state block */
} MissionCoreActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreActor, pos_04) == 0x04U,
              "MissionCoreActor pos_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, desc_14) == 0x14U,
              "MissionCoreActor desc_14 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, yaw_5c) == 0x5CU,
              "MissionCoreActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, mtx_addr_a4) == 0xA4U,
              "MissionCoreActor mtx_addr_a4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, group_tag_c4) == 0xC4U,
              "MissionCoreActor group_tag_c4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, status_flags_e0) == 0xE0U,
              "MissionCoreActor status_flags_e0 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, anim_frame_e4) == 0xE4U,
              "MissionCoreActor anim_frame_e4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, anim_id_e8) == 0xE8U,
              "MissionCoreActor anim_id_e8 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, frame_lights_120) == 0x120U,
              "MissionCoreActor frame_lights_120 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, ai_state_150) == 0x150U,
              "MissionCoreActor ai_state_150 mismatch");
#endif

/* Active actor pointer array overlaid on gRenderState_0102. */
typedef struct MissionCoreRenderList {
    MissionCoreActor *entries[MISSION_CORE_RENDER_LIST_CAP]; /* 0x00: active actor pointers */
} MissionCoreRenderList;

/* Render descriptor passed into MissionCore_Update_0055. */
typedef struct MissionCoreRenderDesc {
    u8 reserved_00[0x0CU]; /* TODO: identify render desc fields 0x00-0x0B */
    void *model_handle_0c; /* 0x0C: model handle submitted to CoreCtx_Update_0004 */
} MissionCoreRenderDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreRenderDesc, model_handle_0c) == 0x0CU,
              "MissionCoreRenderDesc model_handle_0c mismatch");
#endif

/* Hit-box target mask block referenced by MissionCoreHitInfo::target_10. */
typedef struct MissionCoreHitTarget {
    u8 reserved_00[0x6CU]; /* TODO: identify hit target fields 0x00-0x6B */
    u32 part_mask_6c;      /* 0x6C: bitmask of boss parts struck by this hit */
} MissionCoreHitTarget;

STATIC_ASSERT(offsetof(MissionCoreHitTarget, part_mask_6c) == 0x6CU,
              "MissionCoreHitTarget part_mask_6c mismatch");

/* Damage event descriptor passed into MissionCore_Update_0043. */
typedef struct MissionCoreHitInfo {
    u32 word_00;                            /* TODO: identify hit info word at 0x00 */
    s32 damage_04;                          /* 0x04: incoming damage amount */
    u8 reserved_08[0x08U];                  /* TODO: identify hit info fields 0x08-0x0F */
    const MissionCoreHitTarget *target_10;  /* 0x10: hit part bitmask descriptor (may be NULL) */
} MissionCoreHitInfo;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreHitInfo, damage_04) == 0x04U,
              "MissionCoreHitInfo damage_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreHitInfo, target_10) == 0x10U,
              "MissionCoreHitInfo target_10 mismatch");
#endif

/* Per-part health and screen-blend state entry (0x68 bytes) for Hive Queen. */
typedef struct MissionHiveQueenPartSlot {
    s32 health_00;                                      /* 0x00: remaining part health */
    u8 fx_state_04[MISSION_CORE_QUEEN_PART_FX_BYTES];   /* 0x04: blend descriptor passed to RenderFx_* */
} MissionHiveQueenPartSlot;

STATIC_ASSERT(sizeof(MissionHiveQueenPartSlot) == 0x68U,
              "MissionHiveQueenPartSlot size mismatch");
STATIC_ASSERT(offsetof(MissionHiveQueenPartSlot, fx_state_04) == 0x04U,
              "MissionHiveQueenPartSlot fx_state_04 mismatch");

/* Global Hive Queen controller state overlaid on gMissionState_0723. */
typedef struct MissionHiveQueenState {
    MissionCoreActor *owner_00;                                     /* 0x00: Hive Queen actor instance */
    s32 active_minion_count_04;                                     /* 0x04: current live spawned minion count */
    s32 max_active_minions_08;                                      /* 0x08: maximum concurrent minions allowed */
    s32 spawn_active_count_0c;                                      /* 0x0C: active spawn counter passed to Anim_Update_0045 */
    s32 spawn_total_count_10;                                       /* 0x10: cumulative successful spawns */
    s32 spawn_triggered_14;                                         /* 0x14: per-animation spawn latch (aliases gMissionState_0724) */
    f32 spawn_timer_18;                                             /* 0x18: countdown timer until next minion spawn */
    f32 spawn_interval_scale_1c;                                    /* 0x1C: spawn cooldown multiplier (1.0f or 3.0f) */
    s32 cur_health_20;                                              /* 0x20: summed remaining health across all 11 parts */
    s32 max_health_24;                                              /* 0x24: summed initial health across all 11 parts */
    MissionHiveQueenPartSlot parts_28[MISSION_CORE_QUEEN_PART_COUNT]; /* 0x28: 11 per-part health/effect slots */
    MissionCoreActor *linked_actor_a_4a0;                           /* 0x4A0: linked scene actor A (ID 0x157D) */
    MissionCoreActor *linked_actor_b_4a4;                           /* 0x4A4: linked scene actor B (ID 0x157E) */
    s32 spawn_set_a_4a8;                                            /* 0x4A8: render-set handle for 0x1519 */
    s32 spawn_set_b_4ac;                                            /* 0x4AC: render-set handle for 0x151A */
    s32 spawn_set_c_4b0;                                            /* 0x4B0: render-set handle for 0x151B */
} MissionHiveQueenState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionHiveQueenState, active_minion_count_04) == 0x04U,
              "MissionHiveQueenState active_minion_count_04 mismatch");
STATIC_ASSERT(offsetof(MissionHiveQueenState, spawn_triggered_14) == 0x14U,
              "MissionHiveQueenState spawn_triggered_14 mismatch");
STATIC_ASSERT(offsetof(MissionHiveQueenState, cur_health_20) == 0x20U,
              "MissionHiveQueenState cur_health_20 mismatch");
STATIC_ASSERT(offsetof(MissionHiveQueenState, parts_28) == 0x28U,
              "MissionHiveQueenState parts_28 mismatch");
STATIC_ASSERT(offsetof(MissionHiveQueenState, linked_actor_a_4a0) == 0x4A0U,
              "MissionHiveQueenState linked_actor_a_4a0 mismatch");
STATIC_ASSERT(offsetof(MissionHiveQueenState, linked_actor_b_4a4) == 0x4A4U,
              "MissionHiveQueenState linked_actor_b_4a4 mismatch");
STATIC_ASSERT(offsetof(MissionHiveQueenState, spawn_set_a_4a8) == 0x4A8U,
              "MissionHiveQueenState spawn_set_a_4a8 mismatch");
STATIC_ASSERT(offsetof(MissionHiveQueenState, spawn_set_c_4b0) == 0x4B0U,
              "MissionHiveQueenState spawn_set_c_4b0 mismatch");
#endif

/* Secondary boss controller state overlaid on gMissionState_0725 (accessed by MissionCore_Update_0056). */
typedef struct MissionSecondaryBossState {
    MissionCoreActor *root_actor_00; /* 0x00: secondary boss root actor */
    u8 reserved_04[0xE0U];           /* TODO: identify secondary boss fields 0x04-0xE3 */
    s32 spawn_active_count_e4;       /* 0xE4: active spawn counter passed to Anim_Update_0045 */
} MissionSecondaryBossState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionSecondaryBossState, spawn_active_count_e4) == 0xE4U,
              "MissionSecondaryBossState spawn_active_count_e4 mismatch");
#endif

#endif /* MISSION_MISSION_CORE_PART04_H */
