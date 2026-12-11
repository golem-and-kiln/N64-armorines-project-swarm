#ifndef RENDER_DISPLAY_LIST_PART04_H
#define RENDER_DISPLAY_LIST_PART04_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_DL_PART04_BUCKET_COUNT            3
#define RENDER_DL_PART04_TWO_PI                  6.2831854820251465f
#define RENDER_DL_PART04_OSC_AMP_SCALE           0.41887906193733215f
#define RENDER_DL_PART04_DIST_CULL_SQ            262144.0f
#define RENDER_DL_PART04_SCALE_SPRITE            0.09765625f
#define RENDER_DL_PART04_SCALE_MODEL             2.857142925262451f
#define RENDER_DL_PART04_AIM_STEP_RATE           0.06666667014360428f
#define RENDER_DL_PART04_ALPHA_MAX               255.0f
#define RENDER_DL_PART04_NEG_ONE                 (-1.0f)
#define RENDER_DL_PART04_POS_ONE                 1.0f

#define RENDER_DL_PART04_SOURCE_ACTOR            1U
#define RENDER_DL_PART04_SOURCE_ENTITY           2U
#define RENDER_DL_PART04_SOURCE_ACTOR_MAX        3U
#define RENDER_DL_PART04_ACTOR_KIND_PLAYER       1

#define RENDER_DL_PART04_ID_BOUNCE_MARKER        0x000CU
#define RENDER_DL_PART04_ID_PLAYER_LINK          0x000EU
#define RENDER_DL_PART04_ID_HIT_ATTACH_A         0x00A0
#define RENDER_DL_PART04_ID_HIT_ATTACH_B         0x0190
#define RENDER_DL_PART04_ID_HIT_ATTACH_C         0x0191

#define RENDER_DL_PART04_FREEZE_ACTIVE           1U
#define RENDER_DL_PART04_FREEZE_MASK_NORMAL      1U
#define RENDER_DL_PART04_FREEZE_MASK_FROZEN      2U

#define RENDER_DL_PART04_ENTRY_FLAG_RAND_FRAME   0x00000002U
#define RENDER_DL_PART04_ENTRY_FLAG_ADD_ROT_VEL  0x00000020U
#define RENDER_DL_PART04_ENTRY_FLAG_DEDUP_OWNER  0x00000080U
#define RENDER_DL_PART04_ENTRY_FLAG_HIT_FLAG_A   0x00000800U
#define RENDER_DL_PART04_ENTRY_FLAG_HEAD_INSERT  0x00002000U
#define RENDER_DL_PART04_ENTRY_FLAG_ATTACH_SRC   0x00008000U
#define RENDER_DL_PART04_ENTRY_FLAG_AIM_OWNER    0x00040000U
#define RENDER_DL_PART04_ENTRY_FLAG_LOS_ALPHA    0x00080000U
#define RENDER_DL_PART04_ENTRY_FLAG_NEAR_ONLY    0x00200000U
#define RENDER_DL_PART04_ENTRY_FLAG_FAR_ONLY     0x00400000U
#define RENDER_DL_PART04_ENTRY_FLAG_IDENTITY_MTX 0x01000000U
#define RENDER_DL_PART04_ENTRY_FLAG_SPLIT_REQ    0x02000000U
#define RENDER_DL_PART04_ENTRY_FLAG_NON_SPLIT    0x04000000U
#define RENDER_DL_PART04_ENTRY_FLAG_HIT_FLAG_B   0x40000000U

#define RENDER_DL_PART04_TYPE_FLAG_HEIGHT_SHIFT  0x00000008U

#define RENDER_DL_PART04_ENTITY_FLAG_ALT_SWAP    0x00000002U
#define RENDER_DL_PART04_ENTITY_FLAG_POOL_ALLOC  0x00000100U
#define RENDER_DL_PART04_ENTITY_FLAG_ATTACH_BONE 0x00010000U
#define RENDER_DL_PART04_ENTITY_FLAG_RENDERED    0x00100000U
#define RENDER_DL_PART04_ENTITY_FLAG_NO_SOUND    0x00200000U
#define RENDER_DL_PART04_ENTITY_FLAG_ATTACH_MTX  0x00400000U
#define RENDER_DL_PART04_ENTITY_FLAG_ACTIVE_LIST 0x01000000U
#define RENDER_DL_PART04_ENTITY_FLAG_REVERSE_FN  0x04000000U
#define RENDER_DL_PART04_ENTITY_FLAG_PRESERVE    0xFFFF19FFU

#define RENDER_DL_PART04_HIT_FLAG_A              0x00800000U
#define RENDER_DL_PART04_HIT_FLAG_B              0x01000000U

#define RENDER_DL_PART04_ACTOR_FLAG_OWNER_MTX    0x00300000U
#define RENDER_DL_PART04_SUB_SKIP_ACTIVE_LIST    3
#define RENDER_DL_PART04_CHANCE_ALWAYS           100

typedef enum RenderDlPart04AnimMode {
    RENDER_DL_PART04_MODE_NEG8         = -8,
    RENDER_DL_PART04_MODE_NEG7         = -7,
    RENDER_DL_PART04_MODE_NEG6         = -6,
    RENDER_DL_PART04_MODE_NEG5         = -5,
    RENDER_DL_PART04_MODE_NEG4         = -4,
    RENDER_DL_PART04_MODE_NEG3         = -3,
    RENDER_DL_PART04_MODE_NEG2         = -2,
    RENDER_DL_PART04_MODE_CFG_FIXED_A  = 0,
    RENDER_DL_PART04_MODE_CFG_FIXED_B  = 1,
    RENDER_DL_PART04_MODE_CFG_CLAMP    = 2,
    RENDER_DL_PART04_MODE_CFG_NONNEG   = 3,
    RENDER_DL_PART04_MODE_CFG_PASSTHRU = 4,
    RENDER_DL_PART04_MODE_CFG_FIXED_C  = 5,
    RENDER_DL_PART04_MODE_CFG_FIXED_D  = 6
} RenderDlPart04AnimMode;

/* 32-bit word view over byte-array or scalar globals. */
typedef struct RenderDlPart04WordSlot {
    u32 value;
} RenderDlPart04WordSlot;

STATIC_ASSERT(sizeof(RenderDlPart04WordSlot) == 0x04U, "RenderDlPart04WordSlot size mismatch");

/* 8-bit byte view over byte-array or scalar globals. */
typedef struct RenderDlPart04ByteSlot {
    u8 value;
} RenderDlPart04ByteSlot;

STATIC_ASSERT(sizeof(RenderDlPart04ByteSlot) == 0x01U, "RenderDlPart04ByteSlot size mismatch");

/* Packed base + random range halfwords passed to ActorFx_Update_0064. */
typedef struct RenderDlPart04RangePair {
    u16 base;
    u16 rand_span;
} RenderDlPart04RangePair;

STATIC_ASSERT(sizeof(RenderDlPart04RangePair) == 0x04U, "RenderDlPart04RangePair size mismatch");

/* Three-axis base + random range configuration. */
typedef struct RenderDlPart04RangeVec3 {
    RenderDlPart04RangePair x;
    RenderDlPart04RangePair y;
    RenderDlPart04RangePair z;
} RenderDlPart04RangeVec3;

STATIC_ASSERT(sizeof(RenderDlPart04RangeVec3) == 0x0CU, "RenderDlPart04RangeVec3 size mismatch");

/* Six-channel base + random range configuration (initial + rate pairs). */
typedef struct RenderDlPart04RangeDualVec3 {
    RenderDlPart04RangePair pairs[6];
} RenderDlPart04RangeDualVec3;

STATIC_ASSERT(sizeof(RenderDlPart04RangeDualVec3) == 0x18U, "RenderDlPart04RangeDualVec3 size mismatch");

/* Velocity speed and hit-behavior range table referenced at effect_entry+0x30. */
typedef struct RenderDlPart04VelCfg {
    RenderDlPart04RangePair hit_val;
    RenderDlPart04RangePair speed;
    u16 fx_id_08;
    u16 fx_id_0a;
    u16 fx_id_0c;
    u16 fx_id_0e;
} RenderDlPart04VelCfg;

STATIC_ASSERT(sizeof(RenderDlPart04VelCfg) == 0x10U, "RenderDlPart04VelCfg size mismatch");

/* Base RGB colors and HSV randomization ranges referenced at effect_entry+0x34. */
typedef struct RenderDlPart04ColorCfg {
    u8 base_prim_rgb[3];
    u8 base_env_rgb[3];
    u8 reserved_06[6]; /* TODO */
    s8 hue_rand_0c;
    s8 sat_rand_0d;
    s8 val_rand_0e;
    u8 reserved_0f; /* TODO */
} RenderDlPart04ColorCfg;

STATIC_ASSERT(sizeof(RenderDlPart04ColorCfg) == 0x10U, "RenderDlPart04ColorCfg size mismatch");

/* Lifetime, spawn count, bucket, and mode sub-configuration at effect_entry+0x38. */
typedef struct RenderDlPart04SubCfg {
    s16 life_base_00;
    s16 life_rand_02;
    s8 spawn_chance_04;
    s8 skip_active_05;
    s8 count_base_06;
    s8 count_rand_07;
    s8 bucket_08;
    u8 reserved_09[2]; /* TODO */
    s8 frame_rate_0b;
    u8 reserved_0c; /* TODO */
    s8 init_age_0d;
    s8 mode_0e;
    u8 scene_cmd_0f;
} RenderDlPart04SubCfg;

STATIC_ASSERT(sizeof(RenderDlPart04SubCfg) == 0x10U, "RenderDlPart04SubCfg size mismatch");

/* 0x3C-byte effect spawn descriptor entry in the pool's offset table (index 2). */
typedef struct RenderDlPart04EffectEntry {
    u32 flags;
    s16 tex_id_04;
    s8 fx_id_06;
    s8 light_flag_07;
    s8 anim_type_08;
    s8 hit_flag_a_09;
    u8 hit_flag_b_0a;
    s8 hit_flag_c_0b;
    s16 sound_id_0c;
    u16 reserved_0e; /* TODO */
    u8 freeze_mask_10;
    u8 reserved_11[3]; /* TODO */
    u32 reserved_14[2]; /* TODO */
    const RenderDlPart04RangeVec3 *offset_cfg_1c;
    const RenderDlPart04RangeDualVec3 *ang_cfg_20;
    const RenderDlPart04RangeDualVec3 *scale_cfg_24;
    const RenderDlPart04RangeVec3 *dir_cfg_28;
    const RenderDlPart04RangeDualVec3 *osc_cfg_2c;
    const RenderDlPart04VelCfg *vel_cfg_30;
    const RenderDlPart04ColorCfg *color_cfg_34;
    const RenderDlPart04SubCfg *sub_cfg_38;
} RenderDlPart04EffectEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderDlPart04EffectEntry) == 0x3CU, "RenderDlPart04EffectEntry size mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04EffectEntry, freeze_mask_10) == 0x10U,
              "RenderDlPart04EffectEntry freeze_mask_10 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04EffectEntry, sub_cfg_38) == 0x38U,
              "RenderDlPart04EffectEntry sub_cfg_38 mismatch");
#endif

/* Lookup table sub-block returned by SwarmOffsetTable_GetEntry(table, 1). */
typedef struct RenderDlPart04KeyLookup {
    u32 reserved_00; /* TODO */
    s32 count;
    u32 keys[1];
} RenderDlPart04KeyLookup;

STATIC_ASSERT(offsetof(RenderDlPart04KeyLookup, count) == 0x04U, "RenderDlPart04KeyLookup count mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04KeyLookup, keys) == 0x08U, "RenderDlPart04KeyLookup keys mismatch");

/* Effect descriptor table sub-block returned by SwarmOffsetTable_GetEntry(table, 2). */
typedef struct RenderDlPart04EffectArray {
    u32 reserved_00[2]; /* TODO */
    RenderDlPart04EffectEntry entries[1];
} RenderDlPart04EffectArray;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart04EffectArray, entries) == 0x08U, "RenderDlPart04EffectArray entries mismatch");
#endif

/* N64 RSP 16.16 fixed-point matrix buffer (0x40 bytes). */
typedef struct RenderDlPart04FixedMtx {
    u32 words[16];
} RenderDlPart04FixedMtx;

STATIC_ASSERT(sizeof(RenderDlPart04FixedMtx) == 0x40U, "RenderDlPart04FixedMtx size mismatch");

/* Texture ROM descriptor at entity+0x104. */
typedef struct RenderDlPart04TexDesc {
    u32 word0;
    s32 size;
} RenderDlPart04TexDesc;

STATIC_ASSERT(sizeof(RenderDlPart04TexDesc) == 0x08U, "RenderDlPart04TexDesc size mismatch");

/* Camera frame timing state stored in kCameraTable_0008. */
typedef struct RenderDlPart04CameraTick {
    u32 reserved_00; /* TODO */
    f32 delta_time;
} RenderDlPart04CameraTick;

STATIC_ASSERT(offsetof(RenderDlPart04CameraTick, delta_time) == 0x04U,
              "RenderDlPart04CameraTick delta_time mismatch");

/* World camera context referenced by gWorldState_0089. */
typedef struct RenderDlPart04Camera {
    u8 reserved_00[0x210]; /* TODO */
    Matrix4f view_mtx;
} RenderDlPart04Camera;

STATIC_ASSERT(offsetof(RenderDlPart04Camera, view_mtx) == 0x210U, "RenderDlPart04Camera view_mtx mismatch");

/* Static actor descriptor referenced at actor+0x14. */
typedef struct RenderDlPart04ActorDesc {
    s32 kind;
} RenderDlPart04ActorDesc;

STATIC_ASSERT(offsetof(RenderDlPart04ActorDesc, kind) == 0x00U, "RenderDlPart04ActorDesc kind mismatch");

/* Actor / owner record referenced by spawn params, hit state, and gAnimState_0048. */
typedef struct RenderDlPart04Actor {
    u8 kind_00;
    u8 reserved_01[3]; /* TODO */
    Vec3f pos;
    void *surface;
    const RenderDlPart04ActorDesc *desc;
    u8 reserved_18[0x68]; /* TODO */
    void *sub_80;
    u8 reserved_84[0x20]; /* TODO */
    RenderDlPart04FixedMtx *bone_mtx_table;
    u8 reserved_a8[0x38]; /* TODO */
    u32 status_flags;
    u8 reserved_e4[0x6C]; /* TODO */
    Matrix4f mtx_owner_150;
} RenderDlPart04Actor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart04Actor, pos) == 0x04U, "RenderDlPart04Actor pos mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Actor, desc) == 0x14U, "RenderDlPart04Actor desc mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Actor, sub_80) == 0x80U, "RenderDlPart04Actor sub_80 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Actor, bone_mtx_table) == 0xA4U,
              "RenderDlPart04Actor bone_mtx_table mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Actor, status_flags) == 0xE0U,
              "RenderDlPart04Actor status_flags mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Actor, mtx_owner_150) == 0x150U,
              "RenderDlPart04Actor mtx_owner_150 mismatch");
#endif

/* Pointer slot wrapper for reading an actor pointer from gAnimState_0048. */
typedef struct RenderDlPart04ActorSlot {
    RenderDlPart04Actor *actor;
} RenderDlPart04ActorSlot;

/* Collision/hit state overlaid on gRenderState_0085. */
typedef struct RenderDlPart04HitState {
    RenderDlPart04Actor *primary_actor;
    u32 reserved_04; /* TODO */
    Vec3f primary_pos;
    s32 hit_bone_idx;
} RenderDlPart04HitState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart04HitState, primary_pos) == 0x08U, "RenderDlPart04HitState primary_pos mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04HitState, hit_bone_idx) == 0x14U,
              "RenderDlPart04HitState hit_bone_idx mismatch");
#endif

/* Shared model/effect type descriptor referenced at source_entity+0x100. */
typedef struct RenderDlPart04ObjectType {
    u32 flags;
    u32 reserved_04[4]; /* TODO */
    s32 model_ctx;
} RenderDlPart04ObjectType;

STATIC_ASSERT(offsetof(RenderDlPart04ObjectType, model_ctx) == 0x14U,
              "RenderDlPart04ObjectType model_ctx mismatch");

/* Initial 0x40-byte entity header. */
typedef struct RenderDlPart04Header {
    u8 kind_00;
    u8 reserved_01; /* TODO */
    u16 instance_id;
    Vec3f pos;
    void *surface;
    u32 reserved_14; /* TODO */
    Vec3f rot;
    Vec3f vel_24;
    u32 reserved_30[3]; /* TODO */
    u32 reserved_3c; /* TODO */
} RenderDlPart04Header;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderDlPart04Header) == 0x40U, "RenderDlPart04Header size mismatch");
#endif

/* 0x1C-byte hit/impact behavior block copied from gRenderState_0082 into entity+0x198. */
typedef struct RenderDlPart04HitConfig {
    u32 flags;
    u8 flag_19c;
    u8 flag_19d;
    u8 flag_19e;
    u8 reserved_19f; /* TODO */
    f32 val_1a0;
    f32 val_1a4;
    f32 val_1a8;
    f32 val_1ac;
    f32 val_1b0;
} RenderDlPart04HitConfig;

STATIC_ASSERT(sizeof(RenderDlPart04HitConfig) == 0x1CU, "RenderDlPart04HitConfig size mismatch");

/* Display-list particle/effect entity record. */
typedef struct RenderDlPart04Entity {
    RenderDlPart04Header header;
    Vec3f attach_offset_40;
    u32 flags;
    RenderDlPart04FixedMtx mtx_slots[2];
    u32 reserved_d0[12]; /* TODO */
    const RenderDlPart04EffectEntry *entry_100;
    RenderDlPart04TexDesc tex_desc_104;
    void *owner_10c;
    void *attached_110;
    RenderDlPart04Actor *parent_114;
    s32 *ref_count_118;
    void *attach_actor_11c;
    void *anim_node_120;
    f32 age_124;
    f32 frame_pos_128;
    f32 frame_rate_12c;
    s16 max_life_130;
    s8 frame_idx_132;
    s8 cached_frame_133;
    f32 scale_x_134;
    f32 scale_y_138;
    f32 scale_factor_13c;
    f32 scale_rate_x_140;
    f32 scale_rate_y_144;
    f32 scale_rate_z_148;
    Vec3f prev_pos_14c;
    Vec3f dir_158;
    Vec3f orient_164;
    Vec3f ang_vel_170;
    f32 alpha_f_17c;
    f32 osc_phase_x_180;
    f32 osc_phase_y_184;
    f32 osc_amp_x_188;
    f32 osc_amp_y_18c;
    f32 osc_amp_base_x_190;
    f32 osc_amp_base_y_194;
    RenderDlPart04HitConfig hit_cfg_198;
    s8 anim_mode_1b4;
    u8 bone_index_1b5;
    u8 prim_rgb[3];
    u8 env_rgb[3];
    u8 alpha_1bc;
    u8 fx_active_1bd;
    u8 reserved_1be[6]; /* TODO */
    f32 fx_scale_1c4;
    SwarmListHeader *owner_list_1c8;
    u32 reserved_1cc; /* TODO */
    struct RenderDlPart04Entity *bucket_next_1d0;
    struct RenderDlPart04Entity *active_prev_1d4;
    struct RenderDlPart04Entity *active_next_1d8;
} RenderDlPart04Entity;

/* Source entity view when p2 has kind_00 == 2 (reuses entity layout with typed type_desc_100). */
typedef struct RenderDlPart04SourceEntity {
    RenderDlPart04Header header;
    Vec3f attach_offset_40;
    u32 flags;
    RenderDlPart04FixedMtx mtx_slots[2];
    u32 reserved_d0[12]; /* TODO */
    const RenderDlPart04ObjectType *type_desc_100;
    u32 reserved_104[13]; /* TODO */
    f32 scale_y_138;
    f32 scale_factor_13c;
} RenderDlPart04SourceEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart04Entity, attach_offset_40) == 0x40U,
              "RenderDlPart04Entity attach_offset_40 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, flags) == 0x4CU, "RenderDlPart04Entity flags mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, mtx_slots) == 0x50U, "RenderDlPart04Entity mtx_slots mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, entry_100) == 0x100U, "RenderDlPart04Entity entry_100 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, tex_desc_104) == 0x104U, "RenderDlPart04Entity tex_desc_104 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, owner_10c) == 0x10CU, "RenderDlPart04Entity owner_10c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, attached_110) == 0x110U, "RenderDlPart04Entity attached_110 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, parent_114) == 0x114U, "RenderDlPart04Entity parent_114 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, ref_count_118) == 0x118U, "RenderDlPart04Entity ref_count_118 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, attach_actor_11c) == 0x11CU,
              "RenderDlPart04Entity attach_actor_11c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, anim_node_120) == 0x120U, "RenderDlPart04Entity anim_node_120 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, age_124) == 0x124U, "RenderDlPart04Entity age_124 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, frame_pos_128) == 0x128U, "RenderDlPart04Entity frame_pos_128 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, frame_rate_12c) == 0x12CU,
              "RenderDlPart04Entity frame_rate_12c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, max_life_130) == 0x130U, "RenderDlPart04Entity max_life_130 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, scale_x_134) == 0x134U, "RenderDlPart04Entity scale_x_134 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, prev_pos_14c) == 0x14CU, "RenderDlPart04Entity prev_pos_14c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, dir_158) == 0x158U, "RenderDlPart04Entity dir_158 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, orient_164) == 0x164U, "RenderDlPart04Entity orient_164 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, ang_vel_170) == 0x170U, "RenderDlPart04Entity ang_vel_170 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, alpha_f_17c) == 0x17CU, "RenderDlPart04Entity alpha_f_17c mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, osc_phase_x_180) == 0x180U,
              "RenderDlPart04Entity osc_phase_x_180 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, hit_cfg_198) == 0x198U, "RenderDlPart04Entity hit_cfg_198 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, anim_mode_1b4) == 0x1B4U, "RenderDlPart04Entity anim_mode_1b4 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, bone_index_1b5) == 0x1B5U,
              "RenderDlPart04Entity bone_index_1b5 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, prim_rgb) == 0x1B6U, "RenderDlPart04Entity prim_rgb mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, env_rgb) == 0x1B9U, "RenderDlPart04Entity env_rgb mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, alpha_1bc) == 0x1BCU, "RenderDlPart04Entity alpha_1bc mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, fx_active_1bd) == 0x1BDU, "RenderDlPart04Entity fx_active_1bd mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, fx_scale_1c4) == 0x1C4U, "RenderDlPart04Entity fx_scale_1c4 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, owner_list_1c8) == 0x1C8U,
              "RenderDlPart04Entity owner_list_1c8 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, bucket_next_1d0) == 0x1D0U,
              "RenderDlPart04Entity bucket_next_1d0 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, active_prev_1d4) == 0x1D4U,
              "RenderDlPart04Entity active_prev_1d4 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Entity, active_next_1d8) == 0x1D8U,
              "RenderDlPart04Entity active_next_1d8 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04SourceEntity, type_desc_100) == 0x100U,
              "RenderDlPart04SourceEntity type_desc_100 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04SourceEntity, scale_y_138) == 0x138U,
              "RenderDlPart04SourceEntity scale_y_138 mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04SourceEntity, scale_factor_13c) == 0x13CU,
              "RenderDlPart04SourceEntity scale_factor_13c mismatch");
#endif

/* Display-list particle/effect pool containing free, active, and bucketed lists. */
typedef struct RenderDlPart04Pool {
    u8 reserved_00[0x7800]; /* TODO */
    SwarmListHeader free_list;
    SwarmListHeader active_list;
    SwarmListHeader bucket_lists[RENDER_DL_PART04_BUCKET_COUNT];
    SwarmOffsetTable *effect_table_7864;
} RenderDlPart04Pool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPart04Pool, free_list) == 0x7800U, "RenderDlPart04Pool free_list mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Pool, active_list) == 0x7814U, "RenderDlPart04Pool active_list mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Pool, bucket_lists) == 0x7828U, "RenderDlPart04Pool bucket_lists mismatch");
STATIC_ASSERT(offsetof(RenderDlPart04Pool, effect_table_7864) == 0x7864U,
              "RenderDlPart04Pool effect_table_7864 mismatch");
#endif

#endif /* RENDER_DISPLAY_LIST_PART04_H */
