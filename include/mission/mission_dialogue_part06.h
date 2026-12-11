#ifndef MISSION_MISSION_DIALOGUE_PART06_H
#define MISSION_MISSION_DIALOGUE_PART06_H

#include "common.h"

#define MISSION_BRIEFING_SECTION_COUNT    5
#define MISSION_BRIEFING_ID_STRIDE        1000
#define MISSION_BRIEFING_INIT_TOP_LINE    (-8)
#define MISSION_BRIEFING_FULL_PERCENT     100
#define MISSION_BRIEFING_FLAG_SLOT_COUNT  4
#define MISSION_BRIEFING_TARGET_WIDGET_ID 0x387
#define MISSION_BRIEFING_WIDGET_FLAG_20   0x20U

#define MISSION_BRIEFING_MODE_0           0
#define MISSION_BRIEFING_MODE_1           1

#define MISSION_BRIEFING_LINE_BASE_Y      120
#define MISSION_BRIEFING_LINE_STEP_Y      10

/* Single 32-bit signed word slot overlaid on global byte buffers. */
typedef struct MissionBriefingWordSlot {
    s32 value; /* 0x00: 32-bit integer value */
} MissionBriefingWordSlot;

STATIC_ASSERT(sizeof(MissionBriefingWordSlot) == 0x04U,
              "MissionBriefingWordSlot size mismatch");

/* Localized text entry whose first word points to the active string bytes. */
typedef struct MissionLocalizedString {
    const u8 *text; /* 0x00: NUL-terminated text bytes */
} MissionLocalizedString;

/* Static per-campaign mission briefing descriptor table (0x54 bytes on N64). */
typedef struct MissionBriefingDesc {
    void *title_labels_00[MISSION_BRIEFING_SECTION_COUNT];    /* 0x00: per-section title label slots */
    void *subtitle_labels_14[MISSION_BRIEFING_SECTION_COUNT]; /* 0x14: per-section subtitle label slots */
    void *header_label_28;                                    /* 0x28: shared briefing header label slot */
    MissionLocalizedString **line_tables_2c[MISSION_BRIEFING_SECTION_COUNT]; /* 0x2C: per-section line pointer arrays */
    u16 line_counts_40[MISSION_BRIEFING_SECTION_COUNT];       /* 0x40: per-section line counts */
    u16 reserved_4a;                                          /* 0x4A: TODO: identify alignment halfword */
    s32 use_primary_id_4c;                                    /* 0x4C: nonzero selects primary_id_18 for section index */
    s32 next_screen_mode_50;                                  /* 0x50: next briefing screen selector (0, 1, or other) */
} MissionBriefingDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionBriefingDesc) == 0x54U,
              "MissionBriefingDesc size mismatch");
STATIC_ASSERT(offsetof(MissionBriefingDesc, subtitle_labels_14) == 0x14U,
              "MissionBriefingDesc subtitle_labels_14 mismatch");
STATIC_ASSERT(offsetof(MissionBriefingDesc, header_label_28) == 0x28U,
              "MissionBriefingDesc header_label_28 mismatch");
STATIC_ASSERT(offsetof(MissionBriefingDesc, line_tables_2c) == 0x2CU,
              "MissionBriefingDesc line_tables_2c mismatch");
STATIC_ASSERT(offsetof(MissionBriefingDesc, line_counts_40) == 0x40U,
              "MissionBriefingDesc line_counts_40 mismatch");
STATIC_ASSERT(offsetof(MissionBriefingDesc, use_primary_id_4c) == 0x4CU,
              "MissionBriefingDesc use_primary_id_4c mismatch");
STATIC_ASSERT(offsetof(MissionBriefingDesc, next_screen_mode_50) == 0x50U,
              "MissionBriefingDesc next_screen_mode_50 mismatch");
#endif

/* Dynamic 0x30-byte briefing scroll state attached to a menu screen. */
typedef struct MissionBriefingState {
    void *alloc_handle_00;        /* 0x00: memory handle released on screen teardown */
    u32 word_04;                  /* 0x04: TODO: identify state word at 0x04 */
    s32 top_line_08;              /* 0x08: current top visible line index (starts at -8) */
    s32 text_percent_0c;          /* 0x0C: text render percentage (default 100) */
    f32 scroll_y_10;              /* 0x10: fractional vertical scroll offset in pixels */
    s32 secondary_id_14;          /* 0x14: secondary briefing/level identifier */
    s32 primary_id_18;            /* 0x18: primary briefing/level identifier */
    s32 fx_handle_1c;             /* 0x1C: handle returned by ActorFx_Dispatch_0109 */
    s32 section_index_20;         /* 0x20: derived section index ((id / 1000) - 1) */
    u32 word_24;                  /* 0x24: TODO: identify state word at 0x24 */
    u32 word_28;                  /* 0x28: TODO: identify state word at 0x28 */
    MissionBriefingDesc *desc_2c; /* 0x2C: static briefing descriptor */
} MissionBriefingState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionBriefingState) == 0x30U,
              "MissionBriefingState size mismatch");
STATIC_ASSERT(offsetof(MissionBriefingState, top_line_08) == 0x08U,
              "MissionBriefingState top_line_08 mismatch");
STATIC_ASSERT(offsetof(MissionBriefingState, text_percent_0c) == 0x0CU,
              "MissionBriefingState text_percent_0c mismatch");
STATIC_ASSERT(offsetof(MissionBriefingState, scroll_y_10) == 0x10U,
              "MissionBriefingState scroll_y_10 mismatch");
STATIC_ASSERT(offsetof(MissionBriefingState, secondary_id_14) == 0x14U,
              "MissionBriefingState secondary_id_14 mismatch");
STATIC_ASSERT(offsetof(MissionBriefingState, primary_id_18) == 0x18U,
              "MissionBriefingState primary_id_18 mismatch");
STATIC_ASSERT(offsetof(MissionBriefingState, fx_handle_1c) == 0x1CU,
              "MissionBriefingState fx_handle_1c mismatch");
STATIC_ASSERT(offsetof(MissionBriefingState, section_index_20) == 0x20U,
              "MissionBriefingState section_index_20 mismatch");
STATIC_ASSERT(offsetof(MissionBriefingState, desc_2c) == 0x2CU,
              "MissionBriefingState desc_2c mismatch");
#endif

/* 0x28-byte menu widget table entry scanned by widget ID. */
typedef struct MissionBriefingWidget {
    u32 word_00;        /* 0x00: TODO: identify widget word at 0x00 */
    u32 word_04;        /* 0x04: TODO: identify widget word at 0x04 */
    u32 flags_08;       /* 0x08: widget state flags (bit 0x20 set on widget 0x387) */
    s16 pos_x_0c;       /* 0x0C: TODO: verify horizontal position halfword */
    s16 pos_y_0e;       /* 0x0E: vertical position in pixels */
    u32 word_10;        /* 0x10: TODO: identify widget word at 0x10 */
    s32 widget_id_14;   /* 0x14: widget identifier compared against 0x387 */
    u32 reserved_18[4]; /* 0x18: TODO: identify trailing widget fields 0x18-0x27 */
} MissionBriefingWidget;

STATIC_ASSERT(sizeof(MissionBriefingWidget) == 0x28U,
              "MissionBriefingWidget size mismatch");
STATIC_ASSERT(offsetof(MissionBriefingWidget, flags_08) == 0x08U,
              "MissionBriefingWidget flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionBriefingWidget, widget_id_14) == 0x14U,
              "MissionBriefingWidget widget_id_14 mismatch");

/* Menu text item updated by briefing row and header callbacks. */
typedef struct MissionBriefingTextItem {
    u8 reserved_00[0x0EU]; /* 0x00: TODO: identify item fields 0x00-0x0D */
    s16 pos_y_0e;          /* 0x0E: vertical screen position in pixels */
    u16 reserved_10;       /* 0x10: TODO: identify item halfword at 0x10 */
    u16 reserved_12;       /* 0x12: TODO: identify item halfword at 0x12 */
    void *label_ptr_14;    /* 0x14: pointer to localized text entry */
} MissionBriefingTextItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionBriefingTextItem, pos_y_0e) == 0x0EU,
              "MissionBriefingTextItem pos_y_0e mismatch");
STATIC_ASSERT(offsetof(MissionBriefingTextItem, label_ptr_14) == 0x14U,
              "MissionBriefingTextItem label_ptr_14 mismatch");
#endif

/* Active briefing menu screen context passed to lifecycle and row callbacks. */
typedef struct MissionBriefingScreen {
    u32 reserved_00[3];             /* 0x00: TODO: identify screen header words 0x00-0x0B */
    MissionBriefingWidget *widgets_0c; /* 0x0C: array of screen widgets */
    s32 widget_count_10;            /* 0x10: number of entries in widgets_0c */
    u32 word_14;                    /* 0x14: TODO: identify screen word at 0x14 */
    u32 word_18;                    /* 0x18: TODO: identify screen word at 0x18 */
    void *player_ctx_1c;            /* 0x1C: active player context pointer */
    void *ctrl_ctx_20;              /* 0x20: active controller context pointer */
    MissionBriefingState *state_24; /* 0x24: attached briefing scroll state */
} MissionBriefingScreen;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionBriefingScreen, widgets_0c) == 0x0CU,
              "MissionBriefingScreen widgets_0c mismatch");
STATIC_ASSERT(offsetof(MissionBriefingScreen, widget_count_10) == 0x10U,
              "MissionBriefingScreen widget_count_10 mismatch");
STATIC_ASSERT(offsetof(MissionBriefingScreen, player_ctx_1c) == 0x1CU,
              "MissionBriefingScreen player_ctx_1c mismatch");
STATIC_ASSERT(offsetof(MissionBriefingScreen, ctrl_ctx_20) == 0x20U,
              "MissionBriefingScreen ctrl_ctx_20 mismatch");
STATIC_ASSERT(offsetof(MissionBriefingScreen, state_24) == 0x24U,
              "MissionBriefingScreen state_24 mismatch");
#endif

#endif /* MISSION_MISSION_DIALOGUE_PART06_H */
