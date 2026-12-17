#ifndef RENDER_DL_ATTACH_GROUND_SHADOW_H
#define RENDER_DL_ATTACH_GROUND_SHADOW_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_DL_PART02_ENTITY_FLAG_ATTACH_BONE 0x00010000U
#define RENDER_DL_PART02_ENTITY_FLAG_WOBBLE      0x00020000U
#define RENDER_DL_PART02_ENTITY_FLAG_NO_OSC_MASK 0x00030000U
#define RENDER_DL_PART02_ENTITY_FLAG_ATTACH_MTX  0x00400000U
#define RENDER_DL_PART02_ENTITY_FLAG_CLAMPED_Y   0x00800000U

#define RENDER_DL_PART02_TYPE_FLAG_SHADOW_FADE   0x00000001U
#define RENDER_DL_PART02_TYPE_FLAG_DEPTH_SCALE   0x00000004U
#define RENDER_DL_PART02_TYPE_FLAG_HEIGHT_OFFSET 0x00000008U
#define RENDER_DL_PART02_TYPE_FLAG_FLOOR_SNAP    0x00000400U
#define RENDER_DL_PART02_TYPE_FLAG_ALPHA_SCALE   0x00080000U

#define RENDER_DL_PART02_ACTOR_FLAG_OWNER_MTX    0x00300000U

#define RENDER_DL_PART02_RDP_CMD_PIPESYNC        0xE7000000U
#define RENDER_DL_PART02_RDP_CMD_SETOTHERMODE_H  0xE3000A01U
#define RENDER_DL_PART02_RDP_SHADOW_OTHERMODE_LO 0x00100000U

/* Opaque surface/sector descriptor referenced at offset 0x10 of entities and actors. */
typedef struct DlAttachGroundShadowSurface {
    u32 pad_00; /* 0x00: unreferenced padding */
} DlAttachGroundShadowSurface;

/* Scale configuration referenced at offset 0x24 of DlAttachGroundShadowObjectType. */
typedef struct DlAttachGroundShadowScaleCfg {
    u32 pad_00[6]; /* 0x00: unreferenced padding */
    f32 shadow_scale_18;
    f32 min_depth_scale_1c;
    f32 max_depth_scale_20;
} DlAttachGroundShadowScaleCfg;

STATIC_ASSERT(offsetof(DlAttachGroundShadowScaleCfg, shadow_scale_18) == 0x18U, "DlAttachGroundShadowScaleCfg shadow_scale_18 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowScaleCfg, min_depth_scale_1c) == 0x1CU, "DlAttachGroundShadowScaleCfg min_depth_scale_1c mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowScaleCfg, max_depth_scale_20) == 0x20U, "DlAttachGroundShadowScaleCfg max_depth_scale_20 mismatch");

/* Oscillation configuration referenced at offset 0x2C of DlAttachGroundShadowObjectType. */
typedef struct DlAttachGroundShadowOscCfg {
    u32 pad_00[6]; /* 0x00: unreferenced padding */
    s8 ramp_frames_18;
} DlAttachGroundShadowOscCfg;

STATIC_ASSERT(offsetof(DlAttachGroundShadowOscCfg, ramp_frames_18) == 0x18U, "DlAttachGroundShadowOscCfg ramp_frames_18 mismatch");

/* Shared type descriptor referenced at offset 0x100 of DlAttachGroundShadowEntity. */
typedef struct DlAttachGroundShadowObjectType {
    u32 flags;
    u32 pad_04; /* 0x04: unreferenced padding */
    s8 alpha_scale_mode_08; /* 0x08: alpha scale mode (1 scales dist_scale by entity alpha) */
    s8 pad_09; /* 0x09: unreferenced padding */
    s8 surface_clamp_0a;    /* 0x0A: enables floor/ceiling Y clamping in anim modes -5 and -2 */
    u8 pad_0b; /* 0x0B: unreferenced padding */
    u32 pad_0c[2]; /* 0x0C: unreferenced padding */
    s32 model_ctx;
    u32 pad_18[3]; /* 0x18: unreferenced padding */
    DlAttachGroundShadowScaleCfg *scale_cfg_24;
    u32 pad_28; /* 0x28: unreferenced padding */
    DlAttachGroundShadowOscCfg *osc_cfg_2c;
} DlAttachGroundShadowObjectType;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlAttachGroundShadowObjectType, flags) == 0x00U, "DlAttachGroundShadowObjectType flags mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowObjectType, alpha_scale_mode_08) == 0x08U, "DlAttachGroundShadowObjectType alpha_scale_mode_08 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowObjectType, surface_clamp_0a) == 0x0AU, "DlAttachGroundShadowObjectType surface_clamp_0a mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowObjectType, model_ctx) == 0x14U, "DlAttachGroundShadowObjectType model_ctx mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowObjectType, scale_cfg_24) == 0x24U, "DlAttachGroundShadowObjectType scale_cfg_24 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowObjectType, osc_cfg_2c) == 0x2CU, "DlAttachGroundShadowObjectType osc_cfg_2c mismatch");
#endif

/* Transform owner holding world matrix at offset 0x150. */
typedef struct DlAttachGroundShadowMtxOwner {
    u8 pad_00[0x150]; /* 0x00: unreferenced padding */
    Matrix4f mtx_150;
} DlAttachGroundShadowMtxOwner;

STATIC_ASSERT(offsetof(DlAttachGroundShadowMtxOwner, mtx_150) == 0x150U, "DlAttachGroundShadowMtxOwner mtx_150 mismatch");

/* Secondary actor sub-object holding transform matrix owner at offset 0x574. */
typedef struct DlAttachGroundShadowActorSub {
    u8 pad_00[0x574]; /* 0x00: unreferenced padding */
    DlAttachGroundShadowMtxOwner *mtx_owner;
} DlAttachGroundShadowActorSub;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlAttachGroundShadowActorSub, mtx_owner) == 0x574U, "DlAttachGroundShadowActorSub mtx_owner mismatch");
#endif

/* Actor reference linked by attached/parented display-list entities. */
typedef struct DlAttachGroundShadowActor {
    u32 pad_00; /* 0x00: unreferenced padding */
    Vec3f pos;
    DlAttachGroundShadowSurface *surface;
    u32 pad_14[20]; /* 0x14: unreferenced padding */
    Matrix4f transform_mtx;
    SwarmFixedMtxParts *bone_mtx_table;
    u32 pad_a8[14]; /* 0xA8: unreferenced padding */
    u32 status_flags;
    u32 pad_e4[54]; /* 0xE4: unreferenced padding */
    DlAttachGroundShadowActorSub *sub_obj_1bc;
} DlAttachGroundShadowActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlAttachGroundShadowActor, pos) == 0x04U, "DlAttachGroundShadowActor pos mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowActor, surface) == 0x10U, "DlAttachGroundShadowActor surface mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowActor, transform_mtx) == 0x64U, "DlAttachGroundShadowActor transform_mtx mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowActor, bone_mtx_table) == 0xA4U, "DlAttachGroundShadowActor bone_mtx_table mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowActor, status_flags) == 0xE0U, "DlAttachGroundShadowActor status_flags mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowActor, sub_obj_1bc) == 0x1BCU, "DlAttachGroundShadowActor sub_obj_1bc mismatch");
#endif

/* Camera context passed to RenderDl_Dispatch_0009. */
typedef struct DlAttachGroundShadowCamCtx {
    u8 pad_00[0x6C]; /* 0x00: unreferenced padding */
    f32 fov_6c;
} DlAttachGroundShadowCamCtx;

STATIC_ASSERT(offsetof(DlAttachGroundShadowCamCtx, fov_6c) == 0x6CU, "DlAttachGroundShadowCamCtx fov_6c mismatch");

/* Shadow ground-raycast result buffer stored in gRenderState_0085. */
typedef struct DlAttachGroundShadowShadowHit {
    s32 active;
    u32 pad_04[2]; /* 0x04: unreferenced padding */
    f32 hit_y;
    u32 pad_10[53]; /* 0x10: unreferenced padding */
    Vec3f rot_e4;
} DlAttachGroundShadowShadowHit;

STATIC_ASSERT(offsetof(DlAttachGroundShadowShadowHit, active) == 0x00U, "DlAttachGroundShadowShadowHit active mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowShadowHit, hit_y) == 0x0CU, "DlAttachGroundShadowShadowHit hit_y mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowShadowHit, rot_e4) == 0xE4U, "DlAttachGroundShadowShadowHit rot_e4 mismatch");

/* Initial 0x40-byte entity header cloned for ground shadow raycasts. */
typedef struct DlAttachGroundShadowHeader {
    u16 pad_00; /* 0x00: unreferenced padding */
    u16 instance_id;
    Vec3f pos;
    DlAttachGroundShadowSurface *surface;
    u32 pad_14; /* 0x14: unreferenced padding */
    Vec3f rot;
    u32 camera_override;
    u32 pad_28[6]; /* 0x28: unreferenced padding */
} DlAttachGroundShadowHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(DlAttachGroundShadowHeader) == 0x40U, "DlAttachGroundShadowHeader size mismatch");
#endif

/* Display-list particle/effect entity record. */
typedef struct DlAttachGroundShadowEntity {
    DlAttachGroundShadowHeader header;
    Vec3f attach_offset_40;
    u32 flags;
    u32 pad_50[44]; /* 0x50: unreferenced padding */
    DlAttachGroundShadowObjectType *type_desc;
    u32 pad_104[4]; /* 0x104: unreferenced padding */
    DlAttachGroundShadowActor *parent_actor_114;
    u32 pad_118; /* 0x118: unreferenced padding */
    DlAttachGroundShadowActor *attach_actor_11c;
    u32 pad_120; /* 0x120: unreferenced padding */
    f32 age_124;
    u32 pad_128[2]; /* 0x128: unreferenced padding */
    s16 max_life_130;
    u16 pad_132; /* 0x132: unreferenced padding */
    f32 scale_x_134;
    f32 scale_y_138;
    f32 scale_factor_13c;
    u32 pad_140[6]; /* 0x140: unreferenced padding */
    Vec3f dir_158;
    Vec3f orient_164;
    u32 pad_170[4]; /* 0x170: unreferenced padding */
    f32 osc_phase_x_180;
    f32 osc_phase_y_184;
    u32 pad_188[2]; /* 0x188: unreferenced padding */
    f32 osc_amp_x_190;
    f32 osc_amp_y_194;
    u32 pad_198[7]; /* 0x198: unreferenced padding */
    s8 anim_mode;
    s8 bone_index_1b5;
    u16 pad_1b6; /* 0x1B6: unreferenced padding */
    u32 pad_1b8; /* 0x1B8: unreferenced padding */
    u8 alpha_1bc;
    u8 pad_1bd[3]; /* 0x1BD: unreferenced padding */
} DlAttachGroundShadowEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, attach_offset_40) == 0x40U, "DlAttachGroundShadowEntity attach_offset_40 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, flags) == 0x4CU, "DlAttachGroundShadowEntity flags mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, type_desc) == 0x100U, "DlAttachGroundShadowEntity type_desc mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, parent_actor_114) == 0x114U, "DlAttachGroundShadowEntity parent_actor_114 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, attach_actor_11c) == 0x11CU, "DlAttachGroundShadowEntity attach_actor_11c mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, age_124) == 0x124U, "DlAttachGroundShadowEntity age_124 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, max_life_130) == 0x130U, "DlAttachGroundShadowEntity max_life_130 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, scale_x_134) == 0x134U, "DlAttachGroundShadowEntity scale_x_134 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, scale_y_138) == 0x138U, "DlAttachGroundShadowEntity scale_y_138 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, scale_factor_13c) == 0x13CU, "DlAttachGroundShadowEntity scale_factor_13c mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, dir_158) == 0x158U, "DlAttachGroundShadowEntity dir_158 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, orient_164) == 0x164U, "DlAttachGroundShadowEntity orient_164 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, osc_phase_x_180) == 0x180U, "DlAttachGroundShadowEntity osc_phase_x_180 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, osc_phase_y_184) == 0x184U, "DlAttachGroundShadowEntity osc_phase_y_184 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, osc_amp_x_190) == 0x190U, "DlAttachGroundShadowEntity osc_amp_x_190 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, osc_amp_y_194) == 0x194U, "DlAttachGroundShadowEntity osc_amp_y_194 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, anim_mode) == 0x1B4U, "DlAttachGroundShadowEntity anim_mode mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, bone_index_1b5) == 0x1B5U, "DlAttachGroundShadowEntity bone_index_1b5 mismatch");
STATIC_ASSERT(offsetof(DlAttachGroundShadowEntity, alpha_1bc) == 0x1BCU, "DlAttachGroundShadowEntity alpha_1bc mismatch");
#endif

#endif /* RENDER_DL_ATTACH_GROUND_SHADOW_H */
