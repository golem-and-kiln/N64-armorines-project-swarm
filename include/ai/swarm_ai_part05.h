#ifndef AI_SWARM_AI_PART05_H
#define AI_SWARM_AI_PART05_H

#include "common.h"
#include "types/swarm_structs.h"

/* Boss encounter part counts, slot sizes, and minion spawn limits. */
#define SWARM_AI_BOSS_PART_COUNT            11U
#define SWARM_AI_PART_FX_BYTES              0x64U
#define SWARM_AI_LIGHT_SLOT_BYTES           0x18U
#define SWARM_AI_LIGHT_SLOT_COUNT           2U
#define SWARM_AI_MAX_MINION_SPAWNS          6
#define SWARM_AI_MAX_ACTIVE_MINIONS         3
#define SWARM_AI_MINION_WAVE_COUNT          3

/* Boss encounter phases handled by SwarmAi_Dispatch_0059. */
#define SWARM_AI_BOSS_PHASE_0               0
#define SWARM_AI_BOSS_PHASE_1               1
#define SWARM_AI_BOSS_PHASE_2               2
#define SWARM_AI_BOSS_PHASE_3               3
#define SWARM_AI_BOSS_PHASE_4               4
#define SWARM_AI_BOSS_PHASE_5               5

/* Boss AI flags, event IDs, animation/state IDs, and cutscene IDs. */
#define SWARM_AI_STATE_FLAG_20              0x00000020U
#define SWARM_AI_PART_MASK_BIT_200          0x00000200U
#define SWARM_AI_EVT_02                     0x02U
#define SWARM_AI_EVT_0D                     0x0DU
#define SWARM_AI_EVT_0F                     0x0FU
#define SWARM_AI_STATE_ID_0D                0x0D
#define SWARM_AI_ANIM_ID_5653               0x5653
#define SWARM_AI_ANIM_EXCLUDE_NONE          (-1)
#define SWARM_AI_STATE_0067_VAL_2           2
#define SWARM_AI_CINEMA_ID_9F               0x9F
#define SWARM_AI_ACTOR_STATE_ID_1004        0x1004
#define SWARM_AI_ACTOR_STATE_ARG_2          2

/* Boss timer and animation threshold floating-point constants. */
#define SWARM_AI_PHASE_TIMER_LONG_F         225.0f
#define SWARM_AI_PHASE_TIMER_SHORT_F        75.0f
#define SWARM_AI_MINION_SPAWN_COOLDOWN_F    30.0f
#define SWARM_AI_ANIM_TRIGGER_FRAME_F       177.0f

/* Cinema allocation, spline, and cooked table layout constants. */
#define SWARM_CINEMA_ALLOC_FLAGS            0x13
#define SWARM_CINEMA_WORK_HEADER_SIZE       0x10
#define SWARM_CINEMA_TABLE_HEADER_TOP       0x18
#define SWARM_CINEMA_SHOT_OVERHEAD          0x30
#define SWARM_CINEMA_TRACK_HEADER_SIZE      0x08
#define SWARM_CINEMA_SHOT_FLAGS_SIZE        0x08
#define SWARM_CINEMA_TOP_ENTRY_COUNT        4
#define SWARM_CINEMA_SHOT_ENTRY_COUNT       3
#define SWARM_CINEMA_KEYFRAME_STRIDE        0x24
#define SWARM_CINEMA_SPLINE_RHS_SCALE_F     6.0f
#define SWARM_CINEMA_SINGULAR_FALLBACK_F    1.0f
#define SWARM_CINEMA_HALF_PI_D              1.5707963267948966

/* Top-level cinema offset table entry indices. */
#define SWARM_CINEMA_TABLE_SHOTS            0
#define SWARM_CINEMA_TABLE_TIMELINE         1
#define SWARM_CINEMA_TABLE_EVENTS           2
#define SWARM_CINEMA_TABLE_FOV              3

/* Raw (uncooked) per-shot offset table entry indices processed by SwarmAi_Update_0067. */
#define SWARM_CINEMA_RAW_EYE_POS            0
#define SWARM_CINEMA_RAW_EYE_TIME           1
#define SWARM_CINEMA_RAW_TARGET_POS         2
#define SWARM_CINEMA_RAW_TARGET_TIME        3
#define SWARM_CINEMA_RAW_SHOT_FLAGS         4

/* Cooked per-shot camera channel index. */
#define SWARM_CINEMA_CHANNEL_EYE            0

/* Cinema directory flags and restore threshold used in SwarmAi_Update_0068. */
#define SWARM_CINEMA_ANCHOR_ACTOR_FLAG      0x00000001U
#define SWARM_CINEMA_ANCHOR_PLAYER_FLAG     0x00000002U
#define SWARM_CINEMA_DIR_FLAG_08            0x00000008U
#define SWARM_CINEMA_RESTORE_ID_LIMIT       3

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

/* Frame timing block overlaid on kCameraTable_0008. */
typedef struct SwarmAiCameraTiming {
    u32 header_word_00; /* TODO: verify timing header word at 0x00 */
    f32 frame_delta;    /* 0x04: per-frame elapsed time step */
} SwarmAiCameraTiming;

STATIC_ASSERT(offsetof(SwarmAiCameraTiming, frame_delta) == 0x04U, "SwarmAiCameraTiming frame_delta mismatch");

/* Per-frame lighting slot stored inline on SwarmAiActor at offset 0x120. */
typedef struct SwarmAiLightSlot {
    u8 data_00[SWARM_AI_LIGHT_SLOT_BYTES]; /* TODO: identify light slot fields */
} SwarmAiLightSlot;

STATIC_ASSERT(sizeof(SwarmAiLightSlot) == 0x18U, "SwarmAiLightSlot size mismatch");

/* Per-part health and hit-flash blend state block (stride 0x68). */
typedef struct SwarmAiPartSlot {
    s32 health_00;                          /* 0x00: current part health (fixed-point << 8) */
    u8 fx_state_04[SWARM_AI_PART_FX_BYTES]; /* 0x04: screen-blend FX state passed to RenderFx_* */
} SwarmAiPartSlot;

STATIC_ASSERT(sizeof(SwarmAiPartSlot) == 0x68U, "SwarmAiPartSlot size mismatch");
STATIC_ASSERT(offsetof(SwarmAiPartSlot, fx_state_04) == 0x04U, "SwarmAiPartSlot fx_state_04 mismatch");

/* Mesh render descriptor passed to SwarmAi_Update_0064. */
typedef struct SwarmAiRenderDesc {
    u32 reserved_00[3];      /* TODO: verify render descriptor words 0x00-0x0B */
    void *model_handle_0c;   /* 0x0C: model handle passed to CoreCtx_Update_0004 */
    u32 reserved_10[2];      /* TODO: verify render descriptor words 0x10-0x17 */
    s32 group_idx_18;        /* 0x18: active mesh part group index */
    s32 shadow_group_idx_1c; /* 0x1C: paired shadow/secondary part group index */
} SwarmAiRenderDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmAiRenderDesc, model_handle_0c) == 0x0CU, "SwarmAiRenderDesc model_handle_0c mismatch");
STATIC_ASSERT(offsetof(SwarmAiRenderDesc, group_idx_18) == 0x18U, "SwarmAiRenderDesc group_idx_18 mismatch");
STATIC_ASSERT(offsetof(SwarmAiRenderDesc, shadow_group_idx_1c) == 0x1CU, "SwarmAiRenderDesc shadow_group_idx_1c mismatch");
#endif

/* Actor AI state controller block (embedded at SwarmAiActor offset 0x150). */
typedef struct SwarmAiState {
    u32 state_flags_00;    /* 0x00: AI state flag bits (bit 0x20 marks defeated/inactive) */
    u8 reserved_04[0x08U]; /* TODO: verify AI state fields 0x04-0x0B */
    u32 part_mask_0c;      /* 0x0C: active render part bitmask (actor offset 0x15C) */
    u8 byte_10;            /* TODO: verify AI state byte at 0x10 */
    s8 anim_state_11;      /* 0x11: animation state byte (actor offset 0x161) */
    u8 reserved_12[0x22U]; /* TODO: verify AI state fields 0x12-0x33 */
    s8 state_id_34;        /* 0x34: current AI state machine ID */
    u8 reserved_35[0x9AU]; /* TODO: verify AI state fields 0x35-0xCE */
    s8 phase_ready_cf;     /* 0xCF: non-zero when phase transition is ready */
    u8 reserved_d0[0x30U]; /* TODO: verify AI state fields 0xD0-0xFF */
    s32 slot_100;          /* 0x100: cleared by SwarmAi_Update_0063 when command check succeeds */
    s32 slot_104;          /* TODO: verify AI state word at 0x104 */
    s32 timer_108;         /* 0x108: cleared by SwarmAi_Update_0060 on boss defeat */
} SwarmAiState;

STATIC_ASSERT(offsetof(SwarmAiState, part_mask_0c) == 0x0CU, "SwarmAiState part_mask_0c mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, anim_state_11) == 0x11U, "SwarmAiState anim_state_11 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, state_id_34) == 0x34U, "SwarmAiState state_id_34 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, phase_ready_cf) == 0xCFU, "SwarmAiState phase_ready_cf mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, slot_100) == 0x100U, "SwarmAiState slot_100 mismatch");
STATIC_ASSERT(offsetof(SwarmAiState, timer_108) == 0x108U, "SwarmAiState timer_108 mismatch");

/* AI-controlled boss actor instance accessed by swarm_ai_part05 callbacks. */
typedef struct SwarmAiActor {
    u32 header_word_00;                                           /* TODO: verify actor header word at 0x00 */
    Vec3f pos;                                                    /* 0x04: world-space actor position */
    u8 reserved_10[0x94U];                                        /* TODO: verify actor fields 0x10-0xA3 */
    s32 mtx_addr_a4;                                              /* 0xA4: current transform matrix address/handle */
    u8 reserved_a8[0x3CU];                                        /* TODO: verify actor fields 0xA8-0xE3 */
    f32 anim_frame_e4;                                            /* 0xE4: current animation playback frame */
    s16 anim_slot_e8;                                             /* 0xE8: active animation slot ID */
    u16 reserved_ea;                                              /* TODO: verify actor halfword at 0xEA */
    u8 reserved_ec[0x34U];                                        /* TODO: verify actor fields 0xEC-0x11F */
    SwarmAiLightSlot frame_lights_120[SWARM_AI_LIGHT_SLOT_COUNT]; /* 0x120: double-buffered lighting slots */
    SwarmAiState ai_state_150;                                    /* 0x150: embedded AI state block */
} SwarmAiActor;

STATIC_ASSERT(offsetof(SwarmAiActor, pos) == 0x04U, "SwarmAiActor pos mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, mtx_addr_a4) == 0xA4U, "SwarmAiActor mtx_addr_a4 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, anim_frame_e4) == 0xE4U, "SwarmAiActor anim_frame_e4 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, anim_slot_e8) == 0xE8U, "SwarmAiActor anim_slot_e8 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, frame_lights_120) == 0x120U, "SwarmAiActor frame_lights_120 mismatch");
STATIC_ASSERT(offsetof(SwarmAiActor, ai_state_150) == 0x150U, "SwarmAiActor ai_state_150 mismatch");

/* Secondary boss encounter state overlaid on gAiState_0062. */
typedef struct SwarmAiBossState {
    SwarmAiActor *owner_00;                             /* 0x00: boss actor instance */
    SwarmAiState *ai_state_04;                          /* 0x04: boss AI state controller */
    s32 phase_08;                                       /* 0x08: encounter phase (0..5) */
    u32 reserved_0c[36];                                /* TODO: verify boss state words 0x0C-0x9B */
    s32 state_word_9c;                                  /* 0x9C: selects long (225.0f) vs short (75.0f) timer */
    s32 state_word_a0;                                  /* TODO: verify boss state word at 0xA0 */
    s32 hit_count_a4;                                   /* 0xA4: consecutive hit counter */
    f32 phase_timer_a8;                                 /* 0xA8: phase duration countdown timer */
    u32 reserved_ac[13];                                /* TODO: verify boss state words 0xAC-0xDF */
    s32 active_minion_count_e0;                         /* 0xE0: active spawned minion count */
    s32 spawned_minion_total_e4;                        /* 0xE4: total minions spawned */
    s32 spawn_slot_counter_e8;                          /* 0xE8: output slot counter */
    f32 spawn_timer_ec;                                 /* 0xEC: minion spawn cooldown timer */
    s32 spawn_set_a_f0;                                 /* 0xF0: render set for minion type 0xF1 */
    s32 spawn_set_b_f4;                                 /* 0xF4: render set for minion type 0xF0 */
    s32 active_anchor_idx_f8;                           /* 0xF8: currently selected anchor index (0..2) */
    u8 reserved_fc[0x74U];                              /* TODO: verify boss state fields 0xFC-0x16F */
    SwarmAiPartSlot parts_170[SWARM_AI_BOSS_PART_COUNT]; /* 0x170: 11 per-part health and FX slots */
} SwarmAiBossState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmAiBossState, phase_08) == 0x08U, "SwarmAiBossState phase_08 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, state_word_9c) == 0x9CU, "SwarmAiBossState state_word_9c mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, phase_timer_a8) == 0xA8U, "SwarmAiBossState phase_timer_a8 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, active_minion_count_e0) == 0xE0U, "SwarmAiBossState active_minion_count_e0 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, spawned_minion_total_e4) == 0xE4U, "SwarmAiBossState spawned_minion_total_e4 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, spawn_timer_ec) == 0xECU, "SwarmAiBossState spawn_timer_ec mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, active_anchor_idx_f8) == 0xF8U, "SwarmAiBossState active_anchor_idx_f8 mismatch");
STATIC_ASSERT(offsetof(SwarmAiBossState, parts_170) == 0x170U, "SwarmAiBossState parts_170 mismatch");
#endif

/* Opaque byte handle wrapper for typed integer-to-pointer conversions. */
typedef struct SwarmCinemaOpaqueHandle {
    u8 byte;
} SwarmCinemaOpaqueHandle;

/* Typed float array view used to avoid primitive pointer casts in spline solver. */
typedef struct SwarmSplineFloatArray {
    f32 values[1];
} SwarmSplineFloatArray;

/* 16-byte aligned scratch float buffer allocated for cinema spline solves. */
typedef struct SwarmCinemaWorkBlock {
    void *alloc_handle; /* 0x00: allocator handle passed to Boot_Update_0016 */
    u32 reserved_04[3]; /* 0x04-0x0F: alignment words before payload */
    f32 values[1];      /* 0x10: scratch float array */
} SwarmCinemaWorkBlock;

/* Allocator handle returned by Boot_Update_0012 for SwarmCinemaWorkBlock. */
typedef struct SwarmCinemaWorkHandle {
    SwarmCinemaWorkBlock *block;
} SwarmCinemaWorkHandle;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmCinemaWorkBlock, values) == 0x10U, "SwarmCinemaWorkBlock values mismatch");
#endif

/* Cooked camera spline keyframe (0x24-byte stride) built by SwarmAi_Update_0066. */
typedef struct SwarmCinemaKeyframe {
    Vec3f pos;            /* 0x00: world-space keyframe position */
    Vec3f second_deriv;   /* 0x0C: natural cubic spline 2nd derivatives of pos(s) */
    f32 arc_length;       /* 0x18: cumulative chordal arc-length parameter s */
    f32 time;             /* 0x1C: keyframe timestamp t within the shot */
    f32 arc_second_deriv; /* 0x20: natural cubic spline 2nd derivative of s(t) */
} SwarmCinemaKeyframe;

STATIC_ASSERT(sizeof(SwarmCinemaKeyframe) == 0x24U, "SwarmCinemaKeyframe size mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaKeyframe, second_deriv) == 0x0CU, "SwarmCinemaKeyframe second_deriv mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaKeyframe, arc_length) == 0x18U, "SwarmCinemaKeyframe arc_length mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaKeyframe, time) == 0x1CU, "SwarmCinemaKeyframe time mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaKeyframe, arc_second_deriv) == 0x20U, "SwarmCinemaKeyframe arc_second_deriv mismatch");

/* Cooked camera spline track containing keyframe stride, count, and inline keyframes. */
typedef struct SwarmCinemaTrack {
    s32 stride_00;                   /* 0x00: keyframe byte stride (0x24) */
    s32 keyframe_count;              /* 0x04: number of keyframes in keyframes[] */
    SwarmCinemaKeyframe keyframes[1]; /* 0x08: inline keyframe array */
} SwarmCinemaTrack;

STATIC_ASSERT(offsetof(SwarmCinemaTrack, keyframe_count) == 0x04U, "SwarmCinemaTrack keyframe_count mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaTrack, keyframes) == 0x08U, "SwarmCinemaTrack keyframes mismatch");

/* Uncooked Vec3f control-point table read by SwarmAi_Update_0067. */
typedef struct SwarmCinemaRawVec3Table {
    u32 header_word_00; /* TODO: verify raw Vec3f table header word at 0x00 */
    s32 count;          /* 0x04: number of Vec3f samples */
    Vec3f values[1];    /* 0x08: inline Vec3f sample array */
} SwarmCinemaRawVec3Table;

STATIC_ASSERT(offsetof(SwarmCinemaRawVec3Table, count) == 0x04U, "SwarmCinemaRawVec3Table count mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaRawVec3Table, values) == 0x08U, "SwarmCinemaRawVec3Table values mismatch");

/* Uncooked float timestamp table read by SwarmAi_Update_0067. */
typedef struct SwarmCinemaRawFloatTable {
    u32 header_word_00; /* TODO: verify raw float table header word at 0x00 */
    s32 count;          /* 0x04: number of float timestamps */
    f32 values[1];      /* 0x08: inline float array */
} SwarmCinemaRawFloatTable;

STATIC_ASSERT(offsetof(SwarmCinemaRawFloatTable, count) == 0x04U, "SwarmCinemaRawFloatTable count mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaRawFloatTable, values) == 0x08U, "SwarmCinemaRawFloatTable values mismatch");

/* Cache handle owning a top-level cinema offset table. */
typedef struct SwarmCinemaCacheHandle {
    SwarmOffsetTable *root_table; /* 0x00: pointer to cinema offset table payload */
} SwarmCinemaCacheHandle;

/* Loader callback entry slot holding a pointer to the loaded cache handle. */
typedef struct SwarmCinemaAssetSlot {
    SwarmCinemaCacheHandle *handle; /* 0x00: current cache handle */
} SwarmCinemaAssetSlot;

/* Screen fade/tint timeline keyframe (0x14-byte stride) in track table entry 1. */
typedef struct SwarmCinemaFadeKey {
    Vec3f color; /* 0x00: RGB fade/tint vector */
    f32 weight;  /* 0x0C: fade weight */
    f32 time;    /* 0x10: keyframe timestamp */
} SwarmCinemaFadeKey;

STATIC_ASSERT(sizeof(SwarmCinemaFadeKey) == 0x14U, "SwarmCinemaFadeKey size mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaFadeKey, time) == 0x10U, "SwarmCinemaFadeKey time mismatch");

/* Screen fade/tint keyframe table returned by SwarmAi_Update_0092. */
typedef struct SwarmCinemaFadeTable {
    u32 header_word_00;        /* TODO: verify fade table header word at 0x00 */
    s32 count;                 /* 0x04: number of fade keyframes */
    SwarmCinemaFadeKey keys[1]; /* 0x08: inline fade keyframes */
} SwarmCinemaFadeTable;

STATIC_ASSERT(offsetof(SwarmCinemaFadeTable, count) == 0x04U, "SwarmCinemaFadeTable count mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaFadeTable, keys) == 0x08U, "SwarmCinemaFadeTable keys mismatch");

/* Cinema directory entry (0x4C-byte stride) copied into SwarmCinemaConfig at 0x68. */
typedef struct SwarmCinemaDirEntry {
    s32 level_id;       /* 0x00: destination level ID */
    u32 slot_04;        /* TODO: verify cinema directory word at 0x04 */
    s32 cinema_id;      /* 0x08: cinema ID (config offset 0x70) */
    u32 flags_0c;       /* 0x0C: anchor and behavior flags (config offset 0x74) */
    u32 reserved_10[2]; /* TODO: verify cinema directory words 0x10-0x17 */
    char name[0x34];    /* 0x18: null-terminated cinema name */
} SwarmCinemaDirEntry;

STATIC_ASSERT(sizeof(SwarmCinemaDirEntry) == 0x4CU, "SwarmCinemaDirEntry size mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaDirEntry, cinema_id) == 0x08U, "SwarmCinemaDirEntry cinema_id mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaDirEntry, flags_0c) == 0x0CU, "SwarmCinemaDirEntry flags_0c mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaDirEntry, name) == 0x18U, "SwarmCinemaDirEntry name mismatch");

/* Loaded cinema directory buffer containing an 8-byte header followed by entries. */
typedef struct SwarmCinemaDirectory {
    u32 header_words[2];            /* TODO: verify directory header words */
    SwarmCinemaDirEntry entries[1]; /* 0x08: directory entry array */
} SwarmCinemaDirectory;

STATIC_ASSERT(offsetof(SwarmCinemaDirectory, entries) == 0x08U, "SwarmCinemaDirectory entries mismatch");

/* Cache handle returned by Boot_Update_0003 for the cinema directory block. */
typedef struct SwarmCinemaDirHandle {
    SwarmCinemaDirectory *directory; /* 0x00: directory payload pointer */
} SwarmCinemaDirHandle;

/* Actor view exposing position and yaw used as a cinema camera anchor. */
typedef struct SwarmCinemaAnchorActor {
    u32 header_word_00;  /* TODO: verify actor header word at 0x00 */
    Vec3f pos;           /* 0x04: world-space actor position */
    u32 reserved_10[19]; /* TODO: verify actor fields 0x10-0x5B */
    f32 yaw_5c;          /* 0x5C: actor heading angle in radians */
} SwarmCinemaAnchorActor;

STATIC_ASSERT(offsetof(SwarmCinemaAnchorActor, pos) == 0x04U, "SwarmCinemaAnchorActor pos mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaAnchorActor, yaw_5c) == 0x5CU, "SwarmCinemaAnchorActor yaw_5c mismatch");

/* Global player actor pointer slot overlaid on gAnimState_0048. */
typedef struct SwarmCinemaPlayerSlot {
    const SwarmCinemaAnchorActor *head; /* 0x00: active player actor pointer */
} SwarmCinemaPlayerSlot;

/* Scene registry view exposing cinema ROM offset table and base data pointers. */
typedef struct SwarmCinemaSceneRegistry {
    u8 reserved_00[0x24U];                 /* TODO: verify scene registry fields 0x00-0x23 */
    void *cinema_base_data_24;             /* 0x24: cinema ROM base data pointer */
    u8 reserved_28[0x38U];                 /* TODO: verify scene registry fields 0x28-0x5F */
    const SwarmOffsetTable *cinema_table_60; /* 0x60: cinema ROM offset table */
} SwarmCinemaSceneRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmCinemaSceneRegistry, cinema_base_data_24) == 0x24U, "SwarmCinemaSceneRegistry cinema_base_data_24 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaSceneRegistry, cinema_table_60) == 0x60U, "SwarmCinemaSceneRegistry cinema_table_60 mismatch");
#endif

/* Cinema playback controller state overlaid on gEngineConfig. */
typedef struct SwarmCinemaConfig {
    SwarmCinemaCacheHandle *alloc_block;           /* 0x00: active cinema cache handle */
    SwarmOffsetTable *track_table;                 /* 0x04: top-level cooked cinema offset table */
    u32 slot_08;                                   /* TODO: verify config word at 0x08 */
    s32 slot_0c;                                   /* 0x0C: transferred from queued_word_fc when pending */
    s32 slot_10;                                   /* 0x10: transferred from queued_word_100 when pending */
    u32 slot_14;                                   /* TODO: verify config word at 0x14 */
    const SwarmCinemaAnchorActor *anchor_actor_18; /* 0x18: optional actor anchor for relative cinema */
    f32 current_time;                              /* 0x1C: current cinema playback timestamp */
    f32 prev_time_20;                              /* 0x20: previous cinema playback timestamp */
    f32 target_time_24;                            /* 0x24: target cinema playback timestamp */
    f32 timeline_min_28;                           /* 0x28: minimum timestamp across shots and fade keys */
    f32 timeline_max_2c;                           /* 0x2C: maximum timestamp across shots and fade keys */
    f32 range_min;                                 /* 0x30: minimum active camera playback time */
    f32 range_max;                                 /* 0x34: maximum active camera playback time */
    u32 active_mode;                               /* 0x38: non-zero while a cinema is active */
    u32 slot_3c;                                   /* TODO: verify config word at 0x3C */
    s32 slot_40;                                   /* 0x40: cleared on cinema start */
    s32 slot_44;                                   /* 0x44: cleared on cinema start */
    s32 slot_48;                                   /* 0x48: cleared on cinema start */
    s32 slot_4c;                                   /* 0x4C: cleared when starting a pending cinema */
    s32 events_enabled;                            /* 0x50: timed event dispatch flag */
    s32 state_54;                                  /* 0x54: queued-transition active state */
    s32 cinema_pending;                            /* 0x58: non-zero when a queued cinema transition was armed */
    u32 reserved_5c[3];                            /* TODO: verify config words 0x5C-0x67 */
    SwarmCinemaDirEntry dir_entry_68;              /* 0x68: active cinema directory entry (0x4C bytes) */
    s32 end_trigger_armed;                         /* 0xB4: cinema end trigger flag */
    s32 flag_b8;                                   /* 0xB8: masked dir_entry_68.flags_0c & 0x08 when pending */
    u32 reserved_bc[15];                           /* TODO: verify config words 0xBC-0xF7 */
    s32 pending_cinema_id;                         /* 0xF8: active/restored cinema ID */
    s32 queued_word_fc;                            /* 0xFC: queued word moved to slot_0c when pending */
    s32 queued_word_100;                           /* 0x100: queued word moved to slot_10 when pending */
    u32 slot_104;                                  /* TODO: verify config word at 0x104 */
    Vec3f anchor_origin_108;                       /* 0x108: cached world anchor translation */
    f32 anchor_yaw_114;                            /* 0x114: cached world anchor yaw angle */
} SwarmCinemaConfig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmCinemaConfig, track_table) == 0x04U, "SwarmCinemaConfig track_table mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, slot_0c) == 0x0CU, "SwarmCinemaConfig slot_0c mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, anchor_actor_18) == 0x18U, "SwarmCinemaConfig anchor_actor_18 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, current_time) == 0x1CU, "SwarmCinemaConfig current_time mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, timeline_min_28) == 0x28U, "SwarmCinemaConfig timeline_min_28 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, range_min) == 0x30U, "SwarmCinemaConfig range_min mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, active_mode) == 0x38U, "SwarmCinemaConfig active_mode mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, events_enabled) == 0x50U, "SwarmCinemaConfig events_enabled mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, cinema_pending) == 0x58U, "SwarmCinemaConfig cinema_pending mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, dir_entry_68) == 0x68U, "SwarmCinemaConfig dir_entry_68 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, flag_b8) == 0xB8U, "SwarmCinemaConfig flag_b8 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, pending_cinema_id) == 0xF8U, "SwarmCinemaConfig pending_cinema_id mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, anchor_origin_108) == 0x108U, "SwarmCinemaConfig anchor_origin_108 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, anchor_yaw_114) == 0x114U, "SwarmCinemaConfig anchor_yaw_114 mismatch");
#endif

#endif /* AI_SWARM_AI_PART05_H */
