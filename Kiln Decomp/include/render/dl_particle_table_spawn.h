#ifndef RENDER_DL_PARTICLE_TABLE_SPAWN_H
#define RENDER_DL_PARTICLE_TABLE_SPAWN_H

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

/* 8-bit byte view over byte-array or scalar globals. */
typedef struct DlParticleTableSpawnByteSlot {
    u8 value;
} DlParticleTableSpawnByteSlot;

STATIC_ASSERT(sizeof(DlParticleTableSpawnByteSlot) == 0x01U, "DlParticleTableSpawnByteSlot size mismatch");

/* Packed base + random range halfwords passed to ActorFx_Update_0064. */
typedef struct DlParticleTableSpawnRangePair {
    u16 base;
    u16 rand_span;
} DlParticleTableSpawnRangePair;

STATIC_ASSERT(sizeof(DlParticleTableSpawnRangePair) == 0x04U, "DlParticleTableSpawnRangePair size mismatch");

/* Three-axis base + random range configuration. */
typedef struct DlParticleTableSpawnRangeVec3 {
    DlParticleTableSpawnRangePair x;
    DlParticleTableSpawnRangePair y;
    DlParticleTableSpawnRangePair z;
} DlParticleTableSpawnRangeVec3;

STATIC_ASSERT(sizeof(DlParticleTableSpawnRangeVec3) == 0x0CU, "DlParticleTableSpawnRangeVec3 size mismatch");

/* Six-channel base + random range configuration (initial + rate pairs). */
typedef struct DlParticleTableSpawnRangeDualVec3 {
    DlParticleTableSpawnRangePair pairs[6];
} DlParticleTableSpawnRangeDualVec3;

STATIC_ASSERT(sizeof(DlParticleTableSpawnRangeDualVec3) == 0x18U, "DlParticleTableSpawnRangeDualVec3 size mismatch");

/* Velocity speed and hit-behavior range table referenced at effect_entry+0x30. */
typedef struct DlParticleTableSpawnVelCfg {
    DlParticleTableSpawnRangePair hit_val;
    DlParticleTableSpawnRangePair speed;
    u16 fx_id_08;
    u16 fx_id_0a;
    u16 fx_id_0c;
    u16 fx_id_0e;
} DlParticleTableSpawnVelCfg;

STATIC_ASSERT(sizeof(DlParticleTableSpawnVelCfg) == 0x10U, "DlParticleTableSpawnVelCfg size mismatch");

/* Base RGB colors and HSV randomization ranges referenced at effect_entry+0x34. */
typedef struct DlParticleTableSpawnColorCfg {
    u8 base_prim_rgb[3];
    u8 base_env_rgb[3];
    u8 pad_06[6]; /* 0x06: unreferenced padding */
    s8 hue_rand_0c;
    s8 sat_rand_0d;
    s8 val_rand_0e;
    u8 pad_0f; /* 0x0F: unreferenced padding */
} DlParticleTableSpawnColorCfg;

STATIC_ASSERT(sizeof(DlParticleTableSpawnColorCfg) == 0x10U, "DlParticleTableSpawnColorCfg size mismatch");

/* Lifetime, spawn count, bucket, and mode sub-configuration at effect_entry+0x38. */
typedef struct DlParticleTableSpawnSubCfg {
    s16 life_base_00;
    s16 life_rand_02;
    s8 spawn_chance_04;
    s8 skip_active_05;
    s8 count_base_06;
    s8 count_rand_07;
    s8 bucket_08;
    u8 pad_09[2]; /* 0x09: unreferenced padding */
    s8 frame_rate_0b;
    u8 pad_0c; /* 0x0C: unreferenced padding */
    s8 init_age_0d;
    s8 mode_0e;
    u8 scene_cmd_0f;
} DlParticleTableSpawnSubCfg;

STATIC_ASSERT(sizeof(DlParticleTableSpawnSubCfg) == 0x10U, "DlParticleTableSpawnSubCfg size mismatch");

/* 0x3C-byte effect spawn descriptor entry in the pool's offset table (index 2). */
typedef struct DlParticleTableSpawnEffectEntry {
    u32 flags;
    s16 tex_id_04;
    s8 fx_id_06;
    s8 light_flag_07;
    s8 anim_type_08;
    s8 hit_flag_a_09;
    u8 hit_flag_b_0a;
    s8 hit_flag_c_0b;
    s16 sound_id_0c;
    u16 pad_0e; /* 0x0E: unreferenced padding */
    u8 freeze_mask_10;
    u8 pad_11[3]; /* 0x11: unreferenced padding */
    u32 pad_14[2]; /* 0x14: unreferenced padding */
    const DlParticleTableSpawnRangeVec3 *offset_cfg_1c;
    const DlParticleTableSpawnRangeDualVec3 *ang_cfg_20;
    const DlParticleTableSpawnRangeDualVec3 *scale_cfg_24;
    const DlParticleTableSpawnRangeVec3 *dir_cfg_28;
    const DlParticleTableSpawnRangeDualVec3 *osc_cfg_2c;
    const DlParticleTableSpawnVelCfg *vel_cfg_30;
    const DlParticleTableSpawnColorCfg *color_cfg_34;
    const DlParticleTableSpawnSubCfg *sub_cfg_38;
} DlParticleTableSpawnEffectEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(DlParticleTableSpawnEffectEntry) == 0x3CU, "DlParticleTableSpawnEffectEntry size mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEffectEntry, freeze_mask_10) == 0x10U,
              "DlParticleTableSpawnEffectEntry freeze_mask_10 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEffectEntry, sub_cfg_38) == 0x38U,
              "DlParticleTableSpawnEffectEntry sub_cfg_38 mismatch");
#endif

/* Lookup table sub-block returned by SwarmOffsetTable_GetEntry(table, 1). */
typedef struct DlParticleTableSpawnKeyLookup {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 count;
    u32 keys[1];
} DlParticleTableSpawnKeyLookup;

STATIC_ASSERT(offsetof(DlParticleTableSpawnKeyLookup, count) == 0x04U, "DlParticleTableSpawnKeyLookup count mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnKeyLookup, keys) == 0x08U, "DlParticleTableSpawnKeyLookup keys mismatch");

/* Effect descriptor table sub-block returned by SwarmOffsetTable_GetEntry(table, 2). */
typedef struct DlParticleTableSpawnEffectArray {
    u32 pad_00[2]; /* 0x00: unreferenced padding */
    DlParticleTableSpawnEffectEntry entries[1];
} DlParticleTableSpawnEffectArray;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlParticleTableSpawnEffectArray, entries) == 0x08U, "DlParticleTableSpawnEffectArray entries mismatch");
#endif

/* Texture ROM descriptor at entity+0x104. */
typedef struct DlParticleTableSpawnTexDesc {
    u32 word0;
    s32 size;
} DlParticleTableSpawnTexDesc;

STATIC_ASSERT(sizeof(DlParticleTableSpawnTexDesc) == 0x08U, "DlParticleTableSpawnTexDesc size mismatch");

/* World camera context referenced by gWorldState_0089. */
typedef struct DlParticleTableSpawnCamera {
    u8 pad_00[0x210]; /* 0x00: unreferenced padding */
    Matrix4f view_mtx;
} DlParticleTableSpawnCamera;

STATIC_ASSERT(offsetof(DlParticleTableSpawnCamera, view_mtx) == 0x210U, "DlParticleTableSpawnCamera view_mtx mismatch");

/* Actor / owner record referenced by spawn params, hit state, and gAnimState_0048. */
typedef struct DlParticleTableSpawnActor {
    u8 kind_00;
    u8 pad_01[3]; /* 0x01: unreferenced padding */
    Vec3f pos;
    void *surface;
    const SwarmActorKindDesc *desc;
    u8 pad_18[0x68]; /* 0x18: unreferenced padding */
    void *sub_80;
    u8 pad_84[0x20]; /* 0x84: unreferenced padding */
    SwarmFixedMtxWords *bone_mtx_table;
    u8 pad_a8[0x38]; /* 0xA8: unreferenced padding */
    u32 status_flags;
    u8 pad_e4[0x6C]; /* 0xE4: unreferenced padding */
    Matrix4f mtx_owner_150;
} DlParticleTableSpawnActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlParticleTableSpawnActor, pos) == 0x04U, "DlParticleTableSpawnActor pos mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnActor, desc) == 0x14U, "DlParticleTableSpawnActor desc mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnActor, sub_80) == 0x80U, "DlParticleTableSpawnActor sub_80 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnActor, bone_mtx_table) == 0xA4U,
              "DlParticleTableSpawnActor bone_mtx_table mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnActor, status_flags) == 0xE0U,
              "DlParticleTableSpawnActor status_flags mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnActor, mtx_owner_150) == 0x150U,
              "DlParticleTableSpawnActor mtx_owner_150 mismatch");
#endif

/* Pointer slot wrapper for reading an actor pointer from gAnimState_0048. */
typedef struct DlParticleTableSpawnActorSlot {
    DlParticleTableSpawnActor *actor;
} DlParticleTableSpawnActorSlot;

/* Collision/hit state overlaid on gRenderState_0085. */
typedef struct DlParticleTableSpawnHitState {
    DlParticleTableSpawnActor *primary_actor;
    u32 pad_04; /* 0x04: unreferenced padding */
    Vec3f primary_pos;
    s32 hit_bone_idx;
} DlParticleTableSpawnHitState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlParticleTableSpawnHitState, primary_pos) == 0x08U, "DlParticleTableSpawnHitState primary_pos mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnHitState, hit_bone_idx) == 0x14U,
              "DlParticleTableSpawnHitState hit_bone_idx mismatch");
#endif

/* Shared model/effect type descriptor referenced at source_entity+0x100. */
typedef struct DlParticleTableSpawnObjectType {
    u32 flags;
    u32 pad_04[4]; /* 0x04: unreferenced padding */
    s32 model_ctx;
} DlParticleTableSpawnObjectType;

STATIC_ASSERT(offsetof(DlParticleTableSpawnObjectType, model_ctx) == 0x14U,
              "DlParticleTableSpawnObjectType model_ctx mismatch");

/* Initial 0x40-byte entity header. */
typedef struct DlParticleTableSpawnHeader {
    u8 kind_00;
    u8 pad_01; /* 0x01: unreferenced padding */
    u16 instance_id;
    Vec3f pos;
    void *surface;
    u32 pad_14; /* 0x14: unreferenced padding */
    Vec3f rot;
    Vec3f vel_24;
    u32 pad_30[3]; /* 0x30: unreferenced padding */
    u32 state_3c; /* 0x3C: particle header state word cleared on spawn */
} DlParticleTableSpawnHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(DlParticleTableSpawnHeader) == 0x40U, "DlParticleTableSpawnHeader size mismatch");
#endif

/* 0x1C-byte hit/impact behavior block copied from gRenderState_0082 into entity+0x198. */
typedef struct DlParticleTableSpawnHitConfig {
    u32 flags;
    u8 hit_flag_a; /* 0x19C: hit behavior flag A copied from effect_entry->hit_flag_a_09 */
    u8 hit_flag_b; /* 0x19D: hit behavior flag B copied from effect_entry->hit_flag_b_0a */
    u8 hit_flag_c; /* 0x19E: hit behavior flag C copied from effect_entry->hit_flag_c_0b */
    u8 pad_19f; /* 0x19F: unreferenced padding */
    f32 val_1a0;
    f32 val_1a4;
    f32 val_1a8;
    f32 val_1ac;
    f32 val_1b0;
} DlParticleTableSpawnHitConfig;

STATIC_ASSERT(sizeof(DlParticleTableSpawnHitConfig) == 0x1CU, "DlParticleTableSpawnHitConfig size mismatch");

/* Display-list particle/effect entity record. */
typedef struct DlParticleTableSpawnEntity {
    DlParticleTableSpawnHeader header;
    Vec3f attach_offset_40;
    u32 flags;
    SwarmFixedMtxWords mtx_slots[2];
    u32 pad_d0[12]; /* 0xD0: unreferenced padding */
    const DlParticleTableSpawnEffectEntry *entry_100;
    DlParticleTableSpawnTexDesc tex_desc_104;
    void *owner_10c;
    void *attached_110;
    DlParticleTableSpawnActor *parent_114;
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
    DlParticleTableSpawnHitConfig hit_cfg_198;
    s8 anim_mode_1b4;
    u8 bone_index_1b5;
    u8 prim_rgb[3];
    u8 env_rgb[3];
    u8 alpha_1bc;
    u8 fx_active_1bd;
    u8 pad_1be[6]; /* 0x1BE: unreferenced padding */
    f32 fx_scale_1c4;
    SwarmListHeader *owner_list_1c8;
    u32 pad_1cc; /* 0x1CC: unreferenced padding */
    struct DlParticleTableSpawnEntity *bucket_next_1d0;
    struct DlParticleTableSpawnEntity *active_prev_1d4;
    struct DlParticleTableSpawnEntity *active_next_1d8;
} DlParticleTableSpawnEntity;

/* Source entity view when p2 has kind_00 == 2 (reuses entity layout with typed type_desc_100). */
typedef struct DlParticleTableSpawnSourceEntity {
    DlParticleTableSpawnHeader header;
    Vec3f attach_offset_40;
    u32 flags;
    SwarmFixedMtxWords mtx_slots[2];
    u32 pad_d0[12]; /* 0xD0: unreferenced padding */
    const DlParticleTableSpawnObjectType *type_desc_100;
    u32 pad_104[13]; /* 0x104: unreferenced padding */
    f32 scale_y_138;
    f32 scale_factor_13c;
} DlParticleTableSpawnSourceEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, attach_offset_40) == 0x40U,
              "DlParticleTableSpawnEntity attach_offset_40 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, flags) == 0x4CU, "DlParticleTableSpawnEntity flags mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, mtx_slots) == 0x50U, "DlParticleTableSpawnEntity mtx_slots mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, entry_100) == 0x100U, "DlParticleTableSpawnEntity entry_100 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, tex_desc_104) == 0x104U, "DlParticleTableSpawnEntity tex_desc_104 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, owner_10c) == 0x10CU, "DlParticleTableSpawnEntity owner_10c mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, attached_110) == 0x110U, "DlParticleTableSpawnEntity attached_110 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, parent_114) == 0x114U, "DlParticleTableSpawnEntity parent_114 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, ref_count_118) == 0x118U, "DlParticleTableSpawnEntity ref_count_118 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, attach_actor_11c) == 0x11CU,
              "DlParticleTableSpawnEntity attach_actor_11c mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, anim_node_120) == 0x120U, "DlParticleTableSpawnEntity anim_node_120 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, age_124) == 0x124U, "DlParticleTableSpawnEntity age_124 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, frame_pos_128) == 0x128U, "DlParticleTableSpawnEntity frame_pos_128 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, frame_rate_12c) == 0x12CU,
              "DlParticleTableSpawnEntity frame_rate_12c mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, max_life_130) == 0x130U, "DlParticleTableSpawnEntity max_life_130 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, scale_x_134) == 0x134U, "DlParticleTableSpawnEntity scale_x_134 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, prev_pos_14c) == 0x14CU, "DlParticleTableSpawnEntity prev_pos_14c mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, dir_158) == 0x158U, "DlParticleTableSpawnEntity dir_158 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, orient_164) == 0x164U, "DlParticleTableSpawnEntity orient_164 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, ang_vel_170) == 0x170U, "DlParticleTableSpawnEntity ang_vel_170 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, alpha_f_17c) == 0x17CU, "DlParticleTableSpawnEntity alpha_f_17c mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, osc_phase_x_180) == 0x180U,
              "DlParticleTableSpawnEntity osc_phase_x_180 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, hit_cfg_198) == 0x198U, "DlParticleTableSpawnEntity hit_cfg_198 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, anim_mode_1b4) == 0x1B4U, "DlParticleTableSpawnEntity anim_mode_1b4 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, bone_index_1b5) == 0x1B5U,
              "DlParticleTableSpawnEntity bone_index_1b5 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, prim_rgb) == 0x1B6U, "DlParticleTableSpawnEntity prim_rgb mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, env_rgb) == 0x1B9U, "DlParticleTableSpawnEntity env_rgb mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, alpha_1bc) == 0x1BCU, "DlParticleTableSpawnEntity alpha_1bc mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, fx_active_1bd) == 0x1BDU, "DlParticleTableSpawnEntity fx_active_1bd mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, fx_scale_1c4) == 0x1C4U, "DlParticleTableSpawnEntity fx_scale_1c4 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, owner_list_1c8) == 0x1C8U,
              "DlParticleTableSpawnEntity owner_list_1c8 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, bucket_next_1d0) == 0x1D0U,
              "DlParticleTableSpawnEntity bucket_next_1d0 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, active_prev_1d4) == 0x1D4U,
              "DlParticleTableSpawnEntity active_prev_1d4 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnEntity, active_next_1d8) == 0x1D8U,
              "DlParticleTableSpawnEntity active_next_1d8 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnSourceEntity, type_desc_100) == 0x100U,
              "DlParticleTableSpawnSourceEntity type_desc_100 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnSourceEntity, scale_y_138) == 0x138U,
              "DlParticleTableSpawnSourceEntity scale_y_138 mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnSourceEntity, scale_factor_13c) == 0x13CU,
              "DlParticleTableSpawnSourceEntity scale_factor_13c mismatch");
#endif

/* Display-list particle/effect pool containing free, active, and bucketed lists. */
typedef struct DlParticleTableSpawnPool {
    u8 pad_00[0x7800]; /* 0x00: unreferenced padding */
    SwarmListHeader free_list;
    SwarmListHeader active_list;
    SwarmListHeader bucket_lists[RENDER_DL_PART04_BUCKET_COUNT];
    SwarmOffsetTable *effect_table_7864;
} DlParticleTableSpawnPool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(DlParticleTableSpawnPool, free_list) == 0x7800U, "DlParticleTableSpawnPool free_list mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnPool, active_list) == 0x7814U, "DlParticleTableSpawnPool active_list mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnPool, bucket_lists) == 0x7828U, "DlParticleTableSpawnPool bucket_lists mismatch");
STATIC_ASSERT(offsetof(DlParticleTableSpawnPool, effect_table_7864) == 0x7864U,
              "DlParticleTableSpawnPool effect_table_7864 mismatch");
#endif

#endif /* RENDER_DL_PARTICLE_TABLE_SPAWN_H */
