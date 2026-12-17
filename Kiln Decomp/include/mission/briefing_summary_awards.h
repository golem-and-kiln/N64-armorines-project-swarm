#ifndef MISSION_BRIEFING_SUMMARY_AWARDS_H
#define MISSION_BRIEFING_SUMMARY_AWARDS_H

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
    u32 pad_00; /* 0x00: unreferenced padding */
} MissionMenuStack;

typedef struct MissionScreenDesc {
    u32 pad_00; /* 0x00: unreferenced padding */
} MissionScreenDesc;

/* Dynamic 0x30-byte mission dialogue/summary screen state. */
typedef struct MissionDialogueState {
    void *alloc_handle_00;  /* 0x00: cache allocation handle released on teardown */
    u32 pad_04;            /* 0x04: unreferenced padding */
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
    u32 pad_00;        /* 0x00: unreferenced padding */
    u32 pad_04;        /* 0x04: unreferenced padding */
    u32 flags_08;       /* 0x08: widget state flags */
    s16 pos_x_0c;       /* 0x0C: horizontal position in pixels */
    s16 pos_y_0e;       /* 0x0E: vertical position in pixels */
    u32 pad_10;        /* 0x10: unreferenced padding */
    s32 widget_id_14;   /* 0x14: widget identifier compared against 0x387 */
    u32 pad_18[4]; /* 0x18: unreferenced padding */
} MissionDialogueWidget;

STATIC_ASSERT(sizeof(MissionDialogueWidget) == 0x28U,
              "MissionDialogueWidget size mismatch");
STATIC_ASSERT(offsetof(MissionDialogueWidget, flags_08) == 0x08U,
              "MissionDialogueWidget flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueWidget, widget_id_14) == 0x14U,
              "MissionDialogueWidget widget_id_14 mismatch");

/* Menu item updated by review-mode flag and action-label callbacks. */
typedef struct MissionDialogueItem {
    u32 pad_00;        /* 0x00: unreferenced padding */
    u32 pad_04;        /* 0x04: unreferenced padding */
    u32 flags_08;       /* 0x08: item state/visibility flags */
    u32 pad_0c;        /* 0x0C: unreferenced padding */
    u32 pad_10;        /* 0x10: unreferenced padding */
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
    u32 pad_00[3];                /* 0x00: unreferenced padding */
    MissionDialogueWidget *widgets_0c; /* 0x0C: array of screen widgets */
    s32 widget_count_10;               /* 0x10: number of entries in widgets_0c */
    u32 pad_14;                       /* 0x14: unreferenced padding */
    u32 pad_18;                       /* 0x18: unreferenced padding */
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
    u8 pad_000[0x584U];          /* 0x000: unreferenced padding */
    s16 stage_kills_584;              /* 0x584: per-stage kill counter checked against award threshold */
    u16 pad_586;                 /* 0x586: unreferenced padding */
    u8 pad_588[0xD0U];           /* 0x588: unreferenced padding */
    void *ctrl_ctx_658;               /* 0x658: per-player controller context pointer */
    u8 pad_65c[0x6B4U];          /* 0x65C: unreferenced padding */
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

#endif /* MISSION_BRIEFING_SUMMARY_AWARDS_H */
