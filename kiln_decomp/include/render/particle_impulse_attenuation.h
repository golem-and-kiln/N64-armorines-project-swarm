#ifndef RENDER_PARTICLE_IMPULSE_ATTENUATION_H
#define RENDER_PARTICLE_IMPULSE_ATTENUATION_H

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
typedef struct ParticleImpulseAttenuationEntityDesc {
    s32 type_id; /* 0x00: entity descriptor type id */
} ParticleImpulseAttenuationEntityDesc;

STATIC_ASSERT(offsetof(ParticleImpulseAttenuationEntityDesc, type_id) == 0x00U,
              "ParticleImpulseAttenuationEntityDesc type_id mismatch");

/* Camera target/transform state linked at offset 0x574 of player context. */
typedef struct ParticleImpulseAttenuationCameraTarget {
    u8 pad_00[0x118]; /* 0x00: unreferenced padding */
    Vec3f offset_118;      /* 0x118: local offset subtracted in RenderFx_Update_0043 */
} ParticleImpulseAttenuationCameraTarget;

STATIC_ASSERT(offsetof(ParticleImpulseAttenuationCameraTarget, offset_118) == 0x118U,
              "ParticleImpulseAttenuationCameraTarget offset_118 mismatch");

/* Sub-state holding the per-player particle effect pool at offset 0x138. */
typedef struct ParticleImpulseAttenuationOwnerSubState {
    u8 pad_00[0x138]; /* 0x00: unreferenced padding */
    u8 fx_pool[1];         /* 0x138: per-player particle pool base */
} ParticleImpulseAttenuationOwnerSubState;

STATIC_ASSERT(offsetof(ParticleImpulseAttenuationOwnerSubState, fx_pool) == 0x138U,
              "ParticleImpulseAttenuationOwnerSubState fx_pool mismatch");

/* Per-player render/camera context linked from ParticleImpulseAttenuationActor::player_ctx. */
typedef struct ParticleImpulseAttenuationPlayerContext {
    u8 pad_00[0x574];                    /* 0x00: unreferenced padding */
    ParticleImpulseAttenuationCameraTarget *camera_target; /* 0x574: camera target/anchor state */
    u8 pad_578[0xE0];                    /* 0x578: unreferenced padding */
    ParticleImpulseAttenuationOwnerSubState *fx_state;    /* 0x658: particle pool owner sub-state */
    u8 pad_65c[0xC4];                    /* 0x65C: unreferenced padding */
    s32 move_param_720;                       /* 0x720: movement parameter 0 */
    s32 move_param_724;                       /* 0x724: movement parameter 1 */
    s32 move_param_728;                       /* 0x728: movement parameter 2 */
    u8 pad_72c[0x98];                    /* 0x72C: unreferenced padding */
    u32 dampen_flag_7c4;                      /* 0x7C4: non-zero scales effect vector by 0.1 */
} ParticleImpulseAttenuationPlayerContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationPlayerContext, camera_target) == 0x574U,
              "ParticleImpulseAttenuationPlayerContext camera_target mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationPlayerContext, fx_state) == 0x658U,
              "ParticleImpulseAttenuationPlayerContext fx_state mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationPlayerContext, move_param_720) == 0x720U,
              "ParticleImpulseAttenuationPlayerContext move_param_720 mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationPlayerContext, move_param_724) == 0x724U,
              "ParticleImpulseAttenuationPlayerContext move_param_724 mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationPlayerContext, move_param_728) == 0x728U,
              "ParticleImpulseAttenuationPlayerContext move_param_728 mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationPlayerContext, dampen_flag_7c4) == 0x7C4U,
              "ParticleImpulseAttenuationPlayerContext dampen_flag_7c4 mismatch");
#endif

/* Actor/effect instance passed to particle-effect callbacks in this module. */
typedef struct ParticleImpulseAttenuationActor {
    u8 kind;                                    /* 0x00: actor/effect kind tag */
    u8 pad_01[3];                          /* 0x01: unreferenced padding */
    Vec3f pos;                                  /* 0x04: world position */
    u32 pad_10;                            /* 0x10: unreferenced padding */
    const ParticleImpulseAttenuationEntityDesc *desc;       /* 0x14: entity descriptor pointer */
    Vec3f vel_18;                               /* 0x18: accumulated velocity/impulse vector */
    u8 pad_24[0x38];                       /* 0x24: unreferenced padding */
    f32 yaw;                                    /* 0x5C: heading angle in radians */
    f32 y_offset;                               /* 0x60: vertical height baseline offset */
    u8 pad_64[0x7C];                       /* 0x64: unreferenced padding */
    u32 flags_e0;                               /* 0xE0: actor capability/player flags */
    u8 pad_e4[0x6C];                       /* 0xE4: unreferenced padding */
    u32 flags_150;                              /* 0x150: effect/movement state flags */
    u8 pad_154[0x38];                      /* 0x154: unreferenced padding */
    u32 flags_18c;                              /* 0x18C: source FX modifier flags */
    u8 pad_190[0x2C];                      /* 0x190: unreferenced padding */
    ParticleImpulseAttenuationPlayerContext *player_ctx;    /* 0x1BC: player-specific context */
} ParticleImpulseAttenuationActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationActor, pos) == 0x04U, "ParticleImpulseAttenuationActor pos mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationActor, desc) == 0x14U, "ParticleImpulseAttenuationActor desc mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationActor, vel_18) == 0x18U, "ParticleImpulseAttenuationActor vel_18 mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationActor, yaw) == 0x5CU, "ParticleImpulseAttenuationActor yaw mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationActor, y_offset) == 0x60U, "ParticleImpulseAttenuationActor y_offset mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationActor, flags_e0) == 0xE0U, "ParticleImpulseAttenuationActor flags_e0 mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationActor, flags_150) == 0x150U, "ParticleImpulseAttenuationActor flags_150 mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationActor, flags_18c) == 0x18CU, "ParticleImpulseAttenuationActor flags_18c mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationActor, player_ctx) == 0x1BCU, "ParticleImpulseAttenuationActor player_ctx mismatch");
#endif

/* Mesh hit-result structure populated into gRenderState_0061 or cached in gRenderState_0085. */
typedef struct ParticleImpulseAttenuationHitInfo {
    u8 pad_00[0x68]; /* 0x00: unreferenced padding */
    f32 scale_68;         /* 0x68: hit attenuation/scale multiplier */
    u32 pad_6c;      /* 0x6C: unreferenced padding */
} ParticleImpulseAttenuationHitInfo;

STATIC_ASSERT(sizeof(ParticleImpulseAttenuationHitInfo) == 0x70U, "ParticleImpulseAttenuationHitInfo size mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationHitInfo, scale_68) == 0x68U,
              "ParticleImpulseAttenuationHitInfo scale_68 mismatch");

/* Cached attachment hit state overlaid on gRenderState_0085. */
typedef struct ParticleImpulseAttenuationHitCache {
    void *target;                  /* 0x00: cached target actor pointer */
    u8 pad_04[0x10];          /* 0x04: unreferenced padding */
    s32 state_14;                  /* 0x14: -1 when cache entry is invalid */
    ParticleImpulseAttenuationHitInfo hit_18;  /* 0x18: cached hit info block */
} ParticleImpulseAttenuationHitCache;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationHitCache, state_14) == 0x14U,
              "ParticleImpulseAttenuationHitCache state_14 mismatch");
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationHitCache, hit_18) == 0x18U,
              "ParticleImpulseAttenuationHitCache hit_18 mismatch");
#endif

/* Intrusive camera node in the active camera linked list rooted at gWorldState_0089. */
typedef struct ParticleImpulseAttenuationCameraNode {
    u32 pad_00;                        /* 0x00: unreferenced padding */
    struct ParticleImpulseAttenuationCameraNode *next;  /* 0x04: next active camera */
} ParticleImpulseAttenuationCameraNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ParticleImpulseAttenuationCameraNode, next) == 0x04U,
              "ParticleImpulseAttenuationCameraNode next mismatch");
#endif

#endif /* RENDER_PARTICLE_IMPULSE_ATTENUATION_H */
