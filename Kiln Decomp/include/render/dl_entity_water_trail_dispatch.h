#ifndef RENDER_DL_ENTITY_WATER_TRAIL_DISPATCH_H
#define RENDER_DL_ENTITY_WATER_TRAIL_DISPATCH_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_DL_INVALID_ID 0xFFFFU

#define RENDER_DL_SURFACE_WATER_CHECK 0x0001U
#define RENDER_DL_ZONE_NO_WATER 0x01000000U

#define RENDER_DL_FLAG_SUBMERGED 0x00000004U
#define RENDER_DL_FLAG_POOL_ALLOC 0x00000100U
#define RENDER_DL_FLAG_RENDERED 0x00100000U
#define RENDER_DL_FLAG_ACTIVE_LIST 0x01000000U
#define RENDER_DL_TYPE_FLAG_HEAD_INSERT 0x00002000U

#define RENDER_DL_SLOT_WALK_A 10
#define RENDER_DL_SLOT_WALK_B 11
#define RENDER_DL_SLOT_SWIM_A 12
#define RENDER_DL_SLOT_SWIM_B 13

#define RENDER_DL_TABLE_ENTRY_COUNT 14
#define RENDER_DL_BUCKET_COUNT 256
#define RENDER_DL_TRAIL_DISPATCH_FLAGS 0x0020E001

/* Pair of parameters passed to RenderFx_Get_0031 for an effect slot. */
typedef struct RenderDlFxParam {
    s32 param0;
    s32 param1;
} RenderDlFxParam;

STATIC_ASSERT(sizeof(RenderDlFxParam) == 0x08U, "RenderDlFxParam size mismatch");

/* Per-slot effect parameters, animation IDs, effect IDs, and sound IDs. */
typedef struct RenderDlEffectTable {
    RenderDlFxParam fx_params[RENDER_DL_TABLE_ENTRY_COUNT];
    u16 anim_ids[RENDER_DL_TABLE_ENTRY_COUNT];
    u16 fx_ids[RENDER_DL_TABLE_ENTRY_COUNT];
    u16 sound_ids[RENDER_DL_TABLE_ENTRY_COUNT];
} RenderDlEffectTable;

STATIC_ASSERT(offsetof(RenderDlEffectTable, anim_ids) == 0x70U, "RenderDlEffectTable anim_ids mismatch");
STATIC_ASSERT(offsetof(RenderDlEffectTable, fx_ids) == 0x8CU, "RenderDlEffectTable fx_ids mismatch");
STATIC_ASSERT(offsetof(RenderDlEffectTable, sound_ids) == 0xA8U, "RenderDlEffectTable sound_ids mismatch");

/* Sub-configuration holding trail interpolation step count. */
typedef struct RenderDlSubConfig {
    u8 pad_00[0x0C]; /* 0x00: unreferenced padding */
    s8 trail_steps;
} RenderDlSubConfig;

STATIC_ASSERT(offsetof(RenderDlSubConfig, trail_steps) == 0x0CU, "RenderDlSubConfig trail_steps mismatch");

/* Shared type descriptor referenced at offset 0x100 of RenderDlEntity. */
typedef struct RenderDlObjectType {
    u32 flags;
    u32 pad_04[4]; /* 0x04: unreferenced padding */
    s32 model_ctx;
    RenderDlEffectTable *fx_table;
    u32 pad_1c[7]; /* 0x1C: unreferenced padding */
    RenderDlSubConfig *sub_cfg;
} RenderDlObjectType;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlObjectType, flags) == 0x00U, "RenderDlObjectType flags mismatch");
STATIC_ASSERT(offsetof(RenderDlObjectType, model_ctx) == 0x14U, "RenderDlObjectType model_ctx mismatch");
STATIC_ASSERT(offsetof(RenderDlObjectType, fx_table) == 0x18U, "RenderDlObjectType fx_table mismatch");
STATIC_ASSERT(offsetof(RenderDlObjectType, sub_cfg) == 0x38U, "RenderDlObjectType sub_cfg mismatch");
#endif

/* Surface/zone link stored on an entity at offset 0x10. */
typedef struct RenderDlSurfaceDesc {
    u16 pad_00; /* 0x00: unreferenced padding */
    u16 flags;
} RenderDlSurfaceDesc;

STATIC_ASSERT(offsetof(RenderDlSurfaceDesc, flags) == 0x02U, "RenderDlSurfaceDesc flags mismatch");

/* Zone metadata returned by RenderSet_Update_0012. */
typedef struct RenderDlZoneInfo {
    u32 pad_00[8]; /* 0x00: unreferenced padding */
    f32 water_height;
    u32 pad_24[8]; /* 0x24: unreferenced padding */
    u32 flags;
} RenderDlZoneInfo;

STATIC_ASSERT(offsetof(RenderDlZoneInfo, water_height) == 0x20U, "RenderDlZoneInfo water_height mismatch");
STATIC_ASSERT(offsetof(RenderDlZoneInfo, flags) == 0x44U, "RenderDlZoneInfo flags mismatch");

/* Active looping sound handle stored on an entity at offset 0x1C0. */
typedef struct RenderDlSoundHandle {
    u32 pad_00[2]; /* 0x00: unreferenced padding */
    s32 active_id;
    s32 sound_id;
} RenderDlSoundHandle;

STATIC_ASSERT(offsetof(RenderDlSoundHandle, active_id) == 0x08U, "RenderDlSoundHandle active_id mismatch");
STATIC_ASSERT(offsetof(RenderDlSoundHandle, sound_id) == 0x0CU, "RenderDlSoundHandle sound_id mismatch");

/* Active camera/render view context referenced by gWorldState_0089. */
typedef struct RenderDlCameraCtx {
    u8 pad_00[0x210]; /* 0x00: unreferenced padding */
    Matrix4f view_mtx;
} RenderDlCameraCtx;

STATIC_ASSERT(offsetof(RenderDlCameraCtx, view_mtx) == 0x210U, "RenderDlCameraCtx view_mtx mismatch");

/* 64-byte matrix/transform block. */
typedef struct RenderDlMatrixBlock {
    u32 words[16];
} RenderDlMatrixBlock;

STATIC_ASSERT(sizeof(RenderDlMatrixBlock) == 0x40U, "RenderDlMatrixBlock size mismatch");

/* 24-byte per-frame context slot. */
typedef struct RenderDlCtxSlot {
    u8 pad_00[0x18]; /* 0x00: unreferenced padding */
} RenderDlCtxSlot;

STATIC_ASSERT(sizeof(RenderDlCtxSlot) == 0x18U, "RenderDlCtxSlot size mismatch");

/* Renderable display-list entity / particle instance. */
typedef struct RenderDlEntity {
    u16 pad_00; /* 0x00: unreferenced padding */
    u16 instance_id;
    Vec3f pos;
    RenderDlSurfaceDesc *surface;
    u32 pad_14; /* 0x14: unreferenced padding */
    Vec3f rot;
    u32 camera_override;
    u32 pad_28[9]; /* 0x28: unreferenced padding */
    u32 flags;
    RenderDlMatrixBlock mtx_slots[2];
    RenderDlCtxSlot ctx_slots[2];
    RenderDlObjectType *type_desc;
    u32 pad_104[4]; /* 0x104: unreferenced padding */
    s32 render_arg_114;
    s32 render_arg_118;
    s32 render_arg_11C;
    s32 render_arg_120;
    u32 pad_124[10]; /* 0x124: unreferenced padding */
    Vec3f prev_pos;
    u32 pad_158[23]; /* 0x158: unreferenced padding */
    s8 anim_mode;
    u8 pad_1b5[3]; /* 0x1B5: unreferenced padding */
    u32 pad_1b8[2]; /* 0x1B8: unreferenced padding */
    RenderDlSoundHandle *sound_handle;
    u32 pad_1c4; /* 0x1C4: unreferenced padding */
    SwarmListHeader *owner_list;
    u32 pad_1cc[2]; /* 0x1CC: unreferenced padding */
    struct RenderDlEntity *active_prev;
    struct RenderDlEntity *active_next;
} RenderDlEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlEntity, pos) == 0x04U, "RenderDlEntity pos mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, surface) == 0x10U, "RenderDlEntity surface mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, rot) == 0x18U, "RenderDlEntity rot mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, camera_override) == 0x24U, "RenderDlEntity camera_override mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, flags) == 0x4CU, "RenderDlEntity flags mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, mtx_slots) == 0x50U, "RenderDlEntity mtx_slots mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, ctx_slots) == 0xD0U, "RenderDlEntity ctx_slots mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, type_desc) == 0x100U, "RenderDlEntity type_desc mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, render_arg_114) == 0x114U, "RenderDlEntity render_arg_114 mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, render_arg_118) == 0x118U, "RenderDlEntity render_arg_118 mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, render_arg_11C) == 0x11CU, "RenderDlEntity render_arg_11C mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, render_arg_120) == 0x120U, "RenderDlEntity render_arg_120 mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, prev_pos) == 0x14CU, "RenderDlEntity prev_pos mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, anim_mode) == 0x1B4U, "RenderDlEntity anim_mode mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, sound_handle) == 0x1C0U, "RenderDlEntity sound_handle mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, owner_list) == 0x1C8U, "RenderDlEntity owner_list mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, active_prev) == 0x1D4U, "RenderDlEntity active_prev mismatch");
STATIC_ASSERT(offsetof(RenderDlEntity, active_next) == 0x1D8U, "RenderDlEntity active_next mismatch");
#endif

/* Display-list entity pool containing free, active, and priority-bucketed lists. */
typedef struct RenderDlPool {
    u8 pad_00[0x7800]; /* 0x00: unreferenced padding */
    SwarmListHeader free_list;
    SwarmListHeader active_list;
    SwarmListHeader bucket_lists[RENDER_DL_BUCKET_COUNT];
} RenderDlPool;

STATIC_ASSERT(offsetof(RenderDlPool, free_list) == 0x7800U, "RenderDlPool free_list mismatch");
STATIC_ASSERT(offsetof(RenderDlPool, active_list) == 0x7814U, "RenderDlPool active_list mismatch");
STATIC_ASSERT(offsetof(RenderDlPool, bucket_lists) == 0x7828U, "RenderDlPool bucket_lists mismatch");

#endif /* RENDER_DL_ENTITY_WATER_TRAIL_DISPATCH_H */
