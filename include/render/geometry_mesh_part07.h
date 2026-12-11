#ifndef RENDER_GEOMETRY_MESH_PART07_H
#define RENDER_GEOMETRY_MESH_PART07_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_MESH_FLAG_0200            0x00000200U
#define RENDER_MESH_FLAG_ORIENT_LOCKED   0x00300000U
#define RENDER_MESH_FLAG_ANIM_INFO       0x00040000U
#define RENDER_MESH_FLAG_OVERRIDE_GROUP  0x00800000U

#define RENDER_MESH_ANIM_INFO_CACHE_TAG  4
#define RENDER_MESH_SHADOW_MTX_CMD       0xDA380007U
#define RENDER_MESH_SHADOW_OFFSET        0x1D0
#define RENDER_MESH_FRAME_MTX_BASE       0x380
#define RENDER_MESH_INV_THREE            0.3333333432674408f

/* 32-bit word view for byte-array globals (frame buffer index and fog active flag). */
typedef struct RenderMeshWordSlot {
    u32 value;
} RenderMeshWordSlot;

STATIC_ASSERT(sizeof(RenderMeshWordSlot) == 0x04U, "RenderMeshWordSlot size mismatch");

/* Single-byte typed view for converting integer addresses to void *. */
typedef struct RenderMeshByteSlot {
    u8 byte_val;
} RenderMeshByteSlot;

STATIC_ASSERT(sizeof(RenderMeshByteSlot) == 0x01U, "RenderMeshByteSlot size mismatch");

/* N64 RDP/RSP 64-bit display list command packet. */
typedef struct RenderMeshRdpCmd {
    u32 w0;
    u32 w1;
} RenderMeshRdpCmd;

STATIC_ASSERT(sizeof(RenderMeshRdpCmd) == 0x08U, "RenderMeshRdpCmd size mismatch");

/* Per-frame lighting slot stored inline on RenderMeshActor at 0x120 (0x18-byte stride). */
typedef struct RenderMeshLightSlot {
    u32 words[6]; /* TODO: identify light slot fields */
} RenderMeshLightSlot;

STATIC_ASSERT(sizeof(RenderMeshLightSlot) == 0x18U, "RenderMeshLightSlot size mismatch");

/* Static descriptor referenced by RenderMeshActor::desc. */
typedef struct RenderMeshActorDesc {
    u8 reserved_00[0x0E]; /* TODO: identify fields 0x00-0x0D */
    s8 primary_group;     /* 0x0E: primary render group index */
    u8 reserved_0f;       /* TODO: identify byte at 0x0F */
    s8 primary_frame;     /* 0x10: secondary/shadow group index */
} RenderMeshActorDesc;

STATIC_ASSERT(offsetof(RenderMeshActorDesc, primary_group) == 0x0EU,
              "RenderMeshActorDesc primary_group mismatch");
STATIC_ASSERT(offsetof(RenderMeshActorDesc, primary_frame) == 0x10U,
              "RenderMeshActorDesc primary_frame mismatch");

/* Transform owner holding inverse/local matrix at 0x150. */
typedef struct RenderMeshSubMtxOwner {
    u8 reserved_00[0x150]; /* TODO: identify fields 0x000-0x14F */
    Matrix4f mtx_150;      /* 0x150: orientation matrix */
} RenderMeshSubMtxOwner;

STATIC_ASSERT(offsetof(RenderMeshSubMtxOwner, mtx_150) == 0x150U,
              "RenderMeshSubMtxOwner mtx_150 mismatch");

/* Secondary sub-object attached to RenderMeshActor at 0x1BC. */
typedef struct RenderMeshSubObject {
    u8 reserved_00[0x574];           /* TODO: identify fields 0x000-0x573 */
    RenderMeshSubMtxOwner *mtx_owner; /* 0x574: transform matrix owner */
} RenderMeshSubObject;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshSubObject, mtx_owner) == 0x574U,
              "RenderMeshSubObject mtx_owner mismatch");
#endif

/* Triangle/surface vertex triple referenced at RenderMeshActor+0x10. */
typedef struct RenderMeshTriRef {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    Vec3f *v0;       /* 0x04: first vertex */
    Vec3f *v1;       /* 0x08: second vertex */
    Vec3f *v2;       /* 0x0C: third vertex */
} RenderMeshTriRef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshTriRef, v0) == 0x04U, "RenderMeshTriRef v0 mismatch");
STATIC_ASSERT(offsetof(RenderMeshTriRef, v1) == 0x08U, "RenderMeshTriRef v1 mismatch");
STATIC_ASSERT(offsetof(RenderMeshTriRef, v2) == 0x0CU, "RenderMeshTriRef v2 mismatch");
#endif

/* Actor instance fields accessed by render mesh helpers. */
typedef struct RenderMeshActor {
    u32 reserved_00;                  /* TODO: identify header word at 0x00 */
    Vec3f pos;                        /* 0x04: actor world position */
    RenderMeshTriRef *tri_10;         /* 0x10: current floor/surface triangle */
    RenderMeshActorDesc *desc;        /* 0x14: actor static descriptor */
    u32 reserved_18[17];              /* TODO: identify fields 0x18-0x5B */
    f32 yaw;                          /* 0x5C: actor yaw angle */
    u32 reserved_60[17];              /* TODO: identify fields 0x60-0xA3 */
    s32 mtx_addr;                     /* 0xA4: current transform matrix handle/address */
    s32 prev_mtx_addr;                /* 0xA8: previous transform matrix handle/address */
    s32 word_ac;                      /* 0xAC: matrix state cleared on reset */
    u32 reserved_b0[12];              /* TODO: identify fields 0xB0-0xDF */
    u32 status_flags;                 /* 0xE0: actor status bitflags */
    u32 reserved_e4[15];              /* TODO: identify fields 0xE4-0x11F */
    RenderMeshLightSlot frame_lights[2]; /* 0x120: double-buffered lighting slots */
    u32 world_evt_150[3];             /* 0x150: world-event sub-block */
    u32 group_mask_15c;               /* 0x15C: active mesh group bitmask */
    u8 reserved_160;                  /* TODO: identify byte at 0x160 */
    s8 anim_state_161;                /* 0x161: signed animation state parameter */
    u8 reserved_162[2];               /* TODO: identify bytes 0x162-0x163 */
    u32 reserved_164[10];             /* TODO: identify fields 0x164-0x18B */
    u32 flags_18c;                    /* 0x18C: extended render flags */
    u32 reserved_190[11];             /* TODO: identify fields 0x190-0x1BB */
    RenderMeshSubObject *sub_obj_1bc; /* 0x1BC: attached sub-object */
} RenderMeshActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshActor, pos) == 0x04U, "RenderMeshActor pos mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, tri_10) == 0x10U, "RenderMeshActor tri_10 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, desc) == 0x14U, "RenderMeshActor desc mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, yaw) == 0x5CU, "RenderMeshActor yaw mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, mtx_addr) == 0xA4U, "RenderMeshActor mtx_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, prev_mtx_addr) == 0xA8U,
              "RenderMeshActor prev_mtx_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, word_ac) == 0xACU, "RenderMeshActor word_ac mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, status_flags) == 0xE0U,
              "RenderMeshActor status_flags mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, frame_lights) == 0x120U,
              "RenderMeshActor frame_lights mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, world_evt_150) == 0x150U,
              "RenderMeshActor world_evt_150 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, group_mask_15c) == 0x15CU,
              "RenderMeshActor group_mask_15c mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_state_161) == 0x161U,
              "RenderMeshActor anim_state_161 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, flags_18c) == 0x18CU,
              "RenderMeshActor flags_18c mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, sub_obj_1bc) == 0x1BCU,
              "RenderMeshActor sub_obj_1bc mismatch");
#endif

/* Pose event descriptor passed to mesh/shadow submission helpers. */
typedef struct RenderMeshEventDesc {
    s32 ctx_flag;         /* 0x00: non-zero submits model to CoreCtx */
    s32 render_flag;      /* 0x04: non-zero invokes RenderMesh_Update_0035 */
    s32 base_obj_addr;    /* 0x08: base object address for shadow/frame matrices */
    void *model_handle;   /* 0x0C: model handle */
    u32 reserved_10[2];   /* TODO: identify fields 0x10-0x17 */
    s32 group_idx;        /* 0x18: active mesh group index */
    s32 shadow_group_idx; /* 0x1C: secondary/shadow mesh group index */
} RenderMeshEventDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshEventDesc, render_flag) == 0x04U,
              "RenderMeshEventDesc render_flag mismatch");
STATIC_ASSERT(offsetof(RenderMeshEventDesc, base_obj_addr) == 0x08U,
              "RenderMeshEventDesc base_obj_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshEventDesc, model_handle) == 0x0CU,
              "RenderMeshEventDesc model_handle mismatch");
STATIC_ASSERT(offsetof(RenderMeshEventDesc, group_idx) == 0x18U,
              "RenderMeshEventDesc group_idx mismatch");
STATIC_ASSERT(offsetof(RenderMeshEventDesc, shadow_group_idx) == 0x1CU,
              "RenderMeshEventDesc shadow_group_idx mismatch");
#endif

/* Per-group effect table entry fetched from offset-table slot 4. */
typedef struct RenderMeshFxGroupEntry {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    s32 fx_count;    /* 0x04: effect entry count */
    s32 fx_data[1];  /* 0x08: effect descriptor stream */
} RenderMeshFxGroupEntry;

STATIC_ASSERT(offsetof(RenderMeshFxGroupEntry, fx_count) == 0x04U,
              "RenderMeshFxGroupEntry fx_count mismatch");
STATIC_ASSERT(offsetof(RenderMeshFxGroupEntry, fx_data) == 0x08U,
              "RenderMeshFxGroupEntry fx_data mismatch");

/* Actor transform block holding 3D scale at 0x40. */
typedef struct RenderMeshActorTransform {
    u32 reserved_00[16]; /* TODO: identify fields 0x00-0x3F */
    Vec3f scale;         /* 0x40: actor scale vector */
} RenderMeshActorTransform;

STATIC_ASSERT(offsetof(RenderMeshActorTransform, scale) == 0x40U,
              "RenderMeshActorTransform scale mismatch");

/* Anim object descriptor containing ROM offsets/sizes and render flags. */
typedef struct RenderMeshAnimObject {
    u32 reserved_00[44];    /* TODO: identify fields 0x00-0xAF */
    s32 anim_info_rom_addr; /* 0xB0: anim object info ROM offset */
    u32 reserved_b4;        /* TODO: identify word at 0xB4 */
    s32 geom_rom_addr;      /* 0xB8: anim geometry ROM offset */
    s32 anim_info_rom_size; /* 0xBC: anim object info byte size */
    s32 geom_rom_size;      /* 0xC0: anim geometry byte size */
    u32 reserved_c4[7];     /* TODO: identify fields 0xC4-0xDF */
    u32 flags;              /* 0xE0: anim object flags */
} RenderMeshAnimObject;

STATIC_ASSERT(offsetof(RenderMeshAnimObject, anim_info_rom_addr) == 0xB0U,
              "RenderMeshAnimObject anim_info_rom_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimObject, geom_rom_addr) == 0xB8U,
              "RenderMeshAnimObject geom_rom_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimObject, anim_info_rom_size) == 0xBCU,
              "RenderMeshAnimObject anim_info_rom_size mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimObject, geom_rom_size) == 0xC0U,
              "RenderMeshAnimObject geom_rom_size mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimObject, flags) == 0xE0U,
              "RenderMeshAnimObject flags mismatch");

/* Anim object info header entry returned by SwarmOffsetTable_GetEntry(table, 0). */
typedef struct RenderMeshAnimInfoHeader {
    u8 reserved_00[0x1E]; /* TODO: identify fields 0x00-0x1D */
    u16 anim_fx_id;       /* 0x1E: effect lookup ID */
} RenderMeshAnimInfoHeader;

STATIC_ASSERT(offsetof(RenderMeshAnimInfoHeader, anim_fx_id) == 0x1EU,
              "RenderMeshAnimInfoHeader anim_fx_id mismatch");

/* Model metadata record read by RenderMesh_Update_0061. */
typedef struct RenderMeshModelMeta {
    u8 reserved_00[0x66]; /* TODO: identify fields 0x00-0x65 */
    u8 meta_byte_66;      /* 0x66: model surface/material byte */
} RenderMeshModelMeta;

STATIC_ASSERT(offsetof(RenderMeshModelMeta, meta_byte_66) == 0x66U,
              "RenderMeshModelMeta meta_byte_66 mismatch");

#endif /* RENDER_GEOMETRY_MESH_PART07_H */
