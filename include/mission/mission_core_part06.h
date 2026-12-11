#ifndef MISSION_MISSION_CORE_PART06_H
#define MISSION_MISSION_CORE_PART06_H

#include "common.h"
#include "types/swarm_structs.h"

/* Angular constants (radians) used by boss facing and turn-rate callbacks. */
#define MISSION_CORE_PI_F                3.1415927410125732f
#define MISSION_CORE_TURN_RATE_2_DEG_F   0.03490658849477768f
#define MISSION_CORE_ALIGN_TOL_3_DEG_F   0.05235988274216652f
#define MISSION_CORE_TURN_RATE_4_DEG_F   0.06981317698955536f
#define MISSION_CORE_ALIGN_TOL_6_DEG_F   0.10471976548433304f

/* Distance thresholds checked by boss pursuit and range callbacks. */
#define MISSION_CORE_CLOSE_DIST_F        220.0f
#define MISSION_CORE_FAR_DIST_F          1433.5999755859375f

/* Animation clip tag and frame thresholds checked by part-attack callbacks. */
#define MISSION_CORE_ANIM_TAG_560C       0x560C
#define MISSION_CORE_ANIM_FRAME_8        8.0f
#define MISSION_CORE_ANIM_FRAME_18       18.0f

/* WorldEvt_Update_0016 transition event IDs used by boss AI callbacks. */
#define MISSION_CORE_EVT_1               0x01U
#define MISSION_CORE_EVT_RETURN_IDLE     0x03U
#define MISSION_CORE_EVT_5               0x05U
#define MISSION_CORE_EVT_12              0x12U
#define MISSION_CORE_EVT_13              0x13U
#define MISSION_CORE_EVT_14              0x14U

/* Action bitflags cleared on MissionCoreAiState::action_flags_0c. */
#define MISSION_CORE_ACTION_FLAG_400     0x00000400U
#define MISSION_CORE_ACTION_FLAG_800     0x00000800U
#define MISSION_CORE_ACTION_FLAG_1000    0x00001000U

/* Actor part bitflags toggled on MissionCoreActor::part_flags_2a4. */
#define MISSION_CORE_PART_FLAG_20000     0x00020000U
#define MISSION_CORE_PART_FLAG_40000     0x00040000U
#define MISSION_CORE_PART_FLAG_80000     0x00080000U
#define MISSION_CORE_PART_FLAG_100000    0x00100000U
#define MISSION_CORE_PART_FLAG_200000    0x00200000U
#define MISSION_CORE_PART_FLAG_400000    0x00400000U

/* Actor state bitflags updated on MissionCoreActor::flags_e0. */
#define MISSION_CORE_ACTOR_FLAG_2000     0x00002000U
#define MISSION_CORE_ACTOR_FLAG_10000    0x00010000U
#define MISSION_CORE_ACTOR_FLAG_10002000 0x10002000U

/* Progress increment and clamp bounds for MissionCoreAiState::progress_d0. */
#define MISSION_CORE_PROGRESS_STEP       0x19
#define MISSION_CORE_PROGRESS_LIMIT      0x100
#define MISSION_CORE_PROGRESS_MAX        0xFFU

/* Boss attack slot table and part-group constants. */
#define MISSION_CORE_ATTACK_SLOT_COUNT   3
#define MISSION_CORE_PART_GROUP_COUNT    13
#define MISSION_CORE_PART_SLOT_BASE_IDX  10
#define MISSION_CORE_SLOT_FLAG_ACTIVE    0x00000001U
#define MISSION_CORE_SLOT_FLAG_BUSY      0x00000002U

/* Swarm AI and AI-state parameter constants. */
#define MISSION_CORE_SWARM_AI_ID_98      0x98
#define MISSION_CORE_AI_VALUE_64         0x64

/* Actor instance fields accessed by boss mission AI callbacks. */
typedef struct MissionCoreActor {
    u32 reserved_00;          /* TODO: identify header word at 0x00 */
    Vec3f pos;                /* 0x04: world-space position */
    u8 reserved_10[0x4CU];    /* TODO: identify fields 0x10-0x5B */
    f32 yaw_5c;               /* 0x5C: facing yaw angle in radians */
    u8 reserved_60[0x80U];    /* TODO: identify fields 0x60-0xDF */
    u32 flags_e0;             /* 0xE0: actor visibility/state bitflags */
    f32 anim_frame_e4;        /* 0xE4: current animation frame time */
    s16 anim_id_e8;           /* 0xE8: active animation clip index */
    u8 reserved_ea[0x1BAU];   /* TODO: identify fields 0xEA-0x2A3 */
    u32 part_flags_2a4;       /* 0x2A4: boss part effect/damage bitflags */
} MissionCoreActor;

STATIC_ASSERT(offsetof(MissionCoreActor, pos) == 0x04U,
              "MissionCoreActor pos mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, yaw_5c) == 0x5CU,
              "MissionCoreActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, flags_e0) == 0xE0U,
              "MissionCoreActor flags_e0 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, anim_frame_e4) == 0xE4U,
              "MissionCoreActor anim_frame_e4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, anim_id_e8) == 0xE8U,
              "MissionCoreActor anim_id_e8 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, part_flags_2a4) == 0x2A4U,
              "MissionCoreActor part_flags_2a4 mismatch");

/* AI state controller block passed to boss mission state callbacks. */
typedef struct MissionCoreAiState {
    u8 reserved_00[0x0CU];    /* TODO: identify fields 0x00-0x0B */
    u32 action_flags_0c;      /* 0x0C: attack action bitflags */
    u8 reserved_10[0x94U];    /* TODO: identify fields 0x10-0xA3 */
    Vec3f goal_pos_a4;        /* 0xA4: current navigation goal position */
    u8 reserved_b0[0x1FU];    /* TODO: identify fields 0xB0-0xCE */
    s8 phase_ready_cf;        /* 0xCF: non-zero when state transition is ready */
    u8 progress_d0;           /* 0xD0: unsigned boss phase progress byte */
} MissionCoreAiState;

STATIC_ASSERT(offsetof(MissionCoreAiState, action_flags_0c) == 0x0CU,
              "MissionCoreAiState action_flags_0c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, goal_pos_a4) == 0xA4U,
              "MissionCoreAiState goal_pos_a4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, phase_ready_cf) == 0xCFU,
              "MissionCoreAiState phase_ready_cf mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, progress_d0) == 0xD0U,
              "MissionCoreAiState progress_d0 mismatch");

/* Stride-0x18 attack candidate entry at MissionCoreBossState::attack_slots_90. */
typedef struct MissionCoreAttackSlot {
    u32 flags_00;             /* 0x00: bit 0=active, bit 1=busy/cooldown */
    u8 reserved_04[0x10U];    /* TODO: identify attack slot fields 0x04-0x13 */
    s32 event_id_14;          /* 0x14: transition event ID returned on selection */
} MissionCoreAttackSlot;

STATIC_ASSERT(sizeof(MissionCoreAttackSlot) == 0x18U,
              "MissionCoreAttackSlot size mismatch");
STATIC_ASSERT(offsetof(MissionCoreAttackSlot, event_id_14) == 0x14U,
              "MissionCoreAttackSlot event_id_14 mismatch");

/* Stride-0x68 per-part health and blend record at MissionCoreBossState::part_slots_120. */
typedef struct MissionCorePartSlot {
    s32 hp_00;                /* 0x00: remaining part hit points (<= 0 disables attack slot) */
    u8 reserved_04[0x64U];    /* TODO: identify blend/part parameters 0x04-0x67 */
} MissionCorePartSlot;

STATIC_ASSERT(sizeof(MissionCorePartSlot) == 0x68U,
              "MissionCorePartSlot size mismatch");

/* Global boss mission controller state overlaid at gMissionState_0725. */
typedef struct MissionCoreBossState {
    u8 reserved_00[0x0CU];                                              /* TODO: identify fields 0x00-0x0B */
    f32 target_yaw_0c;                                                  /* 0x0C: signed yaw delta toward locked target */
    u8 reserved_10[0x80U];                                              /* TODO: identify fields 0x10-0x8F */
    MissionCoreAttackSlot attack_slots_90[MISSION_CORE_ATTACK_SLOT_COUNT]; /* 0x90: 3 selectable attack slots */
    u8 reserved_d8[0x34U];                                              /* TODO: identify fields 0xD8-0x10B */
    s32 target_visible_10c;                                             /* 0x10C: 1 when locked onto target, 0 otherwise */
    f32 target_dist_110;                                                /* 0x110: current distance to target */
    u32 reserved_114;                                                   /* TODO: identify field at 0x114 */
    f32 ref_dist_118;                                                   /* 0x118: reference 3D distance threshold */
    s32 phase_tier_11c;                                                 /* 0x11C: remaining attack combo count / phase tier */
    MissionCorePartSlot part_slots_120[MISSION_CORE_PART_GROUP_COUNT];  /* 0x120: 13 per-part records (10..12 hold attack part HP) */
    MissionCoreActor *aux_actor_a_668;                                  /* 0x668: auxiliary actor whose flag 0x2000 is cleared on trigger */
    MissionCoreActor *aux_actor_b_66c;                                  /* 0x66C: auxiliary actor whose flag 0x2000 is set on trigger */
} MissionCoreBossState;

STATIC_ASSERT(offsetof(MissionCoreBossState, target_yaw_0c) == 0x0CU,
              "MissionCoreBossState target_yaw_0c mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, attack_slots_90) == 0x90U,
              "MissionCoreBossState attack_slots_90 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, target_visible_10c) == 0x10CU,
              "MissionCoreBossState target_visible_10c mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, target_dist_110) == 0x110U,
              "MissionCoreBossState target_dist_110 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, ref_dist_118) == 0x118U,
              "MissionCoreBossState ref_dist_118 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, phase_tier_11c) == 0x11CU,
              "MissionCoreBossState phase_tier_11c mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, part_slots_120) == 0x120U,
              "MissionCoreBossState part_slots_120 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, aux_actor_a_668) == 0x668U,
              "MissionCoreBossState aux_actor_a_668 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreBossState, aux_actor_b_66c) == 0x66CU,
              "MissionCoreBossState aux_actor_b_66c mismatch");
#endif

#endif /* MISSION_MISSION_CORE_PART06_H */
