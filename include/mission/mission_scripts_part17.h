#ifndef MISSION_MISSION_SCRIPTS_PART17_H
#define MISSION_MISSION_SCRIPTS_PART17_H

#include "common.h"

#define MISSION_PAK_SLOT_COUNT        4U
#define MISSION_PAK_MAX_NOTES         16
#define MISSION_PAK_GAME_NAME_LEN     16
#define MISSION_PAK_GAME_NAME_BUF     17
#define MISSION_PAK_EXT_NAME_BUF      5
#define MISSION_PAK_COMPANY_CODE_LEN  2
#define MISSION_PAK_COMPANY_CODE_BUF  3
#define MISSION_PAK_GAME_CODE_LEN     4
#define MISSION_PAK_GAME_CODE_BUF     5
#define MISSION_PAK_FORMAT_NAME_BUF   24

#define MISSION_MENU_ALLOC_FLAGS      0x3B
#define MISSION_SUBMENU_CB_BYTES      0x10

/* Controller Pak status thresholds returned by MissionScript_Update_0247. */
#define MISSION_PAK_STATUS_CORRUPT    2U
#define MISSION_PAK_STATUS_OTHER_DEV  5U

typedef s32 (*MissionSubmenuConfirmFn)(void);
typedef void (*MissionSubmenuCancelFn)(void);
typedef s32 (*MissionSubmenuPollFn)(void);

/* Scalar 32-bit state slot overlaid onto kMissionTable_0655 / 0658 / 0659 / 0660. */
typedef struct MissionPakWordSlot {
    s32 value; /* 0x00: scalar state flag, pak slot index (0..3), or note index */
} MissionPakWordSlot;

STATIC_ASSERT(sizeof(MissionPakWordSlot) == 0x04U,
              "MissionPakWordSlot size mismatch");

/* Pointer slot overlaid onto kMissionTable_0657. */
typedef struct MissionPakPtrSlot {
    void *ptr; /* 0x00: active localized label pointer */
} MissionPakPtrSlot;

/* Controller Pak note query record populated on the stack by MissionText_Update_0122. */
typedef struct MissionPakNoteInfo {
    s32 is_valid_00;                              /* 0x00: non-zero when note slot is valid */
    char game_name_04[MISSION_PAK_GAME_NAME_BUF]; /* 0x04: 16-byte game name + NUL */
    char ext_name_15[MISSION_PAK_EXT_NAME_BUF];   /* 0x15: 4-byte ext name + NUL */
    u8 reserved_1a[2];                            /* 0x1A: alignment bytes */
    s32 file_size_1c;                             /* 0x1C: note size */
} MissionPakNoteInfo;

STATIC_ASSERT(sizeof(MissionPakNoteInfo) == 0x20U,
              "MissionPakNoteInfo size mismatch");
STATIC_ASSERT(offsetof(MissionPakNoteInfo, game_name_04) == 0x04U,
              "MissionPakNoteInfo game_name_04 mismatch");
STATIC_ASSERT(offsetof(MissionPakNoteInfo, ext_name_15) == 0x15U,
              "MissionPakNoteInfo ext_name_15 mismatch");
STATIC_ASSERT(offsetof(MissionPakNoteInfo, file_size_1c) == 0x1CU,
              "MissionPakNoteInfo file_size_1c mismatch");

/* Localized Controller Pak string table overlaid onto kMissionTable_0034. */
typedef struct MissionPakStringTable {
    char *reserved_00[30];     /* 0x00-0x77: TODO: identify preceding menu string entries */
    char *game_title_78;       /* 0x78: Controller Pak note title ("ARMORINES") */
    char *company_code_7c;     /* 0x7C: N64 company code ("51") */
    char *game_code_80;        /* 0x80: N64 game code ("NARE") */
    char *reserved_84[17];     /* 0x84-0xC7: TODO: identify intermediate menu string entries */
    char *other_game_label_c8; /* 0xC8: fallback label for non-ASCII/unreadable notes ("other game") */
} MissionPakStringTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPakStringTable, game_title_78) == 0x78U,
              "MissionPakStringTable game_title_78 mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, company_code_7c) == 0x7CU,
              "MissionPakStringTable company_code_7c mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, game_code_80) == 0x80U,
              "MissionPakStringTable game_code_80 mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, other_game_label_c8) == 0xC8U,
              "MissionPakStringTable other_game_label_c8 mismatch");
#endif

/* Menu navigation stack handle passed to MissionScript_Update_0002 / 0026. */
typedef struct MissionMenuStack {
    u32 word_00; /* TODO: identify menu stack header word */
} MissionMenuStack;

/* Opaque result pointer wrapper for void* return conversions in menu callbacks. */
typedef struct MissionMenuResult {
    u32 word_00; /* TODO: identify menu callback result payload */
} MissionMenuResult;

/* Menu item descriptor (stride 0x28) updated by Controller Pak dialog setup helpers. */
typedef struct MissionMenuItem {
    u8 reserved_00[0x14U]; /* TODO: identify menu item fields 0x00-0x13 */
    void *label_ptr_14;    /* 0x14: pointer to localized string table entry */
    u8 reserved_18[0x10U]; /* TODO: identify menu item fields 0x18-0x27 */
} MissionMenuItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuItem) == 0x28U,
              "MissionMenuItem size mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, label_ptr_14) == 0x14U,
              "MissionMenuItem label_ptr_14 mismatch");
#endif

/* Submenu callback block (0x10 bytes) allocated per dialog in MissionScript_Update_0261. */
typedef struct MissionSubmenuCallbacks {
    MissionSubmenuConfirmFn on_confirm_00; /* 0x00: dialog confirm handler */
    MissionSubmenuCancelFn on_cancel_04;   /* 0x04: dialog cancel handler */
    MissionSubmenuPollFn on_poll_08;       /* 0x08: dialog per-frame status poll handler */
    s32 active_0c;                         /* 0x0C: non-zero while dialog dismissal check is armed */
} MissionSubmenuCallbacks;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionSubmenuCallbacks) == 0x10U,
              "MissionSubmenuCallbacks size mismatch");
STATIC_ASSERT(offsetof(MissionSubmenuCallbacks, on_confirm_00) == 0x00U,
              "MissionSubmenuCallbacks on_confirm_00 mismatch");
STATIC_ASSERT(offsetof(MissionSubmenuCallbacks, on_cancel_04) == 0x04U,
              "MissionSubmenuCallbacks on_cancel_04 mismatch");
STATIC_ASSERT(offsetof(MissionSubmenuCallbacks, on_poll_08) == 0x08U,
              "MissionSubmenuCallbacks on_poll_08 mismatch");
STATIC_ASSERT(offsetof(MissionSubmenuCallbacks, active_0c) == 0x0CU,
              "MissionSubmenuCallbacks active_0c mismatch");
#endif

/* Double-indirected allocation handle returned by Boot_Update_0012. */
typedef struct MissionSubmenuCallbackHandle {
    MissionSubmenuCallbacks *callbacks; /* 0x00: pointer to active callback block */
} MissionSubmenuCallbackHandle;

/* Submenu instance managed by Controller Pak dialog lifecycle callbacks. */
typedef struct MissionSubmenu {
    u8 reserved_00[0x0CU];                      /* TODO: identify submenu fields 0x00-0x0B */
    MissionMenuItem *items_0c;                  /* 0x0C: submenu item array (stride 0x28) */
    u8 reserved_10[0x14U];                      /* TODO: identify submenu fields 0x10-0x23 */
    MissionSubmenuCallbackHandle *callbacks_24; /* 0x24: allocation handle for callback block */
} MissionSubmenu;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionSubmenu, items_0c) == 0x0CU,
              "MissionSubmenu items_0c mismatch");
STATIC_ASSERT(offsetof(MissionSubmenu, callbacks_24) == 0x24U,
              "MissionSubmenu callbacks_24 mismatch");
#endif

/* Active menu controller context passed to Controller Pak change detection. */
typedef struct MissionMenuContext {
    u8 reserved_00[0x44U];           /* TODO: identify menu context fields 0x00-0x43 */
    MissionMenuStack *menu_stack_44; /* 0x44: active menu navigation stack */
} MissionMenuContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuContext, menu_stack_44) == 0x44U,
              "MissionMenuContext menu_stack_44 mismatch");
#endif

#endif /* MISSION_MISSION_SCRIPTS_PART17_H */
