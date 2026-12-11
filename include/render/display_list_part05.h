#ifndef RENDER_DISPLAY_LIST_PART05_H
#define RENDER_DISPLAY_LIST_PART05_H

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

/* 32-bit word overlay for scalar u32 values stored inside byte-array globals. */
typedef struct RenderDlPart05WordSlot {
    u32 value;
} RenderDlPart05WordSlot;

STATIC_ASSERT(sizeof(RenderDlPart05WordSlot) == 0x04U, "RenderDlPart05WordSlot size mismatch");

/* Camera frame timing state stored in kCameraTable_0008. */
typedef struct RenderDlPart05CameraTick {
    u32 reserved_00; /* TODO */
    f32 delta_time;
} RenderDlPart05CameraTick;

STATIC_ASSERT(offsetof(RenderDlPart05CameraTick, delta_time) == 0x04U,
              "RenderDlPart05CameraTick delta_time mismatch");

/* 8-byte N64 RDP/RSP display-list command emitted to gBootState_0044. */
typedef struct RenderDlPart05Command {
    u32 w0;
    u32 w1;
} RenderDlPart05Command;

STATIC_ASSERT(sizeof(RenderDlPart05Command) == 0x08U, "RenderDlPart05Command size mismatch");

/* N64 RSP 16.16 fixed-point matrix buffer (0x40 bytes). */
typedef struct RenderDlPart05FixedMtx {
    u32 words[16];
} RenderDlPart05FixedMtx;

STATIC_ASSERT(sizeof(RenderDlPart05FixedMtx) == 0x40U, "RenderDlPart05FixedMtx size mismatch");

/* 24-byte per-frame lighting/environment context slot. */
typedef struct RenderDlPart05CtxSlot {
    u8 raw[0x18]; /* TODO */
} RenderDlPart05CtxSlot;

STATIC_ASSERT(sizeof(RenderDlPart05CtxSlot) == 0x18U, "RenderDlPart05CtxSlot size mismatch");

/* Dynamic point-light node attached at entity->anim_node_120. */
typedef struct RenderDlPart05LightNode {
    u32 reserved_00[3]; /* TODO */
    f32 intensity;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 active;
} RenderDlPart05LightNode;

STATIC_ASSERT(offsetof(RenderDlPart05LightNode, intensity) == 0x0CU,
              "RenderDlPart05LightNode intensity mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05LightNode, pos_x) == 0x10U,
              "RenderDlPart05LightNode pos_x mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05LightNode, pos_y) == 0x12U,
              "RenderDlPart05LightNode pos_y mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05LightNode, pos_z) == 0x14U,
              "RenderDlPart05LightNode pos_z mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05LightNode, active) == 0x16U,
              "RenderDlPart05LightNode active mismatch");

/* Pair of parameters passed to RenderFx_Get_0031 for an effect slot. */
typedef struct RenderDlPart05FxParam {
    s32 param0;
    s32 param1;
} RenderDlPart05FxParam;

STATIC_ASSERT(sizeof(RenderDlPart05FxParam) == 0x08U, "RenderDlPart05FxParam size mismatch");

/* Per-slot effect parameters, animation IDs, effect IDs, and sound IDs. */
typedef struct RenderDlPart05EffectTable {
    RenderDlPart05FxParam fx_params[14];
    u16 anim_ids[14];
    u16 fx_ids[14];
    u16 sound_ids[14];
} RenderDlPart05EffectTable;

STATIC_ASSERT(offsetof(RenderDlPart05EffectTable, anim_ids) == 0x70U,
              "RenderDlPart05EffectTable anim_ids mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05EffectTable, fx_ids) == 0x8CU,
              "RenderDlPart05EffectTable fx_ids mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05EffectTable, sound_ids) == 0xA8U,
              "RenderDlPart05EffectTable sound_ids mismatch");

/* Acceleration and speed limit effect IDs referenced at type_desc+0x30. */
typedef struct RenderDlPart05AccelCfg {
    u8 reserved_00[0x10]; /* TODO */
    u16 accel_fx_id;
    u16 max_speed_fx_id;
} RenderDlPart05AccelCfg;

STATIC_ASSERT(offsetof(RenderDlPart05AccelCfg, accel_fx_id) == 0x10U,
              "RenderDlPart05AccelCfg accel_fx_id mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05AccelCfg, max_speed_fx_id) == 0x12U,
              "RenderDlPart05AccelCfg max_speed_fx_id mismatch");

/* Shared type descriptor referenced at entity+0x100. */
typedef struct RenderDlPart05ObjectType {
    u32 flags;
    u32 reserved_04[4]; /* TODO */
    s32 model_ctx;
    RenderDlPart05EffectTable *fx_table;
    u32 reserved_1c[5]; /* TODO */
    const RenderDlPart05AccelCfg *accel_cfg;
} RenderDlPart05ObjectType;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart05ObjectType, flags) == 0x00U,
              "RenderDlPart05ObjectType flags mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05ObjectType, model_ctx) == 0x14U,
              "RenderDlPart05ObjectType model_ctx mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05ObjectType, fx_table) == 0x18U,
              "RenderDlPart05ObjectType fx_table mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05ObjectType, accel_cfg) == 0x30U,
              "RenderDlPart05ObjectType accel_cfg mismatch");
#endif

/* Surface/zone descriptor linked from entity+0x10. */
typedef struct RenderDlPart05Surface {
    u32 reserved_00[7]; /* TODO */
    u32 vis_mask_1c;
} RenderDlPart05Surface;

STATIC_ASSERT(offsetof(RenderDlPart05Surface, vis_mask_1c) == 0x1CU,
              "RenderDlPart05Surface vis_mask_1c mismatch");

/* Actor descriptor header linked from actor+0x14. */
typedef struct RenderDlPart05ActorDesc {
    s32 kind;
} RenderDlPart05ActorDesc;

STATIC_ASSERT(offsetof(RenderDlPart05ActorDesc, kind) == 0x00U,
              "RenderDlPart05ActorDesc kind mismatch");

/* Target/owner actor record referenced by hit results and attached entities. */
typedef struct RenderDlPart05Actor {
    u32 reserved_00; /* TODO */
    Vec3f pos;
    u32 reserved_10; /* TODO */
    const RenderDlPart05ActorDesc *desc;
    u8 reserved_18[0x8C]; /* TODO */
    RenderDlPart05FixedMtx *bone_mtx_table;
    u8 reserved_a8[0xA8]; /* TODO */
    Matrix4f mtx_owner_150;
} RenderDlPart05Actor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart05Actor, pos) == 0x04U, "RenderDlPart05Actor pos mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Actor, desc) == 0x14U, "RenderDlPart05Actor desc mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Actor, bone_mtx_table) == 0xA4U,
              "RenderDlPart05Actor bone_mtx_table mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Actor, mtx_owner_150) == 0x150U,
              "RenderDlPart05Actor mtx_owner_150 mismatch");
#endif

/* Camera/viewport context passed to RenderDl_Update_0016 and read via gWorldState_0089. */
typedef struct RenderDlPart05Camera {
    u8 reserved_00[0x64]; /* TODO */
    u32 visibility_mask;
    u8 reserved_68[0x1A8]; /* TODO */
    Matrix4f view_mtx;
    u8 reserved_250[0x90]; /* TODO */
    u8 frustum_planes[0x60];
    BBox3f cull_bounds;
} RenderDlPart05Camera;

STATIC_ASSERT(offsetof(RenderDlPart05Camera, visibility_mask) == 0x64U,
              "RenderDlPart05Camera visibility_mask mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Camera, view_mtx) == 0x210U,
              "RenderDlPart05Camera view_mtx mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Camera, frustum_planes) == 0x2E0U,
              "RenderDlPart05Camera frustum_planes mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Camera, cull_bounds) == 0x340U,
              "RenderDlPart05Camera cull_bounds mismatch");

/* Spawn effect/sound descriptor passed as p2 to RenderDl_Update_0026. */
typedef struct RenderDlPart05SpawnDesc {
    u8 reserved_00[6]; /* TODO */
    s8 fx_id;
    s8 anim_id;
    u8 reserved_08[4]; /* TODO */
    s16 sound_id;
} RenderDlPart05SpawnDesc;

STATIC_ASSERT(offsetof(RenderDlPart05SpawnDesc, fx_id) == 0x06U,
              "RenderDlPart05SpawnDesc fx_id mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05SpawnDesc, anim_id) == 0x07U,
              "RenderDlPart05SpawnDesc anim_id mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05SpawnDesc, sound_id) == 0x0CU,
              "RenderDlPart05SpawnDesc sound_id mismatch");

/* Collision/hit state overlaid on gRenderState_0085. */
typedef struct RenderDlPart05HitState {
    RenderDlPart05Actor *primary_actor; /* 0x00: gRenderState_0085 */
    u32 reserved_04;                    /* TODO */
    Vec3f primary_pos;                  /* 0x08: gRenderState_0086 */
    s32 hit_bone_idx;                   /* 0x14: gRenderState_0087 */
    u8 reserved_18[0x84];               /* TODO */
    s32 slot_a_surface;                 /* 0x9C: gAnimState_0034 */
    Vec3f slot_a_pos;                   /* 0xA0: gRenderState_0091 */
    s32 slot_a_param;                   /* 0xAC: gRenderState_0092 */
    u32 reserved_b0;                    /* TODO */
    s32 slot_b_surface;                 /* 0xB4: gAnimState_0036 */
    Vec3f slot_b_pos;                   /* 0xB8: gRenderState_0093 */
    s32 slot_c_surface;                 /* 0xC4: gAnimState_0037 */
    Vec3f slot_c_pos;                   /* 0xC8: gRenderState_0094 */
    u32 reserved_d4;                    /* TODO */
    Vec3f hit_dir;                      /* 0xD8: gAnimState_0038 */
} RenderDlPart05HitState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart05HitState, primary_pos) == 0x08U,
              "RenderDlPart05HitState primary_pos mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05HitState, hit_bone_idx) == 0x14U,
              "RenderDlPart05HitState hit_bone_idx mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05HitState, slot_a_surface) == 0x9CU,
              "RenderDlPart05HitState slot_a_surface mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05HitState, slot_a_pos) == 0xA0U,
              "RenderDlPart05HitState slot_a_pos mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05HitState, slot_a_param) == 0xACU,
              "RenderDlPart05HitState slot_a_param mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05HitState, slot_b_surface) == 0xB4U,
              "RenderDlPart05HitState slot_b_surface mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05HitState, slot_b_pos) == 0xB8U,
              "RenderDlPart05HitState slot_b_pos mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05HitState, slot_c_surface) == 0xC4U,
              "RenderDlPart05HitState slot_c_surface mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05HitState, slot_c_pos) == 0xC8U,
              "RenderDlPart05HitState slot_c_pos mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05HitState, hit_dir) == 0xD8U,
              "RenderDlPart05HitState hit_dir mismatch");
#endif

/* Initial 0x40-byte entity header. */
typedef struct RenderDlPart05Header {
    u8 kind_00;
    u8 slot_01; /* TODO */
    u16 instance_id;
    Vec3f pos;
    RenderDlPart05Surface *surface;
    u32 reserved_14; /* TODO */
    Vec3f rot;
    u32 reserved_24[7]; /* TODO */
} RenderDlPart05Header;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderDlPart05Header) == 0x40U, "RenderDlPart05Header size mismatch");
#endif

/* Renderable display-list particle/effect entity record. */
typedef struct RenderDlPart05Entity {
    RenderDlPart05Header header;
    Vec3f attach_offset_40;
    u32 flags;
    RenderDlPart05FixedMtx mtx_slots[2];
    RenderDlPart05CtxSlot ctx_slots[2];
    RenderDlPart05ObjectType *type_desc;
    u32 reserved_104[3]; /* TODO */
    struct RenderDlPart05Entity *attached_110;
    RenderDlPart05Actor *parent_actor_114;
    s32 render_arg_118;
    void *attach_actor_11c;
    RenderDlPart05LightNode *anim_node_120;
    f32 age_124;
    u32 reserved_128[2]; /* TODO */
    s16 max_life_130;
    u16 reserved_132; /* TODO */
    f32 scale_x_134;
    f32 scale_y_138;
    f32 scale_z_13c;
    u32 reserved_140[6]; /* TODO */
    Vec3f dir;
    u32 reserved_164[6]; /* TODO */
    f32 alpha_f_17c;
    u32 reserved_180[6]; /* TODO */
    u32 hit_flags_198;
    u32 reserved_19c[6]; /* TODO */
    s8 anim_mode;
    u8 bone_index_1b5;
    u16 reserved_1b6; /* TODO */
    u32 reserved_1b8; /* TODO */
    u8 reserved_1bc; /* TODO */
    u8 fx_active_1bd;
    u16 reserved_1be; /* TODO */
    u32 reserved_1c0[4]; /* TODO */
    struct RenderDlPart05Entity *bucket_next_1d0;
    struct RenderDlPart05Entity *active_prev;
    struct RenderDlPart05Entity *active_next;
} RenderDlPart05Entity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart05Entity, attach_offset_40) == 0x40U,
              "RenderDlPart05Entity attach_offset_40 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, flags) == 0x4CU,
              "RenderDlPart05Entity flags mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, mtx_slots) == 0x50U,
              "RenderDlPart05Entity mtx_slots mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, ctx_slots) == 0xD0U,
              "RenderDlPart05Entity ctx_slots mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, type_desc) == 0x100U,
              "RenderDlPart05Entity type_desc mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, attached_110) == 0x110U,
              "RenderDlPart05Entity attached_110 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, parent_actor_114) == 0x114U,
              "RenderDlPart05Entity parent_actor_114 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, render_arg_118) == 0x118U,
              "RenderDlPart05Entity render_arg_118 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, attach_actor_11c) == 0x11CU,
              "RenderDlPart05Entity attach_actor_11c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, anim_node_120) == 0x120U,
              "RenderDlPart05Entity anim_node_120 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, age_124) == 0x124U,
              "RenderDlPart05Entity age_124 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, max_life_130) == 0x130U,
              "RenderDlPart05Entity max_life_130 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, scale_x_134) == 0x134U,
              "RenderDlPart05Entity scale_x_134 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, scale_y_138) == 0x138U,
              "RenderDlPart05Entity scale_y_138 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, scale_z_13c) == 0x13CU,
              "RenderDlPart05Entity scale_z_13c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, dir) == 0x158U,
              "RenderDlPart05Entity dir mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, alpha_f_17c) == 0x17CU,
              "RenderDlPart05Entity alpha_f_17c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, hit_flags_198) == 0x198U,
              "RenderDlPart05Entity hit_flags_198 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, anim_mode) == 0x1B4U,
              "RenderDlPart05Entity anim_mode mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, bone_index_1b5) == 0x1B5U,
              "RenderDlPart05Entity bone_index_1b5 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, fx_active_1bd) == 0x1BDU,
              "RenderDlPart05Entity fx_active_1bd mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, bucket_next_1d0) == 0x1D0U,
              "RenderDlPart05Entity bucket_next_1d0 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, active_prev) == 0x1D4U,
              "RenderDlPart05Entity active_prev mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Entity, active_next) == 0x1D8U,
              "RenderDlPart05Entity active_next mismatch");
#endif

/* Display-list entity pool containing free, active, and priority-bucketed lists. */
typedef struct RenderDlPart05Pool {
    u8 reserved_00[0x7800]; /* TODO */
    SwarmListHeader free_list;
    SwarmListHeader active_list;
    SwarmListHeader bucket_lists[RENDER_DL_PART05_BUCKET_COUNT];
} RenderDlPart05Pool;

STATIC_ASSERT(offsetof(RenderDlPart05Pool, free_list) == 0x7800U,
              "RenderDlPart05Pool free_list mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Pool, active_list) == 0x7814U,
              "RenderDlPart05Pool active_list mismatch");
STATIC_ASSERT(offsetof(RenderDlPart05Pool, bucket_lists) == 0x7828U,
              "RenderDlPart05Pool bucket_lists mismatch");

#endif /* RENDER_DISPLAY_LIST_PART05_H */
