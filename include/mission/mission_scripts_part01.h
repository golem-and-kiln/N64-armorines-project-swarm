#ifndef MISSION_MISSION_SCRIPTS_PART01_H
#define MISSION_MISSION_SCRIPTS_PART01_H

#include "common.h"
#include "types/swarm_structs.h"

#define MISSION_MENU_HISTORY_DEPTH       16U
#define MISSION_MENU_BASE_SIZE           0x1E8
#define MISSION_MENU_ITEM_INST_SIZE      0x28
#define MISSION_MENU_ITEM_TYPE_EXTENDED  3
#define MISSION_MENU_ITEM_TYPE_VALUE     5
#define MISSION_MENU_ITEM_EXT_BYTES      0x368
#define MISSION_MENU_ALLOC_FLAGS         0x3B

/* Base screen resolution divisors used for 9-slice menu panel scaling. */
#define MISSION_SCREEN_BASE_WIDTH        320
#define MISSION_SCREEN_BASE_HEIGHT       240

/* 9-slice panel corner dimensions and sprite identifiers passed to Ai_Update_0034. */
#define MISSION_PANEL_CORNER_SIZE_F      16.0f
#define MISSION_PANEL_CORNER_INV_F       0.0625f
#define MISSION_PANEL_SPRITE_TOP         0x3E8
#define MISSION_PANEL_SPRITE_BOTTOM      0x3E9
#define MISSION_PANEL_SPRITE_LEFT        0x3EA
#define MISSION_PANEL_SPRITE_RIGHT       0x3EB
#define MISSION_PANEL_SPRITE_TOP_LEFT    0x3EC
#define MISSION_PANEL_SPRITE_TOP_RIGHT   0x3EE
#define MISSION_PANEL_SPRITE_BOT_LEFT    0x3F0
#define MISSION_PANEL_SPRITE_BOT_RIGHT   0x3F2
#define MISSION_PANEL_SPRITE_CENTER      0x3FC

/* Menu panel transition state and interpolation constants. */
#define MISSION_PANEL_STATE_CLOSING_MIN  3U
#define MISSION_PANEL_STATE_CLOSING_SPAN 2U
#define MISSION_PANEL_RENDER_MODE        3
#define MISSION_PANEL_FULL_ALPHA         0xFF
#define MISSION_PANEL_TRANSITION_DUR     3.0
#define MISSION_PANEL_TRANSITION_INV_DUR 0.3333333333333333
#define MISSION_PANEL_TRANSITION_BIAS    1.0
#define MISSION_PANEL_BLEND_OFFSET_F     1.0f
#define MISSION_PANEL_BLEND_HALF_F       0.5f

/* Font glyph pixel dimensions keyed by font type code. */
#define MISSION_FONT_TYPE_LARGE          0
#define MISSION_FONT_TYPE_MEDIUM         1
#define MISSION_FONT_TYPE_SMALL          2
#define MISSION_FONT_TYPE_VALUE          5
#define MISSION_FONT_GLYPH_LARGE         24
#define MISSION_FONT_GLYPH_MEDIUM        12
#define MISSION_FONT_GLYPH_SMALL         8

/* Proportional glyph width and kerning multipliers for MissionScript_Calc_0016. */
#define MISSION_GLYPH_ADVANCE_DEFAULT_F  1.0f
#define MISSION_GLYPH_ADVANCE_I_F        0.5f
#define MISSION_GLYPH_ADVANCE_LT_F       0.7f
#define MISSION_GLYPH_ADVANCE_AT_F       0.8f
#define MISSION_GLYPH_ADVANCE_M_F        1.2f
#define MISSION_GLYPH_ADVANCE_PUNCT_F    0.4f

/* Default camera/clip distance written to preview model state by MissionScript_Update_0014. */
#define MISSION_PREVIEW_DEFAULT_RANGE_F  10240.0f

typedef struct MissionMenuDesc MissionMenuDesc;
typedef struct MissionMenuInstance MissionMenuInstance;
typedef struct MissionMenuStack MissionMenuStack;

/* Single-byte view used to convert 32-bit addresses to void* without plain pointer casts. */
typedef struct MissionByteSlot {
    u8 byte_00;
} MissionByteSlot;

/* Single 32-bit signed word slot overlaid onto global table buffers. */
typedef struct MissionWordSlot {
    s32 value;
} MissionWordSlot;

STATIC_ASSERT(sizeof(MissionWordSlot) == 0x04U,
              "MissionWordSlot size mismatch");

/* Union for IEEE-754 float/s32 bit reinterpretation without pointer casts. */
typedef union MissionFloatBits {
    f32 float_val;
    s32 int_bits;
} MissionFloatBits;

/* Font descriptor entry whose leading word selects the font style code. */
typedef struct MissionFontDesc {
    s32 font_type_00; /* 0x00: font style identifier (0 = 24px, 1/5 = 12px, else 8px) */
} MissionFontDesc;

/* 2D menu panel rectangle stored on menu instances and viewports. */
typedef struct MissionPanelRect {
    s32 x;      /* 0x00: panel left coordinate */
    s32 y;      /* 0x04: panel top coordinate */
    s32 width;  /* 0x08: panel width */
    s32 height; /* 0x0C: panel height */
} MissionPanelRect;

STATIC_ASSERT(sizeof(MissionPanelRect) == 0x10U,
              "MissionPanelRect size mismatch");

/* Menu item draw layout carrying panel X/Y scale multipliers. */
typedef struct MissionPanelLayout {
    u32 reserved_00[3]; /* 0x00-0x0B: TODO: identify leading layout fields */
    f32 scale_x_0c;     /* 0x0C: horizontal draw scale multiplier */
    f32 scale_y_10;     /* 0x10: vertical draw scale multiplier */
} MissionPanelLayout;

STATIC_ASSERT(offsetof(MissionPanelLayout, scale_x_0c) == 0x0CU,
              "MissionPanelLayout scale_x_0c mismatch");
STATIC_ASSERT(offsetof(MissionPanelLayout, scale_y_10) == 0x10U,
              "MissionPanelLayout scale_y_10 mismatch");

/* Owning menu viewport exposing UI scale factors and cached panel rectangle. */
typedef struct MissionMenuViewport {
    u8 reserved_00[0x74U];           /* 0x000-0x073: TODO: viewport fields prior to UI scale */
    f32 scale_x_74;                  /* 0x074: viewport horizontal scale */
    f32 scale_y_78;                  /* 0x078: viewport vertical scale */
    u8 reserved_7c[0x2F4U];          /* 0x07C-0x36F: TODO: viewport fields prior to cached panel rect */
    MissionPanelRect panel_rect_370; /* 0x370: previous/interpolated panel bounds */
} MissionMenuViewport;

STATIC_ASSERT(offsetof(MissionMenuViewport, scale_x_74) == 0x74U,
              "MissionMenuViewport scale_x_74 mismatch");
STATIC_ASSERT(offsetof(MissionMenuViewport, scale_y_78) == 0x78U,
              "MissionMenuViewport scale_y_78 mismatch");
STATIC_ASSERT(offsetof(MissionMenuViewport, panel_rect_370) == 0x370U,
              "MissionMenuViewport panel_rect_370 mismatch");

/* Static menu item definition entry (stride 0x24) referenced by MissionMenuDesc. */
typedef struct MissionMenuItemDef {
    s16 item_type_00;      /* 0x00: item type code (type 3 allocates 0x368 extra bytes) */
    u8 reserved_02[0x22U]; /* 0x02-0x23: TODO: remaining static item definition fields */
} MissionMenuItemDef;

STATIC_ASSERT(sizeof(MissionMenuItemDef) == 0x24U,
              "MissionMenuItemDef size mismatch");

/* Static menu screen descriptor referencing item definitions. */
struct MissionMenuDesc {
    const MissionMenuItemDef *item_defs_00; /* 0x00: array of static item definitions (stride 0x24) */
    s16 item_count_04;                      /* 0x04: number of entries in item_defs_00 */
    u16 reserved_06;                        /* 0x06: alignment padding */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuDesc, item_count_04) == 0x04U,
              "MissionMenuDesc item_count_04 mismatch");
#endif

/* Text label pointer slot referenced by standard menu items at offset 0x14. */
typedef struct MissionMenuItemLabelSlot {
    void *text_ptr_00; /* 0x00: pointer to NUL-terminated label string */
} MissionMenuItemLabelSlot;

/* Single-character view exposing the ASCII byte at menu item offset 0x17. */
typedef struct MissionMenuCharItem {
    u8 reserved_00[0x17U]; /* 0x00-0x16: leading menu item fields */
    u8 glyph_char_17;      /* 0x17: single ASCII character stored in low byte of data word 0x14 */
} MissionMenuCharItem;

STATIC_ASSERT(offsetof(MissionMenuCharItem, glyph_char_17) == 0x17U,
              "MissionMenuCharItem glyph_char_17 mismatch");

/* Copied 0xAC-byte scene object descriptor stored at offset 0x04 of MissionMenuPreviewData. */
typedef struct MissionPreviewModelState {
    s32 slot_00;          /* 0x00: cleared to 0 by MissionScript_Update_0014 */
    s32 slot_04;          /* 0x04: cleared to 0 by MissionScript_Update_0014 */
    f32 range_08;         /* 0x08: set to 10240.0f by MissionScript_Update_0014 */
    u32 reserved_0c[2];   /* 0x0C-0x13: TODO: scene descriptor words */
    s32 slot_14;          /* 0x14: cleared to 0 by MissionScript_Update_0014 */
    u32 reserved_18;      /* 0x18: TODO: scene descriptor word */
    s32 slot_1c;          /* 0x1C: cleared to 0 by MissionScript_Update_0014 */
    u32 reserved_20;      /* 0x20: TODO: scene descriptor word */
    s32 slot_24;          /* 0x24: cleared to 0 by MissionScript_Update_0014 */
    u32 reserved_28[2];   /* 0x28-0x2F: TODO: scene descriptor words */
    f32 base_scale_30;    /* 0x30: float copied into preview->saved_scale_364 */
    u8 reserved_34[0x78U];/* 0x34-0xAB: TODO: remaining scene object descriptor bytes */
} MissionPreviewModelState;

STATIC_ASSERT(sizeof(MissionPreviewModelState) == 0xACU,
              "MissionPreviewModelState size mismatch");
STATIC_ASSERT(offsetof(MissionPreviewModelState, range_08) == 0x08U,
              "MissionPreviewModelState range_08 mismatch");
STATIC_ASSERT(offsetof(MissionPreviewModelState, slot_14) == 0x14U,
              "MissionPreviewModelState slot_14 mismatch");
STATIC_ASSERT(offsetof(MissionPreviewModelState, slot_1c) == 0x1CU,
              "MissionPreviewModelState slot_1c mismatch");
STATIC_ASSERT(offsetof(MissionPreviewModelState, slot_24) == 0x24U,
              "MissionPreviewModelState slot_24 mismatch");
STATIC_ASSERT(offsetof(MissionPreviewModelState, base_scale_30) == 0x30U,
              "MissionPreviewModelState base_scale_30 mismatch");

/* Extended 0x368-byte 3D preview payload allocated for type-3 menu items. */
typedef struct MissionMenuPreviewData {
    s32 model_id_00;                         /* 0x000: selected preview model filter ID */
    MissionPreviewModelState model_state_04; /* 0x004: copied 0xAC-byte scene descriptor */
    u8 render_actor_b0[0x2B0U];              /* 0x0B0: embedded preview render actor block */
    s32 active_360;                          /* 0x360: 1 when preview model loaded, 0 on failure */
    f32 saved_scale_364;                     /* 0x364: saved copy of model_state_04.base_scale_30 */
} MissionMenuPreviewData;

STATIC_ASSERT(sizeof(MissionMenuPreviewData) == 0x368U,
              "MissionMenuPreviewData size mismatch");
STATIC_ASSERT(offsetof(MissionMenuPreviewData, model_state_04) == 0x04U,
              "MissionMenuPreviewData model_state_04 mismatch");
STATIC_ASSERT(offsetof(MissionMenuPreviewData, render_actor_b0) == 0xB0U,
              "MissionMenuPreviewData render_actor_b0 mismatch");
STATIC_ASSERT(offsetof(MissionMenuPreviewData, active_360) == 0x360U,
              "MissionMenuPreviewData active_360 mismatch");
STATIC_ASSERT(offsetof(MissionMenuPreviewData, saved_scale_364) == 0x364U,
              "MissionMenuPreviewData saved_scale_364 mismatch");

/* Runtime menu item instance (stride 0x28). */
typedef struct MissionMenuItemInstance {
    s32 index_00;                       /* 0x00: item index */
    s16 item_type_04;                   /* 0x04: item type code (3 = 3D preview, 5 = formatted value) */
    u16 reserved_06;                    /* 0x06: alignment padding */
    u32 flags_08;                       /* 0x08: runtime flags */
    u16 pos_x_0c;                       /* 0x0C: X position */
    u16 pos_y_0e;                       /* 0x0E: Y position */
    u8 color_r_10;                      /* 0x10: red channel */
    u8 color_g_11;                      /* 0x11: green channel */
    u8 color_b_12;                      /* 0x12: blue channel */
    u8 color_a_13;                      /* 0x13: alpha channel */
    void *data_ptr_14;                  /* 0x14: label slot or value descriptor pointer */
    const MissionMenuItemDef *def_18;   /* 0x18: static item definition */
    s32 opacity_1c;                     /* 0x1C: runtime opacity */
    MissionMenuPreviewData *ext_data_20;/* 0x20: extended 0x368-byte preview buffer for type-3 items */
    s32 user_data_24;                   /* 0x24: per-item user parameter */
} MissionMenuItemInstance;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuItemInstance) == 0x28U,
              "MissionMenuItemInstance size mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, item_type_04) == 0x04U,
              "MissionMenuItemInstance item_type_04 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, data_ptr_14) == 0x14U,
              "MissionMenuItemInstance data_ptr_14 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, ext_data_20) == 0x20U,
              "MissionMenuItemInstance ext_data_20 mismatch");
#endif

/* Active runtime menu instance (0x1E8-byte header followed by item instances). */
struct MissionMenuInstance {
    s16 selected_index_00;           /* 0x000: currently highlighted item index */
    s16 slot_02;                     /* 0x002: TODO: initialized from desc offset 0x1A */
    s16 slot_04;                     /* 0x004: TODO: initialized from desc offset 0x1C */
    u16 reserved_06;                 /* 0x006: alignment padding */
    void *alloc_handle_08;           /* 0x008: allocation handle from Boot_Update_0012 */
    void *items_0c;                  /* 0x00C: runtime item array */
    s32 item_count_10;               /* 0x010: runtime item count */
    MissionMenuDesc *desc_14;        /* 0x014: menu screen descriptor */
    MissionMenuDesc *prev_desc_18;   /* 0x018: parent/previous menu descriptor */
    s32 player_addr_1c;              /* 0x01C: associated player/context address */
    void *ctrl_20;                   /* 0x020: controller state driving this menu */
    s32 user_data_24;                /* 0x024: screen-specific user data */
    u16 state_28;                    /* 0x028: menu lifecycle state (3/4 = closing/hidden) */
    u16 reserved_2a;                 /* 0x02A: alignment padding */
    f32 transition_timer_2c;         /* 0x02C: panel open interpolation timer (0.0..3.0) */
    u32 reserved_30[4];              /* 0x030-0x03F: TODO: fade and animation fields */
    MissionMenuViewport *viewport_40;/* 0x040: owning viewport returned by MissionScript_Stub_0032 */
    u8 reserved_44[0x194U];          /* 0x044-0x1D7: TODO: vertex buffers and list links */
    MissionPanelRect target_rect_1d8;/* 0x1D8: target menu panel bounds (x, y, width, height) */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuInstance) == 0x1E8U,
              "MissionMenuInstance size mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, desc_14) == 0x14U,
              "MissionMenuInstance desc_14 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, player_addr_1c) == 0x1CU,
              "MissionMenuInstance player_addr_1c mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, ctrl_20) == 0x20U,
              "MissionMenuInstance ctrl_20 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, user_data_24) == 0x24U,
              "MissionMenuInstance user_data_24 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, state_28) == 0x28U,
              "MissionMenuInstance state_28 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, transition_timer_2c) == 0x2CU,
              "MissionMenuInstance transition_timer_2c mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, viewport_40) == 0x40U,
              "MissionMenuInstance viewport_40 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, target_rect_1d8) == 0x1D8U,
              "MissionMenuInstance target_rect_1d8 mismatch");
#endif

/* Double-indirected cache allocation handle returned by Boot_Update_0012. */
typedef struct MissionMenuAllocHandle {
    MissionMenuInstance *menu_00; /* 0x00: pointer to allocated menu instance buffer */
} MissionMenuAllocHandle;

/* Saved parent menu entry pushed onto a MissionMenuStack navigation history. */
typedef struct MissionMenuHistoryEntry {
    MissionMenuDesc *menu_desc; /* 0x00: saved parent menu descriptor */
    s32 selected_index;         /* 0x04: saved parent item selection index */
} MissionMenuHistoryEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuHistoryEntry) == 0x08U,
              "MissionMenuHistoryEntry size mismatch");
#endif

/* Menu list manager and downward-growing navigation history stack (0x9C bytes). */
struct MissionMenuStack {
    SwarmListHeader list;                                                /* 0x00: intrusive list of active MissionMenuInstance nodes */
    s16 slot_14;                                                         /* 0x14: TODO: stack state word */
    u16 reserved_16;                                                     /* 0x16: alignment padding */
    MissionMenuHistoryEntry history_entries[MISSION_MENU_HISTORY_DEPTH]; /* 0x18: 16-slot downward-growing navigation history */
    MissionMenuHistoryEntry *history_top_98;                             /* 0x98: top entry pointer (&history_entries[16] when empty) */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuStack, history_entries) == 0x18U,
              "MissionMenuStack history_entries mismatch");
STATIC_ASSERT(offsetof(MissionMenuStack, history_top_98) == 0x98U,
              "MissionMenuStack history_top_98 mismatch");
#endif

#endif /* MISSION_MISSION_SCRIPTS_PART01_H */
