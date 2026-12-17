#ifndef MENU_FRONTEND_STATE_FADE_PAK_H
#define MENU_FRONTEND_STATE_FADE_PAK_H

#include "common.h"

#define FRONTEND_PART01_PAK_TEXT_PTR_ADDR     0x0042FD9CU
#define FRONTEND_PART01_PROMPT_TEXT_PTR_ADDR  0x0042FDA8U

#define FRONTEND_PART01_STATE_NONE            (-1)
#define FRONTEND_PART01_STATE_BOOT_NEXT       1
#define FRONTEND_PART01_STATE_TRANSITION      0x11

#define FRONTEND_PART01_FADE_NONE             0U
#define FRONTEND_PART01_FADE_IN               1U
#define FRONTEND_PART01_FADE_OUT              2U
#define FRONTEND_PART01_ALPHA_OPAQUE          0xFFU

#define FRONTEND_PART01_TIMER_TICKS_PER_SEC   15.0f
#define FRONTEND_PART01_BLINK_MASK            0x20U
#define FRONTEND_PART01_PROMPT_TEXT_Y         0xAA
#define FRONTEND_PART01_PAK_TEXT_Y            0x5A
#define FRONTEND_PART01_TEXT_LINE_STEP        0x0A

typedef void (*FrontendPart01StateFn)(void *world_ptr);

/* 12-byte frontend state dispatch table entry in kMenuTable_0029. */
typedef struct FrontendStateFadePakStateEntry {
    u32 callback_addr; /* 0x00: active state callback address */
    u32 pad_04;       /* 0x04: unreferenced padding */
    u32 pad_08;       /* 0x08: unreferenced padding */
} FrontendStateFadePakStateEntry;

STATIC_ASSERT(sizeof(FrontendStateFadePakStateEntry) == 0x0CU,
              "FrontendStateFadePakStateEntry size mismatch");

/* Frontend world context passed to state-table callbacks and transition helpers. */
typedef struct FrontendStateFadePakWorldState {
    u8 pad_00[0x003B0U];    /* 0x00: unreferenced padding */
    u8 world_grid_03b0[0x1BD50U];   /* 0x003B0: world grid subsystem block */
    u8 level_load_1c100[0x00038U];  /* 0x1C100: level loader subsystem block */
    u8 camera_script_1c138[0x594U]; /* 0x1C138: camera script manager block */
    u8 menu_script_1c6cc[0x0EA8U];  /* 0x1C6CC: menu/mission script list block */
    f32 state_timer_1d574;          /* 0x1D574: elapsed ticks in current frontend state */
    u32 pad_1d578;                  /* 0x1D578: unreferenced padding */
    s32 state_id_1d57c;             /* 0x1D57C: active frontend state index */
    s32 next_state_id_1d580;        /* 0x1D580: pending target frontend state index */
    u8 fade_flag_1d584;             /* 0x1D584: cleared on fade-in reset */
    u8 fade_mode_1d585;             /* 0x1D585: 0=idle, 1=fade in, 2=fade out */
    u8 pad_1d586[2];                /* 0x1D586: unreferenced padding */
    f32 fade_alpha_1d588;           /* 0x1D588: normalized fade brightness [0.0, 1.0] */
    u8 pad_1d58c[0x0CU];            /* 0x1D58C: unreferenced padding */
    s32 clock_pause_1d598;          /* 0x1D598: nonzero skips global clock tick */
} FrontendStateFadePakWorldState;

STATIC_ASSERT(offsetof(FrontendStateFadePakWorldState, world_grid_03b0) == 0x003B0U,
              "FrontendStateFadePakWorldState world_grid_03b0 mismatch");
STATIC_ASSERT(offsetof(FrontendStateFadePakWorldState, level_load_1c100) == 0x1C100U,
              "FrontendStateFadePakWorldState level_load_1c100 mismatch");
STATIC_ASSERT(offsetof(FrontendStateFadePakWorldState, camera_script_1c138) == 0x1C138U,
              "FrontendStateFadePakWorldState camera_script_1c138 mismatch");
STATIC_ASSERT(offsetof(FrontendStateFadePakWorldState, menu_script_1c6cc) == 0x1C6CCU,
              "FrontendStateFadePakWorldState menu_script_1c6cc mismatch");
STATIC_ASSERT(offsetof(FrontendStateFadePakWorldState, state_timer_1d574) == 0x1D574U,
              "FrontendStateFadePakWorldState state_timer_1d574 mismatch");
STATIC_ASSERT(offsetof(FrontendStateFadePakWorldState, state_id_1d57c) == 0x1D57CU,
              "FrontendStateFadePakWorldState state_id_1d57c mismatch");
STATIC_ASSERT(offsetof(FrontendStateFadePakWorldState, next_state_id_1d580) == 0x1D580U,
              "FrontendStateFadePakWorldState next_state_id_1d580 mismatch");
STATIC_ASSERT(offsetof(FrontendStateFadePakWorldState, fade_flag_1d584) == 0x1D584U,
              "FrontendStateFadePakWorldState fade_flag_1d584 mismatch");
STATIC_ASSERT(offsetof(FrontendStateFadePakWorldState, fade_mode_1d585) == 0x1D585U,
              "FrontendStateFadePakWorldState fade_mode_1d585 mismatch");
STATIC_ASSERT(offsetof(FrontendStateFadePakWorldState, fade_alpha_1d588) == 0x1D588U,
              "FrontendStateFadePakWorldState fade_alpha_1d588 mismatch");
STATIC_ASSERT(offsetof(FrontendStateFadePakWorldState, clock_pause_1d598) == 0x1D598U,
              "FrontendStateFadePakWorldState clock_pause_1d598 mismatch");

#endif /* MENU_FRONTEND_STATE_FADE_PAK_H */
