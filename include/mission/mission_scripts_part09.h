#ifndef MISSION_MISSION_SCRIPTS_PART09_H
#define MISSION_MISSION_SCRIPTS_PART09_H

#include "common.h"

#define MISSION_VOLUME_STEP          12U
#define MISSION_VOLUME_LEVEL_MIN     0
#define MISSION_VOLUME_LEVEL_MAX     20
#define MISSION_OPTION_TOGGLE_MIN    0
#define MISSION_OPTION_TOGGLE_MAX    1
#define MISSION_SELECTOR_MIN         0
#define MISSION_SELECTOR_MAX         8
#define MISSION_OPTION_TEXT_CAPACITY 32U

/* Target structure whose offset 0x20 receives gActorState_0073. */
typedef struct MissionActorStateLink {
    u8 reserved_00[0x20U]; /* TODO: identify target fields 0x00-0x1F */
    void *actor_state_20;  /* 0x20: pointer to actor state block */
} MissionActorStateLink;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionActorStateLink, actor_state_20) == 0x20U,
              "MissionActorStateLink actor_state_20 mismatch");
#endif

/* Menu item descriptor updated with a label slot pointer at offset 0x14. */
typedef struct MissionMenuItem {
    u8 reserved_00[0x14U]; /* TODO: identify menu item fields 0x00-0x13 */
    void *label_ptr_14;    /* 0x14: pointer to menu label descriptor */
} MissionMenuItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuItem, label_ptr_14) == 0x14U,
              "MissionMenuItem label_ptr_14 mismatch");
#endif

/* Active menu context handle forwarded to MissionScript_Update_0022. */
typedef struct MissionMenuContext {
    u32 word_00; /* TODO: identify menu context header word */
} MissionMenuContext;

/* Menu navigation stack handle forwarded to MissionScript_Update_0002. */
typedef struct MissionMenuStack {
    u32 word_00; /* TODO: identify menu stack header word */
} MissionMenuStack;

/* Formatted sound-option string buffer overlaid at gMissionState_0740..0742. */
typedef struct MissionOptionTextBuffer {
    char text[MISSION_OPTION_TEXT_CAPACITY]; /* 0x00: NUL-terminated formatted label */
} MissionOptionTextBuffer;

STATIC_ASSERT(sizeof(MissionOptionTextBuffer) == 0x20U,
              "MissionOptionTextBuffer size mismatch");

/* Localized menu string pointer table overlaid at kMissionTable_0158. */
typedef struct MissionSoundLabelTable {
    const char *bug_ball_00;      /* 0x00: "bug ball" label */
    const char *sound_options_04; /* 0x04: "sound options" label */
    const char *music_volume_08;  /* 0x08: "music volume" label */
    const char *sfx_volume_0c;    /* 0x0C: "sfx volume" label */
    const char *stereo_10;        /* 0x10: "stereo" label */
} MissionSoundLabelTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionSoundLabelTable, music_volume_08) == 0x08U,
              "MissionSoundLabelTable music_volume_08 mismatch");
STATIC_ASSERT(offsetof(MissionSoundLabelTable, sfx_volume_0c) == 0x0CU,
              "MissionSoundLabelTable sfx_volume_0c mismatch");
STATIC_ASSERT(offsetof(MissionSoundLabelTable, stereo_10) == 0x10U,
              "MissionSoundLabelTable stereo_10 mismatch");
#endif

/* Single localized string pointer slot overlaid at kMissionTable_0141 / 0142. */
typedef struct MissionStringSlot {
    const char *text_00; /* 0x00: pointer to localized string ("on" / "off") */
} MissionStringSlot;

/* Audio options state block overlaid at gWorldState_0093. */
typedef struct MissionAudioOptions {
    u8 reserved_00[0x13U]; /* TODO: identify options fields 0x00-0x12 */
    u8 stereo_enabled_13;  /* 0x13: stereo audio toggle (0=off, 1=on; aliases gMissionState_0697) */
} MissionAudioOptions;

STATIC_ASSERT(offsetof(MissionAudioOptions, stereo_enabled_13) == 0x13U,
              "MissionAudioOptions stereo_enabled_13 mismatch");

/* Pending deferred menu action flag overlaid at kMissionTable_0677. */
typedef struct MissionPendingFlag {
    s32 pending_00; /* 0x00: nonzero when a deferred mission text action is queued */
} MissionPendingFlag;

/* Single-byte option selector overlaid at gPlayerState_0107. */
typedef struct MissionSelectorByte {
    u8 index_00; /* 0x00: active option selector index */
} MissionSelectorByte;

#endif /* MISSION_MISSION_SCRIPTS_PART09_H */
