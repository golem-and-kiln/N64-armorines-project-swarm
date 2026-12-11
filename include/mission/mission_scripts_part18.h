#ifndef MISSION_MISSION_SCRIPTS_PART18_H
#define MISSION_MISSION_SCRIPTS_PART18_H

#include "common.h"

#define MISSION_PAK_SLOT_COUNT      4U
#define MISSION_PAK_TEXT_CAPACITY   0x30U
#define MISSION_PAK_TOTAL_PAGES     123
#define MISSION_PAK_NOTE_BYTES      0x14
#define MISSION_PAK_ITEM_ID_BASE    8

/* Controller Pak status codes returned by MissionScript_Update_0247. */
#define MISSION_PAK_STATUS_CORRUPT   2U
#define MISSION_PAK_STATUS_READY     3U
#define MISSION_PAK_STATUS_OTHER_DEV 5U

typedef s32 (*MissionPakActionFn)(void);
typedef s32 (*MissionSubmenuConfirmFn)(s32 p1, void *p2, s32 p3);
typedef s32 (*MissionSubmenuPollFn)(void *p1, s32 p2);

/* Scalar 32-bit state slot overlaid onto kMissionTable_0655 / 0658 / 0660. */
typedef struct MissionPakWordSlot {
    s32 value; /* 0x00: scalar state flag or Controller Pak slot index (0..3) */
} MissionPakWordSlot;

STATIC_ASSERT(sizeof(MissionPakWordSlot) == 0x04U,
              "MissionPakWordSlot size mismatch");

/* Pointer slot overlaid onto kMissionTable_0657. */
typedef struct MissionPakPtrSlot {
    void *ptr; /* 0x00: active localized label pointer */
} MissionPakPtrSlot;

/* Per-slot Controller Pak status array overlaid onto gMissionState_0769. */
typedef struct MissionPakStatusTable {
    u32 status[MISSION_PAK_SLOT_COUNT]; /* 0x00: per-slot pak status code */
} MissionPakStatusTable;

STATIC_ASSERT(sizeof(MissionPakStatusTable) == 0x10U,
              "MissionPakStatusTable size mismatch");

/* Per-slot corrupt-pak lock/dismissal flag array overlaid onto kMissionTable_0656. */
typedef struct MissionPakFlagTable {
    s32 flags[MISSION_PAK_SLOT_COUNT]; /* 0x00: non-zero suppresses format prompt */
} MissionPakFlagTable;

STATIC_ASSERT(sizeof(MissionPakFlagTable) == 0x10U,
              "MissionPakFlagTable size mismatch");

/* Formatted Controller Pak menu text buffer overlaid onto gMissionState_0757 / 0760..0762. */
typedef struct MissionPakTextBuffer {
    char text[MISSION_PAK_TEXT_CAPACITY]; /* 0x00: NUL-terminated formatted label */
} MissionPakTextBuffer;

STATIC_ASSERT(sizeof(MissionPakTextBuffer) == 0x30U,
              "MissionPakTextBuffer size mismatch");

/* Localized Controller Pak label string pointer table overlaid onto kMissionTable_0035. */
typedef struct MissionPakLabelTable {
    const char *header_labels_00[4];   /* 0x00-0x0F: TODO: identify header entries 0..3 */
    const char *slot_label_10;         /* 0x10: prefix string for pak slot number */
    const char *reserved_labels_14[3]; /* 0x14-0x1F: TODO: identify label entries 0x14-0x1C */
    const char *pages_count_label_20;  /* 0x20: prefix string for page count from MissionText_Get_0132 */
    const char *pages_needed_label_24; /* 0x24: prefix string for required save page count */
    const char *pages_diff_label_28;   /* 0x28: prefix string for (123 - count) page count */
} MissionPakLabelTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPakLabelTable, slot_label_10) == 0x10U,
              "MissionPakLabelTable slot_label_10 mismatch");
STATIC_ASSERT(offsetof(MissionPakLabelTable, pages_count_label_20) == 0x20U,
              "MissionPakLabelTable pages_count_label_20 mismatch");
STATIC_ASSERT(offsetof(MissionPakLabelTable, pages_needed_label_24) == 0x24U,
              "MissionPakLabelTable pages_needed_label_24 mismatch");
STATIC_ASSERT(offsetof(MissionPakLabelTable, pages_diff_label_28) == 0x28U,
              "MissionPakLabelTable pages_diff_label_28 mismatch");
#endif

/* Menu navigation stack handle passed to MissionScript_Update_0002. */
typedef struct MissionMenuStack {
    u32 word_00; /* TODO: identify menu stack header word */
} MissionMenuStack;

/* Menu descriptor handle stored in gMissionState_0775. */
typedef struct MissionMenuDesc {
    u32 word_00; /* TODO: identify menu descriptor header word */
} MissionMenuDesc;

/* Opaque result pointer wrapper for void* return conversion in MissionScript_Update_0281. */
typedef struct MissionMenuResult {
    u32 word_00; /* TODO: identify menu callback result payload */
} MissionMenuResult;

/* Menu item descriptor (stride 0x28) updated by Controller Pak menu callbacks. */
typedef struct MissionMenuItem {
    s32 item_id_00;        /* 0x00: menu item identifier (pak slots use IDs 8..11) */
    u8 reserved_04[0x10U]; /* TODO: identify menu item fields 0x04-0x13 */
    void *label_ptr_14;    /* 0x14: pointer to localized text pointer slot */
    u8 reserved_18[0x10U]; /* TODO: identify menu item fields 0x18-0x27 */
} MissionMenuItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuItem) == 0x28U,
              "MissionMenuItem size mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, label_ptr_14) == 0x14U,
              "MissionMenuItem label_ptr_14 mismatch");
#endif

/* Submenu callback table referenced by MissionSubmenu::callbacks_24. */
typedef struct MissionSubmenuCallbacks {
    MissionSubmenuConfirmFn on_confirm_00; /* 0x00: dialog confirm handler */
    u32 reserved_04;                       /* TODO: identify callback slot at 0x04 */
    MissionSubmenuPollFn on_poll_08;       /* 0x08: dialog per-frame status poll handler */
} MissionSubmenuCallbacks;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionSubmenuCallbacks, on_confirm_00) == 0x00U,
              "MissionSubmenuCallbacks on_confirm_00 mismatch");
STATIC_ASSERT(offsetof(MissionSubmenuCallbacks, on_poll_08) == 0x08U,
              "MissionSubmenuCallbacks on_poll_08 mismatch");
#endif

/* Submenu instance returned by MissionScript_Update_0002. */
typedef struct MissionSubmenu {
    u8 reserved_00[0x0CU];                  /* TODO: identify submenu fields 0x00-0x0B */
    MissionMenuItem *items_0c;              /* 0x0C: submenu item array (stride 0x28) */
    u8 reserved_10[0x14U];                  /* TODO: identify submenu fields 0x10-0x23 */
    MissionSubmenuCallbacks **callbacks_24; /* 0x24: pointer to callback table pointer */
} MissionSubmenu;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionSubmenu, items_0c) == 0x0CU,
              "MissionSubmenu items_0c mismatch");
STATIC_ASSERT(offsetof(MissionSubmenu, callbacks_24) == 0x24U,
              "MissionSubmenu callbacks_24 mismatch");
#endif

/* Active menu player/controller context passed to Controller Pak menu callbacks. */
typedef struct MissionMenuContext {
    u8 reserved_00[0x20U];           /* TODO: identify menu context fields 0x00-0x1F */
    void *ctrl_20;                   /* 0x20: active controller state pointer */
    u8 reserved_24[0x20U];           /* TODO: identify menu context fields 0x24-0x43 */
    MissionMenuStack *menu_stack_44; /* 0x44: active menu navigation stack */
} MissionMenuContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuContext, ctrl_20) == 0x20U,
              "MissionMenuContext ctrl_20 mismatch");
STATIC_ASSERT(offsetof(MissionMenuContext, menu_stack_44) == 0x44U,
              "MissionMenuContext menu_stack_44 mismatch");
#endif

#endif /* MISSION_MISSION_SCRIPTS_PART18_H */
