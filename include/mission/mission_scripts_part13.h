#ifndef MISSION_MISSION_SCRIPTS_PART13_H
#define MISSION_MISSION_SCRIPTS_PART13_H

#include "common.h"

#define MISSION_PLAYER_PORT_COUNT        4U
#define MISSION_SESSION_FLAGS30_COUNT    10U
#define MISSION_DEFAULT_NAME_LEN         8
#define MISSION_DEFAULT_VOLUME           0xB4U
#define MISSION_DEFAULT_HUD_OPACITY      0x90U
#define MISSION_DEFAULT_SETTING_MIDPOINT 0x80U
#define MISSION_DEFAULT_SCALE            1.0f

#define MISSION_SESSION_MODE_NORMAL      0x10
#define MISSION_SESSION_MODE_HARD        0x20

#define MISSION_MENU_ITEM_ENABLED_FLAG   0x01000000U
#define MISSION_WORLD_MODE_UNLOCKED      2U
#define MISSION_WORLD_STATE_GATE_7       7
#define MISSION_OPTION_FLAG_BIT1         0x02U

#define MISSION_CONTROL_SCHEME_MIN       0
#define MISSION_CONTROL_SCHEME_MAX       4
#define MISSION_OPTION_TOGGLE_MIN        0
#define MISSION_OPTION_TOGGLE_MAX        1
#define MISSION_OPTION_TEXT_CAPACITY     32U

/* Single 32-bit signed word slot overlaid on global world state tables. */
typedef struct MissionWordSlot {
    s32 value; /* 0x00: 32-bit signed state value */
} MissionWordSlot;

STATIC_ASSERT(sizeof(MissionWordSlot) == 0x04U,
              "MissionWordSlot size mismatch");

/* Single localized string pointer slot overlaid on kMissionTable_0139 / 0140. */
typedef struct MissionStringSlot {
    const char *text_00; /* 0x00: pointer to localized string */
} MissionStringSlot;

/* Formatted option label string buffer overlaid at gMissionState_0751. */
typedef struct MissionOptionTextBuffer {
    char text[MISSION_OPTION_TEXT_CAPACITY]; /* 0x00: NUL-terminated formatted label */
} MissionOptionTextBuffer;

STATIC_ASSERT(sizeof(MissionOptionTextBuffer) == 0x20U,
              "MissionOptionTextBuffer size mismatch");

/* Localized label pointer table overlaid at kMissionTable_0027. */
typedef struct MissionOptionPrefixTable {
    const char *reserved_00[10]; /* 0x00..0x24: preceding localized string slots */
    const char *option_label_28; /* 0x28: option prefix label formatted in MissionScript_Update_0197 */
} MissionOptionPrefixTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionOptionPrefixTable, option_label_28) == 0x28U,
              "MissionOptionPrefixTable option_label_28 mismatch");
#endif

/* Default 8-byte player name pointer table overlaid at kMissionTable_0152. */
typedef struct MissionDefaultNameTable {
    const u8 *prev_label_00;                            /* 0x00: preceding label slot (kMissionTable_0152) */
    const u8 *default_names_04[MISSION_PLAYER_PORT_COUNT]; /* 0x04..0x10: default names for profile IDs 0..3 */
} MissionDefaultNameTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionDefaultNameTable, default_names_04) == 0x04U,
              "MissionDefaultNameTable default_names_04 mismatch");
#endif

/* Per-player session profile slot (stride 0x42) at gMissionState_0703 and gWorldState_0093 + 0x82. */
typedef struct MissionSessionPlayerSlot {
    u8 reserved_00[0x2AU];              /* TODO: identify session player slot fields 0x00-0x29 */
    u8 active_2a;                       /* 0x2A: nonzero when player slot is active */
    u8 setting_2b;                      /* 0x2B: default 0x80 control/profile byte */
    u8 setting_2c;                      /* 0x2C: default 0x80 control/profile byte */
    s8 scheme_2d;                       /* 0x2D: control scheme index (0..4) */
    u8 toggle_2e;                       /* 0x2E: binary player control option (0..1) */
    u8 toggle_2f;                       /* 0x2F: binary player control option (0..1) */
    u8 toggle_30;                       /* 0x30: binary player control option (0..1; default 1) */
    s8 profile_id_31;                   /* 0x31: player profile slot index (0..3) */
    u8 slot_32;                         /* 0x32: default 0 profile byte */
    u8 slot_33;                         /* 0x33: default 1 profile byte */
    u8 handicap_34;                     /* 0x34: multiplayer handicap level (default 0) */
    u8 name_35[MISSION_DEFAULT_NAME_LEN]; /* 0x35..0x3C: 8-byte player profile name */
    u8 reserved_3d[0x05U];              /* TODO: identify trailing player slot bytes 0x3D-0x41 */
} MissionSessionPlayerSlot;

STATIC_ASSERT(sizeof(MissionSessionPlayerSlot) == 0x42U,
              "MissionSessionPlayerSlot size mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, active_2a) == 0x2AU,
              "MissionSessionPlayerSlot active_2a mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, scheme_2d) == 0x2DU,
              "MissionSessionPlayerSlot scheme_2d mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, profile_id_31) == 0x31U,
              "MissionSessionPlayerSlot profile_id_31 mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, name_35) == 0x35U,
              "MissionSessionPlayerSlot name_35 mismatch");

/* Global session/options state block overlaid at gWorldState_0093. */
typedef struct MissionSessionState {
    u32 active_cheats_00;                                            /* 0x00: active cheat bitmask */
    u32 unlocked_cheats_04;                                          /* 0x04: unlocked cheat bitmask */
    s32 mode_word_08;                                                /* 0x08: session mode word (0x10 or 0x20) */
    u32 slot_0c;                                                     /* 0x0C: session state word cleared on init */
    u16 hud_opacity_10;                                              /* 0x10: HUD opacity setting (default 0x90) */
    u8 hud_alpha_12;                                                 /* 0x12: HUD alpha byte copied from low byte of hud_opacity_10 */
    u8 stereo_enabled_13;                                            /* 0x13: stereo audio toggle (default 1) */
    u8 music_volume_14;                                              /* 0x14: music volume (default 0xB4) */
    u8 sfx_volume_15;                                                /* 0x15: SFX volume (default 0xB4) */
    u8 reserved_16;                                                  /* TODO: identify session byte at 0x16 */
    u8 slot_17;                                                      /* 0x17: default 1 session byte */
    u8 slot_18;                                                      /* 0x18: default 0 session byte */
    u8 multiplayer_mode_19;                                          /* 0x19: 0=single-player, 1=multiplayer, 2=co-op */
    u8 player_count_1a;                                              /* 0x1A: configured player count (default 1) */
    u8 slot_1b;                                                      /* 0x1B: default 0 session byte */
    f32 scale_1c;                                                    /* 0x1C: default 1.0f session float */
    u8 slot_20;                                                      /* 0x20: default 10 session byte */
    u8 slot_21;                                                      /* 0x21: default 0 session byte */
    u8 slot_22;                                                      /* 0x22: default 0 session byte */
    u8 world_mode_23;                                                /* 0x23: world/unlock mode (aliases gWorldState_0096) */
    u8 flags_24;                                                     /* 0x24: option bitmask (aliases gMissionState_0702) */
    u8 slots_25[4];                                                  /* 0x25..0x28: zero-initialized session bytes */
    u8 slot_29;                                                      /* 0x29: default 1 session byte */
    u8 slot_2a;                                                      /* 0x2A: default 10 session byte */
    u8 slots_2b[3];                                                  /* 0x2B..0x2D: zero-initialized session bytes */
    u8 slot_2e;                                                      /* 0x2E: default 1 session byte */
    u8 reserved_2f;                                                  /* TODO: identify session byte at 0x2F */
    u8 flags_30[MISSION_SESSION_FLAGS30_COUNT];                      /* 0x30..0x39: 10 default-1 enable bytes */
    u8 reserved_3a[2];                                               /* TODO: identify session bytes 0x3A-0x3B */
    u8 slot_3c;                                                      /* 0x3C: default 0 session byte */
    u8 slot_3d;                                                      /* 0x3D: default 3 session byte */
    u8 slot_3e;                                                      /* 0x3E: default 0 session byte */
    u8 slot_3f;                                                      /* 0x3F: default 3 session byte */
    MissionSessionPlayerSlot primary_slot_40;                        /* 0x40: single-player slot (aliases gMissionState_0703) */
    MissionSessionPlayerSlot mp_slots_82[MISSION_PLAYER_PORT_COUNT]; /* 0x82: four multiplayer player slots */
    u8 slot_18a;                                                     /* 0x18A: trailing session flag cleared on init */
    u8 slot_18b;                                                     /* 0x18B: trailing session flag cleared on init */
} MissionSessionState;

STATIC_ASSERT(offsetof(MissionSessionState, hud_opacity_10) == 0x10U,
              "MissionSessionState hud_opacity_10 mismatch");
STATIC_ASSERT(offsetof(MissionSessionState, scale_1c) == 0x1CU,
              "MissionSessionState scale_1c mismatch");
STATIC_ASSERT(offsetof(MissionSessionState, flags_24) == 0x24U,
              "MissionSessionState flags_24 mismatch");
STATIC_ASSERT(offsetof(MissionSessionState, flags_30) == 0x30U,
              "MissionSessionState flags_30 mismatch");
STATIC_ASSERT(offsetof(MissionSessionState, slot_3c) == 0x3CU,
              "MissionSessionState slot_3c mismatch");
STATIC_ASSERT(offsetof(MissionSessionState, primary_slot_40) == 0x40U,
              "MissionSessionState primary_slot_40 mismatch");
STATIC_ASSERT(offsetof(MissionSessionState, mp_slots_82) == 0x82U,
              "MissionSessionState mp_slots_82 mismatch");
STATIC_ASSERT(offsetof(MissionSessionState, slot_18a) == 0x18AU,
              "MissionSessionState slot_18a mismatch");
STATIC_ASSERT(sizeof(MissionSessionState) == 0x18CU,
              "MissionSessionState size mismatch");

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

/* Player actor referenced by MissionMenuContext::player_1c. */
typedef struct MissionPlayerActor {
    u8 reserved_00[0x570U];                /* TODO: identify player actor fields 0x000-0x56F */
    MissionSessionPlayerSlot *profile_570; /* 0x570: active player profile slot */
} MissionPlayerActor;

STATIC_ASSERT(offsetof(MissionPlayerActor, profile_570) == 0x570U,
              "MissionPlayerActor profile_570 mismatch");

/* Active menu context passed to mission options menu callbacks. */
typedef struct MissionMenuContext {
    u8 reserved_00[0x14U];         /* TODO: identify menu context fields 0x00-0x13 */
    void *active_screen_14;        /* 0x14: current menu screen descriptor */
    u32 reserved_18;               /* TODO: identify menu context word at 0x18 */
    MissionPlayerActor *player_1c; /* 0x1C: active player actor */
} MissionMenuContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuContext, active_screen_14) == 0x14U,
              "MissionMenuContext active_screen_14 mismatch");
STATIC_ASSERT(offsetof(MissionMenuContext, player_1c) == 0x1CU,
              "MissionMenuContext player_1c mismatch");
#endif

#endif /* MISSION_MISSION_SCRIPTS_PART13_H */
