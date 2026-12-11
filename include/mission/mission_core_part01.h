#ifndef MISSION_MISSION_CORE_PART01_H
#define MISSION_MISSION_CORE_PART01_H

#include "common.h"
#include "types/swarm_structs.h"

/* Part counts and bitmasks for Queen boss and cutscene render state. */
#define MISSION_CORE_P1_PART_COUNT           17U
#define MISSION_CORE_P1_RENDER_PART_MASK     0x000103F9U
#define MISSION_CORE_P1_ANIM_PART_CLEAR_MASK 0x0000FC00U
#define MISSION_CORE_P1_PART_BIT_05          0x00000020U
#define MISSION_CORE_P1_PART_BIT_06          0x00000040U
#define MISSION_CORE_P1_PART_BIT_07          0x00000080U
#define MISSION_CORE_P1_PART_BIT_08          0x00000100U
#define MISSION_CORE_P1_PART_BIT_09          0x00000200U

/* Cutscene part-visibility timing thresholds (scaled seconds). */
#define MISSION_CORE_P1_TIME_SCALE_D         1.64
#define MISSION_CORE_P1_CUTOFF_BIT_09_D      46.0
#define MISSION_CORE_P1_CUTOFF_BIT_08_D      137.0
#define MISSION_CORE_P1_CUTOFF_BIT_07_D      148.0
#define MISSION_CORE_P1_CUTOFF_BIT_05_06_D   161.0
#define MISSION_CORE_P1_BLOCKED_TIMEOUT_D    7.5

/* Obstacle-avoidance steering constants (radians and world units). */
#define MISSION_CORE_P1_ACTOR_STRIDE         688U
#define MISSION_CORE_P1_PROBE_STEPS          6
#define MISSION_CORE_P1_PROBE_SIDES          2
#define MISSION_CORE_P1_STEP_ANGLE_30_DEG_F  0.523598849773407f
#define MISSION_CORE_P1_HALF_TURN_RAD_F      3.1415927410125732f
#define MISSION_CORE_P1_BIAS_ANGLE_15_DEG_F  0.2617994248867035f
#define MISSION_CORE_P1_DIRECT_RANGE_F       1600.0f
#define MISSION_CORE_P1_AVOID_PROBE_SCALE_F  1.5f

/* Queen boss initialization, health, and distance constants. */
#define MISSION_CORE_P1_WORLD_MODE_HARD      0x20U
#define MISSION_CORE_P1_HEALTH_SCALE_NORM_F  1.0f
#define MISSION_CORE_P1_HEALTH_SCALE_HARD_F  1.25f
#define MISSION_CORE_P1_CORE_PART_HP_F       76800.0f
#define MISSION_CORE_P1_TAIL_PART_HP_F       51200.0f
#define MISSION_CORE_P1_LIMB_PART_HP_F       12800.0f
#define MISSION_CORE_P1_HOME_HEIGHT_F        125.0f
#define MISSION_CORE_P1_HP_SHIFT             8
#define MISSION_CORE_P1_HP_PCT_SCALE         100
#define MISSION_CORE_P1_ANIM_SCENE_ID        0x0642
#define MISSION_CORE_P1_ANIM_SLOT_TYPE       2
#define MISSION_CORE_P1_ANIM_ASSET_ID        0x113B
#define MISSION_CORE_P1_TAIL_SLOT_COUNT      4

/* Active weakpoint indices on MissionP1BossState::parts_1a0. */
#define MISSION_CORE_P1_PART_LIMB_A          0U
#define MISSION_CORE_P1_PART_CORE            2U
#define MISSION_CORE_P1_PART_LIMB_B          9U
#define MISSION_CORE_P1_PART_TAIL            16U

/* Attack selection distance, elevation, and angle thresholds. */
#define MISSION_CORE_P1_ELEVATION_DELTA_F    256.0f
#define MISSION_CORE_P1_MIN_ATTACK_DIST_F    256.0f
#define MISSION_CORE_P1_REACT_DIST_F         512.0f
#define MISSION_CORE_P1_MAX_ATTACK_DIST_F    768.0f
#define MISSION_CORE_P1_PHASE1_MAX_DIST_F    1126.4000244140625f
#define MISSION_CORE_P1_ALIGN_TOL_5_DEG_F    0.0872664749622345f

/* Random roll divisors, moduli, and aggression limits. */
#define MISSION_CORE_P1_ROLL_MOD_255         255
#define MISSION_CORE_P1_ROLL_MOD_1000        1000
#define MISSION_CORE_P1_REACT_ROLL_LIMIT     20
#define MISSION_CORE_P1_COUNTER_ROLL_LIMIT   16
#define MISSION_CORE_P1_ATTACK_SPLIT_ROLL    501
#define MISSION_CORE_P1_CHANCE_DIV_5         5
#define MISSION_CORE_P1_CHANCE_DIV_10        10
#define MISSION_CORE_P1_AGGRESSION_BOOST     25
#define MISSION_CORE_P1_AGGRESSION_LIMIT     256
#define MISSION_CORE_P1_AGGRESSION_MAX       0xFFU

/* Status bitflags on boss and AI controller states. */
#define MISSION_CORE_P1_BOSS_FLAG_TIMEOUT    0x00000001U
#define MISSION_CORE_P1_AI_FLAG_BLOCKED      0x00080000U
#define MISSION_CORE_P1_STATE_FLAG_SLOT_A    0x20000000U
#define MISSION_CORE_P1_STATE_FLAG_SLOT_B    0x40000000U

/* AI state IDs checked on MissionP1AiState::state_id_34. */
#define MISSION_CORE_P1_STATE_07             7
#define MISSION_CORE_P1_STATE_0E             0x0E
#define MISSION_CORE_P1_STATE_11             0x11
#define MISSION_CORE_P1_STATE_12             0x12

/* WorldEvt_Update_0016 transition event IDs. */
#define MISSION_CORE_P1_EVT_05               0x05U
#define MISSION_CORE_P1_EVT_06               0x06U
#define MISSION_CORE_P1_EVT_07               0x07U
#define MISSION_CORE_P1_EVT_08               0x08U
#define MISSION_CORE_P1_EVT_0B               0x0BU
#define MISSION_CORE_P1_EVT_0C               0x0CU
#define MISSION_CORE_P1_EVT_0D               0x0DU
#define MISSION_CORE_P1_EVT_0E               0x0EU
#define MISSION_CORE_P1_EVT_0F               0x0FU
#define MISSION_CORE_P1_EVT_10               0x10U
#define MISSION_CORE_P1_EVT_14               0x14U

/* Callback pointer types used by boss render and state controllers. */
typedef void (*MissionP1Update2Fn)(void *actor_raw, void *ai_state_raw);
typedef void (*MissionP1RenderCbFn)(void *actor_raw, void *ai_state_raw, void *render_desc_raw);

/* 32-bit word view overlaid on byte-array globals. */
typedef struct MissionP1WordSlot {
    u32 value; /* 0x00: scalar configuration or index word */
} MissionP1WordSlot;

STATIC_ASSERT(sizeof(MissionP1WordSlot) == 0x04U,
              "MissionP1WordSlot size mismatch");

/* Frame delta-time block overlaid at kCameraTable_0008. */
typedef struct MissionP1FrameTiming {
    u32 word_00;       /* TODO: identify timing header word at 0x00 */
    f32 delta_time_04; /* 0x04: elapsed frame step in seconds */
} MissionP1FrameTiming;

STATIC_ASSERT(offsetof(MissionP1FrameTiming, delta_time_04) == 0x04U,
              "MissionP1FrameTiming delta_time_04 mismatch");

/* Per-frame lighting / transform slot (0x18-byte stride) at actor + 0x120. */
typedef struct MissionP1FrameLight {
    u8 payload_00[0x18U]; /* 0x00: per-buffer frame lighting block */
} MissionP1FrameLight;

STATIC_ASSERT(sizeof(MissionP1FrameLight) == 0x18U,
              "MissionP1FrameLight size mismatch");

/* Per-part health and FX state block (0x68-byte stride, 17 entries). */
typedef struct MissionP1PartSlot {
    s32 health_00;       /* 0x00: fixed-point 24.8 part health */
    u8 fx_state_04[0x64U]; /* 0x04: render FX state passed to RenderFx_* */
} MissionP1PartSlot;

STATIC_ASSERT(sizeof(MissionP1PartSlot) == 0x68U,
              "MissionP1PartSlot size mismatch");
STATIC_ASSERT(offsetof(MissionP1PartSlot, fx_state_04) == 0x04U,
              "MissionP1PartSlot fx_state_04 mismatch");

/* Actor instance fields accessed by Queen boss render and AI routines. */
typedef struct MissionP1Actor {
    u32 word_00;                           /* TODO: identify header word at 0x00 */
    Vec3f pos_04;                          /* 0x04: world-space position */
    u8 reserved_10[0x4CU];                 /* TODO: identify actor fields 0x10-0x5B */
    f32 yaw_5c;                            /* 0x5C: facing yaw angle in radians */
    u8 reserved_60[0x44U];                 /* TODO: identify actor fields 0x60-0xA3 */
    s32 mtx_addr_a4;                       /* 0xA4: model transform address */
    u8 reserved_a8[0x78U];                 /* TODO: identify actor fields 0xA8-0x11F */
    MissionP1FrameLight frame_lights_120[2]; /* 0x120: double-buffered lighting slots */
    u8 reserved_150[0x0CU];                /* TODO: identify actor fields 0x150-0x15B */
    u32 part_mask_15c;                     /* 0x15C: active render part bitmask */
    u8 reserved_160;                       /* TODO: identify byte at 0x160 */
    s8 anim_state_161;                     /* 0x161: signed animation/render flag byte */
} MissionP1Actor;

STATIC_ASSERT(offsetof(MissionP1Actor, pos_04) == 0x04U,
              "MissionP1Actor pos_04 mismatch");
STATIC_ASSERT(offsetof(MissionP1Actor, yaw_5c) == 0x5CU,
              "MissionP1Actor yaw_5c mismatch");
STATIC_ASSERT(offsetof(MissionP1Actor, mtx_addr_a4) == 0xA4U,
              "MissionP1Actor mtx_addr_a4 mismatch");
STATIC_ASSERT(offsetof(MissionP1Actor, frame_lights_120) == 0x120U,
              "MissionP1Actor frame_lights_120 mismatch");
STATIC_ASSERT(offsetof(MissionP1Actor, part_mask_15c) == 0x15CU,
              "MissionP1Actor part_mask_15c mismatch");
STATIC_ASSERT(offsetof(MissionP1Actor, anim_state_161) == 0x161U,
              "MissionP1Actor anim_state_161 mismatch");

/* Render descriptor passed as the third parameter to MissionCore_Update_0001. */
typedef struct MissionP1RenderDesc {
    u8 reserved_00[0x0CU]; /* TODO: identify descriptor fields 0x00-0x0B */
    void *model_handle_0c; /* 0x0C: model render handle passed to CoreCtx_Update_0004 */
    u8 reserved_10[0x08U]; /* TODO: identify descriptor fields 0x10-0x17 */
    s32 group_idx_18;      /* 0x18: active mesh part index */
    s32 shadow_group_idx_1c; /* 0x1C: paired mesh/shadow part index */
} MissionP1RenderDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionP1RenderDesc, model_handle_0c) == 0x0CU,
              "MissionP1RenderDesc model_handle_0c mismatch");
STATIC_ASSERT(offsetof(MissionP1RenderDesc, group_idx_18) == 0x18U,
              "MissionP1RenderDesc group_idx_18 mismatch");
STATIC_ASSERT(offsetof(MissionP1RenderDesc, shadow_group_idx_1c) == 0x1CU,
              "MissionP1RenderDesc shadow_group_idx_1c mismatch");
#endif

/* Active state handler entry pointed to by MissionP1AiState::state_entry_30. */
typedef struct MissionP1StateEntry {
    u8 reserved_00[0x08U];        /* TODO: identify state entry fields 0x00-0x07 */
    MissionP1Update2Fn on_update_08; /* 0x08: per-frame state update callback */
} MissionP1StateEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionP1StateEntry, on_update_08) == 0x08U,
              "MissionP1StateEntry on_update_08 mismatch");
#endif

/* AI state controller block passed as the second parameter to boss callbacks. */
typedef struct MissionP1AiState {
    u32 state_flags_00;                  /* 0x00: controller status/slot bitfield */
    u8 reserved_04[0x08U];               /* TODO: identify AI state fields 0x04-0x0B */
    u32 part_mask_0c;                    /* 0x0C: active render part bitmask */
    u8 reserved_10[0x20U];               /* TODO: identify AI state fields 0x10-0x2F */
    MissionP1StateEntry *state_entry_30; /* 0x30: active state descriptor */
    s8 state_id_34;                      /* 0x34: current AI state identifier */
    u8 reserved_35[0x07U];               /* TODO: identify AI state fields 0x35-0x3B */
    u32 flags_3c;                        /* 0x3C: movement / collision status flags */
    u8 reserved_40[0x28U];               /* TODO: identify AI state fields 0x40-0x67 */
    f32 blocked_timer_68;                /* 0x68: elapsed unblocked/timeout timer */
    u8 reserved_6c[0x18U];               /* TODO: identify AI state fields 0x6C-0x83 */
    void *slot_ptr_84;                   /* 0x84: primary actor slot pointer */
    u32 word_88;                         /* TODO: identify word at 0x88 */
    void *slot_ptr_8c;                   /* 0x8C: secondary actor slot pointer */
    u8 reserved_90[0x14U];               /* TODO: identify AI state fields 0x90-0xA3 */
    Vec3f prev_waypoint_pos_a4;          /* 0xA4: previous navigation waypoint */
    u32 prev_waypoint_extra_b0;          /* 0xB0: previous waypoint auxiliary word */
    Vec3f waypoint_pos_b4;               /* 0xB4: active navigation waypoint */
    u32 waypoint_extra_c0;               /* 0xC0: active waypoint auxiliary word */
    u8 reserved_c4[0x0CU];               /* TODO: identify AI state fields 0xC4-0xCF */
    u8 aggression_d0;                    /* 0xD0: attack chance threshold byte */
    u8 reserved_d1[0x27U];               /* TODO: identify AI state fields 0xD1-0xF7 */
    u32 word_f8;                         /* TODO: identify word at 0xF8 */
    u8 reserved_fc[0x08U];               /* TODO: identify AI state fields 0xFC-0x103 */
    MissionP1RenderCbFn callback_104;    /* 0x104: render callback pointer */
} MissionP1AiState;

STATIC_ASSERT(offsetof(MissionP1AiState, part_mask_0c) == 0x0CU,
              "MissionP1AiState part_mask_0c mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionP1AiState, state_entry_30) == 0x30U,
              "MissionP1AiState state_entry_30 mismatch");
STATIC_ASSERT(offsetof(MissionP1AiState, state_id_34) == 0x34U,
              "MissionP1AiState state_id_34 mismatch");
STATIC_ASSERT(offsetof(MissionP1AiState, flags_3c) == 0x3CU,
              "MissionP1AiState flags_3c mismatch");
STATIC_ASSERT(offsetof(MissionP1AiState, blocked_timer_68) == 0x68U,
              "MissionP1AiState blocked_timer_68 mismatch");
STATIC_ASSERT(offsetof(MissionP1AiState, slot_ptr_84) == 0x84U,
              "MissionP1AiState slot_ptr_84 mismatch");
STATIC_ASSERT(offsetof(MissionP1AiState, slot_ptr_8c) == 0x8CU,
              "MissionP1AiState slot_ptr_8c mismatch");
STATIC_ASSERT(offsetof(MissionP1AiState, prev_waypoint_pos_a4) == 0xA4U,
              "MissionP1AiState prev_waypoint_pos_a4 mismatch");
STATIC_ASSERT(offsetof(MissionP1AiState, waypoint_pos_b4) == 0xB4U,
              "MissionP1AiState waypoint_pos_b4 mismatch");
STATIC_ASSERT(offsetof(MissionP1AiState, waypoint_extra_c0) == 0xC0U,
              "MissionP1AiState waypoint_extra_c0 mismatch");
STATIC_ASSERT(offsetof(MissionP1AiState, aggression_d0) == 0xD0U,
              "MissionP1AiState aggression_d0 mismatch");
STATIC_ASSERT(offsetof(MissionP1AiState, word_f8) == 0xF8U,
              "MissionP1AiState word_f8 mismatch");
STATIC_ASSERT(offsetof(MissionP1AiState, callback_104) == 0x104U,
              "MissionP1AiState callback_104 mismatch");
#endif

/* Hit-volume target info referenced by MissionP1HitInfo::target_10. */
typedef struct MissionP1HitTarget {
    u8 reserved_00[0x6CU]; /* TODO: identify hit target fields 0x00-0x6B */
    u32 part_mask_6c;      /* 0x6C: bitmask of impacted body parts */
} MissionP1HitTarget;

STATIC_ASSERT(offsetof(MissionP1HitTarget, part_mask_6c) == 0x6CU,
              "MissionP1HitTarget part_mask_6c mismatch");

/* Damage packet passed as the third parameter to MissionCore_Update_0006. */
typedef struct MissionP1HitInfo {
    u32 word_00;                  /* TODO: identify hit info word at 0x00 */
    s32 damage_04;                /* 0x04: incoming fixed-point damage */
    u8 reserved_08[0x08U];        /* TODO: identify hit info fields 0x08-0x0F */
    MissionP1HitTarget *target_10; /* 0x10: hit part descriptor */
} MissionP1HitInfo;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionP1HitInfo, damage_04) == 0x04U,
              "MissionP1HitInfo damage_04 mismatch");
STATIC_ASSERT(offsetof(MissionP1HitInfo, target_10) == 0x10U,
              "MissionP1HitInfo target_10 mismatch");
#endif

/* Cutscene part-render state overlaid at gAnimState_0049. */
typedef struct MissionP1AnimRenderState {
    MissionP1Actor *owner_00;                    /* 0x00: rendered boss actor */
    f32 anim_time_04;                            /* 0x04: elapsed sequence timer */
    MissionP1PartSlot parts_08[MISSION_CORE_P1_PART_COUNT]; /* 0x08: per-part FX slots */
} MissionP1AnimRenderState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionP1AnimRenderState, anim_time_04) == 0x04U,
              "MissionP1AnimRenderState anim_time_04 mismatch");
STATIC_ASSERT(offsetof(MissionP1AnimRenderState, parts_08) == 0x08U,
              "MissionP1AnimRenderState parts_08 mismatch");
#endif

/* Sensor query result filled by WorldEvt_Update_0036 at boss_state + 0xEC. */
typedef struct MissionP1SensorResult {
    u32 word_00;           /* TODO: identify sensor header word at 0x00 */
    s32 target_visible_04; /* 0x04: nonzero when target is detected */
    f32 yaw_delta_08;      /* 0x08: signed yaw delta to target in radians */
} MissionP1SensorResult;

STATIC_ASSERT(offsetof(MissionP1SensorResult, target_visible_04) == 0x04U,
              "MissionP1SensorResult target_visible_04 mismatch");
STATIC_ASSERT(offsetof(MissionP1SensorResult, yaw_delta_08) == 0x08U,
              "MissionP1SensorResult yaw_delta_08 mismatch");

/* Global Queen boss mission controller state overlaid at gMissionState_0718. */
typedef struct MissionP1BossState {
    MissionP1Actor *owner_00;                    /* 0x00: active boss actor instance */
    u32 flags_04;                                /* 0x04: controller status bitfield */
    u8 reserved_08[0x18U];                       /* TODO: identify controller fields 0x08-0x1F */
    f32 range_20;                                /* 0x20: distance from home position */
    f32 target_dist_24;                          /* 0x24: distance to nearest target actor */
    Vec3f home_pos_28;                           /* 0x28: arena home anchor position */
    Vec3f target_pos_34;                         /* 0x34: sampled boss world position */
    u8 reserved_40[0x1CU];                       /* TODO: identify controller fields 0x40-0x5B */
    f32 turn_timer_5c;                           /* 0x5C: recovery / attack cooldown timer */
    u8 reserved_60[0x8CU];                       /* TODO: identify controller fields 0x60-0xEB */
    MissionP1SensorResult sensor_ec;             /* 0xEC: target line-of-sight sensor output */
    u8 reserved_f8[0x7CU];                       /* TODO: identify controller fields 0xF8-0x173 */
    s32 target_active_174;                       /* 0x174: nonzero when target is visible */
    MissionP1Actor *target_actor_178;            /* 0x178: nearest tracked target actor */
    void *saved_slot_17c;                        /* 0x17C: persisted actor slot pointer */
    f32 turn_angle_180;                          /* 0x180: signed yaw delta to target (radians) */
    s32 cur_health_184;                          /* 0x184: summed remaining part HP (24.8) */
    s32 max_health_188;                          /* 0x188: initial total part HP (24.8) */
    s32 health_fifth_18c;                        /* 0x18C: one-fifth total HP threshold */
    s32 anim_step_190;                           /* 0x190: animation part-mask step index */
    s32 phase_mode_194;                          /* 0x194: combat phase (1 = armored, 0 = exposed) */
    u8 reserved_198[0x08U];                      /* TODO: identify controller fields 0x198-0x19F */
    MissionP1PartSlot parts_1a0[MISSION_CORE_P1_PART_COUNT]; /* 0x1A0: per-part HP and FX slots */
    u32 word_888;                                /* TODO: identify word at 0x888 */
    u32 anim_handle_88c[2];                      /* 0x88C: animation handle populated by Anim_Get_0001 */
    u32 tail_slots_894[MISSION_CORE_P1_TAIL_SLOT_COUNT]; /* 0x894: trailing state words cleared on init */
} MissionP1BossState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionP1BossState, flags_04) == 0x04U,
              "MissionP1BossState flags_04 mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, range_20) == 0x20U,
              "MissionP1BossState range_20 mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, target_dist_24) == 0x24U,
              "MissionP1BossState target_dist_24 mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, home_pos_28) == 0x28U,
              "MissionP1BossState home_pos_28 mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, target_pos_34) == 0x34U,
              "MissionP1BossState target_pos_34 mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, turn_timer_5c) == 0x5CU,
              "MissionP1BossState turn_timer_5c mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, sensor_ec) == 0xECU,
              "MissionP1BossState sensor_ec mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, target_active_174) == 0x174U,
              "MissionP1BossState target_active_174 mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, target_actor_178) == 0x178U,
              "MissionP1BossState target_actor_178 mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, saved_slot_17c) == 0x17CU,
              "MissionP1BossState saved_slot_17c mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, turn_angle_180) == 0x180U,
              "MissionP1BossState turn_angle_180 mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, cur_health_184) == 0x184U,
              "MissionP1BossState cur_health_184 mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, max_health_188) == 0x188U,
              "MissionP1BossState max_health_188 mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, health_fifth_18c) == 0x18CU,
              "MissionP1BossState health_fifth_18c mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, phase_mode_194) == 0x194U,
              "MissionP1BossState phase_mode_194 mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, parts_1a0) == 0x1A0U,
              "MissionP1BossState parts_1a0 mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, anim_handle_88c) == 0x88CU,
              "MissionP1BossState anim_handle_88c mismatch");
STATIC_ASSERT(offsetof(MissionP1BossState, tail_slots_894) == 0x894U,
              "MissionP1BossState tail_slots_894 mismatch");
#endif

#endif /* MISSION_MISSION_CORE_PART01_H */
