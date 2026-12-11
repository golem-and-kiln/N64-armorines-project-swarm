#ifndef MENU_FRONTEND_UI_PART03_H
#define MENU_FRONTEND_UI_PART03_H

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

typedef struct FrontendPart03S32Slot {
    s32 value;
} FrontendPart03S32Slot;

typedef struct FrontendPart03U32Slot {
    u32 value;
} FrontendPart03U32Slot;

typedef struct FrontendPart03OverlayPtrSlot {
    u32 addr;
} FrontendPart03OverlayPtrSlot;

typedef struct FrontendPart03ByteView {
    u8 bytes[1];
} FrontendPart03ByteView;

/* Active menu/mission script node stored at the head of world + 0x1C6CC. */
typedef struct FrontendPart03ScriptNode {
    u8 reserved_00[0x14U]; /* TODO: identify script node fields 0x00-0x13 */
    u32 menu_desc_addr_14; /* 0x14: address of active menu descriptor */
    u8 reserved_18[0x10U]; /* TODO: identify script node fields 0x18-0x27 */
    s16 mode_28;           /* 0x28: active script/menu mode (checked against 4) */
} FrontendPart03ScriptNode;

STATIC_ASSERT(offsetof(FrontendPart03ScriptNode, menu_desc_addr_14) == 0x14U,
              "FrontendPart03ScriptNode menu_desc_addr_14 mismatch");
STATIC_ASSERT(offsetof(FrontendPart03ScriptNode, mode_28) == 0x28U,
              "FrontendPart03ScriptNode mode_28 mismatch");

/* Frontend world context passed to state-table callbacks. */
typedef struct FrontendPart03WorldState {
    u8 reserved_00[0x1C6CCU];      /* TODO: identify world state fields 0x00-0x1C6CB */
    u32 menu_list_head_addr_1c6cc; /* 0x1C6CC: active menu/mission script list head */
    u8 reserved_1c6d0[0xD0AU];     /* TODO: identify world state fields 0x1C6D0-0x1D3D9 */
    u8 menu_mode_1d3da;            /* 0x1D3DA: mode byte passed to Menu_Update_0001 */
    u8 reserved_1d3db[0x199U];     /* TODO: identify world state fields 0x1D3DB-0x1D573 */
    f32 state_timer_1d574;         /* 0x1D574: elapsed time in current frontend state */
} FrontendPart03WorldState;

STATIC_ASSERT(offsetof(FrontendPart03WorldState, menu_list_head_addr_1c6cc) == 0x1C6CCU,
              "FrontendPart03WorldState menu_list_head_addr_1c6cc mismatch");
STATIC_ASSERT(offsetof(FrontendPart03WorldState, menu_mode_1d3da) == 0x1D3DAU,
              "FrontendPart03WorldState menu_mode_1d3da mismatch");
STATIC_ASSERT(offsetof(FrontendPart03WorldState, state_timer_1d574) == 0x1D574U,
              "FrontendPart03WorldState state_timer_1d574 mismatch");

#endif /* MENU_FRONTEND_UI_PART03_H */
