#ifndef MISSION_MISSION_SCRIPTS_PART03_H
#define MISSION_MISSION_SCRIPTS_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

#define MISSION_MENU_BASE_SIZE           0x1E8
#define MISSION_MENU_ITEM_INST_SIZE      0x28
#define MISSION_MENU_ITEM_TYPE_EXTENDED  3
#define MISSION_MENU_ITEM_TYPE_VALUE     5
#define MISSION_MENU_ITEM_EXT_BYTES      0x368
#define MISSION_MENU_ALLOC_FLAGS         0x3B
#define MISSION_MENU_ITEM_INIT_FLAGS     0x01800000U
#define MISSION_MENU_ITEM_FLAG_1000      0x00001000U
#define MISSION_MENU_ITEM_OPACITY_INIT   (-1)
#define MISSION_MENU_STATE_CLOSING       3
#define MISSION_FONT_INDEX_MASK          0x0FU

/* Tint mode and highlight color constants for 3D menu model preview rendering. */
#define MISSION_TINT_MODE_OFF            0
#define MISSION_TINT_MODE_HIGHLIGHT      3
#define MISSION_PREVIEW_TINT_CHANNEL_F   192.0f

/* Character selection bounds and unlock bitmasks checked against gMissionState_0695. */
#define MISSION_CHARACTER_COUNT          12U
#define MISSION_CHARACTER_MAX_INDEX      11
#define MISSION_CHARACTER_BASE_LIMIT     4
#define MISSION_WORLD_MODE_UNLOCKED      1U
#define MISSION_CHAR_SLOT_3              3
#define MISSION_CHAR_SLOT_6              6
#define MISSION_CHAR_SLOT_7              7
#define MISSION_CHAR_SLOT_8              8
#define MISSION_CHAR_SLOT_9              9
#define MISSION_UNLOCK_FLAG_SLOT_3       0x00000800
#define MISSION_UNLOCK_FLAG_SLOT_6       0x00001000
#define MISSION_UNLOCK_FLAG_SLOT_7       0x00002000
#define MISSION_UNLOCK_FLAG_SLOT_8       0x00004000
#define MISSION_UNLOCK_FLAG_SLOT_9       0x00008000

/* Scalar storage types dispatched by MissionScript_Calc_0039 and MissionScript_Calc_0040. */
#define MISSION_VALUE_TYPE_F32           0U
#define MISSION_VALUE_TYPE_S32_1         1U /* TODO: distinguish integer kind 1 from kinds 2 and 5 */
#define MISSION_VALUE_TYPE_S32_2         2U /* TODO: distinguish integer kind 2 from kinds 1 and 5 */
#define MISSION_VALUE_TYPE_S8            3U
#define MISSION_VALUE_TYPE_S16           4U
#define MISSION_VALUE_TYPE_S32_5         5U /* TODO: distinguish integer kind 5 from kinds 1 and 2 */
#define MISSION_VALUE_TYPE_U8            6U
#define MISSION_VALUE_TYPE_U16           7U
#define MISSION_VALUE_TYPE_U32           8U

typedef struct MissionMenuDesc MissionMenuDesc;
typedef struct MissionMenuInstance MissionMenuInstance;
typedef struct MissionMenuItemDef MissionMenuItemDef;
typedef struct MissionMenuItemInstance MissionMenuItemInstance;
typedef struct MissionMenuStack MissionMenuStack;

typedef void (*MissionMenuCallbackFn)(MissionMenuInstance *menu, MissionMenuStack *menu_stack);
typedef s32 (*MissionMenuItemActionFn)(
    MissionMenuItemInstance *item,
    MissionMenuInstance *menu,
    s32 menu_stack_addr,
    s32 action_param);
typedef void *(*MissionMenuValuePtrFn)(MissionMenuItemInstance *item);

/* Single 32-bit signed word slot overlaid onto global table buffers. */
typedef struct MissionWordSlot {
    s32 value;
} MissionWordSlot;

STATIC_ASSERT(sizeof(MissionWordSlot) == 0x04U,
              "MissionWordSlot size mismatch");

/* Union covering all scalar value types read/written by menu value items. */
typedef union MissionTypedValue {
    f32 f32_val;
    s8 s8_val;
    s16 s16_val;
    s32 s32_val;
    u8 u8_val;
    u16 u16_val;
    u32 u32_val;
} MissionTypedValue;

/* Font descriptor entry (stride 0x14) stored in kAiTable_0021. */
typedef struct MissionFontDesc {
    s32 font_type_00;      /* 0x00: font style identifier */
    u32 reserved_04[4];    /* 0x04-0x13: TODO: identify remaining font descriptor words */
} MissionFontDesc;

STATIC_ASSERT(sizeof(MissionFontDesc) == 0x14U,
              "MissionFontDesc size mismatch");

/* Per-frame 6-word N64 Lights1 lighting slot stored inline on renderable actors at 0x120. */
typedef struct MissionLightSlot {
    u32 words[6]; /* 0x00-0x17: ambient RGB, diffuse RGB, and light direction */
} MissionLightSlot;

STATIC_ASSERT(sizeof(MissionLightSlot) == 0x18U,
              "MissionLightSlot size mismatch");

/* Global tint and fade override block overlaid at kBootTable_0018. */
typedef struct MissionTintConfig {
    s32 mode_00;    /* 0x00: tint mode (0 = off, 3 = highlight tint) */
    f32 color_r_04; /* 0x04: tint red channel */
    f32 color_g_08; /* 0x08: tint green channel */
    f32 color_b_0c; /* 0x0C: tint blue channel */
    f32 alpha_10;   /* 0x10: tint blend intensity */
    f32 scale_14;   /* 0x14: secondary tint scale */
} MissionTintConfig;

STATIC_ASSERT(offsetof(MissionTintConfig, color_r_04) == 0x04U,
              "MissionTintConfig color_r_04 mismatch");
STATIC_ASSERT(offsetof(MissionTintConfig, color_g_08) == 0x08U,
              "MissionTintConfig color_g_08 mismatch");
STATIC_ASSERT(offsetof(MissionTintConfig, color_b_0c) == 0x0CU,
              "MissionTintConfig color_b_0c mismatch");
STATIC_ASSERT(offsetof(MissionTintConfig, alpha_10) == 0x10U,
              "MissionTintConfig alpha_10 mismatch");
STATIC_ASSERT(offsetof(MissionTintConfig, scale_14) == 0x14U,
              "MissionTintConfig scale_14 mismatch");

/* Renderable actor view exposing double-buffered lighting slots at 0x120. */
typedef struct MissionRenderActor {
    u8 reserved_00[0x120U];          /* 0x00-0x11F: TODO: actor transform and header fields */
    MissionLightSlot frame_lights[2]; /* 0x120: per-frame lighting slots (stride 0x18) */
} MissionRenderActor;

STATIC_ASSERT(offsetof(MissionRenderActor, frame_lights) == 0x120U,
              "MissionRenderActor frame_lights mismatch");

/* Controller latched button fields cleared when dismissing a menu instance. */
typedef struct MissionMenuController {
    u8 reserved_00[0xACU];          /* 0x00-0xAB: TODO: controller state prior to latched masks */
    u32 latched_buttons_held;       /* 0xAC: latched held button mask */
    u32 latched_buttons_pressed;    /* 0xB0: latched pressed button mask */
    u32 latched_buttons_released;   /* 0xB4: latched released button mask */
    u32 latched_buttons_double_tap; /* 0xB8: latched double-tap button mask */
} MissionMenuController;

STATIC_ASSERT(offsetof(MissionMenuController, latched_buttons_held) == 0xACU,
              "MissionMenuController latched_buttons_held mismatch");
STATIC_ASSERT(offsetof(MissionMenuController, latched_buttons_pressed) == 0xB0U,
              "MissionMenuController latched_buttons_pressed mismatch");
STATIC_ASSERT(offsetof(MissionMenuController, latched_buttons_double_tap) == 0xB8U,
              "MissionMenuController latched_buttons_double_tap mismatch");

/* Text label pointer slot referenced by standard menu items at offset 0x14. */
typedef struct MissionMenuItemLabelSlot {
    void *text_ptr_00; /* 0x00: pointer to NUL-terminated label string */
} MissionMenuItemLabelSlot;

/* Numeric/option value descriptor referenced by value menu items at offset 0x14. */
typedef struct MissionMenuItemValueDesc {
    void *label_ptr_00;                     /* 0x00: optional label prefix string */
    u32 value_type_04;                      /* 0x04: scalar storage type code (0..8) */
    u32 reserved_08[4];                     /* 0x08-0x17: TODO: identify range/step fields */
    MissionMenuValuePtrFn get_value_ptr_18; /* 0x18: callback returning pointer to backing value */
} MissionMenuItemValueDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuItemValueDesc, value_type_04) == 0x04U,
              "MissionMenuItemValueDesc value_type_04 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemValueDesc, get_value_ptr_18) == 0x18U,
              "MissionMenuItemValueDesc get_value_ptr_18 mismatch");
#endif

/* Extended per-item buffer (0x368 bytes) allocated for menu item type 3. */
typedef struct MissionMenuItemExtData {
    u8 reserved_00[0x360U]; /* 0x000-0x35F: TODO: identify extended menu item payload */
    s32 initialized_360;    /* 0x360: set to 1 by MissionScript_Get_0036 / MissionScript_Get_0037 */
    u32 reserved_364;       /* 0x364: trailing alignment word */
} MissionMenuItemExtData;

STATIC_ASSERT(sizeof(MissionMenuItemExtData) == 0x368U,
              "MissionMenuItemExtData size mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemExtData, initialized_360) == 0x360U,
              "MissionMenuItemExtData initialized_360 mismatch");

/* Static menu item definition entry (stride 0x24) referenced by MissionMenuDesc. */
struct MissionMenuItemDef {
    s16 item_type_00;                   /* 0x00: item type code (3 = extended, 5 = formatted value) */
    u16 reserved_02;                    /* 0x02: alignment padding */
    u32 flags_04;                       /* 0x04: base item flags (bit 0x1000 marks action callback) */
    u16 pos_x_08;                       /* 0x08: initial X position */
    u16 pos_y_0a;                       /* 0x0A: initial Y position */
    u8 color_r_0c;                      /* 0x0C: initial red color component */
    u8 color_g_0d;                      /* 0x0D: initial green color component */
    u8 color_b_0e;                      /* 0x0E: initial blue color component */
    u8 color_a_0f;                      /* 0x0F: initial alpha color component */
    void *data_ptr_10;                  /* 0x10: label slot or value descriptor pointer */
    u32 reserved_14;                    /* 0x14: TODO: identify definition word at 0x14 */
    u32 reserved_18;                    /* 0x18: TODO: identify definition word at 0x18 */
    MissionMenuItemActionFn on_action_1c; /* 0x1C: optional action/cancel callback */
    u32 reserved_20;                    /* 0x20: TODO: identify definition word at 0x20 */
};

STATIC_ASSERT(offsetof(MissionMenuItemDef, flags_04) == 0x04U,
              "MissionMenuItemDef flags_04 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemDef, pos_x_08) == 0x08U,
              "MissionMenuItemDef pos_x_08 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemDef, pos_y_0a) == 0x0AU,
              "MissionMenuItemDef pos_y_0a mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemDef, color_a_0f) == 0x0FU,
              "MissionMenuItemDef color_a_0f mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuItemDef) == 0x24U,
              "MissionMenuItemDef size mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemDef, data_ptr_10) == 0x10U,
              "MissionMenuItemDef data_ptr_10 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemDef, on_action_1c) == 0x1CU,
              "MissionMenuItemDef on_action_1c mismatch");
#endif

/* Runtime menu item instance (stride 0x28) initialized by MissionScript_Get_0037. */
struct MissionMenuItemInstance {
    s32 index_00;                        /* 0x00: item index or slot identifier */
    s16 item_type_04;                    /* 0x04: item type copied from definition */
    u16 reserved_06;                     /* 0x06: alignment padding */
    u32 flags_08;                        /* 0x08: runtime flags (low 4 bits = font index) */
    u16 pos_x_0c;                        /* 0x0C: X position */
    u16 pos_y_0e;                        /* 0x0E: Y position */
    u8 color_r_10;                       /* 0x10: red color component */
    u8 color_g_11;                       /* 0x11: green color component */
    u8 color_b_12;                       /* 0x12: blue color component */
    u8 color_a_13;                       /* 0x13: alpha color component */
    void *data_ptr_14;                   /* 0x14: label slot or value descriptor pointer */
    const MissionMenuItemDef *def_18;    /* 0x18: source static item definition */
    s32 opacity_1c;                      /* 0x1C: runtime opacity (-1 on init) */
    MissionMenuItemExtData *ext_data_20; /* 0x20: extended 0x368-byte buffer for type-3 items */
    s32 user_data_24;                    /* 0x24: per-item user parameter */
};

STATIC_ASSERT(offsetof(MissionMenuItemInstance, item_type_04) == 0x04U,
              "MissionMenuItemInstance item_type_04 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, flags_08) == 0x08U,
              "MissionMenuItemInstance flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, pos_x_0c) == 0x0CU,
              "MissionMenuItemInstance pos_x_0c mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, color_a_13) == 0x13U,
              "MissionMenuItemInstance color_a_13 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuItemInstance) == 0x28U,
              "MissionMenuItemInstance size mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, data_ptr_14) == 0x14U,
              "MissionMenuItemInstance data_ptr_14 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, def_18) == 0x18U,
              "MissionMenuItemInstance def_18 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, opacity_1c) == 0x1CU,
              "MissionMenuItemInstance opacity_1c mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, ext_data_20) == 0x20U,
              "MissionMenuItemInstance ext_data_20 mismatch");
STATIC_ASSERT(offsetof(MissionMenuItemInstance, user_data_24) == 0x24U,
              "MissionMenuItemInstance user_data_24 mismatch");
#endif

/* Static menu screen descriptor referencing item definitions and lifecycle callbacks. */
struct MissionMenuDesc {
    const MissionMenuItemDef *item_defs_00; /* 0x00: array of static item definitions (stride 0x24) */
    s16 item_count_04;                      /* 0x04: number of entries in item_defs_00 */
    u16 reserved_06;                        /* 0x06: alignment padding */
    u32 slot_08;                            /* 0x08: TODO: identify descriptor word at 0x08 */
    MissionMenuCallbackFn on_close_0c;      /* 0x0C: optional cleanup callback run when menu closes */
    MissionMenuCallbackFn on_render_10;     /* 0x10: render callback */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuDesc, item_count_04) == 0x04U,
              "MissionMenuDesc item_count_04 mismatch");
STATIC_ASSERT(offsetof(MissionMenuDesc, on_close_0c) == 0x0CU,
              "MissionMenuDesc on_close_0c mismatch");
#endif

/* Active runtime menu instance allocated by MissionScript_Update_0045. */
struct MissionMenuInstance {
    s16 selected_index_00;          /* 0x00: currently highlighted menu item index */
    s16 slot_02;                    /* 0x02: TODO: initialized from desc */
    s16 slot_04;                    /* 0x04: TODO: initialized from desc */
    u16 reserved_06;                /* 0x06: alignment padding */
    void *alloc_handle_08;          /* 0x08: Boot_Update_0012 handle freed via Boot_Update_0016 */
    MissionMenuItemInstance *items_0c; /* 0x0C: runtime item instance array */
    s32 item_count_10;              /* 0x10: runtime item count */
    MissionMenuDesc *desc_14;       /* 0x14: menu screen descriptor */
    MissionMenuDesc *prev_desc_18;  /* 0x18: parent/previous menu descriptor */
    s32 player_addr_1c;             /* 0x1C: associated player/context address */
    MissionMenuController *ctrl_20; /* 0x20: controller state driving this menu */
    s32 user_data_24;               /* 0x24: screen-specific user data */
    s16 state_28;                   /* 0x28: menu lifecycle state (3 = closing) */
    u16 reserved_2a;                /* 0x2A: alignment padding */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuInstance, alloc_handle_08) == 0x08U,
              "MissionMenuInstance alloc_handle_08 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, items_0c) == 0x0CU,
              "MissionMenuInstance items_0c mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, item_count_10) == 0x10U,
              "MissionMenuInstance item_count_10 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, desc_14) == 0x14U,
              "MissionMenuInstance desc_14 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, ctrl_20) == 0x20U,
              "MissionMenuInstance ctrl_20 mismatch");
STATIC_ASSERT(offsetof(MissionMenuInstance, state_28) == 0x28U,
              "MissionMenuInstance state_28 mismatch");
#endif

/* Double-indirected cache allocation handle returned by Boot_Update_0012. */
typedef struct MissionMenuAllocHandle {
    MissionMenuInstance *menu_00; /* 0x00: pointer to allocated menu instance buffer */
} MissionMenuAllocHandle;

/* Menu list manager whose intrusive SwarmListHeader sits at offset 0x00. */
struct MissionMenuStack {
    SwarmListHeader list; /* 0x00: intrusive list of active MissionMenuInstance nodes */
};

#endif /* MISSION_MISSION_SCRIPTS_PART03_H */
