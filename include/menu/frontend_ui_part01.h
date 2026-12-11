#ifndef MENU_FRONTEND_UI_PART01_H
#define MENU_FRONTEND_UI_PART01_H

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

typedef struct FrontendPart01S32Slot {
    s32 value;
} FrontendPart01S32Slot;

typedef struct FrontendPart01U32Slot {
    u32 value;
} FrontendPart01U32Slot;

typedef struct FrontendPart01OverlayPtrSlot {
    u32 addr;
} FrontendPart01OverlayPtrSlot;

typedef struct FrontendPart01ByteView {
    u8 bytes[1];
} FrontendPart01ByteView;

/* 12-byte frontend state dispatch table entry in kMenuTable_0029. */
typedef struct FrontendPart01StateEntry {
    u32 callback_addr; /* 0x00: active state callback address */
    u32 slot_04;       /* 0x04: TODO: identify secondary state table slot */
    u32 slot_08;       /* 0x08: TODO: identify tertiary state table slot */
} FrontendPart01StateEntry;

STATIC_ASSERT(sizeof(FrontendPart01StateEntry) == 0x0CU,
              "FrontendPart01StateEntry size mismatch");

/* Frontend world context passed to state-table callbacks and transition helpers. */
typedef struct FrontendPart01WorldState {
    u8 reserved_00000[0x003B0U];    /* TODO: identify world state fields 0x00000-0x003AF */
    u8 world_grid_03b0[0x1BD50U];   /* 0x003B0: world grid subsystem block */
    u8 level_load_1c100[0x00038U];  /* 0x1C100: level loader subsystem block */
    u8 camera_script_1c138[0x594U]; /* 0x1C138: camera script manager block */
    u8 menu_script_1c6cc[0x0EA8U];  /* 0x1C6CC: menu/mission script list block */
    f32 state_timer_1d574;          /* 0x1D574: elapsed ticks in current frontend state */
    u32 reserved_1d578;             /* TODO: identify word at 0x1D578 */
    s32 state_id_1d57c;             /* 0x1D57C: active frontend state index */
    s32 next_state_id_1d580;        /* 0x1D580: pending target frontend state index */
    u8 fade_flag_1d584;             /* 0x1D584: cleared on fade-in reset */
    u8 fade_mode_1d585;             /* 0x1D585: 0=idle, 1=fade in, 2=fade out */
    u8 reserved_1d586[2];           /* TODO: identify alignment bytes 0x1D586-0x1D587 */
    f32 fade_alpha_1d588;           /* 0x1D588: normalized fade brightness [0.0, 1.0] */
    u8 reserved_1d58c[0x0CU];       /* TODO: identify fields 0x1D58C-0x1D597 */
    s32 clock_pause_1d598;          /* 0x1D598: nonzero skips global clock tick */
} FrontendPart01WorldState;

STATIC_ASSERT(offsetof(FrontendPart01WorldState, world_grid_03b0) == 0x003B0U,
              "FrontendPart01WorldState world_grid_03b0 mismatch");
STATIC_ASSERT(offsetof(FrontendPart01WorldState, level_load_1c100) == 0x1C100U,
              "FrontendPart01WorldState level_load_1c100 mismatch");
STATIC_ASSERT(offsetof(FrontendPart01WorldState, camera_script_1c138) == 0x1C138U,
              "FrontendPart01WorldState camera_script_1c138 mismatch");
STATIC_ASSERT(offsetof(FrontendPart01WorldState, menu_script_1c6cc) == 0x1C6CCU,
              "FrontendPart01WorldState menu_script_1c6cc mismatch");
STATIC_ASSERT(offsetof(FrontendPart01WorldState, state_timer_1d574) == 0x1D574U,
              "FrontendPart01WorldState state_timer_1d574 mismatch");
STATIC_ASSERT(offsetof(FrontendPart01WorldState, state_id_1d57c) == 0x1D57CU,
              "FrontendPart01WorldState state_id_1d57c mismatch");
STATIC_ASSERT(offsetof(FrontendPart01WorldState, next_state_id_1d580) == 0x1D580U,
              "FrontendPart01WorldState next_state_id_1d580 mismatch");
STATIC_ASSERT(offsetof(FrontendPart01WorldState, fade_flag_1d584) == 0x1D584U,
              "FrontendPart01WorldState fade_flag_1d584 mismatch");
STATIC_ASSERT(offsetof(FrontendPart01WorldState, fade_mode_1d585) == 0x1D585U,
              "FrontendPart01WorldState fade_mode_1d585 mismatch");
STATIC_ASSERT(offsetof(FrontendPart01WorldState, fade_alpha_1d588) == 0x1D588U,
              "FrontendPart01WorldState fade_alpha_1d588 mismatch");
STATIC_ASSERT(offsetof(FrontendPart01WorldState, clock_pause_1d598) == 0x1D598U,
              "FrontendPart01WorldState clock_pause_1d598 mismatch");

#endif /* MENU_FRONTEND_UI_PART01_H */
