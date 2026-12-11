#ifndef AI_SWARM_AI_PART03_H
#define AI_SWARM_AI_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

/* Part counts, buffer capacities, and embedded slot sizes. */
#define SWARM_AI_MISSION_PART_COUNT     9U
#define SWARM_AI_BOSS_PART_COUNT        11U
#define SWARM_AI_PART_FX_BYTES          0x64U
#define SWARM_AI_LIGHT_SLOT_BYTES       0x18U
#define SWARM_AI_LIGHT_SLOT_COUNT       2U
#define SWARM_AI_LINKED_ACTOR_CAP       25U
#define SWARM_AI_ANCHOR_COUNT           3
#define SWARM_AI_SPAWN_NODE_COUNT       3
#define SWARM_AI_AUX_NODE_COUNT         4

/* Actor flags, world mode, timer, and health/distance scaling constants. */
#define SWARM_AI_ACTOR_FLAG_10000       0x00010000U
#define SWARM_AI_WORLD_MODE_ALT         0x20
#define SWARM_AI_DEADLINE_OFFSET        0x12C
#define SWARM_AI_HP_SHIFT               8
#define SWARM_AI_HEALTH_PCT_MAX         100
#define SWARM_AI_MAX_DIST_INT           999999999
#define SWARM_AI_INVALID_ID             (-1)

/* Mission state mode values dispatched by SwarmAi_Update_0033. */
#define SWARM_AI_MISSION_MODE_2         2
#define SWARM_AI_MISSION_MODE_4         4

/* WorldEvt_Update_0016 event IDs used across mission and boss callbacks. */
#define SWARM_AI_EVT_0A                 0x0AU
#define SWARM_AI_EVT_0B                 0x0BU
#define SWARM_AI_EVT_0E                 0x0EU
#define SWARM_AI_EVT_12                 0x12U
#define SWARM_AI_EVT_19                 0x19U
#define SWARM_AI_EVT_1A                 0x1AU
#define SWARM_AI_EVT_66                 0x66U

/* Boss encounter phases checked in SwarmAi_Update_0040. */
#define SWARM_AI_BOSS_PHASE_0           0
#define SWARM_AI_BOSS_PHASE_1           1
#define SWARM_AI_BOSS_PHASE_2           2
#define SWARM_AI_BOSS_PHASE_3           3
#define SWARM_AI_BOSS_PHASE_4           4
#define SWARM_AI_BOSS_PHASE_5           5

/* Boss damageable part indices in SwarmAiBossState::parts_170. */
#define SWARM_AI_BOSS_PART_CORE         0U
#define SWARM_AI_BOSS_PART_LIMB_A       1U
#define SWARM_AI_BOSS_PART_LIMB_B       2U
#define SWARM_AI_BOSS_PART_FINAL        9U

/* AI state IDs checked during boss damage reactions. */
#define SWARM_AI_STATE_ID_0A            0x0A
#define SWARM_AI_STATE_ID_0B            0x0B
#define SWARM_AI_STATE_LOCK_A_MIN       0
#define SWARM_AI_STATE_LOCK_A_END       3
#define SWARM_AI_STATE_LOCK_B_MIN       0x0C
#define SWARM_AI_STATE_LOCK_B_END       0x10

/* Render-set IDs, scene node lookup tags, and minion spawn parameters. */
#define SWARM_AI_RSET_SPAWN_A           0x0BB8
#define SWARM_AI_RSET_SPAWN_B           0x0BB9
#define SWARM_AI_NODE_TAG_ANCHOR        0x0654
#define SWARM_AI_NODE_TAG_SPAWN         0x0655
#define SWARM_AI_NODE_TAG_AUX           0x0649
#define SWARM_AI_NODE_GROUP_9           9
#define SWARM_AI_NODE_GROUP_7           7
#define SWARM_AI_MINION_TYPE_F0         0xF0
#define SWARM_AI_MINION_TYPE_F1         0xF1
#define SWARM_AI_SPAWN_ROLL_MOD         300
#define SWARM_AI_SPAWN_ROLL_THRESHOLD   100

/* Floating-point math, health, timer, and scale constants. */
#define SWARM_AI_DIST_UNSET_F           (-1.0f)
#define SWARM_AI_HP_SCALE_DEFAULT_F     1.0f
#define SWARM_AI_HP_SCALE_ALT_F         1.5f
#define SWARM_AI_LIMB_BASE_HP_F         200.0f
#define SWARM_AI_CORE_BASE_HP_F         400.0f
#define SWARM_AI_FINAL_BASE_HP_F        350.0f
#define SWARM_AI_INIT_SPAWN_TIMER_F     150.0f
#define SWARM_AI_ONE_THIRD_F            0.3333333432674408f
#define SWARM_AI_PI_F                   3.1415927410125732f
#define SWARM_AI_MINION_SCALE_F         0.5f

/* Signed 32-bit slot view overlaid on byte-array global buffers. */
typedef struct SwarmAiIntSlot {
    s32 value; /* 0x00: signed 32-bit state word */
} SwarmAiIntSlot;

STATIC_ASSERT(sizeof(SwarmAiIntSlot) == 0x04U, "SwarmAiIntSlot size mismatch");

/* Unsigned 32-bit slot view overlaid on byte-array global buffers. */
typedef struct SwarmAiWordSlot {
    u32 value; /* 0x00: unsigned 32-bit control word */
} SwarmAiWordSlot;

STATIC_ASSERT(sizeof(SwarmAiWordSlot) == 0x04U, "SwarmAiWordSlot size mismatch");

/* Opaque floor collision sector handle returned by WorldGrid_Update_0018. */
typedef struct SwarmAiFloorSector {
    u32 header_word_00; /* TODO: verify sector header layout */
} SwarmAiFloorSector;

/* Opaque pose state handle passed to RenderMesh_Update_0035. */
typedef struct SwarmAiPoseStub {
    u32 header_word_00; /* TODO: verify pose header layout */
} SwarmAiPoseStub;

/* Per-frame lighting slot stored inline on SwarmAiActor at offset 0x120. */
typedef struct SwarmAiLightSlot {
    u8 data_00[SWARM_AI_LIGHT_SLOT_BYTES]; /* TODO: identify light slot fields */
} SwarmAiLightSlot;

STATIC_ASSERT(sizeof(SwarmAiLightSlot) == 0x18U, "SwarmAiLightSlot size mismatch");

/* Scene node reference returned by Anim_Get_0001 carrying a world position. */
typedef struct SwarmAiNodeRef {
    u32 header_word_00; /* TODO: verify node header word at 0x00 */
    Vec3f pos;          /* 0x04: world-space node position */
} SwarmAiNodeRef;

STATIC_ASSERT(offsetof(SwarmAiNodeRef, pos) == 0x04U, "SwarmAiNodeRef pos mismatch");

/* Per-part health and hit-flash blend state block (stride 0x68). */
typedef struct SwarmAiPartSlot {
    s32 health_00;                       /* 0x00: current part health (fixed-point << 8) */
    u8 fx_state_04[SWARM_AI_PART_FX_BYTES]; /* 0x04: screen-blend FX state passed to RenderFx_* */
} SwarmAiPartSlot;

STATIC_ASSERT(sizeof(SwarmAiPartSlot) == 0x68U, "SwarmAiPartSlot size mismatch");
STATIC_ASSERT(offsetof(SwarmAiPartSlot, fx_state_04) == 0x04U, "SwarmAiPartSlot fx_state_04 mismatch");

/* Mesh render descriptor passed to SwarmAi_Update_0037. */
typedef struct SwarmAiRenderDesc {
    u32 reserved_00[3];        /* TODO: verify render descriptor words 0x00-0x0B */
    void *model_handle_0c;     /* 0x0C: model handle passed to CoreCtx_Update_0004 */
    u32 reserved_10[2];        /* TODO: verify render descriptor words 0x10-0x17 */
    s32 group_idx_18;          /* 0x18: active mesh part group index */
    s32 shadow_group_idx_1c;   /* 0x1C: paired shadow/secondary part group index */
} SwarmAiRenderDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmAiRenderDesc, model_handle_0c) == 0x0CU, "SwarmAiRenderDesc model_handle_0c mismatch");
STATIC_ASSERT(offsetof(SwarmAiRenderDesc, group_idx_18) == 0x18U, "SwarmAiRenderDesc group_idx_18 mismatch");
STATIC_ASSERT(offsetof(SwarmAiRenderDesc, shadow_group_idx_1c) == 0x1CU, "SwarmAiRenderDesc shadow_group_idx_1c mismatch");
#endif

/* Collision hit target descriptor referenced by SwarmAiHitInfo::target_10. */
typedef struct SwarmAiHitTarget {
    u8 reserved_00[0x6CU]; /* TODO: verify hit target fields 0x00-0x6B */
    u32 part_mask_6c;      /* 0x6C: bitmask of boss parts struck by this hit */
} SwarmAiHitTarget;

STATIC_ASSERT(offsetof(SwarmAiHitTarget, part_mask_6c) == 0x6CU, "SwarmAiHitTarget part_mask_6c mismatch");

/* Damage callback payload passed as the third parameter to SwarmAi_Update_0040. */
typedef struct SwarmAiHitInfo {
    u32 header_word_00;          /* TODO: verify hit payload header word at 0x00 */
    s32 damage_04;               /* 0x04: incoming damage amount */
    u32 reserved_08[2];          /* TODO: verify hit payload words 0x08-0x0F */
    SwarmAiHitTarget *target_10; /* 0x10: struck part-mask descriptor */
} SwarmAiHitInfo;

STATIC_ASSERT(offsetof(SwarmAiHitInfo, damage_04) == 0x04U, "SwarmAiHitInfo damage_04 mismatch");
STATIC_ASSERT(offsetof(SwarmAiHitInfo, target_10) == 0x10U, "SwarmAiHitInfo target_10 mismatch");

/* Actor AI state controller block (embedded at SwarmAiActor offset 0x150). */
typedef struct SwarmAiState {
    u32 state_flags_00;     /* 0x00: AI state flag bits */
    u8 reserved_04[0x08U];  /* TODO: verify AI state fields 0x04-0x0B */
    u32 part_mask_0c;       /* 0x0C: active render part bitmask (actor offset 0x15C) */
    u8 byte_10;             /* TODO: verify AI state byte at 0x10 */
    s8 anim_state_11;       /* 0x11: animation state byte (actor offset 0x161) */
    u8 reserved_12[0x22U];  /* TODO: verify AI state fields 0x12-0x33 */
    s8 state_id_34;         /* 0x34: current AI state machine ID */
    u8 reserved_35[0x1FU];  /* TODO: verify AI state fields 0x35-0x53 */
    Vec3f home_pos_54;      /* 0x54: home/origin anchor position */
    u8 reserved_60[0x54U];  /* TODO: verify AI state fields 0x60-0xB3 */
    Vec3f target_pos_b4;    /* 0xB4: target/destination anchor position */
    u8 reserved_c0[0x0FU];  /* TODO: verify AI state fields 0xC0-0xCE */
    s8 phase_ready_cf;      /* 0xCF: non-zero when phase transition is ready */
} SwarmAiState;

STATIC_ASSERT(offsetof(SwarmAiState, part_mask_0c) == 0x0CU, "SwarmAiState part_mask_0c mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, anim_state_11) == 0x11U, "SwarmAiState anim_state_11 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, state_id_34) == 0x34U, "SwarmAiState state_id_34 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, home_pos_54) == 0x54U, "SwarmAiState home_pos_54 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, target_pos_b4) == 0xB4U, "SwarmAiState target_pos_b4 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, phase_ready_cf) == 0xCFU, "SwarmAiState phase_ready_cf mismatch");

/* AI-controlled actor instance accessed by swarm_ai_part03 callbacks. */
typedef struct SwarmAiActor {
    u32 header_word_00;                                        /* TODO: verify actor header word at 0x00 */
    Vec3f pos;                                                 /* 0x04: world-space actor position */
    s32 floor_sector_10;                                       /* 0x10: floor sector handle from WorldGrid_Update_0018 */
    u8 reserved_14[0x48U];                                     /* TODO: verify actor fields 0x14-0x5B */
    f32 yaw_5c;                                                /* 0x5C: facing yaw angle in radians */
    u8 reserved_60[0x44U];                                     /* TODO: verify actor fields 0x60-0xA3 */
    s32 mtx_addr_a4;                                           /* 0xA4: current transform matrix address/handle */
    u8 reserved_a8[0x38U];                                     /* TODO: verify actor fields 0xA8-0xDF */
    u32 status_flags_e0;                                       /* 0xE0: actor status flags (bit 0x10000 floor-snap) */
    u8 reserved_e4[0x3CU];                                     /* TODO: verify actor fields 0xE4-0x11F */
    SwarmAiLightSlot frame_lights_120[SWARM_AI_LIGHT_SLOT_COUNT]; /* 0x120: double-buffered lighting slots */
    SwarmAiState ai_state_150;                                 /* 0x150: embedded AI state block */
} SwarmAiActor;

STATIC_ASSERT(offsetof(SwarmAiActor, pos) == 0x04U, "SwarmAiActor pos mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, floor_sector_10) == 0x10U, "SwarmAiActor floor_sector_10 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, yaw_5c) == 0x5CU, "SwarmAiActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, mtx_addr_a4) == 0xA4U, "SwarmAiActor mtx_addr_a4 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, status_flags_e0) == 0xE0U, "SwarmAiActor status_flags_e0 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, frame_lights_120) == 0x120U, "SwarmAiActor frame_lights_120 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, ai_state_150) == 0x150U, "SwarmAiActor ai_state_150 mismatch");

/* Mission boss controller overlaid on gMissionState_0727. */
typedef struct SwarmAiMissionBossState {
    SwarmAiActor *owner_00;                                        /* 0x00: boss actor instance */
    u8 reserved_04[0x38U];                                         /* TODO: verify mission boss fields 0x04-0x3B */
    SwarmAiPartSlot parts_3c[SWARM_AI_MISSION_PART_COUNT];         /* 0x3C: 9 per-part FX/health slots */
    u8 reserved_3e4[0xA4U];                                        /* TODO: verify mission boss fields 0x3E4-0x487 */
    s32 timer_deadline_488;                                        /* 0x488: frame counter + 300 deadline */
    u8 reserved_48c[0x10U];                                        /* TODO: verify mission boss fields 0x48C-0x49B */
    SwarmAiActor *linked_actors_49c[SWARM_AI_LINKED_ACTOR_CAP];    /* 0x49C: linked actors notified on event 0x66 */
    s32 linked_actor_count_500;                                    /* 0x500: count of active entries in linked_actors_49c */
    s32 state_mode_504;                                            /* 0x504: transition mode selector (2, 4, or default) */
} SwarmAiMissionBossState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmAiMissionBossState, parts_3c) == 0x3CU, "SwarmAiMissionBossState parts_3c mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionBossState, timer_deadline_488) == 0x488U, "SwarmAiMissionBossState timer_deadline_488 mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionBossState, linked_actors_49c) == 0x49CU, "SwarmAiMissionBossState linked_actors_49c mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionBossState, linked_actor_count_500) == 0x500U, "SwarmAiMissionBossState linked_actor_count_500 mismatch");
STATIC_ASSERT(offsetof(SwarmAiMissionBossState, state_mode_504) == 0x504U, "SwarmAiMissionBossState state_mode_504 mismatch");
#endif

/* Boss anchor position and cached distance to target (stride 0x10). */
typedef struct SwarmAiBossAnchor {
    Vec3f pos;     /* 0x00: anchor world position */
    f32 dist_0c;   /* 0x0C: cached distance to target (-1.0f when unset) */
} SwarmAiBossAnchor;

STATIC_ASSERT(sizeof(SwarmAiBossAnchor) == 0x10U, "SwarmAiBossAnchor size mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossAnchor, dist_0c) == 0x0CU, "SwarmAiBossAnchor dist_0c mismatch");

/* Secondary boss encounter state overlaid on gAiState_0062. */
typedef struct SwarmAiBossState {
    SwarmAiActor *owner_00;                                        /* 0x00: boss actor instance */
    SwarmAiState *ai_state_04;                                     /* 0x04: boss AI state controller */
    s32 phase_08;                                                  /* 0x08: encounter phase (0..5) */
    s32 left_limb_alive_0c;                                        /* 0x0C: 1 while part 1 is intact */
    s32 right_limb_alive_10;                                       /* 0x10: 1 while part 2 is intact */
    u32 reserved_14;                                               /* TODO: verify boss state word at 0x14 */
    s32 hit_counter_reset_flag_18;                                 /* 0x18: non-zero resets hit_count_a4 on hit */
    u32 reserved_1c[32];                                           /* TODO: verify boss state words 0x1C-0x9B */
    s32 state_word_9c;                                             /* TODO: verify boss state word at 0x9C */
    s32 state_word_a0;                                             /* TODO: verify boss state word at 0xA0 */
    s32 hit_count_a4;                                              /* 0xA4: consecutive hit counter */
    u32 reserved_a8[10];                                           /* TODO: verify boss state words 0xA8-0xCF */
    s32 cur_health_d0;                                             /* 0xD0: sum of all 11 parts' current health */
    s32 max_health_d4;                                             /* 0xD4: sum of all 11 parts' initial health */
    s32 limb_max_health_d8;                                        /* 0xD8: initial health for parts 1 and 2 */
    s32 core_max_health_dc;                                        /* 0xDC: initial health for part 0 */
    s32 active_minion_count_e0;                                    /* 0xE0: active spawned minion count */
    s32 spawned_minion_total_e4;                                   /* 0xE4: total minions spawned */
    s32 spawn_slot_counter_e8;                                     /* 0xE8: output slot counter passed to Anim_Update_0045 */
    f32 spawn_timer_ec;                                            /* 0xEC: minion spawn cooldown timer */
    s32 spawn_set_a_f0;                                            /* 0xF0: render set for minion type 0xF1 */
    s32 spawn_set_b_f4;                                            /* 0xF4: render set for minion type 0xF0 */
    s32 active_anchor_idx_f8;                                      /* 0xF8: currently selected anchor index (0..2) */
    SwarmAiBossAnchor anchors_fc[SWARM_AI_ANCHOR_COUNT];           /* 0xFC: 3 arena anchor points and distances */
    s32 anchor_node_count_12c;                                     /* 0x12C: anchor node count returned by Anim_Get_0001 */
    SwarmAiNodeRef *anchor_nodes_130[SWARM_AI_ANCHOR_COUNT];       /* 0x130: 3 scene anchor node pointers */
    s32 spawn_cycle_idx_13c;                                       /* 0x13C: cyclic spawn counter (0..2) */
    Vec3f center_pos_140;                                          /* 0x140: centroid of the 3 anchor positions */
    s32 spawn_node_count_14c;                                      /* 0x14C: spawn node count returned by Anim_Get_0001 */
    SwarmAiNodeRef *spawn_nodes_150[SWARM_AI_SPAWN_NODE_COUNT];    /* 0x150: 3 minion spawn node pointers */
    s32 aux_node_count_15c;                                        /* 0x15C: auxiliary node count returned by Anim_Get_0001 */
    SwarmAiNodeRef *aux_nodes_160[SWARM_AI_AUX_NODE_COUNT];        /* 0x160: 4 auxiliary scene node pointers */
    SwarmAiPartSlot parts_170[SWARM_AI_BOSS_PART_COUNT];           /* 0x170: 11 per-part health and FX slots */
} SwarmAiBossState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmAiBossState, phase_08) == 0x08U, "SwarmAiBossState phase_08 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, hit_counter_reset_flag_18) == 0x18U, "SwarmAiBossState hit_counter_reset_flag_18 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, hit_count_a4) == 0xA4U, "SwarmAiBossState hit_count_a4 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, cur_health_d0) == 0xD0U, "SwarmAiBossState cur_health_d0 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, active_anchor_idx_f8) == 0xF8U, "SwarmAiBossState active_anchor_idx_f8 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, anchors_fc) == 0xFCU, "SwarmAiBossState anchors_fc mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, anchor_nodes_130) == 0x130U, "SwarmAiBossState anchor_nodes_130 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, center_pos_140) == 0x140U, "SwarmAiBossState center_pos_140 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, spawn_nodes_150) == 0x150U, "SwarmAiBossState spawn_nodes_150 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, aux_nodes_160) == 0x160U, "SwarmAiBossState aux_nodes_160 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, parts_170) == 0x170U, "SwarmAiBossState parts_170 mismatch");
#endif

#endif /* AI_SWARM_AI_PART03_H */
