#ifndef MISSION_MISSION_SCRIPTS_PART16_H
#define MISSION_MISSION_SCRIPTS_PART16_H

#include "common.h"

#define MISSION_MAX_PLAYERS            4
#define MISSION_PAK_SLOT_COUNT         4U
#define MISSION_PAK_MAX_NOTES          16
#define MISSION_PAK_NOTE_ITEM_BASE     4
#define MISSION_PAK_SLOT_ITEM_BASE     8
#define MISSION_PAK_SAVE_BYTES         0x14
#define MISSION_PAK_GAME_NAME_LEN      16
#define MISSION_PAK_GAME_NAME_BUF      17
#define MISSION_PAK_EXT_NAME_BUF       5
#define MISSION_PAK_EXT_ALLOC_BUF      8
#define MISSION_PAK_COMPANY_CODE_LEN   2
#define MISSION_PAK_COMPANY_CODE_BUF   3
#define MISSION_PAK_GAME_CODE_LEN      4
#define MISSION_PAK_GAME_CODE_BUF      5
#define MISSION_PAK_FORMAT_NAME_BUF    24
#define MISSION_PAK_NOTE_LINE_STRIDE   40U
#define MISSION_PAK_SLOT_LINE_STRIDE   50U
#define MISSION_PAK_TEXT_BUF_SIZE      48U

#define MISSION_PAK_ERR_CORRUPT        (-1)
#define MISSION_PAK_ERR_REMOVED        (-2)

/* Controller Pak status codes returned by MissionScript_Update_0247. */
#define MISSION_PAK_STATUS_NO_CTRL     0U
#define MISSION_PAK_STATUS_NO_PAK      1U
#define MISSION_PAK_STATUS_CORRUPT     2U
#define MISSION_PAK_STATUS_FULL        3U
#define MISSION_PAK_STATUS_USABLE      4U
#define MISSION_PAK_STATUS_OTHER_DEV   5U

/* Controller Pak note list modes stored in kMissionTable_0655. */
#define MISSION_PAK_LIST_MODE_SAVE     0
#define MISSION_PAK_LIST_MODE_DELETE   1
#define MISSION_PAK_LIST_MODE_LOAD     2

/* Multiplayer game type values stored in gWorldState_0096. */
#define MISSION_GAME_TYPE_DEATHMATCH   0U
#define MISSION_GAME_TYPE_RACE_WARS    1U
#define MISSION_GAME_TYPE_CTF          2U
#define MISSION_GAME_TYPE_KING_OF_HILL 3U
#define MISSION_GAME_TYPE_BUG_BALL     4U

#define MISSION_SAVE_MODE_COOP         2
#define MISSION_COOP_MIN_CONTROLLERS   2
#define MISSION_MENU_ITEM_ENABLED_FLAG 0x01000000U
#define MISSION_CTRL_BTN_REFRESH_PAK   0x2000U

#define MISSION_DIALOG_LINE_FIRST      3
#define MISSION_DIALOG_LINE_LIMIT      8

typedef void (*MissionPakStatusPromptFn)(u32 pak_status, void *items_raw);

/* Sorted 4-player ranking order overlaid at gMissionState_0753. */
typedef struct MissionPlayerRankOrder {
    s32 player_indices[MISSION_MAX_PLAYERS]; /* 0x00: player indices ordered by descending score */
} MissionPlayerRankOrder;

STATIC_ASSERT(sizeof(MissionPlayerRankOrder) == 0x10U,
              "MissionPlayerRankOrder size mismatch");

/* 4-entry table of localized label pointers overlaid at kMissionTable_0653 / 0654 / 0661 / 0662. */
typedef struct MissionLabelPtrTable {
    void *entries[MISSION_MAX_PLAYERS]; /* 0x00: localized label or string pointers */
} MissionLabelPtrTable;

/* 4-entry table of localized C-string pointers overlaid at kMissionTable_0661 / 0662. */
typedef struct MissionStringPtrTable {
    const char *entries[MISSION_MAX_PLAYERS]; /* 0x00: NUL-terminated label strings */
} MissionStringPtrTable;

/* Post-match multiplayer summary screen descriptors overlaid onto gMissionState_0590. */
typedef struct MissionPostMatchMenuBlock {
    u8 reserved_000[0x520U];          /* TODO: identify preceding menu data 0x000-0x51F */
    u8 deathmatch_summary_520[0x3D8U]; /* 0x520: Deathmatch / Race Wars / Bug Ball summary */
    u8 ctf_summary_8f8[0x1E4U];       /* 0x8F8: Capture the Flag summary */
    u8 koth_summary_adc[0x30U];       /* 0xADC: King of the Hill summary */
} MissionPostMatchMenuBlock;

STATIC_ASSERT(offsetof(MissionPostMatchMenuBlock, deathmatch_summary_520) == 0x520U,
              "MissionPostMatchMenuBlock deathmatch_summary_520 mismatch");
STATIC_ASSERT(offsetof(MissionPostMatchMenuBlock, ctf_summary_8f8) == 0x8F8U,
              "MissionPostMatchMenuBlock ctf_summary_8f8 mismatch");
STATIC_ASSERT(offsetof(MissionPostMatchMenuBlock, koth_summary_adc) == 0xADCU,
              "MissionPostMatchMenuBlock koth_summary_adc mismatch");

/* Scalar 32-bit state slot overlaid onto kMissionTable_0629 / 0655 / 0658 / 0659 / 0660. */
typedef struct MissionPakWordSlot {
    s32 value; /* 0x00: port/slot index, note index, list mode, or active flag */
} MissionPakWordSlot;

STATIC_ASSERT(sizeof(MissionPakWordSlot) == 0x04U,
              "MissionPakWordSlot size mismatch");

/* Per-slot Controller Pak status array overlaid onto gMissionState_0769. */
typedef struct MissionPakStatusTable {
    u32 status[MISSION_PAK_SLOT_COUNT]; /* 0x00: per-slot Controller Pak status code */
} MissionPakStatusTable;

STATIC_ASSERT(sizeof(MissionPakStatusTable) == 0x10U,
              "MissionPakStatusTable size mismatch");

/* Per-slot corrupt-pak dismissal flag array overlaid onto kMissionTable_0656. */
typedef struct MissionPakFlagTable {
    s32 flags[MISSION_PAK_SLOT_COUNT]; /* 0x00: non-zero when repair prompt was dismissed */
} MissionPakFlagTable;

STATIC_ASSERT(sizeof(MissionPakFlagTable) == 0x10U,
              "MissionPakFlagTable size mismatch");

/* Save payload (0x14 bytes) overlaid onto gMissionState_0765. */
typedef struct MissionSaveData {
    s32 level_id_00;    /* 0x00: saved mission index */
    s32 difficulty_04;  /* 0x04: saved difficulty index (gMissionState_0766) */
    s32 player_mode_08; /* 0x08: saved character/co-op mode (gMissionState_0767) */
    s32 slot_0c;        /* 0x0C: carryover progress word */
    s32 slot_10;        /* 0x10: player flags word */
} MissionSaveData;

STATIC_ASSERT(sizeof(MissionSaveData) == 0x14U,
              "MissionSaveData size mismatch");
STATIC_ASSERT(offsetof(MissionSaveData, player_mode_08) == 0x08U,
              "MissionSaveData player_mode_08 mismatch");

/* Formatted dynamic text buffer overlaid onto gMissionState_0768 / 0770 / 0771 / 0772. */
typedef struct MissionTextBuffer {
    char text[MISSION_PAK_TEXT_BUF_SIZE]; /* 0x00: NUL-terminated formatted text */
} MissionTextBuffer;

/* 16-entry formatted note text table overlaid onto gMissionState_0758. */
typedef struct MissionPakNoteTextTable {
    char lines[MISSION_PAK_MAX_NOTES][MISSION_PAK_NOTE_LINE_STRIDE]; /* 0x00: 16x40 note rows */
} MissionPakNoteTextTable;

STATIC_ASSERT(sizeof(MissionPakNoteTextTable) == 0x280U,
              "MissionPakNoteTextTable size mismatch");

/* 16-entry note label pointer table overlaid onto gMissionState_0759. */
typedef struct MissionPakNoteLabelTable {
    void *entries[MISSION_PAK_MAX_NOTES]; /* 0x00: per-note localized string pointer slots */
} MissionPakNoteLabelTable;

/* 4-entry formatted Controller Pak slot status text table overlaid onto gMissionState_0763. */
typedef struct MissionPakSlotTextTable {
    char lines[MISSION_PAK_SLOT_COUNT][MISSION_PAK_SLOT_LINE_STRIDE]; /* 0x00: 4x50 status rows */
} MissionPakSlotTextTable;

STATIC_ASSERT(sizeof(MissionPakSlotTextTable) == 0xC8U,
              "MissionPakSlotTextTable size mismatch");

/* 4-entry Controller Pak slot label pointer table overlaid onto gMissionState_0764. */
typedef struct MissionPakSlotLabelTable {
    void *entries[MISSION_PAK_SLOT_COUNT]; /* 0x00: per-slot localized string pointer slots */
} MissionPakSlotLabelTable;

/* Controller Pak note query record populated on the stack by MissionText_Update_0122. */
typedef struct MissionPakNoteInfo {
    s32 is_valid_00;                              /* 0x00: non-zero when note slot is valid */
    char game_name_04[MISSION_PAK_GAME_NAME_BUF]; /* 0x04: 16-byte game name + NUL */
    char ext_name_15[MISSION_PAK_EXT_NAME_BUF];   /* 0x15: 4-byte ext name + NUL */
    u8 reserved_1a[2];                            /* 0x1A: alignment bytes */
    s32 file_size_1c;                             /* 0x1C: note size in pages */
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
    char *game_title_78;       /* 0x78: Controller Pak note title */
    char *company_code_7c;     /* 0x7C: N64 company code */
    char *game_code_80;        /* 0x80: N64 game code */
    char *reserved_84[5];      /* 0x84-0x97: TODO: identify intermediate string entries */
    char *controller_label_98; /* 0x98: controller port prefix label */
    char *reserved_9c[5];      /* 0x9C-0xAF: TODO: identify intermediate string entries */
    char *status_corrupt_b0;   /* 0xB0: status text for corrupt pak (status 2 / default) */
    char *status_full_b4;      /* 0xB4: status text for full pak (status 3) */
    char *status_no_pak_b8;    /* 0xB8: status text for missing pak (status 1) */
    char *status_ready_bc;     /* 0xBC: status text for usable pak (status 4) */
    char *status_no_ctrl_c0;   /* 0xC0: status text for disconnected controller (status 0) */
    char *status_other_dev_c4; /* 0xC4: status text for unsupported accessory (status 5) */
    char *other_game_label_c8; /* 0xC8: fallback label for non-ASCII note names */
} MissionPakStringTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPakStringTable, game_title_78) == 0x78U,
              "MissionPakStringTable game_title_78 mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, company_code_7c) == 0x7CU,
              "MissionPakStringTable company_code_7c mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, game_code_80) == 0x80U,
              "MissionPakStringTable game_code_80 mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, controller_label_98) == 0x98U,
              "MissionPakStringTable controller_label_98 mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, status_corrupt_b0) == 0xB0U,
              "MissionPakStringTable status_corrupt_b0 mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, status_full_b4) == 0xB4U,
              "MissionPakStringTable status_full_b4 mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, status_no_pak_b8) == 0xB8U,
              "MissionPakStringTable status_no_pak_b8 mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, status_ready_bc) == 0xBCU,
              "MissionPakStringTable status_ready_bc mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, status_no_ctrl_c0) == 0xC0U,
              "MissionPakStringTable status_no_ctrl_c0 mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, status_other_dev_c4) == 0xC4U,
              "MissionPakStringTable status_other_dev_c4 mismatch");
STATIC_ASSERT(offsetof(MissionPakStringTable, other_game_label_c8) == 0xC8U,
              "MissionPakStringTable other_game_label_c8 mismatch");
#endif

/* Player entity record returned by SwarmEntitySlot_GetFirstEntity(&gRenderState_0108). */
typedef struct MissionPlayerEntity {
    u8 reserved_000[0x587U]; /* TODO: identify player entity fields 0x000-0x586 */
    u8 level_id_587;         /* 0x587: active level ID for save payload generation */
} MissionPlayerEntity;

STATIC_ASSERT(offsetof(MissionPlayerEntity, level_id_587) == 0x587U,
              "MissionPlayerEntity level_id_587 mismatch");

/* Controller input record referenced via MissionMenuInstance::ctrl_20. */
typedef struct MissionControllerState {
    s8 port_id_00;          /* 0x00: active controller port index */
    u8 reserved_01[0xAFU];  /* TODO: identify controller fields 0x01-0xAF */
    u32 buttons_pressed_b0; /* 0xB0: button press bitmask */
} MissionControllerState;

STATIC_ASSERT(offsetof(MissionControllerState, buttons_pressed_b0) == 0xB0U,
              "MissionControllerState buttons_pressed_b0 mismatch");

/* Menu navigation stack handle passed to MissionScript_Update_0002. */
typedef struct MissionMenuStack {
    u32 word_00; /* TODO: identify menu stack header word */
} MissionMenuStack;

/* Submenu callback block (0x10 bytes) referenced via MissionMenuInstance::callbacks_24. */
typedef struct MissionSubmenuCallbacks {
    void *on_confirm_00; /* 0x00: dialog confirm callback */
    void *on_cancel_04;  /* 0x04: dialog cancel callback */
    void *on_poll_08;    /* 0x08: dialog per-frame status poll callback */
    s32 active_0c;       /* 0x0C: non-zero while dialog dismissal check is armed */
} MissionSubmenuCallbacks;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionSubmenuCallbacks) == 0x10U,
              "MissionSubmenuCallbacks size mismatch");
STATIC_ASSERT(offsetof(MissionSubmenuCallbacks, on_confirm_00) == 0x00U,
              "MissionSubmenuCallbacks on_confirm_00 mismatch");
STATIC_ASSERT(offsetof(MissionSubmenuCallbacks, on_poll_08) == 0x08U,
              "MissionSubmenuCallbacks on_poll_08 mismatch");
#endif

/* Double-indirected callback allocation handle stored at MissionMenuInstance::callbacks_24. */
typedef struct MissionSubmenuCallbackHandle {
    MissionSubmenuCallbacks *callbacks; /* 0x00: pointer to active callback block */
} MissionSubmenuCallbackHandle;

struct MissionMenuInstance;

/* Menu item descriptor (stride 0x28) updated by rank, note, and slot callbacks. */
typedef struct MissionMenuItem {
    s32 item_id_00;                       /* 0x00: menu item identifier */
    u32 reserved_04;                      /* TODO: identify menu item word at 0x04 */
    u32 flags_08;                         /* 0x08: menu item status/enable flags */
    u32 reserved_0c[2];                   /* TODO: identify menu item words 0x0C-0x13 */
    void *label_ptr_14;                   /* 0x14: pointer to localized string table entry */
    u32 reserved_18[3];                   /* TODO: identify menu item words 0x18-0x23 */
    struct MissionMenuInstance *owner_24; /* 0x24: owning menu instance */
} MissionMenuItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuItem) == 0x28U,
              "MissionMenuItem size mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, flags_08) == 0x08U,
              "MissionMenuItem flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, label_ptr_14) == 0x14U,
              "MissionMenuItem label_ptr_14 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, owner_24) == 0x24U,
              "MissionMenuItem owner_24 mismatch");
#endif

/* Menu / submenu instance used by Controller Pak dialogs and slot selectors. */
typedef struct MissionMenuInstance {
    s16 selected_item_00;                       /* 0x00: currently highlighted menu item ID */
    u16 reserved_02;                            /* TODO: identify menu halfword at 0x02 */
    u32 reserved_04[2];                         /* TODO: identify menu words 0x04-0x0B */
    MissionMenuItem *items_0c;                  /* 0x0C: menu item array (stride 0x28) */
    u32 reserved_10;                            /* TODO: identify menu word at 0x10 */
    void *menu_desc_14;                         /* 0x14: active menu descriptor pointer */
    u32 reserved_18[2];                         /* TODO: identify menu words 0x18-0x1F */
    MissionControllerState *ctrl_20;            /* 0x20: active controller state pointer */
    MissionSubmenuCallbackHandle *callbacks_24; /* 0x24: dialog callback allocation handle */
    u32 reserved_28[7];                         /* TODO: identify menu words 0x28-0x43 */
    MissionMenuStack *menu_stack_44;            /* 0x44: active menu navigation stack */
} MissionMenuInstance;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuInstance, items_0c) == 0x0CU,
              "MissionMenuInstance items_0c mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, menu_desc_14) == 0x14U,
              "MissionMenuInstance menu_desc_14 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, ctrl_20) == 0x20U,
              "MissionMenuInstance ctrl_20 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, callbacks_24) == 0x24U,
              "MissionMenuInstance callbacks_24 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, menu_stack_44) == 0x44U,
              "MissionMenuInstance menu_stack_44 mismatch");
#endif

#endif /* MISSION_MISSION_SCRIPTS_PART16_H */
