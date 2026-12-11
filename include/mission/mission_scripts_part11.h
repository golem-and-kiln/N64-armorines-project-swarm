#ifndef MISSION_MISSION_SCRIPTS_PART11_H
#define MISSION_MISSION_SCRIPTS_PART11_H

#include "common.h"

#define MISSION_CHEAT_MATCH_NONE       (-1)
#define MISSION_CHEAT_BUFFER_LAST      11
#define MISSION_CHEAT_COUNT            17U
#define MISSION_CHEAT_TABLE_OFFSET     0x98U
#define MISSION_MENU_ITEM_ENABLED_FLAG 0x01000000U

/* Verified cheat bitmasks from the cheat menu label tables in ROM rodata. */
#define MISSION_CHEAT_INVINCIBILITY    0x0001U
#define MISSION_CHEAT_ALL_WEAPONS      0x0002U
#define MISSION_CHEAT_UNLIMITED_AMMO   0x0004U
#define MISSION_CHEAT_FAST_RUN         0x0040U
#define MISSION_CHEAT_PEN_AND_INK      0x0100U

/* Cheat code text-entry header overlaid at kMissionTable_0633 (followed by kMissionTable_0635 buffer). */
typedef struct MissionCheatInputState {
    s32 cursor_pos;        /* 0x00: active character cursor index */
    f32 cursor_blink_time; /* 0x04: cursor blink timer reset to 0.0f on edit */
    s32 length;            /* 0x08: current entered character count */
} MissionCheatInputState;

STATIC_ASSERT(sizeof(MissionCheatInputState) == 0x0CU,
              "MissionCheatInputState size mismatch");
STATIC_ASSERT(offsetof(MissionCheatInputState, cursor_blink_time) == 0x04U,
              "MissionCheatInputState cursor_blink_time mismatch");
STATIC_ASSERT(offsetof(MissionCheatInputState, length) == 0x08U,
              "MissionCheatInputState length mismatch");

/* Active cheat toggle bitmask overlaid at gWorldState_0093. */
typedef struct MissionCheatBitmask {
    u32 bits; /* 0x00: active cheat enable flags */
} MissionCheatBitmask;

STATIC_ASSERT(sizeof(MissionCheatBitmask) == 0x04U,
              "MissionCheatBitmask size mismatch");

/* Localized text label pointer slot referenced by menu items. */
typedef struct MissionTextLabelSlot {
    const char *text_ptr; /* 0x00: pointer to localized text string */
} MissionTextLabelSlot;

/* Menu entry descriptor updated by cheat menu callbacks. */
typedef struct MissionCheatMenuItem {
    u32 word_00;        /* TODO: identify menu item word at 0x00 */
    u32 word_04;        /* TODO: identify menu item word at 0x04 */
    u32 flags_08;       /* 0x08: menu item state flags (bit 24 = unlocked/enabled) */
    u32 word_0c;        /* TODO: identify menu item word at 0x0C */
    u32 word_10;        /* TODO: identify menu item word at 0x10 */
    void *label_ptr_14; /* 0x14: pointer to localized text pointer slot */
} MissionCheatMenuItem;

STATIC_ASSERT(offsetof(MissionCheatMenuItem, flags_08) == 0x08U,
              "MissionCheatMenuItem flags_08 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionCheatMenuItem, label_ptr_14) == 0x14U,
              "MissionCheatMenuItem label_ptr_14 mismatch");
#endif

/* Cheat code table entry describing password, confirmation label, unlock bit, and SFX. */
typedef struct MissionCheatEntry {
    void *code_str;   /* 0x00: cheat code password string */
    void *label_ptr;  /* 0x04: localized confirmation label slot pointer */
    u32 unlock_mask;  /* 0x08: cheat unlock bitmask OR'd into gMissionState_0695 */
    s32 sound_id;     /* 0x0C: non-zero sound effect ID played via Hud_Update_0114 */
} MissionCheatEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionCheatEntry) == 0x10U,
              "MissionCheatEntry size mismatch");
STATIC_ASSERT(offsetof(MissionCheatEntry, label_ptr) == 0x04U,
              "MissionCheatEntry label_ptr mismatch");
STATIC_ASSERT(offsetof(MissionCheatEntry, unlock_mask) == 0x08U,
              "MissionCheatEntry unlock_mask mismatch");
STATIC_ASSERT(offsetof(MissionCheatEntry, sound_id) == 0x0CU,
              "MissionCheatEntry sound_id mismatch");
#endif

/* Overlay data block rooted at gPlayerState_0001 containing the 17-entry cheat table at +0x98. */
typedef struct MissionCheatTableBlock {
    u8 reserved_00[MISSION_CHEAT_TABLE_OFFSET];     /* TODO: identify overlay fields 0x00-0x97 */
    MissionCheatEntry entries[MISSION_CHEAT_COUNT]; /* 0x98: cheat code descriptors */
} MissionCheatTableBlock;

STATIC_ASSERT(offsetof(MissionCheatTableBlock, entries) == MISSION_CHEAT_TABLE_OFFSET,
              "MissionCheatTableBlock entries offset mismatch");

/* Menu navigation stack handle passed to MissionScript_Update_0002. */
typedef struct MissionCheatMenuStack {
    u32 word_00; /* TODO: identify menu stack header word */
} MissionCheatMenuStack;

#endif /* MISSION_MISSION_SCRIPTS_PART11_H */
