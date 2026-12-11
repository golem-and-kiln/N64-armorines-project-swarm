#ifndef MISSION_MISSION_CORE_PART03_H
#define MISSION_MISSION_CORE_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

#define MISSION_CORE_COOLDOWN_MOD          5
#define MISSION_CORE_COOLDOWN_BASE         0x4B
#define MISSION_CORE_CHANCE_MOD            255
#define MISSION_CORE_CHANCE_DIV            5
#define MISSION_CORE_STUCK_DIST_THRESHOLD  3.0f
#define MISSION_CORE_STUCK_TIMER_RESET     75.0f
#define MISSION_CORE_TURN_TIMER_THRESHOLD  1.0f
#define MISSION_CORE_TURN_RATE_RAD         0.0872664749622345f
#define MISSION_CORE_ANIM_FRAME_THRESHOLD  96.0f
#define MISSION_CORE_RANGE_THRESHOLD       512.0f
#define MISSION_CORE_ANIM_LOOKUP_ID        0x55F6
#define MISSION_CORE_SWARM_AI_TRIGGER_ID   0x97
#define MISSION_CORE_PART_COUNT            17U
#define MISSION_CORE_LIGHT_SLOT_BYTES      0x18U
#define MISSION_CORE_LIGHT_SLOT_COUNT      2U
#define MISSION_CORE_PART_FX_BYTES         0x64U

#define MISSION_CORE_AI_FLAG_BLOCKED       0x00080000U
#define MISSION_CORE_PART_MASK_CLEAR_BITS  0x00000006U
#define MISSION_CORE_PART_MASK_ALT_BIT     0x00010000U
#define MISSION_CORE_ACTOR_FLAG_ACTIVE     0x00002100U
#define MISSION_CORE_BOSS_FLAG_PHASE_END   0x00000004U

#define MISSION_CORE_EVT_01                0x01U
#define MISSION_CORE_EVT_03                0x03U
#define MISSION_CORE_EVT_05                0x05U
#define MISSION_CORE_EVT_09                0x09U
#define MISSION_CORE_EVT_0A                0x0AU
#define MISSION_CORE_EVT_15                0x15U
#define MISSION_CORE_EVT_16                0x16U

#define MISSION_CORE_SECONDARY_STATE_READY 2
#define MISSION_CORE_GLOBAL_PHASE_2        2

/* 32-bit word slot overlaid on kBootTable_0018 / kBootTable_0027. */
typedef struct MissionCoreWordSlot {
    u32 value; /* 0x00: frame buffer index or render flag word */
} MissionCoreWordSlot;

/* Per-frame lighting slot stored at actor offset 0x120. */
typedef struct MissionCoreLightSlot {
    u8 data_00[MISSION_CORE_LIGHT_SLOT_BYTES]; /* TODO: identify light slot fields */
} MissionCoreLightSlot;

STATIC_ASSERT(sizeof(MissionCoreLightSlot) == 0x18U,
              "MissionCoreLightSlot size mismatch");

/* Opaque pose state handle passed to RenderMesh_Update_0035. */
typedef struct MissionCorePoseStub {
    u32 word_00; /* TODO: identify pose header word */
} MissionCorePoseStub;

/* Actor AI / state-machine block embedded at actor offset 0x150. */
typedef struct MissionCoreAiState {
    u8 reserved_00[0x0CU]; /* TODO: identify AI state fields 0x00-0x0B */
    u32 part_mask_0c;      /* 0x0C: active render part bitmask (bits 0..16) */
    u8 byte_10;            /* TODO: identify byte at 0x10 */
    s8 anim_state_11;      /* 0x11: animation state byte (actor offset 0x161) */
    u8 reserved_12[0x22U]; /* TODO: identify AI state fields 0x12-0x33 */
    s8 state_id_34;        /* 0x34: current state ID (actor offset 0x184) */
    u8 reserved_35[0x07U]; /* TODO: identify AI state fields 0x35-0x3B */
    u32 flags_3c;          /* 0x3C: movement / collision status flags */
    u8 reserved_40[0x8FU]; /* TODO: identify AI state fields 0x40-0xCE */
    s8 phase_ready_cf;     /* 0xCF: nonzero when current phase finishes */
    u8 aggression_d0;      /* 0xD0: attack chance threshold byte */
    u8 reserved_d1[0x2FU]; /* TODO: identify AI state fields 0xD1-0xFF */
    u32 callback_100;      /* 0x100: update callback slot cleared on exit */
    u32 callback_104;      /* 0x104: render callback slot */
    u32 callback_108;      /* 0x108: secondary callback slot cleared on stub */
} MissionCoreAiState;

STATIC_ASSERT(offsetof(MissionCoreAiState, part_mask_0c) == 0x0CU,
              "MissionCoreAiState part_mask_0c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, anim_state_11) == 0x11U,
              "MissionCoreAiState anim_state_11 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, state_id_34) == 0x34U,
              "MissionCoreAiState state_id_34 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, flags_3c) == 0x3CU,
              "MissionCoreAiState flags_3c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, phase_ready_cf) == 0xCFU,
              "MissionCoreAiState phase_ready_cf mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, aggression_d0) == 0xD0U,
              "MissionCoreAiState aggression_d0 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, callback_100) == 0x100U,
              "MissionCoreAiState callback_100 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, callback_108) == 0x108U,
              "MissionCoreAiState callback_108 mismatch");

/* Mission boss / actor instance accessed by state callbacks and renderer. */
typedef struct MissionCoreActor {
    u32 word_00;                                                 /* TODO: identify header word at 0x00 */
    Vec3f pos_04;                                                /* 0x04: world-space position */
    u8 reserved_10[0x94U];                                       /* TODO: identify actor fields 0x10-0xA3 */
    s32 mtx_addr_a4;                                             /* 0xA4: current transform matrix handle */
    u8 reserved_a8[0x38U];                                       /* TODO: identify actor fields 0xA8-0xDF */
    u32 status_flags_e0;                                         /* 0xE0: actor status bitfield */
    f32 anim_frame_e4;                                           /* 0xE4: current animation frame counter */
    s16 anim_id_e8;                                              /* 0xE8: current animation clip index */
    u8 reserved_ea[0x36U];                                       /* TODO: identify actor fields 0xEA-0x11F */
    MissionCoreLightSlot frame_lights_120[MISSION_CORE_LIGHT_SLOT_COUNT]; /* 0x120: double-buffered lighting slots */
    MissionCoreAiState ai_state_150;                             /* 0x150: embedded AI state block */
} MissionCoreActor;

STATIC_ASSERT(offsetof(MissionCoreActor, pos_04) == 0x04U,
              "MissionCoreActor pos_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, mtx_addr_a4) == 0xA4U,
              "MissionCoreActor mtx_addr_a4 mismatch");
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

/* Render event descriptor passed into MissionCore_Update_0039. */
typedef struct MissionCoreRenderDesc {
    u8 reserved_00[0x0CU];  /* TODO: identify render desc fields 0x00-0x0B */
    void *model_handle_0c;  /* 0x0C: model handle submitted to CoreCtx_Update_0004 */
    u8 reserved_10[0x08U];  /* TODO: identify render desc fields 0x10-0x17 */
    s32 group_idx_18;       /* 0x18: active mesh part index */
    s32 shadow_group_idx_1c; /* 0x1C: shadow mesh part index */
} MissionCoreRenderDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreRenderDesc, model_handle_0c) == 0x0CU,
              "MissionCoreRenderDesc model_handle_0c mismatch");
STATIC_ASSERT(offsetof(MissionCoreRenderDesc, group_idx_18) == 0x18U,
              "MissionCoreRenderDesc group_idx_18 mismatch");
STATIC_ASSERT(offsetof(MissionCoreRenderDesc, shadow_group_idx_1c) == 0x1CU,
              "MissionCoreRenderDesc shadow_group_idx_1c mismatch");
#endif

/* Per-part effect state entry (0x68 bytes) stored in MissionBossState::parts_1a0. */
typedef struct MissionBossPartSlot {
    u32 word_00;                            /* TODO: identify part header word at 0x00 */
    u8 fx_state_04[MISSION_CORE_PART_FX_BYTES]; /* 0x04: effect buffer passed to RenderFx_Calc_0019 */
} MissionBossPartSlot;

STATIC_ASSERT(sizeof(MissionBossPartSlot) == 0x68U,
              "MissionBossPartSlot size mismatch");
STATIC_ASSERT(offsetof(MissionBossPartSlot, fx_state_04) == 0x04U,
              "MissionBossPartSlot fx_state_04 mismatch");

/* Global boss mission controller state overlaid at gMissionState_0718. */
typedef struct MissionBossState {
    MissionCoreActor *owner_00;                         /* 0x00: active boss actor instance */
    u32 flags_04;                                       /* 0x04: controller status bitfield */
    u8 reserved_08[0x2CU];                              /* TODO: identify controller fields 0x08-0x33 */
    Vec3f target_pos_34;                                /* 0x34: sampled target / reference position */
    Vec3f cur_pos_40;                                   /* 0x40: current tracked actor position */
    Vec3f prev_pos_4c;                                  /* 0x4C: previous tracked actor position */
    f32 move_dist_58;                                   /* 0x58: distance between cur_pos_40 and prev_pos_4c */
    f32 turn_timer_5c;                                  /* 0x5C: turn / recovery countdown timer */
    s32 slot_60;                                        /* 0x60: state counter cleared in phase end */
    u8 reserved_64[0x110U];                             /* TODO: identify controller fields 0x64-0x173 */
    s32 target_active_174;                              /* 0x174: nonzero when tracking target */
    u8 reserved_178[0x08U];                             /* TODO: identify controller fields 0x178-0x17F */
    f32 turn_angle_180;                                 /* 0x180: desired yaw turn delta in radians */
    u8 reserved_184[0x10U];                             /* TODO: identify controller fields 0x184-0x193 */
    s32 flag_194;                                       /* 0x194: phase flag cleared on anim threshold */
    u32 word_198;                                       /* TODO: identify word at 0x198 */
    s32 attack_cooldown_19c;                            /* 0x19C: attack cooldown counter (aliases gMissionState_0721) */
    MissionBossPartSlot parts_1a0[MISSION_CORE_PART_COUNT]; /* 0x1A0: per-part render effect slots */
} MissionBossState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionBossState, flags_04) == 0x04U,
              "MissionBossState flags_04 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, target_pos_34) == 0x34U,
              "MissionBossState target_pos_34 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, cur_pos_40) == 0x40U,
              "MissionBossState cur_pos_40 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, prev_pos_4c) == 0x4CU,
              "MissionBossState prev_pos_4c mismatch");
STATIC_ASSERT(offsetof(MissionBossState, move_dist_58) == 0x58U,
              "MissionBossState move_dist_58 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, turn_timer_5c) == 0x5CU,
              "MissionBossState turn_timer_5c mismatch");
STATIC_ASSERT(offsetof(MissionBossState, slot_60) == 0x60U,
              "MissionBossState slot_60 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, target_active_174) == 0x174U,
              "MissionBossState target_active_174 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, turn_angle_180) == 0x180U,
              "MissionBossState turn_angle_180 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, flag_194) == 0x194U,
              "MissionBossState flag_194 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, attack_cooldown_19c) == 0x19CU,
              "MissionBossState attack_cooldown_19c mismatch");
STATIC_ASSERT(offsetof(MissionBossState, parts_1a0) == 0x1A0U,
              "MissionBossState parts_1a0 mismatch");
#endif

#endif /* MISSION_MISSION_CORE_PART03_H */
