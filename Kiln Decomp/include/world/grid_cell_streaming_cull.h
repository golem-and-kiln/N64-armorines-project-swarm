#ifndef WORLD_GRID_CELL_STREAMING_CULL_H
#define WORLD_GRID_CELL_STREAMING_CULL_H

#include "common.h"
#include "types/swarm_structs.h"

/* Graphicset 4-bit intensity nibble scaling constants for WorldGrid_Update_0020 / 0021. */
#define WORLD_GRID_NIBBLE_SLOT_COUNT      0x100
#define WORLD_GRID_NIBBLE_MAX             0x0F
#define WORLD_GRID_NIBBLE_LIMIT           0x10
#define WORLD_GRID_NIBBLE_SCALE_MEDIUM    1.5f
#define WORLD_GRID_NIBBLE_SCALE_HIGH      3.0f

/* Grid section binary packing constants for WorldGrid_Update_0022. */
#define WORLD_GRID_SECTION_COUNT          4U
#define WORLD_GRID_SECTION_HEADER_BYTES   0x18
#define WORLD_GRID_SECTION_LIST_HDR_BYTES 8
#define WORLD_GRID_STATIC_OBJ_BYTES       0x90
#define WORLD_GRID_PROP_OBJ_BYTES         0x1A8
#define WORLD_GRID_LIGHT_ENTRY_BYTES      0xC0
#define WORLD_GRID_MAX_SECTION_LIGHTS     0x80
#define WORLD_GRID_PROP_HEIGHT_HALF       0.5
#define WORLD_GRID_PROP_FLAG_HIDDEN       0x0001U

/* Viewport mode and layer visibility bit masks for WorldGrid_Update_0023. */
#define WORLD_GRID_VIEWPORT_MODE_ALT      1U
#define WORLD_GRID_VIEWPORT_MODE_COMPACT  2U
#define WORLD_GRID_VIEWPORT_MASK_DEFAULT  0x00000800U
#define WORLD_GRID_VIEWPORT_MASK_ALT      0x00000400U
#define WORLD_GRID_VIEWPORT_MASK_COMPACT  0x00000008U

/* Actor visibility, freeze-filter, and list capacity constants for WorldGrid_Update_0023. */
#define WORLD_GRID_ACTOR_FLAG_SPECIAL     0x00000002U
#define WORLD_GRID_ACTOR_FLAG_ACTIVE      0x00000100U
#define WORLD_GRID_ACTOR_FLAG_VISIBLE     0x00000200U
#define WORLD_GRID_ACTOR_FLAG_NO_CULL     0x00000400U
#define WORLD_GRID_LAYER_FLAG_NORMAL      0x00000100U
#define WORLD_GRID_LAYER_FLAG_ALT_MODE    0x00000200U
#define WORLD_GRID_DESC_FLAG_TRACKED      0x00000080U
#define WORLD_GRID_FREEZE_ACTIVE          1U
#define WORLD_GRID_FREEZE_MODE_B          2U
#define WORLD_GRID_FREEZE_MODE_A          3U
#define WORLD_GRID_FREEZE_TYPE_A          0x0034U
#define WORLD_GRID_FREEZE_TYPE_B          0x0035U
#define WORLD_GRID_ACTOR_TYPE_SPECIAL_ID  0x064FU
#define WORLD_GRID_MODEL_RANGE_BASE       0x06BAU
#define WORLD_GRID_MODEL_RANGE_COUNT      2U
#define WORLD_GRID_CAT_TYPE1              1
#define WORLD_GRID_CAT_TYPE3              3
#define WORLD_GRID_CAT_TYPE5              5
#define WORLD_GRID_CAT_TYPE7              7
#define WORLD_GRID_CAT_TYPE11             0x0B
#define WORLD_GRID_CAT_TYPE13             0x0D
#define WORLD_GRID_CAT_TYPE15             0x0F

#define WORLD_GRID_POSE_LIST_A_CAP        0x200
#define WORLD_GRID_POSE_LIST_B_CAP        0x80
#define WORLD_GRID_VISIBLE_ACTOR_CAP      0x80
#define WORLD_GRID_TYPE1_ACTOR_CAP        0x40
#define WORLD_GRID_FLAGGED_ACTOR_CAP      0x20
#define WORLD_GRID_TYPE15_ACTOR_CAP       0x20
#define WORLD_GRID_SPECIAL_TYPE3_CAP      0x10
#define WORLD_GRID_TYPE5_ACTOR_CAP        0x10
#define WORLD_GRID_ID_64F_ACTOR_CAP       0x20
#define WORLD_GRID_FLAGGED_CAT_CAP        0x20

/* Grid cell streaming constants for WorldGrid_Update_0024. */
#define WORLD_GRID_ACTIVE_CELL_CAP        0x80
#define WORLD_GRID_SECTION_ALLOC_ALIGN    8

/* 32-bit signed integer view over byte-typed global tables. */
typedef struct WorldGridIntSlot {
    s32 value;
} WorldGridIntSlot;

STATIC_ASSERT(sizeof(WorldGridIntSlot) == 0x04U, "WorldGridIntSlot size mismatch");

/* Sub-block of 4-bit packed intensity nibbles inside a graphicset slot. */
typedef struct WorldGridNibbleSubBlock {
    s32 width;           /* 0x00 */
    s32 height;          /* 0x04 */
    u8 packed_nibbles[1];/* 0x08 */
} WorldGridNibbleSubBlock;

STATIC_ASSERT(offsetof(WorldGridNibbleSubBlock, packed_nibbles) == 0x08U,
              "WorldGridNibbleSubBlock packed_nibbles mismatch");

/* Header for a multi-group nibble texture block returned by Ai_Get_0024. */
typedef struct WorldGridNibbleBlock {
    u16 sub_count;    /* 0x00 */
    u16 group_count;  /* 0x02 */
    u32 pad_04;  /* 0x04: unreferenced padding */
    u8 first_sub[1];  /* 0x08 */
} WorldGridNibbleBlock;

STATIC_ASSERT(offsetof(WorldGridNibbleBlock, group_count) == 0x02U,
              "WorldGridNibbleBlock group_count mismatch");
STATIC_ASSERT(offsetof(WorldGridNibbleBlock, first_sub) == 0x08U,
              "WorldGridNibbleBlock first_sub mismatch");

/* Streamable resource handle pointing to an unpacked offset table. */
typedef struct WorldGridSectionHandle {
    SwarmOffsetTable *table; /* 0x00 */
} WorldGridSectionHandle;

/* Double-indirected handle slot passed to load completion callbacks. */
typedef struct WorldGridHandleSlot {
    WorldGridSectionHandle *handle; /* 0x00 */
} WorldGridHandleSlot;

/* 4-section offset table header emitted by WorldGrid_Update_0022 (0x18 bytes). */
typedef struct WorldGridSectionTable {
    u32 count;      /* 0x00 */
    u32 offsets[5]; /* 0x04..0x17 */
} WorldGridSectionTable;

STATIC_ASSERT(sizeof(WorldGridSectionTable) == 0x18U, "WorldGridSectionTable size mismatch");

/* Packed static object record A (0x1C bytes) in raw section 0. */
typedef struct WorldGridRawStaticA {
    u8 pad_00[0x08U];  /* 0x00: unreferenced padding */
    u16 model_id_08;        /* 0x08 */
    u8 pad_0a[0x12U];  /* 0x0A: unreferenced padding */
} WorldGridRawStaticA;

STATIC_ASSERT(sizeof(WorldGridRawStaticA) == 0x1CU, "WorldGridRawStaticA size mismatch");
STATIC_ASSERT(offsetof(WorldGridRawStaticA, model_id_08) == 0x08U,
              "WorldGridRawStaticA model_id_08 mismatch");

/* Header for raw section 0 (static object records A). */
typedef struct WorldGridRawStaticAList {
    u32 entry_size;                 /* 0x00 */
    s32 count;                      /* 0x04 */
    WorldGridRawStaticA entries[1]; /* 0x08 */
} WorldGridRawStaticAList;

/* Packed static object record B (0x34 bytes) in raw section 1. */
typedef struct WorldGridRawStaticB {
    u8 pad_00[0x28U];  /* 0x00: unreferenced padding */
    u16 model_id_28;        /* 0x28 */
    u8 pad_2a[0x0AU];  /* 0x2A: unreferenced padding */
} WorldGridRawStaticB;

STATIC_ASSERT(sizeof(WorldGridRawStaticB) == 0x34U, "WorldGridRawStaticB size mismatch");
STATIC_ASSERT(offsetof(WorldGridRawStaticB, model_id_28) == 0x28U,
              "WorldGridRawStaticB model_id_28 mismatch");

/* Header for raw section 1 (static object records B). */
typedef struct WorldGridRawStaticBList {
    u32 entry_size;                 /* 0x00 */
    s32 count;                      /* 0x04 */
    WorldGridRawStaticB entries[1]; /* 0x08 */
} WorldGridRawStaticBList;

/* Unpacked static world object entry (0x90 bytes) written to output section 0. */
typedef struct WorldGridStaticObj {
    u8 pad_00[0x8CU]; /* 0x00: unreferenced padding */
    s32 source_index_8c;  /* 0x8C */
} WorldGridStaticObj;

STATIC_ASSERT(sizeof(WorldGridStaticObj) == 0x90U, "WorldGridStaticObj size mismatch");
STATIC_ASSERT(offsetof(WorldGridStaticObj, source_index_8c) == 0x8CU,
              "WorldGridStaticObj source_index_8c mismatch");

/* Header for unpacked output section 0 (combined static objects). */
typedef struct WorldGridStaticObjList {
    u32 entry_size;                /* 0x00 */
    s32 count;                     /* 0x04 */
    WorldGridStaticObj entries[1]; /* 0x08 */
} WorldGridStaticObjList;

/* Packed dynamic prop record (0x20 bytes) in raw section 2. */
typedef struct WorldGridRawProp {
    u8 pad_00[0x14U]; /* 0x00: unreferenced padding */
    u16 model_id_14;       /* 0x14 */
    u8 pad_16[0x0AU]; /* 0x16: unreferenced padding */
} WorldGridRawProp;

STATIC_ASSERT(sizeof(WorldGridRawProp) == 0x20U, "WorldGridRawProp size mismatch");
STATIC_ASSERT(offsetof(WorldGridRawProp, model_id_14) == 0x14U,
              "WorldGridRawProp model_id_14 mismatch");

/* Header for raw section 2 (packed dynamic props). */
typedef struct WorldGridRawPropList {
    u32 entry_size;              /* 0x00 */
    s32 count;                   /* 0x04 */
    WorldGridRawProp entries[1]; /* 0x08 */
} WorldGridRawPropList;

/* Unpacked dynamic prop entry (0x1A8 bytes) written to output section 1. */
typedef struct WorldGridPropObj {
    u32 pad_00;        /* 0x00: unreferenced padding */
    Vec3f pos_04;           /* 0x04..0x0F */
    u8 pad_10[0x16CU]; /* 0x10: unreferenced padding */
    u16 flags_17c;          /* 0x17C */
    u16 state_bit_17e;      /* 0x17E */
    u8 pad_180[0x08U]; /* 0x180: unreferenced padding */
    u8 light_state_188[0x20U]; /* 0x188..0x1A7 */
} WorldGridPropObj;

STATIC_ASSERT(sizeof(WorldGridPropObj) == 0x1A8U, "WorldGridPropObj size mismatch");
STATIC_ASSERT(offsetof(WorldGridPropObj, pos_04) == 0x04U, "WorldGridPropObj pos_04 mismatch");
STATIC_ASSERT(offsetof(WorldGridPropObj, flags_17c) == 0x17CU,
              "WorldGridPropObj flags_17c mismatch");
STATIC_ASSERT(offsetof(WorldGridPropObj, state_bit_17e) == 0x17EU,
              "WorldGridPropObj state_bit_17e mismatch");
STATIC_ASSERT(offsetof(WorldGridPropObj, light_state_188) == 0x188U,
              "WorldGridPropObj light_state_188 mismatch");

/* Header for unpacked output section 1 (dynamic props). */
typedef struct WorldGridPropObjList {
    u32 entry_size;              /* 0x00 */
    s32 count;                   /* 0x04 */
    WorldGridPropObj entries[1]; /* 0x08 */
} WorldGridPropObjList;

/* Packed light volume record (0x48 bytes) in raw section 3. */
typedef struct WorldGridRawLight {
    u8 pad_00[0x48U]; /* 0x00: unreferenced padding */
} WorldGridRawLight;

STATIC_ASSERT(sizeof(WorldGridRawLight) == 0x48U, "WorldGridRawLight size mismatch");

/* Header for raw section 3 (packed light volumes). */
typedef struct WorldGridRawLightList {
    u32 entry_size;               /* 0x00 */
    s32 count;                    /* 0x04 */
    WorldGridRawLight entries[1]; /* 0x08 */
} WorldGridRawLightList;

/* Unpacked light volume entry (0xC0 bytes) written to output section 2. */
typedef struct WorldGridLightEntry {
    u8 pad_00[0xC0U]; /* 0x00: unreferenced padding */
} WorldGridLightEntry;

STATIC_ASSERT(sizeof(WorldGridLightEntry) == 0xC0U, "WorldGridLightEntry size mismatch");

/* Header for unpacked output section 2 (light volumes). */
typedef struct WorldGridLightList {
    u32 entry_size;                 /* 0x00 */
    s32 count;                      /* 0x04 */
    WorldGridLightEntry entries[1]; /* 0x08 */
} WorldGridLightList;

/* Shared data section header (8-byte header followed by payload bytes). */
typedef struct WorldGridSharedSection {
    u32 entry_size; /* 0x00 */
    s32 count;      /* 0x04 */
    u8 data[1];     /* 0x08 */
} WorldGridSharedSection;

STATIC_ASSERT(offsetof(WorldGridSharedSection, data) == 0x08U,
              "WorldGridSharedSection data mismatch");

/* Counted float coordinate array (grid column/row bounds). */
typedef struct WorldGridFloatArray {
    u32 entry_size; /* 0x00 */
    s32 count;      /* 0x04 */
    f32 values[1];  /* 0x08 */
} WorldGridFloatArray;

STATIC_ASSERT(offsetof(WorldGridFloatArray, count) == 0x04U, "WorldGridFloatArray count mismatch");
STATIC_ASSERT(offsetof(WorldGridFloatArray, values) == 0x08U,
              "WorldGridFloatArray values mismatch");

/* 2D XZ bounds and availability flag for one world grid cell (0x14 bytes). */
typedef struct WorldGridCellDesc {
    f32 min_x;       /* 0x00 */
    f32 min_z;       /* 0x04 */
    f32 max_x;       /* 0x08 */
    f32 max_z;       /* 0x0C */
    s32 skip_flag_10;/* 0x10 */
} WorldGridCellDesc;

STATIC_ASSERT(sizeof(WorldGridCellDesc) == 0x14U, "WorldGridCellDesc size mismatch");

/* Section 4 of the grid header table: array of cell descriptors. */
typedef struct WorldGridCellDescList {
    u32 entry_size;               /* 0x00 */
    s32 count;                    /* 0x04 */
    WorldGridCellDesc entries[1]; /* 0x08 */
} WorldGridCellDescList;

/* Active grid cell entry pairing a loaded section handle with its descriptor. */
typedef struct WorldGridActiveCell {
    WorldGridSectionHandle *chunk_handle; /* 0x00 */
    const WorldGridCellDesc *cell_desc;   /* 0x04 */
} WorldGridActiveCell;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldGridActiveCell) == 0x08U, "WorldGridActiveCell size mismatch");
STATIC_ASSERT(offsetof(WorldGridActiveCell, cell_desc) == 0x04U,
              "WorldGridActiveCell cell_desc mismatch");
#endif

/* Global render layer and viewport mode configuration overlaid on gWorldState_0094. */
typedef struct WorldGridRenderConfig {
    u32 render_layer_mask; /* 0x00 */
    u8 pad_04[0x0DU]; /* 0x04: unreferenced padding */
    u8 viewport_mode;      /* 0x11 */
} WorldGridRenderConfig;

STATIC_ASSERT(offsetof(WorldGridRenderConfig, viewport_mode) == 0x11U,
              "WorldGridRenderConfig viewport_mode mismatch");

/* Six-plane frustum block passed to Hud_Calc_0005. */
typedef struct WorldGridFrustumPlanes {
    Vec4f planes[6];
} WorldGridFrustumPlanes;

STATIC_ASSERT(sizeof(WorldGridFrustumPlanes) == 0x60U, "WorldGridFrustumPlanes size mismatch");

/* Active camera record referenced from gRenderState_0108 and gWorldState_0089. */
typedef struct WorldGridCameraNode {
    u32 pad_00;                         /* 0x00: unreferenced padding */
    struct WorldGridCameraNode *next_04;     /* 0x04 */
    u8 pad_08[0x2D8U];                  /* 0x08: unreferenced padding */
    WorldGridFrustumPlanes frustum_planes_2e0; /* 0x2E0..0x33F */
    u8 pad_340[0x18U];                  /* 0x340: unreferenced padding */
    BBox3f stream_bounds_358;                /* 0x358..0x36F */
} WorldGridCameraNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldGridCameraNode, next_04) == 0x04U,
              "WorldGridCameraNode next_04 mismatch");
STATIC_ASSERT(offsetof(WorldGridCameraNode, frustum_planes_2e0) == 0x2E0U,
              "WorldGridCameraNode frustum_planes_2e0 mismatch");
STATIC_ASSERT(offsetof(WorldGridCameraNode, stream_bounds_358) == 0x358U,
              "WorldGridCameraNode stream_bounds_358 mismatch");
#endif

/* Global render state block overlaid on gRenderState_0108. */
typedef struct WorldGridRenderState {
    u8 pad_00[0x58U];               /* 0x00: unreferenced padding */
    WorldGridCameraNode *active_camera_58; /* 0x58 */
    u8 pad_5c[0x127DU];             /* 0x5C: unreferenced padding */
    u8 disable_frustum_12d9;             /* 0x12D9 */
} WorldGridRenderState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldGridRenderState, active_camera_58) == 0x58U,
              "WorldGridRenderState active_camera_58 mismatch");
STATIC_ASSERT(offsetof(WorldGridRenderState, disable_frustum_12d9) == 0x12D9U,
              "WorldGridRenderState disable_frustum_12d9 mismatch");
#endif

/* Model ID lookup table referenced via gWorldState_0084. */
typedef struct WorldGridModelTable {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 count;       /* 0x04 */
    u16 ids[1];      /* 0x08 */
} WorldGridModelTable;

STATIC_ASSERT(offsetof(WorldGridModelTable, ids) == 0x08U, "WorldGridModelTable ids mismatch");

/* Shared actor class descriptor referenced by WorldGridActor::desc_14. */
typedef struct WorldGridActorDesc {
    s32 category_00;        /* 0x00 */
    u32 layer_mask_04;      /* 0x04 */
    u8 pad_08[0x10U];  /* 0x08: unreferenced padding */
    s32 subtype_18;         /* 0x18 */
    u8 pad_1c[0x0CU];  /* 0x1C: unreferenced padding */
    s16 model_index_28;     /* 0x28 */
    u8 pad_2a[0x12U];  /* 0x2A: unreferenced padding */
    u32 flags_3c;           /* 0x3C */
} WorldGridActorDesc;

STATIC_ASSERT(offsetof(WorldGridActorDesc, layer_mask_04) == 0x04U,
              "WorldGridActorDesc layer_mask_04 mismatch");
STATIC_ASSERT(offsetof(WorldGridActorDesc, subtype_18) == 0x18U,
              "WorldGridActorDesc subtype_18 mismatch");
STATIC_ASSERT(offsetof(WorldGridActorDesc, model_index_28) == 0x28U,
              "WorldGridActorDesc model_index_28 mismatch");
STATIC_ASSERT(offsetof(WorldGridActorDesc, flags_3c) == 0x3CU,
              "WorldGridActorDesc flags_3c mismatch");

/* World actor instance entry (0x2B0 bytes on N64) polled during visibility culling. */
typedef struct WorldGridActor {
    u8 pad_00[0x14U];            /* 0x00: unreferenced padding */
    const WorldGridActorDesc *desc_14;/* 0x14 */
    u8 pad_18[0xACU];            /* 0x18: unreferenced padding */
    u16 type_id_c4;                   /* 0xC4 */
    u16 pad_c6;                  /* 0xC6: unreferenced padding */
    BBox3f bounds_c8;                 /* 0xC8..0xDF */
    u32 flags_e0;                     /* 0xE0 */
    u8 pad_e4[0x0BU];            /* 0xE4: unreferenced padding */
    s8 anim_dirty_ef;                 /* 0xEF: animation state dirty marker */
    u8 pad_f0[0x132U];           /* 0xF0: unreferenced padding */
    s8 type1_slot_222;                /* 0x222 */
    u8 pad_223[0x8DU];           /* 0x223: unreferenced padding */
} WorldGridActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldGridActor) == 0x2B0U, "WorldGridActor size mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, desc_14) == 0x14U, "WorldGridActor desc_14 mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, type_id_c4) == 0xC4U,
              "WorldGridActor type_id_c4 mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, bounds_c8) == 0xC8U,
              "WorldGridActor bounds_c8 mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, flags_e0) == 0xE0U, "WorldGridActor flags_e0 mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, anim_dirty_ef) == 0xEFU, "WorldGridActor anim_dirty_ef mismatch");
STATIC_ASSERT(offsetof(WorldGridActor, type1_slot_222) == 0x222U,
              "WorldGridActor type1_slot_222 mismatch");
#endif

/* World grid context owning level offset tables, actor visibility queues, and active grid cells. */
typedef struct WorldGridContext {
    u8 pad_00[0x14U];                                            /* 0x00: unreferenced padding */
    void *obj_base_14;                                                /* 0x14 */
    u8 pad_18[0x08U];                                            /* 0x18: unreferenced padding */
    void *grid_base_20;                                               /* 0x20 */
    u8 pad_24[0x1CU];                                            /* 0x24: unreferenced padding */
    SwarmOffsetTable *obj_table_40;                                   /* 0x40 */
    u8 pad_44[0x0CU];                                            /* 0x44: unreferenced padding */
    SwarmOffsetTable *grid_section_table_50;                          /* 0x50 */
    SwarmOffsetTable *grid_header_table_54;                           /* 0x54 */
    SwarmOffsetTable *shared_table_58;                                /* 0x58 */
    u8 pad_5c[0x10U];                                            /* 0x5C: unreferenced padding */
    SwarmOffsetTable *state_table_6c;                                 /* 0x6C */
    u8 pad_70[0x70U];                                            /* 0x70: unreferenced padding */
    WorldGridActor *actor_pool_e0;                                    /* 0xE0 */
    s32 actor_range_start_e4;                                         /* 0xE4 */
    s32 actor_range_end_e8;                                           /* 0xE8 */
    WorldGridActor *pose_list_a_ec[WORLD_GRID_POSE_LIST_A_CAP];       /* 0xEC */
    s32 pose_list_a_count_8ec;                                        /* 0x8EC */
    WorldGridActor *pose_list_b_8f0[WORLD_GRID_POSE_LIST_B_CAP];      /* 0x8F0 */
    s32 pose_list_b_count_af0;                                        /* 0xAF0 */
    u8 pad_af4[0x104U];                                          /* 0xAF4: unreferenced padding */
    WorldGridActor *visible_actors_bf8[WORLD_GRID_VISIBLE_ACTOR_CAP]; /* 0xBF8 */
    s32 visible_actor_count_df8;                                      /* 0xDF8 */
    WorldGridActor *type1_actors_dfc[WORLD_GRID_TYPE1_ACTOR_CAP];     /* 0xDFC */
    s32 type1_actor_count_efc;                                        /* 0xEFC */
    s32 type1_cursor_f00;                                             /* 0xF00 */
    WorldGridActor *flagged_actors_f04[WORLD_GRID_FLAGGED_ACTOR_CAP]; /* 0xF04 */
    s32 flagged_actor_count_f84;                                      /* 0xF84 */
    WorldGridActor *type15_actors_f88[WORLD_GRID_TYPE15_ACTOR_CAP];   /* 0xF88 */
    s32 type15_actor_count_1008;                                      /* 0x1008 */
    WorldGridActor *special_type3_actors_100c[WORLD_GRID_SPECIAL_TYPE3_CAP]; /* 0x100C */
    s32 special_type3_count_104c;                                     /* 0x104C */
    WorldGridActor *type5_actors_1050[WORLD_GRID_TYPE5_ACTOR_CAP];    /* 0x1050 */
    s32 type5_actor_count_1090;                                       /* 0x1090 */
    WorldGridActor *id_64f_actors_1094[WORLD_GRID_ID_64F_ACTOR_CAP];  /* 0x1094 */
    s32 id_64f_actor_count_1114;                                      /* 0x1114 */
    WorldGridActor *flagged_cat_actors_1118[WORLD_GRID_FLAGGED_CAT_CAP]; /* 0x1118 */
    s32 flagged_cat_count_1198;                                       /* 0x1198 */
    u8 pad_119c[0x444U];                                         /* 0x119C: unreferenced padding */
    s32 active_cell_count_15e0;                                       /* 0x15E0 */
    WorldGridActiveCell active_cells_15e4[WORLD_GRID_ACTIVE_CELL_CAP];/* 0x15E4 */
    u8 pad_19e4[0xB07CU];                                        /* 0x19E4: unreferenced padding */
    u8 anim_pool_ca60[0x5828U];                                       /* 0xCA60 */
    const f32 *static_scale_ptr_12288;                                /* 0x12288 */
    u8 pad_1228c[0x150U];                                             /* 0x1228C: unreferenced padding */
    s32 disable_cull_123dc;                                           /* 0x123DC */
    s32 stage_index_123e0;                                            /* 0x123E0 */
} WorldGridContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldGridContext, obj_base_14) == 0x14U,
              "WorldGridContext obj_base_14 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, grid_base_20) == 0x20U,
              "WorldGridContext grid_base_20 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, obj_table_40) == 0x40U,
              "WorldGridContext obj_table_40 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, grid_section_table_50) == 0x50U,
              "WorldGridContext grid_section_table_50 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, grid_header_table_54) == 0x54U,
              "WorldGridContext grid_header_table_54 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, shared_table_58) == 0x58U,
              "WorldGridContext shared_table_58 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, state_table_6c) == 0x6CU,
              "WorldGridContext state_table_6c mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, actor_pool_e0) == 0xE0U,
              "WorldGridContext actor_pool_e0 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, pose_list_a_count_8ec) == 0x8ECU,
              "WorldGridContext pose_list_a_count_8ec mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, pose_list_b_count_af0) == 0xAF0U,
              "WorldGridContext pose_list_b_count_af0 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, visible_actor_count_df8) == 0xDF8U,
              "WorldGridContext visible_actor_count_df8 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, type1_actor_count_efc) == 0xEFCU,
              "WorldGridContext type1_actor_count_efc mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, type1_cursor_f00) == 0xF00U,
              "WorldGridContext type1_cursor_f00 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, flagged_actor_count_f84) == 0xF84U,
              "WorldGridContext flagged_actor_count_f84 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, type15_actor_count_1008) == 0x1008U,
              "WorldGridContext type15_actor_count_1008 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, special_type3_count_104c) == 0x104CU,
              "WorldGridContext special_type3_count_104c mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, type5_actor_count_1090) == 0x1090U,
              "WorldGridContext type5_actor_count_1090 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, id_64f_actor_count_1114) == 0x1114U,
              "WorldGridContext id_64f_actor_count_1114 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, flagged_cat_count_1198) == 0x1198U,
              "WorldGridContext flagged_cat_count_1198 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, active_cell_count_15e0) == 0x15E0U,
              "WorldGridContext active_cell_count_15e0 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, active_cells_15e4) == 0x15E4U,
              "WorldGridContext active_cells_15e4 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, anim_pool_ca60) == 0xCA60U,
              "WorldGridContext anim_pool_ca60 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, static_scale_ptr_12288) == 0x12288U,
              "WorldGridContext static_scale_ptr_12288 mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, disable_cull_123dc) == 0x123DCU,
              "WorldGridContext disable_cull_123dc mismatch");
STATIC_ASSERT(offsetof(WorldGridContext, stage_index_123e0) == 0x123E0U,
              "WorldGridContext stage_index_123e0 mismatch");
#endif

#endif /* WORLD_GRID_CELL_STREAMING_CULL_H */
