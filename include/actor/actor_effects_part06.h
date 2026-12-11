#ifndef ACTOR_EFFECTS_PART06_H
#define ACTOR_EFFECTS_PART06_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_FX_POOL_CAPACITY        24
#define ACTOR_FX_POOL_END             (-1)
#define ACTOR_FX_SCENE_MODE_ACTIVE    4

#define ACTOR_FX_FLAG_BIT_1           0x0002U
#define ACTOR_FX_FLAG_ACTIVE          0x0010U
#define ACTOR_FX_FLAG_MSG_MASK        0x3F00U

#define ACTOR_FX_MSG_TYPE_1           0x0100U
#define ACTOR_FX_MSG_TYPE_2           0x0200U
#define ACTOR_FX_MSG_TYPE_3           0x0400U
#define ACTOR_FX_MSG_TYPE_4           0x0800U
#define ACTOR_FX_MSG_TYPE_5           0x1000U
#define ACTOR_FX_MSG_TYPE_6           0x2000U

#define ACTOR_FX_MSG_ID_TYPE_1_ALT    0x04B5
#define ACTOR_FX_MSG_ID_TYPE_1_BASE   0x04B0
#define ACTOR_FX_MSG_ID_TYPE_2        0x04BA
#define ACTOR_FX_MSG_ID_TYPE_3        0x04C4
#define ACTOR_FX_MSG_ID_TYPE_4        0x04CE
#define ACTOR_FX_MSG_ID_TYPE_5        0x04D8
#define ACTOR_FX_MSG_ID_TYPE_6        0x04E2

#define ACTOR_FX_TIME_DIVISOR_MS      1000
#define ACTOR_FX_TIME_THRESHOLD_MS    5000
#define ACTOR_FX_HUD_ALERT_ID         0x95

#define ACTOR_FX_POS_SCALE            0.0000152587890625f
#define ACTOR_FX_CAM_FOLLOW_DIST      4.0f

#define ACTOR_FX_SUB_MODE_ALT         5U
#define ACTOR_FX_SPECIAL_ACTOR_KIND   0x15
#define ACTOR_FX_STATUS_TOGGLE_MASK   0x00002100U

#define ACTOR_FX_EVENT_MASK_POS       0x00000002U
#define ACTOR_FX_EVENT_MASK_WEAPON    0x00000020U

/* Weighted selection entry in an actor/animation effect pool. */
typedef struct ActorFxWeightedItem {
    s16 item_id;
    s16 weight;
} ActorFxWeightedItem;

STATIC_ASSERT(sizeof(ActorFxWeightedItem) == 0x04U, "ActorFxWeightedItem size mismatch");

/* Weighted random selection pool (max 24 entries + end sentinel). */
typedef struct ActorFxWeightedPool {
    s16 count;
    ActorFxWeightedItem entries[25];
    s16 end_sentinel;
} ActorFxWeightedPool;

STATIC_ASSERT(sizeof(ActorFxWeightedPool) == 0x68U, "ActorFxWeightedPool size mismatch");

/* Per-bone attached effect event entry processed by ActorFx_Update_0077. */
typedef struct ActorFxEventEntry {
    Vec3f local_offset;
    u32 mask;
    u16 bone_idx;
    u16 reserved_12; /* TODO: identify alignment/unused halfword at 0x12 */
} ActorFxEventEntry;

STATIC_ASSERT(sizeof(ActorFxEventEntry) == 0x14U, "ActorFxEventEntry size mismatch");
STATIC_ASSERT(offsetof(ActorFxEventEntry, mask) == 0x0CU, "ActorFxEventEntry mask mismatch");
STATIC_ASSERT(offsetof(ActorFxEventEntry, bone_idx) == 0x10U, "ActorFxEventEntry bone_idx mismatch");

/* Bone sub-table metadata entry fetched from SwarmOffsetTable_GetEntry(..., 1). */
typedef struct ActorFxBoneMeta {
    u8 reserved_00[0x66]; /* TODO: identify fields 0x00-0x65 */
    u8 mode_66;
} ActorFxBoneMeta;

STATIC_ASSERT(offsetof(ActorFxBoneMeta, mode_66) == 0x66U, "ActorFxBoneMeta mode_66 mismatch");

/* Attached weapon/effect object returned by PlayerWep_Stub_0003. */
typedef struct ActorFxWeaponAttachment {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    Vec3f pos_04;
    u32 reserved_10[3]; /* TODO: identify fields 0x10-0x1B */
    u32 active_flag_1c;
    u8 reserved_20[0x20C]; /* TODO: identify fields 0x20-0x22B */
    Vec3f alt_pos_22c;
} ActorFxWeaponAttachment;

STATIC_ASSERT(offsetof(ActorFxWeaponAttachment, pos_04) == 0x04U, "ActorFxWeaponAttachment pos_04 mismatch");
STATIC_ASSERT(offsetof(ActorFxWeaponAttachment, active_flag_1c) == 0x1CU, "ActorFxWeaponAttachment active_flag_1c mismatch");
STATIC_ASSERT(offsetof(ActorFxWeaponAttachment, alt_pos_22c) == 0x22CU, "ActorFxWeaponAttachment alt_pos_22c mismatch");

/* Actor record layout (stride 0x2B0) used by ActorFx_Update_0077 and ActorFx_Update_0078. */
typedef struct ActorFxEventActor {
    u8 reserved_00[0x30]; /* TODO: identify fields 0x00-0x2F */
    Vec3f pos;
    u8 reserved_3c[0x114]; /* TODO: identify fields 0x3C-0x14F */
    u8 weapon_state_150[0x34]; /* TODO: identify fields 0x150-0x183 */
    s8 kind_184;
    u8 reserved_185[0x11F]; /* TODO: identify fields 0x185-0x2A3 */
    u32 event_mask_2a4;
    u32 reserved_2a8[2]; /* TODO: identify fields 0x2A8-0x2AF */
} ActorFxEventActor;

STATIC_ASSERT(sizeof(ActorFxEventActor) == 0x2B0U, "ActorFxEventActor size mismatch");
STATIC_ASSERT(offsetof(ActorFxEventActor, pos) == 0x30U, "ActorFxEventActor pos mismatch");
STATIC_ASSERT(offsetof(ActorFxEventActor, weapon_state_150) == 0x150U, "ActorFxEventActor weapon_state_150 mismatch");
STATIC_ASSERT(offsetof(ActorFxEventActor, kind_184) == 0x184U, "ActorFxEventActor kind_184 mismatch");
STATIC_ASSERT(offsetof(ActorFxEventActor, event_mask_2a4) == 0x2A4U, "ActorFxEventActor event_mask_2a4 mismatch");

/* Effect descriptor passed to ActorFx_Update_0078, ActorFx_Update_0079, and callbacks. */
typedef struct ActorFxDesc {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    u16 actor_idx_04;
    u16 param_06;
    u16 ai_id_08;
    u16 world_id_0a;
    u16 reserved_0c; /* TODO: identify halfword at 0x0C */
    u16 flags_0e;
    u32 reserved_10; /* TODO: identify word at 0x10 */
    u8 render_idx_14;
    u8 table_idx_15;
    u8 handler_idx_16;
    u8 reserved_17; /* TODO: identify byte at 0x17 */
} ActorFxDesc;

STATIC_ASSERT(offsetof(ActorFxDesc, actor_idx_04) == 0x04U, "ActorFxDesc actor_idx_04 mismatch");
STATIC_ASSERT(offsetof(ActorFxDesc, param_06) == 0x06U, "ActorFxDesc param_06 mismatch");
STATIC_ASSERT(offsetof(ActorFxDesc, ai_id_08) == 0x08U, "ActorFxDesc ai_id_08 mismatch");
STATIC_ASSERT(offsetof(ActorFxDesc, world_id_0a) == 0x0AU, "ActorFxDesc world_id_0a mismatch");
STATIC_ASSERT(offsetof(ActorFxDesc, flags_0e) == 0x0EU, "ActorFxDesc flags_0e mismatch");
STATIC_ASSERT(offsetof(ActorFxDesc, render_idx_14) == 0x14U, "ActorFxDesc render_idx_14 mismatch");
STATIC_ASSERT(offsetof(ActorFxDesc, table_idx_15) == 0x15U, "ActorFxDesc table_idx_15 mismatch");
STATIC_ASSERT(offsetof(ActorFxDesc, handler_idx_16) == 0x16U, "ActorFxDesc handler_idx_16 mismatch");

typedef void (*ActorFxMatchFn)(void *actor, void *weapon_state, void *fx);
typedef void (*ActorFxOtherFn)(void *fx);

/* Callback pair in the kActorTable_0048 dispatch sub-tables. */
typedef struct ActorFxHandlerPair {
    ActorFxMatchFn on_match;
    ActorFxOtherFn on_other;
} ActorFxHandlerPair;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorFxHandlerPair) == 0x08U, "ActorFxHandlerPair size mismatch");
#endif

/* Scene registry header read for active scene mode. */
typedef struct ActorFxSceneRegistry {
    s32 mode;
} ActorFxSceneRegistry;

/* Camera message descriptor returned by Camera_Update_0038. */
typedef struct ActorFxCameraMsg {
    u32 reserved_00[16]; /* TODO: identify fields 0x00-0x3F */
    s32 msg_id_40;
} ActorFxCameraMsg;

STATIC_ASSERT(offsetof(ActorFxCameraMsg, msg_id_40) == 0x40U, "ActorFxCameraMsg msg_id_40 mismatch");

/* Render entry holding an s32 parameter in kRenderTable_0018. */
typedef struct ActorFxRenderEntry {
    s32 value;
} ActorFxRenderEntry;

/* Boot table slot holding an s32 parameter in kBootTable_0028. */
typedef struct ActorFxBootSlot {
    s32 value;
} ActorFxBootSlot;

/* Opaque target wrapper for pointer conversions without raw casts. */
typedef struct ActorFxOpaque {
    u32 reserved_00; /* TODO: identify opaque target fields */
} ActorFxOpaque;

#endif /* ACTOR_EFFECTS_PART06_H */
