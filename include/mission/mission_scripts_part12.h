#ifndef MISSION_MISSION_SCRIPTS_PART12_H
#define MISSION_MISSION_SCRIPTS_PART12_H

#include "common.h"

#define MISSION_MENU_ITEM_ENABLED_FLAG  0x01000000U
#define MISSION_CHEAT_PEN_AND_INK       0x0100U

#define MISSION_PASSWORD_LEN            6
#define MISSION_PASSWORD_BUF_SIZE       7
#define MISSION_PASSWORD_RADIX          20U
#define MISSION_PASSWORD_MULTIPLIER     973
#define MISSION_PASSWORD_LEVEL_MAX      20U
#define MISSION_PASSWORD_SLOT0C_MAX     4
#define MISSION_PASSWORD_PLAYER_MODE_MAX 3
#define MISSION_PASSWORD_MODE_FLAG_MAX  2
#define MISSION_PASSWORD_SLOT10_MAX     32
#define MISSION_PASSWORD_MODE_COOP      2
#define MISSION_SESSION_MODE_HARD       0x20U
#define MISSION_MP_MIN_CONTROLLERS      2

#define MISSION_KEYBOARD_FIRST_ITEM     4
#define MISSION_KEYBOARD_ITEM_COUNT     39
#define MISSION_KEYBOARD_COLUMNS        7
#define MISSION_KEYBOARD_EXTRA_FLAGS    1
#define MISSION_KEYBOARD_START_X        100
#define MISSION_KEYBOARD_START_Y        80
#define MISSION_KEYBOARD_COL_STEP       8
#define MISSION_KEYBOARD_ROW_STEP       4
#define MISSION_MENU_ITEM_BASE_FLAGS    0x01800000U
#define MISSION_MENU_ITEM_ROW_FLAGS     0x00010000U
#define MISSION_MENU_ITEM_COL_FLAGS     0x00024000U

/* Single signed 32-bit state slot overlaid on mission data tables. */
typedef struct MissionS32Slot {
    s32 value; /* 0x00: 32-bit signed state value */
} MissionS32Slot;

STATIC_ASSERT(sizeof(MissionS32Slot) == 0x04U,
              "MissionS32Slot size mismatch");

/* Single byte-buffer pointer slot overlaid on kMissionTable_0637 / 0638. */
typedef struct MissionCharBufPtrSlot {
    u8 *buffer; /* 0x00: pointer to active text entry or status buffer */
} MissionCharBufPtrSlot;

/* Callback invoked when the user confirms text entry (registered via MissionScript_Update_0184). */
typedef s32 (*MissionEntrySubmitFn)(void *menu_ctx, s32 menu_stack);

/* Single submit-callback pointer slot overlaid on kMissionTable_0639. */
typedef struct MissionSubmitCallbackSlot {
    MissionEntrySubmitFn callback; /* 0x00: active text-entry submit handler */
} MissionSubmitCallbackSlot;

/* Localized text label pointer slot referenced by menu items. */
typedef struct MissionTextLabelSlot {
    const u8 *text_ptr; /* 0x00: pointer to NUL-terminated character bytes */
} MissionTextLabelSlot;

/* Cheat label table overlaid at kMissionTable_0150 (followed by Pen & Ink ON/OFF slots). */
typedef struct MissionPenAndInkLabelTable {
    u32 prev_label_00;  /* 0x00: preceding cheat label slot (kMissionTable_0150) */
    u32 pen_ink_on_04;  /* 0x04: Pen & Ink ON label slot */
    u32 pen_ink_off_08; /* 0x08: Pen & Ink OFF label slot */
} MissionPenAndInkLabelTable;

STATIC_ASSERT(offsetof(MissionPenAndInkLabelTable, pen_ink_on_04) == 0x04U,
              "MissionPenAndInkLabelTable pen_ink_on_04 mismatch");
STATIC_ASSERT(offsetof(MissionPenAndInkLabelTable, pen_ink_off_08) == 0x08U,
              "MissionPenAndInkLabelTable pen_ink_off_08 mismatch");

/* Dialog string table overlaid at kMissionTable_0113 (followed by invalid-password text). */
typedef struct MissionPasswordErrorTable {
    const char *prev_line_00;   /* 0x00: preceding dialog line pointer (kMissionTable_0113) */
    const char *invalid_msg_04; /* 0x04: invalid password message string */
} MissionPasswordErrorTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPasswordErrorTable, invalid_msg_04) == 0x04U,
              "MissionPasswordErrorTable invalid_msg_04 mismatch");
#endif

/* 6-character NUL-terminated password string buffer. */
typedef struct MissionPasswordBuffer {
    u8 chars[16]; /* 0x00: 6 base-20 password characters plus NUL terminator */
} MissionPasswordBuffer;

/* Status/error text buffer overlaid at gMissionState_0745. */
typedef struct MissionStatusTextBuffer {
    char text[80]; /* 0x00: formatted status text displayed on the password screen */
} MissionStatusTextBuffer;

/* Decoded/encoded 5-field mission password payload (matches CoreCmd_Update_0112 params). */
typedef struct MissionPasswordData {
    s32 level_id;    /* 0x00: mission level index (1..20) */
    s32 mode_flag;   /* 0x04: difficulty/mode flag (0 or 1; 1 when session mode == 0x20) */
    s32 player_mode; /* 0x08: 0/1 = single-player character, 2 = two-player co-op */
    s32 slot_0c;     /* 0x0C: max player carryover byte from entity+0x565 (0..3) */
    s32 slot_10;     /* 0x10: first player carryover bitmask from entity+0x586 (0..31) */
} MissionPasswordData;

STATIC_ASSERT(sizeof(MissionPasswordData) == 0x14U,
              "MissionPasswordData size mismatch");
STATIC_ASSERT(offsetof(MissionPasswordData, mode_flag) == 0x04U,
              "MissionPasswordData mode_flag mismatch");
STATIC_ASSERT(offsetof(MissionPasswordData, player_mode) == 0x08U,
              "MissionPasswordData player_mode mismatch");
STATIC_ASSERT(offsetof(MissionPasswordData, slot_0c) == 0x0CU,
              "MissionPasswordData slot_0c mismatch");
STATIC_ASSERT(offsetof(MissionPasswordData, slot_10) == 0x10U,
              "MissionPasswordData slot_10 mismatch");

/* Text-entry screen configuration passed to MissionScript_Update_0184. */
typedef struct MissionTextEntryConfig {
    u8 *input_buf;                  /* 0x00: active character entry buffer */
    s32 max_buf_size;               /* 0x04: capacity including NUL terminator */
    u8 *status_buf;                 /* 0x08: status/error message buffer */
    MissionEntrySubmitFn submit_cb; /* 0x0C: callback executed on submit */
} MissionTextEntryConfig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionTextEntryConfig) == 0x10U,
              "MissionTextEntryConfig size mismatch");
STATIC_ASSERT(offsetof(MissionTextEntryConfig, max_buf_size) == 0x04U,
              "MissionTextEntryConfig max_buf_size mismatch");
STATIC_ASSERT(offsetof(MissionTextEntryConfig, status_buf) == 0x08U,
              "MissionTextEntryConfig status_buf mismatch");
STATIC_ASSERT(offsetof(MissionTextEntryConfig, submit_cb) == 0x0CU,
              "MissionTextEntryConfig submit_cb mismatch");
#endif

/* Active session state overlaid at gWorldState_0093. */
typedef struct MissionSessionState {
    u32 active_cheats_00;   /* 0x00: active cheat enable bitmask */
    u32 unlocked_cheats_04; /* 0x04: unlocked cheat bitmask (aliases gMissionState_0695) */
    u32 mode_word_08;       /* 0x08: session mode/difficulty word (0x10 or 0x20) */
    u8 reserved_0c[0x0DU];  /* TODO: identify session fields 0x0C-0x18 */
    u8 multiplayer_mode_19; /* 0x19: 0=single-player, 1=multiplayer, 2=co-op */
    u8 reserved_1a[0x58U];  /* TODO: identify session fields 0x1A-0x71 */
    s8 character_flag_72;   /* 0x72: single-player character selection flag */
} MissionSessionState;

STATIC_ASSERT(offsetof(MissionSessionState, mode_word_08) == 0x08U,
              "MissionSessionState mode_word_08 mismatch");
STATIC_ASSERT(offsetof(MissionSessionState, multiplayer_mode_19) == 0x19U,
              "MissionSessionState multiplayer_mode_19 mismatch");
STATIC_ASSERT(offsetof(MissionSessionState, character_flag_72) == 0x72U,
              "MissionSessionState character_flag_72 mismatch");

/* Player entity node iterated via SwarmEntitySlot_GetFirstEntity(&gRenderState_0108). */
typedef struct MissionPasswordEntity {
    u8 reserved_00[0x565U];             /* TODO: identify player entity fields 0x000-0x564 */
    u8 slot_565;                        /* 0x565: mission carryover byte (0..3) */
    u8 reserved_566[0x20U];             /* TODO: identify player entity fields 0x566-0x585 */
    u8 bit_flags_586;                   /* 0x586: 5-bit mission carryover mask (0..31) */
    u8 reserved_587[0x789U];            /* TODO: identify player entity fields 0x587-0xD0F */
    struct MissionPasswordEntity *next; /* 0xD10: intrusive next player entity */
} MissionPasswordEntity;

STATIC_ASSERT(offsetof(MissionPasswordEntity, slot_565) == 0x565U,
              "MissionPasswordEntity slot_565 mismatch");
STATIC_ASSERT(offsetof(MissionPasswordEntity, bit_flags_586) == 0x586U,
              "MissionPasswordEntity bit_flags_586 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPasswordEntity, next) == 0xD10U,
              "MissionPasswordEntity next mismatch");
#endif

/* Menu item descriptor (stride 0x28 on N64). */
typedef struct MissionMenuItem {
    u32 word_00;         /* TODO: identify menu item word at 0x00 */
    u32 word_04;         /* TODO: identify menu item word at 0x04 */
    u32 flags_08;        /* 0x08: menu item state and layout flags */
    s16 pos_x_0c;        /* 0x0C: item X coordinate or column step */
    s16 pos_y_0e;        /* 0x0E: item Y coordinate or row step */
    u32 word_10;         /* TODO: identify menu item word at 0x10 */
    void *label_ptr_14;  /* 0x14: pointer to localized text label slot */
    u8 reserved_18[0x10U]; /* TODO: identify trailing menu item fields 0x18-0x27 */
} MissionMenuItem;

STATIC_ASSERT(offsetof(MissionMenuItem, flags_08) == 0x08U,
              "MissionMenuItem flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, pos_x_0c) == 0x0CU,
              "MissionMenuItem pos_x_0c mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, pos_y_0e) == 0x0EU,
              "MissionMenuItem pos_y_0e mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuItem, label_ptr_14) == 0x14U,
              "MissionMenuItem label_ptr_14 mismatch");
STATIC_ASSERT(sizeof(MissionMenuItem) == 0x28U,
              "MissionMenuItem size mismatch");
#endif

/* Active controller port descriptor referenced by MissionMenuContext::ctrl_20. */
typedef struct MissionControllerSlot {
    s8 port_index_00; /* 0x00: controller port index (0..3) */
} MissionControllerSlot;

/* Menu context passed to password screen setup and submit callbacks. */
typedef struct MissionMenuContext {
    u8 reserved_00[0x0CU];          /* TODO: identify menu context fields 0x00-0x0B */
    MissionMenuItem *items_0c;      /* 0x0C: array of 0x28-byte menu items */
    u8 reserved_10[0x10U];          /* TODO: identify menu context fields 0x10-0x1F */
    MissionControllerSlot *ctrl_20; /* 0x20: active controller slot */
} MissionMenuContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuContext, items_0c) == 0x0CU,
              "MissionMenuContext items_0c mismatch");
STATIC_ASSERT(offsetof(MissionMenuContext, ctrl_20) == 0x20U,
              "MissionMenuContext ctrl_20 mismatch");
#endif

/* Menu navigation stack handle passed to MissionScript_Update_0002. */
typedef struct MissionMenuStack {
    u32 word_00; /* TODO: identify menu stack header word */
} MissionMenuStack;

#endif /* MISSION_MISSION_SCRIPTS_PART12_H */
