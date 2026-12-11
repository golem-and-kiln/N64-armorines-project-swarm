#ifndef RENDER_GEOMETRY_MESH_PART03_H
#define RENDER_GEOMETRY_MESH_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_MESH_FLAG_SKIP_TARGET   0x00000001U
#define RENDER_MESH_FLAG_ORIENT_LOCKED 0x00300000U
#define RENDER_MESH_FLAG_FORCE_FX      0x04000000U

#define RENDER_MESH_FX_FLAG_GROUP_MASK 0x00000004U

#define RENDER_MESH_WOBBLE_MASK        0x000000C3
#define RENDER_MESH_WOBBLE_PHASE_MASK  0x00000038
#define RENDER_MESH_WOBBLE_ALT_FLAG    0x00000004

#define RENDER_MESH_WOBBLE_MODE_01     0x01
#define RENDER_MESH_WOBBLE_MODE_02     0x02
#define RENDER_MESH_WOBBLE_MODE_40     0x40
#define RENDER_MESH_WOBBLE_MODE_82     0x82

#define RENDER_MESH_WOBBLE_TABLE_LEN   120U
#define RENDER_MESH_PI_F               3.1415927410125732f
#define RENDER_MESH_HALF_PI_F          1.5707963705062866f
#define RENDER_MESH_HALF_DEG_TO_RAD_F  0.00872664712369442f
#define RENDER_MESH_WOBBLE_01_SCALE_F  0.699999988079071f

/* 32-bit unsigned counter view for byte-array globals. */
typedef struct RenderMeshCounterSlot {
    u32 value;
} RenderMeshCounterSlot;

STATIC_ASSERT(sizeof(RenderMeshCounterSlot) == 0x04U, "RenderMeshCounterSlot size mismatch");

/* Entry in the FX dispatch table (kRenderTable_0009, 8-byte stride). */
typedef struct RenderMeshFxTableEntry {
    u32 flags;
    u32 reserved_04; /* TODO: identify second word in FX table entry */
} RenderMeshFxTableEntry;

STATIC_ASSERT(sizeof(RenderMeshFxTableEntry) == 0x08U, "RenderMeshFxTableEntry size mismatch");

/* N64 RSP 16.16 fixed-point matrix (0x40 bytes per bone). */
typedef struct RenderMeshFixedMtx {
    u32 int_part[8];
    u32 frac_part[8];
} RenderMeshFixedMtx;

STATIC_ASSERT(sizeof(RenderMeshFixedMtx) == 0x40U, "RenderMeshFixedMtx size mismatch");

/* Animation event marker entry emitted by mesh FX dispatchers. */
typedef struct RenderMeshFxMarker {
    u16 trigger_frame;
    u16 marker_type;
    s16 bone_index;
    u16 reserved_06; /* TODO: identify padding/flags at 0x06 */
    Vec3f local_pos;
    s32 fx_param0;
    s32 fx_param1;
} RenderMeshFxMarker;

STATIC_ASSERT(sizeof(RenderMeshFxMarker) == 0x1CU, "RenderMeshFxMarker size mismatch");
STATIC_ASSERT(offsetof(RenderMeshFxMarker, marker_type) == 0x02U, "RenderMeshFxMarker marker_type mismatch");
STATIC_ASSERT(offsetof(RenderMeshFxMarker, bone_index) == 0x04U, "RenderMeshFxMarker bone_index mismatch");
STATIC_ASSERT(offsetof(RenderMeshFxMarker, local_pos) == 0x08U, "RenderMeshFxMarker local_pos mismatch");
STATIC_ASSERT(offsetof(RenderMeshFxMarker, fx_param0) == 0x14U, "RenderMeshFxMarker fx_param0 mismatch");
STATIC_ASSERT(offsetof(RenderMeshFxMarker, fx_param1) == 0x18U, "RenderMeshFxMarker fx_param1 mismatch");

/* Bone metadata record inside a model's offset-table group entry. */
typedef struct RenderMeshBoneMeta {
    u8 reserved_00[0x64]; /* TODO: identify fields 0x00-0x63 */
    s8 next_node_64;      /* 0x64: next node index in bone chain (-1 if end) */
    u8 flags_65;          /* 0x65: bone flags (bits 0..1 == 3 skips chain) */
    u8 reserved_66[2];    /* TODO: identify bytes 0x66-0x67 */
    u32 reserved_68;      /* TODO: identify word at 0x68 */
    u32 group_mask_6c;    /* 0x6C: group visibility bitmask */
} RenderMeshBoneMeta;

STATIC_ASSERT(offsetof(RenderMeshBoneMeta, next_node_64) == 0x64U, "RenderMeshBoneMeta next_node_64 mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneMeta, flags_65) == 0x65U, "RenderMeshBoneMeta flags_65 mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneMeta, group_mask_6c) == 0x6CU, "RenderMeshBoneMeta group_mask_6c mismatch");

/* Bone chain tracking state updated by RenderMesh_Update_0030. */
typedef struct RenderMeshBoneChainState {
    u8 reserved_00[0x12]; /* TODO: identify fields 0x00-0x11 */
    s8 count_12;          /* 0x12: chain step/counter */
    u8 reserved_13;       /* TODO: identify byte at 0x13 */
    s8 chain_ids_14[4];   /* 0x14: up to 4 chained bone indices */
    Vec3f dir_18;         /* 0x18: normalized orientation axis */
    u8 reserved_24[0x10]; /* TODO: identify fields 0x24-0x33 */
    s8 type_34;           /* 0x34: state type tag (0x3D skips update) */
} RenderMeshBoneChainState;

STATIC_ASSERT(offsetof(RenderMeshBoneChainState, count_12) == 0x12U, "RenderMeshBoneChainState count_12 mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneChainState, chain_ids_14) == 0x14U, "RenderMeshBoneChainState chain_ids_14 mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneChainState, dir_18) == 0x18U, "RenderMeshBoneChainState dir_18 mismatch");
STATIC_ASSERT(offsetof(RenderMeshBoneChainState, type_34) == 0x34U, "RenderMeshBoneChainState type_34 mismatch");

/* Target transform with position vector at offset 0x30. */
typedef struct RenderMeshTargetTransform {
    u8 reserved_00[0x30]; /* TODO: identify fields 0x00-0x2F */
    Vec3f pos_30;         /* 0x30: world position */
} RenderMeshTargetTransform;

STATIC_ASSERT(offsetof(RenderMeshTargetTransform, pos_30) == 0x30U, "RenderMeshTargetTransform pos_30 mismatch");

/* Static descriptor referenced by RenderMeshActor::desc. */
typedef struct RenderMeshActorDesc {
    s32 actor_kind; /* 0x00: actor class/kind (4 enables pitch quaternion) */
} RenderMeshActorDesc;

/* Transform owner holding orientation quaternion at 0x130. */
typedef struct RenderMeshMtxOwner {
    u8 reserved_00[0x130]; /* TODO: identify fields 0x000-0x12F */
    Quat4f quat_130;       /* 0x130: locked orientation quaternion */
} RenderMeshMtxOwner;

STATIC_ASSERT(offsetof(RenderMeshMtxOwner, quat_130) == 0x130U, "RenderMeshMtxOwner quat_130 mismatch");

/* Secondary sub-object attached to RenderMeshActor at 0x1BC. */
typedef struct RenderMeshSubObject {
    u8 reserved_00[0x574];           /* TODO: identify fields 0x000-0x573 */
    RenderMeshMtxOwner *mtx_owner;   /* 0x574: transform matrix owner */
} RenderMeshSubObject;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshSubObject, mtx_owner) == 0x574U, "RenderMeshSubObject mtx_owner mismatch");
#endif

/* Actor instance fields accessed by mesh FX dispatch and orientation helpers. */
typedef struct RenderMeshActor {
    u32 reserved_00;                  /* TODO: identify header word at 0x00 */
    Vec3f pos;                        /* 0x04: actor world position */
    u32 reserved_10;                  /* TODO: identify field at 0x10 */
    RenderMeshActorDesc *desc;        /* 0x14: actor static descriptor */
    u32 reserved_18[13];              /* TODO: identify fields 0x18-0x4B */
    Quat4f orient_quat_4c;            /* 0x4C: base orientation quaternion */
    f32 yaw;                          /* 0x5C: actor yaw angle */
    f32 height_offset_60;             /* 0x60: vertical aim offset */
    Matrix4f transform_mtx;           /* 0x64: world transform matrix */
    s32 mtx_addr;                     /* 0xA4: fixed-point bone matrix table address */
    u32 reserved_a8[7];               /* TODO: identify fields 0xA8-0xC3 */
    u16 actor_type_c4;                /* 0xC4: actor type ID */
    u16 reserved_c6;                  /* TODO: identify halfword at 0xC6 */
    u32 reserved_c8[6];               /* TODO: identify fields 0xC8-0xDF */
    u32 status_flags;                 /* 0xE0: actor status bitflags */
    u8 anim_slot_e4[0x70];            /* 0xE4: embedded default anim state */
    s32 active_154;                   /* 0x154: targetable/active state */
    u32 reserved_158;                 /* TODO: identify field at 0x158 */
    u32 group_mask_15c;               /* 0x15C: active mesh group bitmask */
    u32 reserved_160[23];             /* TODO: identify fields 0x160-0x1BB */
    RenderMeshSubObject *sub_obj_1bc; /* 0x1BC: attached sub-object */
    u32 reserved_1c0[43];             /* TODO: identify fields 0x1C0-0x26B */
    f32 pitch_26c;                    /* 0x26C: actor pitch angle */
} RenderMeshActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshActor, pos) == 0x04U, "RenderMeshActor pos mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, desc) == 0x14U, "RenderMeshActor desc mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, orient_quat_4c) == 0x4CU, "RenderMeshActor orient_quat_4c mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, yaw) == 0x5CU, "RenderMeshActor yaw mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, transform_mtx) == 0x64U, "RenderMeshActor transform_mtx mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, mtx_addr) == 0xA4U, "RenderMeshActor mtx_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, actor_type_c4) == 0xC4U, "RenderMeshActor actor_type_c4 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, status_flags) == 0xE0U, "RenderMeshActor status_flags mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_slot_e4) == 0xE4U, "RenderMeshActor anim_slot_e4 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, active_154) == 0x154U, "RenderMeshActor active_154 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, group_mask_15c) == 0x15CU, "RenderMeshActor group_mask_15c mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, sub_obj_1bc) == 0x1BCU, "RenderMeshActor sub_obj_1bc mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, pitch_26c) == 0x26CU, "RenderMeshActor pitch_26c mismatch");
#endif

#endif /* RENDER_GEOMETRY_MESH_PART03_H */
