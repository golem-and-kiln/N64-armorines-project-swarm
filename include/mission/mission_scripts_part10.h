#ifndef MISSION_MISSION_SCRIPTS_PART10_H
#define MISSION_MISSION_SCRIPTS_PART10_H

#include "common.h"

#define MISSION_AUDIO_FILTER_RESET   (-1)
#define MISSION_AUDIO_FILTER_PAUSE   0x12C
#define MISSION_MP_PLAYER_THRESHOLD  3U
#define MISSION_PLAYER_MODE_5        5
#define MISSION_DEMO_TIMEOUT_SECONDS 120.0f
#define MISSION_SCREEN_FLAG_BIT26    0x04000000U
#define MISSION_CHEAT_MATCH_NONE     (-1)
#define MISSION_CHEAT_MAX_LENGTH     10
#define MISSION_CURSOR_VISIBLE_LIMIT 6.0
#define MISSION_CURSOR_BLINK_PERIOD  15.0
#define MISSION_CURSOR_ALPHA_SCALE   128.0f
#define MISSION_CURSOR_BASE_WIDTH    320
#define MISSION_CURSOR_HEIGHT        2
#define MISSION_CURSOR_COLOR_MAX     0xFFU
#define MISSION_MENU_CTX_STATE_EDIT  2

/* Single 32-bit signed word slot overlaid on global table buffers. */
typedef struct MissionWordSlot {
    s32 value; /* 0x00: 32-bit signed state value */
} MissionWordSlot;

STATIC_ASSERT(sizeof(MissionWordSlot) == 0x04U,
              "MissionWordSlot size mismatch");

/* Global frame timing block overlaid at kCameraTable_0008. */
typedef struct MissionFrameTiming {
    u32 word_00;    /* TODO: identify header word at 0x00 */
    f32 delta_time; /* 0x04: per-frame elapsed time in seconds */
} MissionFrameTiming;

STATIC_ASSERT(offsetof(MissionFrameTiming, delta_time) == 0x04U,
              "MissionFrameTiming delta_time mismatch");

/* Match countdown block overlaid at gWorldState_0099. */
typedef struct MissionCountdownState {
    u8 reserved_00[0x10U];  /* TODO: identify match state fields 0x00-0x0F */
    f32 countdown_timer_10; /* 0x10: countdown timer in seconds (aliases gMissionFloat_0710) */
} MissionCountdownState;

STATIC_ASSERT(offsetof(MissionCountdownState, countdown_timer_10) == 0x10U,
              "MissionCountdownState countdown_timer_10 mismatch");

/* Cheat code text-entry header overlaid at kMissionTable_0633 (followed by kMissionTable_0635). */
typedef struct MissionCheatInputState {
    s32 cursor_pos;        /* 0x00: active character cursor index */
    f32 cursor_blink_time; /* 0x04: cursor blink timer (aliases kMissionTable_0634) */
    s32 length;            /* 0x08: current entered character count */
} MissionCheatInputState;

STATIC_ASSERT(sizeof(MissionCheatInputState) == 0x0CU,
              "MissionCheatInputState size mismatch");
STATIC_ASSERT(offsetof(MissionCheatInputState, cursor_blink_time) == 0x04U,
              "MissionCheatInputState cursor_blink_time mismatch");
STATIC_ASSERT(offsetof(MissionCheatInputState, length) == 0x08U,
              "MissionCheatInputState length mismatch");

/* Localized text label pointer slot referenced by menu items. */
typedef struct MissionTextLabelSlot {
    const u8 *text_ptr; /* 0x00: pointer to NUL-terminated character bytes */
} MissionTextLabelSlot;

/* Menu entry descriptor passed to mission menu callbacks. */
typedef struct MissionMenuItem {
    u8 reserved_00[0x14U];              /* TODO: identify menu item fields 0x00-0x13 */
    MissionTextLabelSlot *label_ptr_14; /* 0x14: pointer to localized text pointer slot */
} MissionMenuItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuItem, label_ptr_14) == 0x14U,
              "MissionMenuItem label_ptr_14 mismatch");
#endif

/* Screen-space text layout box passed to the cheat entry draw callback. */
typedef struct MissionMenuLayout {
    u8 reserved_00[0x14U]; /* TODO: identify layout fields 0x00-0x13 */
    s32 x_pos_14;          /* 0x14: left X pixel coordinate */
    u8 reserved_18[0x08U]; /* TODO: identify layout fields 0x18-0x1F */
    s32 y_pos_20;          /* 0x20: top Y pixel coordinate */
} MissionMenuLayout;

STATIC_ASSERT(offsetof(MissionMenuLayout, x_pos_14) == 0x14U,
              "MissionMenuLayout x_pos_14 mismatch");
STATIC_ASSERT(offsetof(MissionMenuLayout, y_pos_20) == 0x20U,
              "MissionMenuLayout y_pos_20 mismatch");

/* Menu render opacity state passed to the cheat entry draw callback. */
typedef struct MissionMenuRenderStyle {
    u8 reserved_00[0x30U]; /* TODO: identify render style fields 0x00-0x2F */
    f32 master_alpha_30;   /* 0x30: primary opacity multiplier */
    f32 fade_alpha_34;     /* 0x34: secondary fade opacity multiplier */
} MissionMenuRenderStyle;

STATIC_ASSERT(offsetof(MissionMenuRenderStyle, master_alpha_30) == 0x30U,
              "MissionMenuRenderStyle master_alpha_30 mismatch");
STATIC_ASSERT(offsetof(MissionMenuRenderStyle, fade_alpha_34) == 0x34U,
              "MissionMenuRenderStyle fade_alpha_34 mismatch");

/* Font descriptor entry returned by MissionScript_Get_0038. */
typedef struct MissionFontDesc {
    s32 font_type_00; /* 0x00: font style identifier */
} MissionFontDesc;

/* Player actor referenced by MissionMenuContext::player_1c. */
typedef struct MissionPlayerActor {
    u8 reserved_00[0x568U]; /* TODO: identify player fields 0x000-0x567 */
    s32 slot_568;           /* 0x568: player lifecycle/update mode */
} MissionPlayerActor;

STATIC_ASSERT(offsetof(MissionPlayerActor, slot_568) == 0x568U,
              "MissionPlayerActor slot_568 mismatch");

/* Active menu player/controller context passed to mission menu callbacks. */
typedef struct MissionMenuContext {
    s16 state_00;                  /* 0x00: active context state (2 = text input active) */
    u8 reserved_02[0x1AU];         /* TODO: identify menu context fields 0x02-0x1B */
    MissionPlayerActor *player_1c; /* 0x1C: active player actor */
    void *ctrl_20;                 /* 0x20: active controller state */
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

/* Mission text context handle forwarded to MissionText_Get_0042. */
typedef struct MissionTextContext {
    u32 word_00; /* TODO: identify text context header word */
} MissionTextContext;

/* Screen flag target referenced by MissionScreenNode::target_0c. */
typedef struct MissionScreenFlagTarget {
    u8 reserved_00[0x30U]; /* TODO: identify target fields 0x00-0x2F */
    u32 flags_30;          /* 0x30: screen state flags */
} MissionScreenFlagTarget;

STATIC_ASSERT(offsetof(MissionScreenFlagTarget, flags_30) == 0x30U,
              "MissionScreenFlagTarget flags_30 mismatch");

/* Screen descriptor whose target_0c flags are cleared on countdown reset. */
typedef struct MissionScreenNode {
    u8 reserved_00[0x0CU];            /* TODO: identify screen node fields 0x00-0x0B */
    MissionScreenFlagTarget *target_0c; /* 0x0C: pointer to flag target */
} MissionScreenNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionScreenNode, target_0c) == 0x0CU,
              "MissionScreenNode target_0c mismatch");
#endif

#endif /* MISSION_MISSION_SCRIPTS_PART10_H */
