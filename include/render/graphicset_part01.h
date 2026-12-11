#ifndef RENDER_GRAPHICSET_PART01_H
#define RENDER_GRAPHICSET_PART01_H

#include "common.h"
#include "types/swarm_structs.h"

/* 2D XZ bounding box for a lighting zone slot. */
typedef struct RenderSetZoneBounds2D {
    f32 min_x;
    f32 min_z;
    f32 max_x;
    f32 max_z;
} RenderSetZoneBounds2D;

STATIC_ASSERT(sizeof(RenderSetZoneBounds2D) == 0x10U, "RenderSetZoneBounds2D size mismatch");

/* Indirect holder pointing to a zone's SwarmOffsetTable. */
typedef struct RenderSetZoneTableRef {
    SwarmOffsetTable *table;
} RenderSetZoneTableRef;

/* 8-byte zone entry in the scene registry array at 0x15E4. */
typedef struct RenderSetZoneSlot {
    RenderSetZoneTableRef *table_ref;
    const RenderSetZoneBounds2D *bounds;
} RenderSetZoneSlot;

/* 0xC0-byte dynamic/directional light entry stored inside zone section 2. */
typedef struct RenderSetLightEntry {
    u32 reserved_00;        /* TODO */
    f32 intensity;          /* 0x04: intensity / blend weight */
    Vec3f color;            /* 0x08: RGB color in [0..255] scale */
    u8 reserved_14[0x0C];   /* TODO */
    u8 slot_20[0x40];       /* TODO: input vector/transform state for Math_Calc_0022 */
    u8 slot_60[0x40];       /* TODO: input transform state for Math_Calc_0024 */
    BBox3f bounds;          /* 0xA0: world-space containment box */
    u8 negate_flag;         /* 0xB8: negate light contribution when non-zero */
    u8 reserved_b9;         /* TODO */
    u8 extra_flag;          /* 0xBA: include WorldObj_Get_0004 extra term when non-zero */
    u8 reserved_bb[5];      /* TODO */
} RenderSetLightEntry;

STATIC_ASSERT(sizeof(RenderSetLightEntry) == 0xC0U, "RenderSetLightEntry size mismatch");
STATIC_ASSERT(offsetof(RenderSetLightEntry, intensity) == 0x04U, "RenderSetLightEntry intensity mismatch");
STATIC_ASSERT(offsetof(RenderSetLightEntry, color) == 0x08U, "RenderSetLightEntry color mismatch");
STATIC_ASSERT(offsetof(RenderSetLightEntry, slot_20) == 0x20U, "RenderSetLightEntry slot_20 mismatch");
STATIC_ASSERT(offsetof(RenderSetLightEntry, slot_60) == 0x60U, "RenderSetLightEntry slot_60 mismatch");
STATIC_ASSERT(offsetof(RenderSetLightEntry, bounds) == 0xA0U, "RenderSetLightEntry bounds mismatch");
STATIC_ASSERT(offsetof(RenderSetLightEntry, negate_flag) == 0xB8U, "RenderSetLightEntry negate_flag mismatch");
STATIC_ASSERT(offsetof(RenderSetLightEntry, extra_flag) == 0xBAU, "RenderSetLightEntry extra_flag mismatch");

/* Header for zone offset-table section 2 containing RenderSetLightEntry items. */
typedef struct RenderSetLightSection {
    u32 reserved_00; /* TODO */
    s32 count;
    RenderSetLightEntry entries[1];
} RenderSetLightSection;

STATIC_ASSERT(offsetof(RenderSetLightSection, count) == 0x04U, "RenderSetLightSection count mismatch");
STATIC_ASSERT(offsetof(RenderSetLightSection, entries) == 0x08U, "RenderSetLightSection entries mismatch");

/* 24-byte N64 Ambient + Light output pair filled by RenderSet_Update_0002. */
typedef struct RenderSetLightOutput {
    u8 ambient_col[3];
    u8 reserved_03;  /* TODO */
    u8 ambient_colc[3];
    u8 reserved_07;  /* TODO */
    u8 dir_col[3];
    u8 reserved_0b;  /* TODO */
    u8 dir_colc[3];
    u8 reserved_0f;  /* TODO */
    s8 dir_normal[3];
    u8 reserved_13[5]; /* TODO */
} RenderSetLightOutput;

STATIC_ASSERT(sizeof(RenderSetLightOutput) == 0x18U, "RenderSetLightOutput size mismatch");

/* Subset of gWorldState_0093 fields accessed by graphicset_part01.c. */
typedef struct RenderSetWorldState {
    u8 reserved_00[0x0C];  /* TODO */
    u32 blend_alpha_0c;    /* 0x0C: global ambient blend factor [0..255] */
    u8 reserved_10[0x09];  /* TODO */
    u8 mode_19;            /* 0x19 */
    u8 reserved_1a[0x09];  /* TODO */
    u8 sub_mode_23;        /* 0x23 */
    u8 reserved_24[0x200]; /* TODO */
    s32 trigger_a_224;     /* 0x224 */
    s32 trigger_b_228;     /* 0x228 */
    u8 reserved_22c[0x30]; /* TODO */
    s32 override_light_25c;/* 0x25C: forces fallback light color when non-zero */
} RenderSetWorldState;

STATIC_ASSERT(offsetof(RenderSetWorldState, blend_alpha_0c) == 0x0CU, "RenderSetWorldState blend_alpha_0c mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldState, mode_19) == 0x19U, "RenderSetWorldState mode_19 mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldState, sub_mode_23) == 0x23U, "RenderSetWorldState sub_mode_23 mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldState, trigger_a_224) == 0x224U, "RenderSetWorldState trigger_a_224 mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldState, trigger_b_228) == 0x228U, "RenderSetWorldState trigger_b_228 mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldState, override_light_25c) == 0x25CU, "RenderSetWorldState override_light_25c mismatch");

/* Table pointed to by gWorldState_0084 mapping entry type IDs to u16 codes. */
typedef struct RenderSetWorldTypeTable {
    u8 reserved_00[0x08]; /* TODO */
    u16 entries[1];
} RenderSetWorldTypeTable;

STATIC_ASSERT(offsetof(RenderSetWorldTypeTable, entries) == 0x08U, "RenderSetWorldTypeTable entries mismatch");

/* World entry descriptor referenced at RenderSetWorldEntry + 0x14. */
typedef struct RenderSetWorldEntryDesc {
    s32 entry_type;        /* 0x00 */
    u8 reserved_04[0x10];  /* TODO */
    u32 trigger_flags_14;  /* 0x14 */
    u8 reserved_18[0x08];  /* TODO */
    f32 enter_radius_20;   /* 0x20 */
    f32 exit_radius_24;    /* 0x24 */
    s16 type_id_28;        /* 0x28 */
    u8 reserved_2a[0x12];  /* TODO */
    u32 alt_flags_3c;      /* 0x3C */
    u8 reserved_40[0x10];  /* TODO */
    f32 alt_radius_50;     /* 0x50 */
} RenderSetWorldEntryDesc;

STATIC_ASSERT(offsetof(RenderSetWorldEntryDesc, entry_type) == 0x00U, "RenderSetWorldEntryDesc entry_type mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntryDesc, trigger_flags_14) == 0x14U, "RenderSetWorldEntryDesc trigger_flags_14 mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntryDesc, enter_radius_20) == 0x20U, "RenderSetWorldEntryDesc enter_radius_20 mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntryDesc, exit_radius_24) == 0x24U, "RenderSetWorldEntryDesc exit_radius_24 mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntryDesc, type_id_28) == 0x28U, "RenderSetWorldEntryDesc type_id_28 mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntryDesc, alt_flags_3c) == 0x3CU, "RenderSetWorldEntryDesc alt_flags_3c mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntryDesc, alt_radius_50) == 0x50U, "RenderSetWorldEntryDesc alt_radius_50 mismatch");

/* World entry element (0x2B0 bytes) stored in scene registry lists. */
typedef struct RenderSetWorldEntry {
    u32 reserved_00;        /* TODO */
    Vec3f pos;              /* 0x04 */
    u32 reserved_10;        /* TODO */
    const RenderSetWorldEntryDesc *desc; /* 0x14 */
    u8 reserved_18[0xC8];   /* TODO */
    u32 flags_e0;           /* 0xE0 */
    u8 reserved_e4[0x6C];   /* TODO */
    u32 pose_150;           /* 0x150: inline pose/event state block */
    u8 reserved_154[0x15C]; /* TODO */
} RenderSetWorldEntry;

/* Fade table entry (8 bytes) stored in kRenderTable_0003. */
typedef struct RenderSetFadeEntry {
    f32 duration;
    u8 r;
    u8 g;
    u8 b;
    u8 reserved_07; /* TODO */
} RenderSetFadeEntry;

STATIC_ASSERT(sizeof(RenderSetFadeEntry) == 0x08U, "RenderSetFadeEntry size mismatch");

/* Frame timing block stored at the start of kCameraTable_0008. */
typedef struct RenderSetFrameTiming {
    u32 reserved_00; /* TODO */
    f32 frame_step;
} RenderSetFrameTiming;

STATIC_ASSERT(offsetof(RenderSetFrameTiming, frame_step) == 0x04U, "RenderSetFrameTiming frame_step mismatch");

/* Stride-indexed packed data table used at scene registry offset 0x80. */
typedef struct RenderSetPackedTable {
    s32 stride;
    s32 count; /* TODO */
    u8 data[1];
} RenderSetPackedTable;

STATIC_ASSERT(offsetof(RenderSetPackedTable, stride) == 0x00U, "RenderSetPackedTable stride mismatch");
STATIC_ASSERT(offsetof(RenderSetPackedTable, data) == 0x08U, "RenderSetPackedTable data mismatch");

/* 64-bit RDP display-list command emitted to gBootState_0044. */
typedef struct RenderSetRdpCommand {
    u32 w0;
    u32 w1;
} RenderSetRdpCommand;

STATIC_ASSERT(sizeof(RenderSetRdpCommand) == 0x08U, "RenderSetRdpCommand size mismatch");

/* Opaque camera context pointer passed through RenderSet_Update_0008. */
typedef struct RenderSetCameraArg {
    u32 reserved_00; /* TODO */
} RenderSetCameraArg;

/* Subset of gSceneRegistry fields accessed by graphicset_part01.c. */
typedef struct RenderSetRegistry {
    u8 reserved_00[0x5C];               /* TODO */
    SwarmOffsetTable *offset_table_5c;  /* 0x005C */
    u8 reserved_60[0x20];               /* TODO */
    RenderSetPackedTable *packed_table_80; /* 0x0080 */
    u8 reserved_84[0xB74];              /* TODO */
    RenderSetWorldEntry *list_bf8[0x80];/* 0x0BF8 */
    s32 count_df8;                      /* 0x0DF8 */
    u8 reserved_dfc[0x108];             /* TODO */
    RenderSetWorldEntry *list_f04[0x20];/* 0x0F04 */
    s32 count_f84;                      /* 0x0F84 */
    u8 reserved_f88[0x84];              /* TODO */
    RenderSetWorldEntry *list_100c[0x10];/* 0x100C */
    s32 count_104c;                     /* 0x104C */
    u8 reserved_1050[0x14C];            /* TODO */
    s32 count_119c;                     /* 0x119C */
    RenderSetWorldEntry *list_11a0[0x40];/* 0x11A0 */
    u8 reserved_12a0[0x340];            /* TODO */
    s32 zone_count;                     /* 0x15E0 */
    RenderSetZoneSlot zone_slots[1];    /* 0x15E4 */
    u8 reserved_15ec[0x10DF8];          /* TODO */
    s32 fade_index_123e4;               /* 0x123E4 */
    s32 fade_mode_123e8;                /* 0x123E8 */
    f32 fade_timer_123ec;               /* 0x123EC */
    s32 load_result_123f0;              /* 0x123F0 */
    u8 level_ctx_123f4[0x10];           /* 0x123F4 */
    s16 slot_12404;                     /* 0x12404 */
    u16 reserved_12406;                 /* TODO */
    s32 prev_code_12408;                /* 0x12408 */
    s32 request_code_1240c;             /* 0x1240C */
    u8 reserved_12410[0x08];            /* TODO */
    s32 request_state_12418;            /* 0x12418 */
    void *request_target_1241c;         /* 0x1241C */
} RenderSetRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderSetWorldEntry) == 0x2B0U, "RenderSetWorldEntry size mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, pos) == 0x04U, "RenderSetWorldEntry pos mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, desc) == 0x14U, "RenderSetWorldEntry desc mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, flags_e0) == 0xE0U, "RenderSetWorldEntry flags_e0 mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, pose_150) == 0x150U, "RenderSetWorldEntry pose_150 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, offset_table_5c) == 0x005CU, "RenderSetRegistry offset_table_5c mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, packed_table_80) == 0x0080U, "RenderSetRegistry packed_table_80 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, list_bf8) == 0x0BF8U, "RenderSetRegistry list_bf8 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, count_df8) == 0x0DF8U, "RenderSetRegistry count_df8 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, list_f04) == 0x0F04U, "RenderSetRegistry list_f04 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, count_f84) == 0x0F84U, "RenderSetRegistry count_f84 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, list_100c) == 0x100CU, "RenderSetRegistry list_100c mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, count_104c) == 0x104CU, "RenderSetRegistry count_104c mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, count_119c) == 0x119CU, "RenderSetRegistry count_119c mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, list_11a0) == 0x11A0U, "RenderSetRegistry list_11a0 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, zone_count) == 0x15E0U, "RenderSetRegistry zone_count mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, zone_slots) == 0x15E4U, "RenderSetRegistry zone_slots mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, fade_index_123e4) == 0x123E4U, "RenderSetRegistry fade_index_123e4 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, fade_mode_123e8) == 0x123E8U, "RenderSetRegistry fade_mode_123e8 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, fade_timer_123ec) == 0x123ECU, "RenderSetRegistry fade_timer_123ec mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, load_result_123f0) == 0x123F0U, "RenderSetRegistry load_result_123f0 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, level_ctx_123f4) == 0x123F4U, "RenderSetRegistry level_ctx_123f4 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, slot_12404) == 0x12404U, "RenderSetRegistry slot_12404 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, prev_code_12408) == 0x12408U, "RenderSetRegistry prev_code_12408 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, request_code_1240c) == 0x1240CU, "RenderSetRegistry request_code_1240c mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, request_state_12418) == 0x12418U, "RenderSetRegistry request_state_12418 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, request_target_1241c) == 0x1241CU, "RenderSetRegistry request_target_1241c mismatch");
#endif

#endif /* RENDER_GRAPHICSET_PART01_H */
