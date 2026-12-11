#ifndef MISSION_MISSION_SCRIPTS_PART14_H
#define MISSION_MISSION_SCRIPTS_PART14_H

#include "common.h"

#define MISSION_MAX_PLAYERS             4
#define MISSION_TOGGLE_MIN              0
#define MISSION_TOGGLE_MAX              1
#define MISSION_HUD_OPACITY_STEP        0x10
#define MISSION_HUD_OPACITY_MIN         0
#define MISSION_HUD_OPACITY_MAX         0x100
#define MISSION_HUD_OPACITY_MAX_STEP    0x10
#define MISSION_HUD_ALPHA_MAX           0xFFU
#define MISSION_SETTING_MIDPOINT        0x80
#define MISSION_SETTING_STEP            8
#define MISSION_SETTING_MIN             8
#define MISSION_SETTING_MAX             0xF8
#define MISSION_MENU_ITEM_ENABLED_FLAG  0x01000000U
#define MISSION_DISPLAY_MODE_LOCKED     2
#define MISSION_WORLD_STATE_GATE_7      7
#define MISSION_WORLD_STATE_GATE_12     0x0C
#define MISSION_BASE_MEM_SIZE_4M        0x400000U
#define MISSION_DISPLAY_SWITCH_COOLDOWN 18.0f
#define MISSION_TEAM_SCORE_MIN          0
#define MISSION_TEAM_SCORE_MAX          999
#define MISSION_TEAM_OBJ_WEIGHT         10
#define MISSION_OPTION_TEXT_CAPACITY    48U

/* Single 32-bit signed word slot overlaid on global state tables. */
typedef struct MissionWordSlot {
    s32 value; /* 0x00: 32-bit signed state value */
} MissionWordSlot;

STATIC_ASSERT(sizeof(MissionWordSlot) == 0x04U,
              "MissionWordSlot size mismatch");

/* Single mutable string buffer pointer slot overlaid on scoreboard text pointer tables. */
typedef struct MissionTextPtrSlot {
    char *buf_00; /* 0x00: destination buffer for formatted stat text */
} MissionTextPtrSlot;

/* Opaque localized label descriptor returned by display-mode label lookup. */
typedef struct MissionLabelDescriptor {
    const char *label_00; /* 0x00: localized label string pointer */
} MissionLabelDescriptor;

/* Adjacent static-limit label and printf format string pair in mission text tables. */
typedef struct MissionFormattedLabelEntry {
    const char *limit_label_00; /* 0x00: static label at table symbol */
    const char *format_str_04;  /* 0x04: printf format string at table symbol + 0x04 */
} MissionFormattedLabelEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionFormattedLabelEntry, format_str_04) == 0x04U,
              "MissionFormattedLabelEntry format_str_04 mismatch");
#endif

/* Formatted option text buffer overlaid at gMissionState_0748..0750. */
typedef struct MissionOptionTextBuffer {
    char text[MISSION_OPTION_TEXT_CAPACITY]; /* 0x00: NUL-terminated formatted label */
} MissionOptionTextBuffer;

STATIC_ASSERT(sizeof(MissionOptionTextBuffer) == 0x30U,
              "MissionOptionTextBuffer size mismatch");

/* HUD opacity and clamped alpha pair overlaid at gMissionState_0696. */
typedef struct MissionHudOpacityState {
    u16 hud_opacity_00; /* 0x00: HUD opacity setting (0..0x100 in steps of 0x10) */
    u8 hud_alpha_02;    /* 0x02: clamped HUD alpha byte (0..0xFF) */
    u8 reserved_03;     /* TODO: identify trailing HUD opacity state byte at 0x03 */
} MissionHudOpacityState;

STATIC_ASSERT(offsetof(MissionHudOpacityState, hud_alpha_02) == 0x02U,
              "MissionHudOpacityState hud_alpha_02 mismatch");
STATIC_ASSERT(sizeof(MissionHudOpacityState) == 0x04U,
              "MissionHudOpacityState size mismatch");

/* Global frame timing block overlaid at kCameraTable_0008. */
typedef struct MissionFrameTiming {
    u32 reserved_00; /* TODO: identify timing header word at 0x00 */
    f32 delta_time;  /* 0x04: per-frame elapsed time in seconds */
} MissionFrameTiming;

STATIC_ASSERT(offsetof(MissionFrameTiming, delta_time) == 0x04U,
              "MissionFrameTiming delta_time mismatch");

/* Per-player session profile slot (stride 0x42) at gMissionState_0703 and gWorldState_0093 + 0x82. */
typedef struct MissionSessionPlayerSlot {
    u8 reserved_00[0x22U];           /* TODO: identify player slot fields 0x00-0x21 */
    u16 kills_22[MISSION_MAX_PLAYERS]; /* 0x22: kills scored against players 0..3 */
    u8 active_2a;                    /* 0x2A: nonzero when player slot is active */
    u8 setting_2b;                   /* 0x2B: signed-midpoint control sensitivity/offset (0x08..0xF8) */
    u8 setting_2c;                   /* 0x2C: signed-midpoint control sensitivity/offset (0x08..0xF8) */
    s8 scheme_2d;                    /* 0x2D: control scheme index */
    u8 toggle_2e;                    /* 0x2E: binary player control option */
    u8 toggle_2f;                    /* 0x2F: binary player control option */
    u8 toggle_30;                    /* 0x30: binary player control option (0..1) */
    s8 profile_id_31;                /* 0x31: player profile slot index */
    u8 slot_32;                      /* 0x32: profile option byte */
    u8 slot_33;                      /* 0x33: binary player profile toggle (0..1) */
    u8 reserved_34[0x0EU];           /* TODO: identify trailing player slot fields 0x34-0x41 */
} MissionSessionPlayerSlot;

STATIC_ASSERT(sizeof(MissionSessionPlayerSlot) == 0x42U,
              "MissionSessionPlayerSlot size mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, kills_22) == 0x22U,
              "MissionSessionPlayerSlot kills_22 mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, setting_2b) == 0x2BU,
              "MissionSessionPlayerSlot setting_2b mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, setting_2c) == 0x2CU,
              "MissionSessionPlayerSlot setting_2c mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, toggle_30) == 0x30U,
              "MissionSessionPlayerSlot toggle_30 mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, slot_33) == 0x33U,
              "MissionSessionPlayerSlot slot_33 mismatch");

/* Global session options block overlaid at gWorldState_0093. */
typedef struct MissionSessionState {
    u8 reserved_00[0x40U];                                  /* TODO: identify session header fields 0x00-0x3F */
    MissionSessionPlayerSlot primary_slot_40;               /* 0x40: single-player profile slot */
    MissionSessionPlayerSlot mp_slots_82[MISSION_MAX_PLAYERS]; /* 0x82: four multiplayer profile slots */
} MissionSessionState;

STATIC_ASSERT(offsetof(MissionSessionState, primary_slot_40) == 0x40U,
              "MissionSessionState primary_slot_40 mismatch");
STATIC_ASSERT(offsetof(MissionSessionState, mp_slots_82) == 0x82U,
              "MissionSessionState mp_slots_82 mismatch");

/* Single player row in the multiplayer kill matrix overlaid at gMissionState_0706. */
typedef struct MissionKillMatrixRow {
    u16 kills[MISSION_MAX_PLAYERS]; /* 0x00: kills scored against each player (0..3) */
    u8 reserved_08[0x3AU];          /* TODO: identify remaining per-player stats 0x08-0x41 */
} MissionKillMatrixRow;

STATIC_ASSERT(sizeof(MissionKillMatrixRow) == 0x42U,
              "MissionKillMatrixRow size mismatch");

typedef struct MissionKillMatrix {
    MissionKillMatrixRow rows[MISSION_MAX_PLAYERS]; /* 0x00: 4 player kill rows */
} MissionKillMatrix;

STATIC_ASSERT(sizeof(MissionKillMatrix) == 0x108U,
              "MissionKillMatrix size mismatch");

/* Team match objective score block overlaid at gWorldState_0099. */
typedef struct MissionTeamMatchScores {
    u8 reserved_00[0x2CU]; /* TODO: identify match state fields 0x00-0x2B */
    s32 team0_obj_2c;      /* 0x2C: team 0 objective count */
    s32 team1_obj_30;      /* 0x30: team 1 objective count */
} MissionTeamMatchScores;

STATIC_ASSERT(offsetof(MissionTeamMatchScores, team0_obj_2c) == 0x2CU,
              "MissionTeamMatchScores team0_obj_2c mismatch");
STATIC_ASSERT(offsetof(MissionTeamMatchScores, team1_obj_30) == 0x30U,
              "MissionTeamMatchScores team1_obj_30 mismatch");

/* Menu entry descriptor updated by mission options callbacks. */
typedef struct MissionMenuItem {
    u32 reserved_00[2]; /* TODO: identify menu item header words 0x00-0x07 */
    u32 flags_08;       /* 0x08: menu item status/enable flags */
    u32 reserved_0c[2]; /* TODO: identify menu item words 0x0C-0x13 */
    void *label_ptr_14; /* 0x14: pointer to localized text descriptor */
} MissionMenuItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuItem, flags_08) == 0x08U,
              "MissionMenuItem flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, label_ptr_14) == 0x14U,
              "MissionMenuItem label_ptr_14 mismatch");
#endif

/* Player actor entry inside the 4-player array at gRenderState_0109 (0xD18 bytes). */
typedef struct MissionPlayerActor {
    u8 reserved_00[0x568U];                /* TODO: identify player actor fields 0x000-0x567 */
    s32 active_568;                        /* 0x568: nonzero when player slot is active */
    u32 reserved_56c;                      /* TODO: identify player actor word at 0x56C */
    MissionSessionPlayerSlot *profile_570; /* 0x570: active player profile slot */
    u8 reserved_574[0x27CU];               /* TODO: identify player actor fields 0x574-0x7EF */
    s32 team_7f0;                          /* 0x7F0: team assignment (0 = team 0, nonzero = team 1) */
    u8 reserved_7f4[0x524U];               /* TODO: identify trailing player actor fields 0x7F4-0xD17 */
} MissionPlayerActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionPlayerActor) == 0xD18U,
              "MissionPlayerActor size mismatch");
STATIC_ASSERT(offsetof(MissionPlayerActor, active_568) == 0x568U,
              "MissionPlayerActor active_568 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerActor, profile_570) == 0x570U,
              "MissionPlayerActor profile_570 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerActor, team_7f0) == 0x7F0U,
              "MissionPlayerActor team_7f0 mismatch");
#endif

/* Active menu context passed to mission options menu callbacks. */
typedef struct MissionMenuContext {
    u8 reserved_00[0x1CU];         /* TODO: identify menu context fields 0x00-0x1B */
    MissionPlayerActor *player_1c; /* 0x1C: active player actor */
} MissionMenuContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuContext, player_1c) == 0x1CU,
              "MissionMenuContext player_1c mismatch");
#endif

#endif /* MISSION_MISSION_SCRIPTS_PART14_H */
