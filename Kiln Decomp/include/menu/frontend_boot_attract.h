#ifndef MENU_FRONTEND_BOOT_ATTRACT_H
#define MENU_FRONTEND_BOOT_ATTRACT_H

#include "common.h"

#define FRONTEND_OVERLAY_TEXT_PTR_ADDR    0x0042FDA0U
#define FRONTEND_EXPANSION_RAM_THRESHOLD  0x00400000U
#define FRONTEND_HIRES_WIDTH_MIN          321
#define FRONTEND_STATE_NONE               (-1)
#define FRONTEND_STATE_EXPANSION_LOGO     2
#define FRONTEND_STATE_TITLE_SEQ_3        3
#define FRONTEND_STATE_TITLE_SEQ_6        6
#define FRONTEND_STATE_TITLE_SEQ_7        7
#define FRONTEND_LEGAL_TEXT_START_Y       0x0C
#define FRONTEND_LEGAL_TEXT_LINE_STEP     0x0A
#define FRONTEND_SPLASH_SCENE_ID          0x390

typedef struct FrontendS32Slot {
    s32 value;
} FrontendS32Slot;

typedef struct FrontendOverlayPtrSlot {
    u32 addr;
} FrontendOverlayPtrSlot;

typedef struct FrontendByteView {
    u8 bytes[1];
} FrontendByteView;

/* Global clock/mission timer block overlaid at gWorldState_0099. */
typedef struct FrontendClockState {
    u8 pad_00[0x54U]; /* 0x00: unreferenced padding */
    s32 slot_54;           /* 0x54: cleared on frontend boot entry */
} FrontendClockState;

STATIC_ASSERT(offsetof(FrontendClockState, slot_54) == 0x54U,
              "FrontendClockState slot_54 mismatch");

/* Session configuration header overlaid at gWorldState_0093. */
typedef struct FrontendSessionState {
    u8 pad_00[0x19U];       /* 0x00: unreferenced padding */
    u8 mode_19;                  /* 0x19: session freeze/init mode flag */
    u8 player_count_1a;          /* 0x1A: active player count */
    u8 pad_1b[0x4FU];       /* 0x1B: unreferenced padding */
    u8 single_player_active_6a;  /* 0x6A: single-player config active flag */
} FrontendSessionState;

STATIC_ASSERT(offsetof(FrontendSessionState, mode_19) == 0x19U,
              "FrontendSessionState mode_19 mismatch");
STATIC_ASSERT(offsetof(FrontendSessionState, player_count_1a) == 0x1AU,
              "FrontendSessionState player_count_1a mismatch");
STATIC_ASSERT(offsetof(FrontendSessionState, single_player_active_6a) == 0x6AU,
              "FrontendSessionState single_player_active_6a mismatch");

/* Frontend world context passed to state-table callbacks. */
typedef struct FrontendWorldState {
    u8 pad_00[0x1D574U]; /* 0x00: unreferenced padding */
    f32 state_timer_1d574;    /* 0x1D574: elapsed time in current frontend state */
} FrontendWorldState;

STATIC_ASSERT(offsetof(FrontendWorldState, state_timer_1d574) == 0x1D574U,
              "FrontendWorldState state_timer_1d574 mismatch");

#endif /* MENU_FRONTEND_BOOT_ATTRACT_H */
