#ifndef RENDER_DL_PARTICLE_POOL_FRUSTUM_H
#define RENDER_DL_PARTICLE_POOL_FRUSTUM_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_DL_PART05_INVALID_ID         0xFFFFU
#define RENDER_DL_PART05_BUCKET_UPDATE_CNT  3
#define RENDER_DL_PART05_BUCKET_COUNT       256
#define RENDER_DL_PART05_MAX_PENDING        64

#define RENDER_DL_PART05_SLOT_WALK_A        10
#define RENDER_DL_PART05_SLOT_SWIM_A        12

#define RENDER_DL_PART05_KIND_ATTACHED      2U
#define RENDER_DL_PART05_ACTOR_KIND_PLAYER  1
#define RENDER_DL_PART05_ID_BOUNCE_MARKER   0x000CU
#define RENDER_DL_PART05_ID_ATTACH_A        0x000DU
#define RENDER_DL_PART05_ID_PLAYER_LINK     0x000EU
#define RENDER_DL_PART05_ID_ATTACH_B        0x00A4U

#define RENDER_DL_PART05_FLAG_ALT_SWAP      0x00000002U
#define RENDER_DL_PART05_FLAG_POOL_ALLOC    0x00000100U
#define RENDER_DL_PART05_FLAG_COLLIDED      0x00001000U
#define RENDER_DL_PART05_FLAG_ATTACH_BONE   0x00010000U
#define RENDER_DL_PART05_FLAG_ATTACH_WORLD  0x00020000U
#define RENDER_DL_PART05_FLAG_ATTACH_MASK   0x00030000U
#define RENDER_DL_PART05_FLAG_RENDERED      0x00100000U
#define RENDER_DL_PART05_FLAG_NO_SOUND      0x00200000U
#define RENDER_DL_PART05_FLAG_ALWAYS_DRAW   0x00400000U
#define RENDER_DL_PART05_FLAG_PENDING_TICK  0x02000000U
#define RENDER_DL_PART05_FLAG_REVERSE_FN    0x04000000U
#define RENDER_DL_PART05_FLAG_TICK_ACTIVE   0x02000100U
#define RENDER_DL_PART05_FLAG_TICK_CLR_MASK 0xFFEFFF87U
#define RENDER_DL_PART05_FLAG_DL_PROP_MASK  0x00200006U

#define RENDER_DL_PART05_TYPE_GLOBAL_DIR    0x00000010U
#define RENDER_DL_PART05_TYPE_NO_FX_ATTACH  0x00010000U
#define RENDER_DL_PART05_TYPE_SHADOW_DRAW   0x00100000U
#define RENDER_DL_PART05_TYPE_COLOR_SWAP    0x02000000U

#define RENDER_DL_PART05_HIT_SKIP_SURFACE   0x01000000U

#define RENDER_DL_PART05_RDP_PIPESYNC       0xE7000000U
#define RENDER_DL_PART05_RDP_SETOTHER_A     0xE3001A01U
#define RENDER_DL_PART05_RDP_SETOTHER_B     0xE3001801U
#define RENDER_DL_PART05_RDP_SETOTHER_C     0xE3000A01U
#define RENDER_DL_PART05_RDP_CLR_GEOMMODE   0xD9F9FBFFU

#define RENDER_DL_PART05_ALPHA_NORM         0.003921568859368563f
#define RENDER_DL_PART05_BBOX_DIAG_SCALE    1.4142135381698608f
#define RENDER_DL_PART05_HALF               0.5f
#define RENDER_DL_PART05_REBOUND_SCALE      (-4.0960001945495605f)

/* 24-byte per-frame lighting/environment context slot. */
typedef struct DlParticlePoolFrustumCtxSlot {
    u8 pad_00[0x18]; /* 0x00: unreferenced padding */
} DlParticlePoolFrustumCtxSlot;

STATIC_ASSERT(sizeof(DlParticlePoolFrustumCtxSlot) == 0x18U, "DlParticlePoolFrustumCtxSlot size mismatch");

/* Dynamic point-light node attached at entity->anim_node_120. */
typedef struct DlParticlePoolFrustumLightNode {
    u32 pad_00[3]; /* 0x00: unreferenced padding */
    f32 intensity;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 active;
} DlParticlePoolFrustumLightNode;

STATIC_ASSERT(offsetof(DlParticlePoolFrustumLightNode, intensity) == 0x0CU,
              "DlParticlePoolFrustumLightNode intensity mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumLightNode, pos_x) == 0x10U,
              "DlParticlePoolFrustumLightNode pos_x mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumLightNode, pos_y) == 0x12U,
              "DlParticlePoolFrustumLightNode pos_y mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumLightNode, pos_z) == 0x14U,
              "DlParticlePoolFrustumLightNode pos_z mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumLightNode, active) == 0x16U,
              "DlParticlePoolFrustumLightNode active mismatch");

/* Per-slot effect parameters, animation IDs, effect IDs, and sound IDs. */
typedef struct DlParticlePoolFrustumEffectTable {
    SwarmFxParam fx_params[14];
    u16 anim_ids[14];
    u16 fx_ids[14];
    u16 sound_ids[14];
} DlParticlePoolFrustumEffectTable;

STATIC_ASSERT(offsetof(DlParticlePoolFrustumEffectTable, anim_ids) == 0x70U,
              "DlParticlePoolFrustumEffectTable anim_ids mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEffectTable, fx_ids) == 0x8CU,
              "DlParticlePoolFrustumEffectTable fx_ids mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEffectTable, sound_ids) == 0xA8U,
              "DlParticlePoolFrustumEffectTable sound_ids mismatch");

/* Acceleration and speed limit effect IDs referenced at type_desc+0x30. */
typedef struct DlParticlePoolFrustumAccelCfg {
    u8 pad_00[0x10]; /* 0x00: unreferenced padding */
    u16 accel_fx_id;
    u16 max_speed_fx_id;
} DlParticlePoolFrustumAccelCfg;

STATIC_ASSERT(offsetof(DlParticlePoolFrustumAccelCfg, accel_fx_id) == 0x10U,
              "DlParticlePoolFrustumAccelCfg accel_fx_id mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumAccelCfg, max_speed_fx_id) == 0x12U,
              "DlParticlePoolFrustumAccelCfg max_speed_fx_id mismatch");

/* Shared type descriptor referenced at entity+0x100. */
typedef struct DlParticlePoolFrustumObjectType {
    u32 flags;
    u32 pad_04[4]; /* 0x04: unreferenced padding */
    s32 model_ctx;
    DlParticlePoolFrustumEffectTable *fx_table;
    u32 pad_1c[5]; /* 0x1C: unreferenced padding */
    const DlParticlePoolFrustumAccelCfg *accel_cfg;
} DlParticlePoolFrustumObjectType;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlParticlePoolFrustumObjectType, flags) == 0x00U,
              "DlParticlePoolFrustumObjectType flags mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumObjectType, model_ctx) == 0x14U,
              "DlParticlePoolFrustumObjectType model_ctx mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumObjectType, fx_table) == 0x18U,
              "DlParticlePoolFrustumObjectType fx_table mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumObjectType, accel_cfg) == 0x30U,
              "DlParticlePoolFrustumObjectType accel_cfg mismatch");
#endif

/* Surface/zone descriptor linked from entity+0x10. */
typedef struct DlParticlePoolFrustumSurface {
    u32 pad_00[7]; /* 0x00: unreferenced padding */
    u32 vis_mask_1c;
} DlParticlePoolFrustumSurface;

STATIC_ASSERT(offsetof(DlParticlePoolFrustumSurface, vis_mask_1c) == 0x1CU,
              "DlParticlePoolFrustumSurface vis_mask_1c mismatch");

/* Target/owner actor record referenced by hit results and attached entities. */
typedef struct DlParticlePoolFrustumActor {
    u32 pad_00; /* 0x00: unreferenced padding */
    Vec3f pos;
    u32 pad_10; /* 0x10: unreferenced padding */
    const SwarmActorKindDesc *desc;
    u8 pad_18[0x8C]; /* 0x18: unreferenced padding */
    SwarmFixedMtxWords *bone_mtx_table;
    u8 pad_a8[0xA8]; /* 0xA8: unreferenced padding */
    Matrix4f mtx_owner_150;
} DlParticlePoolFrustumActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlParticlePoolFrustumActor, pos) == 0x04U, "DlParticlePoolFrustumActor pos mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumActor, desc) == 0x14U, "DlParticlePoolFrustumActor desc mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumActor, bone_mtx_table) == 0xA4U,
              "DlParticlePoolFrustumActor bone_mtx_table mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumActor, mtx_owner_150) == 0x150U,
              "DlParticlePoolFrustumActor mtx_owner_150 mismatch");
#endif

/* Camera/viewport context passed to RenderDl_Update_0016 and read via gWorldState_0089. */
typedef struct DlParticlePoolFrustumCamera {
    u8 pad_00[0x64]; /* 0x00: unreferenced padding */
    u32 visibility_mask;
    u8 pad_68[0x1A8]; /* 0x68: unreferenced padding */
    Matrix4f view_mtx;
    u8 pad_250[0x90]; /* 0x250: unreferenced padding */
    u8 frustum_planes[0x60];
    BBox3f cull_bounds;
} DlParticlePoolFrustumCamera;

STATIC_ASSERT(offsetof(DlParticlePoolFrustumCamera, visibility_mask) == 0x64U,
              "DlParticlePoolFrustumCamera visibility_mask mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumCamera, view_mtx) == 0x210U,
              "DlParticlePoolFrustumCamera view_mtx mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumCamera, frustum_planes) == 0x2E0U,
              "DlParticlePoolFrustumCamera frustum_planes mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumCamera, cull_bounds) == 0x340U,
              "DlParticlePoolFrustumCamera cull_bounds mismatch");

/* Spawn effect/sound descriptor passed as p2 to RenderDl_Update_0026. */
typedef struct DlParticlePoolFrustumSpawnDesc {
    u8 pad_00[6]; /* 0x00: unreferenced padding */
    s8 fx_id;
    s8 anim_id;
    u8 pad_08[4]; /* 0x08: unreferenced padding */
    s16 sound_id;
} DlParticlePoolFrustumSpawnDesc;

STATIC_ASSERT(offsetof(DlParticlePoolFrustumSpawnDesc, fx_id) == 0x06U,
              "DlParticlePoolFrustumSpawnDesc fx_id mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumSpawnDesc, anim_id) == 0x07U,
              "DlParticlePoolFrustumSpawnDesc anim_id mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumSpawnDesc, sound_id) == 0x0CU,
              "DlParticlePoolFrustumSpawnDesc sound_id mismatch");

/* Collision/hit state overlaid on gRenderState_0085. */
typedef struct DlParticlePoolFrustumHitState {
    DlParticlePoolFrustumActor *primary_actor; /* 0x00: gRenderState_0085 */
    u32 pad_04;                    /* 0x04: unreferenced padding */
    Vec3f primary_pos;                  /* 0x08: gRenderState_0086 */
    s32 hit_bone_idx;                   /* 0x14: gRenderState_0087 */
    u8 pad_18[0x84];               /* 0x18: unreferenced padding */
    s32 slot_a_surface;                 /* 0x9C: gAnimState_0034 */
    Vec3f slot_a_pos;                   /* 0xA0: gRenderState_0091 */
    s32 slot_a_param;                   /* 0xAC: gRenderState_0092 */
    u32 pad_b0;                    /* 0xB0: unreferenced padding */
    s32 slot_b_surface;                 /* 0xB4: gAnimState_0036 */
    Vec3f slot_b_pos;                   /* 0xB8: gRenderState_0093 */
    s32 slot_c_surface;                 /* 0xC4: gAnimState_0037 */
    Vec3f slot_c_pos;                   /* 0xC8: gRenderState_0094 */
    u32 pad_d4;                    /* 0xD4: unreferenced padding */
    Vec3f hit_dir;                      /* 0xD8: gAnimState_0038 */
} DlParticlePoolFrustumHitState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlParticlePoolFrustumHitState, primary_pos) == 0x08U,
              "DlParticlePoolFrustumHitState primary_pos mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumHitState, hit_bone_idx) == 0x14U,
              "DlParticlePoolFrustumHitState hit_bone_idx mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumHitState, slot_a_surface) == 0x9CU,
              "DlParticlePoolFrustumHitState slot_a_surface mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumHitState, slot_a_pos) == 0xA0U,
              "DlParticlePoolFrustumHitState slot_a_pos mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumHitState, slot_a_param) == 0xACU,
              "DlParticlePoolFrustumHitState slot_a_param mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumHitState, slot_b_surface) == 0xB4U,
              "DlParticlePoolFrustumHitState slot_b_surface mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumHitState, slot_b_pos) == 0xB8U,
              "DlParticlePoolFrustumHitState slot_b_pos mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumHitState, slot_c_surface) == 0xC4U,
              "DlParticlePoolFrustumHitState slot_c_surface mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumHitState, slot_c_pos) == 0xC8U,
              "DlParticlePoolFrustumHitState slot_c_pos mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumHitState, hit_dir) == 0xD8U,
              "DlParticlePoolFrustumHitState hit_dir mismatch");
#endif

/* Initial 0x40-byte entity header. */
typedef struct DlParticlePoolFrustumHeader {
    u8 kind_00;
    u8 pad_01; /* 0x01: unreferenced padding */
    u16 instance_id;
    Vec3f pos;
    DlParticlePoolFrustumSurface *surface;
    u32 pad_14; /* 0x14: unreferenced padding */
    Vec3f rot;
    u32 pad_24[7]; /* 0x24: unreferenced padding */
} DlParticlePoolFrustumHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(DlParticlePoolFrustumHeader) == 0x40U, "DlParticlePoolFrustumHeader size mismatch");
#endif

/* Renderable display-list particle/effect entity record. */
typedef struct DlParticlePoolFrustumEntity {
    DlParticlePoolFrustumHeader header;
    Vec3f attach_offset_40;
    u32 flags;
    SwarmFixedMtxWords mtx_slots[2];
    DlParticlePoolFrustumCtxSlot ctx_slots[2];
    DlParticlePoolFrustumObjectType *type_desc;
    u32 pad_104[3]; /* 0x104: unreferenced padding */
    struct DlParticlePoolFrustumEntity *attached_110;
    DlParticlePoolFrustumActor *parent_actor_114;
    s32 render_arg_118;
    void *attach_actor_11c;
    DlParticlePoolFrustumLightNode *anim_node_120;
    f32 age_124;
    u32 pad_128[2]; /* 0x128: unreferenced padding */
    s16 max_life_130;
    u16 pad_132; /* 0x132: unreferenced padding */
    f32 scale_x_134;
    f32 scale_y_138;
    f32 scale_z_13c;
    u32 pad_140[6]; /* 0x140: unreferenced padding */
    Vec3f dir;
    u32 pad_164[6]; /* 0x164: unreferenced padding */
    f32 alpha_f_17c;
    u32 pad_180[6]; /* 0x180: unreferenced padding */
    u32 hit_flags_198;
    u32 pad_19c[6]; /* 0x19C: unreferenced padding */
    s8 anim_mode;
    u8 bone_index_1b5;
    u16 pad_1b6; /* 0x1B6: unreferenced padding */
    u32 pad_1b8; /* 0x1B8: unreferenced padding */
    u8 pad_1bc; /* 0x1BC: unreferenced padding */
    u8 fx_active_1bd;
    u16 pad_1be; /* 0x1BE: unreferenced padding */
    u32 pad_1c0[4]; /* 0x1C0: unreferenced padding */
    struct DlParticlePoolFrustumEntity *bucket_next_1d0;
    struct DlParticlePoolFrustumEntity *active_prev;
    struct DlParticlePoolFrustumEntity *active_next;
} DlParticlePoolFrustumEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, attach_offset_40) == 0x40U,
              "DlParticlePoolFrustumEntity attach_offset_40 mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, flags) == 0x4CU,
              "DlParticlePoolFrustumEntity flags mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, mtx_slots) == 0x50U,
              "DlParticlePoolFrustumEntity mtx_slots mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, ctx_slots) == 0xD0U,
              "DlParticlePoolFrustumEntity ctx_slots mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, type_desc) == 0x100U,
              "DlParticlePoolFrustumEntity type_desc mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, attached_110) == 0x110U,
              "DlParticlePoolFrustumEntity attached_110 mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, parent_actor_114) == 0x114U,
              "DlParticlePoolFrustumEntity parent_actor_114 mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, render_arg_118) == 0x118U,
              "DlParticlePoolFrustumEntity render_arg_118 mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, attach_actor_11c) == 0x11CU,
              "DlParticlePoolFrustumEntity attach_actor_11c mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, anim_node_120) == 0x120U,
              "DlParticlePoolFrustumEntity anim_node_120 mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, age_124) == 0x124U,
              "DlParticlePoolFrustumEntity age_124 mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, max_life_130) == 0x130U,
              "DlParticlePoolFrustumEntity max_life_130 mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, scale_x_134) == 0x134U,
              "DlParticlePoolFrustumEntity scale_x_134 mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, scale_y_138) == 0x138U,
              "DlParticlePoolFrustumEntity scale_y_138 mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, scale_z_13c) == 0x13CU,
              "DlParticlePoolFrustumEntity scale_z_13c mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, dir) == 0x158U,
              "DlParticlePoolFrustumEntity dir mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, alpha_f_17c) == 0x17CU,
              "DlParticlePoolFrustumEntity alpha_f_17c mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, hit_flags_198) == 0x198U,
              "DlParticlePoolFrustumEntity hit_flags_198 mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, anim_mode) == 0x1B4U,
              "DlParticlePoolFrustumEntity anim_mode mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, bone_index_1b5) == 0x1B5U,
              "DlParticlePoolFrustumEntity bone_index_1b5 mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, fx_active_1bd) == 0x1BDU,
              "DlParticlePoolFrustumEntity fx_active_1bd mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, bucket_next_1d0) == 0x1D0U,
              "DlParticlePoolFrustumEntity bucket_next_1d0 mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, active_prev) == 0x1D4U,
              "DlParticlePoolFrustumEntity active_prev mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumEntity, active_next) == 0x1D8U,
              "DlParticlePoolFrustumEntity active_next mismatch");
#endif

/* Display-list entity pool containing free, active, and priority-bucketed lists. */
typedef struct DlParticlePoolFrustumPool {
    u8 pad_00[0x7800]; /* 0x00: unreferenced padding */
    SwarmListHeader free_list;
    SwarmListHeader active_list;
    SwarmListHeader bucket_lists[RENDER_DL_PART05_BUCKET_COUNT];
} DlParticlePoolFrustumPool;

STATIC_ASSERT(offsetof(DlParticlePoolFrustumPool, free_list) == 0x7800U,
              "DlParticlePoolFrustumPool free_list mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumPool, active_list) == 0x7814U,
              "DlParticlePoolFrustumPool active_list mismatch");
STATIC_ASSERT(offsetof(DlParticlePoolFrustumPool, bucket_lists) == 0x7828U,
              "DlParticlePoolFrustumPool bucket_lists mismatch");

#endif /* RENDER_DL_PARTICLE_POOL_FRUSTUM_H */
