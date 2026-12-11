#ifndef MISSION_MISSION_SCRIPTS_PART07_H
#define MISSION_MISSION_SCRIPTS_PART07_H

#include "common.h"

#define MISSION_MENU_ALPHA_OPAQUE        0xFF
#define MISSION_MENU_FLAG_400            0x400U
#define MISSION_MENU_ITEM_ENABLED_FLAG   0x01000000U
#define MISSION_TEXT_FULL_PERCENT        100

#define MISSION_CREDITS_MODE_PRIMARY     0
#define MISSION_CREDITS_LINE_COUNT       38U
#define MISSION_CREDITS_END_LINE_INDEX   39
#define MISSION_CREDITS_ROW5_Y_OFFSET    160.0f
#define MISSION_CREDITS_ROW6_Y_OFFSET    170.0f
#define MISSION_CREDITS_ROW7_Y_OFFSET    180.0f

#define MISSION_PLAYER_PORT_COUNT        4U
#define MISSION_COOP_MODE_ID             2U
#define MISSION_COOP_PLAYER_COUNT        2U

#define MISSION_GAME_TYPE_DEATHMATCH     0U
#define MISSION_GAME_TYPE_RACE_WARS      1U
#define MISSION_GAME_TYPE_CTF            2U
#define MISSION_GAME_TYPE_KING_OF_HILL   3U
#define MISSION_GAME_TYPE_BUG_BALL       4U

#define MISSION_GAME_TYPE_MIN            0
#define MISSION_GAME_TYPE_MAX            3
#define MISSION_TIME_LIMIT_STEP          5
#define MISSION_TIME_LIMIT_MIN           0
#define MISSION_TIME_LIMIT_MAX           30
#define MISSION_FRAG_LIMIT_STEP          5
#define MISSION_FRAG_LIMIT_MIN           0
#define MISSION_FRAG_LIMIT_MAX           50

#define MISSION_OPTION_TEXT_CAPACITY     48U

/* Single 32-bit signed integer slot overlaid on mission/actor data tables. */
typedef struct MissionWordSlot {
    s32 value_00; /* 0x00: 32-bit signed integer value */
} MissionWordSlot;

STATIC_ASSERT(sizeof(MissionWordSlot) == 0x04U,
              "MissionWordSlot size mismatch");

/* Single 16-bit unsigned halfword slot overlaid on mission data tables. */
typedef struct MissionHalfwordSlot {
    u16 value_00; /* 0x00: 16-bit unsigned value */
} MissionHalfwordSlot;

STATIC_ASSERT(sizeof(MissionHalfwordSlot) == 0x02U,
              "MissionHalfwordSlot size mismatch");

/* Single localized string pointer slot overlaid on mission/actor string tables. */
typedef struct MissionStringSlot {
    const char *text_00; /* 0x00: pointer to NUL-terminated localized text */
} MissionStringSlot;

/* 38-entry credits line pointer table overlaid at kMissionTable_0619 / 0620. */
typedef struct MissionCreditsLineTable {
    MissionStringSlot *entries[MISSION_CREDITS_LINE_COUNT]; /* 0x00: per-line label slots */
} MissionCreditsLineTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionCreditsLineTable) == 0x98U,
              "MissionCreditsLineTable size mismatch");
#endif

/* Formatted multiplayer option label buffer overlaid at gMissionState_0734..0737. */
typedef struct MissionOptionTextBuffer {
    char text[MISSION_OPTION_TEXT_CAPACITY]; /* 0x00: NUL-terminated formatted label */
} MissionOptionTextBuffer;

STATIC_ASSERT(sizeof(MissionOptionTextBuffer) == 0x30U,
              "MissionOptionTextBuffer size mismatch");

/* Localized multiplayer setup string pointer table overlaid at kMissionTable_0025. */
typedef struct MissionMpLabelTable {
    const char *header_labels_00[5];    /* 0x00-0x13: TODO: identify header entries 0..4 */
    const char *none_label_14;          /* 0x14: "none" label */
    const char *reserved_labels_18[10]; /* 0x18-0x3F: TODO: identify label entries 0x18-0x3C */
    const char *game_type_label_40;     /* 0x40: "game type" label */
    const char *team_game_label_44;     /* 0x44: "team game" label */
    const char *time_limit_label_48;    /* 0x48: "time limit" label */
    const char *minutes_label_4c;       /* 0x4C: "minutes" label */
    const char *frag_limit_label_50;    /* 0x50: "frag limit" label */
} MissionMpLabelTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMpLabelTable, none_label_14) == 0x14U,
              "MissionMpLabelTable none_label_14 mismatch");
STATIC_ASSERT(offsetof(MissionMpLabelTable, game_type_label_40) == 0x40U,
              "MissionMpLabelTable game_type_label_40 mismatch");
STATIC_ASSERT(offsetof(MissionMpLabelTable, team_game_label_44) == 0x44U,
              "MissionMpLabelTable team_game_label_44 mismatch");
STATIC_ASSERT(offsetof(MissionMpLabelTable, time_limit_label_48) == 0x48U,
              "MissionMpLabelTable time_limit_label_48 mismatch");
STATIC_ASSERT(offsetof(MissionMpLabelTable, minutes_label_4c) == 0x4CU,
              "MissionMpLabelTable minutes_label_4c mismatch");
STATIC_ASSERT(offsetof(MissionMpLabelTable, frag_limit_label_50) == 0x50U,
              "MissionMpLabelTable frag_limit_label_50 mismatch");
#endif

/* Match status block overlaid at gWorldState_0099. */
typedef struct MissionMatchState {
    u8 reserved_00[0x1CU]; /* TODO: identify match header fields 0x00-0x1B */
    s32 flag_1c;           /* 0x1C: match completion gate flag */
    s32 flag_20;           /* 0x20: match completion latched flag */
    s32 word_24;           /* 0x24: TODO: identify word at 0x24 */
    s32 flag_28;           /* 0x28: secondary match status flag */
} MissionMatchState;

STATIC_ASSERT(offsetof(MissionMatchState, flag_1c) == 0x1CU,
              "MissionMatchState flag_1c mismatch");
STATIC_ASSERT(offsetof(MissionMatchState, flag_20) == 0x20U,
              "MissionMatchState flag_20 mismatch");
STATIC_ASSERT(offsetof(MissionMatchState, flag_28) == 0x28U,
              "MissionMatchState flag_28 mismatch");

/* Menu entry descriptor updated by credits row and multiplayer setup callbacks. */
typedef struct MissionMenuItem {
    u8 reserved_00[0x08U]; /* TODO: identify menu item fields 0x00-0x07 */
    u32 flags_08;          /* 0x08: menu item flags (bit 0x400 / bit 0x01000000) */
    u16 pos_x_0c;          /* 0x0C: horizontal screen position */
    s16 pos_y_0e;          /* 0x0E: vertical screen position */
    u32 word_10;           /* 0x10: TODO: identify menu item word at 0x10 */
    void *label_ptr_14;    /* 0x14: pointer to label descriptor */
    u32 word_18;           /* 0x18: TODO: identify menu item word at 0x18 */
    s32 opacity_1c;        /* 0x1C: item opacity parameter */
} MissionMenuItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuItem, flags_08) == 0x08U,
              "MissionMenuItem flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, pos_x_0c) == 0x0CU,
              "MissionMenuItem pos_x_0c mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, pos_y_0e) == 0x0EU,
              "MissionMenuItem pos_y_0e mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, label_ptr_14) == 0x14U,
              "MissionMenuItem label_ptr_14 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, opacity_1c) == 0x1CU,
              "MissionMenuItem opacity_1c mismatch");
#endif

/* Per-port controller state entry (stride 0x218) overlaid at gActorState_0074. */
typedef struct MissionControllerSlot {
    s8 port_index_00;       /* 0x00: controller port index (0..3) */
    u8 reserved_01[0x217U]; /* TODO: identify controller slot fields 0x01-0x217 */
} MissionControllerSlot;

STATIC_ASSERT(sizeof(MissionControllerSlot) == 0x218U,
              "MissionControllerSlot size mismatch");

/* Player profile configuration referenced by MissionPlayerActor::profile_570. */
typedef struct MissionPlayerProfile {
    u8 reserved_00[0x32U]; /* TODO: identify profile fields 0x00-0x31 */
    s8 character_32;       /* 0x32: selected character slot index */
} MissionPlayerProfile;

STATIC_ASSERT(offsetof(MissionPlayerProfile, character_32) == 0x32U,
              "MissionPlayerProfile character_32 mismatch");

/* Owner container referenced by MissionPlayerActor::owner_574 with menu stack at 0x554. */
typedef struct MissionPlayerOwner {
    u8 reserved_00[0x554U]; /* TODO: identify owner fields 0x000-0x553 */
    u32 menu_stack_554;     /* 0x554: embedded menu stack handle */
} MissionPlayerOwner;

STATIC_ASSERT(offsetof(MissionPlayerOwner, menu_stack_554) == 0x554U,
              "MissionPlayerOwner menu_stack_554 mismatch");

/* Player actor referenced by MissionMenuContext::player_1c. */
typedef struct MissionPlayerActor {
    u8 reserved_00[0x56CU];            /* TODO: identify player fields 0x000-0x56B */
    s32 menu_param_56c;                /* 0x56C: TODO: identify player word passed to MissionScript_Update_0025 */
    MissionPlayerProfile *profile_570; /* 0x570: player profile configuration */
    MissionPlayerOwner *owner_574;     /* 0x574: owner block containing menu stack at 0x554 */
    u8 reserved_578[0xE0U];            /* TODO: identify player fields 0x578-0x657 */
    MissionControllerSlot *ctrl_658;   /* 0x658: bound controller slot */
    u8 reserved_65c[0x194U];           /* TODO: identify player fields 0x65C-0x7EF */
    s32 selection_mode_7f0;            /* 0x7F0: TODO: verify exact role (0 in Update_0101, 1 in Update_0102) */
} MissionPlayerActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPlayerActor, menu_param_56c) == 0x56CU,
              "MissionPlayerActor menu_param_56c mismatch");
STATIC_ASSERT(offsetof(MissionPlayerActor, profile_570) == 0x570U,
              "MissionPlayerActor profile_570 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerActor, owner_574) == 0x574U,
              "MissionPlayerActor owner_574 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerActor, ctrl_658) == 0x658U,
              "MissionPlayerActor ctrl_658 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerActor, selection_mode_7f0) == 0x7F0U,
              "MissionPlayerActor selection_mode_7f0 mismatch");
#endif

/* Active menu player/controller context passed to mission menu callbacks. */
typedef struct MissionMenuContext {
    u8 reserved_00[0x1CU];          /* TODO: identify menu context fields 0x00-0x1B */
    MissionPlayerActor *player_1c;  /* 0x1C: active player actor */
    MissionControllerSlot *ctrl_20; /* 0x20: active controller slot */
} MissionMenuContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuContext, player_1c) == 0x1CU,
              "MissionMenuContext player_1c mismatch");
STATIC_ASSERT(offsetof(MissionMenuContext, ctrl_20) == 0x20U,
              "MissionMenuContext ctrl_20 mismatch");
#endif

/* Per-player multiplayer session slot (stride 0x42) at gWorldState_0093 + 0x82. */
typedef struct MissionSessionPlayerSlot {
    u8 reserved_00[0x2AU]; /* TODO: identify session player slot fields 0x00-0x29 */
    u8 active_2a;          /* 0x2A: nonzero when player slot is active */
    u8 reserved_2b[0x06U]; /* TODO: identify session player slot fields 0x2B-0x30 */
    s8 controller_port_31; /* 0x31: assigned controller port index (0..3) */
    s8 character_32;       /* 0x32: selected character slot index */
    u8 reserved_33[0x0FU]; /* TODO: identify session player slot fields 0x33-0x41 */
} MissionSessionPlayerSlot;

STATIC_ASSERT(sizeof(MissionSessionPlayerSlot) == 0x42U,
              "MissionSessionPlayerSlot size mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, active_2a) == 0x2AU,
              "MissionSessionPlayerSlot active_2a mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, controller_port_31) == 0x31U,
              "MissionSessionPlayerSlot controller_port_31 mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, character_32) == 0x32U,
              "MissionSessionPlayerSlot character_32 mismatch");

/* Multiplayer session configuration block overlaid at gWorldState_0093. */
typedef struct MissionWorldSessionState {
    u8 reserved_00[0x19U];                                           /* TODO: identify session header fields 0x00-0x18 */
    u8 multiplayer_mode_19;                                          /* 0x19: session mode (2 = co-op) */
    u8 player_count_1a;                                              /* 0x1A: configured player count */
    u8 reserved_1b[0x05U];                                           /* TODO: identify session fields 0x1B-0x1F */
    u8 time_limit_20;                                                /* 0x20: match time limit in minutes (aliases gMissionState_0699) */
    u8 frag_limit_21;                                                /* 0x21: match frag limit (aliases gMissionState_0700) */
    s8 arena_index_22;                                               /* 0x22: selected arena index (aliases gMissionState_0701) */
    u8 game_type_23;                                                 /* 0x23: game type index 0..4 (aliases gWorldState_0096) */
    u8 reserved_24[0x5EU];                                           /* TODO: identify session fields 0x24-0x81 */
    MissionSessionPlayerSlot mp_slots_82[MISSION_PLAYER_PORT_COUNT]; /* 0x82: four multiplayer player slots */
} MissionWorldSessionState;

STATIC_ASSERT(offsetof(MissionWorldSessionState, multiplayer_mode_19) == 0x19U,
              "MissionWorldSessionState multiplayer_mode_19 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, player_count_1a) == 0x1AU,
              "MissionWorldSessionState player_count_1a mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, time_limit_20) == 0x20U,
              "MissionWorldSessionState time_limit_20 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, frag_limit_21) == 0x21U,
              "MissionWorldSessionState frag_limit_21 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, arena_index_22) == 0x22U,
              "MissionWorldSessionState arena_index_22 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, game_type_23) == 0x23U,
              "MissionWorldSessionState game_type_23 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, mp_slots_82) == 0x82U,
              "MissionWorldSessionState mp_slots_82 mismatch");

#endif /* MISSION_MISSION_SCRIPTS_PART07_H */
