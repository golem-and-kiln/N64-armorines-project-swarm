#ifndef MISSION_MISSION_SUMMARY_PASSWORD_UI_H
#define MISSION_MISSION_SUMMARY_PASSWORD_UI_H

#include "common.h"

#define MISSION_MENU_ITEM_ENABLED_FLAG  0x01000000U
#define MISSION_PLAYER_MODE_COOP        2U
#define MISSION_RANK_LABEL_COUNT        6
#define MISSION_OBJECTIVE_LINE_COUNT    6
#define MISSION_OBJECTIVE_TABLE_LIMIT   0x45U

/* Localized text label slot whose first field points to NUL-terminated bytes. */
typedef struct MissionTextLabel {
    const char *text; /* 0x00: NUL-terminated text bytes */
} MissionTextLabel;

/* Menu text item updated by mission summary and briefing callbacks. */
typedef struct MissionTextMenuItem {
    u32 pad_00;              /* 0x00: unreferenced padding */
    u32 pad_04;              /* 0x04: unreferenced padding */
    u32 flags_08;             /* 0x08: menu item state flags (bit 0x01000000 = enabled) */
    u32 pad_0c;              /* 0x0C: unreferenced padding */
    u32 pad_10;              /* 0x10: unreferenced padding */
    const void *label_ptr_14; /* 0x14: pointer to active localized text label slot */
} MissionTextMenuItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionTextMenuItem, flags_08) == 0x08U,
              "MissionTextMenuItem flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionTextMenuItem, label_ptr_14) == 0x14U,
              "MissionTextMenuItem label_ptr_14 mismatch");
#endif

/* Dynamic mission dialogue/summary state attached to a menu screen. */
typedef struct MissionDialogueStateView {
    u32 pad_00[5];    /* 0x00: unreferenced padding */
    s32 secondary_id_14;   /* 0x14: secondary mission/level identifier */
    s32 primary_id_18;     /* 0x18: primary mission/level identifier */
    u32 pad_1c;           /* 0x1C: unreferenced padding */
    u32 pad_20;           /* 0x20: unreferenced padding */
    s32 check_briefing_24; /* 0x24: briefing/completion flag forwarded on confirm */
} MissionDialogueStateView;

STATIC_ASSERT(offsetof(MissionDialogueStateView, secondary_id_14) == 0x14U,
              "MissionDialogueStateView secondary_id_14 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueStateView, primary_id_18) == 0x18U,
              "MissionDialogueStateView primary_id_18 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueStateView, check_briefing_24) == 0x24U,
              "MissionDialogueStateView check_briefing_24 mismatch");

/* Active mission dialogue/summary screen context passed to menu callbacks. */
typedef struct MissionDialogueScreenView {
    u32 pad_00[7];                 /* 0x00: unreferenced padding */
    void *player_ctx_1c;                /* 0x1C: active player entity context */
    void *ctrl_ctx_20;                  /* 0x20: active controller context */
    MissionDialogueStateView *state_24; /* 0x24: attached dialogue/summary screen state */
} MissionDialogueScreenView;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionDialogueScreenView, player_ctx_1c) == 0x1CU,
              "MissionDialogueScreenView player_ctx_1c mismatch");
STATIC_ASSERT(offsetof(MissionDialogueScreenView, state_24) == 0x24U,
              "MissionDialogueScreenView state_24 mismatch");
#endif

/* Global session state view overlaid on gWorldState_0093. */
typedef struct MissionSessionStateView {
    u8 pad_00[0x19U]; /* 0x00: unreferenced padding */
    u8 player_mode_19;     /* 0x19: player mode (2 = two-player co-op) */
} MissionSessionStateView;

STATIC_ASSERT(offsetof(MissionSessionStateView, player_mode_19) == 0x19U,
              "MissionSessionStateView player_mode_19 mismatch");

/* Active player character profile view referenced by entity+0x570. */
typedef struct MissionPlayerProfileView {
    u8 pad_00[0x32U]; /* 0x00: unreferenced padding */
    s8 character_id_32;    /* 0x32: character selector (0 = Lewis, nonzero = Lane) */
} MissionPlayerProfileView;

STATIC_ASSERT(offsetof(MissionPlayerProfileView, character_id_32) == 0x32U,
              "MissionPlayerProfileView character_id_32 mismatch");

/* First player entity view returned from the gRenderState_0108 entity slot. */
typedef struct MissionPlayerEntityView {
    u8 pad_00[0x570U];               /* 0x00: unreferenced padding */
    MissionPlayerProfileView *profile_570; /* 0x570: active character profile pointer */
    u8 pad_574[0x13U];               /* 0x574: unreferenced padding */
    u8 level_id_587;                      /* 0x587: current campaign level identifier */
} MissionPlayerEntityView;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPlayerEntityView, profile_570) == 0x570U,
              "MissionPlayerEntityView profile_570 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerEntityView, level_id_587) == 0x587U,
              "MissionPlayerEntityView level_id_587 mismatch");
#endif

/* Unpacked 5-word password record populated by MissionScript_Update_0181. */
typedef struct MissionPasswordDataView {
    s32 level_id;    /* 0x00: mission level index */
    s32 mode_flag;   /* 0x04: difficulty/mode flag */
    s32 player_mode; /* 0x08: single-player/co-op mode */
    s32 slot_0c;     /* 0x0C: player carryover byte slot */
    s32 slot_10;     /* 0x10: player carryover bitmask slot */
} MissionPasswordDataView;

STATIC_ASSERT(sizeof(MissionPasswordDataView) == 0x14U,
              "MissionPasswordDataView size mismatch");

/* Rank title label pointer table overlaid on kMissionTable_0678 (Private..Major). */
typedef struct MissionRankLabelTable {
    const void *labels[MISSION_RANK_LABEL_COUNT]; /* 0x00: per-rank text label pointers */
} MissionRankLabelTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionRankLabelTable) == 0x18U,
              "MissionRankLabelTable size mismatch");
#endif

/* Six-line mission objective text row indexed by mission ID. */
typedef struct MissionObjectiveLineRow {
    const void *lines[MISSION_OBJECTIVE_LINE_COUNT]; /* 0x00: lines 0..5 for a mission ID */
} MissionObjectiveLineRow;

#endif /* MISSION_MISSION_SUMMARY_PASSWORD_UI_H */
