#ifndef MISSION_MISSION_STATUS_SELECT_UI_H
#define MISSION_MISSION_STATUS_SELECT_UI_H

#include "common.h"

#define MISSION_OBJECTIVE_SLOTS_PER_MISSION 5
#define MISSION_STATUS_COMPLETE             2U
#define MISSION_OBJECTIVE_STATUS_HIDDEN     3U
#define MISSION_WIDGET_FLAG_VISIBLE         0x01800000U
#define MISSION_WIDGET_STYLE_MASK           0x0000000FU
#define MISSION_WIDGET_STYLE_COMPLETE       8U
#define MISSION_WIDGET_STYLE_INCOMPLETE     9U
#define MISSION_ICON_COMPLETE               0x44E
#define MISSION_ICON_INCOMPLETE             0x450
#define MISSION_STATUS_FLAG_SLOT_COUNT      4
#define MISSION_INDEX_MIN                   1
#define MISSION_INDEX_MAX                   20
#define MISSION_TITLE_LABEL_COUNT           21
#define MISSION_UNLOCK_ALL_FLAG             0x08U

/* Localized text entry whose first word points to the active string bytes. */
typedef struct MissionLocalizedString {
    const char *text; /* 0x00: NUL-terminated text string */
} MissionLocalizedString;

/* Dynamic 0x30-byte mission status/select screen state. */
typedef struct MissionDialogueState {
    void *alloc_handle_00;  /* 0x00: cache allocation handle released on teardown */
    u32 pad_04;            /* 0x04: unreferenced padding */
    s32 top_line_08;        /* 0x08: current top visible line index */
    s32 text_percent_0c;    /* 0x0C: text render percentage */
    f32 scroll_y_10;        /* 0x10: fractional vertical scroll offset */
    s32 secondary_id_14;    /* 0x14: secondary mission/level identifier */
    s32 primary_id_18;      /* 0x18: primary mission/level identifier */
    s32 mission_index_1c;   /* 0x1C: 1-based mission index (1..20) */
    s32 section_index_20;   /* 0x20: derived campaign section index */
    u32 mission_passed_24;  /* 0x24: nonzero selects "mission status" over "mission failed" */
    u32 is_review_mode_28;  /* 0x28: nonzero when viewing mission status in review mode */
    void *desc_2c;          /* 0x2C: static mission briefing descriptor */
} MissionDialogueState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionDialogueState) == 0x30U,
              "MissionDialogueState size mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, secondary_id_14) == 0x14U,
              "MissionDialogueState secondary_id_14 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, primary_id_18) == 0x18U,
              "MissionDialogueState primary_id_18 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, mission_index_1c) == 0x1CU,
              "MissionDialogueState mission_index_1c mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, mission_passed_24) == 0x24U,
              "MissionDialogueState mission_passed_24 mismatch");
#endif

/* Text menu item updated by mission header, title, and objective-row callbacks. */
typedef struct MissionDialogueItem {
    u32 pad_00;                               /* 0x00: unreferenced padding */
    u32 pad_04;                               /* 0x04: unreferenced padding */
    u32 flags_08;                              /* 0x08: item visibility and style flags */
    u32 pad_0c;                               /* 0x0C: unreferenced padding */
    u32 pad_10;                               /* 0x10: unreferenced padding */
    const MissionLocalizedString *label_ptr_14; /* 0x14: pointer to localized text entry */
    u32 pad_18;                               /* 0x18: unreferenced padding */
    s32 slot_index_1c;                         /* 0x1C: objective row slot index (0..4) */
} MissionDialogueItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionDialogueItem, flags_08) == 0x08U,
              "MissionDialogueItem flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueItem, label_ptr_14) == 0x14U,
              "MissionDialogueItem label_ptr_14 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueItem, slot_index_1c) == 0x1CU,
              "MissionDialogueItem slot_index_1c mismatch");
#endif

/* Status-icon menu item updated and drawn for each mission objective row. */
typedef struct MissionStatusIconItem {
    u32 pad_00;    /* 0x00: unreferenced padding */
    u32 pad_04;    /* 0x04: unreferenced padding */
    u32 flags_08;   /* 0x08: item visibility flags */
    u32 pad_0c;    /* 0x0C: unreferenced padding */
    u32 pad_10;    /* 0x10: unreferenced padding */
    s32 icon_id_14; /* 0x14: icon sprite identifier (0x44E complete, 0x450 incomplete) */
} MissionStatusIconItem;

STATIC_ASSERT(offsetof(MissionStatusIconItem, flags_08) == 0x08U,
              "MissionStatusIconItem flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionStatusIconItem, icon_id_14) == 0x14U,
              "MissionStatusIconItem icon_id_14 mismatch");

/* Active mission status/select menu screen context. */
typedef struct MissionDialogueScreen {
    u32 pad_00[3];             /* 0x00: unreferenced padding */
    void *widgets_0c;               /* 0x0C: array of screen widgets */
    s32 widget_count_10;            /* 0x10: number of entries in widgets_0c */
    u32 pad_14;                    /* 0x14: unreferenced padding */
    u32 pad_18;                    /* 0x18: unreferenced padding */
    void *player_ctx_1c;            /* 0x1C: active player context pointer */
    void *ctrl_ctx_20;              /* 0x20: active controller context pointer */
    MissionDialogueState *state_24; /* 0x24: attached 0x30-byte dialogue state */
} MissionDialogueScreen;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionDialogueScreen, state_24) == 0x24U,
              "MissionDialogueScreen state_24 mismatch");
#endif

/* World camera/overlay state buffer overlaid on gWorldState_0088. */
typedef struct MissionWorldCameraState {
    u8 pad_0000[0x1464U];          /* 0x0000: unreferenced padding */
    s32 status_screen_active_1464; /* 0x1464: set to 1 when initializing mission status screen */
} MissionWorldCameraState;

STATIC_ASSERT(offsetof(MissionWorldCameraState, status_screen_active_1464) == 0x1464U,
              "MissionWorldCameraState status_screen_active_1464 mismatch");

/* Render/session state buffer overlaid on gRenderState_0108. */
typedef struct MissionRenderSessionState {
    u8 pad_0000[0x12C4U]; /* 0x0000: unreferenced padding */
    u32 unlock_flags_12c4;     /* 0x12C4: bit 3 (0x08) allows browsing all 20 missions */
} MissionRenderSessionState;

STATIC_ASSERT(offsetof(MissionRenderSessionState, unlock_flags_12c4) == 0x12C4U,
              "MissionRenderSessionState unlock_flags_12c4 mismatch");

/* Player entity progress fields queried when stepping through mission selection. */
typedef struct MissionPlayerProgress {
    u8 pad_000[0x587U]; /* 0x000: unreferenced padding */
    u8 max_mission_587;      /* 0x587: highest unlocked mission number (1..20) */
} MissionPlayerProgress;

STATIC_ASSERT(offsetof(MissionPlayerProgress, max_mission_587) == 0x587U,
              "MissionPlayerProgress max_mission_587 mismatch");

#endif /* MISSION_MISSION_STATUS_SELECT_UI_H */
