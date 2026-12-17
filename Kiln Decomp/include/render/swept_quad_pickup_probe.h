#ifndef RENDER_SWEPT_QUAD_PICKUP_PROBE_H
#define RENDER_SWEPT_QUAD_PICKUP_PROBE_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_LIGHT_ACTOR_KIND_PLAYER 1U
#define RENDER_LIGHT_ACTOR_KIND_ATTACH 2U
#define RENDER_LIGHT_ACTOR_KIND_ORIENT 3U

#define RENDER_LIGHT_DESC_KIND_WORLD_EVT 2
#define RENDER_LIGHT_DESC_SUBKIND_QUAD   2U
#define RENDER_LIGHT_DESC_LANDABLE_FLAG  0x80U

#define RENDER_LIGHT_CFG_SKIP_UNFROZEN 0x00000001U
#define RENDER_LIGHT_CFG_ORIENT_ALLOW  0x00000020U
#define RENDER_LIGHT_CFG_VERT_SWEEP    0x00100000U
#define RENDER_LIGHT_CFG_DISABLED      0x40000000U

#define RENDER_LIGHT_ACTOR_FLAG_COLLIDE 0x00010000U
#define RENDER_LIGHT_ACTOR_ORIENT_MASK  0x00300000U
#define RENDER_LIGHT_ACTOR_ALT_WEAPON   0x00000080U

#define RENDER_LIGHT_PICKUP_ACTIVE_BIT 0x0001U
#define RENDER_LIGHT_PICKUP_LINKED_BIT 0x0008U
#define RENDER_LIGHT_PICKUP_STATE_BIT  0x00000001U

#define RENDER_LIGHT_ITEM_SWITCH_BIT1 0x00000001U
#define RENDER_LIGHT_ITEM_SWITCH_BIT2 0x00000002U
#define RENDER_LIGHT_ITEM_FREEZE_BIT  0x00000008U

#define RENDER_LIGHT_CACHE_CYLINDER 2
#define RENDER_LIGHT_HIT_CYLINDER   2

#define RENDER_LIGHT_RESP_SLIDE       2
#define RENDER_LIGHT_RESP_PASSTHROUGH 7

#define RENDER_LIGHT_EVT_SPECIAL_A 0x6BB
#define RENDER_LIGHT_EVT_CAMERA    0x6C3

#define RENDER_LIGHT_FLASH_ALPHA    ((s8)-128)
#define RENDER_LIGHT_FLASH_R        50
#define RENDER_LIGHT_FLASH_G        50
#define RENDER_LIGHT_FLASH_B        75
#define RENDER_LIGHT_FLASH_PARAM    0
#define RENDER_LIGHT_FLASH_FADE_OUT 2

#define RENDER_LIGHT_TABLE12_COUNT 6
#define RENDER_LIGHT_TABLE13_COUNT 15
#define RENDER_LIGHT_TABLE14_COUNT 3
#define RENDER_LIGHT_TABLE15_COUNT 7

#define RENDER_LIGHT_PICKUP_MAX_COUNT  3U
#define RENDER_LIGHT_DISPATCH_FLAG_400 0x400U
#define RENDER_LIGHT_OWNED_SLOTS       0x12

/* Typed 32-bit slot wrapper for text ID pointers passed to camera/slot helpers. */
typedef struct RenderLightIntSlot {
    s32 value;
} RenderLightIntSlot;

STATIC_ASSERT(sizeof(RenderLightIntSlot) == 0x04U, "RenderLightIntSlot size mismatch");

/* Static actor/object descriptor referenced by RenderLightActor::desc. */
typedef struct RenderLightActorDesc {
    s32 kind;               /* 0x00: descriptor kind */
    u32 flags_04;           /* 0x04: descriptor capability flags */
    u32 pad_08[4];          /* 0x08: unreferenced padding */
    union {
        s32 max_stat_18;    /* 0x18: stat clamp ceiling (shift-8 scaled) */
        u16 sub_kind_18;    /* 0x18: sub-kind tag (2 selects quad-box test) */
    } payload_18;
} RenderLightActorDesc;

STATIC_ASSERT(offsetof(RenderLightActorDesc, flags_04) == 0x04U, "RenderLightActorDesc flags_04 mismatch");
STATIC_ASSERT(offsetof(RenderLightActorDesc, payload_18) == 0x18U, "RenderLightActorDesc payload_18 mismatch");

/* Actor state view for collision sweeps, pickups, and event dispatch. */
typedef struct RenderLightActor {
    u8 kind_00;                                 /* 0x00: actor kind tag */
    u8 pad_01[3];                          /* 0x01: unreferenced padding */
    Vec3f pos;                                  /* 0x04: world position */
    void *surface;                              /* 0x10: active floor/surface reference */
    const RenderLightActorDesc *desc;           /* 0x14: static descriptor */
    Vec3f vel;                                  /* 0x18: linear velocity */
    u32 pad_24[6];                         /* 0x24: unreferenced padding */
    struct RenderLightActor *standing_actor_3c; /* 0x3C: actor stood on during downward hit */
    u8 pad_40[0xA0];                       /* 0x40: unreferenced padding */
    u32 flags_e0;                               /* 0xE0: capability/render flags */
    u8 pad_e4[0x6C];                       /* 0xE4: unreferenced padding */
    u32 flags_150;                              /* 0x150: actor behavior flags */
    s32 timer_154;                              /* 0x154: timer / freeze-clamped stat */
    u8 pad_158[0x24];                      /* 0x158: unreferenced padding */
    u16 flags_17c;                              /* 0x17C: pickup/link flags */
    u16 pad_17e;                           /* 0x17E: unreferenced padding */
    u8 pad_180[0x30];                      /* 0x180: unreferenced padding */
    u32 flags_1b0;                              /* 0x1B0: secondary pickup state flags */
    u8 pad_1b4[0x3B1];                     /* 0x1B4: unreferenced padding */
    u8 pickup_count_565;                        /* 0x565: repeat-pickup counter */
    u8 pad_566[0x0E];                      /* 0x566: unreferenced padding */
    void *camera;                               /* 0x574: player camera target */
    u32 pad_578;                           /* 0x578: unreferenced padding */
    s32 stat_57c;                               /* 0x57C: fixed-point stat (shift-8 scaled) */
    u8 pad_580[0x2E];                      /* 0x580: unreferenced padding */
    s8 owned_weapons[RENDER_LIGHT_OWNED_SLOTS]; /* 0x5AE: owned weapon flags indexed by weapon ID */
    s16 weapon_limit_5c0;                       /* 0x5C0: auto-switch weapon threshold */
    u8 pad_5c2[0x15A];                     /* 0x5C2: unreferenced padding */
    u16 equipped_weapon_71c;                    /* 0x71C: equipped weapon index */
    u8 pad_71e[0x7A];                      /* 0x71E: unreferenced padding */
    s32 carrying_flag_798;                      /* 0x798: event/flag-carrier triggered flag */
    u8 pad_79c[0x54];                      /* 0x79C: unreferenced padding */
    u32 team_id_7f0;                            /* 0x7F0: team/event state selector (1 vs 0) */
} RenderLightActor;

STATIC_ASSERT(offsetof(RenderLightActor, pos) == 0x04U, "RenderLightActor pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightActor, surface) == 0x10U, "RenderLightActor surface mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, desc) == 0x14U, "RenderLightActor desc mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, vel) == 0x18U, "RenderLightActor vel mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, standing_actor_3c) == 0x3CU,
              "RenderLightActor standing_actor_3c mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, flags_e0) == 0xE0U, "RenderLightActor flags_e0 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, flags_150) == 0x150U, "RenderLightActor flags_150 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, timer_154) == 0x154U, "RenderLightActor timer_154 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, flags_17c) == 0x17CU, "RenderLightActor flags_17c mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, flags_1b0) == 0x1B0U, "RenderLightActor flags_1b0 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, pickup_count_565) == 0x565U,
              "RenderLightActor pickup_count_565 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, camera) == 0x574U, "RenderLightActor camera mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, stat_57c) == 0x57CU, "RenderLightActor stat_57c mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, owned_weapons) == 0x5AEU,
              "RenderLightActor owned_weapons mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, weapon_limit_5c0) == 0x5C0U,
              "RenderLightActor weapon_limit_5c0 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, equipped_weapon_71c) == 0x71CU,
              "RenderLightActor equipped_weapon_71c mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, carrying_flag_798) == 0x798U, "RenderLightActor carrying_flag_798 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, team_id_7f0) == 0x7F0U, "RenderLightActor team_id_7f0 mismatch");
#endif

/* Sweep query configuration descriptor referenced at offset 0x04 of RenderLightSweepQuery. */
typedef struct RenderLightQueryConfig {
    u32 flags_00; /* 0x00: filter and capability bitmask */
    s8 mode_04;   /* 0x04: collision response mode (0 disables sweep) */
} RenderLightQueryConfig;

STATIC_ASSERT(offsetof(RenderLightQueryConfig, mode_04) == 0x04U,
              "RenderLightQueryConfig mode_04 mismatch");

/* Global hit scratch block referenced via gAnimState_0031. */
typedef struct RenderLightHitState {
    void *actor_00; /* 0x00: active hit actor marker */
    u32 aux_hit_word_04; /* 0x04: auxiliary hit word referenced by hit_sub_38 */
    Vec3f vec_08;        /* 0x08: hit position or normal scratch */
    u32 hit_index_14;    /* 0x14: hit index/flag word referenced by hit_sub_3c */
} RenderLightHitState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightHitState, aux_hit_word_04) == 0x04U, "RenderLightHitState aux_hit_word_04 mismatch");
STATIC_ASSERT(offsetof(RenderLightHitState, vec_08) == 0x08U, "RenderLightHitState vec_08 mismatch");
STATIC_ASSERT(offsetof(RenderLightHitState, hit_index_14) == 0x14U, "RenderLightHitState hit_index_14 mismatch");
#endif

/* Swept actor collision query context shared with RenderFx_Dispatch_0081 / 0082. */
typedef struct RenderLightSweepQuery {
    RenderLightActor *origin_obj;         /* 0x00: moving origin actor */
    const RenderLightQueryConfig *config; /* 0x04: query configuration */
    f32 best_t;                           /* 0x08: closest normalized hit fraction */
    u8 pad_0c[0x28];                 /* 0x0C: unreferenced padding */
    void *hit_sub_34;                     /* 0x34: &hit_state->vec_08 */
    void *hit_sub_38;                     /* 0x38: &hit_state->word_04 */
    void *hit_sub_3c;                     /* 0x3C: &hit_state->word_14 */
    s32 part_index_40;                    /* 0x40: hit part index (-1 for whole actor) */
    RenderLightHitState *hit_state_44;    /* 0x44: gAnimState_0031 snapshot */
    void *hit_actor_48;                   /* 0x48: hit target actor */
    Vec3f target_pos;                     /* 0x4C: sweep destination world position */
    Vec3f delta;                          /* 0x58: sweep displacement vector */
    Vec3f cached_source;                  /* 0x64: cached cylinder center */
    Vec3f hit_source;                     /* 0x70: recorded cylinder center */
    f32 cached_radius;                    /* 0x7C: cached combined radius */
    f32 hit_radius;                       /* 0x80: recorded combined radius */
    s32 cache_mode;                       /* 0x84: active skip-cache mode */
    s32 hit_kind;                         /* 0x88: hit shape/response kind */
    s32 update_pos;                       /* 0x8C: cleared when quad-box hit updates sweep */
} RenderLightSweepQuery;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightSweepQuery, best_t) == 0x08U, "RenderLightSweepQuery best_t mismatch");
STATIC_ASSERT(offsetof(RenderLightSweepQuery, hit_sub_34) == 0x34U,
              "RenderLightSweepQuery hit_sub_34 mismatch");
STATIC_ASSERT(offsetof(RenderLightSweepQuery, part_index_40) == 0x40U,
              "RenderLightSweepQuery part_index_40 mismatch");
STATIC_ASSERT(offsetof(RenderLightSweepQuery, hit_actor_48) == 0x48U,
              "RenderLightSweepQuery hit_actor_48 mismatch");
STATIC_ASSERT(offsetof(RenderLightSweepQuery, target_pos) == 0x4CU,
              "RenderLightSweepQuery target_pos mismatch");
STATIC_ASSERT(offsetof(RenderLightSweepQuery, delta) == 0x58U, "RenderLightSweepQuery delta mismatch");
STATIC_ASSERT(offsetof(RenderLightSweepQuery, cached_source) == 0x64U,
              "RenderLightSweepQuery cached_source mismatch");
STATIC_ASSERT(offsetof(RenderLightSweepQuery, hit_source) == 0x70U,
              "RenderLightSweepQuery hit_source mismatch");
STATIC_ASSERT(offsetof(RenderLightSweepQuery, cached_radius) == 0x7CU,
              "RenderLightSweepQuery cached_radius mismatch");
STATIC_ASSERT(offsetof(RenderLightSweepQuery, hit_radius) == 0x80U,
              "RenderLightSweepQuery hit_radius mismatch");
STATIC_ASSERT(offsetof(RenderLightSweepQuery, cache_mode) == 0x84U,
              "RenderLightSweepQuery cache_mode mismatch");
STATIC_ASSERT(offsetof(RenderLightSweepQuery, hit_kind) == 0x88U,
              "RenderLightSweepQuery hit_kind mismatch");
STATIC_ASSERT(offsetof(RenderLightSweepQuery, update_pos) == 0x8CU,
              "RenderLightSweepQuery update_pos mismatch");
#endif

/* Swept cylinder bounds computed by RenderLight_Update_0034 (0x30 bytes). */
typedef struct RenderLightProbeBounds {
    f32 radius;              /* 0x00: origin actor horizontal radius */
    f32 local_min_y;         /* 0x04: local foot offset */
    f32 local_max_y;         /* 0x08: local head offset */
    f32 start_max_y;         /* 0x0C: start top Y */
    f32 start_min_y;         /* 0x10: start bottom Y */
    f32 end_max_y;           /* 0x14: end top Y */
    f32 end_min_y;           /* 0x18: end bottom Y */
    f32 sweep_min_x;         /* 0x1C: swept AABB min X */
    f32 sweep_min_z;         /* 0x20: swept AABB min Z */
    f32 sweep_max_x;         /* 0x24: swept AABB max X */
    f32 sweep_max_z;         /* 0x28: swept AABB max Z */
    u32 sweep_vertical_mask; /* 0x2C: non-zero when vertical sweep checks are enabled */
} RenderLightProbeBounds;

STATIC_ASSERT(sizeof(RenderLightProbeBounds) == 0x30U, "RenderLightProbeBounds size mismatch");
STATIC_ASSERT(offsetof(RenderLightProbeBounds, sweep_vertical_mask) == 0x2CU,
              "RenderLightProbeBounds sweep_vertical_mask mismatch");

/* Planar quadrilateral with 4 corners and face normal (0x3C bytes). */
typedef struct RenderLightQuad {
    Vec3f verts[4]; /* 0x00: quad corners */
    Vec3f normal;   /* 0x30: face normal */
} RenderLightQuad;

STATIC_ASSERT(sizeof(RenderLightQuad) == 0x3CU, "RenderLightQuad size mismatch");
STATIC_ASSERT(offsetof(RenderLightQuad, normal) == 0x30U, "RenderLightQuad normal mismatch");

/* Eight 3D corner vertices of an oriented bounding box (0x60 bytes). */
typedef struct RenderLightBoxCorners {
    Vec3f corners[8];
} RenderLightBoxCorners;

STATIC_ASSERT(sizeof(RenderLightBoxCorners) == 0x60U, "RenderLightBoxCorners size mismatch");

typedef void (*RenderLightQuadExtractFn)(RenderLightQuad *quad, const RenderLightBoxCorners *box);

/* Subset of gSceneRegistry storing active actors at offset 0xEC. */
typedef struct RenderLightSceneRegistry {
    u8 pad_00[0xEC];          /* 0x00: unreferenced padding */
    RenderLightActor *actors[1];   /* 0xEC: active actor pointers (count in gRenderState_0101) */
} RenderLightSceneRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightSceneRegistry, actors) == 0xECU,
              "RenderLightSceneRegistry actors mismatch");
#endif

typedef s32 (*RenderLightTable14Handler)(void *actor, void *entry, s32 param);
typedef s32 (*RenderLightTable10Handler)(void *actor, void *entry, s32 param);
typedef s32 (*RenderLightTable0CHandler)(void *actor, void *entry, void *target);

/* 20-byte dispatch entry used by kRenderTable_0012 and kRenderTable_0014. */
typedef struct RenderLightTable14Entry {
    RenderLightIntSlot *text_id_ptr;   /* 0x00: optional camera text ID pointer */
    s16 type_id;                       /* 0x04: item/actor type identifier */
    s16 sound_id;                      /* 0x06: optional HUD sound effect ID */
    s32 param_08;                      /* 0x08: handler-specific parameter A */
    s32 param_0c;                      /* 0x0C: handler-specific parameter B */
    RenderLightTable14Handler handler; /* 0x10: pickup callback */
} RenderLightTable14Entry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderLightTable14Entry) == 0x14U, "RenderLightTable14Entry size mismatch");
STATIC_ASSERT(offsetof(RenderLightTable14Entry, handler) == 0x10U,
              "RenderLightTable14Entry handler mismatch");
#endif

/* 16-byte dispatch entry used by kRenderTable_0013. */
typedef struct RenderLightTable10Entry {
    RenderLightIntSlot *text_id_ptr;   /* 0x00: optional camera text ID pointer */
    s16 type_id;                       /* 0x04: item/actor type identifier */
    s16 sound_id;                      /* 0x06: optional HUD sound effect ID */
    s16 slot_08;                       /* 0x08: slot index (5 requires matching surfaces) */
    s16 param_0a;                      /* 0x0A: slot increment amount */
    RenderLightTable10Handler handler; /* 0x0C: pickup callback */
} RenderLightTable10Entry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderLightTable10Entry) == 0x10U, "RenderLightTable10Entry size mismatch");
STATIC_ASSERT(offsetof(RenderLightTable10Entry, handler) == 0x0CU,
              "RenderLightTable10Entry handler mismatch");
#endif

/* 12-byte dispatch entry used by kRenderTable_0015. */
typedef struct RenderLightTable0CEntry {
    RenderLightIntSlot *text_id_ptr;   /* 0x00: optional camera text ID pointer */
    s16 type_id;                       /* 0x04: item/actor type identifier */
    s16 sound_id;                      /* 0x06: optional HUD sound effect ID */
    RenderLightTable0CHandler handler; /* 0x08: pickup callback */
} RenderLightTable0CEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderLightTable0CEntry) == 0x0CU, "RenderLightTable0CEntry size mismatch");
STATIC_ASSERT(offsetof(RenderLightTable0CEntry, handler) == 0x08U,
              "RenderLightTable0CEntry handler mismatch");
#endif

/* Weapon pickup descriptor passed to RenderLight_Update_0036. */
typedef struct RenderLightWeaponPickupEntry {
    RenderLightIntSlot *text_id_ptr; /* 0x00: optional camera text ID pointer */
    s16 type_id;                     /* 0x04: item/actor type identifier */
    s16 sound_id;                    /* 0x06: optional HUD sound effect ID */
    s16 weapon_id;                   /* 0x08: weapon index in actor->owned_weapons */
    s16 ammo_type;                   /* 0x0A: ammo slot index (-1 if none) */
    s16 ammo_amount;                 /* 0x0C: ammo amount granted */
} RenderLightWeaponPickupEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightWeaponPickupEntry, ammo_amount) == 0x0CU,
              "RenderLightWeaponPickupEntry ammo_amount mismatch");
#endif

/* Item/weapon metadata descriptor referenced by kRenderTable_0017. */
typedef struct RenderLightItemDesc {
    u32 pad_00[5]; /* 0x00: unreferenced padding */
    u32 flags_14;       /* 0x14: freeze/auto-switch capability flags */
} RenderLightItemDesc;

STATIC_ASSERT(offsetof(RenderLightItemDesc, flags_14) == 0x14U,
              "RenderLightItemDesc flags_14 mismatch");

#endif /* RENDER_SWEPT_QUAD_PICKUP_PROBE_H */
