#ifndef RENDER_DISPLAY_LIST_PART03_H
#define RENDER_DISPLAY_LIST_PART03_H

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

/* 32-bit word view over byte-typed global state buffers. */
typedef struct RenderDlPart03WordSlot {
    u32 value;
} RenderDlPart03WordSlot;

STATIC_ASSERT(sizeof(RenderDlPart03WordSlot) == 0x04U, "RenderDlPart03WordSlot size mismatch");

/* Camera frame timing state stored in kCameraTable_0008. */
typedef struct RenderDlPart03CameraTick {
    u32 reserved_00; /* TODO */
    f32 delta_time;
} RenderDlPart03CameraTick;

STATIC_ASSERT(offsetof(RenderDlPart03CameraTick, delta_time) == 0x04U,
              "RenderDlPart03CameraTick delta_time mismatch");

/* 8-byte N64 RDP/RSP display-list command emitted to the active DL cursor. */
typedef struct RenderDlPart03Command {
    u32 w0;
    u32 w1;
} RenderDlPart03Command;

STATIC_ASSERT(sizeof(RenderDlPart03Command) == 0x08U, "RenderDlPart03Command size mismatch");

/* N64 RSP 16.16 fixed-point matrix buffer (0x40 bytes). */
typedef struct RenderDlPart03FixedMtx {
    u32 words[16];
} RenderDlPart03FixedMtx;

STATIC_ASSERT(sizeof(RenderDlPart03FixedMtx) == 0x40U, "RenderDlPart03FixedMtx size mismatch");

/* Active render target state holding the frame display-list base address. */
typedef struct RenderDlPart03RenderTarget {
    u32 reserved_00[0x45]; /* TODO */
    u32 dl_base_addr;
} RenderDlPart03RenderTarget;

STATIC_ASSERT(offsetof(RenderDlPart03RenderTarget, dl_base_addr) == 0x114U,
              "RenderDlPart03RenderTarget dl_base_addr mismatch");

/* Texture header metadata returned via Boot_Update_0060. */
typedef struct RenderDlPart03TexHeader {
    u8 format;
    u8 frame_div;
    u8 width_log2;
    u8 height_log2;
} RenderDlPart03TexHeader;

STATIC_ASSERT(offsetof(RenderDlPart03TexHeader, format) == 0x00U, "RenderDlPart03TexHeader format mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03TexHeader, width_log2) == 0x02U, "RenderDlPart03TexHeader width_log2 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03TexHeader, height_log2) == 0x03U, "RenderDlPart03TexHeader height_log2 mismatch");

/* Texture frame-count and header summary populated by Boot_Update_0060. */
typedef struct RenderDlPart03TexInfo {
    s32 divisor0;
    s32 divisor1;
    RenderDlPart03TexHeader *header;
} RenderDlPart03TexInfo;

STATIC_ASSERT(offsetof(RenderDlPart03TexInfo, divisor0) == 0x00U, "RenderDlPart03TexInfo divisor0 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03TexInfo, divisor1) == 0x04U, "RenderDlPart03TexInfo divisor1 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03TexInfo, header) == 0x08U, "RenderDlPart03TexInfo header mismatch");

/* Texture ROM address and byte-size descriptor passed to Boot_Update_0059 and Boot_Dispatch_0056. */
typedef struct RenderDlPart03TexAssetDesc {
    s32 rom_addr;
    s32 size;
} RenderDlPart03TexAssetDesc;

STATIC_ASSERT(sizeof(RenderDlPart03TexAssetDesc) == 0x08U, "RenderDlPart03TexAssetDesc size mismatch");

/* Target RGB color configuration referenced at offset 0x34 of RenderDlPart03ObjectType. */
typedef struct RenderDlPart03ColorCfg {
    u8 reserved_00[6]; /* TODO */
    u8 target_prim_rgb[3];
    u8 target_env_rgb[3];
} RenderDlPart03ColorCfg;

STATIC_ASSERT(offsetof(RenderDlPart03ColorCfg, target_prim_rgb) == 0x06U,
              "RenderDlPart03ColorCfg target_prim_rgb mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03ColorCfg, target_env_rgb) == 0x09U,
              "RenderDlPart03ColorCfg target_env_rgb mismatch");

/* Fade and render-mode sub-configuration referenced at offset 0x38 of RenderDlPart03ObjectType. */
typedef struct RenderDlPart03SubCfg {
    u8 reserved_00[5]; /* TODO */
    s8 dist_fade_mode_05;
    u8 reserved_06[3]; /* TODO */
    s8 fade_in_09;
    s8 fade_out_0a;
    u8 reserved_0b[3]; /* TODO */
    s8 mode_0e;
} RenderDlPart03SubCfg;

STATIC_ASSERT(offsetof(RenderDlPart03SubCfg, dist_fade_mode_05) == 0x05U,
              "RenderDlPart03SubCfg dist_fade_mode_05 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03SubCfg, fade_in_09) == 0x09U,
              "RenderDlPart03SubCfg fade_in_09 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03SubCfg, fade_out_0a) == 0x0AU,
              "RenderDlPart03SubCfg fade_out_0a mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03SubCfg, mode_0e) == 0x0EU,
              "RenderDlPart03SubCfg mode_0e mismatch");

/* Shared type descriptor referenced at offset 0x100 of RenderDlPart03Entity. */
typedef struct RenderDlPart03ObjectType {
    u32 flags;
    u32 reserved_04; /* TODO */
    s8 anim_type_08;
    u8 reserved_09[3]; /* TODO */
    u32 reserved_0c[10]; /* TODO */
    RenderDlPart03ColorCfg *color_cfg_34;
    RenderDlPart03SubCfg *sub_cfg_38;
} RenderDlPart03ObjectType;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart03ObjectType, flags) == 0x00U, "RenderDlPart03ObjectType flags mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03ObjectType, anim_type_08) == 0x08U,
              "RenderDlPart03ObjectType anim_type_08 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03ObjectType, color_cfg_34) == 0x34U,
              "RenderDlPart03ObjectType color_cfg_34 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03ObjectType, sub_cfg_38) == 0x38U,
              "RenderDlPart03ObjectType sub_cfg_38 mismatch");
#endif

/* Camera/viewport context passed to RenderDl_Dispatch_0011 and read via gWorldState_0089. */
typedef struct RenderDlPart03Camera {
    u32 reserved_00[2]; /* TODO */
    s32 viewport_idx;
    u32 reserved_0c[6]; /* TODO */
    u32 camera_override;
    u32 reserved_28[60]; /* TODO */
    Vec3f eye_pos;
    u32 reserved_124[59]; /* TODO */
    Matrix4f view_mtx;
    u32 reserved_250[182]; /* TODO */
    f32 far_dist_528;
} RenderDlPart03Camera;

STATIC_ASSERT(offsetof(RenderDlPart03Camera, viewport_idx) == 0x08U, "RenderDlPart03Camera viewport_idx mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Camera, camera_override) == 0x24U,
              "RenderDlPart03Camera camera_override mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Camera, eye_pos) == 0x118U, "RenderDlPart03Camera eye_pos mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Camera, view_mtx) == 0x210U, "RenderDlPart03Camera view_mtx mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Camera, far_dist_528) == 0x528U, "RenderDlPart03Camera far_dist_528 mismatch");

/* Initial 0x40-byte entity header cloned for line-of-sight visibility probes. */
typedef struct RenderDlPart03Header {
    u8 kind_00;
    u8 slot_01; /* TODO */
    u16 instance_id;
    Vec3f pos;
    void *surface;
    u32 reserved_14; /* TODO */
    Vec3f rot;
    u32 camera_override;
    u32 reserved_28[6]; /* TODO */
} RenderDlPart03Header;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderDlPart03Header) == 0x40U, "RenderDlPart03Header size mismatch");
#endif

/* Display-list particle/effect entity record. */
typedef struct RenderDlPart03Entity {
    RenderDlPart03Header header;
    u32 reserved_40[3]; /* TODO */
    u32 flags;
    RenderDlPart03FixedMtx mtx_slots[2];
    u32 reserved_d0[12]; /* TODO */
    RenderDlPart03ObjectType *type_desc;
    RenderDlPart03TexAssetDesc tex_desc_104;
    u32 reserved_10c; /* TODO */
    struct RenderDlPart03Entity *attached_110;
    u32 reserved_114; /* TODO */
    s32 *ref_count_118;
    u32 reserved_11c; /* TODO */
    void *anim_node_120;
    f32 age_124;
    f32 frame_pos_128;
    u32 reserved_12c; /* TODO */
    s16 max_life_130;
    s8 frame_idx_132;
    s8 cached_frame_133;
    u32 reserved_134[18]; /* TODO */
    f32 alpha_f_17c;
    u32 reserved_180[13]; /* TODO */
    u16 reserved_1b4; /* TODO */
    u8 prim_rgb[3];
    u8 env_rgb[3];
    u8 alpha_1bc;
    u8 fx_active_1bd;
    u16 reserved_1be; /* TODO */
    u32 reserved_1c0[2]; /* TODO */
    SwarmListHeader *owner_list;
} RenderDlPart03Entity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart03Entity, flags) == 0x4CU, "RenderDlPart03Entity flags mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, mtx_slots) == 0x50U, "RenderDlPart03Entity mtx_slots mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, type_desc) == 0x100U, "RenderDlPart03Entity type_desc mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, tex_desc_104) == 0x104U, "RenderDlPart03Entity tex_desc_104 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, attached_110) == 0x110U, "RenderDlPart03Entity attached_110 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, ref_count_118) == 0x118U, "RenderDlPart03Entity ref_count_118 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, anim_node_120) == 0x120U, "RenderDlPart03Entity anim_node_120 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, age_124) == 0x124U, "RenderDlPart03Entity age_124 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, frame_pos_128) == 0x128U, "RenderDlPart03Entity frame_pos_128 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, max_life_130) == 0x130U, "RenderDlPart03Entity max_life_130 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, frame_idx_132) == 0x132U, "RenderDlPart03Entity frame_idx_132 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, cached_frame_133) == 0x133U,
              "RenderDlPart03Entity cached_frame_133 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, alpha_f_17c) == 0x17CU, "RenderDlPart03Entity alpha_f_17c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, prim_rgb) == 0x1B6U, "RenderDlPart03Entity prim_rgb mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, env_rgb) == 0x1B9U, "RenderDlPart03Entity env_rgb mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, alpha_1bc) == 0x1BCU, "RenderDlPart03Entity alpha_1bc mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, fx_active_1bd) == 0x1BDU, "RenderDlPart03Entity fx_active_1bd mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Entity, owner_list) == 0x1C8U, "RenderDlPart03Entity owner_list mismatch");
#endif

/* Display-list entity pool containing free and active intrusive lists. */
typedef struct RenderDlPart03Pool {
    u8 reserved_00[0x7800]; /* TODO */
    SwarmListHeader free_list;
    SwarmListHeader active_list;
} RenderDlPart03Pool;

STATIC_ASSERT(offsetof(RenderDlPart03Pool, free_list) == 0x7800U, "RenderDlPart03Pool free_list mismatch");
STATIC_ASSERT(offsetof(RenderDlPart03Pool, active_list) == 0x7814U, "RenderDlPart03Pool active_list mismatch");

#endif /* RENDER_DISPLAY_LIST_PART03_H */
