#ifndef MISSION_MISSION_DIALOGUE_PART01_H
#define MISSION_MISSION_DIALOGUE_PART01_H

#include "common.h"

#define MISSION_PAK_SLOT_COUNT       4U
#define MISSION_PAK_FALLBACK_ITEM_ID 0xD

/* Controller Pak status codes returned by MissionScript_Update_0247. */
#define MISSION_PAK_STATUS_NO_PAK    1U
#define MISSION_PAK_STATUS_CORRUPT   2U
#define MISSION_PAK_STATUS_FULL      3U
#define MISSION_PAK_STATUS_USABLE    4U
#define MISSION_PAK_STATUS_OTHER_DEV 5U

typedef s32 (*MissionPakActionFn)(void);
typedef void (*MissionPakDialogSetupFn)(void *items_raw);
typedef s32 (*MissionPakConfirmFn)(s32 p1, void *p2, s32 p3);
typedef s32 (*MissionPakPollFn)(void *p1, s32 p2);

/* Scalar 32-bit state slot overlaid onto kMissionTable_0658 and kMissionTable_0660. */
typedef struct MissionPakWordSlot {
    s32 value; /* 0x00: active Controller Pak slot index (0..3) or active flag */
} MissionPakWordSlot;

STATIC_ASSERT(sizeof(MissionPakWordSlot) == 0x04U,
              "MissionPakWordSlot size mismatch");

/* Per-slot Controller Pak status array overlaid onto gMissionState_0769. */
typedef struct MissionPakStatusTable {
    u32 status[MISSION_PAK_SLOT_COUNT]; /* 0x00: per-slot pak status code */
} MissionPakStatusTable;

STATIC_ASSERT(sizeof(MissionPakStatusTable) == 0x10U,
              "MissionPakStatusTable size mismatch");

/* Per-slot corrupt-pak dismissal flag array overlaid onto kMissionTable_0656. */
typedef struct MissionPakFlagTable {
    s32 flags[MISSION_PAK_SLOT_COUNT]; /* 0x00: non-zero suppresses repair prompt */
} MissionPakFlagTable;

STATIC_ASSERT(sizeof(MissionPakFlagTable) == 0x10U,
              "MissionPakFlagTable size mismatch");

/* Leading 16-bit item/selection slot updated by MissionText_Update_0004. */
typedef struct MissionMenuCursorSlot {
    s16 item_id_00; /* 0x00: selected menu item ID (set to 0xD if no usable pak) */
} MissionMenuCursorSlot;

STATIC_ASSERT(sizeof(MissionMenuCursorSlot) == 0x02U,
              "MissionMenuCursorSlot size mismatch");

/* Menu navigation stack handle passed to MissionScript_Update_0026. */
typedef struct MissionMenuStack {
    u32 word_00; /* TODO: identify menu stack header word */
} MissionMenuStack;

/* Menu item descriptor (stride 0x28) updated by Controller Pak text callbacks. */
typedef struct MissionMenuItem {
    s32 item_id_00;        /* 0x00: menu item identifier */
    u8 reserved_04[0x10U]; /* TODO: identify menu item fields 0x04-0x13 */
    void *label_ptr_14;    /* 0x14: pointer to localized string pointer slot */
    u8 reserved_18[0x10U]; /* TODO: identify menu item fields 0x18-0x27 */
} MissionMenuItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuItem) == 0x28U,
              "MissionMenuItem size mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, label_ptr_14) == 0x14U,
              "MissionMenuItem label_ptr_14 mismatch");
#endif

/* Active menu context passed to MissionText_Get_0002. */
typedef struct MissionMenuContext {
    u8 reserved_00[0x14U]; /* TODO: identify menu context fields 0x00-0x13 */
    void *menu_desc_14;    /* 0x14: pointer to active menu descriptor */
} MissionMenuContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuContext, menu_desc_14) == 0x14U,
              "MissionMenuContext menu_desc_14 mismatch");
#endif

/* Submenu callback and status block referenced via MissionSubmenu::callbacks_24. */
typedef struct MissionSubmenuCallbacks {
    MissionPakConfirmFn on_confirm_00; /* 0x00: dialog confirm handler */
    u32 reserved_04;                   /* TODO: identify callback slot at 0x04 */
    MissionPakPollFn on_poll_08;       /* 0x08: dialog per-frame status poll handler */
    s32 active_flag_0c;                /* 0x0C: non-zero while repair dialog is active */
} MissionSubmenuCallbacks;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionSubmenuCallbacks, on_confirm_00) == 0x00U,
              "MissionSubmenuCallbacks on_confirm_00 mismatch");
STATIC_ASSERT(offsetof(MissionSubmenuCallbacks, on_poll_08) == 0x08U,
              "MissionSubmenuCallbacks on_poll_08 mismatch");
STATIC_ASSERT(offsetof(MissionSubmenuCallbacks, active_flag_0c) == 0x0CU,
              "MissionSubmenuCallbacks active_flag_0c mismatch");
#endif

/* Submenu instance passed to corrupt-pak polling and repair callbacks. */
typedef struct MissionSubmenu {
    u8 reserved_00[0x0CU];                  /* TODO: identify submenu fields 0x00-0x0B */
    MissionMenuItem *items_0c;              /* 0x0C: submenu item array (stride 0x28) */
    u8 reserved_10[0x14U];                  /* TODO: identify submenu fields 0x10-0x23 */
    MissionSubmenuCallbacks **callbacks_24; /* 0x24: pointer to callback/state block pointer */
} MissionSubmenu;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionSubmenu, items_0c) == 0x0CU,
              "MissionSubmenu items_0c mismatch");
STATIC_ASSERT(offsetof(MissionSubmenu, callbacks_24) == 0x24U,
              "MissionSubmenu callbacks_24 mismatch");
#endif

#endif /* MISSION_MISSION_DIALOGUE_PART01_H */
