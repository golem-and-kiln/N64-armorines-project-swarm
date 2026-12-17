#ifndef MENU_FRONTEND_TITLE_DEMO_H
#define MENU_FRONTEND_TITLE_DEMO_H

#include "common.h"

#define FRONTEND_PART03_PROMPT_TEXT_PTR_ADDR  0x0042FDA8U
#define FRONTEND_PART03_SCENE_ID_0384         0x0384
#define FRONTEND_PART03_DEMO_SCENE_ID         0x0094
#define FRONTEND_PART03_BLINK_MASK            0x20U
#define FRONTEND_PART03_PROMPT_TEXT_Y         0xAA
#define FRONTEND_PART03_PROMPT_LINE_STEP      0x0A
#define FRONTEND_PART03_MENU_MODE_4           4
#define FRONTEND_PART03_STATE_7               7
#define FRONTEND_PART03_STATE_8               8
#define FRONTEND_PART03_STATE_12              0x0C

/* Active menu/mission script node stored at the head of world + 0x1C6CC. */
typedef struct FrontendTitleDemoScriptNode {
    u8 pad_00[0x14U]; /* 0x00: unreferenced padding */
    u32 menu_desc_addr_14; /* 0x14: address of active menu descriptor */
    u8 pad_18[0x10U]; /* 0x18: unreferenced padding */
    s16 mode_28;           /* 0x28: active script/menu mode (checked against 4) */
} FrontendTitleDemoScriptNode;

STATIC_ASSERT(offsetof(FrontendTitleDemoScriptNode, menu_desc_addr_14) == 0x14U,
              "FrontendTitleDemoScriptNode menu_desc_addr_14 mismatch");
STATIC_ASSERT(offsetof(FrontendTitleDemoScriptNode, mode_28) == 0x28U,
              "FrontendTitleDemoScriptNode mode_28 mismatch");

/* Frontend world context passed to state-table callbacks. */
typedef struct FrontendTitleDemoWorldState {
    u8 pad_00[0x1C6CCU];      /* 0x00: unreferenced padding */
    u32 menu_list_head_addr_1c6cc; /* 0x1C6CC: active menu/mission script list head */
    u8 pad_1c6d0[0xD0AU];          /* 0x1C6D0: unreferenced padding */
    u8 menu_mode_1d3da;            /* 0x1D3DA: mode byte passed to Menu_Update_0001 */
    u8 pad_1d3db[0x199U];          /* 0x1D3DB: unreferenced padding */
    f32 state_timer_1d574;         /* 0x1D574: elapsed time in current frontend state */
} FrontendTitleDemoWorldState;

STATIC_ASSERT(offsetof(FrontendTitleDemoWorldState, menu_list_head_addr_1c6cc) == 0x1C6CCU,
              "FrontendTitleDemoWorldState menu_list_head_addr_1c6cc mismatch");
STATIC_ASSERT(offsetof(FrontendTitleDemoWorldState, menu_mode_1d3da) == 0x1D3DAU,
              "FrontendTitleDemoWorldState menu_mode_1d3da mismatch");
STATIC_ASSERT(offsetof(FrontendTitleDemoWorldState, state_timer_1d574) == 0x1D574U,
              "FrontendTitleDemoWorldState state_timer_1d574 mismatch");

#endif /* MENU_FRONTEND_TITLE_DEMO_H */
