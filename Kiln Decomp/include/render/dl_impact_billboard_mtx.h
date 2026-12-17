#ifndef RENDER_DL_IMPACT_BILLBOARD_MTX_H
#define RENDER_DL_IMPACT_BILLBOARD_MTX_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_DL_PART01_INVALID_ID             0xFFFFU
#define RENDER_DL_PART01_SLOT_FALLBACK          10
#define RENDER_DL_PART01_SLOT_FREEZE_DRY        10
#define RENDER_DL_PART01_SLOT_FREEZE_WET        12
#define RENDER_DL_PART01_TABLE_ENTRY_COUNT      14

#define RENDER_DL_PART01_ENTITY_FLAG_SUBMERGED  0x00000002U
#define RENDER_DL_PART01_ENTITY_FLAG_FLIP       0x00000004U
#define RENDER_DL_PART01_ENTITY_FLAG_ACTIVE_DL  0x00000200U
#define RENDER_DL_PART01_ENTITY_FLAG_SURFACE_INIT 0x00000400U
#define RENDER_DL_PART01_ENTITY_FLAG_ATTACH_BONE 0x00010000U
#define RENDER_DL_PART01_ENTITY_FLAG_SURFACE_HIT 0x00020000U
#define RENDER_DL_PART01_ENTITY_FLAG_NO_CLEANUP 0x00030000U
#define RENDER_DL_PART01_ENTITY_FLAG_DISPATCH_MASK 0x00200006U
#define RENDER_DL_PART01_ENTITY_FLAG_SPECIAL_HIT 0x04000000U

#define RENDER_DL_PART01_HIT_FLAG_PRIMARY_ALT_DL 0x01000000U

#define RENDER_DL_PART01_TYPE_FLAG_GLOBAL_ROT   0x00000010U
#define RENDER_DL_PART01_TYPE_FLAG_SKIP_UPDATE  0x00000800U
#define RENDER_DL_PART01_TYPE_FLAG_CLEANUP_ALT  0x00020000U
#define RENDER_DL_PART01_TYPE_FLAG_HIT_FX       0x00800000U

#define RENDER_DL_PART01_ACTOR_FLAG_MESH_CHAIN  0x01000000U
#define RENDER_DL_PART01_ACTOR_FLAG_ATTACH_HIT  0x02000000U
#define RENDER_DL_PART01_ACTOR_FLAG_ANY_HIT     0x03000000U

#define RENDER_DL_PART01_FX_FLAG_CLEANUP        0x00000001U
#define RENDER_DL_PART01_FX_FLAG_USE_ENTITY     0x00000002U
#define RENDER_DL_PART01_FX_FLAG_SCALE_PARAM    0x00000004U

#define RENDER_DL_PART01_ID_STICKY_A            0x000CU
#define RENDER_DL_PART01_ID_STICKY_B            0x000DU
#define RENDER_DL_PART01_ID_STICKY_C            0x00A4U

#define RENDER_DL_PART01_IMPACT_BACKOFF         (-4.0960001945495605f)
#define RENDER_DL_PART01_SURFACE_OFFSET         1.0240000486373901f
#define RENDER_DL_PART01_FLOOR_SNAP_EPS         0.009999999776482582f

typedef void (*RenderDlPart01ActorHitFn)(void *actor, void *chain_state, void *entity);

/* Signed 32-bit scalar view over byte-array global buffers. */
typedef struct DlImpactBillboardMtxScalarS32 {
    s32 value;
} DlImpactBillboardMtxScalarS32;

STATIC_ASSERT(sizeof(DlImpactBillboardMtxScalarS32) == 0x04U, "DlImpactBillboardMtxScalarS32 size mismatch");

/* Per-slot effect parameters, animation IDs, effect IDs, and sound IDs. */
typedef struct DlImpactBillboardMtxEffectTable {
    SwarmFxParam fx_params[RENDER_DL_PART01_TABLE_ENTRY_COUNT];
    u16 anim_ids[RENDER_DL_PART01_TABLE_ENTRY_COUNT];
    u16 fx_ids[RENDER_DL_PART01_TABLE_ENTRY_COUNT];
    u16 sound_ids[RENDER_DL_PART01_TABLE_ENTRY_COUNT];
} DlImpactBillboardMtxEffectTable;

STATIC_ASSERT(offsetof(DlImpactBillboardMtxEffectTable, anim_ids) == 0x70U,
              "DlImpactBillboardMtxEffectTable anim_ids mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEffectTable, fx_ids) == 0x8CU,
              "DlImpactBillboardMtxEffectTable fx_ids mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEffectTable, sound_ids) == 0xA8U,
              "DlImpactBillboardMtxEffectTable sound_ids mismatch");

/* Entry in the FX behavior flags table (kRenderTable_0009, 8-byte stride). */
typedef struct DlImpactBillboardMtxFxTableEntry {
    u32 flags;
    u32 pad_04; /* 0x04: unreferenced padding */
} DlImpactBillboardMtxFxTableEntry;

STATIC_ASSERT(sizeof(DlImpactBillboardMtxFxTableEntry) == 0x08U, "DlImpactBillboardMtxFxTableEntry size mismatch");

/* Shared type descriptor referenced at offset 0x100 of DlImpactBillboardMtxEntity. */
typedef struct DlImpactBillboardMtxObjectType {
    u32 flags;
    u32 pad_04[4]; /* 0x04: unreferenced padding */
    s32 model_ctx;
    DlImpactBillboardMtxEffectTable *fx_table;
} DlImpactBillboardMtxObjectType;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlImpactBillboardMtxObjectType, flags) == 0x00U, "DlImpactBillboardMtxObjectType flags mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxObjectType, model_ctx) == 0x14U,
              "DlImpactBillboardMtxObjectType model_ctx mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxObjectType, fx_table) == 0x18U,
              "DlImpactBillboardMtxObjectType fx_table mismatch");
#endif

/* Actor/target record linked by hit results and entity attachments. */
typedef struct DlImpactBillboardMtxActor {
    u8 active_type;
    u8 pad_01[3]; /* 0x01: unreferenced padding */
    Vec3f pos;
    void *surface;
    const SwarmActorKindDesc *desc;
    u32 pad_18[35]; /* 0x18: unreferenced padding */
    SwarmFixedMtxParts *bone_mtx_table;
    u32 pad_a8[14]; /* 0xA8: unreferenced padding */
    u32 status_flags;
    u32 pad_e4[27]; /* 0xE4: unreferenced padding */
    u32 flags_150;
    u32 pad_154[67]; /* 0x154: unreferenced padding */
    RenderDlPart01ActorHitFn callback_260;
} DlImpactBillboardMtxActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlImpactBillboardMtxActor, active_type) == 0x00U, "DlImpactBillboardMtxActor active_type mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxActor, pos) == 0x04U, "DlImpactBillboardMtxActor pos mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxActor, surface) == 0x10U, "DlImpactBillboardMtxActor surface mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxActor, desc) == 0x14U, "DlImpactBillboardMtxActor desc mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxActor, bone_mtx_table) == 0xA4U,
              "DlImpactBillboardMtxActor bone_mtx_table mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxActor, status_flags) == 0xE0U, "DlImpactBillboardMtxActor status_flags mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxActor, flags_150) == 0x150U, "DlImpactBillboardMtxActor flags_150 mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxActor, callback_260) == 0x260U, "DlImpactBillboardMtxActor callback_260 mismatch");
#endif

/* Pointer slot view for gRenderState_0085. */
typedef struct DlImpactBillboardMtxActorSlot {
    DlImpactBillboardMtxActor *actor;
} DlImpactBillboardMtxActorSlot;

/* Hit bone/surface metadata overlaid on gRenderState_0087. */
typedef struct DlImpactBillboardMtxHitInfo87 {
    s32 hit_node_idx;
    u8 pad_04[0x66]; /* 0x04: unreferenced padding */
    u8 surface_kind_6a;
} DlImpactBillboardMtxHitInfo87;

STATIC_ASSERT(offsetof(DlImpactBillboardMtxHitInfo87, hit_node_idx) == 0x00U,
              "DlImpactBillboardMtxHitInfo87 hit_node_idx mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxHitInfo87, surface_kind_6a) == 0x6AU,
              "DlImpactBillboardMtxHitInfo87 surface_kind_6a mismatch");

/* Camera/billboard context holding precomputed view matrices. */
typedef struct DlImpactBillboardMtxCamCtx {
    u8 pad_00[0xED4]; /* 0x00: unreferenced padding */
    Matrix4f mtx_ed4;
    Matrix4f mtx_f14;
} DlImpactBillboardMtxCamCtx;

STATIC_ASSERT(offsetof(DlImpactBillboardMtxCamCtx, mtx_ed4) == 0xED4U, "DlImpactBillboardMtxCamCtx mtx_ed4 mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxCamCtx, mtx_f14) == 0xF14U, "DlImpactBillboardMtxCamCtx mtx_f14 mismatch");

/* Display-list particle/projectile entity record. */
typedef struct DlImpactBillboardMtxEntity {
    u16 pad_00; /* 0x00: unreferenced padding */
    u16 instance_id;
    Vec3f pos;
    void *surface;
    u32 pad_14; /* 0x14: unreferenced padding */
    Vec3f rot;
    u32 pad_24[7]; /* 0x24: unreferenced padding */
    Vec3f attach_offset_40;
    u32 flags;
    u32 pad_50[44]; /* 0x50: unreferenced padding */
    DlImpactBillboardMtxObjectType *type_desc;
    u32 pad_104[4]; /* 0x104: unreferenced padding */
    DlImpactBillboardMtxActor *parent_actor_114;
    s32 render_arg_118;
    DlImpactBillboardMtxActor *attach_actor_11c;
    void *anim_node_120;
    u32 pad_124[13]; /* 0x124: unreferenced padding */
    Vec3f dir_158;
    Vec3f orient_164;
    Vec3f ang_vel_170;
    u32 pad_17c[7]; /* 0x17C: unreferenced padding */
    u32 hit_flags_198;
    s8 hit_flag_19c;
    s8 hit_flag_19d;
    s8 hit_flag_19e;
    u8 pad_19f; /* 0x19F: unreferenced padding */
    u32 pad_1a0[2]; /* 0x1A0: unreferenced padding */
    f32 scale_rate_1a8;
    u32 pad_1ac[2]; /* 0x1AC: unreferenced padding */
    s8 anim_mode;
    u8 bone_index_1b5;
    u8 pad_1b6[7]; /* 0x1B6: unreferenced padding */
    u8 fx_active_1bd;
    u8 pad_1be[6]; /* 0x1BE: unreferenced padding */
    f32 fx_scale_1c4;
} DlImpactBillboardMtxEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, instance_id) == 0x02U, "DlImpactBillboardMtxEntity instance_id mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, pos) == 0x04U, "DlImpactBillboardMtxEntity pos mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, surface) == 0x10U, "DlImpactBillboardMtxEntity surface mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, rot) == 0x18U, "DlImpactBillboardMtxEntity rot mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, attach_offset_40) == 0x40U,
              "DlImpactBillboardMtxEntity attach_offset_40 mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, flags) == 0x4CU, "DlImpactBillboardMtxEntity flags mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, type_desc) == 0x100U, "DlImpactBillboardMtxEntity type_desc mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, parent_actor_114) == 0x114U,
              "DlImpactBillboardMtxEntity parent_actor_114 mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, render_arg_118) == 0x118U,
              "DlImpactBillboardMtxEntity render_arg_118 mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, attach_actor_11c) == 0x11CU,
              "DlImpactBillboardMtxEntity attach_actor_11c mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, anim_node_120) == 0x120U,
              "DlImpactBillboardMtxEntity anim_node_120 mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, dir_158) == 0x158U, "DlImpactBillboardMtxEntity dir_158 mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, orient_164) == 0x164U, "DlImpactBillboardMtxEntity orient_164 mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, ang_vel_170) == 0x170U, "DlImpactBillboardMtxEntity ang_vel_170 mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, hit_flags_198) == 0x198U,
              "DlImpactBillboardMtxEntity hit_flags_198 mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, hit_flag_19c) == 0x19CU,
              "DlImpactBillboardMtxEntity hit_flag_19c mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, hit_flag_19d) == 0x19DU,
              "DlImpactBillboardMtxEntity hit_flag_19d mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, hit_flag_19e) == 0x19EU,
              "DlImpactBillboardMtxEntity hit_flag_19e mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, scale_rate_1a8) == 0x1A8U,
              "DlImpactBillboardMtxEntity scale_rate_1a8 mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, anim_mode) == 0x1B4U, "DlImpactBillboardMtxEntity anim_mode mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, bone_index_1b5) == 0x1B5U,
              "DlImpactBillboardMtxEntity bone_index_1b5 mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, fx_active_1bd) == 0x1BDU,
              "DlImpactBillboardMtxEntity fx_active_1bd mismatch");
STATIC_ASSERT(offsetof(DlImpactBillboardMtxEntity, fx_scale_1c4) == 0x1C4U,
              "DlImpactBillboardMtxEntity fx_scale_1c4 mismatch");
#endif

#endif /* RENDER_DL_IMPACT_BILLBOARD_MTX_H */
