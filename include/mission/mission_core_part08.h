#ifndef MISSION_MISSION_CORE_PART08_H
#define MISSION_MISSION_CORE_PART08_H

#include "common.h"
#include "types/swarm_structs.h"

/* Jungle Queen part array, sector table, and health tuning constants. */
#define MISSION_CORE_QUEEN_PART_COUNT         9U
#define MISSION_CORE_QUEEN_PART_FX_BYTES      0x64U
#define MISSION_CORE_MAX_SECTORS              25
#define MISSION_CORE_ATTACK_ENVELOPE_COUNT    4U
#define MISSION_CORE_QUEEN_CORE_HP            0x32000
#define MISSION_CORE_QUEEN_WEAKPOINT_HP       0x5000
#define MISSION_CORE_QUEEN_DEATH_HP_THRESH    0x100
#define MISSION_CORE_HP_SHIFT                 8
#define MISSION_CORE_HP_PCT_MAX               100
#define MISSION_CORE_PHASE2_HP_NUM            9
#define MISSION_CORE_PHASE4_HP_NUM            6
#define MISSION_CORE_PHASE_HP_DEN             10
#define MISSION_CORE_RNG_MOD                  65535
#define MISSION_CORE_PHASE1_RANGED_DIV        12
#define MISSION_CORE_PHASE3_RANGED_MASK       7
#define MISSION_CORE_PHASE5_RANGED_DIV        6
#define MISSION_CORE_INVALID_INDEX            (-1)

/* Jungle Queen combat phase IDs stored at combat_phase_504. */
#define MISSION_CORE_PHASE_1                  1
#define MISSION_CORE_PHASE_2                  2
#define MISSION_CORE_PHASE_3                  3
#define MISSION_CORE_PHASE_4                  4
#define MISSION_CORE_PHASE_5                  5

/* Jungle Queen steering / movement modes stored at move_mode_484. */
#define MISSION_CORE_MOVE_MODE_0              0
#define MISSION_CORE_MOVE_MODE_2              2
#define MISSION_CORE_MOVE_MODE_4              4
#define MISSION_CORE_COOLDOWN_ACTIVE          3
#define MISSION_CORE_COOLDOWN_CLEAR           0

/* Actor kind, scene elevation tag, and bitflag masks. */
#define MISSION_CORE_ACTOR_KIND_1             1
#define MISSION_CORE_ELEVATE_ACTOR_TAG        0xDCU
#define MISSION_CORE_ELEVATE_STATUS_FLAGS     0x00012300U
#define MISSION_CORE_AI_FLAG_BUSY             0x00000020U
#define MISSION_CORE_AI_FLAG_ACTIVE_TARGET    0x20000000U
#define MISSION_CORE_ACTOR_FLAG_80000         0x00080000U

/* Boss part bitmasks for hit and phase checks. */
#define MISSION_CORE_PART_MASK_HEAD           0x00000002U
#define MISSION_CORE_PART_MASK_WING_A         0x00000004U
#define MISSION_CORE_PART_MASK_WING_B         0x00000020U
#define MISSION_CORE_PART_MASK_WINGS          0x00000024U
#define MISSION_CORE_PART_MASK_PHASE5_BODY    0x000000DBU
#define MISSION_CORE_PART_MASK_TAIL_ARMOR     0x00000100U
#define MISSION_CORE_PART_MASK_PHASE1_HITS    0x00000102U

/* AI state IDs checked by Jungle Queen update, damage, and attack routines. */
#define MISSION_CORE_AI_STATE_INACTIVE        0
#define MISSION_CORE_AI_STATE_10              0x10

/* WorldEvt_Update_0016 event IDs dispatched by Jungle Queen routines. */
#define MISSION_CORE_EVT_04                   0x04U
#define MISSION_CORE_EVT_05                   0x05U
#define MISSION_CORE_EVT_06                   0x06U
#define MISSION_CORE_EVT_07                   0x07U
#define MISSION_CORE_EVT_08                   0x08U
#define MISSION_CORE_EVT_09                   0x09U
#define MISSION_CORE_EVT_0A                   0x0AU
#define MISSION_CORE_EVT_0D                   0x0DU
#define MISSION_CORE_EVT_0E                   0x0EU
#define MISSION_CORE_EVT_11                   0x11U
#define MISSION_CORE_EVT_17                   0x17U

/* Floating-point thresholds for probing, steering, elevation, and attack cones. */
#define MISSION_CORE_PROBE_RADIUS_F           250.0f
#define MISSION_CORE_DIST_NONE_F              (-1.0f)
#define MISSION_CORE_COS_MIN_F                (-1.0f)
#define MISSION_CORE_COS_MAX_F                1.0f
#define MISSION_CORE_FAST_TURN_DIST_F         2048.0f
#define MISSION_CORE_TIMER_RESET_F            30.0f
#define MISSION_CORE_TIMER_MIN_F              1.0f
#define MISSION_CORE_ELEVATE_DELTA_Y_F        1024.0f
#define MISSION_CORE_PHASE1_YAW_POS_F         0.0872664749622345f
#define MISSION_CORE_PHASE1_YAW_NEG_F         (-0.0872664749622345f)
#define MISSION_CORE_PHASE1_DIST_MAX_F        798.719970703125f
#define MISSION_CORE_PHASE3_YAW_POS_F         0.20943953096866608f
#define MISSION_CORE_PHASE3_YAW_NEG_F         (-0.20943953096866608f)
#define MISSION_CORE_PHASE3_DIST_MAX_F        737.2799682617188f
#define MISSION_CORE_REAR_YAW_POS_F           2.9321534633636475f
#define MISSION_CORE_REAR_YAW_NEG_F           (-2.967060089111328f)
#define MISSION_CORE_REAR_DIST_MAX_F          737.2799682617188f
#define MISSION_CORE_RANGED_YAW_POS_F         0.05235988274216652f
#define MISSION_CORE_RANGED_YAW_NEG_F         (-0.05235988274216652f)
#define MISSION_CORE_RANGED_DIST_MIN_F        798.719970703125f
#define MISSION_CORE_STEER_DIST_FAR_D         1400.8319396972656
#define MISSION_CORE_STEER_DIST_NEAR_D        1069.0559539794922
#define MISSION_CORE_STEER_YAW_WIDE_NEG_F     (-2.4434611797332764f)
#define MISSION_CORE_STEER_YAW_WIDE_POS_F     2.4434611797332764f
#define MISSION_CORE_STEER_YAW_MID_NEG_F      (-2.094395399093628f)
#define MISSION_CORE_STEER_YAW_MID_POS_F      2.094395399093628f

/* Per-frame state tick callback stored in MissionCoreStateDesc::on_tick_08. */
typedef void (*MissionCoreStateTickFn)(void *actor, void *ai_state);

/* Unsigned 32-bit counter view overlaid on kBootTable_0028. */
typedef struct MissionCoreWordSlot {
    u32 value; /* 0x00: global tick counter word */
} MissionCoreWordSlot;

STATIC_ASSERT(sizeof(MissionCoreWordSlot) == 0x04U,
              "MissionCoreWordSlot size mismatch");

/* Frame-step timing view overlaid on kCameraTable_0008. */
typedef struct MissionCoreFrameTiming {
    u32 word_00;       /* TODO: identify timing header word at 0x00 */
    f32 frame_step_04; /* 0x04: per-frame step delta */
} MissionCoreFrameTiming;

STATIC_ASSERT(offsetof(MissionCoreFrameTiming, frame_step_04) == 0x04U,
              "MissionCoreFrameTiming frame_step_04 mismatch");

/* Static actor descriptor referenced at MissionCoreQueenActor::desc_14. */
typedef struct MissionCoreActorDesc {
    s32 kind_00; /* 0x00: actor class/kind identifier (1 for active scene actors) */
} MissionCoreActorDesc;

STATIC_ASSERT(offsetof(MissionCoreActorDesc, kind_00) == 0x00U,
              "MissionCoreActorDesc kind_00 mismatch");

/* Active state descriptor referenced at MissionCoreQueenAiState::state_desc_30. */
typedef struct MissionCoreStateDesc {
    u32 word_00;                       /* TODO: identify state descriptor word at 0x00 */
    u32 word_04;                       /* TODO: identify state descriptor word at 0x04 */
    MissionCoreStateTickFn on_tick_08; /* 0x08: per-frame state tick callback */
} MissionCoreStateDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreStateDesc, on_tick_08) == 0x08U,
              "MissionCoreStateDesc on_tick_08 mismatch");
#endif

/* Scene actor record (0x2B0-byte stride) used by Jungle Queen routines and scene scans. */
typedef struct MissionCoreQueenActor {
    u32 word_00;                  /* TODO: identify actor header word at 0x00 */
    Vec3f pos_04;                 /* 0x04: world-space actor position */
    u32 word_10;                  /* TODO: identify actor word at 0x10 */
    MissionCoreActorDesc *desc_14;/* 0x14: static actor descriptor */
    u8 reserved_18[0x44U];        /* TODO: identify actor fields 0x18-0x5B */
    f32 yaw_5c;                   /* 0x5C: facing yaw angle in radians */
    u8 reserved_60[0x64U];        /* TODO: identify actor fields 0x60-0xC3 */
    u16 group_tag_c4;             /* 0xC4: actor type/group tag ID */
    u8 reserved_c6[0x1AU];        /* TODO: identify actor fields 0xC6-0xDF */
    u32 status_flags_e0;          /* 0xE0: actor status bitfield */
    u8 reserved_e4[0xA8U];        /* TODO: identify actor fields 0xE4-0x18B */
    u32 flags_18c;                /* 0x18C: actor behavior flags */
    u8 reserved_190[0x120U];      /* TODO: identify actor fields 0x190-0x2AF */
} MissionCoreQueenActor;

STATIC_ASSERT(offsetof(MissionCoreQueenActor, pos_04) == 0x04U,
              "MissionCoreQueenActor pos_04 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreQueenActor, desc_14) == 0x14U,
              "MissionCoreQueenActor desc_14 mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenActor, yaw_5c) == 0x5CU,
              "MissionCoreQueenActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenActor, group_tag_c4) == 0xC4U,
              "MissionCoreQueenActor group_tag_c4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenActor, status_flags_e0) == 0xE0U,
              "MissionCoreQueenActor status_flags_e0 mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenActor, flags_18c) == 0x18CU,
              "MissionCoreQueenActor flags_18c mismatch");
STATIC_ASSERT(sizeof(MissionCoreQueenActor) == 0x2B0U,
              "MissionCoreQueenActor size mismatch");
#endif

/* Scene actor table view overlaid on gSceneRegistry. */
typedef struct MissionCoreSceneRegistry {
    u8 reserved_00[0xE0U];         /* TODO: identify scene registry fields 0x00-0xDF */
    MissionCoreQueenActor *actors_e0; /* 0xE0: contiguous scene actor array */
    u32 word_e4;                   /* TODO: identify scene registry word at 0xE4 */
    s32 actor_count_e8;            /* 0xE8: number of entries in actors_e0 */
} MissionCoreSceneRegistry;

STATIC_ASSERT(offsetof(MissionCoreSceneRegistry, actors_e0) == 0xE0U,
              "MissionCoreSceneRegistry actors_e0 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreSceneRegistry, actor_count_e8) == 0xE8U,
              "MissionCoreSceneRegistry actor_count_e8 mismatch");
#endif

/* AI controller state passed to Jungle Queen tick, hit, and attack callbacks. */
typedef struct MissionCoreQueenAiState {
    u32 flags_00;                              /* 0x00: AI control flags (bit 0x20 suppresses event) */
    u8 reserved_04[0x08U];                     /* TODO: identify AI fields 0x04-0x0B */
    u32 part_mask_0c;                          /* 0x0C: active boss part bitmask */
    u8 reserved_10[0x20U];                     /* TODO: identify AI fields 0x10-0x2F */
    const MissionCoreStateDesc *state_desc_30; /* 0x30: current active state descriptor */
    s8 state_id_34;                            /* 0x34: current state ID */
    u8 reserved_35[0x4FU];                     /* TODO: identify AI fields 0x35-0x83 */
    u32 slot_84;                               /* 0x84: cleared each Jungle Queen tick */
    u32 word_88;                               /* TODO: identify AI word at 0x88 */
    u32 slot_8c;                               /* 0x8C: cleared each Jungle Queen tick */
    u8 reserved_90[0x24U];                     /* TODO: identify AI fields 0x90-0xB3 */
    Vec3f target_pos_b4;                       /* 0xB4: current target world position */
} MissionCoreQueenAiState;

STATIC_ASSERT(offsetof(MissionCoreQueenAiState, flags_00) == 0x00U,
              "MissionCoreQueenAiState flags_00 mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenAiState, part_mask_0c) == 0x0CU,
              "MissionCoreQueenAiState part_mask_0c mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenAiState, state_desc_30) == 0x30U,
              "MissionCoreQueenAiState state_desc_30 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreQueenAiState, state_id_34) == 0x34U,
              "MissionCoreQueenAiState state_id_34 mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenAiState, slot_84) == 0x84U,
              "MissionCoreQueenAiState slot_84 mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenAiState, slot_8c) == 0x8CU,
              "MissionCoreQueenAiState slot_8c mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenAiState, target_pos_b4) == 0xB4U,
              "MissionCoreQueenAiState target_pos_b4 mismatch");
#endif

/* Hit-box target mask block referenced by MissionCoreHitInfo::target_10. */
typedef struct MissionCoreHitTarget {
    u8 reserved_00[0x6CU]; /* TODO: identify hit target fields 0x00-0x6B */
    u32 part_mask_6c;      /* 0x6C: bitmask of boss parts struck by this hit */
} MissionCoreHitTarget;

STATIC_ASSERT(offsetof(MissionCoreHitTarget, part_mask_6c) == 0x6CU,
              "MissionCoreHitTarget part_mask_6c mismatch");

/* Damage event descriptor passed into MissionCore_Update_0099. */
typedef struct MissionCoreHitInfo {
    u32 word_00;                           /* TODO: identify hit info word at 0x00 */
    s32 damage_04;                         /* 0x04: incoming damage amount */
    u8 reserved_08[0x08U];                 /* TODO: identify hit info fields 0x08-0x0F */
    const MissionCoreHitTarget *target_10; /* 0x10: hit part bitmask descriptor (may be NULL) */
} MissionCoreHitInfo;

STATIC_ASSERT(offsetof(MissionCoreHitInfo, damage_04) == 0x04U,
              "MissionCoreHitInfo damage_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreHitInfo, target_10) == 0x10U,
              "MissionCoreHitInfo target_10 mismatch");

/* Per-part health and screen-blend state entry (0x68 bytes) for Jungle Queen. */
typedef struct MissionCoreQueenPartSlot {
    s32 health_00;                                     /* 0x00: remaining part health */
    u8 fx_state_04[MISSION_CORE_QUEEN_PART_FX_BYTES];  /* 0x04: blend descriptor passed to RenderFx_* */
} MissionCoreQueenPartSlot;

STATIC_ASSERT(sizeof(MissionCoreQueenPartSlot) == 0x68U,
              "MissionCoreQueenPartSlot size mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenPartSlot, fx_state_04) == 0x04U,
              "MissionCoreQueenPartSlot fx_state_04 mismatch");

/* Target probe result structure embedded at Jungle Queen state offset 0x520. */
typedef struct MissionCoreTargetProbe {
    u32 word_00;                              /* TODO: identify probe header word at 0x00 */
    const MissionCoreQueenActor *target_04;   /* 0x04: detected target actor (or NULL) */
    u8 reserved_08[0x1CU];                    /* TODO: identify probe fields 0x08-0x23 */
    f32 dist_24;                              /* 0x24: distance to detected target */
} MissionCoreTargetProbe;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreTargetProbe, target_04) == 0x04U,
              "MissionCoreTargetProbe target_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreTargetProbe, dist_24) == 0x24U,
              "MissionCoreTargetProbe dist_24 mismatch");
#endif

/* Global Jungle Queen mission controller overlaid at gMissionState_0727. */
typedef struct MissionCoreJungleQueenState {
    s32 owner_00;                                                        /* 0x00: owner actor handle */
    f32 target_dist_04;                                                  /* 0x04: distance to primary target */
    f32 alt_dist_08;                                                     /* 0x08: distance to probed/nearest target */
    u8 reserved_0c[0x0CU];                                               /* TODO: identify fields 0x0C-0x17 */
    Vec3f origin_pos_18;                                                 /* 0x18: cached boss world position */
    Vec3f home_pos_24;                                                   /* 0x24: initial boss spawn position */
    s32 cur_health_30;                                                   /* 0x30: current boss health (aliases gMissionState_0728) */
    s32 max_health_34;                                                   /* 0x34: maximum boss health (aliases gMissionState_0729) */
    s32 phase_health_threshold_38;                                       /* 0x38: health threshold for next phase */
    MissionCoreQueenPartSlot parts_3c[MISSION_CORE_QUEEN_PART_COUNT];    /* 0x3C: 9 per-part health/effect slots */
    s32 sector_count_3e4;                                                /* 0x3E4: number of cached queen-zone sectors */
    s32 active_sector_idx_3e8;                                           /* 0x3E8: selected sector index (-1 when idle) */
    f32 nearest_sector_dist_3ec;                                         /* 0x3EC: XZ distance to nearest cached sector */
    f32 target_yaw_3f0;                                                  /* 0x3F0: signed yaw to selected sector centroid */
    Vec3f target_sector_pos_3f4;                                         /* 0x3F4: selected sector centroid */
    u32 sector_polys_400[MISSION_CORE_MAX_SECTORS];                      /* 0x400: cached sector polygon pointers */
    f32 attack_yaw_err_464[MISSION_CORE_ATTACK_ENVELOPE_COUNT];          /* 0x464: signed yaw errors for 4 attack cones */
    f32 attack_dist_err_474[MISSION_CORE_ATTACK_ENVELOPE_COUNT];         /* 0x474: distance errors for 4 attack ranges */
    s32 move_mode_484;                                                   /* 0x484: steering/pursuit mode (0, 2, or 4) */
    u32 cooldown_end_488;                                                /* 0x488: tick timestamp for cooldown expiry */
    s32 cooldown_state_48c;                                              /* 0x48C: cooldown state (3 = waiting, 0 = ready) */
    s32 slot_490;                                                        /* TODO: identify sentinel slot at 0x490 */
    s32 slot_494;                                                        /* TODO: identify sentinel slot at 0x494 */
    s32 slot_498;                                                        /* TODO: identify sentinel slot at 0x498 */
    s32 spawn_entries_49c[MISSION_CORE_MAX_SECTORS];                     /* 0x49C: queried spawn entry table */
    s32 spawn_entry_count_500;                                           /* 0x500: count of queried spawn entries */
    s32 combat_phase_504;                                                /* 0x504: active boss combat phase (1..5) */
    f32 timer_508;                                                       /* 0x508: positive timer enabling fast turn */
    Vec3f anchor_pos_50c;                                                /* 0x50C: probed/nearest target position */
    f32 base_turn_angle_518;                                             /* 0x518: signed yaw from boss to anchor_pos_50c */
    s32 phase_transition_ready_51c;                                      /* 0x51C: enables phase 1 -> 2 transition */
    MissionCoreTargetProbe probe_520;                                    /* 0x520: target acquisition probe result */
} MissionCoreJungleQueenState;

STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, target_dist_04) == 0x04U,
              "MissionCoreJungleQueenState target_dist_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, alt_dist_08) == 0x08U,
              "MissionCoreJungleQueenState alt_dist_08 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, origin_pos_18) == 0x18U,
              "MissionCoreJungleQueenState origin_pos_18 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, cur_health_30) == 0x30U,
              "MissionCoreJungleQueenState cur_health_30 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, max_health_34) == 0x34U,
              "MissionCoreJungleQueenState max_health_34 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, phase_health_threshold_38) == 0x38U,
              "MissionCoreJungleQueenState phase_health_threshold_38 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, parts_3c) == 0x3CU,
              "MissionCoreJungleQueenState parts_3c mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, sector_count_3e4) == 0x3E4U,
              "MissionCoreJungleQueenState sector_count_3e4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, sector_polys_400) == 0x400U,
              "MissionCoreJungleQueenState sector_polys_400 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, attack_yaw_err_464) == 0x464U,
              "MissionCoreJungleQueenState attack_yaw_err_464 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, attack_dist_err_474) == 0x474U,
              "MissionCoreJungleQueenState attack_dist_err_474 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, move_mode_484) == 0x484U,
              "MissionCoreJungleQueenState move_mode_484 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, cooldown_end_488) == 0x488U,
              "MissionCoreJungleQueenState cooldown_end_488 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, cooldown_state_48c) == 0x48CU,
              "MissionCoreJungleQueenState cooldown_state_48c mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, slot_490) == 0x490U,
              "MissionCoreJungleQueenState slot_490 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, spawn_entries_49c) == 0x49CU,
              "MissionCoreJungleQueenState spawn_entries_49c mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, combat_phase_504) == 0x504U,
              "MissionCoreJungleQueenState combat_phase_504 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, timer_508) == 0x508U,
              "MissionCoreJungleQueenState timer_508 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, anchor_pos_50c) == 0x50CU,
              "MissionCoreJungleQueenState anchor_pos_50c mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, base_turn_angle_518) == 0x518U,
              "MissionCoreJungleQueenState base_turn_angle_518 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, phase_transition_ready_51c) == 0x51CU,
              "MissionCoreJungleQueenState phase_transition_ready_51c mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, probe_520) == 0x520U,
              "MissionCoreJungleQueenState probe_520 mismatch");

#endif /* MISSION_MISSION_CORE_PART08_H */
