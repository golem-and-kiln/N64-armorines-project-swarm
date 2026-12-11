#ifndef ACTOR_EFFECTS_PART07_H
#define ACTOR_EFFECTS_PART07_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_FX_CMD_FLAG_SHAKE      0x0004U
#define ACTOR_FX_CMD_FIXED_SCALE     0.00390625f
#define ACTOR_FX_ACTOR_FLAG_MASK_BIT 0x00010000U

#define ACTOR_FX_SCENE_MODE_SKIP_BITSET 4
#define ACTOR_FX_ENTRY_FLAG_BLOCK_A     0x0001U
#define ACTOR_FX_ENTRY_FLAG_ACTIVE      0x0010U
#define ACTOR_FX_ENTRY_FLAG_MASK_11     0x0011U
#define ACTOR_FX_ENTRY_FLAG_LOCKED      0x0020U
#define ACTOR_FX_ENTRY_FLAG_MARKED      0x0040U
#define ACTOR_FX_ENTRY_FLAG_DISPATCHED  0x0080U
#define ACTOR_FX_KIND_POSE_CHECK        0x0AU

/* Command packet passed to ActorFx_Update_0088..0090 and ActorFx_Calc_0093. */
typedef struct ActorFxCommand {
    u8 reserved_00[6]; /* TODO: identify fields 0x00-0x05 */
    s16 param_06;      /* 0x06: HUD/SFX identifier */
    u32 reserved_08;   /* TODO: identify field 0x08 */
    u16 amount_0c;     /* 0x0C: fixed-point scale (1/256 units) */
    u16 flags_0e;      /* 0x0E: command flags (0x4 enables shake update) */
} ActorFxCommand;

STATIC_ASSERT(offsetof(ActorFxCommand, param_06) == 0x06U, "ActorFxCommand param_06 mismatch");
STATIC_ASSERT(offsetof(ActorFxCommand, amount_0c) == 0x0CU, "ActorFxCommand amount_0c mismatch");
STATIC_ASSERT(offsetof(ActorFxCommand, flags_0e) == 0x0EU, "ActorFxCommand flags_0e mismatch");

/* Camera/world state view overlaid at gWorldState_0089 for shake_level at 0xF0. */
typedef struct ActorFxCameraState {
    u8 reserved_00[0xF0U]; /* TODO: identify fields 0x00-0xEF */
    s32 shake_level;       /* 0xF0: camera shake level */
} ActorFxCameraState;

STATIC_ASSERT(offsetof(ActorFxCameraState, shake_level) == 0xF0U,
              "ActorFxCameraState shake_level mismatch");

/* Scene registry header view overlaid at gSceneRegistry. */
typedef struct ActorFxRegistryHeader {
    s32 mode; /* 0x00: active scene mode (4 skips bitset check) */
} ActorFxRegistryHeader;

STATIC_ASSERT(offsetof(ActorFxRegistryHeader, mode) == 0x00U,
              "ActorFxRegistryHeader mode mismatch");

/* Per-actor/per-target effect entry (0x18 bytes) processed by ActorFx_Update_0094..0095. */
typedef struct ActorFxSceneEntry {
    u32 flags_00;      /* 0x00: filter bitmask matched against dispatch args */
    u16 actor_index_04;/* 0x04: index into gActorState_0075 world actor array */
    u16 reserved_06;   /* TODO: identify field 0x06 */
    u16 reserved_08;   /* TODO: identify field 0x08 */
    u16 level_id_0a;   /* 0x0A: level/area ID matched against gActorState_0076 */
    u16 reserved_0c;   /* TODO: identify field 0x0C */
    u16 flags_0e;      /* 0x0E: status flags (0x10/0x11/0x20/0x40/0x80) */
    u8 group_id_10;    /* 0x10: render-set group/refcount slot index */
    u8 reserved_11[4]; /* TODO: identify fields 0x11-0x14 */
    u8 kind_15;        /* 0x15: entry category (0x0A enables sub_kind check) */
    u8 sub_kind_16;    /* 0x16: sub-category (1 triggers pose check) */
    u8 bit_index_17;   /* 0x17: bitset index within scene registry */
} ActorFxSceneEntry;

STATIC_ASSERT(sizeof(ActorFxSceneEntry) == 0x18U, "ActorFxSceneEntry size mismatch");
STATIC_ASSERT(offsetof(ActorFxSceneEntry, actor_index_04) == 0x04U,
              "ActorFxSceneEntry actor_index_04 mismatch");
STATIC_ASSERT(offsetof(ActorFxSceneEntry, level_id_0a) == 0x0AU,
              "ActorFxSceneEntry level_id_0a mismatch");
STATIC_ASSERT(offsetof(ActorFxSceneEntry, flags_0e) == 0x0EU,
              "ActorFxSceneEntry flags_0e mismatch");
STATIC_ASSERT(offsetof(ActorFxSceneEntry, group_id_10) == 0x10U,
              "ActorFxSceneEntry group_id_10 mismatch");
STATIC_ASSERT(offsetof(ActorFxSceneEntry, kind_15) == 0x15U,
              "ActorFxSceneEntry kind_15 mismatch");
STATIC_ASSERT(offsetof(ActorFxSceneEntry, sub_kind_16) == 0x16U,
              "ActorFxSceneEntry sub_kind_16 mismatch");

/* World actor array element (0x2B0-byte stride) indexed from gActorState_0075. */
typedef struct ActorFxWorldActor {
    u8 reserved_00[0xE0U];   /* TODO: identify fields 0x00-0xDF */
    u32 status_flags;        /* 0xE0: actor status bitflags */
    u8 reserved_e4[0x6CU];   /* TODO: identify fields 0xE4-0x14F */
    u32 pose_state_150;      /* 0x150: pose/mount state block */
    u8 reserved_154[0x15CU]; /* TODO: identify fields 0x154-0x2AF */
} ActorFxWorldActor;

STATIC_ASSERT(sizeof(ActorFxWorldActor) == 0x2B0U, "ActorFxWorldActor size mismatch");
STATIC_ASSERT(offsetof(ActorFxWorldActor, status_flags) == 0xE0U,
              "ActorFxWorldActor status_flags mismatch");
STATIC_ASSERT(offsetof(ActorFxWorldActor, pose_state_150) == 0x150U,
              "ActorFxWorldActor pose_state_150 mismatch");

/* Effect descriptor pair specifying channel table indices in gSceneRegistry. */
typedef struct ActorFxTemplateDesc {
    s16 channel_a_index; /* 0x00: packed-table index for channel A */
    s16 channel_b_index; /* 0x02: packed-table index for channel B */
} ActorFxTemplateDesc;

STATIC_ASSERT(sizeof(ActorFxTemplateDesc) == 0x04U, "ActorFxTemplateDesc size mismatch");

/* Runtime state for one actor effect channel (0x0C bytes on 32-bit targets). */
typedef struct ActorFxChannelState {
    void *desc;
    f32 timer;
    f32 value;
} ActorFxChannelState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorFxChannelState) == 0x0CU, "ActorFxChannelState size mismatch");
STATIC_ASSERT(offsetof(ActorFxChannelState, timer) == 0x04U,
              "ActorFxChannelState timer mismatch");
STATIC_ASSERT(offsetof(ActorFxChannelState, value) == 0x08U,
              "ActorFxChannelState value mismatch");
#endif

/* Active/free effect node stored in ActorFxPool (0x3C bytes on 32-bit targets). */
typedef struct ActorFxNode {
    struct ActorFxNode *next;          /* 0x00: intrusive list next */
    struct ActorFxNode *prev;          /* 0x04: intrusive list prev (used for active walk) */
    ActorFxTemplateDesc *template_desc;/* 0x08: template descriptor */
    Vec3f pos;                         /* 0x0C: world-space origin */
    f32 radius;                        /* 0x18: falloff radius (0 = unattenuated) */
    f32 intensity;                     /* 0x1C: peak intensity scale */
    ActorFxChannelState channel_a;     /* 0x20: primary modulation channel */
    ActorFxChannelState channel_b;     /* 0x2C: secondary modulation channel */
    struct ActorFxNode **owner_slot;   /* 0x38: optional back-pointer cleared on expiry */
} ActorFxNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorFxNode) == 0x3CU, "ActorFxNode size mismatch");
STATIC_ASSERT(offsetof(ActorFxNode, template_desc) == 0x08U,
              "ActorFxNode template_desc mismatch");
STATIC_ASSERT(offsetof(ActorFxNode, pos) == 0x0CU, "ActorFxNode pos mismatch");
STATIC_ASSERT(offsetof(ActorFxNode, radius) == 0x18U, "ActorFxNode radius mismatch");
STATIC_ASSERT(offsetof(ActorFxNode, intensity) == 0x1CU, "ActorFxNode intensity mismatch");
STATIC_ASSERT(offsetof(ActorFxNode, channel_a) == 0x20U, "ActorFxNode channel_a mismatch");
STATIC_ASSERT(offsetof(ActorFxNode, channel_b) == 0x2CU, "ActorFxNode channel_b mismatch");
STATIC_ASSERT(offsetof(ActorFxNode, owner_slot) == 0x38U, "ActorFxNode owner_slot mismatch");
#endif

/* Effect node pool holding free and active intrusive list headers and base intensity. */
typedef struct ActorFxPool {
    SwarmListHeader free_list;   /* 0x00 */
    SwarmListHeader active_list; /* 0x14 */
    f32 base_intensity;          /* 0x28: ambient/base effect intensity */
} ActorFxPool;

STATIC_ASSERT(offsetof(ActorFxPool, active_list) == 0x14U, "ActorFxPool active_list mismatch");
STATIC_ASSERT(offsetof(ActorFxPool, base_intensity) == 0x28U,
              "ActorFxPool base_intensity mismatch");

#endif /* ACTOR_EFFECTS_PART07_H */
