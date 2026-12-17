#ifndef AI_CINEMA_TRACK_VALUE_EDITOR_H
#define AI_CINEMA_TRACK_VALUE_EDITOR_H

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

typedef struct CinemaTrackValueEditorMenuInstance CinemaTrackValueEditorMenuInstance;
typedef struct CinemaTrackValueEditorMenuItem CinemaTrackValueEditorMenuItem;
typedef struct CinemaTrackValueEditorMenuItemDef CinemaTrackValueEditorMenuItemDef;

typedef void *(*SwarmMenuValuePtrFn)(CinemaTrackValueEditorMenuItem *item);

/* Union used to pack f32 bit patterns into s32 ABI arguments cleanly. */
typedef union SwarmPart09F32Bits {
    f32 as_f32;
    s32 as_s32;
} SwarmPart09F32Bits;

/* 16-byte header prepended to temporary cinema allocations (payload - 0x10). */
typedef struct CinemaTrackValueEditorTempHeader {
    void *alloc_handle; /* 0x00: allocator handle passed to Boot_Update_0016 */
    u32 reserved_04[3]; /* 0x04-0x0F: 16-byte alignment padding */
} CinemaTrackValueEditorTempHeader;

/* Cinema spline track header with leading metadata word and keyframe count. */
typedef struct CinemaTrackValueEditorCinemaTrack {
    u32 hold_eye_at_start; /* 0x00: shot channel-2 leading flag (hold_eye_at_start) */
    s32 keyframe_count; /* 0x04: number of keyframes in this track */
} CinemaTrackValueEditorCinemaTrack;

STATIC_ASSERT(offsetof(CinemaTrackValueEditorCinemaTrack, keyframe_count) == 0x04U,
              "CinemaTrackValueEditorCinemaTrack keyframe_count mismatch");

/* Cinema controller configuration view overlaid on gEngineConfig. */
typedef struct CinemaTrackValueEditorCinemaConfig {
    void *alloc_block;             /* 0x00: active cinema buffer handle */
    SwarmOffsetTable *track_table; /* 0x04: top-level cinema offset table */
} CinemaTrackValueEditorCinemaConfig;

/* Scene registry view exposing cinema archive base data and directory table. */
typedef struct CinemaTrackValueEditorSceneDir {
    u8 pad_00[0x24U];               /* 0x00: unreferenced padding */
    void *cinema_base_data_24;           /* 0x24: cinema archive base data pointer */
    u8 pad_28[0x38U];               /* 0x28: unreferenced padding */
    SwarmOffsetTable *cinema_dir_table_60; /* 0x60: cinema directory offset table */
} CinemaTrackValueEditorSceneDir;

/* Scene FX entry view inspected by SwarmAi_Get_0108. */
typedef struct CinemaTrackValueEditorCinemaFxEntry {
    u8 pad_00[0x15U]; /* 0x00: unreferenced padding */
    u8 event_type_15;      /* 0x15: FX event type (1, 9, or 10) */
    u8 event_subtype_16;   /* 0x16: FX event subtype paired with event_type_15 */
    u8 bit_index_17;       /* 0x17: scene bitset index */
} CinemaTrackValueEditorCinemaFxEntry;

STATIC_ASSERT(offsetof(CinemaTrackValueEditorCinemaFxEntry, event_type_15) == 0x15U,
              "CinemaTrackValueEditorCinemaFxEntry event_type_15 mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorCinemaFxEntry, event_subtype_16) == 0x16U,
              "CinemaTrackValueEditorCinemaFxEntry event_subtype_16 mismatch");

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

/* Value-editor descriptor referenced by CinemaTrackValueEditorMenuItem.data_14 (type 5). */
typedef struct CinemaTrackValueEditorValueDesc {
    const char *label_00;                /* 0x00: optional prefix label string */
    u32 value_type_04;                   /* 0x04: scalar storage/format type (0..8) */
    f32 min_val_08;                      /* 0x08: lower clamp bound */
    f32 max_val_0c;                      /* 0x0C: upper clamp bound */
    f32 step_10;                         /* 0x10: increment/decrement step */
    f32 display_divisor_14;              /* 0x14: divisor applied before formatting */
    SwarmMenuValuePtrFn get_value_ptr_18; /* 0x18: callback returning target cell pointer */
} CinemaTrackValueEditorValueDesc;

/* Text item payload referenced by CinemaTrackValueEditorMenuItem.data_14 (type 0). */
typedef struct CinemaTrackValueEditorTextData {
    char *text_00; /* 0x00: null-terminated label string */
} CinemaTrackValueEditorTextData;

/* Panel widget payload referenced by CinemaTrackValueEditorMenuItem.data_14 (type 3). */
typedef struct CinemaTrackValueEditorPanelData {
    u32 pad_00[9]; /* 0x00: unreferenced padding */
    s32 width_24;       /* 0x24: panel width in screen pixels */
    s32 height_28;      /* 0x28: panel height in screen pixels */
} CinemaTrackValueEditorPanelData;

STATIC_ASSERT(offsetof(CinemaTrackValueEditorPanelData, width_24) == 0x24U,
              "CinemaTrackValueEditorPanelData width_24 mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorPanelData, height_28) == 0x28U,
              "CinemaTrackValueEditorPanelData height_28 mismatch");

/* Custom box widget payload referenced by CinemaTrackValueEditorMenuItem.data_14 (type 6). */
typedef struct CinemaTrackValueEditorCustomBoxData {
    u32 pad_00[2]; /* 0x00: unreferenced padding */
    s32 width_08;       /* 0x08: box width in 320x240 reference units */
    s32 height_0c;      /* 0x0C: box height in 320x240 reference units */
} CinemaTrackValueEditorCustomBoxData;

STATIC_ASSERT(offsetof(CinemaTrackValueEditorCustomBoxData, width_08) == 0x08U,
              "CinemaTrackValueEditorCustomBoxData width_08 mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorCustomBoxData, height_0c) == 0x0CU,
              "CinemaTrackValueEditorCustomBoxData height_0c mismatch");

/* Font style table entry (0x14-byte stride) overlaid on kAiTable_0021. */
typedef struct CinemaTrackValueEditorFontStyle {
    s32 font_id_00;     /* 0x00: font selector (0=24pt proportional, 1/5=12pt, 2/other=8pt) */
    f32 scale_x_04;     /* 0x04: horizontal text scale multiplier */
    f32 scale_y_08;     /* 0x08: vertical text scale multiplier */
    u32 pad_0c[2]; /* 0x0C: unreferenced padding */
} CinemaTrackValueEditorFontStyle;

STATIC_ASSERT(sizeof(CinemaTrackValueEditorFontStyle) == 0x14U, "CinemaTrackValueEditorFontStyle size mismatch");

/* Viewport geometry returned by MissionScript_Stub_0032. */
typedef struct CinemaTrackValueEditorViewport {
    u8 pad_00[0x28CU]; /* 0x00: unreferenced padding */
    f32 width_28c;          /* 0x28C: viewport width in pixels */
    f32 height_290;         /* 0x290: viewport height in pixels */
    f32 origin_x_294;       /* 0x294: viewport left origin X in pixels */
    f32 origin_y_298;       /* 0x298: viewport top origin Y in pixels */
} CinemaTrackValueEditorViewport;

STATIC_ASSERT(offsetof(CinemaTrackValueEditorViewport, width_28c) == 0x28CU,
              "CinemaTrackValueEditorViewport width_28c mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorViewport, origin_y_298) == 0x298U,
              "CinemaTrackValueEditorViewport origin_y_298 mismatch");

/* Measured menu item layout box (0x24 bytes) filled by SwarmAi_Dispatch_0112. */
typedef struct CinemaTrackValueEditorBoxMetrics {
    s32 item_index;         /* 0x00: item index currently being measured */
    s32 width;              /* 0x04: unscaled content width */
    s32 height;             /* 0x08: unscaled content height */
    f32 scale_x;            /* 0x0C: horizontal scale factor */
    f32 scale_y;            /* 0x10: vertical scale factor */
    SwarmRect bounds; /* 0x14: screen-space bounding rectangle */
} CinemaTrackValueEditorBoxMetrics;

STATIC_ASSERT(sizeof(CinemaTrackValueEditorBoxMetrics) == 0x24U, "CinemaTrackValueEditorBoxMetrics size mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorBoxMetrics, scale_x) == 0x0CU,
              "CinemaTrackValueEditorBoxMetrics scale_x mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorBoxMetrics, bounds) == 0x14U,
              "CinemaTrackValueEditorBoxMetrics bounds mismatch");

/* Static menu item definition view exposing on_draw_14. */
struct CinemaTrackValueEditorMenuItemDef {
    u8 reserved_00[0x14U]; /* 0x00-0x13: type, flags, position, nav deltas, payload */
    void *on_draw_14;      /* 0x14: optional render callback */
};

/* Runtime menu instance view exposing ctrl_20 and menu_stack_addr_44. */
struct CinemaTrackValueEditorMenuInstance {
    u8 reserved_00[0x20U];  /* 0x00-0x1F: cursor, offsets, items, descriptors */
    void *ctrl_20;          /* 0x20: controller state driving this menu */
    u8 reserved_24[0x20U];  /* 0x24-0x43: user data, lifecycle state, fade progress */
    s32 menu_stack_addr_44; /* 0x44: menu stack / viewport context passed to MissionScript_Stub_0032 */
};

/* Runtime menu item instance (0x28-byte stride). */
struct CinemaTrackValueEditorMenuItem {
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
    CinemaTrackValueEditorMenuItemDef *def_18;       /* 0x18: static item definition */
    s32 slider_value_1c;                  /* 0x1C: slider value (0..255) */
    void *ext_data_20;                    /* 0x20: optional extended item buffer */
    CinemaTrackValueEditorMenuInstance *owner_menu_24; /* 0x24: owning menu instance */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(CinemaTrackValueEditorTempHeader) == 0x10U, "CinemaTrackValueEditorTempHeader size mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorCinemaConfig, track_table) == 0x04U,
              "CinemaTrackValueEditorCinemaConfig track_table mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorSceneDir, cinema_base_data_24) == 0x24U,
              "CinemaTrackValueEditorSceneDir cinema_base_data_24 mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorSceneDir, cinema_dir_table_60) == 0x60U,
              "CinemaTrackValueEditorSceneDir cinema_dir_table_60 mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorValueDesc, get_value_ptr_18) == 0x18U,
              "CinemaTrackValueEditorValueDesc get_value_ptr_18 mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorMenuItemDef, on_draw_14) == 0x14U,
              "CinemaTrackValueEditorMenuItemDef on_draw_14 mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorMenuInstance, ctrl_20) == 0x20U,
              "CinemaTrackValueEditorMenuInstance ctrl_20 mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorMenuInstance, menu_stack_addr_44) == 0x44U,
              "CinemaTrackValueEditorMenuInstance menu_stack_addr_44 mismatch");
STATIC_ASSERT(sizeof(CinemaTrackValueEditorMenuItem) == 0x28U, "CinemaTrackValueEditorMenuItem size mismatch");
STATIC_ASSERT(offsetof(CinemaTrackValueEditorMenuItem, owner_menu_24) == 0x24U,
              "CinemaTrackValueEditorMenuItem owner_menu_24 mismatch");
#endif

#endif /* AI_CINEMA_TRACK_VALUE_EDITOR_H */
