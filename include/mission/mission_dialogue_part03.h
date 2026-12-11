#ifndef MISSION_MISSION_DIALOGUE_PART03_H
#define MISSION_MISSION_DIALOGUE_PART03_H

#include "common.h"

#define MISSION_MENU_ALLOC_FLAGS            0x3B
#define MISSION_GROUP_MAX_SLOTS             5
#define MISSION_STATUS_COMPLETE             2U
#define MISSION_STAGE_THRESHOLD_COUNT       5
#define MISSION_TARGET_WIDGET_ID            0x387
#define MISSION_WIDGET_FLAG_DISABLED        0x20U
#define MISSION_WIDGET_FLAG_REVIEW_BITS     0x01800000U

/* Single 32-bit signed word slot overlaid on global byte buffers. */
typedef struct MissionWordSlot {
    s32 value; /* 0x00: 32-bit integer value */
} MissionWordSlot;

STATIC_ASSERT(sizeof(MissionWordSlot) == 0x04U,
              "MissionWordSlot size mismatch");

/* Opaque typed views for menu stack and static screen descriptors. */
typedef struct MissionMenuStack {
    u32 header_00; /* 0x00: TODO: identify leading menu stack word */
} MissionMenuStack;

typedef struct MissionScreenDesc {
    u32 header_00; /* 0x00: TODO: identify leading screen descriptor word */
} MissionScreenDesc;

/* Dynamic 0x30-byte mission dialogue/summary screen state. */
typedef struct MissionDialogueState {
    void *alloc_handle_00;  /* 0x00: cache allocation handle released on teardown */
    u32 word_04;            /* 0x04: TODO: identify state word at 0x04 */
    s32 top_line_08;        /* 0x08: current top visible line index */
    s32 text_percent_0c;    /* 0x0C: text render percentage */
    f32 scroll_y_10;        /* 0x10: fractional vertical scroll offset */
    s32 secondary_id_14;    /* 0x14: secondary mission/level identifier */
    s32 primary_id_18;      /* 0x18: primary mission/level identifier */
    s32 fx_handle_1c;       /* 0x1C: handle returned by ActorFx_Dispatch_0109 */
    s32 section_index_20;   /* 0x20: derived campaign section index */
    u32 mission_passed_24;  /* 0x24: nonzero selects "Continue Mission" over "Retry Mission" */
    u32 is_review_mode_28;  /* 0x28: nonzero selects "go back" label and clears review widget bits */
    void *desc_2c;          /* 0x2C: static mission briefing descriptor */
} MissionDialogueState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionDialogueState) == 0x30U,
              "MissionDialogueState size mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, secondary_id_14) == 0x14U,
              "MissionDialogueState secondary_id_14 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, primary_id_18) == 0x18U,
              "MissionDialogueState primary_id_18 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, mission_passed_24) == 0x24U,
              "MissionDialogueState mission_passed_24 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, is_review_mode_28) == 0x28U,
              "MissionDialogueState is_review_mode_28 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, desc_2c) == 0x2CU,
              "MissionDialogueState desc_2c mismatch");
#endif

/* Allocation handle returned by Boot_Update_0012 whose first word points to payload data. */
typedef struct MissionAllocHandle {
    MissionDialogueState *state_00; /* 0x00: pointer to allocated 0x30-byte dialogue state */
} MissionAllocHandle;

/* 0x28-byte menu widget table entry scanned by widget ID. */
typedef struct MissionDialogueWidget {
    u32 word_00;        /* 0x00: TODO: identify widget word at 0x00 */
    u32 word_04;        /* 0x04: TODO: identify widget word at 0x04 */
    u32 flags_08;       /* 0x08: widget state flags */
    s16 pos_x_0c;       /* 0x0C: TODO: verify horizontal position halfword */
    s16 pos_y_0e;       /* 0x0E: vertical position in pixels */
    u32 word_10;        /* 0x10: TODO: identify widget word at 0x10 */
    s32 widget_id_14;   /* 0x14: widget identifier compared against 0x387 */
    u32 reserved_18[4]; /* 0x18: TODO: identify trailing widget fields 0x18-0x27 */
} MissionDialogueWidget;

STATIC_ASSERT(sizeof(MissionDialogueWidget) == 0x28U,
              "MissionDialogueWidget size mismatch");
STATIC_ASSERT(offsetof(MissionDialogueWidget, flags_08) == 0x08U,
              "MissionDialogueWidget flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueWidget, widget_id_14) == 0x14U,
              "MissionDialogueWidget widget_id_14 mismatch");

/* Menu item updated by review-mode flag and action-label callbacks. */
typedef struct MissionDialogueItem {
    u32 word_00;        /* 0x00: TODO: identify item word at 0x00 */
    u32 word_04;        /* 0x04: TODO: identify item word at 0x04 */
    u32 flags_08;       /* 0x08: item state/visibility flags */
    u32 word_0c;        /* 0x0C: TODO: identify item word at 0x0C */
    u32 word_10;        /* 0x10: TODO: identify item word at 0x10 */
    void *label_ptr_14; /* 0x14: pointer to localized text entry */
} MissionDialogueItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionDialogueItem, flags_08) == 0x08U,
              "MissionDialogueItem flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueItem, label_ptr_14) == 0x14U,
              "MissionDialogueItem label_ptr_14 mismatch");
#endif

/* Active mission dialogue/summary menu screen context. */
typedef struct MissionDialogueScreen {
    u32 reserved_00[3];                /* 0x00: TODO: identify screen header words 0x00-0x0B */
    MissionDialogueWidget *widgets_0c; /* 0x0C: array of screen widgets */
    s32 widget_count_10;               /* 0x10: number of entries in widgets_0c */
    u32 word_14;                       /* 0x14: TODO: identify screen word at 0x14 */
    u32 word_18;                       /* 0x18: TODO: identify screen word at 0x18 */
    void *player_ctx_1c;               /* 0x1C: active player context pointer */
    void *ctrl_ctx_20;                 /* 0x20: active controller context pointer */
    MissionDialogueState *state_24;    /* 0x24: attached 0x30-byte dialogue state */
} MissionDialogueScreen;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionDialogueScreen, widgets_0c) == 0x0CU,
              "MissionDialogueScreen widgets_0c mismatch");
STATIC_ASSERT(offsetof(MissionDialogueScreen, widget_count_10) == 0x10U,
              "MissionDialogueScreen widget_count_10 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueScreen, state_24) == 0x24U,
              "MissionDialogueScreen state_24 mismatch");
#endif

/* Active player entity fields accessed by mission dispatch and stage-award checks. */
typedef struct MissionPlayerEntity {
    u8 reserved_000[0x584U];          /* 0x000: TODO: identify leading player fields 0x000-0x583 */
    s16 stage_kills_584;              /* 0x584: per-stage kill counter checked against award threshold */
    u16 reserved_586;                 /* 0x586: TODO: identify flags/halfword at 0x586 */
    u8 reserved_588[0xD0U];           /* 0x588: TODO: identify player fields 0x588-0x657 */
    void *ctrl_ctx_658;               /* 0x658: per-player controller context pointer */
    u8 reserved_65c[0x6B4U];          /* 0x65C: TODO: identify player fields 0x65C-0xD0F */
    struct MissionPlayerEntity *next_d10; /* 0xD10: next active player entity in linked list */
} MissionPlayerEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPlayerEntity, stage_kills_584) == 0x584U,
              "MissionPlayerEntity stage_kills_584 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerEntity, ctrl_ctx_658) == 0x658U,
              "MissionPlayerEntity ctrl_ctx_658 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerEntity, next_d10) == 0xD10U,
              "MissionPlayerEntity next_d10 mismatch");
#endif

/* Head pointer slot overlaid on gAnimState_0048 for active player list traversal. */
typedef struct MissionPlayerListHead {
    MissionPlayerEntity *first_player_00; /* 0x00: first active player entity */
} MissionPlayerListHead;

#endif /* MISSION_MISSION_DIALOGUE_PART03_H */
