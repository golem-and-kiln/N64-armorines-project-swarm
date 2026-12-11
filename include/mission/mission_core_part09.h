#ifndef MISSION_MISSION_CORE_PART09_H
#define MISSION_MISSION_CORE_PART09_H

#include "common.h"
#include "types/swarm_structs.h"

/* Boss display label registered with the AI HUD controller. */
#define MISSION_CORE_JUNGLE_QUEEN_LABEL    "Jungle Queen"

/* Sector scan limits and geometry flags used during Jungle Queen init. */
#define MISSION_CORE_MAX_SECTORS           25
#define MISSION_CORE_SECTOR_FLAG_QUEEN     0x00000010U
#define MISSION_CORE_ONE_THIRD_F           0.3333333432674408f

/* Spawn-entry lookup parameters passed to Anim_Get_0001. */
#define MISSION_CORE_SPAWN_QUERY_TYPE      0x644
#define MISSION_CORE_SPAWN_QUERY_FLAGS     3
#define MISSION_CORE_SPAWN_QUERY_TAG       0x29A

/* Actor and AI state bitflags checked or cleared by Jungle Queen callbacks. */
#define MISSION_CORE_AI_FLAG_BUSY          0x00000020U
#define MISSION_CORE_ACTOR_FLAG_10000      0x00010000U
#define MISSION_CORE_ACTOR_FLAG_80000      0x00080000U

/* WorldEvt_Update_0016 event IDs dispatched by Jungle Queen AI states. */
#define MISSION_CORE_EVT_01                0x01U
#define MISSION_CORE_EVT_12                0x12U
#define MISSION_CORE_EVT_13                0x13U
#define MISSION_CORE_EVT_14                0x14U
#define MISSION_CORE_EVT_15                0x15U
#define MISSION_CORE_EVT_16                0x16U
#define MISSION_CORE_EVT_17                0x17U
#define MISSION_CORE_EVT_18                0x18U

/* Distance, height, and angular thresholds used by Jungle Queen states. */
#define MISSION_CORE_TURN_STEP_F           0.20943953096866608f
#define MISSION_CORE_FALL_Y_THRESHOLD_F    -500.0f
#define MISSION_CORE_MIN_MIDPOINT_Y_F      -100.0f
#define MISSION_CORE_CLOSE_ALT_DIST_F      563.2000122070312f
#define MISSION_CORE_FAST_TURN_DIST_F      2048.0f
#define MISSION_CORE_MID_RANGE_DIST_F      1331.199951171875f
#define MISSION_CORE_MIDPOINT_HALF_F       0.5f
#define MISSION_CORE_MIDPOINT_RADIUS_F     1024.0f
#define MISSION_CORE_INIT_NEAREST_DIST_F   10000000.0f
#define MISSION_CORE_SECTOR_ARRIVE_DIST_F  409.5999755859375f
#define MISSION_CORE_ATTACK_RANGE_DIST_F   1638.39990234375f
#define MISSION_CORE_ALIGN_ANGLE_TOL_F     0.13962635397911072f
#define MISSION_CORE_COS_MIN_F             -1.0f
#define MISSION_CORE_COS_MAX_F             1.0f

/* Sector metadata record returned by RenderSet_Update_0012. */
typedef struct MissionCoreSectorMeta {
    u8 reserved_00[0x44U]; /* TODO: identify sector metadata fields 0x00-0x43 */
    u32 flags_44;          /* 0x44: sector flags; bit 0x10 marks queen zone polygons */
} MissionCoreSectorMeta;

STATIC_ASSERT(offsetof(MissionCoreSectorMeta, flags_44) == 0x44U,
              "MissionCoreSectorMeta flags_44 mismatch");

/* Sector triangle entry returned by RenderSet_Update_0014. */
typedef struct MissionCoreSectorPoly {
    u32 reserved_00;    /* TODO: identify header word at 0x00 */
    Vec3f *verts_04[3]; /* 0x04: triangle vertex pointers */
} MissionCoreSectorPoly;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreSectorPoly, verts_04) == 0x04U,
              "MissionCoreSectorPoly verts_04 mismatch");
#endif

/* Jungle Queen boss actor fields accessed by mission core callbacks. */
typedef struct MissionCoreQueenActor {
    u32 reserved_00;       /* TODO: identify header word at 0x00 */
    Vec3f pos_04;          /* 0x04: world-space actor position */
    u8 reserved_10[0x4CU]; /* TODO: identify actor fields 0x10-0x5B */
    f32 yaw_5c;            /* 0x5C: actor heading angle in radians */
    u8 reserved_60[0x80U]; /* TODO: identify actor fields 0x60-0xDF */
    u32 status_flags_e0;   /* 0xE0: actor status bitflags */
    u8 reserved_e4[0xA8U]; /* TODO: identify actor fields 0xE4-0x18B */
    u32 flags_18c;         /* 0x18C: actor behavior flags */
} MissionCoreQueenActor;

STATIC_ASSERT(offsetof(MissionCoreQueenActor, pos_04) == 0x04U,
              "MissionCoreQueenActor pos_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenActor, yaw_5c) == 0x5CU,
              "MissionCoreQueenActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenActor, status_flags_e0) == 0xE0U,
              "MissionCoreQueenActor status_flags_e0 mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenActor, flags_18c) == 0x18CU,
              "MissionCoreQueenActor flags_18c mismatch");

/* AI controller state passed to Jungle Queen state update callbacks. */
typedef struct MissionCoreQueenAiState {
    u32 flags_00;          /* 0x00: AI control flags (bit 0x20 suppresses transition) */
    u8 reserved_04[0xB0U]; /* TODO: identify AI fields 0x04-0xB3 */
    Vec3f target_pos_b4;   /* 0xB4: current target world position */
    u8 reserved_c0[0x0FU]; /* TODO: identify AI fields 0xC0-0xCE */
    s8 phase_ready_cf;     /* 0xCF: non-zero when current AI phase is ready to advance */
} MissionCoreQueenAiState;

STATIC_ASSERT(offsetof(MissionCoreQueenAiState, flags_00) == 0x00U,
              "MissionCoreQueenAiState flags_00 mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenAiState, target_pos_b4) == 0xB4U,
              "MissionCoreQueenAiState target_pos_b4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreQueenAiState, phase_ready_cf) == 0xCFU,
              "MissionCoreQueenAiState phase_ready_cf mismatch");

/* Global Jungle Queen mission controller overlaid at gMissionState_0727. */
typedef struct MissionCoreJungleQueenState {
    u32 reserved_00;                                       /* TODO: identify root pointer at 0x00 */
    f32 target_dist_04;                                    /* 0x04: distance to primary target */
    f32 alt_dist_08;                                       /* 0x08: secondary distance metric */
    u8 reserved_0c[0x0CU];                                 /* TODO: identify fields 0x0C-0x17 */
    Vec3f origin_pos_18;                                   /* 0x18: arena origin reference point */
    Vec3f home_pos_24;                                     /* 0x24: initial boss spawn position */
    u8 reserved_30[0x3B4U];                                /* TODO: identify fields 0x30-0x3E3 */
    s32 sector_count_3e4;                                  /* 0x3E4: number of cached queen-zone sectors */
    s32 active_sector_idx_3e8;                             /* 0x3E8: selected sector index (-1 when idle) */
    f32 nearest_sector_dist_3ec;                           /* 0x3EC: XZ distance to nearest cached sector */
    f32 target_yaw_3f0;                                    /* 0x3F0: signed yaw to selected sector centroid */
    Vec3f target_sector_pos_3f4;                           /* 0x3F4: selected sector centroid (y=0) */
    MissionCoreSectorPoly *sector_polys_400[MISSION_CORE_MAX_SECTORS]; /* 0x400: cached sector polygons */
    u8 reserved_464[0x38U];                                /* TODO: identify fields 0x464-0x49B */
    s32 spawn_entries_49c[MISSION_CORE_MAX_SECTORS];       /* 0x49C: queried spawn entry table */
    s32 spawn_entry_count_500;                             /* 0x500: count returned by Anim_Get_0001 */
    u32 reserved_504;                                      /* TODO: identify word at 0x504 */
    f32 timer_508;                                         /* 0x508: positive timer enabling fast turn */
    Vec3f anchor_pos_50c;                                  /* 0x50C: arena anchor position for midpoint test */
    f32 base_turn_angle_518;                               /* 0x518: default yaw target passed to turn helper */
    u8 reserved_51c[0x50U];                                /* TODO: identify fields 0x51C-0x56B */
    f32 fast_turn_angle_56c;                               /* 0x56C: override yaw target when fast turn active */
} MissionCoreJungleQueenState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, target_dist_04) == 0x04U,
              "MissionCoreJungleQueenState target_dist_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, alt_dist_08) == 0x08U,
              "MissionCoreJungleQueenState alt_dist_08 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, origin_pos_18) == 0x18U,
              "MissionCoreJungleQueenState origin_pos_18 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, home_pos_24) == 0x24U,
              "MissionCoreJungleQueenState home_pos_24 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, sector_count_3e4) == 0x3E4U,
              "MissionCoreJungleQueenState sector_count_3e4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, active_sector_idx_3e8) == 0x3E8U,
              "MissionCoreJungleQueenState active_sector_idx_3e8 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, nearest_sector_dist_3ec) == 0x3ECU,
              "MissionCoreJungleQueenState nearest_sector_dist_3ec mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, target_yaw_3f0) == 0x3F0U,
              "MissionCoreJungleQueenState target_yaw_3f0 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, target_sector_pos_3f4) == 0x3F4U,
              "MissionCoreJungleQueenState target_sector_pos_3f4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, sector_polys_400) == 0x400U,
              "MissionCoreJungleQueenState sector_polys_400 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, spawn_entries_49c) == 0x49CU,
              "MissionCoreJungleQueenState spawn_entries_49c mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, spawn_entry_count_500) == 0x500U,
              "MissionCoreJungleQueenState spawn_entry_count_500 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, timer_508) == 0x508U,
              "MissionCoreJungleQueenState timer_508 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, anchor_pos_50c) == 0x50CU,
              "MissionCoreJungleQueenState anchor_pos_50c mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, base_turn_angle_518) == 0x518U,
              "MissionCoreJungleQueenState base_turn_angle_518 mismatch");
STATIC_ASSERT(offsetof(MissionCoreJungleQueenState, fast_turn_angle_56c) == 0x56CU,
              "MissionCoreJungleQueenState fast_turn_angle_56c mismatch");
#endif

#endif /* MISSION_MISSION_CORE_PART09_H */
