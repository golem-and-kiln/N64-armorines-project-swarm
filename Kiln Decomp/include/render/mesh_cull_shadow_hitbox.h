#ifndef RENDER_MESH_CULL_SHADOW_HITBOX_H
#define RENDER_MESH_CULL_SHADOW_HITBOX_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_MESH_FLAG_SKIP_CULL       0x00000200U
#define RENDER_MESH_FLAG_LOCK_ANIM       0x00000400U
#define RENDER_MESH_FLAG_ACTIVE          0x00002000U
#define RENDER_MESH_FLAG_ANIM_INFO       0x00040000U
#define RENDER_MESH_FLAG_SUBOBJ_HIDE     0x00100000U
#define RENDER_MESH_FLAG_FORCE_VIS       0x00200000U
#define RENDER_MESH_FLAG_ORIENT_LOCKED   0x00300000U
#define RENDER_MESH_FLAG_TICK_COUNT      0x08000000U
#define RENDER_MESH_EXT_FLAG_SKIP_UPDATE 0x00400000U
#define RENDER_MESH_TRI_FLAG_NO_SHADOW   0x4000U

#define RENDER_MESH_SECTOR_NONE          0xFFFFU
#define RENDER_MESH_ACTOR_KIND_PLAYER    0x0BU
#define RENDER_MESH_ACTOR_KIND_LIMIT     0x10U

#define RENDER_MESH_POS_CLAMP_MAX        20000.0f
#define RENDER_MESH_SHADOW_SCALE_SHIFT   0.1
#define RENDER_MESH_SHADOW_ALT_SCALE     0.5
#define RENDER_MESH_SHADOW_STD_SCALE     0.7
#define RENDER_MESH_SHADOW_ALT_Y_OFFSET  15.359999656677246f
#define RENDER_MESH_SHADOW_ALPHA_SLOPE   1.2207031522848417
#define RENDER_MESH_SHADOW_ALPHA_BASE    200.0
#define RENDER_MESH_SHADOW_ALPHA_MAX     255.0
#define RENDER_MESH_SHADOW_ALPHA_BLEND   0.5
#define RENDER_MESH_HIT_BOX_INV_EIGHT    0.125f
#define RENDER_MESH_FLOAT_MAX            3.4028234663852886e+38f
#define RENDER_MESH_SHORT_ANGLE_TO_RAD   9.5876726845745e-05f
#define RENDER_MESH_HALF_ANGLE_SCALE     0.5f

typedef struct RenderMeshWordSlot {
    u32 value;
} RenderMeshWordSlot;

STATIC_ASSERT(sizeof(RenderMeshWordSlot) == 0x04U, "RenderMeshWordSlot size mismatch");

typedef struct RenderMeshActorDesc {
    s32 actor_kind;
} RenderMeshActorDesc;

typedef struct RenderMeshTriSurface {
    u16 pad_00; /* 0x00: unreferenced padding */
    u16 flags_02;
    u32 pad_04[6]; /* 0x04: unreferenced padding */
    u32 layer_mask_1c;
} RenderMeshTriSurface;

STATIC_ASSERT(offsetof(RenderMeshTriSurface, flags_02) == 0x02U, "RenderMeshTriSurface flags_02 mismatch");
STATIC_ASSERT(offsetof(RenderMeshTriSurface, layer_mask_1c) == 0x1CU, "RenderMeshTriSurface layer_mask_1c mismatch");

typedef struct RenderMeshSubObject {
    u8 pad_00[0x7C8]; /* 0x00: unreferenced padding */
    s32 hide_flag_7c8;
} RenderMeshSubObject;

STATIC_ASSERT(offsetof(RenderMeshSubObject, hide_flag_7c8) == 0x7C8U, "RenderMeshSubObject hide_flag_7c8 mismatch");

typedef struct RenderMeshViewCtx {
    u8 pad_00[0x64]; /* 0x00: unreferenced padding */
    u32 layer_mask_64;
    u8 pad_68[0x278]; /* 0x68: unreferenced padding */
    u8 cull_ctx_2e0[0x60]; /* 0x2E0: frustum/culling context passed to Hud_Calc_0005 */
    BBox3f cull_bounds_340;
} RenderMeshViewCtx;

STATIC_ASSERT(offsetof(RenderMeshViewCtx, layer_mask_64) == 0x64U, "RenderMeshViewCtx layer_mask_64 mismatch");
STATIC_ASSERT(offsetof(RenderMeshViewCtx, cull_ctx_2e0) == 0x2E0U, "RenderMeshViewCtx cull_ctx_2e0 mismatch");
STATIC_ASSERT(offsetof(RenderMeshViewCtx, cull_bounds_340) == 0x340U, "RenderMeshViewCtx cull_bounds_340 mismatch");

typedef struct RenderMeshHitRegion {
    Vec3f corners[8];
    u32 pad_60[2]; /* 0x60: unreferenced padding */
    f32 scale_68;
    u32 group_mask_6c;
} RenderMeshHitRegion;

STATIC_ASSERT(sizeof(RenderMeshHitRegion) == 0x70U, "RenderMeshHitRegion size mismatch");
STATIC_ASSERT(offsetof(RenderMeshHitRegion, scale_68) == 0x68U, "RenderMeshHitRegion scale_68 mismatch");
STATIC_ASSERT(offsetof(RenderMeshHitRegion, group_mask_6c) == 0x6CU, "RenderMeshHitRegion group_mask_6c mismatch");

typedef struct RenderMeshDrawPacket {
    s32 draw_primary;
    s32 draw_secondary;
    void *view;
    SwarmOffsetTable **geom_handle;
    Vec3f *offset_vec;
    s32 aux_param_14; /* 0x14: auxiliary draw packet parameter cleared to 0 */
    s32 flag_a;
    s32 flag_b;
} RenderMeshDrawPacket;

typedef struct RenderMeshActorInitEntry {
    u32 pad_00; /* 0x00: unreferenced padding */
    void (*on_init)(void *actor, void *world_evt);
} RenderMeshActorInitEntry;

typedef struct RenderMeshPlayerSlot {
    u8 primary_actor[0x2B0]; /* 0x000: primary player actor storage */
    u8 secondary_actor[0xD18U - 0x2B0U]; /* 0x2B0: secondary player actor storage */
} RenderMeshPlayerSlot;

STATIC_ASSERT(sizeof(RenderMeshPlayerSlot) == 0xD18U, "RenderMeshPlayerSlot size mismatch");
STATIC_ASSERT(offsetof(RenderMeshPlayerSlot, secondary_actor) == 0x2B0U, "RenderMeshPlayerSlot secondary_actor mismatch");

typedef struct RenderMeshSpawnDesc {
    s32 model_data_addr_00;
    Vec3f pos;
    Vec3f scale;
    u16 type_id_1c;
    u16 alt_id_1e;
    u16 sector_id_20;
    u16 table_id_22;
    s16 yaw_raw_24;
    u8 actor_flags_26;
    u8 life_param_27;
} RenderMeshSpawnDesc;

STATIC_ASSERT(offsetof(RenderMeshSpawnDesc, scale) == 0x10U, "RenderMeshSpawnDesc scale mismatch");
STATIC_ASSERT(offsetof(RenderMeshSpawnDesc, type_id_1c) == 0x1CU, "RenderMeshSpawnDesc type_id_1c mismatch");
STATIC_ASSERT(offsetof(RenderMeshSpawnDesc, yaw_raw_24) == 0x24U, "RenderMeshSpawnDesc yaw_raw_24 mismatch");
STATIC_ASSERT(offsetof(RenderMeshSpawnDesc, life_param_27) == 0x27U, "RenderMeshSpawnDesc life_param_27 mismatch");

typedef struct RenderMeshEventDesc {
    u32 pad_00[4]; /* 0x00: unreferenced padding */
    Vec3f *shadow_offset_10;
} RenderMeshEventDesc;

STATIC_ASSERT(offsetof(RenderMeshEventDesc, shadow_offset_10) == 0x10U, "RenderMeshEventDesc shadow_offset_10 mismatch");

typedef struct RenderMeshWeightedAnim {
    s16 anim_id;
    s16 weight;
} RenderMeshWeightedAnim;

STATIC_ASSERT(sizeof(RenderMeshWeightedAnim) == 0x04U, "RenderMeshWeightedAnim size mismatch");

typedef struct RenderMeshWeightedPool {
    s16 count;
    RenderMeshWeightedAnim entries[25];
    s16 end_sentinel;
} RenderMeshWeightedPool;

STATIC_ASSERT(sizeof(RenderMeshWeightedPool) == 0x68U, "RenderMeshWeightedPool size mismatch");

typedef struct RenderMeshFixedMtx {
    u32 int_part[8];
    u32 frac_part[8];
} RenderMeshFixedMtx;

STATIC_ASSERT(sizeof(RenderMeshFixedMtx) == 0x40U, "RenderMeshFixedMtx size mismatch");

typedef struct RenderMeshActor {
    u32 pad_00; /* 0x00: unreferenced padding */
    Vec3f pos;
    RenderMeshTriSurface *tri_10;
    RenderMeshActorDesc *desc;
    u32 pad_18[10]; /* 0x18: unreferenced padding */
    Vec3f scale;
    Quat4f orient_quat_4c;
    f32 yaw;
    f32 height_offset_60;
    Matrix4f transform_mtx;
    s32 mtx_addr;
    s32 prev_mtx_addr;
    u32 pad_ac; /* 0xAC: unreferenced padding */
    s32 anim_info_rom_addr;
    u32 pad_b4[2]; /* 0xB4: unreferenced padding */
    s32 anim_info_rom_size;
    u32 pad_c0[2]; /* 0xC0: unreferenced padding */
    BBox3f bounds_c8;
    u32 status_flags;
    s32 anim_time_e4;
    s16 curr_anim_e8;
    s16 target_anim_ea;
    u16 pad_ec; /* 0xEC: unreferenced padding */
    u8 anim_step_ee;
    u8 anim_dirty_ef;
    u32 pad_f0[10]; /* 0xF0: unreferenced padding */
    u16 pad_118; /* 0x118: unreferenced padding */
    u8 shadow_alpha_11a;
    u8 pad_11b; /* 0x11B: unreferenced padding */
    u32 pad_11c[13]; /* 0x11C: unreferenced padding */
    u32 world_evt_150[3];
    u32 group_mask_15c;
    u32 pad_160[11]; /* 0x160: unreferenced padding */
    u32 flags_18c;
    u32 pad_190[11]; /* 0x190: unreferenced padding */
    RenderMeshSubObject *sub_obj_1bc;
    u32 pad_1c0[23]; /* 0x1C0: unreferenced padding */
    u8 pad_21c[3]; /* 0x21C: unreferenced padding */
    u8 counter_21f;
    u32 pad_220[13]; /* 0x220: unreferenced padding */
    void (*render_cb)(void *actor, void *world_evt, void *draw_pkt);
    u32 pad_258[3]; /* 0x258: unreferenced padding */
    void (*pre_transform_cb)(void *actor, void *world_evt);
} RenderMeshActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshActor, pos) == 0x04U, "RenderMeshActor pos mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, tri_10) == 0x10U, "RenderMeshActor tri_10 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, desc) == 0x14U, "RenderMeshActor desc mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, scale) == 0x40U, "RenderMeshActor scale mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, orient_quat_4c) == 0x4CU, "RenderMeshActor orient_quat_4c mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, yaw) == 0x5CU, "RenderMeshActor yaw mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, height_offset_60) == 0x60U, "RenderMeshActor height_offset_60 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, transform_mtx) == 0x64U, "RenderMeshActor transform_mtx mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, mtx_addr) == 0xA4U, "RenderMeshActor mtx_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, prev_mtx_addr) == 0xA8U, "RenderMeshActor prev_mtx_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_info_rom_addr) == 0xB0U, "RenderMeshActor anim_info_rom_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_info_rom_size) == 0xBCU, "RenderMeshActor anim_info_rom_size mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, bounds_c8) == 0xC8U, "RenderMeshActor bounds_c8 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, status_flags) == 0xE0U, "RenderMeshActor status_flags mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_time_e4) == 0xE4U, "RenderMeshActor anim_time_e4 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, curr_anim_e8) == 0xE8U, "RenderMeshActor curr_anim_e8 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, target_anim_ea) == 0xEAU, "RenderMeshActor target_anim_ea mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_step_ee) == 0xEEU, "RenderMeshActor anim_step_ee mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_dirty_ef) == 0xEFU, "RenderMeshActor anim_dirty_ef mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, shadow_alpha_11a) == 0x11AU, "RenderMeshActor shadow_alpha_11a mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, world_evt_150) == 0x150U, "RenderMeshActor world_evt_150 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, group_mask_15c) == 0x15CU, "RenderMeshActor group_mask_15c mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, flags_18c) == 0x18CU, "RenderMeshActor flags_18c mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, sub_obj_1bc) == 0x1BCU, "RenderMeshActor sub_obj_1bc mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, counter_21f) == 0x21FU, "RenderMeshActor counter_21f mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, render_cb) == 0x254U, "RenderMeshActor render_cb mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, pre_transform_cb) == 0x264U, "RenderMeshActor pre_transform_cb mismatch");
#endif

#endif /* RENDER_MESH_CULL_SHADOW_HITBOX_H */
