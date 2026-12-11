#ifndef MENU_FRONTEND_UI_PART04_H
#define MENU_FRONTEND_UI_PART04_H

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

typedef struct FrontendPart04S32Slot {
    s32 value;
} FrontendPart04S32Slot;

typedef struct FrontendPart04OverlayPtrSlot {
    u32 addr;
} FrontendPart04OverlayPtrSlot;

typedef struct FrontendPart04ByteView {
    u8 bytes[1];
} FrontendPart04ByteView;

/* Null-terminated table of 32-bit string addresses in overlay memory. */
typedef struct FrontendPart04OverlayLineTable {
    u32 lines[1];
} FrontendPart04OverlayLineTable;

/* Frame timing block overlaid at kCameraTable_0008. */
typedef struct FrontendPart04FrameTiming {
    u32 frame_counter;
    f32 frame_step;
} FrontendPart04FrameTiming;

STATIC_ASSERT(offsetof(FrontendPart04FrameTiming, frame_step) == 0x04U,
              "FrontendPart04FrameTiming frame_step mismatch");

/* Single 20-byte scene lookup entry populated by LevelLoad_Update_0031. */
typedef struct FrontendPart04SceneLoadEntry {
    u32 words[5];
} FrontendPart04SceneLoadEntry;

STATIC_ASSERT(sizeof(FrontendPart04SceneLoadEntry) == 0x14U,
              "FrontendPart04SceneLoadEntry size mismatch");

/* Global clock/mission timer block overlaid at gWorldState_0099. */
typedef struct FrontendPart04ClockState {
    u8 reserved_00[0x54U]; /* TODO: identify clock fields 0x00-0x53 */
    s32 slot_54;           /* 0x54: cleared on scene/mission entry */
    u8 reserved_58[0x34U]; /* TODO: identify clock fields 0x58-0x8B */
    s32 slot_8c;           /* 0x8C: cleared on mission reload entry */
} FrontendPart04ClockState;

STATIC_ASSERT(offsetof(FrontendPart04ClockState, slot_54) == 0x54U,
              "FrontendPart04ClockState slot_54 mismatch");
STATIC_ASSERT(offsetof(FrontendPart04ClockState, slot_8c) == 0x8CU,
              "FrontendPart04ClockState slot_8c mismatch");

/* Session configuration header overlaid at gWorldState_0093. */
typedef struct FrontendPart04SessionState {
    u8 reserved_00[0x19U]; /* TODO: identify session fields 0x00-0x18 */
    u8 mode_19;            /* 0x19: session freeze/init mode flag */
} FrontendPart04SessionState;

STATIC_ASSERT(offsetof(FrontendPart04SessionState, mode_19) == 0x19U,
              "FrontendPart04SessionState mode_19 mismatch");

/* 12-byte frontend state dispatch table entry overlaid at kMenuTable_0028. */
typedef struct FrontendPart04StateEntry {
    u32 enter_addr;  /* 0x00: state enter callback address */
    u32 update_addr; /* 0x04: state update callback address */
    u32 slot_08;     /* 0x08: TODO: identify tertiary state table slot */
} FrontendPart04StateEntry;

STATIC_ASSERT(sizeof(FrontendPart04StateEntry) == 0x0CU,
              "FrontendPart04StateEntry size mismatch");

/* Frontend world context passed to state-table callbacks and scene loaders. */
typedef struct FrontendPart04WorldState {
    u8 reserved_00000[0x1D3DAU]; /* TODO: identify world state fields 0x00000-0x1D3D9 */
    u8 menu_mode_1d3da;          /* 0x1D3DA: mode byte passed to Menu_Update_0001 */
    u8 reserved_1d3db[0x199U];   /* TODO: identify world state fields 0x1D3DB-0x1D573 */
    f32 state_timer_1d574;       /* 0x1D574: elapsed ticks in current frontend state */
    s32 prev_state_id_1d578;     /* 0x1D578: previous frontend state index */
    s32 state_id_1d57c;          /* 0x1D57C: active frontend state index */
    s32 next_state_id_1d580;     /* 0x1D580: pending target frontend state index */
    u8 fade_flag_1d584;          /* 0x1D584: fade reset flag */
    u8 fade_mode_1d585;          /* 0x1D585: 0=idle, 1=fade in, 2=fade out */
    u8 reserved_1d586[0x0EU];    /* TODO: identify fields 0x1D586-0x1D593 */
    s32 slot_1d594;              /* 0x1D594: TODO: nonzero suppresses state transition */
    u8 reserved_1d598[0x08U];    /* TODO: identify fields 0x1D598-0x1D59F */
    s32 scene_id_1d5a0;          /* 0x1D5A0: target scene/level ID to load */
} FrontendPart04WorldState;

STATIC_ASSERT(offsetof(FrontendPart04WorldState, menu_mode_1d3da) == 0x1D3DAU,
              "FrontendPart04WorldState menu_mode_1d3da mismatch");
STATIC_ASSERT(offsetof(FrontendPart04WorldState, state_timer_1d574) == 0x1D574U,
              "FrontendPart04WorldState state_timer_1d574 mismatch");
STATIC_ASSERT(offsetof(FrontendPart04WorldState, prev_state_id_1d578) == 0x1D578U,
              "FrontendPart04WorldState prev_state_id_1d578 mismatch");
STATIC_ASSERT(offsetof(FrontendPart04WorldState, state_id_1d57c) == 0x1D57CU,
              "FrontendPart04WorldState state_id_1d57c mismatch");
STATIC_ASSERT(offsetof(FrontendPart04WorldState, next_state_id_1d580) == 0x1D580U,
              "FrontendPart04WorldState next_state_id_1d580 mismatch");
STATIC_ASSERT(offsetof(FrontendPart04WorldState, fade_mode_1d585) == 0x1D585U,
              "FrontendPart04WorldState fade_mode_1d585 mismatch");
STATIC_ASSERT(offsetof(FrontendPart04WorldState, slot_1d594) == 0x1D594U,
              "FrontendPart04WorldState slot_1d594 mismatch");
STATIC_ASSERT(offsetof(FrontendPart04WorldState, scene_id_1d5a0) == 0x1D5A0U,
              "FrontendPart04WorldState scene_id_1d5a0 mismatch");

#endif /* MENU_FRONTEND_UI_PART04_H */
