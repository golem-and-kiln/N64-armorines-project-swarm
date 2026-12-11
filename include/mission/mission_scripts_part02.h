#ifndef MISSION_MISSION_SCRIPTS_PART02_H
#define MISSION_MISSION_SCRIPTS_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

#define MISSION_MENU_HISTORY_DEPTH       16U
#define MISSION_MENU_NEXT_OFFSET         0x1D0U
#define MISSION_MENU_PREV_OFFSET         0x1D4U
#define MISSION_MENU_BASE_SIZE           0x1E8
#define MISSION_MENU_ITEM_INST_SIZE      0x28
#define MISSION_MENU_ITEM_TYPE_EXTENDED  3
#define MISSION_MENU_ITEM_EXT_BYTES      0x368
#define MISSION_MENU_ALLOC_FLAGS         0x3B
#define MISSION_VIEWPORT_MENU_OFFSET     0x554

/* Menu instance lifecycle states (offset 0x28). */
#define MISSION_MENU_STATE_ACTIVE        2
#define MISSION_MENU_STATE_4             4 /* TODO: state excluded from active menu count in MissionScript_Get_0031 */

/* World state transition byte value checked before marking menus idle (gWorldState_0097 + 0x09). */
#define MISSION_WORLD_TRANSITION_PENDING 2U

typedef struct MissionMenuDesc MissionMenuDesc;
typedef struct MissionMenuInstance MissionMenuInstance;
typedef struct MissionMenuStack MissionMenuStack;

typedef void (*MissionMenuCallbackFn)(MissionMenuInstance *menu, MissionMenuStack *menu_stack);

/* Single 32-bit signed word slot overlaid onto global state buffers. */
typedef struct MissionWordSlot {
    s32 value; /* 0x00: scalar state or active menu count */
} MissionWordSlot;

STATIC_ASSERT(sizeof(MissionWordSlot) == 0x04U,
              "MissionWordSlot size mismatch");

/* Tail of world state block overlaid at gWorldState_0097 (world offsets 0x1D57C..0x1D587). */
typedef struct MissionWorldTransitionState {
    u32 state_id_00;        /* 0x00: current world state ID */
    u32 next_state_id_04;   /* 0x04: target world state ID (aliases gAiState_0052) */
    u8 reserved_08;         /* 0x08: TODO: identify byte at world offset 0x1D584 */
    u8 transition_state_09; /* 0x09: world transition status byte (2 = transition pending) */
    u8 reserved_0a[2];      /* 0x0A: alignment bytes */
} MissionWorldTransitionState;

STATIC_ASSERT(offsetof(MissionWorldTransitionState, state_id_00) == 0x00U,
              "MissionWorldTransitionState state_id_00 mismatch");
STATIC_ASSERT(offsetof(MissionWorldTransitionState, transition_state_09) == 0x09U,
              "MissionWorldTransitionState transition_state_09 mismatch");

/* Static menu item definition entry (stride 0x24) referenced by MissionMenuDesc. */
typedef struct MissionMenuItemDef {
    s16 item_type_00;      /* 0x00: item type code (type 3 allocates 0x368 extra bytes) */
    u8 reserved_02[0x22U]; /* 0x02-0x23: TODO: identify remaining static item definition fields */
} MissionMenuItemDef;

STATIC_ASSERT(sizeof(MissionMenuItemDef) == 0x24U,
              "MissionMenuItemDef size mismatch");

/* Controller latched button fields cleared when dismissing a menu instance. */
typedef struct MissionMenuController {
    u8 reserved_00[0xACU];      /* 0x00-0xAB: TODO: CoreCmdCtrlState fields prior to latched state */
    u32 latched_buttons_held;       /* 0xAC: latched held button mask */
    u32 latched_buttons_pressed;    /* 0xB0: latched pressed button mask */
    u32 latched_buttons_released;   /* 0xB4: latched released button mask */
    u32 latched_buttons_double_tap; /* 0xB8: latched double-tap button mask */
} MissionMenuController;

STATIC_ASSERT(offsetof(MissionMenuController, latched_buttons_held) == 0xACU,
              "MissionMenuController latched_buttons_held mismatch");
STATIC_ASSERT(offsetof(MissionMenuController, latched_buttons_pressed) == 0xB0U,
              "MissionMenuController latched_buttons_pressed mismatch");
STATIC_ASSERT(offsetof(MissionMenuController, latched_buttons_double_tap) == 0xB8U,
              "MissionMenuController latched_buttons_double_tap mismatch");

/* Static menu screen descriptor referencing item definitions and lifecycle callbacks. */
struct MissionMenuDesc {
    const MissionMenuItemDef *item_defs_00; /* 0x00: array of static item definitions (stride 0x24) */
    s16 item_count_04;                      /* 0x04: number of entries in item_defs_00 */
    u16 reserved_06;                        /* 0x06: alignment padding */
    u32 slot_08;                            /* 0x08: TODO: identify descriptor word at 0x08 */
    MissionMenuCallbackFn on_close_0c;      /* 0x0C: optional cleanup callback run when menu closes */
    MissionMenuCallbackFn on_render_10;     /* 0x10: render callback run by MissionScript_Get_0030 */
    void *on_update_14;                     /* 0x14: per-frame update callback */
    u32 slot_18;                            /* 0x18: TODO: identify descriptor word at 0x18 */
    void *slot_1c;                          /* 0x1C: TODO: descriptor pointer returned by MissionScript_Get_0021 */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuDesc, item_count_04) == 0x04U,
              "MissionMenuDesc item_count_04 mismatch");
STATIC_ASSERT(offsetof(MissionMenuDesc, on_close_0c) == 0x0CU,
              "MissionMenuDesc on_close_0c mismatch");
STATIC_ASSERT(offsetof(MissionMenuDesc, on_render_10) == 0x10U,
              "MissionMenuDesc on_render_10 mismatch");
STATIC_ASSERT(offsetof(MissionMenuDesc, slot_1c) == 0x1CU,
              "MissionMenuDesc slot_1c mismatch");
#endif

/* Active runtime menu instance (0x1E8-byte header followed by item instances). */
struct MissionMenuInstance {
    s16 selected_index_00;         /* 0x00: currently highlighted menu item index */
    s16 slot_02;                   /* 0x02: TODO: initialized from desc offset 0x1A */
    s16 slot_04;                   /* 0x04: TODO: initialized from desc offset 0x1C */
    u16 reserved_06;               /* 0x06: alignment padding */
    void *alloc_handle_08;         /* 0x08: Boot_Update_0012 allocation handle freed via Boot_Update_0016 */
    void *items_0c;                /* 0x0C: runtime item array immediately following header */
    s32 item_count_10;             /* 0x10: runtime item count */
    MissionMenuDesc *desc_14;      /* 0x14: menu screen descriptor */
    MissionMenuDesc *prev_desc_18; /* 0x18: parent/previous menu descriptor */
    s32 player_addr_1c;            /* 0x1C: associated player/context address */
    MissionMenuController *ctrl_20;/* 0x20: controller state driving this menu */
    s32 user_data_24;              /* 0x24: screen-specific user data or callback handle */
    s16 state_28;                  /* 0x28: menu lifecycle state (0..4) */
    u16 reserved_2a;               /* 0x2A: alignment padding */
    u8 reserved_2c[0x1A4U];        /* 0x2C-0x1CF: TODO: animation timers and style fields */
    MissionMenuInstance *next_1d0; /* 0x1D0: intrusive list next link (toward head) */
    MissionMenuInstance *prev_1d4; /* 0x1D4: intrusive list prev link (toward tail) */
    u8 reserved_1d8[0x10U];        /* 0x1D8-0x1E7: TODO: trailing header fields */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuInstance) == 0x1E8U,
              "MissionMenuInstance size mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, alloc_handle_08) == 0x08U,
              "MissionMenuInstance alloc_handle_08 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, desc_14) == 0x14U,
              "MissionMenuInstance desc_14 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, player_addr_1c) == 0x1CU,
              "MissionMenuInstance player_addr_1c mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, ctrl_20) == 0x20U,
              "MissionMenuInstance ctrl_20 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, user_data_24) == 0x24U,
              "MissionMenuInstance user_data_24 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, state_28) == 0x28U,
              "MissionMenuInstance state_28 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, next_1d0) == 0x1D0U,
              "MissionMenuInstance next_1d0 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, prev_1d4) == 0x1D4U,
              "MissionMenuInstance prev_1d4 mismatch");
#endif

/* Double-indirected cache allocation handle returned by Boot_Update_0012. */
typedef struct MissionMenuAllocHandle {
    MissionMenuInstance *menu_00; /* 0x00: pointer to allocated menu instance buffer */
} MissionMenuAllocHandle;

/* Saved parent menu entry pushed onto a MissionMenuStack navigation history. */
typedef struct MissionMenuHistoryEntry {
    MissionMenuDesc *menu_desc; /* 0x00: saved parent menu descriptor */
    s32 selected_index;         /* 0x04: saved parent item selection index */
} MissionMenuHistoryEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuHistoryEntry) == 0x08U,
              "MissionMenuHistoryEntry size mismatch");
#endif

/* Menu list manager and downward-growing navigation history stack (0x9C bytes). */
struct MissionMenuStack {
    SwarmListHeader list;                                         /* 0x00: intrusive list of active MissionMenuInstance nodes */
    s16 slot_14;                                                  /* 0x14: TODO: cleared to 0 by MissionScript_Update_0024 */
    u16 reserved_16;                                              /* 0x16: alignment padding */
    MissionMenuHistoryEntry history_entries[MISSION_MENU_HISTORY_DEPTH]; /* 0x18: 16-slot downward-growing navigation history */
    MissionMenuHistoryEntry *history_top_98;                      /* 0x98: pointer to top history entry (&history_entries[16] when empty) */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuStack, slot_14) == 0x14U,
              "MissionMenuStack slot_14 mismatch");
STATIC_ASSERT(offsetof(MissionMenuStack, history_entries) == 0x18U,
              "MissionMenuStack history_entries mismatch");
STATIC_ASSERT(offsetof(MissionMenuStack, history_top_98) == 0x98U,
              "MissionMenuStack history_top_98 mismatch");
#endif

#endif /* MISSION_MISSION_SCRIPTS_PART02_H */
