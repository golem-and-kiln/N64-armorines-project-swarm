#ifndef ACTOR_SLOT_SELECTOR_WHEEL_H
#define ACTOR_SLOT_SELECTOR_WHEEL_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_SLOT_ITEM_COUNT           17
#define ACTOR_SLOT_WHEEL_PRIMARY_LIMIT  14

#define ACTOR_SLOT_ENTITY_ALT_MODE_FLAG 0x00000080U
#define ACTOR_SLOT_DESC_FLAG_NORMAL     0x00000001U
#define ACTOR_SLOT_DESC_FLAG_ALT        0x00000002U
#define ACTOR_SLOT_CMD_FLAG_ENABLED     0x0004U

#define ACTOR_SLOT_CMD_SCALE            0.00390625f
#define ACTOR_SLOT_STATE_VALUE_1        1U
#define ACTOR_SLOT_STATE_VALUE_2        2U

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct ActorSlotFrameTiming {
    u32 pad_00;    /* 0x00: unreferenced padding */
    f32 frame_step; /* 0x04: per-frame delta time */
} ActorSlotFrameTiming;

STATIC_ASSERT(offsetof(ActorSlotFrameTiming, frame_step) == 0x04U,
              "ActorSlotFrameTiming frame_step mismatch");

/* World session header overlaid at gWorldState_0093. */
typedef struct ActorSlotWorldSession {
    u8 pad_00[0x19U]; /* 0x00: unreferenced padding */
    u8 session_flag_19;    /* 0x19: non-zero triggers slot refresh */
} ActorSlotWorldSession;

STATIC_ASSERT(offsetof(ActorSlotWorldSession, session_flag_19) == 0x19U,
              "ActorSlotWorldSession session_flag_19 mismatch");

/* Item/weapon metadata descriptor referenced by kRenderTable_0017. */
typedef struct ActorSlotItemDesc {
    u8 pad_00[0x0CU]; /* 0x00: unreferenced padding */
    s16 linked_slot;       /* 0x0C: prerequisite/linked slot index */
    u16 pad_0e;       /* 0x0E: unreferenced padding */
    u32 pad_10;       /* 0x10: unreferenced padding */
    u32 flags_14;          /* 0x14: availability flags (bits 0 and 1) */
} ActorSlotItemDesc;

STATIC_ASSERT(offsetof(ActorSlotItemDesc, linked_slot) == 0x0CU,
              "ActorSlotItemDesc linked_slot mismatch");
STATIC_ASSERT(offsetof(ActorSlotItemDesc, flags_14) == 0x14U,
              "ActorSlotItemDesc flags_14 mismatch");

/* Single slot entry inside ActorSlotWheel (0x18 bytes). */
typedef struct ActorSlotWheelEntry {
    s32 slot_index;              /* 0x00: item/weapon slot ID */
    ActorSlotItemDesc *item_desc;/* 0x04: descriptor pointer from kRenderTable_0017 */
    s32 available;               /* 0x08: non-zero if slot is selectable */
    f32 weight_0c;               /* 0x0C: entry scalar value copied to selected_value_0c */
    u32 pad_10[2];          /* 0x10: unreferenced padding */
} ActorSlotWheelEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorSlotWheelEntry) == 0x18U, "ActorSlotWheelEntry size mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheelEntry, item_desc) == 0x04U,
              "ActorSlotWheelEntry item_desc mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheelEntry, available) == 0x08U,
              "ActorSlotWheelEntry available mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheelEntry, weight_0c) == 0x0CU,
              "ActorSlotWheelEntry weight_0c mismatch");
#endif

/* Slot selector wheel state passed to ActorSlot_*_0103, 0104, 0106, and 0107. */
typedef struct ActorSlotWheel {
    u32 active;                                       /* 0x00: non-zero while wheel is active */
    f32 timer;                                        /* 0x04: countdown timer decremented by frame_step */
    f32 open_fade_08;                                 /* 0x08: open/fade scalar cleared in ActorSlot_Get_0107 */
    f32 selected_value_0c;                            /* 0x0C: selected entry weight copied from weight_0c */
    u32 pad_10[2];                               /* 0x10: unreferenced padding */
    s32 entry_count;                                  /* 0x18: populated entry count */
    ActorSlotWheelEntry entries[ACTOR_SLOT_ITEM_COUNT]; /* 0x1C: 17 wheel entries */
    s32 selected_entry;                               /* 0x1B4: selected entry index (-1 if unset) */
} ActorSlotWheel;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotWheel, timer) == 0x04U, "ActorSlotWheel timer mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheel, selected_value_0c) == 0x0CU,
              "ActorSlotWheel selected_value_0c mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheel, entry_count) == 0x18U,
              "ActorSlotWheel entry_count mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheel, entries) == 0x1CU, "ActorSlotWheel entries mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheel, selected_entry) == 0x1B4U,
              "ActorSlotWheel selected_entry mismatch");
#endif

/* Player/actor slot ownership and stat state accessed by slot_selector_wheel. */
typedef struct ActorSlotEntityState {
    u8 pad_00[0x400U];                    /* 0x00: unreferenced padding */
    u32 flags_400;                             /* 0x400: mode flags (bit 0x80 selects alt items) */
    u8 pad_404[0x178U];                   /* 0x404: unreferenced padding */
    s32 health_57c;                            /* 0x57C: fixed-point health (> 0 triggers slot refresh) */
    u32 pad_580;                          /* 0x580: unreferenced padding */
    u16 stat_counter_584;                      /* 0x584: scaled 16-bit counter adjusted by ActorSlotCommand */
    u8 pad_586[0x28U];                    /* 0x586: unreferenced padding */
    s8 owned_slots[ACTOR_SLOT_ITEM_COUNT];     /* 0x5AE: non-zero when slot ID is owned */
    u8 pad_5bf[0x15DU];                   /* 0x5BF: unreferenced padding */
    s16 equipped_slot_71c;                     /* 0x71C: currently equipped slot ID */
} ActorSlotEntityState;

STATIC_ASSERT(offsetof(ActorSlotEntityState, flags_400) == 0x400U,
              "ActorSlotEntityState flags_400 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntityState, health_57c) == 0x57CU,
              "ActorSlotEntityState health_57c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntityState, stat_counter_584) == 0x584U,
              "ActorSlotEntityState stat_counter_584 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntityState, owned_slots) == 0x5AEU,
              "ActorSlotEntityState owned_slots mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntityState, equipped_slot_71c) == 0x71CU,
              "ActorSlotEntityState equipped_slot_71c mismatch");

/* Command descriptor passed to ActorSlot_*_0108..0111, 0113..0116, and 0118. */
typedef struct ActorSlotCommand {
    u8 pad_00[6];  /* 0x00: unreferenced padding */
    u16 target_index_06;/* 0x06: index into gActorState_0090 */
    u32 pad_08;    /* 0x08: unreferenced padding */
    u16 amount_0c;      /* 0x0C: fixed-point amount scaled by 1/256 */
    u16 flags_0e;       /* 0x0E: command flags (bit 0x4 enables stat update) */
} ActorSlotCommand;

STATIC_ASSERT(offsetof(ActorSlotCommand, target_index_06) == 0x06U,
              "ActorSlotCommand target_index_06 mismatch");
STATIC_ASSERT(offsetof(ActorSlotCommand, amount_0c) == 0x0CU,
              "ActorSlotCommand amount_0c mismatch");
STATIC_ASSERT(offsetof(ActorSlotCommand, flags_0e) == 0x0EU,
              "ActorSlotCommand flags_0e mismatch");

#endif /* ACTOR_SLOT_SELECTOR_WHEEL_H */
