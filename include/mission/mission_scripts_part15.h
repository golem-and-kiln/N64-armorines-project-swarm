#ifndef MISSION_MISSION_SCRIPTS_PART15_H
#define MISSION_MISSION_SCRIPTS_PART15_H

#include "common.h"

#define MISSION_MAX_PLAYERS            4
#define MISSION_SCORE_TEXT_STRIDE      8U
#define MISSION_KILL_COUNT_MIN         0
#define MISSION_KILL_COUNT_MAX         999
#define MISSION_MENU_ITEM_VISIBLE_FLAG 0x01000000U
#define MISSION_SUMMARY_TIMEOUT_SEC    15.0f

/* Player profile stats referenced by MissionPlayerActor::profile_570. */
typedef struct MissionPlayerProfile {
    u32 reserved_00[2]; /* TODO: identify profile header words 0x00-0x07 */
    u16 score_08;       /* 0x08: player multiplayer match score */
    u16 reserved_0a;    /* TODO: identify profile halfword at 0x0A */
} MissionPlayerProfile;

STATIC_ASSERT(offsetof(MissionPlayerProfile, score_08) == 0x08U,
              "MissionPlayerProfile score_08 mismatch");

/* Player actor entry inside the 4-player array at gRenderState_0109 (0xD18 bytes). */
typedef struct MissionPlayerActor {
    u8 reserved_00[0x568U];            /* TODO: identify player fields 0x000-0x567 */
    s32 active_568;                    /* 0x568: non-zero when player slot is active */
    u32 reserved_56c;                  /* TODO: identify player word at 0x56C */
    MissionPlayerProfile *profile_570; /* 0x570: player profile / match stats */
    u8 reserved_574[0x7A4U];           /* TODO: identify trailing player fields 0x574-0xD17 */
} MissionPlayerActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionPlayerActor) == 0xD18U,
              "MissionPlayerActor size mismatch");
STATIC_ASSERT(offsetof(MissionPlayerActor, active_568) == 0x568U,
              "MissionPlayerActor active_568 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerActor, profile_570) == 0x570U,
              "MissionPlayerActor profile_570 mismatch");
#endif

/* Global player manager header overlaid at gRenderState_0108. */
typedef struct MissionPlayerManager {
    u32 reserved_00;             /* TODO: identify manager header word at 0x00 */
    MissionPlayerActor *players; /* 0x04: pointer to 4-entry player actor array */
} MissionPlayerManager;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPlayerManager, players) == 0x04U,
              "MissionPlayerManager players mismatch");
#endif

/* Sorted 4-player ranking order overlaid at gMissionState_0753. */
typedef struct MissionPlayerRankOrder {
    s32 player_indices[MISSION_MAX_PLAYERS]; /* 0x00: player indices ordered by descending score */
} MissionPlayerRankOrder;

STATIC_ASSERT(sizeof(MissionPlayerRankOrder) == 0x10U,
              "MissionPlayerRankOrder size mismatch");

/* Player rank label IDs and formatted score string buffers overlaid at kMissionTable_0653. */
typedef struct MissionScoreRankTable {
    u32 label_ids[MISSION_MAX_PLAYERS];                             /* 0x00: per-player label IDs */
    char score_text[MISSION_MAX_PLAYERS][MISSION_SCORE_TEXT_STRIDE]; /* 0x10: formatted scores */
} MissionScoreRankTable;

STATIC_ASSERT(offsetof(MissionScoreRankTable, score_text) == 0x10U,
              "MissionScoreRankTable score_text mismatch");
STATIC_ASSERT(sizeof(MissionScoreRankTable) == 0x30U,
              "MissionScoreRankTable size mismatch");

/* Single player row in the multiplayer kill matrix overlaid at gMissionState_0706. */
typedef struct MissionKillMatrixRow {
    u16 kills[MISSION_MAX_PLAYERS]; /* 0x00: kills scored against each player (0..3) */
    u8 reserved_08[0x3AU];          /* TODO: identify remaining per-player stats 0x08-0x41 */
} MissionKillMatrixRow;

STATIC_ASSERT(sizeof(MissionKillMatrixRow) == 0x42U,
              "MissionKillMatrixRow size mismatch");

typedef struct MissionKillMatrix {
    MissionKillMatrixRow rows[MISSION_MAX_PLAYERS]; /* 0x00: 4 player rows */
} MissionKillMatrix;

STATIC_ASSERT(sizeof(MissionKillMatrix) == 0x108U,
              "MissionKillMatrix size mismatch");

/* Row of formatted kill-matrix text buffer pointers overlaid at kMissionTable_0640. */
typedef struct MissionKillTextRow {
    char *cell_text[MISSION_MAX_PLAYERS]; /* 0x00: formatted kill count buffers per opponent */
    char *total_text;                     /* 0x10: formatted net score buffer for this player */
} MissionKillTextRow;

typedef struct MissionKillTextTable {
    MissionKillTextRow rows[MISSION_MAX_PLAYERS]; /* 0x00: 4 player rows of 5 text buffers */
} MissionKillTextTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionKillTextRow, total_text) == 0x10U,
              "MissionKillTextRow total_text mismatch");
STATIC_ASSERT(sizeof(MissionKillTextRow) == 0x14U,
              "MissionKillTextRow size mismatch");
STATIC_ASSERT(sizeof(MissionKillTextTable) == 0x50U,
              "MissionKillTextTable size mismatch");
#endif

/* Summary menu item descriptor updated by mission visibility and rank callbacks. */
typedef struct MissionMenuItem {
    u32 reserved_00[2]; /* TODO: identify menu item header words 0x00-0x07 */
    u32 flags_08;       /* 0x08: menu item status/visibility flags */
    u32 reserved_0c[2]; /* TODO: identify menu item words 0x0C-0x13 */
    u32 label_id_14;    /* 0x14: localized player rank label ID */
} MissionMenuItem;

STATIC_ASSERT(offsetof(MissionMenuItem, flags_08) == 0x08U,
              "MissionMenuItem flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, label_id_14) == 0x14U,
              "MissionMenuItem label_id_14 mismatch");

/* Summary screen context passed to MissionScript_Update_0237. */
typedef struct MissionSummaryContext {
    u8 reserved_00[0x2CU]; /* TODO: identify summary context fields 0x00-0x2B */
    f32 elapsed_time_2c;   /* 0x2C: elapsed summary screen display time in seconds */
} MissionSummaryContext;

STATIC_ASSERT(offsetof(MissionSummaryContext, elapsed_time_2c) == 0x2CU,
              "MissionSummaryContext elapsed_time_2c mismatch");

#endif /* MISSION_MISSION_SCRIPTS_PART15_H */
