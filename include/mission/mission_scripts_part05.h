#ifndef MISSION_MISSION_SCRIPTS_PART05_H
#define MISSION_MISSION_SCRIPTS_PART05_H

#include "common.h"

#define MISSION_TIMEOUT_SECONDS      120.0
#define MISSION_HANDICAP_NONE        0U
#define MISSION_HANDICAP_MAX         10U
#define MISSION_CONTROL_SCHEME_MIN   0
#define MISSION_CONTROL_SCHEME_MAX   4
#define MISSION_SCORE_TEXT_CAPACITY  32U
#define MISSION_HANDICAP_TEXT_STRIDE 25U
#define MISSION_PLAYER_PORT_COUNT    4U

/* Global frame timing block overlaid at kCameraTable_0008. */
typedef struct MissionFrameTiming {
    u32 word_00;    /* TODO: identify header word at 0x00 */
    f32 delta_time; /* 0x04: per-frame elapsed time in seconds */
} MissionFrameTiming;

STATIC_ASSERT(offsetof(MissionFrameTiming, delta_time) == 0x04U,
              "MissionFrameTiming delta_time mismatch");

/* Match status block overlaid at gWorldState_0099. */
typedef struct MissionMatchState {
    u8 reserved_00[0x1CU]; /* TODO: identify match header fields 0x00-0x1B */
    s32 flag_1c;           /* 0x1C: match completion gate flag */
    s32 flag_20;           /* 0x20: match completion latched flag */
    s32 team_mode_24;      /* 0x24: team score mode flag cleared on timeout */
    s32 flag_28;           /* 0x28: secondary match status flag */
} MissionMatchState;

STATIC_ASSERT(offsetof(MissionMatchState, flag_1c) == 0x1CU,
              "MissionMatchState flag_1c mismatch");
STATIC_ASSERT(offsetof(MissionMatchState, flag_20) == 0x20U,
              "MissionMatchState flag_20 mismatch");
STATIC_ASSERT(offsetof(MissionMatchState, team_mode_24) == 0x24U,
              "MissionMatchState team_mode_24 mismatch");
STATIC_ASSERT(offsetof(MissionMatchState, flag_28) == 0x28U,
              "MissionMatchState flag_28 mismatch");

/* Menu entry descriptor updated by mission menu callbacks. */
typedef struct MissionMenuItem {
    u8 reserved_00[0x14U]; /* TODO: identify menu item fields 0x00-0x13 */
    void *label_ptr_14;    /* 0x14: pointer to localized text pointer slot */
} MissionMenuItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuItem, label_ptr_14) == 0x14U,
              "MissionMenuItem label_ptr_14 mismatch");
#endif

/* Controller descriptor referenced by MissionMenuContext::ctrl_20. */
typedef struct MissionControllerRef {
    s8 port_index_00; /* 0x00: controller / player port index (0..3) */
} MissionControllerRef;

/* Player profile configuration referenced by MissionPlayerActor::profile_570. */
typedef struct MissionPlayerProfile {
    u8 reserved_00[0x2DU]; /* TODO: identify profile fields 0x00-0x2C */
    s8 scheme_2d;          /* 0x2D: control scheme index (0..4) */
    u8 reserved_2e[0x06U]; /* TODO: identify profile fields 0x2E-0x33 */
    u8 handicap_34;        /* 0x34: multiplayer handicap level (0=none, 1..9, 10=max) */
} MissionPlayerProfile;

STATIC_ASSERT(offsetof(MissionPlayerProfile, scheme_2d) == 0x2DU,
              "MissionPlayerProfile scheme_2d mismatch");
STATIC_ASSERT(offsetof(MissionPlayerProfile, handicap_34) == 0x34U,
              "MissionPlayerProfile handicap_34 mismatch");

/* Player actor referenced by MissionMenuContext::player_1c. */
typedef struct MissionPlayerActor {
    u8 reserved_00[0x570U];            /* TODO: identify player fields 0x000-0x56F */
    MissionPlayerProfile *profile_570; /* 0x570: player profile configuration */
    u8 reserved_574[0x280U];           /* TODO: identify player fields 0x574-0x7F3 */
    s32 pause_flag_7f4;                /* 0x7F4: pause/split-screen flag cleared on resume */
} MissionPlayerActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPlayerActor, profile_570) == 0x570U,
              "MissionPlayerActor profile_570 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerActor, pause_flag_7f4) == 0x7F4U,
              "MissionPlayerActor pause_flag_7f4 mismatch");
#endif

/* Active menu player/controller context passed to mission menu callbacks. */
typedef struct MissionMenuContext {
    u8 reserved_00[0x1CU];         /* TODO: identify menu context fields 0x00-0x1B */
    MissionPlayerActor *player_1c; /* 0x1C: active player actor */
    MissionControllerRef *ctrl_20; /* 0x20: active controller state */
} MissionMenuContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuContext, player_1c) == 0x1CU,
              "MissionMenuContext player_1c mismatch");
STATIC_ASSERT(offsetof(MissionMenuContext, ctrl_20) == 0x20U,
              "MissionMenuContext ctrl_20 mismatch");
#endif

/* Menu navigation stack handle passed to MissionScript_Update_0002. */
typedef struct MissionMenuStack {
    u32 word_00; /* TODO: identify menu stack header word */
} MissionMenuStack;

/* Formatted team score string buffer overlaid at gMissionState_0730 / gMissionState_0731. */
typedef struct MissionScoreTextBuffer {
    char text[MISSION_SCORE_TEXT_CAPACITY]; /* 0x00: NUL-terminated score text */
} MissionScoreTextBuffer;

STATIC_ASSERT(sizeof(MissionScoreTextBuffer) == 0x20U,
              "MissionScoreTextBuffer size mismatch");

/* Per-port formatted handicap string slot (25 bytes each) overlaid at gMissionState_0732. */
typedef struct MissionHandicapTextSlot {
    char text[MISSION_HANDICAP_TEXT_STRIDE]; /* 0x00: formatted handicap string */
} MissionHandicapTextSlot;

STATIC_ASSERT(sizeof(MissionHandicapTextSlot) == 0x19U,
              "MissionHandicapTextSlot size mismatch");

typedef struct MissionHandicapTextTable {
    MissionHandicapTextSlot slots[MISSION_PLAYER_PORT_COUNT]; /* 0x00: per-port buffers */
} MissionHandicapTextTable;

STATIC_ASSERT(sizeof(MissionHandicapTextTable) == 0x64U,
              "MissionHandicapTextTable size mismatch");

/* Per-port localized label pointer table overlaid at gMissionState_0733 / kMissionTable_0616. */
typedef struct MissionLabelPtrTable {
    void *entries[MISSION_PLAYER_PORT_COUNT]; /* 0x00: per-port label pointers */
} MissionLabelPtrTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionLabelPtrTable) == 0x10U,
              "MissionLabelPtrTable size mismatch");
#endif

#endif /* MISSION_MISSION_SCRIPTS_PART05_H */
