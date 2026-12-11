#ifndef RENDER_PARTICLE_FX_PART04_H
#define RENDER_PARTICLE_FX_PART04_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_FX_ACTOR_KIND_PLAYER       1U
#define RENDER_FX_ACTOR_KIND_ATTACH       2U

#define RENDER_FX_DESC_TYPE_PRIMARY       1
#define RENDER_FX_DESC_TYPE_ALT           11

#define RENDER_FX_FLAG_PLAYER_MASK        0x00300000U
#define RENDER_FX_FLAG_FORCE_LOCAL_AIM    0x00400000U
#define RENDER_FX_FLAG_ACTIVE_EFFECT      0x04000000U
#define RENDER_FX_FLAG_SHAKE_SMALL        0x00002000U
#define RENDER_FX_FLAG_SHAKE_LARGE        0x00004000U

#define RENDER_FX_DISPATCH_FLAG_PRIMARY   0x10U
#define RENDER_FX_EVENT_FLAG_MASK         0x00100000U

#define RENDER_FX_HIT_CACHE_INVALID       (-1)
#define RENDER_FX_DL_MODE_DEFAULT         1
#define RENDER_FX_DL_MODE_ALT             3
#define RENDER_FX_DL_MODE_SELECTOR        5

/* Descriptor block referenced by actor/effect objects at offset 0x14. */
typedef struct RenderFxPart04EntityDesc {
    s32 type_id; /* 0x00: entity descriptor type id */
} RenderFxPart04EntityDesc;

STATIC_ASSERT(offsetof(RenderFxPart04EntityDesc, type_id) == 0x00U,
              "RenderFxPart04EntityDesc type_id mismatch");

/* Camera target/transform state linked at offset 0x574 of player context. */
typedef struct RenderFxPart04CameraTarget {
    u8 reserved_00[0x118]; /* 0x00: TODO */
    Vec3f offset_118;      /* 0x118: local offset subtracted in RenderFx_Update_0043 */
} RenderFxPart04CameraTarget;

STATIC_ASSERT(offsetof(RenderFxPart04CameraTarget, offset_118) == 0x118U,
              "RenderFxPart04CameraTarget offset_118 mismatch");

/* Sub-state holding the per-player particle effect pool at offset 0x138. */
typedef struct RenderFxPart04OwnerSubState {
    u8 reserved_00[0x138]; /* 0x00: TODO */
    u8 fx_pool[1];         /* 0x138: per-player particle pool base */
} RenderFxPart04OwnerSubState;

STATIC_ASSERT(offsetof(RenderFxPart04OwnerSubState, fx_pool) == 0x138U,
              "RenderFxPart04OwnerSubState fx_pool mismatch");

/* Per-player render/camera context linked from RenderFxPart04Actor::player_ctx. */
typedef struct RenderFxPart04PlayerContext {
    u8 reserved_00[0x574];                    /* 0x00: TODO */
    RenderFxPart04CameraTarget *camera_target; /* 0x574: camera target/anchor state */
    u8 reserved_578[0xE0];                    /* 0x578: TODO */
    RenderFxPart04OwnerSubState *fx_state;    /* 0x658: particle pool owner sub-state */
    u8 reserved_65c[0xC4];                    /* 0x65C: TODO */
    s32 move_param_720;                       /* 0x720: movement parameter 0 */
    s32 move_param_724;                       /* 0x724: movement parameter 1 */
    s32 move_param_728;                       /* 0x728: movement parameter 2 */
    u8 reserved_72c[0x98];                    /* 0x72C: TODO */
    u32 dampen_flag_7c4;                      /* 0x7C4: non-zero scales effect vector by 0.1 */
} RenderFxPart04PlayerContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxPart04PlayerContext, camera_target) == 0x574U,
              "RenderFxPart04PlayerContext camera_target mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04PlayerContext, fx_state) == 0x658U,
              "RenderFxPart04PlayerContext fx_state mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04PlayerContext, move_param_720) == 0x720U,
              "RenderFxPart04PlayerContext move_param_720 mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04PlayerContext, move_param_724) == 0x724U,
              "RenderFxPart04PlayerContext move_param_724 mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04PlayerContext, move_param_728) == 0x728U,
              "RenderFxPart04PlayerContext move_param_728 mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04PlayerContext, dampen_flag_7c4) == 0x7C4U,
              "RenderFxPart04PlayerContext dampen_flag_7c4 mismatch");
#endif

/* Actor/effect instance passed to particle-effect callbacks in this module. */
typedef struct RenderFxPart04Actor {
    u8 kind;                                    /* 0x00: actor/effect kind tag */
    u8 reserved_01[3];                          /* 0x01: TODO */
    Vec3f pos;                                  /* 0x04: world position */
    u32 reserved_10;                            /* 0x10: TODO */
    const RenderFxPart04EntityDesc *desc;       /* 0x14: entity descriptor pointer */
    Vec3f vel_18;                               /* 0x18: accumulated velocity/impulse vector */
    u8 reserved_24[0x38];                       /* 0x24: TODO */
    f32 yaw;                                    /* 0x5C: heading angle in radians */
    f32 y_offset;                               /* 0x60: vertical height baseline offset */
    u8 reserved_64[0x7C];                       /* 0x64: TODO */
    u32 flags_e0;                               /* 0xE0: actor capability/player flags */
    u8 reserved_e4[0x6C];                       /* 0xE4: TODO */
    u32 flags_150;                              /* 0x150: effect/movement state flags */
    u8 reserved_154[0x38];                      /* 0x154: TODO */
    u32 flags_18c;                              /* 0x18C: source FX modifier flags */
    u8 reserved_190[0x2C];                      /* 0x190: TODO */
    RenderFxPart04PlayerContext *player_ctx;    /* 0x1BC: player-specific context */
} RenderFxPart04Actor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxPart04Actor, pos) == 0x04U, "RenderFxPart04Actor pos mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04Actor, desc) == 0x14U, "RenderFxPart04Actor desc mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04Actor, vel_18) == 0x18U, "RenderFxPart04Actor vel_18 mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04Actor, yaw) == 0x5CU, "RenderFxPart04Actor yaw mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04Actor, y_offset) == 0x60U, "RenderFxPart04Actor y_offset mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04Actor, flags_e0) == 0xE0U, "RenderFxPart04Actor flags_e0 mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04Actor, flags_150) == 0x150U, "RenderFxPart04Actor flags_150 mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04Actor, flags_18c) == 0x18CU, "RenderFxPart04Actor flags_18c mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04Actor, player_ctx) == 0x1BCU, "RenderFxPart04Actor player_ctx mismatch");
#endif

/* Mesh hit-result structure populated into gRenderState_0061 or cached in gRenderState_0085. */
typedef struct RenderFxPart04HitInfo {
    u8 reserved_00[0x68]; /* 0x00: TODO */
    f32 scale_68;         /* 0x68: hit attenuation/scale multiplier */
    u32 trailing_6c;      /* 0x6C: TODO */
} RenderFxPart04HitInfo;

STATIC_ASSERT(sizeof(RenderFxPart04HitInfo) == 0x70U, "RenderFxPart04HitInfo size mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04HitInfo, scale_68) == 0x68U,
              "RenderFxPart04HitInfo scale_68 mismatch");

/* Cached attachment hit state overlaid on gRenderState_0085. */
typedef struct RenderFxPart04HitCache {
    void *target;                  /* 0x00: cached target actor pointer */
    u8 reserved_04[0x10];          /* 0x04: TODO */
    s32 state_14;                  /* 0x14: -1 when cache entry is invalid */
    RenderFxPart04HitInfo hit_18;  /* 0x18: cached hit info block */
} RenderFxPart04HitCache;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxPart04HitCache, state_14) == 0x14U,
              "RenderFxPart04HitCache state_14 mismatch");
STATIC_ASSERT(offsetof(RenderFxPart04HitCache, hit_18) == 0x18U,
              "RenderFxPart04HitCache hit_18 mismatch");
#endif

/* Intrusive camera node in the active camera linked list rooted at gWorldState_0089. */
typedef struct RenderFxPart04CameraNode {
    u32 reserved_00;                        /* 0x00: TODO */
    struct RenderFxPart04CameraNode *next;  /* 0x04: next active camera */
} RenderFxPart04CameraNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxPart04CameraNode, next) == 0x04U,
              "RenderFxPart04CameraNode next mismatch");
#endif

#endif /* RENDER_PARTICLE_FX_PART04_H */
