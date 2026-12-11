#ifndef MISSION_MISSION_CORE_PART07_H
#define MISSION_MISSION_CORE_PART07_H

#include "common.h"

/* Animation frame thresholds and tag IDs checked by boss attack states. */
#define MISSION_CORE_ANIM_FRAME_5        5.0f
#define MISSION_CORE_ANIM_FRAME_8        8.0f
#define MISSION_CORE_ANIM_TAG_560D       0x560D
#define MISSION_CORE_ANIM_TAG_560E       0x560E
#define MISSION_CORE_ANIM_TAG_560F       0x560F
#define MISSION_CORE_ANIM_TAG_5612       0x5612

/* Action bitflags set on MissionCoreAiState::action_flags_0c. */
#define MISSION_CORE_ACTION_FLAG_400     0x00000400U
#define MISSION_CORE_ACTION_FLAG_800     0x00000800U
#define MISSION_CORE_ACTION_FLAG_1000    0x00001000U

/* WorldEvt_Update_0016 transition event IDs used by boss AI callbacks. */
#define MISSION_CORE_EVT_RETURN_IDLE     0x03U
#define MISSION_CORE_EVT_13              0x13U
#define MISSION_CORE_EVT_14              0x14U

/* Turn rate angle step (pi/15 rad) and distance threshold in MissionCore_Update_0089. */
#define MISSION_CORE_TURN_ANGLE_STEP_F   0.20943953096866608f
#define MISSION_CORE_CLOSE_DIST_F        220.0f

/* Boss alert state constants used in MissionCore_Update_0090. */
#define MISSION_CORE_ALERT_STATE_2       2
#define MISSION_CORE_SWARM_AI_ID_99      0x99

/* Progress thresholds and tier outputs used in MissionCore_Get_0092. */
#define MISSION_CORE_TIER_THRESHOLD_2    0xABU
#define MISSION_CORE_TIER_THRESHOLD_3    0xD5U
#define MISSION_CORE_PHASE_TIER_1        1
#define MISSION_CORE_PHASE_TIER_2        2
#define MISSION_CORE_PHASE_TIER_3        3

/* Attack slot table parameters in MissionCoreBossState::attack_slots_90. */
#define MISSION_CORE_ATTACK_SLOT_COUNT   3
#define MISSION_CORE_SLOT_FLAG_ACTIVE    0x00000001U
#define MISSION_CORE_SLOT_FLAG_BUSY      0x00000002U

/* Render list and multi-part boss mesh constants. */
#define MISSION_CORE_RENDER_LIST_CAP     128U
#define MISSION_CORE_ACTOR_KIND_1        1
#define MISSION_CORE_PART_GROUP_COUNT    13
#define MISSION_CORE_LIGHT_SLOT_COUNT    2

/* Unsigned 32-bit word view overlaid on byte-array globals (fog mode). */
typedef struct MissionCoreWordSlot {
    u32 value;
} MissionCoreWordSlot;

STATIC_ASSERT(sizeof(MissionCoreWordSlot) == 0x04U,
              "MissionCoreWordSlot size mismatch");

/* Signed 32-bit word view overlaid on byte-array globals (frame buffer index). */
typedef struct MissionCoreIntSlot {
    s32 value;
} MissionCoreIntSlot;

STATIC_ASSERT(sizeof(MissionCoreIntSlot) == 0x04U,
              "MissionCoreIntSlot size mismatch");

/* Per-frame lighting slot stored inline on MissionCoreActor at 0x120 (0x18-byte stride). */
typedef struct MissionCoreLightSlot {
    u32 words[6]; /* TODO: identify light slot fields */
} MissionCoreLightSlot;

STATIC_ASSERT(sizeof(MissionCoreLightSlot) == 0x18U,
              "MissionCoreLightSlot size mismatch");

/* Static actor descriptor referenced at MissionCoreActor::desc_14. */
typedef struct MissionCoreActorDesc {
    s32 kind_00; /* 0x00: actor class/kind identifier (1 checked by MissionCore_Get_0094) */
} MissionCoreActorDesc;

STATIC_ASSERT(offsetof(MissionCoreActorDesc, kind_00) == 0x00U,
              "MissionCoreActorDesc kind_00 mismatch");

/* Actor instance fields accessed by mission core callbacks and multi-group renderer. */
typedef struct MissionCoreActor {
    u8 reserved_00[0x14U];                                   /* TODO: identify fields 0x00-0x13 */
    MissionCoreActorDesc *desc_14;                           /* 0x14: static actor descriptor */
    u8 reserved_18[0x8CU];                                   /* TODO: identify fields 0x18-0xA3 */
    s32 mtx_addr_a4;                                         /* 0xA4: current transform matrix handle */
    u8 reserved_a8[0x1CU];                                   /* TODO: identify fields 0xA8-0xC3 */
    u16 group_tag_c4;                                        /* 0xC4: actor group/tag ID matched in MissionCore_Get_0094 */
    u8 reserved_c6[0x1EU];                                   /* TODO: identify fields 0xC6-0xE3 */
    f32 anim_frame_e4;                                       /* 0xE4: current animation frame time */
    s16 anim_id_e8;                                          /* 0xE8: active animation clip index */
    u8 reserved_ea[0x36U];                                   /* TODO: identify fields 0xEA-0x11F */
    MissionCoreLightSlot frame_lights_120[MISSION_CORE_LIGHT_SLOT_COUNT]; /* 0x120: double-buffered lighting slots */
    u8 reserved_150[0x0CU];                                  /* TODO: identify fields 0x150-0x15B */
    u32 group_mask_15c;                                      /* 0x15C: active mesh group bitmask */
    u8 reserved_160;                                         /* TODO: identify byte at 0x160 */
    s8 anim_state_161;                                       /* 0x161: signed animation state parameter */
} MissionCoreActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreActor, desc_14) == 0x14U,
              "MissionCoreActor desc_14 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, mtx_addr_a4) == 0xA4U,
              "MissionCoreActor mtx_addr_a4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, group_tag_c4) == 0xC4U,
              "MissionCoreActor group_tag_c4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, anim_frame_e4) == 0xE4U,
              "MissionCoreActor anim_frame_e4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, anim_id_e8) == 0xE8U,
              "MissionCoreActor anim_id_e8 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, frame_lights_120) == 0x120U,
              "MissionCoreActor frame_lights_120 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, group_mask_15c) == 0x15CU,
              "MissionCoreActor group_mask_15c mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, anim_state_161) == 0x161U,
              "MissionCoreActor anim_state_161 mismatch");
#endif

/* AI state controller block passed to mission boss state callbacks. */
typedef struct MissionCoreAiState {
    u8 reserved_00[0x0CU]; /* TODO: identify fields 0x00-0x0B */
    u32 action_flags_0c;   /* 0x0C: bitflags latched on animation trigger thresholds */
    u8 reserved_10[0xBFU]; /* TODO: identify fields 0x10-0xCE */
    s8 phase_ready_cf;     /* 0xCF: non-zero when state transition is ready */
    u8 progress_d0;        /* 0xD0: unsigned boss phase progress byte */
    u8 reserved_d1[0x2FU]; /* TODO: identify fields 0xD1-0xFF */
    s32 slot_100;          /* 0x100: state slot cleared by MissionCore_Update_0091 */
    u32 reserved_104;      /* TODO: identify word at 0x104 */
    s32 timer_108;         /* 0x108: state timer cleared by MissionCore_Update_0090 */
} MissionCoreAiState;

STATIC_ASSERT(offsetof(MissionCoreAiState, action_flags_0c) == 0x0CU,
              "MissionCoreAiState action_flags_0c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, phase_ready_cf) == 0xCFU,
              "MissionCoreAiState phase_ready_cf mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, progress_d0) == 0xD0U,
              "MissionCoreAiState progress_d0 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, slot_100) == 0x100U,
              "MissionCoreAiState slot_100 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, timer_108) == 0x108U,
              "MissionCoreAiState timer_108 mismatch");

/* Stride-0x18 attack candidate entry at MissionCoreBossState::attack_slots_90. */
typedef struct MissionCoreAttackSlot {
    u32 flags_00;          /* 0x00: bit 0=active, bit 1=busy/cooldown */
    u8 reserved_04[0x10U]; /* TODO: identify attack slot fields 0x04-0x13 */
    s32 event_id_14;       /* 0x14: transition event ID returned by MissionCore_Update_0093 */
} MissionCoreAttackSlot;

STATIC_ASSERT(sizeof(MissionCoreAttackSlot) == 0x18U,
              "MissionCoreAttackSlot size mismatch");
STATIC_ASSERT(offsetof(MissionCoreAttackSlot, event_id_14) == 0x14U,
              "MissionCoreAttackSlot event_id_14 mismatch");

/* Stride-0x68 per-group screen/fog blend record at MissionCoreBossState::part_blends_120. */
typedef struct MissionCorePartBlendSlot {
    u32 reserved_00;          /* TODO: identify header word at 0x00 */
    u8 blend_params_04[0x64U]; /* 0x04: screen-blend descriptor passed to RenderFx_Calc_0019 */
} MissionCorePartBlendSlot;

STATIC_ASSERT(sizeof(MissionCorePartBlendSlot) == 0x68U,
              "MissionCorePartBlendSlot size mismatch");
STATIC_ASSERT(offsetof(MissionCorePartBlendSlot, blend_params_04) == 0x04U,
              "MissionCorePartBlendSlot blend_params_04 mismatch");

/* Global boss mission controller state overlaid at gMissionState_0725. */
typedef struct MissionCoreBossState {
    MissionCoreActor *root_actor_00;                                      /* 0x00: boss root actor pointer */
    u8 reserved_04[0x4CU];                                                /* TODO: identify fields 0x04-0x4F */
    f32 turn_rate_50;                                                     /* 0x50: turn rate passed to WorldEvt_Update_0031 */
    u8 reserved_54[0x3CU];                                                /* TODO: identify fields 0x54-0x8F */
    MissionCoreAttackSlot attack_slots_90[MISSION_CORE_ATTACK_SLOT_COUNT]; /* 0x90: 3 selectable attack slots */
    s32 spawn_arg_d8;                                                     /* 0xD8: unused $a1 argument loaded before MissionCore_Update_0056 */
    u8 reserved_dc[0x0CU];                                                /* TODO: identify fields 0xDC-0xE7 */
    s32 spawn_triggered_e8;                                               /* 0xE8: latched spawn guard (aliases gMissionState_0726) */
    u8 reserved_ec[0x24U];                                                /* TODO: identify fields 0xEC-0x10F */
    f32 target_dist_110;                                                  /* 0x110: current distance to target */
    u8 reserved_114[0x08U];                                               /* TODO: identify fields 0x114-0x11B */
    s32 phase_tier_11c;                                                   /* 0x11C: phase tier (1, 2, or 3) */
    MissionCorePartBlendSlot part_blends_120[MISSION_CORE_PART_GROUP_COUNT]; /* 0x120: 13 per-group blend records */
    u8 reserved_668[0x08U];                                               /* TODO: identify fields 0x668-0x66F */
    s32 spawn_param_670;                                                  /* 0x670: spawn parameter passed to MissionCore_Update_0056 */
} MissionCoreBossState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreBossState, turn_rate_50) == 0x50U,
              "MissionCoreBossState turn_rate_50 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, attack_slots_90) == 0x90U,
              "MissionCoreBossState attack_slots_90 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, spawn_arg_d8) == 0xD8U,
              "MissionCoreBossState spawn_arg_d8 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, spawn_triggered_e8) == 0xE8U,
              "MissionCoreBossState spawn_triggered_e8 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, target_dist_110) == 0x110U,
              "MissionCoreBossState target_dist_110 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, phase_tier_11c) == 0x11CU,
              "MissionCoreBossState phase_tier_11c mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, part_blends_120) == 0x120U,
              "MissionCoreBossState part_blends_120 mismatch");
STATIC_ASSERT(offsetof(MissionCoreBossState, spawn_param_670) == 0x670U,
              "MissionCoreBossState spawn_param_670 mismatch");
#endif

/* Active render actor pointer list overlaid at gRenderState_0102. */
typedef struct MissionCoreRenderList {
    MissionCoreActor *entries[MISSION_CORE_RENDER_LIST_CAP]; /* 0x000: actor pointers */
    s32 count;                                               /* 0x200: active entry count */
} MissionCoreRenderList;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreRenderList, count) == 0x200U,
              "MissionCoreRenderList count mismatch");
#endif

/* Render submission descriptor passed as the third parameter to MissionCore_Update_0095. */
typedef struct MissionCoreRenderDesc {
    u8 reserved_00[0x0CU]; /* TODO: identify fields 0x00-0x0B */
    void *model_handle_0c; /* 0x0C: model handle passed to CoreCtx_Update_0004 */
    u8 reserved_10[0x08U]; /* TODO: identify fields 0x10-0x17 */
    s32 group_idx_18;      /* 0x18: active mesh group index */
    s32 shadow_group_idx_1c; /* 0x1C: shadow mesh group index */
} MissionCoreRenderDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreRenderDesc, model_handle_0c) == 0x0CU,
              "MissionCoreRenderDesc model_handle_0c mismatch");
STATIC_ASSERT(offsetof(MissionCoreRenderDesc, group_idx_18) == 0x18U,
              "MissionCoreRenderDesc group_idx_18 mismatch");
STATIC_ASSERT(offsetof(MissionCoreRenderDesc, shadow_group_idx_1c) == 0x1CU,
              "MissionCoreRenderDesc shadow_group_idx_1c mismatch");
#endif

#endif /* MISSION_MISSION_CORE_PART07_H */
