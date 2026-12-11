#ifndef MISSION_MISSION_SCRIPTS_PART06_H
#define MISSION_MISSION_SCRIPTS_PART06_H

#include "common.h"

#define MISSION_CHARACTER_COUNT           12U
#define MISSION_CHARACTER_BASE_LIMIT      4
#define MISSION_CHAR_SLOT_3               3
#define MISSION_CHAR_SLOT_6               6
#define MISSION_CHAR_SLOT_7               7
#define MISSION_CHAR_SLOT_8               8
#define MISSION_CHAR_SLOT_9               9
#define MISSION_UNLOCK_FLAG_SLOT_3        0x0800
#define MISSION_UNLOCK_FLAG_SLOT_6        0x1000
#define MISSION_UNLOCK_FLAG_SLOT_7        0x2000
#define MISSION_UNLOCK_FLAG_SLOT_8        0x4000
#define MISSION_UNLOCK_FLAG_SLOT_9        0x8000
#define MISSION_CHAR_MODEL_SLOT           0x0B
#define MISSION_WORLD_MODE_UNLOCKED       1U

#define MISSION_MENU_ALPHA_100            0x64
#define MISSION_MENU_ALPHA_OPAQUE         0xFF
#define MISSION_MENU_FLAG_400             0x400U
#define MISSION_TEXT_FULL_PERCENT         100

#define MISSION_CREDITS_INIT_TOP_LINE     (-8)
#define MISSION_CREDITS_INIT_OFFSET       (-950.0f)
#define MISSION_CREDITS_SCALE_X_FACTOR    0.0016666668234393f
#define MISSION_CREDITS_SCALE_Y_FACTOR    0.002222222276031971f
#define MISSION_CREDITS_MODE_PRIMARY      0
#define MISSION_CREDITS_MODE_ALT          1
#define MISSION_CREDITS_ICON_X_OFFSET     0xB4U
#define MISSION_CREDITS_HEADER_X_OFFSET   0x44U
#define MISSION_CREDITS_ICON_PRIMARY_ID   0x4B2
#define MISSION_CREDITS_ICON_ALT_ID       0x4B4
#define MISSION_CREDITS_LINE_COUNT        38U
#define MISSION_CREDITS_ROW1_Y_OFFSET     120.0f
#define MISSION_CREDITS_ROW2_Y_OFFSET     130.0f
#define MISSION_CREDITS_ROW3_Y_OFFSET     140.0f
#define MISSION_CREDITS_ROW4_Y_OFFSET     150.0f

/* Single 32-bit signed integer slot overlaid on global byte tables. */
typedef struct MissionWordSlot {
    s32 value; /* 0x00: 32-bit signed integer value */
} MissionWordSlot;

STATIC_ASSERT(sizeof(MissionWordSlot) == 0x04U,
              "MissionWordSlot size mismatch");

/* Single 16-bit unsigned halfword slot overlaid on global byte tables. */
typedef struct MissionHalfwordSlot {
    u16 value; /* 0x00: 16-bit unsigned value */
} MissionHalfwordSlot;

STATIC_ASSERT(sizeof(MissionHalfwordSlot) == 0x02U,
              "MissionHalfwordSlot size mismatch");

/* Single 32-bit float slot overlaid on global byte tables. */
typedef struct MissionFloatSlot {
    f32 value; /* 0x00: 32-bit floating-point value */
} MissionFloatSlot;

STATIC_ASSERT(sizeof(MissionFloatSlot) == 0x04U,
              "MissionFloatSlot size mismatch");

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

/* Controller descriptor referenced by MissionMenuContext::ctrl_20. */
typedef struct MissionControllerRef {
    s8 port_index_00; /* 0x00: controller / player port index (0..3) */
} MissionControllerRef;

/* Player profile configuration referenced by MissionPlayerActor::profile_570. */
typedef struct MissionPlayerProfile {
    u8 reserved_00[0x32U]; /* TODO: identify profile fields 0x00-0x31 */
    s8 character_32;       /* 0x32: selected character slot index */
} MissionPlayerProfile;

STATIC_ASSERT(offsetof(MissionPlayerProfile, character_32) == 0x32U,
              "MissionPlayerProfile character_32 mismatch");

/* Player actor referenced by MissionMenuContext::player_1c or entity slot 0. */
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

/* Opaque text context forwarded to MissionText_Get_0042. */
typedef struct MissionTextContext {
    u32 word_00; /* TODO: identify text context header word */
} MissionTextContext;

/* Option descriptor pointed to by MissionMenuItem::label_ptr_14 in selection callbacks. */
typedef struct MissionCharacterOptionDesc {
    u8 reserved_00[0x0BU]; /* TODO: identify option descriptor bytes 0x00-0x0A */
    u8 character_id_0b;    /* 0x0B: character slot index copied into player profile */
} MissionCharacterOptionDesc;

STATIC_ASSERT(offsetof(MissionCharacterOptionDesc, character_id_0b) == 0x0BU,
              "MissionCharacterOptionDesc character_id_0b mismatch");

/* Menu entry descriptor updated by character selection and credits row callbacks. */
typedef struct MissionMenuItem {
    u8 reserved_00[0x08U]; /* TODO: identify menu item fields 0x00-0x07 */
    u32 flags_08;          /* 0x08: menu item flags (bit 0x400 cleared on credits rows) */
    u16 pos_x_0c;          /* 0x0C: horizontal screen position */
    s16 pos_y_0e;          /* 0x0E: vertical screen position */
    u32 word_10;           /* 0x10: TODO: identify menu item word at 0x10 */
    void *label_ptr_14;    /* 0x14: pointer to label/option descriptor */
    u32 word_18;           /* 0x18: TODO: identify menu item word at 0x18 */
    s32 opacity_1c;        /* 0x1C: item opacity / weight parameter (0x64 or 0xFF) */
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

/* Icon menu entry whose 0x14 slot stores an integer graphic identifier. */
typedef struct MissionMenuIconItem {
    u8 reserved_00[0x0CU]; /* TODO: identify icon item fields 0x00-0x0B */
    u16 pos_x_0c;          /* 0x0C: horizontal screen position */
    u16 reserved_0e;       /* 0x0E: TODO: identify halfword at 0x0E */
    u32 word_10;           /* 0x10: TODO: identify word at 0x10 */
    s32 icon_id_14;        /* 0x14: icon / sprite identifier (0x4B2 or 0x4B4) */
} MissionMenuIconItem;

STATIC_ASSERT(offsetof(MissionMenuIconItem, pos_x_0c) == 0x0CU,
              "MissionMenuIconItem pos_x_0c mismatch");
STATIC_ASSERT(offsetof(MissionMenuIconItem, icon_id_14) == 0x14U,
              "MissionMenuIconItem icon_id_14 mismatch");

/* Draw style transform block passed to MissionScript_Update_0086. */
typedef struct MissionDrawStyle {
    u8 reserved_00[0x0CU]; /* TODO: identify draw style fields 0x00-0x0B */
    f32 scale_x_0c;        /* 0x0C: horizontal scale factor */
    f32 scale_y_10;        /* 0x10: vertical scale factor */
} MissionDrawStyle;

STATIC_ASSERT(offsetof(MissionDrawStyle, scale_x_0c) == 0x0CU,
              "MissionDrawStyle scale_x_0c mismatch");
STATIC_ASSERT(offsetof(MissionDrawStyle, scale_y_10) == 0x10U,
              "MissionDrawStyle scale_y_10 mismatch");

/* Render state block overlaid at gRenderState_0108 containing menu stack at 0x5CC. */
typedef struct MissionRenderStateBlock {
    u8 reserved_00[0x5CCU]; /* TODO: identify render state fields 0x000-0x5CB */
    u32 menu_stack_5cc;     /* 0x5CC: embedded menu stack handle */
} MissionRenderStateBlock;

STATIC_ASSERT(offsetof(MissionRenderStateBlock, menu_stack_5cc) == 0x5CCU,
              "MissionRenderStateBlock menu_stack_5cc mismatch");

/* 38-entry credits line pointer table overlaid at kMissionTable_0619 / kMissionTable_0620. */
typedef struct MissionCreditsLineTable {
    void *entries[MISSION_CREDITS_LINE_COUNT]; /* 0x00: per-line localized label pointers */
} MissionCreditsLineTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionCreditsLineTable) == 0x98U,
              "MissionCreditsLineTable size mismatch");
#endif

#endif /* MISSION_MISSION_SCRIPTS_PART06_H */
