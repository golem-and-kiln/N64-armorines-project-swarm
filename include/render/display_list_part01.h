#ifndef RENDER_DISPLAY_LIST_PART01_H
#define RENDER_DISPLAY_LIST_PART01_H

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
typedef struct RenderDlPart01ScalarS32 {
    s32 value;
} RenderDlPart01ScalarS32;

STATIC_ASSERT(sizeof(RenderDlPart01ScalarS32) == 0x04U, "RenderDlPart01ScalarS32 size mismatch");

/* Pair of parameters passed to RenderFx_Get_0031 for an effect slot. */
typedef struct RenderDlPart01FxParam {
    s32 param0;
    s32 param1;
} RenderDlPart01FxParam;

STATIC_ASSERT(sizeof(RenderDlPart01FxParam) == 0x08U, "RenderDlPart01FxParam size mismatch");

/* Per-slot effect parameters, animation IDs, effect IDs, and sound IDs. */
typedef struct RenderDlPart01EffectTable {
    RenderDlPart01FxParam fx_params[RENDER_DL_PART01_TABLE_ENTRY_COUNT];
    u16 anim_ids[RENDER_DL_PART01_TABLE_ENTRY_COUNT];
    u16 fx_ids[RENDER_DL_PART01_TABLE_ENTRY_COUNT];
    u16 sound_ids[RENDER_DL_PART01_TABLE_ENTRY_COUNT];
} RenderDlPart01EffectTable;

STATIC_ASSERT(offsetof(RenderDlPart01EffectTable, anim_ids) == 0x70U,
              "RenderDlPart01EffectTable anim_ids mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01EffectTable, fx_ids) == 0x8CU,
              "RenderDlPart01EffectTable fx_ids mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01EffectTable, sound_ids) == 0xA8U,
              "RenderDlPart01EffectTable sound_ids mismatch");

/* Entry in the FX behavior flags table (kRenderTable_0009, 8-byte stride). */
typedef struct RenderDlPart01FxTableEntry {
    u32 flags;
    u32 reserved_04; /* TODO */
} RenderDlPart01FxTableEntry;

STATIC_ASSERT(sizeof(RenderDlPart01FxTableEntry) == 0x08U, "RenderDlPart01FxTableEntry size mismatch");

/* N64 RSP 16.16 fixed-point matrix (0x40 bytes per bone). */
typedef struct RenderDlPart01FixedMtx {
    u32 int_part[8];
    u32 frac_part[8];
} RenderDlPart01FixedMtx;

STATIC_ASSERT(sizeof(RenderDlPart01FixedMtx) == 0x40U, "RenderDlPart01FixedMtx size mismatch");

/* Shared type descriptor referenced at offset 0x100 of RenderDlPart01Entity. */
typedef struct RenderDlPart01ObjectType {
    u32 flags;
    u32 reserved_04[4]; /* TODO */
    s32 model_ctx;
    RenderDlPart01EffectTable *fx_table;
} RenderDlPart01ObjectType;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart01ObjectType, flags) == 0x00U, "RenderDlPart01ObjectType flags mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01ObjectType, model_ctx) == 0x14U,
              "RenderDlPart01ObjectType model_ctx mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01ObjectType, fx_table) == 0x18U,
              "RenderDlPart01ObjectType fx_table mismatch");
#endif

/* Static actor descriptor referenced at offset 0x14 of RenderDlPart01Actor. */
typedef struct RenderDlPart01ActorDesc {
    s32 kind;
} RenderDlPart01ActorDesc;

STATIC_ASSERT(offsetof(RenderDlPart01ActorDesc, kind) == 0x00U, "RenderDlPart01ActorDesc kind mismatch");

/* Actor/target record linked by hit results and entity attachments. */
typedef struct RenderDlPart01Actor {
    u8 active_type;
    u8 reserved_01[3]; /* TODO */
    Vec3f pos;
    void *surface;
    const RenderDlPart01ActorDesc *desc;
    u32 reserved_18[35]; /* TODO */
    RenderDlPart01FixedMtx *bone_mtx_table;
    u32 reserved_a8[14]; /* TODO */
    u32 status_flags;
    u32 reserved_e4[27]; /* TODO */
    u32 flags_150;
    u32 reserved_154[67]; /* TODO */
    RenderDlPart01ActorHitFn callback_260;
} RenderDlPart01Actor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart01Actor, active_type) == 0x00U, "RenderDlPart01Actor active_type mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Actor, pos) == 0x04U, "RenderDlPart01Actor pos mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Actor, surface) == 0x10U, "RenderDlPart01Actor surface mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Actor, desc) == 0x14U, "RenderDlPart01Actor desc mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Actor, bone_mtx_table) == 0xA4U,
              "RenderDlPart01Actor bone_mtx_table mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Actor, status_flags) == 0xE0U, "RenderDlPart01Actor status_flags mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Actor, flags_150) == 0x150U, "RenderDlPart01Actor flags_150 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Actor, callback_260) == 0x260U, "RenderDlPart01Actor callback_260 mismatch");
#endif

/* Pointer slot view for gRenderState_0085. */
typedef struct RenderDlPart01ActorSlot {
    RenderDlPart01Actor *actor;
} RenderDlPart01ActorSlot;

/* Hit bone/surface metadata overlaid on gRenderState_0087. */
typedef struct RenderDlPart01HitInfo87 {
    s32 hit_node_idx;
    u8 reserved_04[0x66]; /* TODO */
    u8 surface_kind_6a;
} RenderDlPart01HitInfo87;

STATIC_ASSERT(offsetof(RenderDlPart01HitInfo87, hit_node_idx) == 0x00U,
              "RenderDlPart01HitInfo87 hit_node_idx mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01HitInfo87, surface_kind_6a) == 0x6AU,
              "RenderDlPart01HitInfo87 surface_kind_6a mismatch");

/* Camera/billboard context holding precomputed view matrices. */
typedef struct RenderDlPart01CamCtx {
    u8 reserved_00[0xED4]; /* TODO */
    Matrix4f mtx_ed4;
    Matrix4f mtx_f14;
} RenderDlPart01CamCtx;

STATIC_ASSERT(offsetof(RenderDlPart01CamCtx, mtx_ed4) == 0xED4U, "RenderDlPart01CamCtx mtx_ed4 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01CamCtx, mtx_f14) == 0xF14U, "RenderDlPart01CamCtx mtx_f14 mismatch");

/* Display-list particle/projectile entity record. */
typedef struct RenderDlPart01Entity {
    u16 slot_00; /* TODO */
    u16 instance_id;
    Vec3f pos;
    void *surface;
    u32 reserved_14; /* TODO */
    Vec3f rot;
    u32 reserved_24[7]; /* TODO */
    Vec3f attach_offset_40;
    u32 flags;
    u32 reserved_50[44]; /* TODO */
    RenderDlPart01ObjectType *type_desc;
    u32 reserved_104[4]; /* TODO */
    RenderDlPart01Actor *parent_actor_114;
    s32 render_arg_118;
    RenderDlPart01Actor *attach_actor_11c;
    void *anim_node_120;
    u32 reserved_124[13]; /* TODO */
    Vec3f dir_158;
    Vec3f orient_164;
    Vec3f ang_vel_170;
    u32 reserved_17c[7]; /* TODO */
    u32 hit_flags_198;
    s8 hit_flag_19c;
    s8 hit_flag_19d;
    s8 hit_flag_19e;
    u8 reserved_19f; /* TODO */
    u32 reserved_1a0[2]; /* TODO */
    f32 scale_rate_1a8;
    u32 reserved_1ac[2]; /* TODO */
    s8 anim_mode;
    u8 bone_index_1b5;
    u8 reserved_1b6[7]; /* TODO */
    u8 fx_active_1bd;
    u8 reserved_1be[6]; /* TODO */
    f32 fx_scale_1c4;
} RenderDlPart01Entity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart01Entity, instance_id) == 0x02U, "RenderDlPart01Entity instance_id mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, pos) == 0x04U, "RenderDlPart01Entity pos mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, surface) == 0x10U, "RenderDlPart01Entity surface mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, rot) == 0x18U, "RenderDlPart01Entity rot mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, attach_offset_40) == 0x40U,
              "RenderDlPart01Entity attach_offset_40 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, flags) == 0x4CU, "RenderDlPart01Entity flags mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, type_desc) == 0x100U, "RenderDlPart01Entity type_desc mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, parent_actor_114) == 0x114U,
              "RenderDlPart01Entity parent_actor_114 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, render_arg_118) == 0x118U,
              "RenderDlPart01Entity render_arg_118 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, attach_actor_11c) == 0x11CU,
              "RenderDlPart01Entity attach_actor_11c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, anim_node_120) == 0x120U,
              "RenderDlPart01Entity anim_node_120 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, dir_158) == 0x158U, "RenderDlPart01Entity dir_158 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, orient_164) == 0x164U, "RenderDlPart01Entity orient_164 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, ang_vel_170) == 0x170U, "RenderDlPart01Entity ang_vel_170 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, hit_flags_198) == 0x198U,
              "RenderDlPart01Entity hit_flags_198 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, hit_flag_19c) == 0x19CU,
              "RenderDlPart01Entity hit_flag_19c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, hit_flag_19d) == 0x19DU,
              "RenderDlPart01Entity hit_flag_19d mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, hit_flag_19e) == 0x19EU,
              "RenderDlPart01Entity hit_flag_19e mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, scale_rate_1a8) == 0x1A8U,
              "RenderDlPart01Entity scale_rate_1a8 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, anim_mode) == 0x1B4U, "RenderDlPart01Entity anim_mode mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, bone_index_1b5) == 0x1B5U,
              "RenderDlPart01Entity bone_index_1b5 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, fx_active_1bd) == 0x1BDU,
              "RenderDlPart01Entity fx_active_1bd mismatch");
STATIC_ASSERT(offsetof(RenderDlPart01Entity, fx_scale_1c4) == 0x1C4U,
              "RenderDlPart01Entity fx_scale_1c4 mismatch");
#endif

#endif /* RENDER_DISPLAY_LIST_PART01_H */
