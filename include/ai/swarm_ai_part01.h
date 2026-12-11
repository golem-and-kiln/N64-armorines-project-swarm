#ifndef AI_SWARM_AI_PART01_H
#define AI_SWARM_AI_PART01_H

#include "common.h"
#include "types/swarm_structs.h"

/* Periodic recharge interval (frames) and step increment applied to mission meters. */
#define SWARM_AI_METER_TICK_MOD          20U
#define SWARM_AI_METER_STEP_INC          0x1E00
#define SWARM_AI_PERCENT_MIN             0
#define SWARM_AI_PERCENT_MAX             100

/* Active render-list actor class and group tags counted in boss phase checks. */
#define SWARM_AI_RENDER_LIST_CAP         128U
#define SWARM_AI_ACTOR_KIND_1            1
#define SWARM_AI_GROUP_TAG_DC            0x00DCU
#define SWARM_AI_GROUP_TAG_DD            0x00DDU
#define SWARM_AI_MIN_ACTIVE_GROUP_DD     2
#define SWARM_AI_LINKED_ACTOR_CAP        25U

/* Boss phase state values written to SwarmAiMissionState::phase_state_504. */
#define SWARM_AI_MISSION_PHASE_3         3
#define SWARM_AI_MISSION_PHASE_5         5

/* Distance and heading thresholds (~pi/30 rad) used by steering callbacks. */
#define SWARM_AI_FAR_DIST_THRESHOLD_F    563.2000122070312f
#define SWARM_AI_ANGLE_THRESHOLD_F       0.10471976548433304f

/* Animation clip tags and frame thresholds for clearing action_flags_0c bits. */
#define SWARM_AI_ANIM_TAG_5620           0x5620
#define SWARM_AI_ANIM_TAG_5621           0x5621
#define SWARM_AI_ANIM_TAG_5622           0x5622
#define SWARM_AI_ANIM_FRAME_56_F         56.0f
#define SWARM_AI_ANIM_FRAME_14_F         14.0f
#define SWARM_AI_ANIM_FRAME_12_F         12.0f

/* Initialization constants written by SwarmAi_Update_0003. */
#define SWARM_AI_INIT_ACTOR_STATE_8FD    0x08FD
#define SWARM_AI_INIT_ANIM_STATE_1       1
#define SWARM_AI_WORLD_MODE_HARD_20      0x20
#define SWARM_AI_PROGRESS_DEFAULT_80     0x80U
#define SWARM_AI_PROGRESS_ALT_FF         0xFFU
#define SWARM_AI_INIT_ACTION_MASK_1FF    0x000001FFU
#define SWARM_AI_DESC_FLAG_400000        0x00400000U

/* Sub-state checked by SwarmAi_Update_0005 before calling RenderMesh_Get_0045. */
#define SWARM_AI_SUB_STATE_13            0x13

/* Bitflags checked on SwarmAiState::state_flags_00 and action_flags_0c. */
#define SWARM_AI_STATE_FLAG_20           0x00000020U
#define SWARM_AI_ACTION_FLAG_04          0x00000004U
#define SWARM_AI_ACTION_FLAG_20          0x00000020U
#define SWARM_AI_ACTION_FLAG_100         0x00000100U

/* Event IDs passed to WorldEvt_Update_0016. */
#define SWARM_AI_EVT_00                  0x00U
#define SWARM_AI_EVT_01                  0x01U
#define SWARM_AI_EVT_02                  0x02U
#define SWARM_AI_EVT_0B                  0x0BU
#define SWARM_AI_EVT_0C                  0x0CU
#define SWARM_AI_EVT_10                  0x10U
#define SWARM_AI_EVT_12                  0x12U
#define SWARM_AI_EVT_19                  0x19U
#define SWARM_AI_EVT_1A                  0x1AU
#define SWARM_AI_EVT_65                  0x65U

/* Callback function pointer types installed on SwarmAiState by SwarmAi_Update_0003. */
typedef s32 (*SwarmAiDispatchFn)(s32, s32);
typedef void (*SwarmAiUpdate37Fn)(void *, s32, void *);
typedef void (*SwarmAiUpdate99Fn)(s32, void *, void *);
typedef void (*SwarmAiWeaponFn)(s32, void *);

/* Unsigned 32-bit word view overlaid on byte-array globals (frame counter). */
typedef struct SwarmAiUintSlot {
    u32 value;
} SwarmAiUintSlot;

STATIC_ASSERT(sizeof(SwarmAiUintSlot) == 0x04U, "SwarmAiUintSlot size mismatch");

/* Signed 32-bit word view overlaid on byte-array globals (world mode). */
typedef struct SwarmAiIntSlot {
    s32 value;
} SwarmAiIntSlot;

STATIC_ASSERT(sizeof(SwarmAiIntSlot) == 0x04U, "SwarmAiIntSlot size mismatch");

/* Static actor descriptor referenced at SwarmAiActor::desc_14. */
typedef struct SwarmAiActorDesc {
    s32 kind_00;          /* 0x00: actor class/kind identifier (1 matched in render list) */
    u8 reserved_04[0x10U]; /* TODO: identify descriptor fields 0x04-0x13 */
    u32 flags_14;         /* 0x14: descriptor flags (bit 0x400000 set by SwarmAi_Update_0003) */
} SwarmAiActorDesc;

STATIC_ASSERT(offsetof(SwarmAiActorDesc, kind_00) == 0x00U,
              "SwarmAiActorDesc kind_00 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActorDesc, flags_14) == 0x14U,
              "SwarmAiActorDesc flags_14 mismatch");

/* AI state controller block passed as the second parameter to SwarmAi callbacks. */
typedef struct SwarmAiState {
    u32 state_flags_00;             /* 0x00: bit 0x20 gates WorldEvt_Update_0016 transitions */
    u8 reserved_04[0x08U];          /* TODO: identify state fields 0x04-0x0B */
    u32 action_flags_0c;            /* 0x0C: bitmask initialized to 0x1FF, cleared per anim */
    u8 reserved_10[0x1CU];          /* TODO: identify state fields 0x10-0x2B */
    void *config_ptr_2c;            /* 0x2C: pointer to static AI config table (gAiState_0001) */
    u8 reserved_30[0x06U];          /* TODO: identify state fields 0x30-0x35 */
    s8 sub_state_36;                /* 0x36: sub-state ID checked against 0x13 */
    u8 reserved_37[0x98U];          /* TODO: identify state fields 0x37-0xCE */
    s8 phase_ready_cf;              /* 0xCF: non-zero when state transition is ready */
    u8 progress_d0;                 /* 0xD0: difficulty-scaled byte (0x80 or 0xFF) */
    u8 reserved_d1[0x2FU];          /* TODO: identify state fields 0xD1-0xFF */
    SwarmAiDispatchFn dispatch_fn_100; /* 0x100: MissionCore_Dispatch_0097 callback */
    SwarmAiUpdate37Fn update_fn_104;   /* 0x104: SwarmAi_Update_0037 callback */
    SwarmAiUpdate99Fn update_fn_108;   /* 0x108: MissionCore_Update_0099 callback */
    u8 reserved_10c[0x0CU];         /* TODO: identify state fields 0x10C-0x117 */
    SwarmAiWeaponFn weapon_fn_118;     /* 0x118: PlayerWep_Update_0005 callback */
} SwarmAiState;

STATIC_ASSERT(offsetof(SwarmAiState, state_flags_00) == 0x00U,
              "SwarmAiState state_flags_00 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, action_flags_0c) == 0x0CU,
              "SwarmAiState action_flags_0c mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmAiState, config_ptr_2c) == 0x2CU,
              "SwarmAiState config_ptr_2c mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, sub_state_36) == 0x36U,
              "SwarmAiState sub_state_36 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, phase_ready_cf) == 0xCFU,
              "SwarmAiState phase_ready_cf mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, progress_d0) == 0xD0U,
              "SwarmAiState progress_d0 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, dispatch_fn_100) == 0x100U,
              "SwarmAiState dispatch_fn_100 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, update_fn_104) == 0x104U,
              "SwarmAiState update_fn_104 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, update_fn_108) == 0x108U,
              "SwarmAiState update_fn_108 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, weapon_fn_118) == 0x118U,
              "SwarmAiState weapon_fn_118 mismatch");
#endif

/* Actor instance accessed by swarm_ai_part01 state callbacks and render-list scans. */
typedef struct SwarmAiActor {
    u8 reserved_00[0x14U];          /* TODO: identify actor fields 0x00-0x13 */
    SwarmAiActorDesc *desc_14;      /* 0x14: static actor descriptor */
    u8 reserved_18[0xACU];          /* TODO: identify actor fields 0x18-0xC3 */
    u16 group_tag_c4;               /* 0xC4: actor group/tag ID (0xDC, 0xDD) */
    u8 reserved_c6[0x1EU];          /* TODO: identify actor fields 0xC6-0xE3 */
    f32 anim_frame_e4;              /* 0xE4: current animation frame time */
    s16 anim_id_e8;                 /* 0xE8: active animation clip index */
    u8 reserved_ea[0x66U];          /* TODO: identify actor fields 0xEA-0x14F */
    SwarmAiState ai_state_150;      /* 0x150: inline AI state block passed to WorldEvt_Update_0016 */
} SwarmAiActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmAiActor, desc_14) == 0x14U,
              "SwarmAiActor desc_14 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, group_tag_c4) == 0xC4U,
              "SwarmAiActor group_tag_c4 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, anim_frame_e4) == 0xE4U,
              "SwarmAiActor anim_frame_e4 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, anim_id_e8) == 0xE8U,
              "SwarmAiActor anim_id_e8 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, ai_state_150) == 0x150U,
              "SwarmAiActor ai_state_150 mismatch");
#endif

/* Active render actor pointer list overlaid on gRenderState_0102. */
typedef struct SwarmAiRenderList {
    SwarmAiActor *entries[SWARM_AI_RENDER_LIST_CAP]; /* 0x000: actor pointers */
} SwarmAiRenderList;

/* Boss mission controller state overlaid on gMissionState_0727. */
typedef struct SwarmAiMissionState {
    u8 reserved_00[0x08U];                                  /* TODO: identify fields 0x000-0x007 */
    f32 target_dist_08;                                     /* 0x008: distance compared to 563.2f */
    u8 reserved_0c[0x24U];                                  /* TODO: identify fields 0x00C-0x02F */
    s32 meter_30;                                           /* 0x030: current meter (aliases gMissionState_0728) */
    s32 meter_divisor_34;                                   /* 0x034: meter divisor (aliases gMissionState_0729) */
    s32 meter_max_38;                                       /* 0x038: upper clamp for meter recharge */
    s32 meter_3c;                                           /* 0x03C: primary accumulating meter value */
    u8 reserved_40[0x64U];                                  /* TODO: identify fields 0x040-0x0A3 */
    s32 meter_a4;                                           /* 0x0A4: synced meter copy 1 */
    u8 reserved_a8[0xCCU];                                  /* TODO: identify fields 0x0A8-0x173 */
    s32 meter_174;                                          /* 0x174: synced meter copy 2 */
    u8 reserved_178[0x64U];                                 /* TODO: identify fields 0x178-0x1DB */
    s32 meter_1dc;                                          /* 0x1DC: synced meter copy 3 */
    u8 reserved_1e0[0xCCU];                                 /* TODO: identify fields 0x1E0-0x2AB */
    s32 meter_2ac;                                          /* 0x2AC: synced meter copy 4 */
    u8 reserved_2b0[0x64U];                                 /* TODO: identify fields 0x2B0-0x313 */
    s32 meter_314;                                          /* 0x314: synced meter copy 5 */
    u8 reserved_318[0x170U];                                /* TODO: identify fields 0x318-0x487 */
    u32 next_check_frame_488;                               /* 0x488: frame threshold gating group 0xDD check */
    u8 reserved_48c[0x10U];                                 /* TODO: identify fields 0x48C-0x49B */
    SwarmAiActor *linked_actors_49c[SWARM_AI_LINKED_ACTOR_CAP]; /* 0x49C: linked actors notified with event 0x65 */
    s32 linked_actor_count_500;                             /* 0x500: count of entries in linked_actors_49c */
    s32 phase_state_504;                                    /* 0x504: boss mission phase code (3 or 5) */
    u8 reserved_508[0x10U];                                 /* TODO: identify fields 0x508-0x517 */
    f32 heading_delta_518;                                  /* 0x518: heading delta (aliases gAiFloat_0061) */
} SwarmAiMissionState;

STATIC_ASSERT(offsetof(SwarmAiMissionState, target_dist_08) == 0x008U,
              "SwarmAiMissionState target_dist_08 mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, meter_30) == 0x030U,
              "SwarmAiMissionState meter_30 mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, meter_divisor_34) == 0x034U,
              "SwarmAiMissionState meter_divisor_34 mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, meter_max_38) == 0x038U,
              "SwarmAiMissionState meter_max_38 mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, meter_3c) == 0x03CU,
              "SwarmAiMissionState meter_3c mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, meter_a4) == 0x0A4U,
              "SwarmAiMissionState meter_a4 mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, meter_174) == 0x174U,
              "SwarmAiMissionState meter_174 mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, meter_1dc) == 0x1DCU,
              "SwarmAiMissionState meter_1dc mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, meter_2ac) == 0x2ACU,
              "SwarmAiMissionState meter_2ac mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, meter_314) == 0x314U,
              "SwarmAiMissionState meter_314 mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, next_check_frame_488) == 0x488U,
              "SwarmAiMissionState next_check_frame_488 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmAiMissionState, linked_actors_49c) == 0x49CU,
              "SwarmAiMissionState linked_actors_49c mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, linked_actor_count_500) == 0x500U,
              "SwarmAiMissionState linked_actor_count_500 mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, phase_state_504) == 0x504U,
              "SwarmAiMissionState phase_state_504 mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionState, heading_delta_518) == 0x518U,
              "SwarmAiMissionState heading_delta_518 mismatch");
#endif

#endif /* AI_SWARM_AI_PART01_H */
