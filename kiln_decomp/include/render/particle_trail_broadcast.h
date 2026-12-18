#ifndef RENDER_PARTICLE_TRAIL_BROADCAST_H
#define RENDER_PARTICLE_TRAIL_BROADCAST_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_FX_ACTOR_KIND_NONE       0U
#define RENDER_FX_ACTOR_KIND_PLAYER     1U
#define RENDER_FX_ACTOR_KIND_ATTACH     2U

#define RENDER_FX_DESC_TYPE_PRIMARY     1
#define RENDER_FX_DESC_TYPE_ALT         11

#define RENDER_FX_FLAG_PLAYER_MASK      0x00300000U
#define RENDER_FX_FLAG_PLAYER_ATTACK    0x00310000U
#define RENDER_FX_FLAG_FORCE_LOCAL_AIM  0x00400000U
#define RENDER_FX_FLAG_ACTIVE_EFFECT    0x04000000U
#define RENDER_FX_FLAG_SHAKE_SMALL      0x00002000U
#define RENDER_FX_FLAG_SHAKE_LARGE      0x00004000U

#define RENDER_FX_TRAIL_FLAG_REF_A      0x01U
#define RENDER_FX_TRAIL_FLAG_REF_B      0x02U
#define RENDER_FX_TRAIL_FLAG_SCALE      0x04U
#define RENDER_FX_TRAIL_FLAG_NODE_ATTACH 0x08U

#define RENDER_FX_OWNER_DESC_NO_SELF    0x40U
#define RENDER_FX_SESSION_BOOST_BIT     0x80U

#define RENDER_FX_SCENE_MODE_ACTIVE     4
#define RENDER_FX_DISPATCH_BROADCAST    0x02U
#define RENDER_FX_DISPATCH_ALT_LIST     0x08U
#define RENDER_FX_DISPATCH_FORCE_ALL    0x10U

#define RENDER_FX_DISPATCH_FLAG_PRIMARY 0x10U
#define RENDER_FX_HIT_CACHE_INVALID     (-1)

#define RENDER_FX_RADIUS_TIME_SCALE     0.03999999910593033f
#define RENDER_FX_MATRIX_SCALE_BASE     0.009999999776482582f
#define RENDER_FX_MATRIX_SCALE_ALT      0.29257142543792725f
#define RENDER_FX_DIR_SCALE_FACTOR      0.8062991499900818f
#define RENDER_FX_UPWARD_IMPULSE        133.1199951171875f
#define RENDER_FX_PI_RADIANS            3.1415927410125732f
#define RENDER_FX_AIM_Y_BIAS            7.679999828338623f
#define RENDER_FX_UNIT_SCALE            1.0f
#define RENDER_FX_DAMPEN_SCALE          0.1f
#define RENDER_FX_SHAKE_LARGE_AMP       20.0f
#define RENDER_FX_SHAKE_LARGE_FREQ      100.0f
#define RENDER_FX_SHAKE_SMALL_AMP       10.0f
#define RENDER_FX_SHAKE_SMALL_FREQ      50.0f
#define RENDER_FX_SHAKE_DURATION        1.0f
#define RENDER_FX_TURN_BLEND_WEIGHT     0.5
#define RENDER_FX_HUD_SCALE_BASE        1.0f
#define RENDER_FX_HUD_SCALE_BOOST       2.5f

typedef void (*RenderFxEventFn)(
    s32 target_addr,
    s32 source_addr,
    s32 fx_type,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s32 param0,
    s32 param1
);

typedef void (*RenderFxRawDispatchFn)(
    s32 target_addr,
    s32 source_addr,
    s32 fx_type,
    s32 param3,
    s32 param4,
    s32 param5,
    s32 param6,
    s32 param7
);

/* Entry in kRenderTable_0008 / kRenderTable_0009 particle-event dispatch table. */
typedef struct RenderFxDispatchEntry {
    RenderFxEventFn fn; /* 0x00: event handler function pointer */
    u32 flags;          /* 0x04: dispatch target/broadcast flags */
} RenderFxDispatchEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderFxDispatchEntry) == 0x08U, "RenderFxDispatchEntry size mismatch");
STATIC_ASSERT(offsetof(RenderFxDispatchEntry, flags) == 0x04U, "RenderFxDispatchEntry flags mismatch");
#endif

/* Raw 8-word dispatch table view for RenderFx_Get_0034 / RenderFx_Get_0035. */
typedef struct RenderFxRawDispatchEntry {
    RenderFxRawDispatchFn fn; /* 0x00: event handler function pointer */
    u32 flags;                /* 0x04: dispatch flags */
} RenderFxRawDispatchEntry;

/* 64-byte N64 fixed-point RSP matrix buffer (4 rows of 4 words). */
typedef struct RenderFxFixedMtx {
    u32 words[16];
} RenderFxFixedMtx;

STATIC_ASSERT(sizeof(RenderFxFixedMtx) == 0x40U, "RenderFxFixedMtx size mismatch");

/* Descriptor block referenced at offset 0x100 of a trail/attach owner actor. */
typedef struct RenderFxOwnerDesc {
    u32 flags_00;       /* 0x00: owner capability flags (bit 0x40 blocks self-hit) */
    u32 pad_04[4]; /* 0x04: unreferenced padding */
    s32 use_alt_scale;  /* 0x14: nonzero selects alternate trail matrix scale */
} RenderFxOwnerDesc;

STATIC_ASSERT(offsetof(RenderFxOwnerDesc, flags_00) == 0x00U, "RenderFxOwnerDesc flags_00 mismatch");
STATIC_ASSERT(offsetof(RenderFxOwnerDesc, use_alt_scale) == 0x14U, "RenderFxOwnerDesc use_alt_scale mismatch");

/* Actor/object owning active particle trails or attached projectiles. */
typedef struct RenderFxOwner {
    u8 kind;                           /* 0x00: actor/effect kind tag */
    u8 pad_01[3];                 /* 0x01: unreferenced padding */
    u8 pad_04[0x4C];              /* 0x04: unreferenced padding */
    RenderFxFixedMtx mtx_buffers[2];   /* 0x50: double-buffered RSP matrices */
    u8 pad_d0[0x30];              /* 0xD0: unreferenced padding */
    const RenderFxOwnerDesc *desc_100; /* 0x100: trail/owner descriptor */
    u8 pad_104[0x17];             /* 0x104: unreferenced padding */
    u8 ref_count_11b;                  /* 0x11B: primary attachment refcount */
    u8 pad_11c[0xA1];             /* 0x11C: unreferenced padding */
    u8 ref_count_1bd;                  /* 0x1BD: secondary attachment refcount */
} RenderFxOwner;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxOwner, mtx_buffers) == 0x50U, "RenderFxOwner mtx_buffers mismatch");
STATIC_ASSERT(offsetof(RenderFxOwner, desc_100) == 0x100U, "RenderFxOwner desc_100 mismatch");
STATIC_ASSERT(offsetof(RenderFxOwner, ref_count_11b) == 0x11BU, "RenderFxOwner ref_count_11b mismatch");
STATIC_ASSERT(offsetof(RenderFxOwner, ref_count_1bd) == 0x1BDU, "RenderFxOwner ref_count_1bd mismatch");
#endif

/* Trail effect configuration descriptor. */
typedef struct RenderFxTrailConfig {
    f32 initial_life; /* 0x00: initial trail lifetime */
    f32 min_life;     /* 0x04: minimum remaining life on owner detach */
    f32 node_life;    /* 0x08: node lifetime */
} RenderFxTrailConfig;

STATIC_ASSERT(offsetof(RenderFxTrailConfig, min_life) == 0x04U, "RenderFxTrailConfig min_life mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, node_life) == 0x08U, "RenderFxTrailConfig node_life mismatch");

/* Intrusive trail node storing transform, double-buffered matrices, and attached sub-owner. */
typedef struct RenderFxTrailNode {
    struct RenderFxTrailNode *prev;  /* 0x00: previous node */
    struct RenderFxTrailNode *next;  /* 0x04: next node */
    f32 life;                        /* 0x08: remaining node lifetime */
    u32 pad_0c;                 /* 0x0C: unreferenced padding */
    Vec3f pos;                       /* 0x10: node world position */
    Vec3f scale;                     /* 0x1C: node scale vector */
    RenderFxFixedMtx mtx_buffers[2]; /* 0x28: double-buffered RSP matrices */
    u32 pad_a8[2];              /* 0xA8: unreferenced padding */
    RenderFxOwner *owner_b0;         /* 0xB0: attached owner pointer or -1 sentinel */
} RenderFxTrailNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxTrailNode, life) == 0x08U, "RenderFxTrailNode life mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailNode, pos) == 0x10U, "RenderFxTrailNode pos mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailNode, scale) == 0x1CU, "RenderFxTrailNode scale mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailNode, mtx_buffers) == 0x28U, "RenderFxTrailNode mtx_buffers mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailNode, owner_b0) == 0xB0U, "RenderFxTrailNode owner_b0 mismatch");
#endif

/* Texture asset descriptor embedded in RenderFxTrail. */
typedef struct RenderFxTexAssetDesc {
    s32 rom_addr;
    s32 size;
} RenderFxTexAssetDesc;

/* Active ribbon/trail instance managed in RenderFxContext::trail_pool. */
typedef struct RenderFxTrail {
    struct RenderFxTrail *prev;        /* 0x00: previous trail */
    struct RenderFxTrail *next;        /* 0x04: next trail */
    const RenderFxTrailConfig *config; /* 0x08: trail config descriptor */
    u32 pad_0c[2];                /* 0x0C: unreferenced padding */
    RenderFxTexAssetDesc tex_desc;     /* 0x14: texture asset descriptor */
    RenderFxOwner *owner;              /* 0x1C: owning actor/object */
    s32 owner_sub_id;                  /* 0x20: sub-owner identifier */
    f32 life;                          /* 0x24: remaining active lifetime */
    u32 pad_28[3];                /* 0x28: unreferenced padding */
    s32 tex_index_34;                  /* 0x34: texture ID (-1 if untextured) */
    s32 fixed_frame_38;                /* 0x38: cached random texture frame */
    u32 flags;                         /* 0x3C: trail attachment/render flags */
    u32 pad_40[2];                /* 0x40: unreferenced padding */
    s32 node_count;                    /* 0x48: active node count */
} RenderFxTrail;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxTrail, config) == 0x08U, "RenderFxTrail config mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, tex_desc) == 0x14U, "RenderFxTrail tex_desc mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, owner) == 0x1CU, "RenderFxTrail owner mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, life) == 0x24U, "RenderFxTrail life mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, tex_index_34) == 0x34U, "RenderFxTrail tex_index_34 mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, flags) == 0x3CU, "RenderFxTrail flags mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, node_count) == 0x48U, "RenderFxTrail node_count mismatch");
#endif

/* Subset of global particle/ribbon render context (gRenderState_0107). */
typedef struct RenderFxContext {
    u8 pad_0000[0x7520];   /* 0x0000: unreferenced padding */
    RenderFxTrail *active_head; /* 0x7520: active trail pool list head */
} RenderFxContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxContext, active_head) == 0x7520U, "RenderFxContext active_head mismatch");
#endif

/* Fixed-stride actor slot in gSceneRegistry::actors_e0. */
typedef struct RenderFxSceneActorSlot {
    u8 raw[0x2B0];
} RenderFxSceneActorSlot;

STATIC_ASSERT(sizeof(RenderFxSceneActorSlot) == 0x2B0U, "RenderFxSceneActorSlot size mismatch");

/* Subset of global scene registry (gSceneRegistry). */
typedef struct RenderFxSceneRegistry {
    s32 mode_00;                      /* 0x000: active scene mode */
    u8 pad_04[0xDC];             /* 0x04: unreferenced padding */
    RenderFxSceneActorSlot *actors_e0; /* 0x0E0: contiguous array of 0x2B0-byte actors */
    u32 pad_e4;                  /* 0xE4: unreferenced padding */
    s32 actor_count_e8;               /* 0x0E8: count in actors_e0 */
    u8 pad_ec[0xB0C];            /* 0xEC: unreferenced padding */
    s32 actor_addrs_bf8[0x80];        /* 0xBF8: pointer table of secondary actors */
    s32 actor_count_df8;              /* 0xDF8: count in actor_addrs_bf8 */
} RenderFxSceneRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxSceneRegistry, actors_e0) == 0x0E0U, "RenderFxSceneRegistry actors_e0 mismatch");
STATIC_ASSERT(offsetof(RenderFxSceneRegistry, actor_count_e8) == 0x0E8U, "RenderFxSceneRegistry actor_count_e8 mismatch");
STATIC_ASSERT(offsetof(RenderFxSceneRegistry, actor_addrs_bf8) == 0xBF8U, "RenderFxSceneRegistry actor_addrs_bf8 mismatch");
STATIC_ASSERT(offsetof(RenderFxSceneRegistry, actor_count_df8) == 0xDF8U, "RenderFxSceneRegistry actor_count_df8 mismatch");
#endif

/* Linked animation actor node rooted at gAnimState_0048. */
typedef struct RenderFxAnimActor {
    u8 reserved_00[0x2B0];              /* 0x000: primary actor body */
    u8 sub_actor_2b0[0xA60];            /* 0x2B0: embedded secondary actor body */
    struct RenderFxAnimActor *next_d10; /* 0xD10: next active animation actor */
} RenderFxAnimActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxAnimActor, sub_actor_2b0) == 0x2B0U, "RenderFxAnimActor sub_actor_2b0 mismatch");
STATIC_ASSERT(offsetof(RenderFxAnimActor, next_d10) == 0xD10U, "RenderFxAnimActor next_d10 mismatch");
#endif

/* Descriptor block referenced by actor/effect objects at offset 0x14. */
typedef struct RenderFxEntityDesc {
    s32 type_id; /* 0x00: entity descriptor type id */
} RenderFxEntityDesc;

STATIC_ASSERT(offsetof(RenderFxEntityDesc, type_id) == 0x00U, "RenderFxEntityDesc type_id mismatch");

/* Per-player render/camera context linked from RenderFxActor::player_ctx. */
typedef struct RenderFxPlayerContext {
    u8 pad_00[0x574];  /* 0x00: unreferenced padding */
    void *camera_target;    /* 0x574: camera target/anchor state */
    u8 pad_578[0x24C]; /* 0x578: unreferenced padding */
    u32 dampen_flag_7c4;    /* 0x7C4: non-zero scales impulse vector by 0.1 */
} RenderFxPlayerContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxPlayerContext, camera_target) == 0x574U,
              "RenderFxPlayerContext camera_target mismatch");
STATIC_ASSERT(offsetof(RenderFxPlayerContext, dampen_flag_7c4) == 0x7C4U,
              "RenderFxPlayerContext dampen_flag_7c4 mismatch");
#endif

/* Actor/effect instance passed to particle-effect impact/dispatch callbacks. */
typedef struct RenderFxActor {
    u8 kind;                             /* 0x00: actor/effect kind tag */
    u8 pad_01[3];                   /* 0x01: unreferenced padding */
    Vec3f pos;                           /* 0x04: world position */
    u32 pad_10;                     /* 0x10: unreferenced padding */
    const RenderFxEntityDesc *desc;      /* 0x14: entity descriptor pointer */
    Vec3f vel_18;                        /* 0x18: accumulated velocity/impulse vector */
    u8 pad_24[0x38];                /* 0x24: unreferenced padding */
    f32 yaw;                             /* 0x5C: heading angle in radians */
    f32 y_offset;                        /* 0x60: vertical height baseline offset */
    u8 pad_64[0x1C];                /* 0x64: unreferenced padding */
    s32 slot_80;                         /* 0x80: HUD identifier override for kind 0 */
    u8 pad_84[0x5C];                /* 0x84: unreferenced padding */
    u32 flags_e0;                        /* 0xE0: actor capability/player flags */
    u8 pad_e4[0x1C];                /* 0xE4: unreferenced padding */
    const RenderFxOwnerDesc *desc_100;   /* 0x100: attachment owner descriptor */
    u8 pad_104[0x10];               /* 0x104: unreferenced padding */
    struct RenderFxActor *owner_114;     /* 0x114: parent owner actor */
    u8 pad_118[0x38];               /* 0x118: unreferenced padding */
    u32 flags_150;                       /* 0x150: effect/movement state flags */
    u8 pad_154[0x38];               /* 0x154: unreferenced padding */
    u32 flags_18c;                       /* 0x18C: source FX modifier flags */
    u8 pad_190[0x2C];               /* 0x190: unreferenced padding */
    RenderFxPlayerContext *player_ctx;   /* 0x1BC: player-specific context */
} RenderFxActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxActor, pos) == 0x04U, "RenderFxActor pos mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, desc) == 0x14U, "RenderFxActor desc mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, vel_18) == 0x18U, "RenderFxActor vel_18 mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, yaw) == 0x5CU, "RenderFxActor yaw mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, y_offset) == 0x60U, "RenderFxActor y_offset mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, slot_80) == 0x80U, "RenderFxActor slot_80 mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, flags_e0) == 0xE0U, "RenderFxActor flags_e0 mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, desc_100) == 0x100U, "RenderFxActor desc_100 mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, owner_114) == 0x114U, "RenderFxActor owner_114 mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, flags_150) == 0x150U, "RenderFxActor flags_150 mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, flags_18c) == 0x18CU, "RenderFxActor flags_18c mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, player_ctx) == 0x1BCU, "RenderFxActor player_ctx mismatch");
#endif

/* Mesh hit-result structure populated into gRenderState_0061 or cached in gRenderState_0085. */
typedef struct RenderFxHitInfo {
    u8 pad_00[0x68]; /* 0x00: unreferenced padding */
    f32 scale_68;         /* 0x68: hit attenuation/scale multiplier */
    u32 pad_6c;      /* 0x6C: unreferenced padding */
} RenderFxHitInfo;

STATIC_ASSERT(sizeof(RenderFxHitInfo) == 0x70U, "RenderFxHitInfo size mismatch");
STATIC_ASSERT(offsetof(RenderFxHitInfo, scale_68) == 0x68U, "RenderFxHitInfo scale_68 mismatch");

/* Cached attachment hit state overlaid on gRenderState_0085. */
typedef struct RenderFxHitCache {
    void *target;            /* 0x00: cached target actor pointer */
    u8 pad_04[0x10];    /* 0x04: unreferenced padding */
    s32 state_14;            /* 0x14: -1 when cache entry is invalid */
    RenderFxHitInfo hit_18;  /* 0x18: cached hit info block */
} RenderFxHitCache;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxHitCache, state_14) == 0x14U, "RenderFxHitCache state_14 mismatch");
STATIC_ASSERT(offsetof(RenderFxHitCache, hit_18) == 0x18U, "RenderFxHitCache hit_18 mismatch");
#endif

/* 20-byte world event packet constructed by WorldEvt_Get_0026. */
typedef struct RenderFxWorldEvent {
    u32 words[5];
} RenderFxWorldEvent;

STATIC_ASSERT(sizeof(RenderFxWorldEvent) == 0x14U, "RenderFxWorldEvent size mismatch");

/* Sector output descriptor filled by AnimPose_Update_0171. */
typedef struct RenderFxSectorInfo {
    u16 id;
    u16 flags;
} RenderFxSectorInfo;

/* Gate flag at the base of gWorldState_0098 controlling HUD updates. */
typedef struct RenderFxWorldGate {
    s32 disabled;
} RenderFxWorldGate;

/* Session flag word at the base of gWorldState_0093. */
typedef struct RenderFxSessionFlags {
    u32 flags_00;
} RenderFxSessionFlags;

#endif /* RENDER_PARTICLE_TRAIL_BROADCAST_H */
