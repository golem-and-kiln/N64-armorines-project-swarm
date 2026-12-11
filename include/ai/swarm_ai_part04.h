#ifndef AI_SWARM_AI_PART04_H
#define AI_SWARM_AI_PART04_H

#include "common.h"
#include "types/swarm_structs.h"

/* Boss part, anchor, and auxiliary node capacities. */
#define SWARM_QUEEN_PART_COUNT              11U
#define SWARM_QUEEN_PART_FX_BYTES           0x64U
#define SWARM_QUEEN_ANCHOR_COUNT            3
#define SWARM_QUEEN_SPAWN_NODE_COUNT        3
#define SWARM_QUEEN_AUX_NODE_COUNT          4

/* Boss encounter phases in SwarmQueenBossState::phase_08. */
#define SWARM_QUEEN_PHASE_0                 0
#define SWARM_QUEEN_PHASE_1                 1
#define SWARM_QUEEN_PHASE_2                 2
#define SWARM_QUEEN_PHASE_3                 3
#define SWARM_QUEEN_PHASE_4                 4
#define SWARM_QUEEN_PHASE_5                 5

/* Boss damageable core part index in SwarmQueenBossState::parts_170. */
#define SWARM_QUEEN_PART_CORE               0U

/* WorldEvt_Update_0016 event IDs used by Volcano Queen AI callbacks. */
#define SWARM_QUEEN_EVT_00                  0x00U
#define SWARM_QUEEN_EVT_01                  0x01U
#define SWARM_QUEEN_EVT_02                  0x02U
#define SWARM_QUEEN_EVT_03                  0x03U
#define SWARM_QUEEN_EVT_04                  0x04U
#define SWARM_QUEEN_EVT_05                  0x05U
#define SWARM_QUEEN_EVT_06                  0x06U
#define SWARM_QUEEN_EVT_07                  0x07U
#define SWARM_QUEEN_EVT_08                  0x08U
#define SWARM_QUEEN_EVT_09                  0x09U
#define SWARM_QUEEN_EVT_0C                  0x0CU
#define SWARM_QUEEN_EVT_0D                  0x0DU
#define SWARM_QUEEN_EVT_CA                  0xCAU
#define SWARM_QUEEN_EVT_CB                  0xCBU

/* Actor, AI, and world-mode flags and configuration constants. */
#define SWARM_QUEEN_ACTOR_CATEGORY_ACTIVE   1
#define SWARM_QUEEN_MINION_TYPE_F0          0x00F0U
#define SWARM_QUEEN_MINION_TYPE_F1          0x00F1U
#define SWARM_QUEEN_WAVE_SPAWN_TOTAL        6
#define SWARM_QUEEN_BANNER_WORD_4B0         0x04B0
#define SWARM_QUEEN_ACTOR_STATE_INIT        0x0D48
#define SWARM_QUEEN_WORLD_MODE_ALT          0x20
#define SWARM_QUEEN_INIT_HEALTH             0xFF00
#define SWARM_QUEEN_INIT_PART_MASK          0x000007FFU
#define SWARM_QUEEN_AGGRESSION_DEFAULT      0x80U
#define SWARM_QUEEN_AGGRESSION_ALT          0xFFU

#define SWARM_QUEEN_ACTOR_FLAG_0100         0x00000100U
#define SWARM_QUEEN_ACTOR_FLAG_2000         0x00002000U
#define SWARM_QUEEN_ACTOR_FLAG_10000        0x00010000U
#define SWARM_QUEEN_ACTOR_FLAG_10000000     0x10000000U
#define SWARM_QUEEN_TYPE_FLAG_40            0x00000040U
#define SWARM_QUEEN_AI_FLAG_20000000        0x20000000U
#define SWARM_QUEEN_LEFT_LIMB_MASK          (0x00000002U | 0x00000020U)
#define SWARM_QUEEN_RIGHT_LIMB_MASK         (0x00000004U | 0x00000040U)

/* State ID window and threshold constants for relocation and attack selection. */
#define SWARM_QUEEN_ACTIVE_STATE_MIN        3
#define SWARM_QUEEN_ACTIVE_STATE_END        5
#define SWARM_QUEEN_RELOCATE_DIST_DIFF      500
#define SWARM_QUEEN_RELOCATE_MOD            4
#define SWARM_QUEEN_RELOCATE_BASE           5
#define SWARM_QUEEN_RELOCATE_TICK_SCALE     15
#define SWARM_QUEEN_IDLE_HIT_THRESHOLD      9
#define SWARM_QUEEN_ATTACK_ROLL_MOD         255
#define SWARM_QUEEN_ATTACK_CHANCE_NUM       12
#define SWARM_QUEEN_ATTACK_CHANCE_DEN       100
#define SWARM_QUEEN_SUB_ROLL_MOD            1000
#define SWARM_QUEEN_SUB_ROLL_HALF           500
#define SWARM_QUEEN_ANIM_LEFT_LIMB_BREAK    0x5648
#define SWARM_QUEEN_ANIM_RIGHT_LIMB_BREAK   0x5649
#define SWARM_QUEEN_INVALID_ANIM_PARAM      (-1)

/* Floating-point distances, angles, turn rates, and frame thresholds. */
#define SWARM_QUEEN_BANNER_DURATION_F       4.0f
#define SWARM_QUEEN_SENSOR_RANGE_F          1024.0f
#define SWARM_QUEEN_DIST_UNSET_F            (-1.0f)
#define SWARM_QUEEN_PI_F                    3.1415927410125732f
#define SWARM_QUEEN_LOOKAHEAD_DIST_D        100.0
#define SWARM_QUEEN_RELOCATE_DIST_F         2048.0f
#define SWARM_QUEEN_ZERO_D                  0.0
#define SWARM_QUEEN_ANGLE_25DEG_F           0.4363323450088501f
#define SWARM_QUEEN_ANGLE_40DEG_F           0.698131799697876f
#define SWARM_QUEEN_SHORT_ATTACK_DIST_F     1536.0f
#define SWARM_QUEEN_ANCHOR_RADIUS_F         460.79998779296875f
#define SWARM_QUEEN_NO_TARGET_TIMEOUT_F     45.0f
#define SWARM_QUEEN_TURN_RATE_2DEG_F        0.03490658849477768f
#define SWARM_QUEEN_TURN_RATE_3DEG_F        0.05235988274216652f
#define SWARM_QUEEN_LEFT_LIMB_BREAK_FRAME_F 80.0f
#define SWARM_QUEEN_RIGHT_LIMB_BREAK_FRAME_F 33.0f

typedef s32 (*SwarmQueenDispatchFn)(s32 actor_addr, s32 ai_state_addr);
typedef void (*SwarmQueenCallback3Fn)(void *actor, void *ai_state, void *param);
typedef void (*SwarmQueenCleanupFn)(s32 actor_addr, void *ai_state);
typedef void (*SwarmQueenStateFn)(void *actor, void *ai_state);

/* Signed 32-bit slot view overlaid on byte-array global buffers. */
typedef struct SwarmQueenIntSlot {
    s32 value; /* 0x00: signed 32-bit state word */
} SwarmQueenIntSlot;

STATIC_ASSERT(sizeof(SwarmQueenIntSlot) == 0x04U, "SwarmQueenIntSlot size mismatch");

/* Indirect pointer slot overlaid on read-only AI text-pointer tables. */
typedef struct SwarmQueenIndirectWordSlot {
    const SwarmQueenIntSlot *target; /* 0x00: pointer to word slot */
} SwarmQueenIndirectWordSlot;

/* Frame timing block overlaid on kCameraTable_0008. */
typedef struct SwarmQueenFrameTiming {
    f32 reserved_00; /* TODO: verify timing word at 0x00 */
    f32 frame_dt_04; /* 0x04: per-frame delta time */
} SwarmQueenFrameTiming;

STATIC_ASSERT(offsetof(SwarmQueenFrameTiming, frame_dt_04) == 0x04U, "SwarmQueenFrameTiming frame_dt_04 mismatch");

/* Opaque target handle reconstructed from integer address globals. */
typedef struct SwarmQueenOpaque {
    u32 header_word_00; /* TODO: verify target header layout */
} SwarmQueenOpaque;

/* Camera banner handle returned by Camera_Update_0038. */
typedef struct SwarmQueenCamBanner {
    u8 reserved_00[0x40U]; /* TODO: verify banner fields 0x00-0x3F */
    s32 duration_40;       /* 0x40: banner display duration/word set to 0x4B0 */
} SwarmQueenCamBanner;

STATIC_ASSERT(offsetof(SwarmQueenCamBanner, duration_40) == 0x40U, "SwarmQueenCamBanner duration_40 mismatch");

/* Actor type descriptor referenced by SwarmQueenActor::type_desc_14. */
typedef struct SwarmQueenActorTypeDesc {
    s32 category_00;       /* 0x00: actor category ID (1 = active entity) */
    u8 reserved_04[0x38U]; /* TODO: verify descriptor fields 0x04-0x3B */
    u32 flags_3c;          /* 0x3C: descriptor flag bits (bit 0x40 selects event 0xCB vs 0xCA) */
} SwarmQueenActorTypeDesc;

STATIC_ASSERT(offsetof(SwarmQueenActorTypeDesc, flags_3c) == 0x3CU, "SwarmQueenActorTypeDesc flags_3c mismatch");

/* State descriptor table entry pointed to by SwarmQueenAiState::state_desc_30. */
typedef struct SwarmQueenStateDesc {
    u32 reserved_00[2];             /* TODO: verify state descriptor header words 0x00-0x07 */
    SwarmQueenStateFn on_update_08; /* 0x08: per-frame state update callback */
} SwarmQueenStateDesc;

STATIC_ASSERT(offsetof(SwarmQueenStateDesc, on_update_08) == 0x08U, "SwarmQueenStateDesc on_update_08 mismatch");

/* AI controller state block (embedded at SwarmQueenActor offset 0x150). */
typedef struct SwarmQueenAiState {
    u32 state_flags_00;                     /* 0x00: AI state flags */
    s32 cur_health_04;                      /* 0x04: current AI health */
    s32 max_health_08;                      /* 0x08: maximum AI health */
    u32 part_mask_0c;                       /* 0x0C: active render/hitbox part bitmask */
    u8 reserved_10[0x1CU];                  /* TODO: verify AI state fields 0x10-0x2B */
    void *state_table_2c;                   /* 0x2C: pointer to boss state table (gAiState_0003) */
    const SwarmQueenStateDesc *state_desc_30; /* 0x30: active state descriptor */
    s8 state_id_34;                         /* 0x34: current state machine ID */
    u8 reserved_35[0x1FU];                  /* TODO: verify AI state fields 0x35-0x53 */
    Vec3f home_pos_54;                      /* 0x54: home anchor position */
    u8 reserved_60[0x2CU];                  /* TODO: verify AI state fields 0x60-0x8B */
    s32 word_8c;                            /* TODO: verify AI state word cleared at 0x8C */
    u8 reserved_90[0x14U];                  /* TODO: verify AI state fields 0x90-0xA3 */
    Vec3f anchor_pos_a4;                    /* 0xA4: active anchor position copy */
    u32 reserved_b0;                        /* TODO: verify AI state word at 0xB0 */
    Vec3f target_pos_b4;                    /* 0xB4: target/destination anchor position */
    s32 floor_sector_c0;                    /* 0xC0: cached actor floor sector handle */
    u8 reserved_c4[0x0BU];                  /* TODO: verify AI state fields 0xC4-0xCE */
    s8 phase_ready_cf;                      /* 0xCF: non-zero when state animation/phase completes */
    u8 aggression_d0;                       /* 0xD0: attack frequency parameter (0x80 or 0xFF) */
    u8 reserved_d1[0x2FU];                  /* TODO: verify AI state fields 0xD1-0xFF */
    SwarmQueenDispatchFn update_fn_100;     /* 0x100: main AI update dispatcher */
    SwarmQueenCallback3Fn render_fn_104;    /* 0x104: boss render/aux callback */
    SwarmQueenCallback3Fn damage_fn_108;    /* 0x108: boss damage callback */
    u8 reserved_10c[0x0CU];                 /* TODO: verify AI state fields 0x10C-0x117 */
    SwarmQueenCleanupFn cleanup_fn_118;     /* 0x118: cleanup/weapon callback */
} SwarmQueenAiState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmQueenAiState, part_mask_0c) == 0x0CU, "SwarmQueenAiState part_mask_0c mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, state_table_2c) == 0x2CU, "SwarmQueenAiState state_table_2c mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, state_desc_30) == 0x30U, "SwarmQueenAiState state_desc_30 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, state_id_34) == 0x34U, "SwarmQueenAiState state_id_34 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, home_pos_54) == 0x54U, "SwarmQueenAiState home_pos_54 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, word_8c) == 0x8CU, "SwarmQueenAiState word_8c mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, anchor_pos_a4) == 0xA4U, "SwarmQueenAiState anchor_pos_a4 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, target_pos_b4) == 0xB4U, "SwarmQueenAiState target_pos_b4 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, floor_sector_c0) == 0xC0U, "SwarmQueenAiState floor_sector_c0 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, phase_ready_cf) == 0xCFU, "SwarmQueenAiState phase_ready_cf mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, aggression_d0) == 0xD0U, "SwarmQueenAiState aggression_d0 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, update_fn_100) == 0x100U, "SwarmQueenAiState update_fn_100 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, render_fn_104) == 0x104U, "SwarmQueenAiState render_fn_104 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, damage_fn_108) == 0x108U, "SwarmQueenAiState damage_fn_108 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenAiState, cleanup_fn_118) == 0x118U, "SwarmQueenAiState cleanup_fn_118 mismatch");
#endif

/* Actor instance layout accessed by Volcano Queen AI callbacks. */
typedef struct SwarmQueenActor {
    u32 header_word_00;                         /* TODO: verify actor header word at 0x00 */
    Vec3f pos;                                  /* 0x04: world-space actor position */
    s32 floor_sector_10;                        /* 0x10: floor sector handle */
    const SwarmQueenActorTypeDesc *type_desc_14; /* 0x14: actor type/flag descriptor */
    u8 reserved_18[0x44U];                      /* TODO: verify actor fields 0x18-0x5B */
    f32 yaw_5c;                                 /* 0x5C: facing yaw angle in radians */
    u8 reserved_60[0x64U];                      /* TODO: verify actor fields 0x60-0xC3 */
    u16 actor_type_c4;                          /* 0xC4: actor type ID (0xF0 / 0xF1 for minions) */
    u8 reserved_c6[0x1AU];                      /* TODO: verify actor fields 0xC6-0xDF */
    u32 status_flags_e0;                        /* 0xE0: actor status flags */
    f32 anim_frame_e4;                          /* 0xE4: current animation frame */
    s16 anim_id_e8;                             /* 0xE8: active animation ID */
    u8 reserved_ea[0x66U];                      /* TODO: verify actor fields 0xEA-0x14F */
    SwarmQueenAiState ai_state_150;             /* 0x150: embedded AI state block */
} SwarmQueenActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmQueenActor, pos) == 0x04U, "SwarmQueenActor pos mismatch");
STATIC_ASSERT(offsetof(SwarmQueenActor, floor_sector_10) == 0x10U, "SwarmQueenActor floor_sector_10 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenActor, type_desc_14) == 0x14U, "SwarmQueenActor type_desc_14 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenActor, yaw_5c) == 0x5CU, "SwarmQueenActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(SwarmQueenActor, actor_type_c4) == 0xC4U, "SwarmQueenActor actor_type_c4 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenActor, status_flags_e0) == 0xE0U, "SwarmQueenActor status_flags_e0 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenActor, anim_frame_e4) == 0xE4U, "SwarmQueenActor anim_frame_e4 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenActor, anim_id_e8) == 0xE8U, "SwarmQueenActor anim_id_e8 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenActor, ai_state_150) == 0x150U, "SwarmQueenActor ai_state_150 mismatch");
#endif

/* Active actor pointer list view overlaid on gRenderState_0102. */
typedef struct SwarmQueenActorTable {
    SwarmQueenActor *entries[1]; /* 0x00: array of active actor pointers */
} SwarmQueenActorTable;

/* Target sensing output populated by WorldEvt_Update_0037 (at gAiState_0062 + 0x14). */
typedef struct SwarmQueenSensor {
    u32 reserved_00;       /* TODO: verify sensor word at 0x00 */
    s32 has_target_04;     /* 0x04: non-zero when player target is acquired */
    f32 angle_delta_08;    /* 0x08: signed yaw delta to acquired target */
    u8 reserved_0c[0x18U]; /* TODO: verify sensor fields 0x0C-0x23 */
    f32 target_dist_24;    /* 0x24: distance to acquired target */
    u8 reserved_28[0x24U]; /* TODO: verify sensor fields 0x28-0x4B */
    f32 fallback_angle_4c; /* 0x4C: fallback heading angle when no target is acquired */
    u8 reserved_50[0x38U]; /* TODO: verify sensor fields 0x50-0x87 */
} SwarmQueenSensor;

STATIC_ASSERT(sizeof(SwarmQueenSensor) == 0x88U, "SwarmQueenSensor size mismatch");
STATIC_ASSERT(offsetof(SwarmQueenSensor, has_target_04) == 0x04U, "SwarmQueenSensor has_target_04 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenSensor, angle_delta_08) == 0x08U, "SwarmQueenSensor angle_delta_08 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenSensor, target_dist_24) == 0x24U, "SwarmQueenSensor target_dist_24 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenSensor, fallback_angle_4c) == 0x4CU, "SwarmQueenSensor fallback_angle_4c mismatch");

/* Boss anchor position and cached distance slot (stride 0x10). */
typedef struct SwarmQueenAnchor {
    Vec3f pos;   /* 0x00: anchor world position */
    f32 dist_0c; /* 0x0C: cached distance to player */
} SwarmQueenAnchor;

STATIC_ASSERT(sizeof(SwarmQueenAnchor) == 0x10U, "SwarmQueenAnchor size mismatch");

/* Per-part health and screen-blend FX block (stride 0x68). */
typedef struct SwarmQueenPartSlot {
    s32 health_00;                            /* 0x00: current part health */
    u8 fx_state_04[SWARM_QUEEN_PART_FX_BYTES]; /* 0x04: part hit-flash FX state */
} SwarmQueenPartSlot;

STATIC_ASSERT(sizeof(SwarmQueenPartSlot) == 0x68U, "SwarmQueenPartSlot size mismatch");
STATIC_ASSERT(offsetof(SwarmQueenPartSlot, fx_state_04) == 0x04U, "SwarmQueenPartSlot fx_state_04 mismatch");

/* Volcano Queen boss encounter state overlaid on gAiState_0062. */
typedef struct SwarmQueenBossState {
    SwarmQueenActor *owner_00;                                     /* 0x00: boss actor instance */
    SwarmQueenAiState *ai_state_04;                                /* 0x04: boss AI state block */
    s32 phase_08;                                                  /* 0x08: encounter phase (0..5) */
    s32 left_limb_alive_0c;                                        /* 0x0C: 1 while left limb is intact */
    s32 right_limb_alive_10;                                       /* 0x10: 1 while right limb is intact */
    SwarmQueenSensor sensor_14;                                    /* 0x14: target tracking sensor state */
    s32 idle_trigger_flag_9c;                                      /* 0x9C: guards one-shot event 0x0C on idle hits */
    f32 no_target_timer_a0;                                        /* 0xA0: accumulated time without target lock */
    s32 hit_count_a4;                                              /* 0xA4: consecutive hits without target lock */
    u32 reserved_a8;                                               /* TODO: verify boss state word at 0xA8 */
    f32 relocate_timer_ac;                                         /* 0xAC: cooldown timer before relocating anchor */
    u32 reserved_b0;                                               /* TODO: verify boss state word at 0xB0 */
    f32 lookahead_anchor_dist_b4;                                  /* 0xB4: distance from lookahead point to anchor */
    f32 anchor_dist_b8;                                            /* 0xB8: distance from boss to active anchor */
    f32 target_dist_bc;                                            /* 0xBC: distance to player target */
    Vec3f actor_pos_c0;                                            /* 0xC0: cached boss world position */
    u32 reserved_cc;                                               /* TODO: verify boss state word at 0xCC */
    s32 cur_health_d0;                                             /* 0xD0: sum of all parts' current health */
    s32 max_health_d4;                                             /* 0xD4: sum of all parts' initial health */
    s32 limb_max_health_d8;                                        /* 0xD8: initial health per limb */
    s32 core_max_health_dc;                                        /* 0xDC: initial health for core part */
    s32 active_minion_count_e0;                                    /* 0xE0: active spawned minion count */
    s32 spawned_minion_total_e4;                                   /* 0xE4: total minions spawned in current wave */
    s32 spawn_slot_counter_e8;                                     /* 0xE8: spawn slot counter */
    f32 spawn_timer_ec;                                            /* 0xEC: minion spawn cooldown timer */
    s32 spawn_set_a_f0;                                            /* 0xF0: render set for minion type 0xF1 */
    s32 spawn_set_b_f4;                                            /* 0xF4: render set for minion type 0xF0 */
    s32 active_anchor_idx_f8;                                      /* 0xF8: active arena anchor index (0..2) */
    SwarmQueenAnchor anchors_fc[SWARM_QUEEN_ANCHOR_COUNT];         /* 0xFC: 3 arena anchor points */
    s32 anchor_node_count_12c;                                     /* 0x12C: scene anchor node count */
    SwarmQueenActor *anchor_nodes_130[SWARM_QUEEN_ANCHOR_COUNT];   /* 0x130: scene anchor node pointers */
    s32 spawn_cycle_idx_13c;                                       /* 0x13C: cyclic spawn index */
    Vec3f center_pos_140;                                          /* 0x140: centroid of arena anchors */
    s32 spawn_node_count_14c;                                      /* 0x14C: minion spawn node count */
    SwarmQueenActor *spawn_nodes_150[SWARM_QUEEN_SPAWN_NODE_COUNT]; /* 0x150: minion spawn node pointers */
    s32 aux_node_count_15c;                                        /* 0x15C: auxiliary actor node count */
    SwarmQueenActor *aux_nodes_160[SWARM_QUEEN_AUX_NODE_COUNT];    /* 0x160: auxiliary actor pointers */
    SwarmQueenPartSlot parts_170[SWARM_QUEEN_PART_COUNT];          /* 0x170: 11 per-part health and FX slots */
} SwarmQueenBossState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmQueenBossState, phase_08) == 0x08U, "SwarmQueenBossState phase_08 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, sensor_14) == 0x14U, "SwarmQueenBossState sensor_14 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, idle_trigger_flag_9c) == 0x9CU, "SwarmQueenBossState idle_trigger_flag_9c mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, no_target_timer_a0) == 0xA0U, "SwarmQueenBossState no_target_timer_a0 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, hit_count_a4) == 0xA4U, "SwarmQueenBossState hit_count_a4 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, relocate_timer_ac) == 0xACU, "SwarmQueenBossState relocate_timer_ac mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, lookahead_anchor_dist_b4) == 0xB4U, "SwarmQueenBossState lookahead_anchor_dist_b4 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, anchor_dist_b8) == 0xB8U, "SwarmQueenBossState anchor_dist_b8 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, target_dist_bc) == 0xBCU, "SwarmQueenBossState target_dist_bc mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, actor_pos_c0) == 0xC0U, "SwarmQueenBossState actor_pos_c0 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, core_max_health_dc) == 0xDCU, "SwarmQueenBossState core_max_health_dc mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, active_minion_count_e0) == 0xE0U, "SwarmQueenBossState active_minion_count_e0 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, active_anchor_idx_f8) == 0xF8U, "SwarmQueenBossState active_anchor_idx_f8 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, anchors_fc) == 0xFCU, "SwarmQueenBossState anchors_fc mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, aux_nodes_160) == 0x160U, "SwarmQueenBossState aux_nodes_160 mismatch");
STATIC_ASSERT(offsetof(SwarmQueenBossState, parts_170) == 0x170U, "SwarmQueenBossState parts_170 mismatch");
#endif

#endif /* AI_SWARM_AI_PART04_H */
