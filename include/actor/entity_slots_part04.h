#ifndef ACTOR_ENTITY_SLOTS_PART04_H
#define ACTOR_ENTITY_SLOTS_PART04_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_SLOT_ENTITY_STRIDE     0xD18U
#define ACTOR_SLOT_PRIMARY_CAP       0x200
#define ACTOR_SLOT_SECONDARY_CAP     0x80
#define ACTOR_SLOT_STATE_GROUP_CLEAR 0x12
#define ACTOR_SLOT_DIST_MAX          3.4028234663852886e+38f

/* Static descriptor flags referenced by ActorSlotEntity::desc_570. */
typedef struct ActorSlotEntityDesc {
    u8 reserved_00[0x3FU]; /* TODO: identify descriptor fields 0x00-0x3E */
    u8 flag_3f;            /* TODO: confirm completion counter flag checked in ActorSlot_Get_0035 */
    u8 flag_40;            /* TODO: confirm lookup flag checked in ActorSlot_Get_0030 */
} ActorSlotEntityDesc;

STATIC_ASSERT(offsetof(ActorSlotEntityDesc, flag_3f) == 0x3FU,
              "ActorSlotEntityDesc flag_3f mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntityDesc, flag_40) == 0x40U,
              "ActorSlotEntityDesc flag_40 mismatch");

/* Camera context referenced by ActorSlotEntity::camera. */
typedef struct ActorSlotCamera {
    u8 reserved_00[0x24U]; /* TODO: identify camera fields 0x00-0x23 */
    s32 mode_24;           /* 0x24: camera mode tested against 0/1 during slot state updates */
} ActorSlotCamera;

STATIC_ASSERT(offsetof(ActorSlotCamera, mode_24) == 0x24U,
              "ActorSlotCamera mode_24 mismatch");

/* Per-entity effect substate referenced by ActorSlotEntity::substate_658. */
typedef struct ActorSlotSubstate {
    u8 reserved_00[0xC8U]; /* TODO: identify substate fields 0x00-0xC7 */
    s32 cleared_c8;        /* TODO: confirm field cleared to 0 in ActorSlot_Update_0038 */
    u8 reserved_cc[0x6CU]; /* TODO: identify substate fields 0xCC-0x137 */
    u32 fx_pool_138;       /* 0x138: effect pool base passed to ActorFx_Update_0104 */
} ActorSlotSubstate;

STATIC_ASSERT(offsetof(ActorSlotSubstate, cleared_c8) == 0xC8U,
              "ActorSlotSubstate cleared_c8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotSubstate, fx_pool_138) == 0x138U,
              "ActorSlotSubstate fx_pool_138 mismatch");

/* Intrusive actor entity node (stride 0xD18 bytes) stored in ActorSlotContainer. */
typedef struct ActorSlotEntity {
    u32 reserved_00;                  /* TODO: identify header word at 0x000 */
    Vec3f pos;                        /* 0x004: world position used in nearest-entity queries */
    u8 reserved_10[0x50U];            /* TODO: identify fields 0x010-0x05F */
    s32 slot_60;                      /* TODO: confirm field cleared in ActorSlot_Update_0024 */
    u8 reserved_64[0x2ACU];           /* TODO: identify fields 0x064-0x30F */
    s32 slot_310;                     /* TODO: confirm field cleared in ActorSlot_Update_0024 */
    u8 reserved_314[0x25CU];          /* TODO: identify fields 0x314-0x56F */
    const ActorSlotEntityDesc *desc_570; /* 0x570: static entity descriptor */
    ActorSlotCamera *camera;          /* 0x574: associated camera context */
    u32 reserved_578;                 /* TODO: identify field at 0x578 */
    s32 active_57c;                   /* 0x57C: non-zero when entity is active/selectable */
    u8 reserved_580[0xD8U];           /* TODO: identify fields 0x580-0x657 */
    ActorSlotSubstate *substate_658;  /* 0x658: effect substate handle/pointer */
    u8 reserved_65c[0x6B4U];          /* TODO: identify fields 0x65C-0xD0F */
    struct ActorSlotEntity *next;     /* 0xD10: intrusive singly-linked next entity */
    u32 reserved_d14;                 /* TODO: identify trailing link/pad word at 0xD14 */
} ActorSlotEntity;

STATIC_ASSERT(offsetof(ActorSlotEntity, pos) == 0x004U, "ActorSlotEntity pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_60) == 0x060U, "ActorSlotEntity slot_60 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_310) == 0x310U, "ActorSlotEntity slot_310 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotEntity, desc_570) == 0x570U,
              "ActorSlotEntity desc_570 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, camera) == 0x574U, "ActorSlotEntity camera mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, active_57c) == 0x57CU,
              "ActorSlotEntity active_57c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, substate_658) == 0x658U,
              "ActorSlotEntity substate_658 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, next) == 0xD10U, "ActorSlotEntity next mismatch");
STATIC_ASSERT(sizeof(ActorSlotEntity) == ACTOR_SLOT_ENTITY_STRIDE,
              "ActorSlotEntity stride mismatch");
#endif

/* Entity slot container header overlaid on SwarmEntitySlot. */
typedef struct ActorSlotContainer {
    u32 reserved_00;                /* TODO: identify header word at 0x00 */
    ActorSlotEntity *entities_base; /* 0x04: base pointer of entity pool array */
    u32 reserved_08[6];             /* TODO: identify fields 0x08-0x1F */
    ActorSlotEntity *first_entity;  /* 0x20: head of active entity linked list */
    u32 reserved_24[3];             /* TODO: identify fields 0x24-0x2F */
    s32 entity_count;               /* 0x30: target count compared in ActorSlot_Get_0035 */
} ActorSlotContainer;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotContainer, entities_base) == 0x04U,
              "ActorSlotContainer entities_base mismatch");
STATIC_ASSERT(offsetof(ActorSlotContainer, first_entity) == 0x20U,
              "ActorSlotContainer first_entity mismatch");
STATIC_ASSERT(offsetof(ActorSlotContainer, entity_count) == 0x30U,
              "ActorSlotContainer entity_count mismatch");
#endif

/* Render set registry queues populated by ActorSlot_Update_0024. */
typedef struct ActorSlotRenderRegistry {
    u8 reserved_00[0xECU];                         /* TODO: identify fields 0x000-0x0EB */
    ActorSlotEntity *primary_entries[ACTOR_SLOT_PRIMARY_CAP];   /* 0x0EC: primary render queue */
    s32 primary_count;                             /* 0x8EC: primary queue count */
    ActorSlotEntity *secondary_entries[ACTOR_SLOT_SECONDARY_CAP]; /* 0x8F0: secondary queue */
    s32 secondary_count;                           /* 0xAF0: secondary queue count */
} ActorSlotRenderRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotRenderRegistry, primary_entries) == 0x0ECU,
              "ActorSlotRenderRegistry primary_entries mismatch");
STATIC_ASSERT(offsetof(ActorSlotRenderRegistry, primary_count) == 0x8ECU,
              "ActorSlotRenderRegistry primary_count mismatch");
STATIC_ASSERT(offsetof(ActorSlotRenderRegistry, secondary_entries) == 0x8F0U,
              "ActorSlotRenderRegistry secondary_entries mismatch");
STATIC_ASSERT(offsetof(ActorSlotRenderRegistry, secondary_count) == 0xAF0U,
              "ActorSlotRenderRegistry secondary_count mismatch");
#endif

/* World completion state overlaid at gWorldState_0099. */
typedef struct ActorSlotWorldState {
    u8 reserved_00[0x1CU]; /* TODO: identify fields 0x00-0x1B */
    s32 flag_1c;           /* 0x1C: active tracking gate flag */
    s32 flag_20;           /* 0x20: completion latched flag */
    u32 reserved_24;       /* TODO: identify field at 0x24 */
    s32 flag_28;           /* 0x28: activated flag set in ActorSlot_Update_0036 */
} ActorSlotWorldState;

STATIC_ASSERT(offsetof(ActorSlotWorldState, flag_1c) == 0x1CU,
              "ActorSlotWorldState flag_1c mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, flag_20) == 0x20U,
              "ActorSlotWorldState flag_20 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, flag_28) == 0x28U,
              "ActorSlotWorldState flag_28 mismatch");

/* Scalar 32-bit word wrapper for kActorTable_0041 and text-ID pointers. */
typedef struct ActorSlotIntWord {
    s32 value;
} ActorSlotIntWord;

#endif /* ACTOR_ENTITY_SLOTS_PART04_H */
