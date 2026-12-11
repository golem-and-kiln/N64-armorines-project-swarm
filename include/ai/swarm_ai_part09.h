#ifndef AI_SWARM_AI_PART09_H
#define AI_SWARM_AI_PART09_H

#include "common.h"
#include "types/swarm_structs.h"

/* Allocation flags passed to Boot_Update_0003 for cinema directory blocks. */
#define SWARM_CINEMA_ALLOC_FLAGS            0x13
/* Base header byte size added to cinema shot buffer size calculations. */
#define SWARM_CINEMA_SHOT_BUFFER_BASE_SIZE  0x30
/* Number of 32-bit words per cinema keyframe (9 * 4 = 0x24 bytes). */
#define SWARM_CINEMA_KEYFRAME_WORDS         9
/* Byte size of a 32-bit word in cinema keyframe size math. */
#define SWARM_CINEMA_WORD_BYTES             4

/* Top-level track table entry indices inside gEngineConfig->track_table. */
#define SWARM_CINEMA_TABLE_SHOTS            0
#define SWARM_CINEMA_TABLE_EXTRA            3

/* Channel indices inside each cinema shot offset table. */
#define SWARM_CINEMA_CHANNEL_EYE            0
#define SWARM_CINEMA_CHANNEL_TARGET         1
#define SWARM_CINEMA_CHANNEL_AUX            2

/* Cinema FX type/subtype pairs checked by SwarmAi_Get_0108. */
#define SWARM_CINEMA_FX_TYPE_01             0x01U
#define SWARM_CINEMA_FX_SUBTYPE_01_CHAIN    0x05U
#define SWARM_CINEMA_FX_TYPE_09             0x09U
#define SWARM_CINEMA_FX_SUBTYPE_09_CHAIN    0x04U
#define SWARM_CINEMA_FX_TYPE_0A             0x0AU
#define SWARM_CINEMA_FX_SUBTYPE_0A_CHAIN    0x03U

/* Value-editor scalar type tags (SwarmMenuValueDesc.value_type_04). */
#define SWARM_MENU_VALUE_TYPE_F32           0U
#define SWARM_MENU_VALUE_TYPE_S32_ALT       1U
#define SWARM_MENU_VALUE_TYPE_BOOL          2U
#define SWARM_MENU_VALUE_TYPE_S8            3U
#define SWARM_MENU_VALUE_TYPE_S16           4U
#define SWARM_MENU_VALUE_TYPE_S32           5U
#define SWARM_MENU_VALUE_TYPE_U8            6U
#define SWARM_MENU_VALUE_TYPE_U16           7U
#define SWARM_MENU_VALUE_TYPE_U32           8U

/* Fractional formatting scale and rounding bias for float value labels. */
#define SWARM_MENU_FRAC_SCALE_D             100.0
#define SWARM_MENU_FRAC_SCALE_F             100.0f
#define SWARM_MENU_FRAC_SCALE_INT           100
#define SWARM_MENU_FRAC_ROUND_EPS_D         0.001

/* Menu item widget types dispatched by SwarmAi_Dispatch_0112. */
#define SWARM_MENU_ITEM_TYPE_TEXT           0
#define SWARM_MENU_ITEM_TYPE_SPRITE         1
#define SWARM_MENU_ITEM_TYPE_SLIDER         2
#define SWARM_MENU_ITEM_TYPE_PANEL          3
#define SWARM_MENU_ITEM_TYPE_SPACER         4
#define SWARM_MENU_ITEM_TYPE_VALUE          5
#define SWARM_MENU_ITEM_TYPE_CUSTOM_BOX     6

/* Menu font IDs and cell dimensions in virtual 320x240 pixels. */
#define SWARM_MENU_FONT_STYLE_MASK          0x0FU
#define SWARM_MENU_FONT_PROPORTIONAL_24     0
#define SWARM_MENU_FONT_MEDIUM_12           1
#define SWARM_MENU_FONT_SMALL_8             2
#define SWARM_MENU_FONT_ALT_12              5
#define SWARM_MENU_FONT_CELL_24             24
#define SWARM_MENU_FONT_CELL_12             12
#define SWARM_MENU_FONT_CELL_8              8
#define SWARM_MENU_FONT_PROPORTIONAL_SIZE_F 24.0f

/* Virtual 320x240 reference screen dimensions and reciprocals. */
#define SWARM_MENU_REF_WIDTH                320
#define SWARM_MENU_REF_HEIGHT               240
#define SWARM_MENU_INV_REF_WIDTH_F          0.0031250000465661287f
#define SWARM_MENU_INV_REF_HEIGHT_F         0.004166666883975267f

/* World/memory conditions triggering full-screen 320x240 sprite fallback. */
#define SWARM_MENU_WORLD_MODE_FULLSCREEN    12
#define SWARM_MENU_FREEZE_FLAG_COOP         1U
#define SWARM_MENU_BASE_RAM_BYTES           0x400000

/* Runtime menu item layout flags (SwarmMenuItem.flags_08). */
#define SWARM_MENU_ITEM_FLAG_REL_X          0x00004000U
#define SWARM_MENU_ITEM_FLAG_KEEP_X         0x00008000U
#define SWARM_MENU_ITEM_FLAG_REL_Y          0x00010000U
#define SWARM_MENU_ITEM_FLAG_KEEP_Y         0x00020000U
#define SWARM_MENU_ITEM_FLAG_STRETCH_X      0x08000000U
#define SWARM_MENU_ITEM_FLAG_STRETCH_Y      0x10000000U
#define SWARM_MENU_ITEM_FLAG_WORLD_FULLSCR  0x40000000U
#define SWARM_MENU_ITEM_FLAG_RAM4M_FULLSCR  0x80000000U

typedef struct SwarmPart09MenuInstance SwarmPart09MenuInstance;
typedef struct SwarmPart09MenuItem SwarmPart09MenuItem;
typedef struct SwarmPart09MenuItemDef SwarmPart09MenuItemDef;

typedef void *(*SwarmMenuValuePtrFn)(SwarmPart09MenuItem *item);

/* Single signed 32-bit word slot overlaid on global screen/world tables. */
typedef struct SwarmPart09S32Slot {
    s32 value;
} SwarmPart09S32Slot;

STATIC_ASSERT(sizeof(SwarmPart09S32Slot) == 0x04U, "SwarmPart09S32Slot size mismatch");

/* Union used to pack f32 bit patterns into s32 ABI arguments cleanly. */
typedef union SwarmPart09F32Bits {
    f32 as_f32;
    s32 as_s32;
} SwarmPart09F32Bits;

/* 16-byte header prepended to temporary cinema allocations (payload - 0x10). */
typedef struct SwarmPart09TempHeader {
    void *alloc_handle; /* 0x00: allocator handle passed to Boot_Update_0016 */
    u32 reserved_04[3]; /* 0x04-0x0F: 16-byte alignment padding */
} SwarmPart09TempHeader;

/* Cinema spline track header with leading metadata word and keyframe count. */
typedef struct SwarmPart09CinemaTrack {
    u32 header_word_00; /* 0x00: TODO: verify cinema track header word */
    s32 keyframe_count; /* 0x04: number of keyframes in this track */
} SwarmPart09CinemaTrack;

STATIC_ASSERT(offsetof(SwarmPart09CinemaTrack, keyframe_count) == 0x04U,
              "SwarmPart09CinemaTrack keyframe_count mismatch");

/* Cinema controller configuration view overlaid on gEngineConfig. */
typedef struct SwarmPart09CinemaConfig {
    void *alloc_block;             /* 0x00: active cinema buffer handle */
    SwarmOffsetTable *track_table; /* 0x04: top-level cinema offset table */
} SwarmPart09CinemaConfig;

/* Scene registry view exposing cinema archive base data and directory table. */
typedef struct SwarmPart09SceneDir {
    u8 reserved_00[0x24U];               /* 0x00-0x23: TODO: preceding scene registry fields */
    void *cinema_base_data_24;           /* 0x24: cinema archive base data pointer */
    u8 reserved_28[0x38U];               /* 0x28-0x5F: TODO: intermediate scene registry fields */
    SwarmOffsetTable *cinema_dir_table_60; /* 0x60: cinema directory offset table */
} SwarmPart09SceneDir;

/* Scene FX entry view inspected by SwarmAi_Get_0108. */
typedef struct SwarmPart09CinemaFxEntry {
    u8 reserved_00[0x15U]; /* 0x00-0x14: TODO: preceding FX entry fields */
    u8 event_type_15;      /* 0x15: FX event type (1, 9, or 10) */
    u8 event_subtype_16;   /* 0x16: FX event subtype paired with event_type_15 */
    u8 bit_index_17;       /* 0x17: scene bitset index */
} SwarmPart09CinemaFxEntry;

STATIC_ASSERT(offsetof(SwarmPart09CinemaFxEntry, event_type_15) == 0x15U,
              "SwarmPart09CinemaFxEntry event_type_15 mismatch");
STATIC_ASSERT(offsetof(SwarmPart09CinemaFxEntry, event_subtype_16) == 0x16U,
              "SwarmPart09CinemaFxEntry event_subtype_16 mismatch");

/* Scalar target cell read and written by debug value-editor menu items. */
typedef union SwarmPart09ValueCell {
    f32 as_f32;
    s8 as_s8;
    s16 as_s16;
    s32 as_s32;
    u8 as_u8;
    u16 as_u16;
    u32 as_u32;
} SwarmPart09ValueCell;

/* Value-editor descriptor referenced by SwarmPart09MenuItem.data_14 (type 5). */
typedef struct SwarmPart09ValueDesc {
    const char *label_00;                /* 0x00: optional prefix label string */
    u32 value_type_04;                   /* 0x04: scalar storage/format type (0..8) */
    f32 min_val_08;                      /* 0x08: lower clamp bound */
    f32 max_val_0c;                      /* 0x0C: upper clamp bound */
    f32 step_10;                         /* 0x10: increment/decrement step */
    f32 display_divisor_14;              /* 0x14: divisor applied before formatting */
    SwarmMenuValuePtrFn get_value_ptr_18; /* 0x18: callback returning target cell pointer */
} SwarmPart09ValueDesc;

/* Text item payload referenced by SwarmPart09MenuItem.data_14 (type 0). */
typedef struct SwarmPart09TextData {
    char *text_00; /* 0x00: null-terminated label string */
} SwarmPart09TextData;

/* Panel widget payload referenced by SwarmPart09MenuItem.data_14 (type 3). */
typedef struct SwarmPart09PanelData {
    u32 reserved_00[9]; /* 0x00-0x23: TODO: verify preceding panel fields */
    s32 width_24;       /* 0x24: panel width in screen pixels */
    s32 height_28;      /* 0x28: panel height in screen pixels */
} SwarmPart09PanelData;

STATIC_ASSERT(offsetof(SwarmPart09PanelData, width_24) == 0x24U,
              "SwarmPart09PanelData width_24 mismatch");
STATIC_ASSERT(offsetof(SwarmPart09PanelData, height_28) == 0x28U,
              "SwarmPart09PanelData height_28 mismatch");

/* Custom box widget payload referenced by SwarmPart09MenuItem.data_14 (type 6). */
typedef struct SwarmPart09CustomBoxData {
    u32 reserved_00[2]; /* 0x00-0x07: TODO: verify preceding custom box fields */
    s32 width_08;       /* 0x08: box width in 320x240 reference units */
    s32 height_0c;      /* 0x0C: box height in 320x240 reference units */
} SwarmPart09CustomBoxData;

STATIC_ASSERT(offsetof(SwarmPart09CustomBoxData, width_08) == 0x08U,
              "SwarmPart09CustomBoxData width_08 mismatch");
STATIC_ASSERT(offsetof(SwarmPart09CustomBoxData, height_0c) == 0x0CU,
              "SwarmPart09CustomBoxData height_0c mismatch");

/* Font style table entry (0x14-byte stride) overlaid on kAiTable_0021. */
typedef struct SwarmPart09FontStyle {
    s32 font_id_00;     /* 0x00: font selector (0=24pt proportional, 1/5=12pt, 2/other=8pt) */
    f32 scale_x_04;     /* 0x04: horizontal text scale multiplier */
    f32 scale_y_08;     /* 0x08: vertical text scale multiplier */
    u32 reserved_0c[2]; /* 0x0C-0x13: TODO: verify trailing style color/spacing fields */
} SwarmPart09FontStyle;

STATIC_ASSERT(sizeof(SwarmPart09FontStyle) == 0x14U, "SwarmPart09FontStyle size mismatch");

/* Viewport geometry returned by MissionScript_Stub_0032. */
typedef struct SwarmPart09Viewport {
    u8 reserved_00[0x28CU]; /* 0x000-0x28B: TODO: preceding viewport/player fields */
    f32 width_28c;          /* 0x28C: viewport width in pixels */
    f32 height_290;         /* 0x290: viewport height in pixels */
    f32 origin_x_294;       /* 0x294: viewport left origin X in pixels */
    f32 origin_y_298;       /* 0x298: viewport top origin Y in pixels */
} SwarmPart09Viewport;

STATIC_ASSERT(offsetof(SwarmPart09Viewport, width_28c) == 0x28CU,
              "SwarmPart09Viewport width_28c mismatch");
STATIC_ASSERT(offsetof(SwarmPart09Viewport, origin_y_298) == 0x298U,
              "SwarmPart09Viewport origin_y_298 mismatch");

/* Axis-aligned 2D integer bounding rectangle. */
typedef struct SwarmPart09Rect {
    s32 min_x; /* 0x00: left bound */
    s32 max_x; /* 0x04: right bound */
    s32 min_y; /* 0x08: top bound */
    s32 max_y; /* 0x0C: bottom bound */
} SwarmPart09Rect;

STATIC_ASSERT(sizeof(SwarmPart09Rect) == 0x10U, "SwarmPart09Rect size mismatch");

/* Measured menu item layout box (0x24 bytes) filled by SwarmAi_Dispatch_0112. */
typedef struct SwarmPart09BoxMetrics {
    s32 item_index;         /* 0x00: item index currently being measured */
    s32 width;              /* 0x04: unscaled content width */
    s32 height;             /* 0x08: unscaled content height */
    f32 scale_x;            /* 0x0C: horizontal scale factor */
    f32 scale_y;            /* 0x10: vertical scale factor */
    SwarmPart09Rect bounds; /* 0x14: screen-space bounding rectangle */
} SwarmPart09BoxMetrics;

STATIC_ASSERT(sizeof(SwarmPart09BoxMetrics) == 0x24U, "SwarmPart09BoxMetrics size mismatch");
STATIC_ASSERT(offsetof(SwarmPart09BoxMetrics, scale_x) == 0x0CU,
              "SwarmPart09BoxMetrics scale_x mismatch");
STATIC_ASSERT(offsetof(SwarmPart09BoxMetrics, bounds) == 0x14U,
              "SwarmPart09BoxMetrics bounds mismatch");

/* Static menu item definition view exposing on_draw_14. */
struct SwarmPart09MenuItemDef {
    u8 reserved_00[0x14U]; /* 0x00-0x13: type, flags, position, nav deltas, payload */
    void *on_draw_14;      /* 0x14: optional render callback */
};

/* Runtime menu instance view exposing ctrl_20 and menu_stack_addr_44. */
struct SwarmPart09MenuInstance {
    u8 reserved_00[0x20U];  /* 0x00-0x1F: cursor, offsets, items, descriptors */
    void *ctrl_20;          /* 0x20: controller state driving this menu */
    u8 reserved_24[0x20U];  /* 0x24-0x43: user data, lifecycle state, fade progress */
    s32 menu_stack_addr_44; /* 0x44: menu stack / viewport context passed to MissionScript_Stub_0032 */
};

/* Runtime menu item instance (0x28-byte stride). */
struct SwarmPart09MenuItem {
    s32 index_00;                         /* 0x00: zero-based item index */
    s16 item_type_04;                     /* 0x04: widget type (0..6) */
    u16 reserved_06;                      /* 0x06: alignment padding */
    u32 flags_08;                         /* 0x08: visibility, alignment, font style, and layout flags */
    s16 pos_x_0c;                         /* 0x0C: X offset in 320x240 reference units */
    s16 pos_y_0e;                         /* 0x0E: Y offset in 320x240 reference units */
    s8 nav_left_10;                       /* 0x10: signed index delta for left navigation */
    s8 nav_right_11;                      /* 0x11: signed index delta for right navigation */
    s8 nav_up_12;                         /* 0x12: signed index delta for up navigation */
    s8 nav_down_13;                       /* 0x13: signed index delta for down navigation */
    void *data_14;                        /* 0x14: widget payload pointer */
    SwarmPart09MenuItemDef *def_18;       /* 0x18: static item definition */
    s32 slider_value_1c;                  /* 0x1C: slider value (0..255) */
    void *ext_data_20;                    /* 0x20: optional extended item buffer */
    SwarmPart09MenuInstance *owner_menu_24; /* 0x24: owning menu instance */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(SwarmPart09TempHeader) == 0x10U, "SwarmPart09TempHeader size mismatch");
STATIC_ASSERT(offsetof(SwarmPart09CinemaConfig, track_table) == 0x04U,
              "SwarmPart09CinemaConfig track_table mismatch");
STATIC_ASSERT(offsetof(SwarmPart09SceneDir, cinema_base_data_24) == 0x24U,
              "SwarmPart09SceneDir cinema_base_data_24 mismatch");
STATIC_ASSERT(offsetof(SwarmPart09SceneDir, cinema_dir_table_60) == 0x60U,
              "SwarmPart09SceneDir cinema_dir_table_60 mismatch");
STATIC_ASSERT(offsetof(SwarmPart09ValueDesc, get_value_ptr_18) == 0x18U,
              "SwarmPart09ValueDesc get_value_ptr_18 mismatch");
STATIC_ASSERT(offsetof(SwarmPart09MenuItemDef, on_draw_14) == 0x14U,
              "SwarmPart09MenuItemDef on_draw_14 mismatch");
STATIC_ASSERT(offsetof(SwarmPart09MenuInstance, ctrl_20) == 0x20U,
              "SwarmPart09MenuInstance ctrl_20 mismatch");
STATIC_ASSERT(offsetof(SwarmPart09MenuInstance, menu_stack_addr_44) == 0x44U,
              "SwarmPart09MenuInstance menu_stack_addr_44 mismatch");
STATIC_ASSERT(sizeof(SwarmPart09MenuItem) == 0x28U, "SwarmPart09MenuItem size mismatch");
STATIC_ASSERT(offsetof(SwarmPart09MenuItem, owner_menu_24) == 0x24U,
              "SwarmPart09MenuItem owner_menu_24 mismatch");
#endif

#endif /* AI_SWARM_AI_PART09_H */
