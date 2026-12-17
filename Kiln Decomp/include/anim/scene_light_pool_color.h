#ifndef ANIM_SCENE_LIGHT_POOL_COLOR_H
#define ANIM_SCENE_LIGHT_POOL_COLOR_H

#include "common.h"
#include "types/swarm_structs.h"

#define ANIM_LIGHT_SLOT_COUNT            8
#define ANIM_LIGHT_TABLE_STEP            8
#define ANIM_LIGHT_SLOT_INACTIVE         (-0x8000)
#define ANIM_LIGHT_SLOT_DEFAULT_WEIGHT   0x7F80

#define ANIM_RDP_CMD_GEOM_DISABLE_LIGHTS 0xD9FFFF7FU
#define ANIM_RDP_CMD_GEOM_ENABLE_LIGHTS  0xD9FFFFFFU
#define ANIM_RDP_GEOM_LIGHT_MODE_BIT     0x00000080U
#define ANIM_RDP_CMD_MOVEMEM_LIGHT_BASE  0xDC08000AU

#define ANIM_U32_HIGH_BIT_F32            2147483648.0f
#define ANIM_LIGHT_FORCE_SCALE           0.4
#define ANIM_UNIT_F64                    1.0
#define ANIM_UNIT_F32                    1.0f

#define ANIM_HUE_SECTOR_SPAN             0x55
#define ANIM_HUE_DOUBLE_SPAN             0xAA
#define ANIM_HUE_WEIGHT_SCALE            3
#define ANIM_COLOR_MAX_BYTE              0xFF

#define ANIM_TYPE_FLAG_GLOBAL_DIR        0x00000010U
#define ANIM_ENTITY_DL_FLAG_MASK         0x00200006U

/* 8-byte RSP/RDP display list command word pair. */
typedef struct AnimRdpCommand {
    u32 w0;
    u32 w1;
} AnimRdpCommand;

STATIC_ASSERT(sizeof(AnimRdpCommand) == 0x08U, "AnimRdpCommand size mismatch");

/* 16-byte packed light entry written at gAnimState_0020. */
typedef struct AnimLightSlot {
    s16 dir_x;
    s16 dir_y;
    s16 dir_z;
    u8 color_b;
    u8 color_g;
    u8 color_r;
    u8 color_a;
    s16 range_or_flag;
    s16 param_0c;
    s16 param_0e;
} AnimLightSlot;

STATIC_ASSERT(sizeof(AnimLightSlot) == 0x10U, "AnimLightSlot size mismatch");
STATIC_ASSERT(offsetof(AnimLightSlot, dir_x) == 0x00U, "AnimLightSlot dir_x mismatch");
STATIC_ASSERT(offsetof(AnimLightSlot, dir_y) == 0x02U, "AnimLightSlot dir_y mismatch");
STATIC_ASSERT(offsetof(AnimLightSlot, dir_z) == 0x04U, "AnimLightSlot dir_z mismatch");
STATIC_ASSERT(offsetof(AnimLightSlot, color_b) == 0x06U, "AnimLightSlot color_b mismatch");
STATIC_ASSERT(offsetof(AnimLightSlot, color_g) == 0x07U, "AnimLightSlot color_g mismatch");
STATIC_ASSERT(offsetof(AnimLightSlot, color_r) == 0x08U, "AnimLightSlot color_r mismatch");
STATIC_ASSERT(offsetof(AnimLightSlot, color_a) == 0x09U, "AnimLightSlot color_a mismatch");
STATIC_ASSERT(offsetof(AnimLightSlot, range_or_flag) == 0x0AU, "AnimLightSlot range_or_flag mismatch");
STATIC_ASSERT(offsetof(AnimLightSlot, param_0c) == 0x0CU, "AnimLightSlot param_0c mismatch");
STATIC_ASSERT(offsetof(AnimLightSlot, param_0e) == 0x0EU, "AnimLightSlot param_0e mismatch");

/* Descriptor referenced by AnimLightNode::desc. */
typedef struct AnimLightDesc {
    u16 radius;
    u16 param_02;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 color_a;
} AnimLightDesc;

STATIC_ASSERT(sizeof(AnimLightDesc) == 0x08U, "AnimLightDesc size mismatch");

/* Intrusive scene light node managed under gAnimState_0046. */
typedef struct AnimLightNode {
    struct AnimLightNode *prev;
    struct AnimLightNode *next;
    AnimLightDesc *desc;
    f32 intensity;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 active;
} AnimLightNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(AnimLightNode) == 0x18U, "AnimLightNode size mismatch");
STATIC_ASSERT(offsetof(AnimLightNode, next) == 0x04U, "AnimLightNode next mismatch");
STATIC_ASSERT(offsetof(AnimLightNode, desc) == 0x08U, "AnimLightNode desc mismatch");
STATIC_ASSERT(offsetof(AnimLightNode, intensity) == 0x0CU, "AnimLightNode intensity mismatch");
STATIC_ASSERT(offsetof(AnimLightNode, pos_x) == 0x10U, "AnimLightNode pos_x mismatch");
STATIC_ASSERT(offsetof(AnimLightNode, pos_y) == 0x12U, "AnimLightNode pos_y mismatch");
STATIC_ASSERT(offsetof(AnimLightNode, pos_z) == 0x14U, "AnimLightNode pos_z mismatch");
STATIC_ASSERT(offsetof(AnimLightNode, active) == 0x16U, "AnimLightNode active mismatch");
#endif

/* Active/free list pair overlaid on gAnimState_0046. */
typedef struct AnimLightPool {
    SwarmListHeader active_list;
    SwarmListHeader free_list;
} AnimLightPool;

STATIC_ASSERT(offsetof(AnimLightPool, active_list) == 0x00U, "AnimLightPool active_list mismatch");
STATIC_ASSERT(offsetof(AnimLightPool, free_list) == 0x14U, "AnimLightPool free_list mismatch");

/* Camera view context holding a 4x4 matrix at offset 0x210. */
typedef struct AnimCameraViewCtx {
    u8 pad_00[0x210]; /* 0x00: unreferenced padding */
    Matrix4f view_mtx;
} AnimCameraViewCtx;

STATIC_ASSERT(offsetof(AnimCameraViewCtx, view_mtx) == 0x210U, "AnimCameraViewCtx view_mtx mismatch");

/* Object containing a unit vector slot at offset 0x14. */
typedef struct AnimUnitVecSlot {
    u8 pad_00[0x14]; /* 0x00: unreferenced padding */
    Vec3f vec;
} AnimUnitVecSlot;

STATIC_ASSERT(offsetof(AnimUnitVecSlot, vec) == 0x14U, "AnimUnitVecSlot vec mismatch");

/* Oscillation configuration referenced at SceneLightPoolColorObjectType+0x2C. */
typedef struct AnimOscConfig {
    u8 pad_00[0x18]; /* 0x00: unreferenced padding */
    s8 ramp_frames;
} AnimOscConfig;

STATIC_ASSERT(offsetof(AnimOscConfig, ramp_frames) == 0x18U, "AnimOscConfig ramp_frames mismatch");

/* Shared object type descriptor referenced at SceneLightPoolColorEntity+0x100. */
typedef struct SceneLightPoolColorObjectType {
    u32 flags;
    u8 pad_04[0x10]; /* 0x04: unreferenced padding */
    s32 model_ctx;
    u8 pad_18[0x14]; /* 0x18: unreferenced padding */
    const AnimOscConfig *osc_cfg;
} SceneLightPoolColorObjectType;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SceneLightPoolColorObjectType, flags) == 0x00U, "SceneLightPoolColorObjectType flags mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorObjectType, model_ctx) == 0x14U, "SceneLightPoolColorObjectType model_ctx mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorObjectType, osc_cfg) == 0x2CU, "SceneLightPoolColorObjectType osc_cfg mismatch");
#endif

/* Animated projectile/effect entity rendered and oscillated by part04. */
typedef struct SceneLightPoolColorEntity {
    u32 pad_00; /* 0x00: unreferenced padding */
    Vec3f pos;
    void *surface;
    u32 pad_14; /* 0x14: unreferenced padding */
    Vec3f vel;
    u8 pad_24[0x28]; /* 0x24: unreferenced padding */
    u32 flags;
    u8 pad_50[0xB0]; /* 0x50: unreferenced padding */
    const SceneLightPoolColorObjectType *type_desc;
    u8 pad_104[0x10]; /* 0x104: unreferenced padding */
    s32 owner_114;
    s32 ref_count_ptr_118; /* 0x118: optional reference-count pointer/word forwarded to RenderDl_Dispatch_0014 */
    s32 target_11c;
    u32 pad_120; /* 0x120: unreferenced padding */
    f32 lifetime_124;
    u8 pad_128[0x30]; /* 0x128: unreferenced padding */
    Vec3f dir;
    Vec3f ang_rot;
    u8 pad_170[0x10]; /* 0x170: unreferenced padding */
    f32 osc_phase_x;
    f32 osc_phase_y;
    f32 osc_freq_x;
    f32 osc_freq_y;
    f32 osc_amp_x;
    f32 osc_amp_y;
} SceneLightPoolColorEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, pos) == 0x04U, "SceneLightPoolColorEntity pos mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, surface) == 0x10U, "SceneLightPoolColorEntity surface mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, vel) == 0x18U, "SceneLightPoolColorEntity vel mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, flags) == 0x4CU, "SceneLightPoolColorEntity flags mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, type_desc) == 0x100U, "SceneLightPoolColorEntity type_desc mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, owner_114) == 0x114U, "SceneLightPoolColorEntity owner_114 mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, target_11c) == 0x11CU, "SceneLightPoolColorEntity target_11c mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, lifetime_124) == 0x124U, "SceneLightPoolColorEntity lifetime_124 mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, dir) == 0x158U, "SceneLightPoolColorEntity dir mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, ang_rot) == 0x164U, "SceneLightPoolColorEntity ang_rot mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, osc_phase_x) == 0x180U, "SceneLightPoolColorEntity osc_phase_x mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, osc_phase_y) == 0x184U, "SceneLightPoolColorEntity osc_phase_y mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, osc_freq_x) == 0x188U, "SceneLightPoolColorEntity osc_freq_x mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, osc_freq_y) == 0x18CU, "SceneLightPoolColorEntity osc_freq_y mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, osc_amp_x) == 0x190U, "SceneLightPoolColorEntity osc_amp_x mismatch");
STATIC_ASSERT(offsetof(SceneLightPoolColorEntity, osc_amp_y) == 0x194U, "SceneLightPoolColorEntity osc_amp_y mismatch");
#endif

/* Scratch buffer bound to gAnimState_0031 during ground placement queries. */
typedef struct AnimPoseScratchBuffer {
    u8 pad_00[0xF0]; /* 0x00: unreferenced padding */
} AnimPoseScratchBuffer;

STATIC_ASSERT(sizeof(AnimPoseScratchBuffer) == 0xF0U, "AnimPoseScratchBuffer size mismatch");

#endif /* ANIM_SCENE_LIGHT_POOL_COLOR_H */
