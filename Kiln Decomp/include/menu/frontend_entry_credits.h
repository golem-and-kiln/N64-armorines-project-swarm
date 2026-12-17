#ifndef MENU_FRONTEND_ENTRY_CREDITS_H
#define MENU_FRONTEND_ENTRY_CREDITS_H

#include "common.h"

#define FRONTEND_PART04_CREDITS_LINES_PTR_ADDR  0x0043041CU

#define FRONTEND_PART04_STATE_BOOT_NEXT         1
#define FRONTEND_PART04_STATE_7                 7
#define FRONTEND_PART04_STATE_11                0x0B
#define FRONTEND_PART04_STATE_12                0x0C
#define FRONTEND_PART04_STATE_13                0x0D

#define FRONTEND_PART04_FADE_OUT                2U
#define FRONTEND_PART04_TRANSITION_READY        2
#define FRONTEND_PART04_HIRES_HEIGHT_MIN        0xF1
#define FRONTEND_PART04_START_BUTTON_MASK       0x1000
#define FRONTEND_PART04_CREDITS_HUD_MODE        0x2A
#define FRONTEND_PART04_CREDITS_LINE_SCALE      0.041666666666666664
#define FRONTEND_PART04_CREDITS_END_DELAY       67.5f
#define FRONTEND_PART04_CREDITS_SKIP_DELAY      15.0f

typedef void (*FrontendPart04StateFn)(void *world_ptr);

/* Null-terminated table of 32-bit string addresses in overlay memory. */
typedef struct FrontendEntryCreditsOverlayLineTable {
    u32 lines[1];
} FrontendEntryCreditsOverlayLineTable;

/* Frame timing block overlaid at kCameraTable_0008. */
typedef struct FrontendEntryCreditsFrameTiming {
    u32 frame_counter;
    f32 frame_step;
} FrontendEntryCreditsFrameTiming;

STATIC_ASSERT(offsetof(FrontendEntryCreditsFrameTiming, frame_step) == 0x04U,
              "FrontendEntryCreditsFrameTiming frame_step mismatch");

/* Single 20-byte scene lookup entry populated by LevelLoad_Update_0031. */
typedef struct FrontendEntryCreditsSceneLoadEntry {
    u32 words[5];
} FrontendEntryCreditsSceneLoadEntry;

STATIC_ASSERT(sizeof(FrontendEntryCreditsSceneLoadEntry) == 0x14U,
              "FrontendEntryCreditsSceneLoadEntry size mismatch");

/* Global clock/mission timer block overlaid at gWorldState_0099. */
typedef struct FrontendEntryCreditsClockState {
    u8 pad_00[0x54U]; /* 0x00: unreferenced padding */
    s32 slot_54;           /* 0x54: cleared on scene/mission entry */
    u8 pad_58[0x34U]; /* 0x58: unreferenced padding */
    s32 slot_8c;           /* 0x8C: cleared on mission reload entry */
} FrontendEntryCreditsClockState;

STATIC_ASSERT(offsetof(FrontendEntryCreditsClockState, slot_54) == 0x54U,
              "FrontendEntryCreditsClockState slot_54 mismatch");
STATIC_ASSERT(offsetof(FrontendEntryCreditsClockState, slot_8c) == 0x8CU,
              "FrontendEntryCreditsClockState slot_8c mismatch");

/* Session configuration header overlaid at gWorldState_0093. */
typedef struct FrontendEntryCreditsSessionState {
    u8 pad_00[0x19U]; /* 0x00: unreferenced padding */
    u8 mode_19;            /* 0x19: session freeze/init mode flag */
} FrontendEntryCreditsSessionState;

STATIC_ASSERT(offsetof(FrontendEntryCreditsSessionState, mode_19) == 0x19U,
              "FrontendEntryCreditsSessionState mode_19 mismatch");

/* 12-byte frontend state dispatch table entry overlaid at kMenuTable_0028. */
typedef struct FrontendEntryCreditsStateEntry {
    u32 enter_addr;  /* 0x00: state enter callback address */
    u32 update_addr; /* 0x04: state update callback address */
    u32 pad_08;     /* 0x08: unreferenced padding */
} FrontendEntryCreditsStateEntry;

STATIC_ASSERT(sizeof(FrontendEntryCreditsStateEntry) == 0x0CU,
              "FrontendEntryCreditsStateEntry size mismatch");

/* Frontend world context passed to state-table callbacks and scene loaders. */
typedef struct FrontendEntryCreditsWorldState {
    u8 pad_00[0x1D3DAU]; /* 0x00: unreferenced padding */
    u8 menu_mode_1d3da;          /* 0x1D3DA: mode byte passed to Menu_Update_0001 */
    u8 pad_1d3db[0x199U];        /* 0x1D3DB: unreferenced padding */
    f32 state_timer_1d574;       /* 0x1D574: elapsed ticks in current frontend state */
    s32 prev_state_id_1d578;     /* 0x1D578: previous frontend state index */
    s32 state_id_1d57c;          /* 0x1D57C: active frontend state index */
    s32 next_state_id_1d580;     /* 0x1D580: pending target frontend state index */
    u8 fade_flag_1d584;          /* 0x1D584: fade reset flag */
    u8 fade_mode_1d585;          /* 0x1D585: 0=idle, 1=fade in, 2=fade out */
    u8 pad_1d586[0x0EU];         /* 0x1D586: unreferenced padding */
    s32 transition_locked;       /* 0x1D594: nonzero suppresses state transition */
    u8 pad_1d598[0x08U];         /* 0x1D598: unreferenced padding */
    s32 scene_id_1d5a0;          /* 0x1D5A0: target scene/level ID to load */
} FrontendEntryCreditsWorldState;

STATIC_ASSERT(offsetof(FrontendEntryCreditsWorldState, menu_mode_1d3da) == 0x1D3DAU,
              "FrontendEntryCreditsWorldState menu_mode_1d3da mismatch");
STATIC_ASSERT(offsetof(FrontendEntryCreditsWorldState, state_timer_1d574) == 0x1D574U,
              "FrontendEntryCreditsWorldState state_timer_1d574 mismatch");
STATIC_ASSERT(offsetof(FrontendEntryCreditsWorldState, prev_state_id_1d578) == 0x1D578U,
              "FrontendEntryCreditsWorldState prev_state_id_1d578 mismatch");
STATIC_ASSERT(offsetof(FrontendEntryCreditsWorldState, state_id_1d57c) == 0x1D57CU,
              "FrontendEntryCreditsWorldState state_id_1d57c mismatch");
STATIC_ASSERT(offsetof(FrontendEntryCreditsWorldState, next_state_id_1d580) == 0x1D580U,
              "FrontendEntryCreditsWorldState next_state_id_1d580 mismatch");
STATIC_ASSERT(offsetof(FrontendEntryCreditsWorldState, fade_mode_1d585) == 0x1D585U,
              "FrontendEntryCreditsWorldState fade_mode_1d585 mismatch");
STATIC_ASSERT(offsetof(FrontendEntryCreditsWorldState, transition_locked) == 0x1D594U,
              "FrontendEntryCreditsWorldState transition_locked mismatch");
STATIC_ASSERT(offsetof(FrontendEntryCreditsWorldState, scene_id_1d5a0) == 0x1D5A0U,
              "FrontendEntryCreditsWorldState scene_id_1d5a0 mismatch");

#endif /* MENU_FRONTEND_ENTRY_CREDITS_H */
