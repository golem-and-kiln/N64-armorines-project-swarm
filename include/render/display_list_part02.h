#ifndef RENDER_DISPLAY_LIST_PART02_H
#define RENDER_DISPLAY_LIST_PART02_H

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

/* 8-byte RDP display-list command emitted to the active DL cursor. */
typedef struct RenderDlPart02Command {
    u32 w0;
    u32 w1;
} RenderDlPart02Command;

STATIC_ASSERT(sizeof(RenderDlPart02Command) == 0x08U, "RenderDlPart02Command size mismatch");

/* N64 RSP 16.16 fixed-point matrix (0x40 bytes). */
typedef struct RenderDlPart02FixedMtx {
    u32 int_part[8];
    u32 frac_part[8];
} RenderDlPart02FixedMtx;

STATIC_ASSERT(sizeof(RenderDlPart02FixedMtx) == 0x40U, "RenderDlPart02FixedMtx size mismatch");

/* Opaque surface/sector descriptor referenced at offset 0x10 of entities and actors. */
typedef struct RenderDlPart02Surface {
    u32 reserved_00; /* TODO */
} RenderDlPart02Surface;

/* Scale configuration referenced at offset 0x24 of RenderDlPart02ObjectType. */
typedef struct RenderDlPart02ScaleCfg {
    u32 reserved_00[6]; /* TODO */
    f32 shadow_scale_18;
    f32 min_depth_scale_1c;
    f32 max_depth_scale_20;
} RenderDlPart02ScaleCfg;

STATIC_ASSERT(offsetof(RenderDlPart02ScaleCfg, shadow_scale_18) == 0x18U, "RenderDlPart02ScaleCfg shadow_scale_18 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02ScaleCfg, min_depth_scale_1c) == 0x1CU, "RenderDlPart02ScaleCfg min_depth_scale_1c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02ScaleCfg, max_depth_scale_20) == 0x20U, "RenderDlPart02ScaleCfg max_depth_scale_20 mismatch");

/* Oscillation configuration referenced at offset 0x2C of RenderDlPart02ObjectType. */
typedef struct RenderDlPart02OscCfg {
    u32 reserved_00[6]; /* TODO */
    s8 ramp_frames_18;
} RenderDlPart02OscCfg;

STATIC_ASSERT(offsetof(RenderDlPart02OscCfg, ramp_frames_18) == 0x18U, "RenderDlPart02OscCfg ramp_frames_18 mismatch");

/* Shared type descriptor referenced at offset 0x100 of RenderDlPart02Entity. */
typedef struct RenderDlPart02ObjectType {
    u32 flags;
    u32 reserved_04; /* TODO */
    s8 flag_08;
    s8 reserved_09; /* TODO */
    s8 flag_0a;
    u8 reserved_0b; /* TODO */
    u32 reserved_0c[2]; /* TODO */
    s32 model_ctx;
    u32 reserved_18[3]; /* TODO */
    RenderDlPart02ScaleCfg *scale_cfg_24;
    u32 reserved_28; /* TODO */
    RenderDlPart02OscCfg *osc_cfg_2c;
} RenderDlPart02ObjectType;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart02ObjectType, flags) == 0x00U, "RenderDlPart02ObjectType flags mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02ObjectType, flag_08) == 0x08U, "RenderDlPart02ObjectType flag_08 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02ObjectType, flag_0a) == 0x0AU, "RenderDlPart02ObjectType flag_0a mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02ObjectType, model_ctx) == 0x14U, "RenderDlPart02ObjectType model_ctx mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02ObjectType, scale_cfg_24) == 0x24U, "RenderDlPart02ObjectType scale_cfg_24 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02ObjectType, osc_cfg_2c) == 0x2CU, "RenderDlPart02ObjectType osc_cfg_2c mismatch");
#endif

/* Transform owner holding world matrix at offset 0x150. */
typedef struct RenderDlPart02MtxOwner {
    u8 reserved_00[0x150]; /* TODO */
    Matrix4f mtx_150;
} RenderDlPart02MtxOwner;

STATIC_ASSERT(offsetof(RenderDlPart02MtxOwner, mtx_150) == 0x150U, "RenderDlPart02MtxOwner mtx_150 mismatch");

/* Secondary actor sub-object holding transform matrix owner at offset 0x574. */
typedef struct RenderDlPart02ActorSub {
    u8 reserved_00[0x574]; /* TODO */
    RenderDlPart02MtxOwner *mtx_owner;
} RenderDlPart02ActorSub;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart02ActorSub, mtx_owner) == 0x574U, "RenderDlPart02ActorSub mtx_owner mismatch");
#endif

/* Actor reference linked by attached/parented display-list entities. */
typedef struct RenderDlPart02Actor {
    u32 reserved_00; /* TODO */
    Vec3f pos;
    RenderDlPart02Surface *surface;
    u32 reserved_14[20]; /* TODO */
    Matrix4f transform_mtx;
    RenderDlPart02FixedMtx *bone_mtx_table;
    u32 reserved_a8[14]; /* TODO */
    u32 status_flags;
    u32 reserved_e4[54]; /* TODO */
    RenderDlPart02ActorSub *sub_obj_1bc;
} RenderDlPart02Actor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart02Actor, pos) == 0x04U, "RenderDlPart02Actor pos mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Actor, surface) == 0x10U, "RenderDlPart02Actor surface mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Actor, transform_mtx) == 0x64U, "RenderDlPart02Actor transform_mtx mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Actor, bone_mtx_table) == 0xA4U, "RenderDlPart02Actor bone_mtx_table mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Actor, status_flags) == 0xE0U, "RenderDlPart02Actor status_flags mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Actor, sub_obj_1bc) == 0x1BCU, "RenderDlPart02Actor sub_obj_1bc mismatch");
#endif

/* Camera context passed to RenderDl_Dispatch_0009. */
typedef struct RenderDlPart02CamCtx {
    u8 reserved_00[0x6C]; /* TODO */
    f32 fov_6c;
} RenderDlPart02CamCtx;

STATIC_ASSERT(offsetof(RenderDlPart02CamCtx, fov_6c) == 0x6CU, "RenderDlPart02CamCtx fov_6c mismatch");

/* Shadow ground-raycast result buffer stored in gRenderState_0085. */
typedef struct RenderDlPart02ShadowHit {
    s32 active;
    u32 reserved_04[2]; /* TODO */
    f32 hit_y;
    u32 reserved_10[53]; /* TODO */
    Vec3f rot_e4;
} RenderDlPart02ShadowHit;

STATIC_ASSERT(offsetof(RenderDlPart02ShadowHit, active) == 0x00U, "RenderDlPart02ShadowHit active mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02ShadowHit, hit_y) == 0x0CU, "RenderDlPart02ShadowHit hit_y mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02ShadowHit, rot_e4) == 0xE4U, "RenderDlPart02ShadowHit rot_e4 mismatch");

/* Initial 0x40-byte entity header cloned for ground shadow raycasts. */
typedef struct RenderDlPart02Header {
    u16 slot_00; /* TODO */
    u16 instance_id;
    Vec3f pos;
    RenderDlPart02Surface *surface;
    u32 reserved_14; /* TODO */
    Vec3f rot;
    u32 camera_override;
    u32 reserved_28[6]; /* TODO */
} RenderDlPart02Header;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderDlPart02Header) == 0x40U, "RenderDlPart02Header size mismatch");
#endif

/* Display-list particle/effect entity record. */
typedef struct RenderDlPart02Entity {
    RenderDlPart02Header header;
    Vec3f attach_offset_40;
    u32 flags;
    u32 reserved_50[44]; /* TODO */
    RenderDlPart02ObjectType *type_desc;
    u32 reserved_104[4]; /* TODO */
    RenderDlPart02Actor *parent_actor_114;
    u32 reserved_118; /* TODO */
    RenderDlPart02Actor *attach_actor_11c;
    u32 reserved_120; /* TODO */
    f32 age_124;
    u32 reserved_128[2]; /* TODO */
    s16 max_life_130;
    u16 reserved_132; /* TODO */
    f32 scale_x_134;
    f32 scale_y_138;
    f32 scale_factor_13c;
    u32 reserved_140[6]; /* TODO */
    Vec3f dir_158;
    Vec3f orient_164;
    u32 reserved_170[4]; /* TODO */
    f32 osc_phase_x_180;
    f32 osc_phase_y_184;
    u32 reserved_188[2]; /* TODO */
    f32 osc_amp_x_190;
    f32 osc_amp_y_194;
    u32 reserved_198[7]; /* TODO */
    s8 anim_mode;
    s8 bone_index_1b5;
    u16 reserved_1b6; /* TODO */
    u32 reserved_1b8; /* TODO */
    u8 alpha_1bc;
    u8 reserved_1bd[3]; /* TODO */
} RenderDlPart02Entity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart02Entity, attach_offset_40) == 0x40U, "RenderDlPart02Entity attach_offset_40 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, flags) == 0x4CU, "RenderDlPart02Entity flags mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, type_desc) == 0x100U, "RenderDlPart02Entity type_desc mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, parent_actor_114) == 0x114U, "RenderDlPart02Entity parent_actor_114 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, attach_actor_11c) == 0x11CU, "RenderDlPart02Entity attach_actor_11c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, age_124) == 0x124U, "RenderDlPart02Entity age_124 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, max_life_130) == 0x130U, "RenderDlPart02Entity max_life_130 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, scale_x_134) == 0x134U, "RenderDlPart02Entity scale_x_134 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, scale_y_138) == 0x138U, "RenderDlPart02Entity scale_y_138 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, scale_factor_13c) == 0x13CU, "RenderDlPart02Entity scale_factor_13c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, dir_158) == 0x158U, "RenderDlPart02Entity dir_158 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, orient_164) == 0x164U, "RenderDlPart02Entity orient_164 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, osc_phase_x_180) == 0x180U, "RenderDlPart02Entity osc_phase_x_180 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, osc_phase_y_184) == 0x184U, "RenderDlPart02Entity osc_phase_y_184 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, osc_amp_x_190) == 0x190U, "RenderDlPart02Entity osc_amp_x_190 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, osc_amp_y_194) == 0x194U, "RenderDlPart02Entity osc_amp_y_194 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, anim_mode) == 0x1B4U, "RenderDlPart02Entity anim_mode mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, bone_index_1b5) == 0x1B5U, "RenderDlPart02Entity bone_index_1b5 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart02Entity, alpha_1bc) == 0x1BCU, "RenderDlPart02Entity alpha_1bc mismatch");
#endif

#endif /* RENDER_DISPLAY_LIST_PART02_H */
