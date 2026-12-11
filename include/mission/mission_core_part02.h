#ifndef MISSION_MISSION_CORE_PART02_H
#define MISSION_MISSION_CORE_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

/* Angular turn-rate and alignment tolerances (radians). */
#define MISSION_CORE_TURN_RATE_5_DEG_F       0.0872664749622345f
#define MISSION_CORE_TURN_RATE_10_DEG_F      0.174532949924469f

/* Distance, range, and timer thresholds for Queen boss steering and attacks. */
#define MISSION_CORE_TURN_TIMER_THRESHOLD_F  1.0f
#define MISSION_CORE_STUCK_DIST_THRESHOLD_F  3.0f
#define MISSION_CORE_STATE_TIMEOUT_F         10.0f
#define MISSION_CORE_STUCK_TIMER_RESET_F     75.0f
#define MISSION_CORE_MIN_ATTACK_DIST_F       256.0f
#define MISSION_CORE_CLOSE_ENGAGE_DIST_F     409.5999755859375f
#define MISSION_CORE_MID_ENGAGE_DIST_F       512.0f
#define MISSION_CORE_MAX_ATTACK_DIST_F       768.0f
#define MISSION_CORE_RETREAT_DIST_F          1126.4000244140625f
#define MISSION_CORE_PURSUIT_RANGE_LIMIT_F   1382.4000244140625f
#define MISSION_CORE_TRACK_MAX_DIST_F        3072.0f

/* Random attack chance divisor and modulus. */
#define MISSION_CORE_CHANCE_MOD              255
#define MISSION_CORE_CHANCE_DIV              5

/* Initialization constants for Queen boss actor setup. */
#define MISSION_CORE_ACTOR_TYPE_QUEEN        0x1136
#define MISSION_CORE_WORLD_MODE_HARD         0x20U
#define MISSION_CORE_AGGRESSION_DEFAULT      0x80
#define MISSION_CORE_AGGRESSION_HARD         0xA0
#define MISSION_CORE_AGGRESSION_LIMIT        0x100
#define MISSION_CORE_AGGRESSION_MAX          0xFF
#define MISSION_CORE_INIT_PART_MASK          0x000003FFU
#define MISSION_CORE_ANIM_PART_CLEAR_MASK    0x0000FC00U
#define MISSION_CORE_SWARM_AI_TRIGGER_ID     0x96

/* Bitflags on MissionBossState::flags_04 and MissionCoreAiState. */
#define MISSION_CORE_BOSS_FLAG_WAYPOINT      0x00000002U
#define MISSION_CORE_AI_FLAG_BLOCKED         0x00080000U
#define MISSION_CORE_STATE_FLAG_SLOT_A       0x20000000U
#define MISSION_CORE_STATE_FLAG_SLOT_B       0x40000000U

/* AI state IDs checked directly on MissionCoreAiState::state_id_34. */
#define MISSION_CORE_STATE_05                5
#define MISSION_CORE_STATE_07                7
#define MISSION_CORE_STATE_14                0x14

/* WorldEvt_Update_0016 transition event IDs. */
#define MISSION_CORE_EVT_00                  0x00U
#define MISSION_CORE_EVT_01                  0x01U
#define MISSION_CORE_EVT_02                  0x02U
#define MISSION_CORE_EVT_03                  0x03U
#define MISSION_CORE_EVT_04                  0x04U
#define MISSION_CORE_EVT_05                  0x05U
#define MISSION_CORE_EVT_11                  0x11U
#define MISSION_CORE_EVT_12                  0x12U
#define MISSION_CORE_EVT_13                  0x13U

/* Callback pointer types registered on MissionCoreAiState during boss init. */
typedef void (*MissionCoreUpdate2Fn)(void *actor_raw, void *ai_state_raw);
typedef void (*MissionCoreRenderFn)(void *actor_raw, s32 render_arg, void *desc_raw);
typedef void (*MissionCoreUpdate3Fn)(void *actor_raw, void *ai_state_raw, void *extra_raw);
typedef void (*MissionCoreWeaponFn)(s32 param, void *actor_raw);

/* 32-bit word view overlaid on byte-array globals such as gWorldState_0094. */
typedef struct MissionCoreWordSlot {
    u32 value; /* 0x00: active world mode or configuration word */
} MissionCoreWordSlot;

STATIC_ASSERT(sizeof(MissionCoreWordSlot) == 0x04U,
              "MissionCoreWordSlot size mismatch");

/* Keyframe entry (0x0C-byte stride) stored in kAnimTable_0015. */
typedef struct MissionCoreAnimPartStep {
    s32 start_frame_00; /* 0x00: starting animation frame for this step */
    s32 end_frame_04;   /* 0x04: ending animation frame threshold */
    u32 part_mask_08;   /* 0x08: render part bitmask applied during this step */
} MissionCoreAnimPartStep;

STATIC_ASSERT(sizeof(MissionCoreAnimPartStep) == 0x0CU,
              "MissionCoreAnimPartStep size mismatch");
STATIC_ASSERT(offsetof(MissionCoreAnimPartStep, end_frame_04) == 0x04U,
              "MissionCoreAnimPartStep end_frame_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAnimPartStep, part_mask_08) == 0x08U,
              "MissionCoreAnimPartStep part_mask_08 mismatch");

/* Actor instance fields accessed by Queen boss mission callbacks. */
typedef struct MissionCoreActor {
    u32 word_00;           /* TODO: identify header word at 0x00 */
    Vec3f pos_04;          /* 0x04: world-space position */
    u8 reserved_10[0xD4U]; /* TODO: identify actor fields 0x10-0xE3 */
    f32 anim_frame_e4;     /* 0xE4: current animation frame counter */
} MissionCoreActor;

STATIC_ASSERT(offsetof(MissionCoreActor, pos_04) == 0x04U,
              "MissionCoreActor pos_04 mismatch");
STATIC_ASSERT(offsetof(MissionCoreActor, anim_frame_e4) == 0xE4U,
              "MissionCoreActor anim_frame_e4 mismatch");

/* AI state controller block passed as the second parameter to boss callbacks. */
typedef struct MissionCoreAiState {
    u32 state_flags_00;               /* 0x00: controller status/slot bitfield */
    u8 reserved_04[0x08U];            /* TODO: identify AI state fields 0x04-0x0B */
    u32 part_mask_0c;                 /* 0x0C: active render part bitmask */
    u8 reserved_10[0x1CU];            /* TODO: identify AI state fields 0x10-0x2B */
    void *state_table_2c;             /* 0x2C: boss state transition table pointer */
    u8 reserved_30[0x04U];            /* TODO: identify AI state fields 0x30-0x33 */
    s8 state_id_34;                   /* 0x34: current AI state identifier */
    u8 reserved_35[0x07U];            /* TODO: identify AI state fields 0x35-0x3B */
    u32 flags_3c;                     /* 0x3C: movement / collision status flags */
    f32 state_timer_40;               /* 0x40: elapsed time in current state */
    u8 reserved_44[0x40U];            /* TODO: identify AI state fields 0x44-0x83 */
    void *slot_ptr_84;                /* 0x84: primary actor slot pointer */
    u32 word_88;                      /* TODO: identify word at 0x88 */
    void *slot_ptr_8c;                /* 0x8C: secondary actor slot pointer */
    u8 reserved_90[0x24U];            /* TODO: identify AI state fields 0x90-0xB3 */
    Vec3f waypoint_pos_b4;            /* 0xB4: fallback navigation waypoint position */
    u8 reserved_c0[0x0FU];            /* TODO: identify AI state fields 0xC0-0xCE */
    s8 phase_ready_cf;                /* 0xCF: nonzero when current phase finishes */
    u8 aggression_d0;                 /* 0xD0: attack chance threshold byte */
    u8 reserved_d1[0x2FU];            /* TODO: identify AI state fields 0xD1-0xFF */
    MissionCoreUpdate2Fn callback_100; /* 0x100: update callback pointer */
    MissionCoreRenderFn callback_104;  /* 0x104: render callback pointer */
    MissionCoreUpdate3Fn callback_108; /* 0x108: secondary update callback pointer */
    u8 reserved_10c[0x0CU];           /* TODO: identify AI state fields 0x10C-0x117 */
    MissionCoreWeaponFn callback_118;  /* 0x118: weapon/damage callback pointer */
} MissionCoreAiState;

STATIC_ASSERT(offsetof(MissionCoreAiState, part_mask_0c) == 0x0CU,
              "MissionCoreAiState part_mask_0c mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCoreAiState, state_table_2c) == 0x2CU,
              "MissionCoreAiState state_table_2c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, state_id_34) == 0x34U,
              "MissionCoreAiState state_id_34 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, flags_3c) == 0x3CU,
              "MissionCoreAiState flags_3c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, state_timer_40) == 0x40U,
              "MissionCoreAiState state_timer_40 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, slot_ptr_84) == 0x84U,
              "MissionCoreAiState slot_ptr_84 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, slot_ptr_8c) == 0x8CU,
              "MissionCoreAiState slot_ptr_8c mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, waypoint_pos_b4) == 0xB4U,
              "MissionCoreAiState waypoint_pos_b4 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, phase_ready_cf) == 0xCFU,
              "MissionCoreAiState phase_ready_cf mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, aggression_d0) == 0xD0U,
              "MissionCoreAiState aggression_d0 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, callback_100) == 0x100U,
              "MissionCoreAiState callback_100 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, callback_104) == 0x104U,
              "MissionCoreAiState callback_104 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, callback_108) == 0x108U,
              "MissionCoreAiState callback_108 mismatch");
STATIC_ASSERT(offsetof(MissionCoreAiState, callback_118) == 0x118U,
              "MissionCoreAiState callback_118 mismatch");
#endif

/* Global Queen boss mission controller state overlaid at gMissionState_0718. */
typedef struct MissionBossState {
    MissionCoreActor *owner_00;       /* 0x00: active boss actor instance */
    u32 flags_04;                     /* 0x04: controller status bitfield */
    u8 reserved_08[0x18U];            /* TODO: identify controller fields 0x08-0x1F */
    f32 range_20;                     /* 0x20: secondary distance/range metric */
    f32 target_dist_24;               /* 0x24: planar distance to target actor */
    u8 reserved_28[0x0CU];            /* TODO: identify controller fields 0x28-0x33 */
    Vec3f target_pos_34;              /* 0x34: sampled target / reference position */
    Vec3f cur_pos_40;                 /* 0x40: current tracked actor position */
    Vec3f prev_pos_4c;                /* 0x4C: previous tracked actor position */
    f32 move_dist_58;                 /* 0x58: distance moved between cur_pos_40 and prev_pos_4c */
    f32 turn_timer_5c;                /* 0x5C: turn / recovery countdown timer */
    u8 reserved_60[0x114U];           /* TODO: identify controller fields 0x60-0x173 */
    s32 target_active_174;            /* 0x174: nonzero when target tracking is active */
    MissionCoreActor *target_actor_178; /* 0x178: currently tracked target actor */
    u32 word_17c;                     /* TODO: identify controller word at 0x17C */
    f32 turn_angle_180;               /* 0x180: desired yaw turn delta in radians */
    u8 reserved_184[0x0CU];           /* TODO: identify controller fields 0x184-0x18F */
    s32 anim_step_190;                /* 0x190: index into kAnimTable_0015 part-mask table */
    s32 flag_194;                     /* 0x194: phase mode flag */
    u32 word_198;                     /* 0x198: frame counter within anim part sequence */
} MissionBossState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionBossState, flags_04) == 0x04U,
              "MissionBossState flags_04 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, range_20) == 0x20U,
              "MissionBossState range_20 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, target_dist_24) == 0x24U,
              "MissionBossState target_dist_24 mismatch");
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
STATIC_ASSERT(offsetof(MissionBossState, target_active_174) == 0x174U,
              "MissionBossState target_active_174 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, target_actor_178) == 0x178U,
              "MissionBossState target_actor_178 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, turn_angle_180) == 0x180U,
              "MissionBossState turn_angle_180 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, anim_step_190) == 0x190U,
              "MissionBossState anim_step_190 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, flag_194) == 0x194U,
              "MissionBossState flag_194 mismatch");
STATIC_ASSERT(offsetof(MissionBossState, word_198) == 0x198U,
              "MissionBossState word_198 mismatch");
#endif

#endif /* MISSION_MISSION_CORE_PART02_H */
