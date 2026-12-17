#ifndef WORLD_PLATFORM_SWEEP_RIDING_H
#define WORLD_PLATFORM_SWEEP_RIDING_H

#include "common.h"
#include "types/swarm_structs.h"

#define WORLD_EVT_ACTOR_KIND_PLAYER      1U
#define WORLD_EVT_ACTOR_ORIENT_MASK      0x00300000U
#define WORLD_EVT_ACTOR_FLAG_PERSIST_CF  0x08000000U

#define WORLD_EVT_DESC_KIND_ENEMY_A      1
#define WORLD_EVT_DESC_KIND_PLATFORM     2
#define WORLD_EVT_DESC_KIND_ENEMY_B      4
#define WORLD_EVT_DESC_KIND_PROP_A       7
#define WORLD_EVT_DESC_KIND_PROP_B       13
#define WORLD_EVT_DESC_FLAG_SNAP_HOME_Y  0x00000004U

#define WORLD_EVT_SHAPE_FLOOR_PLANE      0U
#define WORLD_EVT_SHAPE_CYLINDER         1U
#define WORLD_EVT_SHAPE_ORIENTED_BOX     2U
#define WORLD_EVT_SHAPE_FLAG_FLOOR_CLAMP 0x00000001U

#define WORLD_EVT_PLATFORM_FLAG_STEPPED        0x00010000U
#define WORLD_EVT_PLATFORM_FLAG_PLAYER_STEPPED 0x00020000U

#define WORLD_EVT_POSE_FLAG_GROUND_MASK   0x00000080U
#define WORLD_EVT_POSE_FLAG_ON_PLATFORM   0x00040000U
#define WORLD_EVT_POSE_FLAG_ON_OTHER      0x00080000U
#define WORLD_EVT_POSE_FLAG_RIDE_MASK     0x000C0000U

#define WORLD_EVT_STATE_INIT_FLAGS        0x00000040U
#define WORLD_EVT_STATE_CLEAR_BIT0        0x00000001U
#define WORLD_EVT_ACTOR_STATE_SIZE        0x154
#define WORLD_EVT_HEALTH_SHIFT            8
#define WORLD_EVT_HARD_MODE_ID            0x20U

#define WORLD_EVT_RESP_SLIDE              2

#define WORLD_EVT_PLANE_HALF_EXTENT       10240.0f
#define WORLD_EVT_PLANE_SURFACE_EPSILON   0.0010000000474974513f
#define WORLD_EVT_HALF_SCALE              0.5f
#define WORLD_EVT_LIFT_SNAP_OFFSET        0.40959998965263367f
#define WORLD_EVT_DEFAULT_STAT_A          100.0f
#define WORLD_EVT_DEFAULT_STAT_B          128.0f
#define WORLD_EVT_HARD_MODE_HEALTH_SCALE  1.5
#define WORLD_EVT_HARD_MODE_STAT_B        255.0f
#define WORLD_EVT_UNIT_SCALE              1.0f

typedef void (*WorldEvtUpdateCb)(void *actor);
typedef void (*WorldEvtRenderCb)(void *actor, void *ctx_a, void *ctx_b);
typedef void (*WorldEvtInitCb)(void *actor, void *state);

/* Surface descriptor referenced by actors and platforms. */
typedef struct WorldEvtSurface {
    u16 surface_id; /* 0x00: surface identifier compared on floor-plane tests */
} WorldEvtSurface;

STATIC_ASSERT(offsetof(WorldEvtSurface, surface_id) == 0x00U, "WorldEvtSurface surface_id mismatch");

/* Collision shape metadata embedded at offset 0x14 of a platform descriptor. */
typedef struct WorldEvtPlatformShape {
    u32 flags_00;          /* 0x00: platform collision flags (bit 0 clamps bottom Y) */
    u16 shape_kind_04;     /* 0x04: 0 = floor plane, 1 = cylinder, 2 = oriented box */
    u16 pad_06;       /* 0x06: unreferenced padding */
    f32 radius_08;         /* 0x08: cylinder radius */
    f32 width_0c;          /* 0x0C: oriented-box full X width */
    f32 height_10;         /* 0x10: platform height above local center Y */
    f32 depth_14;          /* 0x14: oriented-box full Z depth */
    Vec3f local_center_18; /* 0x18: local-space volume origin */
} WorldEvtPlatformShape;

STATIC_ASSERT(offsetof(WorldEvtPlatformShape, shape_kind_04) == 0x04U,
              "WorldEvtPlatformShape shape_kind_04 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPlatformShape, radius_08) == 0x08U,
              "WorldEvtPlatformShape radius_08 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPlatformShape, width_0c) == 0x0CU,
              "WorldEvtPlatformShape width_0c mismatch");
STATIC_ASSERT(offsetof(WorldEvtPlatformShape, height_10) == 0x10U,
              "WorldEvtPlatformShape height_10 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPlatformShape, depth_14) == 0x14U,
              "WorldEvtPlatformShape depth_14 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPlatformShape, local_center_18) == 0x18U,
              "WorldEvtPlatformShape local_center_18 mismatch");

/* Stat/health metadata variant embedded at offset 0x14 of an actor descriptor. */
typedef struct WorldEvtActorStatsDesc {
    u32 pad_00;     /* 0x00: unreferenced padding */
    u32 health_04;       /* 0x18: unsigned base health for kind 1 / kind 4 actors */
    u8 pad_08[0x24]; /* 0x08: unreferenced padding */
    s16 health_2c;       /* 0x40: signed base health for kind 7 / kind 13 actors */
    u8 pad_2e[0x0A]; /* 0x2E: unreferenced padding */
    u8 stat_b_38;        /* 0x4C: secondary stat byte for kind 1 actors */
    u8 stat_a_39;        /* 0x4D: primary stat byte for kind 1 actors */
} WorldEvtActorStatsDesc;

/* Static descriptor referenced by WorldEvtActor::desc. */
typedef struct WorldEvtActorDesc {
    s32 kind_00;        /* 0x00: descriptor kind tag */
    u32 flags_04;       /* 0x04: descriptor capability flags */
    u8 reserved_08[10]; /* 0x08..0x11: TODO */
    s8 param_12;        /* 0x12: default state parameter copied to state->param_11 */
    u8 reserved_13;     /* 0x13: TODO */
    union {
        WorldEvtPlatformShape platform;
        WorldEvtActorStatsDesc stats;
    } body;             /* 0x14: kind-specific platform or actor stats payload */
} WorldEvtActorDesc;

STATIC_ASSERT(offsetof(WorldEvtActorDesc, flags_04) == 0x04U, "WorldEvtActorDesc flags_04 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorDesc, param_12) == 0x12U, "WorldEvtActorDesc param_12 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorDesc, body) == 0x14U, "WorldEvtActorDesc body mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorDesc, body.stats.health_04) == 0x18U,
              "WorldEvtActorDesc health_18 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorDesc, body.stats.health_2c) == 0x40U,
              "WorldEvtActorDesc health_40 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorDesc, body.stats.stat_b_38) == 0x4CU,
              "WorldEvtActorDesc stat_b_4c mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorDesc, body.stats.stat_a_39) == 0x4DU,
              "WorldEvtActorDesc stat_a_4d mismatch");

/* Embedded 0x154-byte actor runtime/event state initialized by WorldEvt_Update_0012. */
typedef struct WorldEvtActorState {
    u32 flags_00;              /* 0x00: state and platform-contact flags */
    s32 health_04;             /* 0x04: current health (8-bit fixed-point scaled) */
    s32 max_health_08;         /* 0x08: maximum health (8-bit fixed-point scaled) */
    s32 target_slot_0c;        /* 0x0C: status/target slot index (-1 default) */
    s8 stat_a_10;              /* 0x10: primary actor stat */
    s8 param_11;               /* 0x11: descriptor parameter copied from desc->param_12 */
    s8 nav_mode_12;            /* 0x12: auxiliary state byte cleared on init */
    s8 rate_limit_13;          /* 0x13: rate/counter byte (0x14 default) */
    s8 sub_slot_14;            /* 0x14: sub-state/slot index A (-1 default) */
    s8 sub_slot_15;            /* 0x15: sub-state/slot index B (-1 default) */
    s8 sub_slot_16;            /* 0x16: sub-state/slot index C (-1 default) */
    s8 sub_slot_17;            /* 0x17: sub-state/slot index D (-1 default) */
    f32 scale_18;              /* 0x18: default unit scale (1.0f) */
    s32 init_param_1c;         /* 0x1C: runtime parameter word cleared on init */
    s32 init_param_20;         /* 0x20: runtime parameter word cleared on init */
    s32 init_param_24;         /* 0x24: runtime parameter word cleared on init */
    s32 init_param_28;         /* 0x28: runtime parameter word cleared on init */
    u32 pad_2c;           /* 0x2C: unreferenced padding */
    s32 state_entry_30;        /* 0x30: active state definition entry pointer, cleared on init */
    s8 state_34;               /* 0x34: primary behavior substate (-1 default) */
    s8 state_35;               /* 0x35: secondary behavior substate (-1 default) */
    u8 pad_36[0x0E];      /* 0x36: unreferenced padding */
    s32 alert_timer_44;        /* 0x44: alert duration timer bits, cleared on init */
    Vec3f pos_48;              /* 0x48: tracked position A */
    Vec3f pos_54;              /* 0x54: tracked position B */
    f32 yaw_60;                /* 0x60: tracked yaw A */
    s32 phase_timer_64;        /* 0x64: phase countdown timer bits, cleared on init */
    u32 pad_68;           /* 0x68: unreferenced padding */
    s32 slot_6c;               /* 0x6C: persistent slot preserved across state reset */
    Vec3f vec_70;              /* 0x70: zero-initialized motion vector */
    s32 forced_target_7c;      /* 0x7C: forced override target actor handle, cleared on init */
    s32 forced_timer_80;       /* 0x80: forced target timer bits, cleared on init */
    s32 ref_actor_84;          /* 0x84: sight/reference target actor handle, cleared on init */
    s32 excluded_poly_88;      /* 0x88: excluded nav poly handle, cleared on init */
    s32 nav_target_8c;         /* 0x8C: active navigation target actor handle, cleared on init */
    f32 yaw_90;                /* 0x90: tracked yaw B */
    f32 ground_y_94;           /* 0x94: initial Y elevation */
    s8 patrol_active_98;       /* 0x98: patrol active / command byte, cleared on init */
    u8 patrol_group_99;        /* 0x99: patrol route group index (0xFF default) */
    s16 patrol_node_9a;        /* 0x9A: current patrol waypoint node index (-1 default) */
    u32 pad_9c;           /* 0x9C: unreferenced padding */
    f32 yaw_a0;                /* 0xA0: spawn yaw */
    Vec3f spawn_pos_a4;        /* 0xA4: spawn world position */
    void *spawn_surface_b0;    /* 0xB0: spawn surface pointer */
    Vec3f home_pos_b4;         /* 0xB4: home/anchor world position */
    void *home_surface_c0;     /* 0xC0: home surface pointer */
    f32 scale_c4;              /* 0xC4: default unit scale A (1.0f) */
    f32 scale_c8;              /* 0xC8: default unit scale B (1.0f) */
    s16 anim_id_cc;            /* 0xCC: active animation resource ID (-1 default) */
    s8 anim_slot_ce;           /* 0xCE: active animation slot index (-1 default) */
    s8 anim_done_cf;           /* 0xCF: animation completion/persist marker; set to 1 when actor->flags_e0 has bit 27 */
    s8 stat_b_d0;              /* 0xD0: secondary actor stat */
    u8 pad_d1[3];         /* 0xD1: unreferenced padding */
    f32 hazard_timer_d4;       /* 0xD4: environmental hazard timer */
    s32 aux_timer_d8;          /* 0xD8: auxiliary countdown timer bits, cleared on init */
    u8 pad_dc[0x20];      /* 0xDC: unreferenced padding */
    s32 sound_handle_fc;       /* 0xFC: active looping sound handle, cleared on init */
    u32 pad_100;          /* 0x100: unreferenced padding */
    WorldEvtRenderCb render_cb_104; /* 0x104: default mesh render callback */
    u8 pad_108[0x0C];     /* 0x108: unreferenced padding */
    WorldEvtUpdateCb update_cb_114; /* 0x114: default mesh update callback */
    u8 pad_118[0x14];     /* 0x118: unreferenced padding */
    f32 pitch_12c;             /* 0x12C: platform pitch angle (offset 0x27C of actor) */
    u8 pad_130[0x24];     /* 0x130: unreferenced padding */
} WorldEvtActorState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldEvtActorState) == WORLD_EVT_ACTOR_STATE_SIZE,
              "WorldEvtActorState size mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorState, spawn_surface_b0) == 0xB0U,
              "WorldEvtActorState spawn_surface_b0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorState, home_surface_c0) == 0xC0U,
              "WorldEvtActorState home_surface_c0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorState, render_cb_104) == 0x104U,
              "WorldEvtActorState render_cb_104 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorState, update_cb_114) == 0x114U,
              "WorldEvtActorState update_cb_114 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorState, pitch_12c) == 0x12CU,
              "WorldEvtActorState pitch_12c mismatch");
#endif

/* Actor view shared by platform collision, riding, and event-state initialization. */
typedef struct WorldEvtActor {
    u8 kind_00;                            /* 0x00: actor kind tag */
    u8 pad_01[3];                     /* 0x01: unreferenced padding */
    Vec3f pos;                             /* 0x04: world position */
    WorldEvtSurface *surface;              /* 0x10: active floor/surface reference */
    const WorldEvtActorDesc *desc;         /* 0x14: static descriptor */
    Vec3f vel;                             /* 0x18: linear velocity */
    u8 pad_24[0x18];                  /* 0x24: unreferenced padding */
    struct WorldEvtActor *standing_actor_3c;/* 0x3C: actor/platform stood on */
    u8 pad_40[0x0C];                  /* 0x40: unreferenced padding */
    Quat4f rot_quat_4c;                    /* 0x4C: orientation quaternion */
    f32 yaw_5c;                            /* 0x5C: heading yaw angle */
    u8 pad_60[0x80];                  /* 0x60: unreferenced padding */
    u32 flags_e0;                          /* 0xE0: capability/orientation flags */
    u8 pad_e4[0x6C];                  /* 0xE4: unreferenced padding */
    WorldEvtActorState state_150;          /* 0x150: embedded runtime/event state */
} WorldEvtActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtActor, pos) == 0x04U, "WorldEvtActor pos mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, surface) == 0x10U, "WorldEvtActor surface mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, desc) == 0x14U, "WorldEvtActor desc mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, vel) == 0x18U, "WorldEvtActor vel mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, standing_actor_3c) == 0x3CU,
              "WorldEvtActor standing_actor_3c mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, rot_quat_4c) == 0x4CU, "WorldEvtActor rot_quat_4c mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, yaw_5c) == 0x5CU, "WorldEvtActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, flags_e0) == 0xE0U, "WorldEvtActor flags_e0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, state_150) == 0x150U, "WorldEvtActor state_150 mismatch");
#endif

/* Collision sweep configuration populated by WorldEvt_Calc_0003. */
typedef struct WorldEvtSweepConfig {
    u32 flags_00;   /* 0x00: filter and capability bitmask */
    s8 mode_04;     /* 0x04: primary collision response mode */
    u8 mode_05;     /* 0x05: secondary collision response mode */
    u8 mode_06;     /* 0x06: tertiary collision response mode */
    u8 pad_07; /* 0x07: unreferenced padding */
    f32 param_08;   /* 0x08: sweep float parameter 0 */
    f32 param_0c;   /* 0x0C: sweep float parameter 1 */
    f32 param_10;   /* 0x10: sweep float parameter 2 */
    f32 param_14;   /* 0x14: sweep float parameter 3 */
    f32 param_18;   /* 0x18: sweep float parameter 4 */
} WorldEvtSweepConfig;

STATIC_ASSERT(sizeof(WorldEvtSweepConfig) == 0x1CU, "WorldEvtSweepConfig size mismatch");
STATIC_ASSERT(offsetof(WorldEvtSweepConfig, mode_04) == 0x04U, "WorldEvtSweepConfig mode_04 mismatch");
STATIC_ASSERT(offsetof(WorldEvtSweepConfig, param_18) == 0x18U, "WorldEvtSweepConfig param_18 mismatch");

/* 0x28-byte collision config preset entry read by WorldEvt_Calc_0003. */
typedef struct WorldEvtSweepPreset {
    WorldEvtSweepConfig *target_config; /* 0x00: destination config (NULL terminates table) */
    u32 flags_04;                       /* 0x04: config capability flags */
    u32 mode_a_08;                      /* 0x08: response mode A (low byte stored at +0x04) */
    u32 mode_b_0c;                      /* 0x0C: response mode B (low byte stored at +0x05) */
    u32 mode_c_10;                      /* 0x10: response mode C (low byte stored at +0x06) */
    f32 param_14;                       /* 0x14: float parameter 0 */
    f32 param_18;                       /* 0x18: float parameter 1 */
    f32 param_1c;                       /* 0x1C: float parameter 2 */
    f32 param_20;                       /* 0x20: float parameter 3 */
    f32 param_24;                       /* 0x24: float parameter 4 */
} WorldEvtSweepPreset;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldEvtSweepPreset) == 0x28U, "WorldEvtSweepPreset size mismatch");
STATIC_ASSERT(offsetof(WorldEvtSweepPreset, param_24) == 0x24U,
              "WorldEvtSweepPreset param_24 mismatch");
#endif

/* Global collision hit scratch block referenced via gAnimState_0031 (in gRenderState_0085). */
typedef struct WorldEvtHitScratch {
    void *actor_00;        /* 0x00: active hit actor marker */
    u8 pad_04[0x10];  /* 0x04: unreferenced padding */
    s32 slot_14;           /* 0x14: hit index (-1 when idle) */
    u8 pad_18[0x70];  /* 0x18: unreferenced padding */
    s32 slot_88;           /* 0x88: secondary hit record base */
    u32 hit_aux_8c;        /* 0x8C: secondary hit auxiliary word */
    Vec3f vec_90;          /* 0x90: secondary hit position/normal scratch */
    s32 slot_9c;           /* 0x9C: tertiary hit flag */
    u8 pad_a0[0x10];  /* 0xA0: unreferenced padding */
    s32 slot_b0;           /* 0xB0: scratch slot B0 */
    s32 slot_b4;           /* 0xB4: scratch slot B4 */
    u8 pad_b8[0x0C];  /* 0xB8: unreferenced padding */
    s32 slot_c4;           /* 0xC4: scratch slot C4 */
} WorldEvtHitScratch;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtHitScratch, slot_14) == 0x14U, "WorldEvtHitScratch slot_14 mismatch");
STATIC_ASSERT(offsetof(WorldEvtHitScratch, slot_88) == 0x88U, "WorldEvtHitScratch slot_88 mismatch");
STATIC_ASSERT(offsetof(WorldEvtHitScratch, hit_aux_8c) == 0x8CU, "WorldEvtHitScratch hit_aux_8c mismatch");
STATIC_ASSERT(offsetof(WorldEvtHitScratch, vec_90) == 0x90U, "WorldEvtHitScratch vec_90 mismatch");
STATIC_ASSERT(offsetof(WorldEvtHitScratch, slot_9c) == 0x9CU, "WorldEvtHitScratch slot_9c mismatch");
STATIC_ASSERT(offsetof(WorldEvtHitScratch, slot_b0) == 0xB0U, "WorldEvtHitScratch slot_b0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtHitScratch, slot_b4) == 0xB4U, "WorldEvtHitScratch slot_b4 mismatch");
STATIC_ASSERT(offsetof(WorldEvtHitScratch, slot_c4) == 0xC4U, "WorldEvtHitScratch slot_c4 mismatch");
#endif

/* Swept actor collision query context passed to platform sweep handlers. */
typedef struct WorldEvtSweepQuery {
    WorldEvtActor *origin_actor;          /* 0x00: moving actor or lifting platform */
    const WorldEvtSweepConfig *config;    /* 0x04: active sweep configuration */
    u8 pad_08[0x2C];                 /* 0x08: unreferenced padding */
    void *hit_sub_34;                     /* 0x34: &scratch->vec_90 */
    void *hit_sub_38;                     /* 0x38: &scratch->hit_aux_8c */
    void *hit_sub_3c;                     /* 0x3C: cleared to NULL on platform hit */
    s32 part_index_40;                    /* 0x40: hit part index (0 for platform) */
    void *hit_state_44;                   /* 0x44: &scratch->slot_88 */
    void *hit_actor_48;                   /* 0x48: hit platform actor */
    Vec3f target_pos;                     /* 0x4C: sweep destination world position */
    Vec3f delta;                          /* 0x58: sweep displacement vector */
} WorldEvtSweepQuery;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtSweepQuery, hit_sub_34) == 0x34U,
              "WorldEvtSweepQuery hit_sub_34 mismatch");
STATIC_ASSERT(offsetof(WorldEvtSweepQuery, hit_actor_48) == 0x48U,
              "WorldEvtSweepQuery hit_actor_48 mismatch");
STATIC_ASSERT(offsetof(WorldEvtSweepQuery, target_pos) == 0x4CU,
              "WorldEvtSweepQuery target_pos mismatch");
STATIC_ASSERT(offsetof(WorldEvtSweepQuery, delta) == 0x58U,
              "WorldEvtSweepQuery delta mismatch");
#endif

/* Eight 3D corner vertices of a platform bounding volume (0x60 bytes). */
typedef struct WorldEvtBoxCorners {
    Vec3f corners[8];
} WorldEvtBoxCorners;

STATIC_ASSERT(sizeof(WorldEvtBoxCorners) == 0x60U, "WorldEvtBoxCorners size mismatch");

/* Planar quadrilateral with 4 corners and a face normal (0x3C bytes). */
typedef struct WorldEvtQuad {
    Vec3f verts[4]; /* 0x00: quad corners */
    Vec3f normal;   /* 0x30: face normal */
} WorldEvtQuad;

STATIC_ASSERT(sizeof(WorldEvtQuad) == 0x3CU, "WorldEvtQuad size mismatch");
STATIC_ASSERT(offsetof(WorldEvtQuad, normal) == 0x30U, "WorldEvtQuad normal mismatch");

typedef void (*WorldEvtQuadExtractFn)(WorldEvtQuad *quad, const WorldEvtBoxCorners *box);

/* Horizontal circular footprint used by cylinder cap intersection tests (0x14 bytes). */
typedef struct WorldEvtCircle2D {
    Vec3f center;  /* 0x00: world-space circle center */
    f32 radius;    /* 0x0C: horizontal radius */
    f32 radius_sq; /* 0x10: squared horizontal radius */
} WorldEvtCircle2D;

STATIC_ASSERT(sizeof(WorldEvtCircle2D) == 0x14U, "WorldEvtCircle2D size mismatch");

/* Optional actor-state initialization dispatch table entry. */
typedef struct WorldEvtInitTableEntry {
    WorldEvtInitCb on_init; /* 0x00: optional post-reset actor init callback */
} WorldEvtInitTableEntry;

/* Global world difficulty/mode header view over gWorldState_0094. */
typedef struct WorldEvtWorldState {
    u32 mode_00; /* 0x00: active world mode/difficulty flags (0x20 scales enemy stats) */
} WorldEvtWorldState;

/* Pose/movement state flags header modified by WorldEvt_Update_0013. */
typedef struct WorldEvtPoseFlags {
    u32 flags_00; /* 0x00: movement and platform-riding status bitmask */
} WorldEvtPoseFlags;

#endif /* WORLD_PLATFORM_SWEEP_RIDING_H */
