#ifndef AI_SWARM_AI_PART02_H
#define AI_SWARM_AI_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

/* Angle tolerance (~pi/30 rad) compared against |gAiFloat_0061| in SwarmAi_Update_0018. */
#define SWARM_AI_ANGLE_THRESHOLD_F    0.10471976548433304f
/* Initial distance sentinel written to nav table offset 0x3EC before waypoint selection. */
#define SWARM_AI_MAX_DIST_SENTINEL_F  10000000.0f
/* Reciprocal of 3 used to compute triangle centroids in XZ. */
#define SWARM_AI_ONE_THIRD_F          0.3333333432674408f

/* State flags bit 0x20 suppresses transition calls to WorldEvt_Update_0016 when set. */
#define SWARM_AI_STATE_FLAG_20        0x00000020U
/* Actor status flag bit 0x10000 toggled on grounded/floor-snap transitions. */
#define SWARM_AI_ACTOR_FLAG_10000     0x00010000U

/* Transition event IDs passed to WorldEvt_Update_0016. */
#define SWARM_AI_EVT_01               0x01U
#define SWARM_AI_EVT_0C               0x0CU
#define SWARM_AI_EVT_12               0x12U
#define SWARM_AI_EVT_17               0x17U

/* Constants used by alert/scene transition callbacks. */
#define SWARM_AI_STATE_0066_VAL_2     2
#define SWARM_AI_ACTOR_STATE_ID_C1C   0x0C1C
#define SWARM_AI_SCENE_MODE_4         4

/* Single signed integer slot overlaid on untyped global buffers. */
typedef struct SwarmAiIntSlot {
    s32 value;
} SwarmAiIntSlot;

/* Opaque floor collision sector handle returned by WorldGrid_Update_0018. */
typedef struct SwarmAiFloorSector {
    u32 header_word_00; /* TODO: verify sector header layout */
} SwarmAiFloorSector;

/* AI-controlled actor instance fields accessed by swarm_ai_part02 callbacks. */
typedef struct SwarmAiActor {
    u32 header_word_00;    /* TODO: verify actor header word at 0x00 */
    Vec3f pos;             /* 0x04: world-space actor position */
    s32 floor_sector_10;   /* 0x10: floor collision sector handle from WorldGrid_Update_0018 */
    u32 reserved_14[51];   /* TODO: verify actor fields 0x14-0xDF */
    u32 status_flags_e0;   /* 0xE0: bit 0x10000 toggled by floor-tracking states */
} SwarmAiActor;

STATIC_ASSERT(offsetof(SwarmAiActor, pos) == 0x04U, "SwarmAiActor pos mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, floor_sector_10) == 0x10U, "SwarmAiActor floor_sector_10 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, status_flags_e0) == 0xE0U, "SwarmAiActor status_flags_e0 mismatch");

/* AI state controller block passed as the second callback parameter. */
typedef struct SwarmAiState {
    u32 state_flags_00;    /* 0x00: bit 0x20 gates WorldEvt_Update_0016 transitions */
    u8 reserved_04[0xCB];  /* TODO: verify state controller fields 0x04-0xCE */
    s8 phase_ready_cf;     /* 0xCF: non-zero when state action/transition is enabled */
    u8 reserved_d0[0x38];  /* TODO: verify state controller fields 0xD0-0x107 */
    s32 timer_108;         /* 0x108: cleared to 0 by SwarmAi_Update_0019 */
} SwarmAiState;

STATIC_ASSERT(offsetof(SwarmAiState, state_flags_00) == 0x00U, "SwarmAiState state_flags_00 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, phase_ready_cf) == 0xCFU, "SwarmAiState phase_ready_cf mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, timer_108) == 0x108U, "SwarmAiState timer_108 mismatch");

/* Navigation triangle entry referenced by SwarmAiNavTable::entries. */
typedef struct SwarmAiNavTriangle {
    u32 header_word_00;    /* TODO: verify nav triangle header word */
    const Vec3f *vertex_a; /* 0x04: first triangle vertex */
    const Vec3f *vertex_b; /* 0x08: second triangle vertex */
    const Vec3f *vertex_c; /* 0x0C: third triangle vertex */
} SwarmAiNavTriangle;

/* Mission navigation table overlaid on gMissionState_0727. */
typedef struct SwarmAiNavTable {
    u8 reserved_00[0x3EC];        /* TODO: verify mission table fields 0x000-0x3EB */
    f32 best_dist_3ec;            /* 0x3EC: distance sentinel reset before waypoint pick */
    u32 reserved_3f0[4];          /* TODO: verify mission table fields 0x3F0-0x3FF */
    SwarmAiNavTriangle *entries[]; /* 0x400: array of candidate navigation triangles */
} SwarmAiNavTable;

STATIC_ASSERT(offsetof(SwarmAiNavTable, best_dist_3ec) == 0x3ECU, "SwarmAiNavTable best_dist_3ec mismatch");
STATIC_ASSERT(offsetof(SwarmAiNavTable, entries) == 0x400U, "SwarmAiNavTable entries mismatch");

/* Selected target heading and X coordinate overlaid on gAiState_0058. */
typedef struct SwarmAiTargetState {
    f32 target_yaw_00;     /* 0x00: heading returned by WorldEvt_Update_0039 */
    f32 target_x_04;       /* 0x04: centroid X of selected navigation triangle */
} SwarmAiTargetState;

STATIC_ASSERT(offsetof(SwarmAiTargetState, target_yaw_00) == 0x00U, "SwarmAiTargetState target_yaw_00 mismatch");
STATIC_ASSERT(offsetof(SwarmAiTargetState, target_x_04) == 0x04U, "SwarmAiTargetState target_x_04 mismatch");

#endif /* AI_SWARM_AI_PART02_H */
