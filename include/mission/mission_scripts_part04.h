#ifndef MISSION_MISSION_SCRIPTS_PART04_H
#define MISSION_MISSION_SCRIPTS_PART04_H

#include "common.h"

/* Character selection bounds and unlock bitmasks checked against gMissionState_0695. */
#define MISSION_CHARACTER_COUNT          12U
#define MISSION_CHARACTER_BASE_LIMIT     4
#define MISSION_WORLD_MODE_UNLOCKED      1U
#define MISSION_CHAR_SLOT_3              3
#define MISSION_CHAR_SLOT_6              6
#define MISSION_CHAR_SLOT_7              7
#define MISSION_CHAR_SLOT_8              8
#define MISSION_CHAR_SLOT_9              9
#define MISSION_UNLOCK_FLAG_SLOT_3       0x00000800
#define MISSION_UNLOCK_FLAG_SLOT_6       0x00001000
#define MISSION_UNLOCK_FLAG_SLOT_7       0x00002000
#define MISSION_UNLOCK_FLAG_SLOT_8       0x00004000
#define MISSION_UNLOCK_FLAG_SLOT_9       0x00008000
#define MISSION_CHAR_MENU_ACTION_ID      0x0B

/* Arena selection bounds, game types, and unlock bitmasks. */
#define MISSION_ARENA_COUNT              7U
#define MISSION_ARENA_MAX_INDEX          6
#define MISSION_ARENA_RANDOM             0U
#define MISSION_ARENA_SLOT_1             1U
#define MISSION_ARENA_SLOT_2             2U
#define MISSION_ARENA_SLOT_3             3U
#define MISSION_ARENA_SLOT_4             4U
#define MISSION_ARENA_SLOT_6             6U
#define MISSION_GAME_TYPE_CTF            2U
#define MISSION_GAME_TYPE_KING_OF_HILL   3U
#define MISSION_ARENA_UNLOCK_BIT_4       0x00000020
#define MISSION_ARENA_UNLOCK_BIT_KOH_1   0x00000010
#define MISSION_ARENA_UNLOCK_BIT_KOH_3   0x00020000
#define MISSION_ARENA_UNLOCK_BIT_CTF_2   0x00080000
#define MISSION_ARENA_UNLOCK_BIT_CTF_6   0x00010000
#define MISSION_ARENA_LEVEL_BASE         0x2328
#define MISSION_ARENA_RANDOM_COUNT       6
#define MISSION_TEAM_FLAG_BIT0           0x01U

/* Scrolling credits tab animation and row layout constants. */
#define MISSION_CREDITS_PROGRESS_MAX     100
#define MISSION_CREDITS_PROGRESS_MID     50
#define MISSION_CREDITS_RATE_SCALE       105.0f
#define MISSION_CREDITS_ACTIVE_SCALE     1.0f
#define MISSION_CREDITS_DEPTH_START      (-950.0f)
#define MISSION_CREDITS_DEPTH_DEFAULT    (-450.0f)
#define MISSION_CREDITS_DEPTH_ALT        (-400.0f)
#define MISSION_CREDITS_PERCENT_TO_UNIT  0.01f
#define MISSION_CREDITS_ACTOR_MODE_ALT   2
#define MISSION_CREDITS_TAB_PRIMARY      0
#define MISSION_CREDITS_TAB_SECONDARY    1
#define MISSION_CREDITS_TOP_LINE_RESET   (-8)
#define MISSION_CREDITS_TOP_LINE_WRAP    39
#define MISSION_CREDITS_LINE_COUNT       38U
#define MISSION_CREDITS_PRIMARY_X_BASE   0x145
#define MISSION_CREDITS_PRIMARY_X_DELTA  (-0xEB)
#define MISSION_CREDITS_SECONDARY_X_BASE (-0x140)
#define MISSION_CREDITS_SECONDARY_X_DELTA 0x154
#define MISSION_CREDITS_OVERRIDE_STEP    5
#define MISSION_CREDITS_SCROLL_SPEED     15.0f
#define MISSION_CREDITS_LINE_HEIGHT      9.0f
#define MISSION_CREDITS_ROW0_Y_OFFSET    110.0f
#define MISSION_CREDITS_FADE_BIAS        1.0f
#define MISSION_CREDITS_FADE_SCALE       25.5f
#define MISSION_CREDITS_HUD_SCALE        1.0f
#define MISSION_CREDITS_HUD_SFX_ID       0x99
#define MISSION_MENU_FLAG_400            0x00000400U

/* Multiplayer session, controller polling, and match timer constants. */
#define MISSION_PLAYER_PORT_COUNT        4U
#define MISSION_MATCH_TICKS_PER_MINUTE   900.0
#define MISSION_MATCH_TIME_UNLIMITED     (-1.0f)
#define MISSION_CTRL_CONNECTED_BIT       0x0001U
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

/* Formatted multiplayer option label buffer overlaid at gMissionState_0738. */
typedef struct MissionOptionTextBuffer {
    char text[MISSION_OPTION_TEXT_CAPACITY]; /* 0x00: NUL-terminated formatted label */
} MissionOptionTextBuffer;

STATIC_ASSERT(sizeof(MissionOptionTextBuffer) == 0x30U,
              "MissionOptionTextBuffer size mismatch");

/* Localized prefix string pointer table overlaid at kMissionTable_0027. */
typedef struct MissionArenaPrefixTable {
    const char *reserved_00[11]; /* 0x00-0x2B: preceding localized string slots */
    const char *arena_prefix_2c; /* 0x2C: arena option prefix string */
} MissionArenaPrefixTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionArenaPrefixTable, arena_prefix_2c) == 0x2CU,
              "MissionArenaPrefixTable arena_prefix_2c mismatch");
#endif

/* 38-entry credits line pointer table overlaid at kMissionTable_0619 / 0620. */
typedef struct MissionCreditsLineTable {
    MissionStringSlot *entries[MISSION_CREDITS_LINE_COUNT]; /* 0x00: per-line label slots */
} MissionCreditsLineTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionCreditsLineTable) == 0x98U,
              "MissionCreditsLineTable size mismatch");
#endif

/* Credits tab button payload referenced by MissionMenuItemInstance::label_ptr_14. */
typedef struct MissionCreditsButtonData {
    u32 reserved_00[2]; /* TODO: identify credits button header words 0x00-0x07 */
    s32 tab_id_08;      /* 0x08: credits tab index (0 = primary, 1 = secondary) */
    u32 reserved_0c[2]; /* TODO: identify credits button words 0x0C-0x13 */
    f32 depth_14;       /* 0x14: interpolated 3D panel depth coordinate */
} MissionCreditsButtonData;

STATIC_ASSERT(offsetof(MissionCreditsButtonData, tab_id_08) == 0x08U,
              "MissionCreditsButtonData tab_id_08 mismatch");
STATIC_ASSERT(offsetof(MissionCreditsButtonData, depth_14) == 0x14U,
              "MissionCreditsButtonData depth_14 mismatch");

/* Active credits screen menu context passed to MissionScript_Calc_0050. */
typedef struct MissionCreditsMenuContext {
    s16 selected_index_00; /* 0x00: currently highlighted menu item index */
    u8 reserved_02[0x32U]; /* TODO: identify credits menu fields 0x02-0x33 */
    f32 state_scale_34;    /* 0x34: menu active scale (1.0f when active) */
} MissionCreditsMenuContext;

STATIC_ASSERT(offsetof(MissionCreditsMenuContext, state_scale_34) == 0x34U,
              "MissionCreditsMenuContext state_scale_34 mismatch");

/* Runtime menu item instance (stride 0x28 on 32-bit N64). */
typedef struct MissionMenuItemInstance {
    s32 index_00;       /* 0x00: item index or slot identifier */
    s16 item_type_04;   /* 0x04: item type code */
    u16 reserved_06;    /* 0x06: alignment padding */
    u32 flags_08;       /* 0x08: runtime item flags */
    u16 pos_x_0c;       /* 0x0C: horizontal screen position */
    s16 pos_y_0e;       /* 0x0E: vertical screen position */
    u8 color_r_10;      /* 0x10: red color component */
    u8 color_g_11;      /* 0x11: green color component */
    u8 color_b_12;      /* 0x12: blue color component */
    u8 color_a_13;      /* 0x13: alpha color component */
    void *label_ptr_14; /* 0x14: label slot or button payload pointer */
    void *def_18;       /* 0x18: static item definition pointer */
    s32 opacity_1c;     /* 0x1C: runtime opacity or fade progress */
    void *ext_data_20;  /* 0x20: extended per-item buffer */
    s32 user_data_24;   /* 0x24: per-item user parameter */
} MissionMenuItemInstance;

STATIC_ASSERT(offsetof(MissionMenuItemInstance, flags_08) == 0x08U,
              "MissionMenuItemInstance flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, pos_x_0c) == 0x0CU,
              "MissionMenuItemInstance pos_x_0c mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, pos_y_0e) == 0x0EU,
              "MissionMenuItemInstance pos_y_0e mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuItemInstance) == 0x28U,
              "MissionMenuItemInstance size mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, label_ptr_14) == 0x14U,
              "MissionMenuItemInstance label_ptr_14 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, opacity_1c) == 0x1CU,
              "MissionMenuItemInstance opacity_1c mismatch");
#endif

/* Active runtime menu instance carrying its item array pointer at offset 0x0C. */
typedef struct MissionMenuInstance {
    u32 reserved_00[3]; /* TODO: identify menu header fields 0x00-0x0B */
    void *items_0c;     /* 0x0C: runtime menu item instance array */
} MissionMenuInstance;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuInstance, items_0c) == 0x0CU,
              "MissionMenuInstance items_0c mismatch");
#endif

/* Menu navigation stack handle passed to MissionScript_Update_0002. */
typedef struct MissionMenuStack {
    u32 word_00; /* TODO: identify menu stack header word */
} MissionMenuStack;

/* Dialog callback slot overlaid at kMissionTable_0615. */
typedef struct MissionCallbackSlot {
    void *callback_00; /* 0x00: active confirm/dismiss callback pointer */
} MissionCallbackSlot;

typedef void (*MissionDialogSetupFn)(void *items);
typedef s32 (*MissionConfirmCallbackFn)(s32 param);

/* Unions for ISO-clean opaque-to-function-pointer conversion without pointer casts. */
typedef union MissionDialogSetupCast {
    void *raw;
    MissionDialogSetupFn fn;
} MissionDialogSetupCast;

typedef union MissionConfirmCallbackCast {
    MissionConfirmCallbackFn fn;
    void *raw;
} MissionConfirmCallbackCast;

/* Per-port controller state entry (stride 0x218) overlaid at gActorState_0074. */
typedef struct MissionControllerSlot {
    s8 port_index_00;       /* 0x00: controller port index (0..3) */
    u8 reserved_01[0x217U]; /* TODO: identify controller slot fields 0x01-0x217 */
} MissionControllerSlot;

STATIC_ASSERT(sizeof(MissionControllerSlot) == 0x218U,
              "MissionControllerSlot size mismatch");

/* Per-port controller connection status entry (stride 0x218) overlaid at gCoreState_0095. */
typedef struct MissionControllerStatusSlot {
    u16 connected_flags_00; /* 0x00: bit 0 set when controller port is connected */
    u8 reserved_02[0x216U]; /* TODO: identify remaining controller fields */
} MissionControllerStatusSlot;

STATIC_ASSERT(sizeof(MissionControllerStatusSlot) == 0x218U,
              "MissionControllerStatusSlot size mismatch");

/* Player profile configuration referenced by MissionPlayerActor::profile_570. */
typedef struct MissionPlayerProfile {
    u8 reserved_00[0x32U]; /* TODO: identify profile fields 0x00-0x31 */
    s8 character_32;       /* 0x32: selected character slot index */
} MissionPlayerProfile;

STATIC_ASSERT(offsetof(MissionPlayerProfile, character_32) == 0x32U,
              "MissionPlayerProfile character_32 mismatch");

/* Player actor referenced by MissionMenuContext::player_1c. */
typedef struct MissionPlayerActor {
    u8 reserved_00[0x570U];            /* TODO: identify player fields 0x000-0x56F */
    MissionPlayerProfile *profile_570; /* 0x570: player profile configuration */
} MissionPlayerActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPlayerActor, profile_570) == 0x570U,
              "MissionPlayerActor profile_570 mismatch");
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

/* Per-player session slot (stride 0x42) at gMissionState_0703 and gWorldState_0093 + 0x82. */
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
    u8 reserved_00[0x20U];                                           /* TODO: identify session header fields 0x00-0x1F */
    u8 time_limit_20;                                                /* 0x20: match time limit in minutes */
    u8 frag_limit_21;                                                /* 0x21: match frag limit */
    u8 arena_index_22;                                               /* 0x22: selected arena index (0 = random, 1..6) */
    u8 game_type_23;                                                 /* 0x23: game type index (aliases gWorldState_0096) */
    u8 flags_24;                                                     /* 0x24: multiplayer option bitmask (bit 0 = team mode) */
    u8 reserved_25[0x1BU];                                           /* TODO: identify session fields 0x25-0x3F */
    MissionSessionPlayerSlot primary_slot_40;                        /* 0x40: single-player slot (aliases gMissionState_0703) */
    MissionSessionPlayerSlot mp_slots_82[MISSION_PLAYER_PORT_COUNT]; /* 0x82: four multiplayer player slots */
} MissionWorldSessionState;

STATIC_ASSERT(offsetof(MissionWorldSessionState, time_limit_20) == 0x20U,
              "MissionWorldSessionState time_limit_20 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, frag_limit_21) == 0x21U,
              "MissionWorldSessionState frag_limit_21 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, arena_index_22) == 0x22U,
              "MissionWorldSessionState arena_index_22 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, game_type_23) == 0x23U,
              "MissionWorldSessionState game_type_23 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, flags_24) == 0x24U,
              "MissionWorldSessionState flags_24 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, primary_slot_40) == 0x40U,
              "MissionWorldSessionState primary_slot_40 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, mp_slots_82) == 0x82U,
              "MissionWorldSessionState mp_slots_82 mismatch");

/* Active multiplayer match rules and status block overlaid at gWorldState_0099. */
typedef struct MissionMatchState {
    u8 reserved_00[0x14U]; /* TODO: identify match header fields 0x00-0x13 */
    f32 time_remaining_14; /* 0x14: remaining match ticks (-1.0f if unlimited) */
    s32 frag_limit_18;     /* 0x18: target frag limit */
    s32 flag_1c;           /* 0x1C: match completion gate flag */
    s32 flag_20;           /* 0x20: match completion latched flag */
    s32 team_mode_24;      /* 0x24: team play enabled flag */
    s32 flag_28;           /* 0x28: secondary match status flag */
    s32 slot_2c;           /* 0x2C: TODO: identify match state word cleared on init */
    s32 slot_30;           /* 0x30: TODO: identify match state word cleared on init */
    s32 slot_34;           /* 0x34: TODO: identify match state word cleared on init */
    s32 slot_38;           /* 0x38: TODO: identify match state word cleared on init */
    s32 slot_3c;           /* 0x3C: TODO: identify match state word initialized to 1 */
    s32 slot_40;           /* 0x40: TODO: identify match state word initialized to 1 */
    s32 slot_44;           /* 0x44: TODO: identify match mode parameter at 0x44 */
} MissionMatchState;

STATIC_ASSERT(offsetof(MissionMatchState, time_remaining_14) == 0x14U,
              "MissionMatchState time_remaining_14 mismatch");
STATIC_ASSERT(offsetof(MissionMatchState, frag_limit_18) == 0x18U,
              "MissionMatchState frag_limit_18 mismatch");
STATIC_ASSERT(offsetof(MissionMatchState, team_mode_24) == 0x24U,
              "MissionMatchState team_mode_24 mismatch");
STATIC_ASSERT(offsetof(MissionMatchState, slot_3c) == 0x3CU,
              "MissionMatchState slot_3c mismatch");
STATIC_ASSERT(offsetof(MissionMatchState, slot_40) == 0x40U,
              "MissionMatchState slot_40 mismatch");
STATIC_ASSERT(offsetof(MissionMatchState, slot_44) == 0x44U,
              "MissionMatchState slot_44 mismatch");

#endif /* MISSION_MISSION_SCRIPTS_PART04_H */
