#ifndef RENDER_DL_SPRITE_COLOR_TEARDOWN_H
#define RENDER_DL_SPRITE_COLOR_TEARDOWN_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_DL_PART03_MIN_DL_HEADROOM 0x0BB8U

#define RENDER_DL_PART03_ENTITY_FLAG_ALT_SWAP    0x00000002U
#define RENDER_DL_PART03_ENTITY_FLAG_POOL_ALLOC  0x00000100U
#define RENDER_DL_PART03_ENTITY_FLAG_NO_REMOVE   0x00000800U
#define RENDER_DL_PART03_ENTITY_FLAG_RENDERED    0x00100000U
#define RENDER_DL_PART03_ENTITY_FLAG_CLAMPED_Y   0x00800000U
#define RENDER_DL_PART03_ENTITY_FLAG_ACTIVE_LIST 0x01000000U
#define RENDER_DL_PART03_ENTITY_FLAG_CLEAR_MASK  0xFDFFFEFFU

#define RENDER_DL_PART03_TYPE_FLAG_LIFE_FADE     0x00000001U
#define RENDER_DL_PART03_TYPE_FLAG_TEX_W_DOUBLE  0x00000100U
#define RENDER_DL_PART03_TYPE_FLAG_TEX_H_DOUBLE  0x00000200U
#define RENDER_DL_PART03_TYPE_FLAG_SUB_MODE      0x00000400U
#define RENDER_DL_PART03_TYPE_FLAG_WORLD_MODE    0x00004000U
#define RENDER_DL_PART03_TYPE_FLAG_LOS_ALPHA     0x00080000U
#define RENDER_DL_PART03_TYPE_FLAG_COLOR_SWAP    0x02000000U

#define RENDER_DL_PART03_WORLD_FLAG_ALT_MODE     0x00000100U

#define RENDER_DL_PART03_ENTITY_KIND_ATTACHED    2U
#define RENDER_DL_PART03_ID_ATTACH_A             0x000DU
#define RENDER_DL_PART03_ID_PLAYER_LINK          0x000EU
#define RENDER_DL_PART03_ID_ATTACH_B             0x00A4U

#define RENDER_DL_PART03_RDP_CMD_VTX_QUAD        0x01004008U
#define RENDER_DL_PART03_RDP_CMD_TRI_QUAD        0x06000204U
#define RENDER_DL_PART03_RDP_TRI_QUAD_PARAM      0x00040600U
#define RENDER_DL_PART03_RDP_CMD_TEXTURE_ON      0xD7FF0002U
#define RENDER_DL_PART03_RDP_CMD_MTX_LOAD        0xDA380003U
#define RENDER_DL_PART03_RDP_CMD_SETPRIMCOLOR    0xFA000000U
#define RENDER_DL_PART03_RDP_CMD_SETENVCOLOR     0xFB000000U

/* Active render target state holding the frame display-list base address. */
typedef struct DlSpriteColorTeardownRenderTarget {
    u32 pad_00[0x45]; /* 0x00: unreferenced padding */
    u32 dl_base_addr;
} DlSpriteColorTeardownRenderTarget;

STATIC_ASSERT(offsetof(DlSpriteColorTeardownRenderTarget, dl_base_addr) == 0x114U,
              "DlSpriteColorTeardownRenderTarget dl_base_addr mismatch");

/* Texture header metadata returned via Boot_Update_0060. */
typedef struct DlSpriteColorTeardownTexHeader {
    u8 format;
    u8 frame_div;
    u8 width_log2;
    u8 height_log2;
} DlSpriteColorTeardownTexHeader;

STATIC_ASSERT(offsetof(DlSpriteColorTeardownTexHeader, format) == 0x00U, "DlSpriteColorTeardownTexHeader format mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownTexHeader, width_log2) == 0x02U, "DlSpriteColorTeardownTexHeader width_log2 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownTexHeader, height_log2) == 0x03U, "DlSpriteColorTeardownTexHeader height_log2 mismatch");

/* Texture frame-count and header summary populated by Boot_Update_0060. */
typedef struct DlSpriteColorTeardownTexInfo {
    s32 divisor0;
    s32 divisor1;
    DlSpriteColorTeardownTexHeader *header;
} DlSpriteColorTeardownTexInfo;

STATIC_ASSERT(offsetof(DlSpriteColorTeardownTexInfo, divisor0) == 0x00U, "DlSpriteColorTeardownTexInfo divisor0 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownTexInfo, divisor1) == 0x04U, "DlSpriteColorTeardownTexInfo divisor1 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownTexInfo, header) == 0x08U, "DlSpriteColorTeardownTexInfo header mismatch");

/* Texture ROM address and byte-size descriptor passed to Boot_Update_0059 and Boot_Dispatch_0056. */
typedef struct DlSpriteColorTeardownTexAssetDesc {
    s32 rom_addr;
    s32 size;
} DlSpriteColorTeardownTexAssetDesc;

STATIC_ASSERT(sizeof(DlSpriteColorTeardownTexAssetDesc) == 0x08U, "DlSpriteColorTeardownTexAssetDesc size mismatch");

/* Target RGB color configuration referenced at offset 0x34 of DlSpriteColorTeardownObjectType. */
typedef struct DlSpriteColorTeardownColorCfg {
    u8 pad_00[6]; /* 0x00: unreferenced padding */
    u8 target_prim_rgb[3];
    u8 target_env_rgb[3];
} DlSpriteColorTeardownColorCfg;

STATIC_ASSERT(offsetof(DlSpriteColorTeardownColorCfg, target_prim_rgb) == 0x06U,
              "DlSpriteColorTeardownColorCfg target_prim_rgb mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownColorCfg, target_env_rgb) == 0x09U,
              "DlSpriteColorTeardownColorCfg target_env_rgb mismatch");

/* Fade and render-mode sub-configuration referenced at offset 0x38 of DlSpriteColorTeardownObjectType. */
typedef struct DlSpriteColorTeardownSubCfg {
    u8 pad_00[5]; /* 0x00: unreferenced padding */
    s8 dist_fade_mode_05;
    u8 pad_06[3]; /* 0x06: unreferenced padding */
    s8 fade_in_09;
    s8 fade_out_0a;
    u8 pad_0b[3]; /* 0x0B: unreferenced padding */
    s8 mode_0e;
} DlSpriteColorTeardownSubCfg;

STATIC_ASSERT(offsetof(DlSpriteColorTeardownSubCfg, dist_fade_mode_05) == 0x05U,
              "DlSpriteColorTeardownSubCfg dist_fade_mode_05 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownSubCfg, fade_in_09) == 0x09U,
              "DlSpriteColorTeardownSubCfg fade_in_09 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownSubCfg, fade_out_0a) == 0x0AU,
              "DlSpriteColorTeardownSubCfg fade_out_0a mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownSubCfg, mode_0e) == 0x0EU,
              "DlSpriteColorTeardownSubCfg mode_0e mismatch");

/* Shared type descriptor referenced at offset 0x100 of DlSpriteColorTeardownEntity. */
typedef struct DlSpriteColorTeardownObjectType {
    u32 flags;
    u32 pad_04; /* 0x04: unreferenced padding */
    s8 anim_type_08;
    u8 pad_09[3]; /* 0x09: unreferenced padding */
    u32 pad_0c[10]; /* 0x0C: unreferenced padding */
    DlSpriteColorTeardownColorCfg *color_cfg_34;
    DlSpriteColorTeardownSubCfg *sub_cfg_38;
} DlSpriteColorTeardownObjectType;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlSpriteColorTeardownObjectType, flags) == 0x00U, "DlSpriteColorTeardownObjectType flags mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownObjectType, anim_type_08) == 0x08U,
              "DlSpriteColorTeardownObjectType anim_type_08 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownObjectType, color_cfg_34) == 0x34U,
              "DlSpriteColorTeardownObjectType color_cfg_34 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownObjectType, sub_cfg_38) == 0x38U,
              "DlSpriteColorTeardownObjectType sub_cfg_38 mismatch");
#endif

/* Camera/viewport context passed to RenderDl_Dispatch_0011 and read via gWorldState_0089. */
typedef struct DlSpriteColorTeardownCamera {
    u32 pad_00[2]; /* 0x00: unreferenced padding */
    s32 viewport_idx;
    u32 pad_0c[6]; /* 0x0C: unreferenced padding */
    u32 camera_override;
    u32 pad_28[60]; /* 0x28: unreferenced padding */
    Vec3f eye_pos;
    u32 pad_124[59]; /* 0x124: unreferenced padding */
    Matrix4f view_mtx;
    u32 pad_250[182]; /* 0x250: unreferenced padding */
    f32 far_dist_528;
} DlSpriteColorTeardownCamera;

STATIC_ASSERT(offsetof(DlSpriteColorTeardownCamera, viewport_idx) == 0x08U, "DlSpriteColorTeardownCamera viewport_idx mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownCamera, camera_override) == 0x24U,
              "DlSpriteColorTeardownCamera camera_override mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownCamera, eye_pos) == 0x118U, "DlSpriteColorTeardownCamera eye_pos mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownCamera, view_mtx) == 0x210U, "DlSpriteColorTeardownCamera view_mtx mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownCamera, far_dist_528) == 0x528U, "DlSpriteColorTeardownCamera far_dist_528 mismatch");

/* Initial 0x40-byte entity header cloned for line-of-sight visibility probes. */
typedef struct DlSpriteColorTeardownHeader {
    u8 kind_00;
    u8 pad_01; /* 0x01: unreferenced padding */
    u16 instance_id;
    Vec3f pos;
    void *surface;
    u32 pad_14; /* 0x14: unreferenced padding */
    Vec3f rot;
    u32 camera_override;
    u32 pad_28[6]; /* 0x28: unreferenced padding */
} DlSpriteColorTeardownHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(DlSpriteColorTeardownHeader) == 0x40U, "DlSpriteColorTeardownHeader size mismatch");
#endif

/* Display-list particle/effect entity record. */
typedef struct DlSpriteColorTeardownEntity {
    DlSpriteColorTeardownHeader header;
    u32 pad_40[3]; /* 0x40: unreferenced padding */
    u32 flags;
    SwarmFixedMtxWords mtx_slots[2];
    u32 pad_d0[12]; /* 0xD0: unreferenced padding */
    DlSpriteColorTeardownObjectType *type_desc;
    DlSpriteColorTeardownTexAssetDesc tex_desc_104;
    u32 pad_10c; /* 0x10C: unreferenced padding */
    struct DlSpriteColorTeardownEntity *attached_110;
    u32 pad_114; /* 0x114: unreferenced padding */
    s32 *ref_count_118;
    u32 pad_11c; /* 0x11C: unreferenced padding */
    void *anim_node_120;
    f32 age_124;
    f32 frame_pos_128;
    u32 pad_12c; /* 0x12C: unreferenced padding */
    s16 max_life_130;
    s8 frame_idx_132;
    s8 cached_frame_133;
    u32 pad_134[18]; /* 0x134: unreferenced padding */
    f32 alpha_f_17c;
    u32 pad_180[13]; /* 0x180: unreferenced padding */
    u16 pad_1b4; /* 0x1B4: unreferenced padding */
    u8 prim_rgb[3];
    u8 env_rgb[3];
    u8 alpha_1bc;
    u8 fx_active_1bd;
    u16 pad_1be; /* 0x1BE: unreferenced padding */
    u32 pad_1c0[2]; /* 0x1C0: unreferenced padding */
    SwarmListHeader *owner_list;
} DlSpriteColorTeardownEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, flags) == 0x4CU, "DlSpriteColorTeardownEntity flags mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, mtx_slots) == 0x50U, "DlSpriteColorTeardownEntity mtx_slots mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, type_desc) == 0x100U, "DlSpriteColorTeardownEntity type_desc mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, tex_desc_104) == 0x104U, "DlSpriteColorTeardownEntity tex_desc_104 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, attached_110) == 0x110U, "DlSpriteColorTeardownEntity attached_110 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, ref_count_118) == 0x118U, "DlSpriteColorTeardownEntity ref_count_118 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, anim_node_120) == 0x120U, "DlSpriteColorTeardownEntity anim_node_120 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, age_124) == 0x124U, "DlSpriteColorTeardownEntity age_124 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, frame_pos_128) == 0x128U, "DlSpriteColorTeardownEntity frame_pos_128 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, max_life_130) == 0x130U, "DlSpriteColorTeardownEntity max_life_130 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, frame_idx_132) == 0x132U, "DlSpriteColorTeardownEntity frame_idx_132 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, cached_frame_133) == 0x133U,
              "DlSpriteColorTeardownEntity cached_frame_133 mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, alpha_f_17c) == 0x17CU, "DlSpriteColorTeardownEntity alpha_f_17c mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, prim_rgb) == 0x1B6U, "DlSpriteColorTeardownEntity prim_rgb mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, env_rgb) == 0x1B9U, "DlSpriteColorTeardownEntity env_rgb mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, alpha_1bc) == 0x1BCU, "DlSpriteColorTeardownEntity alpha_1bc mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, fx_active_1bd) == 0x1BDU, "DlSpriteColorTeardownEntity fx_active_1bd mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownEntity, owner_list) == 0x1C8U, "DlSpriteColorTeardownEntity owner_list mismatch");
#endif

/* Display-list entity pool containing free and active intrusive lists. */
typedef struct DlSpriteColorTeardownPool {
    u8 pad_00[0x7800]; /* 0x00: unreferenced padding */
    SwarmListHeader free_list;
    SwarmListHeader active_list;
} DlSpriteColorTeardownPool;

STATIC_ASSERT(offsetof(DlSpriteColorTeardownPool, free_list) == 0x7800U, "DlSpriteColorTeardownPool free_list mismatch");
STATIC_ASSERT(offsetof(DlSpriteColorTeardownPool, active_list) == 0x7814U, "DlSpriteColorTeardownPool active_list mismatch");

#endif /* RENDER_DL_SPRITE_COLOR_TEARDOWN_H */
