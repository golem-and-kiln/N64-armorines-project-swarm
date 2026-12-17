#ifndef RENDER_SCENE_REG_SPAN_VIS_BITSET_H
#define RENDER_SCENE_REG_SPAN_VIS_BITSET_H

#include "common.h"
#include "types/swarm_structs.h"

/* 64-bit RDP/RSP display-list command emitted to the active DL buffer. */
typedef struct RenderSetRdpCommand {
    u32 w0;
    u32 w1;
} RenderSetRdpCommand;

STATIC_ASSERT(sizeof(RenderSetRdpCommand) == 0x08U, "RenderSetRdpCommand size mismatch");

/* Render context block containing the display-list target at offset 0x19E8. */
typedef struct RenderSetClipContext {
    u8 pad_0000[0x19E8]; /* 0x0000: unreferenced padding */
    u32 dl_target;            /* 0x19E8: display-list target passed to RenderDl_Update_0016 */
} RenderSetClipContext;

STATIC_ASSERT(offsetof(RenderSetClipContext, dl_target) == 0x19E8U, "RenderSetClipContext dl_target mismatch");

/* Opaque trail/draw context forwarded to RenderDl_Update_0016. */
typedef struct RenderSetTrailContext {
    u32 pad_00; /* 0x00: unreferenced padding */
} RenderSetTrailContext;

/* Packed u16 model/scene identifier span at registry offset 0x74. */
typedef struct RenderSetIdSpan {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 count;       /* 0x04: number of entries in values[] */
    u16 values[1];   /* 0x08: packed u16 identifiers */
} RenderSetIdSpan;

STATIC_ASSERT(offsetof(RenderSetIdSpan, count) == 0x04U, "RenderSetIdSpan count mismatch");
STATIC_ASSERT(offsetof(RenderSetIdSpan, values) == 0x08U, "RenderSetIdSpan values mismatch");

/* Index handle passed to RenderSet_Update_0012. */
typedef struct RenderSetIndexRef {
    u16 index; /* 0x00: table entry index */
} RenderSetIndexRef;

/* 0x64-byte entry stored inside offset_table_58 slot 0. */
typedef struct RenderSetSlot64 {
    u8 pad_00[0x64]; /* 0x00: unreferenced padding */
} RenderSetSlot64;

STATIC_ASSERT(sizeof(RenderSetSlot64) == 0x64U, "RenderSetSlot64 size mismatch");

/* Table header for offset_table_58 slot 0. */
typedef struct RenderSetTable00 {
    u32 pad_00[2];         /* 0x00: unreferenced padding */
    RenderSetSlot64 entries[1]; /* 0x08: stride-0x64 entry array */
} RenderSetTable00;

STATIC_ASSERT(offsetof(RenderSetTable00, entries) == 0x08U, "RenderSetTable00 entries mismatch");

/* 0x20-byte sector entry stored inside offset_table_58 slot 2. */
typedef struct RenderSetSectorEntry {
    u8 pad_00[0x20]; /* 0x00: unreferenced padding */
} RenderSetSectorEntry;

STATIC_ASSERT(sizeof(RenderSetSectorEntry) == 0x20U, "RenderSetSectorEntry size mismatch");

/* Table header for offset_table_58 slot 2. */
typedef struct RenderSetSectorTable {
    u32 pad_00;                 /* 0x00: unreferenced padding */
    s32 count;                       /* 0x04: number of sector entries */
    RenderSetSectorEntry entries[1]; /* 0x08: stride-0x20 sector array */
} RenderSetSectorTable;

STATIC_ASSERT(offsetof(RenderSetSectorTable, count) == 0x04U, "RenderSetSectorTable count mismatch");
STATIC_ASSERT(offsetof(RenderSetSectorTable, entries) == 0x08U, "RenderSetSectorTable entries mismatch");

/* Descriptor header referenced by world entries at offset 0x14. */
typedef struct RenderSetWorldDesc {
    s32 entry_type; /* 0x00: entry type checked by RenderSet_Update_0020 (9 and 10) */
    u32 flags_04;   /* 0x04: descriptor flags (0x200 protects bit updates) */
} RenderSetWorldDesc;

STATIC_ASSERT(offsetof(RenderSetWorldDesc, entry_type) == 0x00U, "RenderSetWorldDesc entry_type mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldDesc, flags_04) == 0x04U, "RenderSetWorldDesc flags_04 mismatch");

/* World entry element (0x2B0 bytes) stored in the scene registry array at 0xE0. */
typedef struct RenderSetWorldSlot {
    u8 pad_00[0x14];           /* 0x00: unreferenced padding */
    const RenderSetWorldDesc *desc; /* 0x14 */
    u8 pad_18[0x298];          /* 0x18: unreferenced padding */
} RenderSetWorldSlot;

/* Mesh/actor item passed to RenderSet_Update_0011, 0022, and 0023. */
typedef struct RenderSetMeshItem {
    u16 pad_00;      /* 0x00: unreferenced padding */
    s16 span_index_02;    /* 0x02: matched index in id_span_74 */
    u8 pad_04[0xC0]; /* 0x04: unreferenced padding */
    u16 model_id_c4;      /* 0xC4: active model/variant identifier */
    u8 pad_c6[0xB8]; /* 0xC6: unreferenced padding */
    u16 bit_index_17e;    /* 0x17E: bit index in layer-1 visibility bitset */
} RenderSetMeshItem;

STATIC_ASSERT(offsetof(RenderSetMeshItem, span_index_02) == 0x02U, "RenderSetMeshItem span_index_02 mismatch");
STATIC_ASSERT(offsetof(RenderSetMeshItem, model_id_c4) == 0xC4U, "RenderSetMeshItem model_id_c4 mismatch");
STATIC_ASSERT(offsetof(RenderSetMeshItem, bit_index_17e) == 0x17EU, "RenderSetMeshItem bit_index_17e mismatch");

/* Subset of gSceneRegistry fields accessed by scene_reg_span_vis_bitset. */
typedef struct RenderSetContext {
    s32 mode_00;                        /* 0x00: scene mode (2 locks bit updates) */
    u8 pad_04[0x10];               /* 0x04: unreferenced padding */
    s32 slot_14;                        /* 0x14: mesh update argument 2 */
    u8 pad_18[0x28];               /* 0x18: unreferenced padding */
    s32 slot_40;                        /* 0x40: mesh update argument 1 */
    u8 pad_44[0x14];               /* 0x44: unreferenced padding */
    SwarmOffsetTable *offset_table_58;  /* 0x58: sector and slot-0x64 tables */
    u8 pad_5c[0x10];               /* 0x5C: unreferenced padding */
    SwarmOffsetTable *offset_table_6c;  /* 0x6C: primary 2-layer visibility bitset root */
    SwarmOffsetTable *offset_table_70;  /* 0x70: secondary bitset root */
    RenderSetIdSpan *id_span_74;        /* 0x74: u16 model/scene ID lookup table */
    u8 pad_78[0x68];               /* 0x78: unreferenced padding */
    RenderSetWorldSlot *world_entries;  /* 0xE0: stride-0x2B0 world entry array */
    u8 pad_e4[0x122FC];            /* 0xE4: unreferenced padding */
    s32 active_group_123e0;             /* 0x123E0: active group index */
} RenderSetContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderSetWorldSlot) == 0x2B0U, "RenderSetWorldSlot size mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldSlot, desc) == 0x14U, "RenderSetWorldSlot desc mismatch");
STATIC_ASSERT(offsetof(RenderSetContext, mode_00) == 0x00U, "RenderSetContext mode_00 mismatch");
STATIC_ASSERT(offsetof(RenderSetContext, slot_14) == 0x14U, "RenderSetContext slot_14 mismatch");
STATIC_ASSERT(offsetof(RenderSetContext, slot_40) == 0x40U, "RenderSetContext slot_40 mismatch");
STATIC_ASSERT(offsetof(RenderSetContext, offset_table_58) == 0x58U, "RenderSetContext offset_table_58 mismatch");
STATIC_ASSERT(offsetof(RenderSetContext, offset_table_6c) == 0x6CU, "RenderSetContext offset_table_6c mismatch");
STATIC_ASSERT(offsetof(RenderSetContext, offset_table_70) == 0x70U, "RenderSetContext offset_table_70 mismatch");
STATIC_ASSERT(offsetof(RenderSetContext, id_span_74) == 0x74U, "RenderSetContext id_span_74 mismatch");
STATIC_ASSERT(offsetof(RenderSetContext, world_entries) == 0xE0U, "RenderSetContext world_entries mismatch");
STATIC_ASSERT(offsetof(RenderSetContext, active_group_123e0) == 0x123E0U, "RenderSetContext active_group_123e0 mismatch");
#endif

#endif /* RENDER_SCENE_REG_SPAN_VIS_BITSET_H */
