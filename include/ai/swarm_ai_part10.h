#ifndef AI_SWARM_AI_PART10_H
#define AI_SWARM_AI_PART10_H

#include "common.h"
#include "types/swarm_structs.h"

/* Runtime menu item types (SwarmPart10MenuItem.item_type_04). */
#define SWARM_MENU_ITEM_TYPE_TEXT           0
#define SWARM_MENU_ITEM_TYPE_SPRITE         1
#define SWARM_MENU_ITEM_TYPE_SLIDER         2
#define SWARM_MENU_ITEM_TYPE_MODEL          3

/* Menu render pipeline mode IDs cached in kAiTable_0019. */
#define SWARM_MENU_RENDER_MODE_FONT_0       0
#define SWARM_MENU_RENDER_MODE_FONT_1       1
#define SWARM_MENU_RENDER_MODE_FONT_2       2
#define SWARM_MENU_RENDER_MODE_SPRITE       3
#define SWARM_MENU_RENDER_MODE_MODEL        4
#define SWARM_MENU_RENDER_MODE_VALUE_FONT   5

/* Runtime menu item flags (SwarmPart10MenuItem.flags_08). */
#define SWARM_MENU_FONT_STYLE_MASK          0x0000000FU
#define SWARM_MENU_ITEM_FLAG_OPAQUE_SPRITE  0x00000020U
#define SWARM_MENU_ITEM_FLAG_ALIGN_CENTER   0x00000040U
#define SWARM_MENU_ITEM_FLAG_CUSTOM_ALPHA   0x00000400U
#define SWARM_MENU_ITEM_FLAG_DEFAULT_FOCUS  0x00000800U
#define SWARM_MENU_ITEM_FLAG_FOCUSABLE      0x01800000U
#define SWARM_MENU_ITEM_FLAG_ENABLED        0x01000000U
#define SWARM_MENU_ITEM_FLAG_MODEL_INIT     0x02000000U
#define SWARM_MENU_ITEM_FLAG_INIT_CALLBACK  0x04000000U
#define SWARM_MENU_ITEM_FLAG_WORLD_FULLSCR  0x40000000U
#define SWARM_MENU_ITEM_FLAG_RAM4M_FULLSCR  0x80000000U

/* Display mode and memory checks for fullscreen sprite fallback. */
#define SWARM_MENU_WORLD_MODE_FULLSCREEN    0x0C
#define SWARM_MENU_FREEZE_FLAG_COOP         1U
#define SWARM_MENU_BASE_RAM_BYTES           0x00400000

/* Color, highlight tint, and alpha constants. */
#define SWARM_MENU_COLOR_MAX                0xFF
#define SWARM_MENU_COLOR_LIMIT              0x100
#define SWARM_MENU_ALPHA_MAX_F              255.0f
#define SWARM_MENU_BRIGHTNESS_ENABLED_F     1.0f
#define SWARM_MENU_BRIGHTNESS_DISABLED_F    0.5f
#define SWARM_MENU_HILITE_ADD               50
#define SWARM_MENU_HILITE_TOP_B_SUB         100
#define SWARM_MENU_HILITE_BOT_B_SUB         150
#define SWARM_MENU_FALLBACK_ALPHA_DIM       0x80U
#define SWARM_MENU_FALLBACK_ALPHA_MED       0xC0U
#define SWARM_MENU_FALLBACK_ALPHA_FULL      0xFFU

/* Reference viewport inverse dimensions (1/320 and 1/240). */
#define SWARM_MENU_INV_REF_WIDTH_F          0.0031250000465661287f
#define SWARM_MENU_INV_REF_HEIGHT_F         0.004166666883975267f

/* 3D preview model constants. */
#define SWARM_PREVIEW_LOD_DIST_F            10240.0f
#define SWARM_PREVIEW_HEIGHT_BIAS_D         0.8
#define SWARM_PREVIEW_PI_F                  3.1415929794311523f
#define SWARM_PREVIEW_DEG_TO_RAD_F          0.01745329424738884f
#define SWARM_PREVIEW_PULSE_STEP_DEG        10U
#define SWARM_PREVIEW_PULSE_SCALE_D         50.0
#define SWARM_PREVIEW_PULSE_OFFSET_D        1.0
#define SWARM_PREVIEW_SPECIAL_OBJECT_ID     0x0B
#define SWARM_PREVIEW_SELECT_PROGRESS_MAX   100
#define SWARM_PREVIEW_ANIM_SELECT_IN        0x7DA
#define SWARM_PREVIEW_ANIM_SELECT_OUT       0x7DF
#define SWARM_PREVIEW_ANIM_IDLE_A           1
#define SWARM_PREVIEW_ANIM_IDLE_B           2
#define SWARM_PREVIEW_IDLE_CYCLE_FRAMES     150
#define SWARM_PREVIEW_IDLE_ALT_WINDOW       30
#define SWARM_PREVIEW_ACTOR_FLAG_MIN        0x3E8
#define SWARM_PREVIEW_ACTOR_FLAG_MAX        0x3EA
#define SWARM_PREVIEW_MESH_FLAG_HIGHLIGHT   0x00800000U

/* Menu slot bank dimensions in SwarmPart10MenuInstance. */
#define SWARM_MENU_SLOT_BANK_COUNT          2
#define SWARM_MENU_SLOTS_PER_BANK           8
#define SWARM_MENU_SLOT_DEFAULT_ATTR_F      0xFFU

/* Slider value denominator for 0..255 scaling. */
#define SWARM_MENU_SLIDER_RANGE_DIV         256

/* N64 F3DEX2 / RDP display list command words. */
#define SWARM_GFX_MTX_PROJECTION_LOAD       0xDA380007U
#define SWARM_GFX_RDP_PIPESYNC              0xE7000000U
#define SWARM_GFX_SETOTHERMODE_H_PERSP      0xE3000A01U
#define SWARM_GFX_SETOTHERMODE_H_FILTER     0xE3000C00U
#define SWARM_GFX_SETOTHERMODE_H_CONVERT    0xE3001201U
#define SWARM_GFX_SETENVCOLOR               0xFB000000U
#define SWARM_GFX_TEXTPERSP_PERSP           0x00100000U
#define SWARM_GFX_TEXTFILT_BILERP           0x00080000U
#define SWARM_GFX_TEXTCONV_FILT             0x00002000U
#define SWARM_GFX_RGBA_WHITE_RGB_MASK       0xFFFFFF00U

typedef struct SwarmPart10MenuDesc SwarmPart10MenuDesc;
typedef struct SwarmPart10MenuInstance SwarmPart10MenuInstance;
typedef struct SwarmPart10MenuItem SwarmPart10MenuItem;
typedef struct SwarmPart10MenuItemDef SwarmPart10MenuItemDef;

typedef void (*SwarmPart10MeshCallbackFn)(void *actor_raw, void *pose_raw, void *event_desc_raw);
typedef void (*SwarmPart10MenuInitFn)(SwarmPart10MenuInstance *menu, s32 viewport_id);
typedef void (*SwarmPart10ItemInitFn)(
    SwarmPart10MenuItem *item,
    SwarmPart10MenuInstance *menu,
    s32 viewport_id);

/* Single 32-bit signed word slot overlaid on global byte arrays. */
typedef struct SwarmPart10S32Slot {
    s32 value;
} SwarmPart10S32Slot;

STATIC_ASSERT(sizeof(SwarmPart10S32Slot) == 0x04U,
              "SwarmPart10S32Slot size mismatch");

/* Single 32-bit unsigned word slot overlaid on global byte arrays. */
typedef struct SwarmPart10U32Slot {
    u32 value;
} SwarmPart10U32Slot;

STATIC_ASSERT(sizeof(SwarmPart10U32Slot) == 0x04U,
              "SwarmPart10U32Slot size mismatch");

/* Single pointer slot overlaid on global byte arrays. */
typedef struct SwarmPart10PtrSlot {
    void *ptr;
} SwarmPart10PtrSlot;

/* Frame timing block overlaid on kCameraTable_0008. */
typedef struct SwarmPart10FrameTiming {
    u32 slot_00;       /* 0x00: TODO: verify leading camera timing word */
    f32 delta_time_04; /* 0x04: per-frame delta time in seconds */
} SwarmPart10FrameTiming;

STATIC_ASSERT(offsetof(SwarmPart10FrameTiming, delta_time_04) == 0x04U,
              "SwarmPart10FrameTiming delta_time_04 mismatch");

/* Text drop-shadow offset pair overlaid on gAudioState_0021. */
typedef struct SwarmPart10ShadowOffset {
    s32 offset_x_00; /* 0x00: horizontal text shadow offset */
    s32 offset_y_04; /* 0x04: vertical text shadow offset */
} SwarmPart10ShadowOffset;

STATIC_ASSERT(sizeof(SwarmPart10ShadowOffset) == 0x08U,
              "SwarmPart10ShadowOffset size mismatch");

/* 64-bit N64 display list command packet. */
typedef struct SwarmPart10Gfx {
    u32 w0;
    u32 w1;
} SwarmPart10Gfx;

STATIC_ASSERT(sizeof(SwarmPart10Gfx) == 0x08U,
              "SwarmPart10Gfx size mismatch");

/* 64-byte N64 RSP matrix slot. */
typedef struct SwarmPart10Mtx64 {
    u32 words[16];
} SwarmPart10Mtx64;

STATIC_ASSERT(sizeof(SwarmPart10Mtx64) == 0x40U,
              "SwarmPart10Mtx64 size mismatch");

/* Font style entry (0x14-byte stride) in kAiTable_0021. */
typedef struct SwarmPart10FontStyle {
    s32 font_id_00;  /* 0x00: font render mode index */
    f32 scale_x_04;  /* 0x04: horizontal font scale */
    f32 scale_y_08;  /* 0x08: vertical font scale */
    u8 shadow_0c;    /* 0x0C: drop-shadow enable/offset byte */
    u8 top_r_0d;     /* 0x0D: top gradient red channel */
    u8 top_g_0e;     /* 0x0E: top gradient green channel */
    u8 top_b_0f;     /* 0x0F: top gradient blue channel */
    u8 bot_r_10;     /* 0x10: bottom gradient red channel */
    u8 bot_g_11;     /* 0x11: bottom gradient green channel */
    u8 bot_b_12;     /* 0x12: bottom gradient blue channel */
    u8 reserved_13;  /* 0x13: alignment padding */
} SwarmPart10FontStyle;

STATIC_ASSERT(sizeof(SwarmPart10FontStyle) == 0x14U,
              "SwarmPart10FontStyle size mismatch");
STATIC_ASSERT(offsetof(SwarmPart10FontStyle, shadow_0c) == 0x0CU,
              "SwarmPart10FontStyle shadow_0c mismatch");
STATIC_ASSERT(offsetof(SwarmPart10FontStyle, bot_b_12) == 0x12U,
              "SwarmPart10FontStyle bot_b_12 mismatch");

/* 0x18-byte strided u16 entry in kAiTable_0022..0024. */
typedef struct SwarmPart10StridedU16Entry {
    u16 value;
    u8 reserved_02[0x16U];
} SwarmPart10StridedU16Entry;

STATIC_ASSERT(sizeof(SwarmPart10StridedU16Entry) == 0x18U,
              "SwarmPart10StridedU16Entry size mismatch");

/* 0x18-byte strided u8 entry in kAiTable_0025..0027. */
typedef struct SwarmPart10StridedU8Entry {
    u8 value;
    u8 reserved_01[0x17U];
} SwarmPart10StridedU8Entry;

STATIC_ASSERT(sizeof(SwarmPart10StridedU8Entry) == 0x18U,
              "SwarmPart10StridedU8Entry size mismatch");

/* Per-slot bank entry (0x10 bytes) inside SwarmPart10MenuInstance. */
typedef struct SwarmPart10MenuSlot {
    u16 word_00;     /* 0x00: TODO: initialized from kAiTable_0022 */
    u16 word_02;     /* 0x02: TODO: initialized from kAiTable_0023 */
    u16 word_04;     /* 0x04: TODO: initialized from kAiTable_0024 */
    u16 reserved_06; /* 0x06: alignment padding */
    u16 state_08;    /* 0x08: TODO: cleared during menu init */
    u16 state_0a;    /* 0x0A: TODO: cleared during menu init */
    u8 byte_0c;      /* 0x0C: TODO: initialized from kAiTable_0025 */
    u8 byte_0d;      /* 0x0D: TODO: initialized from kAiTable_0026 */
    u8 byte_0e;      /* 0x0E: TODO: initialized from kAiTable_0027 */
    u8 byte_0f;      /* 0x0F: TODO: initialized to 0xFF sentinel */
} SwarmPart10MenuSlot;

STATIC_ASSERT(sizeof(SwarmPart10MenuSlot) == 0x10U,
              "SwarmPart10MenuSlot size mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MenuSlot, state_08) == 0x08U,
              "SwarmPart10MenuSlot state_08 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MenuSlot, byte_0c) == 0x0CU,
              "SwarmPart10MenuSlot byte_0c mismatch");

/* Viewport and camera geometry returned by MissionScript_Stub_0032. */
typedef struct SwarmPart10Viewport {
    u8 reserved_00[0x28U];          /* 0x000-0x027: TODO: preceding camera fields */
    f32 yaw_28;                     /* 0x028: camera heading angle in radians */
    u8 reserved_2c[0x48U];          /* 0x02C-0x073: TODO: intermediate camera fields */
    f32 aspect_scale_x_74;          /* 0x074: horizontal preview scale factor */
    f32 aspect_scale_y_78;          /* 0x078: vertical preview scale factor */
    u8 reserved_7c[0xD4U];          /* 0x07C-0x14F: TODO: intermediate viewport fields */
    Matrix4f camera_mtx_150;        /* 0x150: viewport camera transform matrix */
    u8 reserved_190[0xFCU];         /* 0x190-0x28B: TODO: intermediate viewport fields */
    f32 width_28c;                  /* 0x28C: viewport width in pixels */
    f32 height_290;                 /* 0x290: viewport height in pixels */
    f32 origin_x_294;               /* 0x294: viewport left origin X in pixels */
    f32 origin_y_298;               /* 0x298: viewport top origin Y in pixels */
    u8 reserved_29c[0xE4U];         /* 0x29C-0x37F: TODO: intermediate viewport fields */
    SwarmPart10Mtx64 proj_mtx_380[2]; /* 0x380: double-buffered RSP projection matrices */
} SwarmPart10Viewport;

STATIC_ASSERT(offsetof(SwarmPart10Viewport, yaw_28) == 0x28U,
              "SwarmPart10Viewport yaw_28 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10Viewport, aspect_scale_x_74) == 0x74U,
              "SwarmPart10Viewport aspect_scale_x_74 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10Viewport, camera_mtx_150) == 0x150U,
              "SwarmPart10Viewport camera_mtx_150 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10Viewport, width_28c) == 0x28CU,
              "SwarmPart10Viewport width_28c mismatch");
STATIC_ASSERT(offsetof(SwarmPart10Viewport, origin_y_298) == 0x298U,
              "SwarmPart10Viewport origin_y_298 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10Viewport, proj_mtx_380) == 0x380U,
              "SwarmPart10Viewport proj_mtx_380 mismatch");

/* Axis-aligned 2D integer bounding rectangle. */
typedef struct SwarmPart10Rect {
    s32 min_x; /* 0x00: left bound */
    s32 max_x; /* 0x04: right bound */
    s32 min_y; /* 0x08: top bound */
    s32 max_y; /* 0x0C: bottom bound */
} SwarmPart10Rect;

STATIC_ASSERT(sizeof(SwarmPart10Rect) == 0x10U,
              "SwarmPart10Rect size mismatch");

/* Measured menu or item layout box (0x24 bytes). */
typedef struct SwarmPart10BoxMetrics {
    s32 item_index;         /* 0x00: item index currently being measured or drawn */
    s32 width;              /* 0x04: unscaled content width */
    s32 height;             /* 0x08: unscaled content height */
    f32 scale_x;            /* 0x0C: horizontal scale factor */
    f32 scale_y;            /* 0x10: vertical scale factor */
    SwarmPart10Rect bounds; /* 0x14: screen-space bounding rectangle */
} SwarmPart10BoxMetrics;

STATIC_ASSERT(sizeof(SwarmPart10BoxMetrics) == 0x24U,
              "SwarmPart10BoxMetrics size mismatch");
STATIC_ASSERT(offsetof(SwarmPart10BoxMetrics, bounds) == 0x14U,
              "SwarmPart10BoxMetrics bounds mismatch");

/* Label payload header referenced by text and slider menu items. */
typedef struct SwarmPart10TextData {
    void *text_00; /* 0x00: pointer to NUL-terminated label string */
} SwarmPart10TextData;

/* Configuration payload for a 3D model preview menu item (item->data_14). */
typedef struct SwarmPart10PreviewConfig {
    s32 mesh_type_00;    /* 0x00: mesh archetype passed to RenderMesh_Update_0020 */
    s32 object_id_04;    /* 0x04: scene registry object ID */
    s32 variant_id_08;   /* 0x08: scene registry variant/filter ID */
    Vec3f offset_0c;     /* 0x0C: camera-relative model placement offset */
    Vec3f scale_18;      /* 0x18: base 3D scale factors */
    u32 reserved_24[2];  /* 0x24-0x2B: width/height layout words used by sizing */
    f32 spin_speed_2c;   /* 0x2C: yaw rotation speed in radians/second */
} SwarmPart10PreviewConfig;

STATIC_ASSERT(offsetof(SwarmPart10PreviewConfig, offset_0c) == 0x0CU,
              "SwarmPart10PreviewConfig offset_0c mismatch");
STATIC_ASSERT(offsetof(SwarmPart10PreviewConfig, scale_18) == 0x18U,
              "SwarmPart10PreviewConfig scale_18 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10PreviewConfig, spin_speed_2c) == 0x2CU,
              "SwarmPart10PreviewConfig spin_speed_2c mismatch");

/* Copied object descriptor block (0xAC bytes) embedded at SwarmPart10PreviewData+0x04. */
typedef struct SwarmPart10ModelDesc {
    u32 slot_00;          /* 0x00: cleared after copying from scene registry */
    u32 slot_04;          /* 0x04: cleared after copying from scene registry */
    f32 lod_dist_08;      /* 0x08: LOD distance override (set to 10240.0f) */
    u32 reserved_0c[2];   /* 0x0C-0x13: TODO: copied model descriptor fields */
    u32 slot_14;          /* 0x14: cleared after copying from scene registry */
    u32 reserved_18;      /* 0x18: TODO: copied model descriptor word */
    u32 slot_1c;          /* 0x1C: cleared after copying from scene registry */
    u32 reserved_20;      /* 0x20: TODO: copied model descriptor word */
    u32 slot_24;          /* 0x24: cleared after copying from scene registry */
    u32 reserved_28[2];   /* 0x28-0x2F: TODO: copied model descriptor fields */
    f32 height_30;        /* 0x30: model height used to vertically center preview */
    u8 reserved_34[0x78U]; /* 0x34-0xAB: remaining copied model descriptor bytes */
} SwarmPart10ModelDesc;

STATIC_ASSERT(sizeof(SwarmPart10ModelDesc) == 0xACU,
              "SwarmPart10ModelDesc size mismatch");
STATIC_ASSERT(offsetof(SwarmPart10ModelDesc, lod_dist_08) == 0x08U,
              "SwarmPart10ModelDesc lod_dist_08 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10ModelDesc, height_30) == 0x30U,
              "SwarmPart10ModelDesc height_30 mismatch");

/* Minimal mesh descriptor accessed via mesh_inst->desc_14. */
typedef struct SwarmPart10MeshDesc {
    u8 reserved_00[0x0CU]; /* 0x00-0x0B: TODO: preceding mesh descriptor fields */
    s16 table_index_0c;    /* 0x0C: index into kActorTable_0009 */
} SwarmPart10MeshDesc;

STATIC_ASSERT(offsetof(SwarmPart10MeshDesc, table_index_0c) == 0x0CU,
              "SwarmPart10MeshDesc table_index_0c mismatch");

/* Embedded 3D preview mesh instance (0x2B0 bytes on 32-bit targets). */
typedef struct SwarmPart10MeshInstance {
    u32 reserved_00;                      /* 0x000: TODO: mesh header word */
    Vec3f pos_04;                         /* 0x004: current world position */
    u32 reserved_10;                      /* 0x010: TODO: intermediate word */
    const SwarmPart10MeshDesc *desc_14;   /* 0x014: active mesh descriptor */
    u8 reserved_18[0x28U];                /* 0x018-0x03F: TODO: mesh instance fields */
    Vec3f scale_40;                       /* 0x040: world render scale */
    u8 reserved_4c[0x10U];                /* 0x04C-0x05B: TODO: orientation/bounds fields */
    f32 yaw_5c;                           /* 0x05C: yaw rotation angle in radians */
    u8 reserved_60[0x12CU];               /* 0x060-0x18B: TODO: animation/skeleton fields */
    u32 flags_18c;                        /* 0x18C: mesh render flags */
    u8 reserved_190[0x14U];               /* 0x190-0x1A3: TODO: intermediate fields */
    Vec3f prev_pos_1a4;                   /* 0x1A4: previous/reference world position */
    u8 reserved_1b0[0xA4U];               /* 0x1B0-0x253: TODO: intermediate fields */
    SwarmPart10MeshCallbackFn callback_254; /* 0x254: custom draw callback */
    u8 reserved_258[0x58U];               /* 0x258-0x2AF: TODO: trailing mesh fields */
} SwarmPart10MeshInstance;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(SwarmPart10MeshInstance) == 0x2B0U,
              "SwarmPart10MeshInstance size mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MeshInstance, desc_14) == 0x14U,
              "SwarmPart10MeshInstance desc_14 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MeshInstance, scale_40) == 0x40U,
              "SwarmPart10MeshInstance scale_40 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MeshInstance, yaw_5c) == 0x5CU,
              "SwarmPart10MeshInstance yaw_5c mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MeshInstance, flags_18c) == 0x18CU,
              "SwarmPart10MeshInstance flags_18c mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MeshInstance, prev_pos_1a4) == 0x1A4U,
              "SwarmPart10MeshInstance prev_pos_1a4 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MeshInstance, callback_254) == 0x254U,
              "SwarmPart10MeshInstance callback_254 mismatch");
#endif

/* Extended 3D model preview buffer (0x368 bytes on 32-bit targets). */
typedef struct SwarmPart10PreviewData {
    s32 object_id_00;                  /* 0x000: loaded scene object ID */
    SwarmPart10ModelDesc model_desc_04; /* 0x004: local mutable copy of object descriptor */
    SwarmPart10MeshInstance mesh_b0;   /* 0x0B0: runtime render mesh instance */
    s32 active_360;                    /* 0x360: non-zero when preview model is active */
    f32 model_height_364;              /* 0x364: cached model height from model_desc_04 */
} SwarmPart10PreviewData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(SwarmPart10PreviewData) == 0x368U,
              "SwarmPart10PreviewData size mismatch");
STATIC_ASSERT(offsetof(SwarmPart10PreviewData, mesh_b0) == 0xB0U,
              "SwarmPart10PreviewData mesh_b0 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10PreviewData, active_360) == 0x360U,
              "SwarmPart10PreviewData active_360 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10PreviewData, model_height_364) == 0x364U,
              "SwarmPart10PreviewData model_height_364 mismatch");
#endif

/* Controller state referenced by SwarmPart10MenuInstance.ctrl_20. */
typedef struct SwarmPart10Controller {
    u8 reserved_00[0xACU];  /* 0x00-0xAB: TODO: preceding controller fields */
    u32 latched_buttons_ac; /* 0xAC: latched held button bitmask */
    u32 repeat_state_b0;    /* 0xB0: directional repeat state */
    u32 reserved_b4;        /* 0xB4: TODO: intermediate controller word */
    u32 repeat_timer_b8;    /* 0xB8: directional repeat timer */
} SwarmPart10Controller;

STATIC_ASSERT(offsetof(SwarmPart10Controller, latched_buttons_ac) == 0xACU,
              "SwarmPart10Controller latched_buttons_ac mismatch");
STATIC_ASSERT(offsetof(SwarmPart10Controller, repeat_timer_b8) == 0xB8U,
              "SwarmPart10Controller repeat_timer_b8 mismatch");

/* Static menu item definition (0x24-byte stride on 32-bit targets). */
struct SwarmPart10MenuItemDef {
    s16 item_type_00;                  /* 0x00: item widget type */
    u16 reserved_02;                   /* 0x02: alignment padding */
    u32 flags_04;                      /* 0x04: static item flags */
    s16 pos_x_08;                      /* 0x08: initial relative X offset */
    s16 pos_y_0a;                      /* 0x0A: initial relative Y offset */
    s8 nav_left_0c;                    /* 0x0C: signed delta for left navigation */
    s8 nav_right_0d;                   /* 0x0D: signed delta for right navigation */
    s8 nav_up_0e;                      /* 0x0E: signed delta for up navigation */
    s8 nav_down_0f;                    /* 0x0F: signed delta for down navigation */
    void *data_10;                     /* 0x10: item payload pointer */
    void *on_draw_14;                  /* 0x14: optional render callback */
    void *on_update_18;                /* 0x18: optional per-frame update callback */
    SwarmPart10ItemInitFn on_action_1c; /* 0x1C: optional init/activate callback */
    u32 reserved_20;                   /* 0x20: TODO: trailing static item word */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(SwarmPart10MenuItemDef) == 0x24U,
              "SwarmPart10MenuItemDef size mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MenuItemDef, data_10) == 0x10U,
              "SwarmPart10MenuItemDef data_10 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MenuItemDef, on_action_1c) == 0x1CU,
              "SwarmPart10MenuItemDef on_action_1c mismatch");
#endif

/* Runtime menu item instance (0x28-byte stride on 32-bit targets). */
struct SwarmPart10MenuItem {
    s32 index_00;                          /* 0x00: zero-based item index */
    s16 item_type_04;                      /* 0x04: item widget type */
    u16 reserved_06;                       /* 0x06: alignment padding */
    u32 flags_08;                          /* 0x08: runtime item flags */
    s16 pos_x_0c;                          /* 0x0C: relative X offset */
    s16 pos_y_0e;                          /* 0x0E: relative Y offset */
    s8 nav_left_10;                        /* 0x10: signed delta for left navigation */
    s8 nav_right_11;                       /* 0x11: signed delta for right navigation */
    s8 nav_up_12;                          /* 0x12: signed delta for up navigation */
    s8 nav_down_13;                        /* 0x13: signed delta for down navigation */
    void *data_14;                         /* 0x14: item payload pointer */
    const SwarmPart10MenuItemDef *def_18;  /* 0x18: static item definition */
    s32 slider_value_1c;                   /* 0x1C: slider/alpha/progress value */
    void *ext_data_20;                     /* 0x20: optional 3D preview buffer */
    SwarmPart10MenuInstance *owner_menu_24; /* 0x24: owning menu instance */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(SwarmPart10MenuItem) == 0x28U,
              "SwarmPart10MenuItem size mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MenuItem, data_14) == 0x14U,
              "SwarmPart10MenuItem data_14 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MenuItem, ext_data_20) == 0x20U,
              "SwarmPart10MenuItem ext_data_20 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MenuItem, owner_menu_24) == 0x24U,
              "SwarmPart10MenuItem owner_menu_24 mismatch");
#endif

/* Static menu screen descriptor. */
struct SwarmPart10MenuDesc {
    const SwarmPart10MenuItemDef *item_defs_00; /* 0x00: array of item definitions */
    s16 item_count_04;                          /* 0x04: number of item definitions */
    u16 reserved_06;                            /* 0x06: alignment padding */
    SwarmPart10MenuInitFn on_init_08;           /* 0x08: optional menu init callback */
    void *on_close_0c;                          /* 0x0C: optional close callback */
    void *on_render_10;                         /* 0x10: optional render callback */
    void *on_update_14;                         /* 0x14: optional update callback */
    s16 default_selected_18;                    /* 0x18: initial selected item index */
    s16 offset_x_1a;                            /* 0x1A: initial horizontal menu offset */
    s16 offset_y_1c;                            /* 0x1C: initial vertical menu offset */
    u16 reserved_1e;                            /* 0x1E: alignment padding */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmPart10MenuDesc, on_init_08) == 0x08U,
              "SwarmPart10MenuDesc on_init_08 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MenuDesc, default_selected_18) == 0x18U,
              "SwarmPart10MenuDesc default_selected_18 mismatch");
#endif

/* Active runtime menu instance (0x1E8-byte header followed by inline items). */
struct SwarmPart10MenuInstance {
    s16 selected_index_00;             /* 0x000: currently highlighted item index */
    s16 offset_x_02;                   /* 0x002: horizontal menu offset */
    s16 offset_y_04;                   /* 0x004: vertical menu offset */
    u16 reserved_06;                   /* 0x006: alignment padding */
    void *alloc_handle_08;             /* 0x008: cache allocation handle */
    SwarmPart10MenuItem *items_0c;     /* 0x00C: runtime item array */
    s32 item_count_10;                 /* 0x010: number of runtime items */
    SwarmPart10MenuDesc *desc_14;      /* 0x014: static menu descriptor */
    s32 prev_desc_18;                  /* 0x018: parent menu descriptor address */
    s32 player_addr_1c;                /* 0x01C: associated player context address */
    SwarmPart10Controller *ctrl_20;    /* 0x020: driving controller state */
    s32 user_data_24;                  /* 0x024: screen-specific user data */
    s16 state_28;                      /* 0x028: lifecycle state */
    u16 reserved_2a;                   /* 0x02A: alignment padding */
    f32 elapsed_time_2c;               /* 0x02C: accumulated menu active time */
    f32 open_progress_30;              /* 0x030: panel open animation progress */
    f32 fade_progress_34;              /* 0x034: item fade animation progress */
    s32 shadow_enabled_38;             /* 0x038: non-zero when text drop shadows are enabled */
    s32 fallback_rect_drawn_3c;        /* 0x03C: set when fullscreen sprite uses dark box fallback */
    SwarmPart10Viewport *viewport_40;  /* 0x040: resolved viewport geometry */
    s32 viewport_id_44;                /* 0x044: viewport/player slot index */
    SwarmPart10MenuSlot slot_banks_48[SWARM_MENU_SLOT_BANK_COUNT][SWARM_MENU_SLOTS_PER_BANK]; /* 0x048 */
    u8 reserved_148[0xA0U];            /* 0x148-0x1E7: intrusive list links and panel bounds */
    SwarmPart10MenuItem inline_items_1e8[1]; /* 0x1E8: inline runtime items followed by preview buffers */
};

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmPart10MenuInstance, shadow_enabled_38) == 0x38U,
              "SwarmPart10MenuInstance shadow_enabled_38 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MenuInstance, viewport_40) == 0x40U,
              "SwarmPart10MenuInstance viewport_40 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MenuInstance, slot_banks_48) == 0x48U,
              "SwarmPart10MenuInstance slot_banks_48 mismatch");
STATIC_ASSERT(offsetof(SwarmPart10MenuInstance, inline_items_1e8) == 0x1E8U,
              "SwarmPart10MenuInstance inline_items_1e8 mismatch");
#endif

#endif /* AI_SWARM_AI_PART10_H */
