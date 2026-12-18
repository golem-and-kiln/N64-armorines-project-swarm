#ifndef RENDER_PARTICLE_DECAL_ALERT_EVENTS_H
#define RENDER_PARTICLE_DECAL_ALERT_EVENTS_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_FX_ACTOR_KIND_NONE   0U
#define RENDER_FX_ACTOR_KIND_PLAYER 1U
#define RENDER_FX_ACTOR_KIND_ATTACH 2U

#define RENDER_FX_PLAYER_FLAGS_MASK 0x00300000U
#define RENDER_FX_MASK_20           0x00200000U
#define RENDER_FX_MASK_40           0x00400000U
#define RENDER_FX_MASK_80           0x00800000U

#define RENDER_FX_SESSION_BOOST_BIT 0x00000080U

/* Descriptor block referenced by actor/effect objects at offset 0x14. */
typedef struct RenderFxEntityDesc {
    s32 type_id;        /* 0x00: descriptor type id */
    u8 pad_04[10]; /* 0x04: unreferenced padding */
    s8 slot_0e;         /* 0x0E: sub-slot index matched in RenderFx_Update_0065 */
} RenderFxEntityDesc;

STATIC_ASSERT(offsetof(RenderFxEntityDesc, type_id) == 0x00U, "RenderFxEntityDesc type_id mismatch");
STATIC_ASSERT(offsetof(RenderFxEntityDesc, slot_0e) == 0x0EU, "RenderFxEntityDesc slot_0e mismatch");

/* Sub-state holding the per-player particle effect pool at offset 0x138. */
typedef struct RenderFxOwnerSubState {
    u8 pad_00[0x138]; /* 0x00: unreferenced padding */
    u8 fx_pool[1];         /* 0x138: per-player particle pool base */
} RenderFxOwnerSubState;

STATIC_ASSERT(offsetof(RenderFxOwnerSubState, fx_pool) == 0x138U, "RenderFxOwnerSubState fx_pool mismatch");

/* Per-player render/camera context linked from RenderFxActor::player_ctx. */
typedef struct RenderFxPlayerContext {
    u8 pad_00[0x574];             /* 0x00: unreferenced padding */
    void *camera_target_574;           /* 0x574: camera text target passed to Camera_Update_0036 */
    u8 pad_578[0xE0];             /* 0x578: unreferenced padding */
    RenderFxOwnerSubState *fx_state_658; /* 0x658: particle pool owner sub-state */
} RenderFxPlayerContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxPlayerContext, camera_target_574) == 0x574U,
              "RenderFxPlayerContext camera_target_574 mismatch");
STATIC_ASSERT(offsetof(RenderFxPlayerContext, fx_state_658) == 0x658U,
              "RenderFxPlayerContext fx_state_658 mismatch");
#endif

/* Actor/effect instance passed to kRenderTable_0008 particle-effect callbacks. */
typedef struct RenderFxActor {
    u8 kind;                          /* 0x00: actor/effect kind tag */
    u8 sub_kind;                      /* 0x01: secondary index checked in RenderFx_Update_0066 */
    u8 pad_02[2];                /* 0x02: unreferenced padding */
    Vec3f pos;                        /* 0x04: world position */
    s32 slot_10;                      /* 0x10: animation/model identifier */
    const RenderFxEntityDesc *desc;   /* 0x14: entity descriptor pointer */
    s32 rot_words[3];                 /* 0x18: orientation/rotation components */
    u8 pad_24[0x5C];             /* 0x24: unreferenced padding */
    s32 slot_80;                      /* 0x80: HUD identifier override for kind 0 */
    u8 pad_84[0x5C];             /* 0x84: unreferenced padding */
    u32 flags_e0;                     /* 0xE0: actor capability/player flags */
    u8 pad_e4[0x30];             /* 0xE4: unreferenced padding */
    struct RenderFxActor *owner_114;  /* 0x114: parent owner actor */
    u8 pad_118[0x44];            /* 0x118: unreferenced padding */
    u32 mask_15c;                     /* 0x15C: visibility/event enable bitmask */
    u8 pad_160[0x5C];            /* 0x160: unreferenced padding */
    RenderFxPlayerContext *player_ctx; /* 0x1BC: player-specific render context */
    u8 pad_1c0[0xD8];            /* 0x1C0: unreferenced padding */
    u8 attach_298[1];                 /* 0x298: attachment state passed to Anim_Update_0042 */
    u8 pad_299[11];              /* 0x299: unreferenced padding */
    u32 flags_2a4;                    /* 0x2A4: bitfield toggled by RenderFx_Get_0068/0069 */
} RenderFxActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxActor, pos) == 0x04U, "RenderFxActor pos mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, slot_10) == 0x10U, "RenderFxActor slot_10 mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, desc) == 0x14U, "RenderFxActor desc mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, rot_words) == 0x18U, "RenderFxActor rot_words mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, slot_80) == 0x80U, "RenderFxActor slot_80 mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, flags_e0) == 0xE0U, "RenderFxActor flags_e0 mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, owner_114) == 0x114U, "RenderFxActor owner_114 mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, mask_15c) == 0x15CU, "RenderFxActor mask_15c mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, player_ctx) == 0x1BCU, "RenderFxActor player_ctx mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, attach_298) == 0x298U, "RenderFxActor attach_298 mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, flags_2a4) == 0x2A4U, "RenderFxActor flags_2a4 mismatch");
#endif

/* Camera/world state view rooted at gWorldState_0088. */
typedef struct RenderFxCameraWorldState {
    u8 pad_00[0x40];  /* 0x00: unreferenced padding */
    u8 fallback_target[1]; /* 0x40: default camera text target */
} RenderFxCameraWorldState;

STATIC_ASSERT(offsetof(RenderFxCameraWorldState, fallback_target) == 0x40U,
              "RenderFxCameraWorldState fallback_target mismatch");

/* Entry in kRenderTable_0018 pointing to a camera message value. */
typedef struct RenderFxTextTableEntry {
    s32 value;
} RenderFxTextTableEntry;

/* Gate flag at the base of gWorldState_0098 controlling HUD updates. */
typedef struct RenderFxWorldGate {
    s32 disabled;
} RenderFxWorldGate;

/* Session flag word at the base of gWorldState_0093. */
typedef struct RenderFxSessionFlags {
    u32 flags_00;
} RenderFxSessionFlags;

#endif /* RENDER_PARTICLE_DECAL_ALERT_EVENTS_H */
