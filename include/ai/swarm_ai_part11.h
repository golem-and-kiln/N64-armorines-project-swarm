#ifndef AI_SWARM_AI_PART11_H
#define AI_SWARM_AI_PART11_H

#include "common.h"
#include "types/swarm_structs.h"

/* Byte offsets of directional navigation deltas inside SwarmMenuItem. */
#define SWARM_MENU_NAV_LEFT                 0x10U
#define SWARM_MENU_NAV_RIGHT                0x11U
#define SWARM_MENU_NAV_UP                   0x12U
#define SWARM_MENU_NAV_DOWN                 0x13U

/* Menu instance lifecycle states (SwarmMenuInstance.state_28). */
#define SWARM_MENU_STATE_OPENING            0
#define SWARM_MENU_STATE_FADING_IN          1
#define SWARM_MENU_STATE_ACTIVE             2
#define SWARM_MENU_STATE_FADING_OUT         3
#define SWARM_MENU_STATE_CLOSING            4

/* Runtime menu item types (SwarmMenuItem.item_type_04). */
#define SWARM_MENU_ITEM_TYPE_SLIDER         2

/* Slider value step and range limits for type-2 menu items. */
#define SWARM_MENU_SLIDER_STEP              2
#define SWARM_MENU_SLIDER_MIN               0
#define SWARM_MENU_SLIDER_MAX               0xFF

/* Menu fade speed multiplier and progress thresholds. */
#define SWARM_MENU_OPEN_DONE_D              1.0
#define SWARM_MENU_OPEN_DONE_F              1.0f
#define SWARM_MENU_FADE_RATE_D              0.4
#define SWARM_MENU_PROGRESS_ZERO_D          0.0

/* Layout sentinel bounds, centering factor, and background panel margin. */
#define SWARM_MENU_BOUND_MIN_INIT           0x400
#define SWARM_MENU_BOUND_MAX_INIT           (-0x400)
#define SWARM_MENU_HALF_SCALE_F             0.5f
#define SWARM_MENU_PANEL_MARGIN_F           16.0f

/* Controller held-button masks (SwarmMenuController.latched_buttons_held). */
#define SWARM_MENU_BTN_LEFT                 0x00020202U
#define SWARM_MENU_BTN_RIGHT                0x00040101U
#define SWARM_MENU_BTN_HORIZ                0x00060303U
#define SWARM_MENU_BTN_CONFIRM_HELD         0x0000D000U

/* Runtime menu item flags (SwarmMenuItem.flags_08). */
#define SWARM_MENU_ITEM_FLAG_ALIGN_CENTER   0x00000040U
#define SWARM_MENU_ITEM_FLAG_ALIGN_LEFT     0x00000080U
#define SWARM_MENU_ITEM_FLAG_ALIGN_RIGHT    0x00000100U
#define SWARM_MENU_ITEM_FLAG_LOCKED         0x00000200U
#define SWARM_MENU_ITEM_FLAG_HELD_ACTION    0x00002000U
#define SWARM_MENU_ITEM_FLAG_LINK_LEFT      0x00040000U
#define SWARM_MENU_ITEM_FLAG_LINK_RIGHT     0x00080000U
#define SWARM_MENU_ITEM_FLAG_LINK_UP        0x00100000U
#define SWARM_MENU_ITEM_FLAG_LINK_DOWN      0x00200000U
#define SWARM_MENU_ITEM_FLAG_HORIZ_ACTION   0x00400000U
#define SWARM_MENU_ITEM_FLAG_VISIBLE        0x00800000U
#define SWARM_MENU_ITEM_FLAG_FOCUSABLE      0x01800000U
#define SWARM_MENU_ITEM_FLAG_NO_BOUNDS      0x20000000U

/* Static menu item definition flags (SwarmMenuItemDef.flags_04). */
#define SWARM_MENU_ITEM_DEF_FLAG_BACK       0x00001000U

typedef struct SwarmMenuBoxMetrics SwarmMenuBoxMetrics;
typedef struct SwarmMenuDesc SwarmMenuDesc;
typedef struct SwarmMenuInstance SwarmMenuInstance;
typedef struct SwarmMenuItem SwarmMenuItem;
typedef struct SwarmMenuItemDef SwarmMenuItemDef;

typedef s32 (*SwarmMenuUpdateFn)(void);
typedef void (*SwarmMenuItemUpdateFn)(SwarmMenuItem *item, SwarmMenuInstance *menu, s32 menu_stack_addr);
typedef s32 (*SwarmMenuItemActionFn)(SwarmMenuItem *item, SwarmMenuInstance *menu, s32 menu_stack_addr);
typedef void (*SwarmMenuItemDrawFn)(
    SwarmMenuItem *item,
    SwarmMenuBoxMetrics *item_box,
    SwarmMenuBoxMetrics *menu_box,
    SwarmMenuInstance *menu);

/* Frame timing block overlaid on kCameraTable_0008. */
typedef struct SwarmMenuFrameTiming {
    u32 slot_00;       /* 0x00: TODO: verify leading camera timing word */
    f32 delta_time_04; /* 0x04: per-frame delta time in seconds */
} SwarmMenuFrameTiming;

STATIC_ASSERT(offsetof(SwarmMenuFrameTiming, delta_time_04) == 0x04U,
              "SwarmMenuFrameTiming delta_time_04 mismatch");

/* Single 32-bit signed word slot overlaid on kAiTable_0019. */
typedef struct SwarmMenuWordSlot {
    s32 value; /* 0x00: active menu layout state word */
} SwarmMenuWordSlot;

STATIC_ASSERT(sizeof(SwarmMenuWordSlot) == 0x04U,
              "SwarmMenuWordSlot size mismatch");

/* Controller state referenced by SwarmMenuInstance.ctrl_20. */
typedef struct SwarmMenuController {
    u8 reserved_00[0xACU];    /* 0x00-0xAB: TODO: CoreCmdCtrlState fields prior to latched state */
    u32 latched_buttons_held; /* 0xAC: latched held button bitmask */
} SwarmMenuController;

STATIC_ASSERT(offsetof(SwarmMenuController, latched_buttons_held) == 0xACU,
              "SwarmMenuController latched_buttons_held mismatch");

/* Viewport geometry returned by MissionScript_Stub_0032. */
typedef struct SwarmMenuViewport {
    u8 reserved_00[0x28CU]; /* 0x000-0x28B: TODO: identify preceding viewport/player fields */
    f32 width_28c;          /* 0x28C: viewport width in pixels */
    f32 height_290;         /* 0x290: viewport height in pixels */
    f32 origin_x_294;       /* 0x294: viewport left origin X in pixels */
    f32 origin_y_298;       /* 0x298: viewport top origin Y in pixels */
} SwarmMenuViewport;

STATIC_ASSERT(offsetof(SwarmMenuViewport, width_28c) == 0x28CU,
              "SwarmMenuViewport width_28c mismatch");
STATIC_ASSERT(offsetof(SwarmMenuViewport, origin_y_298) == 0x298U,
              "SwarmMenuViewport origin_y_298 mismatch");

/* Axis-aligned 2D integer bounding rectangle. */
typedef struct SwarmMenuRect {
    s32 min_x; /* 0x00: left bound */
    s32 max_x; /* 0x04: right bound */
    s32 min_y; /* 0x08: top bound */
    s32 max_y; /* 0x0C: bottom bound */
} SwarmMenuRect;

STATIC_ASSERT(sizeof(SwarmMenuRect) == 0x10U,
              "SwarmMenuRect size mismatch");

/* Measured menu or item layout box (0x24 bytes) filled by SwarmAi_Dispatch_0112. */
struct SwarmMenuBoxMetrics {
    s32 item_index;       /* 0x00: item index currently being measured or drawn */
    s32 width;            /* 0x04: unscaled content width */
    s32 height;           /* 0x08: unscaled content height */
    f32 scale_x;          /* 0x0C: horizontal scale factor */
    f32 scale_y;          /* 0x10: vertical scale factor */
    SwarmMenuRect bounds; /* 0x14: screen-space bounding rectangle */
};

STATIC_ASSERT(sizeof(SwarmMenuBoxMetrics) == 0x24U,
              "SwarmMenuBoxMetrics size mismatch");
STATIC_ASSERT(offsetof(SwarmMenuBoxMetrics, scale_x) == 0x0CU,
              "SwarmMenuBoxMetrics scale_x mismatch");
STATIC_ASSERT(offsetof(SwarmMenuBoxMetrics, bounds) == 0x14U,
              "SwarmMenuBoxMetrics bounds mismatch");

/* Static menu item definition (0x24-byte stride) referenced by runtime items. */
struct SwarmMenuItemDef {
    s16 item_type_00;               /* 0x00: item widget type */
    u16 reserved_02;                /* 0x02: alignment padding */
    u32 flags_04;                   /* 0x04: static item flags (bit 0x1000 = back/cancel item) */
    u8 reserved_08[0x0CU];          /* 0x08-0x13: initial position, nav deltas, and payload pointer */
    SwarmMenuItemDrawFn on_draw_14; /* 0x14: optional render callback */
    SwarmMenuItemUpdateFn on_update_18; /* 0x18: optional per-frame update callback */
    SwarmMenuItemActionFn on_action_1c; /* 0x1C: optional confirm/activate callback */
    u32 reserved_20;                /* 0x20: TODO: verify trailing static item word */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(SwarmMenuItemDef) == 0x24U,
              "SwarmMenuItemDef size mismatch");
STATIC_ASSERT(offsetof(SwarmMenuItemDef, on_draw_14) == 0x14U,
              "SwarmMenuItemDef on_draw_14 mismatch");
STATIC_ASSERT(offsetof(SwarmMenuItemDef, on_update_18) == 0x18U,
              "SwarmMenuItemDef on_update_18 mismatch");
STATIC_ASSERT(offsetof(SwarmMenuItemDef, on_action_1c) == 0x1CU,
              "SwarmMenuItemDef on_action_1c mismatch");
#endif

/* Runtime menu item instance (0x28-byte stride). */
struct SwarmMenuItem {
    s32 index_00;                     /* 0x00: zero-based item index */
    s16 item_type_04;                 /* 0x04: item type (2 = slider) */
    u16 reserved_06;                  /* 0x06: alignment padding */
    u32 flags_08;                     /* 0x08: runtime visibility, alignment, and behavior flags */
    s16 pos_x_0c;                     /* 0x0C: relative X offset */
    s16 pos_y_0e;                     /* 0x0E: relative Y offset */
    s8 nav_left_10;                   /* 0x10: signed index delta for left navigation */
    s8 nav_right_11;                  /* 0x11: signed index delta for right navigation */
    s8 nav_up_12;                     /* 0x12: signed index delta for up navigation */
    s8 nav_down_13;                   /* 0x13: signed index delta for down navigation */
    void *data_14;                    /* 0x14: item payload pointer (label/options) */
    SwarmMenuItemDef *def_18;         /* 0x18: static item definition */
    s32 slider_value_1c;              /* 0x1C: slider value (0..255 for type-2 items) */
    void *ext_data_20;                /* 0x20: optional extended item buffer */
    SwarmMenuInstance *owner_menu_24; /* 0x24: owning menu instance */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(SwarmMenuItem) == 0x28U,
              "SwarmMenuItem size mismatch");
STATIC_ASSERT(offsetof(SwarmMenuItem, flags_08) == 0x08U,
              "SwarmMenuItem flags_08 mismatch");
STATIC_ASSERT(offsetof(SwarmMenuItem, nav_left_10) == 0x10U,
              "SwarmMenuItem nav_left_10 mismatch");
STATIC_ASSERT(offsetof(SwarmMenuItem, def_18) == 0x18U,
              "SwarmMenuItem def_18 mismatch");
STATIC_ASSERT(offsetof(SwarmMenuItem, slider_value_1c) == 0x1CU,
              "SwarmMenuItem slider_value_1c mismatch");
#endif

/* Static menu screen descriptor referenced by SwarmMenuInstance.desc_14. */
struct SwarmMenuDesc {
    const SwarmMenuItemDef *item_defs_00; /* 0x00: array of static item definitions */
    s16 item_count_04;                    /* 0x04: number of item definitions */
    u16 reserved_06;                      /* 0x06: alignment padding */
    u32 reserved_08;                      /* 0x08: TODO: identify descriptor word at 0x08 */
    void *on_close_0c;                    /* 0x0C: optional cleanup callback */
    void *on_render_10;                   /* 0x10: optional render callback */
    SwarmMenuUpdateFn on_update_14;       /* 0x14: optional per-frame update/close-check callback */
    s16 default_selected_18;              /* 0x18: initial selected item index */
    s16 offset_x_1a;                      /* 0x1A: initial horizontal menu offset */
    s16 offset_y_1c;                      /* 0x1C: initial vertical menu offset */
    u16 reserved_1e;                      /* 0x1E: alignment padding */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmMenuDesc, on_update_14) == 0x14U,
              "SwarmMenuDesc on_update_14 mismatch");
#endif

/* Active runtime menu instance (0x1E8-byte header followed by item instances). */
struct SwarmMenuInstance {
    s16 selected_index_00;         /* 0x00: currently highlighted item index */
    s16 offset_x_02;               /* 0x02: horizontal center offset in pixels */
    s16 offset_y_04;               /* 0x04: vertical center offset in pixels */
    u16 reserved_06;               /* 0x06: alignment padding */
    void *alloc_handle_08;         /* 0x08: cache allocation handle */
    SwarmMenuItem *items_0c;       /* 0x0C: runtime item array */
    s32 item_count_10;             /* 0x10: number of runtime items */
    SwarmMenuDesc *desc_14;        /* 0x14: static menu descriptor */
    SwarmMenuDesc *prev_desc_18;   /* 0x18: parent menu descriptor */
    s32 player_addr_1c;            /* 0x1C: associated player context address */
    SwarmMenuController *ctrl_20;  /* 0x20: controller state driving this menu */
    s32 user_data_24;              /* 0x24: screen-specific user data */
    s16 state_28;                  /* 0x28: lifecycle state (0..4) */
    u16 reserved_2a;               /* 0x2A: alignment padding */
    f32 elapsed_time_2c;           /* 0x2C: accumulated menu active time */
    f32 open_progress_30;          /* 0x30: panel open/close animation progress (0..1) */
    f32 fade_progress_34;          /* 0x34: item fade-in/fade-out animation progress (0..1) */
    u8 reserved_38[0x198U];        /* 0x38-0x1CF: TODO: style tables and viewport pointers */
    SwarmMenuInstance *next_1d0;   /* 0x1D0: intrusive list next link */
    SwarmMenuInstance *prev_1d4;   /* 0x1D4: intrusive list prev link */
    s32 panel_x_1d8;               /* 0x1D8: background panel left X */
    s32 panel_y_1dc;               /* 0x1DC: background panel top Y */
    s32 panel_width_1e0;           /* 0x1E0: background panel width */
    s32 panel_height_1e4;          /* 0x1E4: background panel height */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(SwarmMenuInstance) == 0x1E8U,
              "SwarmMenuInstance size mismatch");
STATIC_ASSERT(offsetof(SwarmMenuInstance, items_0c) == 0x0CU,
              "SwarmMenuInstance items_0c mismatch");
STATIC_ASSERT(offsetof(SwarmMenuInstance, item_count_10) == 0x10U,
              "SwarmMenuInstance item_count_10 mismatch");
STATIC_ASSERT(offsetof(SwarmMenuInstance, desc_14) == 0x14U,
              "SwarmMenuInstance desc_14 mismatch");
STATIC_ASSERT(offsetof(SwarmMenuInstance, ctrl_20) == 0x20U,
              "SwarmMenuInstance ctrl_20 mismatch");
STATIC_ASSERT(offsetof(SwarmMenuInstance, state_28) == 0x28U,
              "SwarmMenuInstance state_28 mismatch");
STATIC_ASSERT(offsetof(SwarmMenuInstance, elapsed_time_2c) == 0x2CU,
              "SwarmMenuInstance elapsed_time_2c mismatch");
STATIC_ASSERT(offsetof(SwarmMenuInstance, open_progress_30) == 0x30U,
              "SwarmMenuInstance open_progress_30 mismatch");
STATIC_ASSERT(offsetof(SwarmMenuInstance, fade_progress_34) == 0x34U,
              "SwarmMenuInstance fade_progress_34 mismatch");
STATIC_ASSERT(offsetof(SwarmMenuInstance, panel_x_1d8) == 0x1D8U,
              "SwarmMenuInstance panel_x_1d8 mismatch");
STATIC_ASSERT(offsetof(SwarmMenuInstance, panel_height_1e4) == 0x1E4U,
              "SwarmMenuInstance panel_height_1e4 mismatch");
#endif

#endif /* AI_SWARM_AI_PART11_H */
