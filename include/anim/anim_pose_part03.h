#ifndef ANIM_POSE_PART03_H
#define ANIM_POSE_PART03_H

#include "common.h"

typedef void (*AnimPoseEventCallbackFn)(void *actor, void *pose);

/* Pose animation event callback entry stored on pose state. */
typedef struct AnimPoseAnimEntry {
    u32 reserved_00[2];                 /* TODO: identify fields 0x00-0x07 */
    AnimPoseEventCallbackFn on_event;   /* 0x08: animation event callback */
} AnimPoseAnimEntry;

STATIC_ASSERT(offsetof(AnimPoseAnimEntry, on_event) == 0x08, "AnimPoseAnimEntry on_event mismatch");

/* Descriptor variant payload starting at AnimPoseDesc+0x14. */
typedef struct AnimPoseDesc {
    u32 reserved_00[5];     /* TODO: identify fields 0x00-0x13 */
    u32 variant_flags_14;   /* 0x14: variant flags base */
    s32 default_anim_id;    /* 0x18: default animation index */
    u8 reserved_1c[6];      /* TODO: identify fields 0x1C-0x21 */
    s8 primary_group;       /* 0x22: primary render group index (0x14 + 0x0E) */
    s8 primary_frame;       /* 0x23: primary anim frame index (0x14 + 0x0F) */
    u8 reserved_24[10];     /* TODO: identify fields 0x24-0x2D */
    s8 alt_group;           /* 0x2E: alternate render group index (0x14 + 0x1A) */
    s8 alt_frame;           /* 0x2F: alternate anim frame index (0x14 + 0x1B) */
} AnimPoseDesc;

STATIC_ASSERT(offsetof(AnimPoseDesc, default_anim_id) == 0x18, "AnimPoseDesc default_anim_id mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, primary_group) == 0x22, "AnimPoseDesc primary_group mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, primary_frame) == 0x23, "AnimPoseDesc primary_frame mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, alt_group) == 0x2E, "AnimPoseDesc alt_group mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, alt_frame) == 0x2F, "AnimPoseDesc alt_frame mismatch");

/* Per-frame lighting slot stored inline on AnimPoseActor at 0x120 (0x18-byte stride). */
typedef struct AnimPoseLightSlot {
    u8 bytes[0x18]; /* TODO: identify light slot fields */
} AnimPoseLightSlot;

STATIC_ASSERT(sizeof(AnimPoseLightSlot) == 0x18, "AnimPoseLightSlot size mismatch");

/* Actor instance fields accessed by anim_pose_part03 pose transitions and callbacks. */
typedef struct AnimPoseActor {
    u32 reserved_00;                   /* TODO: identify header word at 0x00 */
    s32 pos_bits_x;                    /* 0x04: X coordinate word forwarded to slot query */
    s32 pos_bits_y;                    /* 0x08: Y coordinate word forwarded to slot query */
    s32 pos_bits_z;                    /* 0x0C: Z coordinate word forwarded to slot query */
    u32 reserved_10;                   /* TODO: identify word at 0x10 */
    AnimPoseDesc *desc;                /* 0x14: pose/actor descriptor */
    u32 reserved_18[35];               /* TODO: identify fields 0x18-0xA3 */
    s32 mtx_addr;                      /* 0xA4: model transform matrix address/handle */
    u32 reserved_a8[7];                /* TODO: identify fields 0xA8-0xC3 */
    u16 model_id_c4;                   /* 0xC4: actor model/variant identifier */
    u16 reserved_c6;                   /* TODO: identify halfword at 0xC6 */
    u32 reserved_c8[6];                /* TODO: identify fields 0xC8-0xDF */
    u32 status_flags;                  /* 0xE0: actor status bitflags */
    u32 reserved_e4[15];               /* TODO: identify fields 0xE4-0x11F */
    AnimPoseLightSlot frame_lights[2]; /* 0x120: double-buffered lighting data */
    u32 reserved_150[3];               /* TODO: identify fields 0x150-0x15B */
    u32 group_mask_15c;                /* 0x15C: active mesh group bitmask */
} AnimPoseActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseActor, pos_bits_x) == 0x04, "AnimPoseActor pos_bits_x mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, pos_bits_z) == 0x0C, "AnimPoseActor pos_bits_z mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, desc) == 0x14, "AnimPoseActor desc mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, mtx_addr) == 0xA4, "AnimPoseActor mtx_addr mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, model_id_c4) == 0xC4, "AnimPoseActor model_id_c4 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, status_flags) == 0xE0, "AnimPoseActor status_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, frame_lights) == 0x120, "AnimPoseActor frame_lights mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, group_mask_15c) == 0x15C, "AnimPoseActor group_mask_15c mismatch");
#endif

/* Per-actor animation pose state block. */
typedef struct AnimPoseState {
    u8 reserved_00[0x11];                /* TODO: identify fields 0x00-0x10 */
    s8 anim_frame;                       /* 0x11: selected animation frame index */
    u8 reserved_12[0x1A];                /* TODO: identify fields 0x12-0x2B */
    void *anim_table;                    /* 0x2C: active animation table pointer */
    AnimPoseAnimEntry *anim_entry;       /* 0x30: active animation entry */
    s8 mode_34;                          /* 0x34: pose mode selector */
    s8 blend_flag_35;                    /* 0x35: blend reset sentinel */
    u8 reserved_36[0x0A];                /* TODO: identify fields 0x36-0x3F */
    f32 fade_timer;                      /* 0x40: fog/fade timer value */
    u8 reserved_44[0x88];                /* TODO: identify fields 0x44-0xCB */
    u16 anim_tag_cc;                     /* 0xCC: animation tag range value */
    u8 reserved_ce;                      /* TODO: identify byte at 0xCE */
    s8 dirty_flag_cf;                    /* 0xCF: pending animation reset flag */
    u8 reserved_d0[0x30];                /* TODO: identify fields 0xD0-0xFF */
    AnimPoseEventCallbackFn callback_fn; /* 0x100: pose event callback */
    u32 reserved_104[6];                 /* TODO: identify fields 0x104-0x11B */
    s32 anim_id;                         /* 0x11C: active animation index */
    f32 scale_x_120;                     /* 0x120: pose scale/weight X */
    f32 scale_y_124;                     /* 0x124: pose scale/weight Y */
} AnimPoseState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseState, anim_frame) == 0x11, "AnimPoseState anim_frame mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, anim_table) == 0x2C, "AnimPoseState anim_table mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, anim_entry) == 0x30, "AnimPoseState anim_entry mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, mode_34) == 0x34, "AnimPoseState mode_34 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, blend_flag_35) == 0x35, "AnimPoseState blend_flag_35 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, fade_timer) == 0x40, "AnimPoseState fade_timer mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, anim_tag_cc) == 0xCC, "AnimPoseState anim_tag_cc mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, dirty_flag_cf) == 0xCF, "AnimPoseState dirty_flag_cf mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, callback_fn) == 0x100, "AnimPoseState callback_fn mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, anim_id) == 0x11C, "AnimPoseState anim_id mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, scale_x_120) == 0x120, "AnimPoseState scale_x_120 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, scale_y_124) == 0x124, "AnimPoseState scale_y_124 mismatch");
#endif

/* Pose event descriptor passed to render/context dispatchers. */
typedef struct AnimPoseEventDesc {
    s32 ctx_flag;           /* 0x00: non-zero submits CoreCtx_Update_0015 */
    s32 render_flag;        /* 0x04: non-zero invokes RenderMesh_Update_0035 */
    u32 reserved_08;        /* TODO: identify word at 0x08 */
    void *model_handle;     /* 0x0C: model handle passed to CoreCtx_Update_0015 */
    u32 reserved_10[2];     /* TODO: identify fields 0x10-0x17 */
    s32 group_idx;          /* 0x18: active mesh group index */
    s32 shadow_group_idx;   /* 0x1C: secondary mesh group index */
} AnimPoseEventDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseEventDesc, render_flag) == 0x04, "AnimPoseEventDesc render_flag mismatch");
STATIC_ASSERT(offsetof(AnimPoseEventDesc, model_handle) == 0x0C, "AnimPoseEventDesc model_handle mismatch");
STATIC_ASSERT(offsetof(AnimPoseEventDesc, group_idx) == 0x18, "AnimPoseEventDesc group_idx mismatch");
STATIC_ASSERT(offsetof(AnimPoseEventDesc, shadow_group_idx) == 0x1C, "AnimPoseEventDesc shadow_group_idx mismatch");
#endif

/* Pose trigger/action parameter block. */
typedef struct AnimPoseTriggerDesc {
    u16 reserved_00[3]; /* TODO: identify fields 0x00-0x05 */
    u16 anim_id_06;     /* 0x06: animation index to apply */
    u16 reserved_08[2]; /* TODO: identify fields 0x08-0x0B */
    u16 target_id_0c;   /* 0x0C: target slot value written to matched entity */
} AnimPoseTriggerDesc;

STATIC_ASSERT(offsetof(AnimPoseTriggerDesc, anim_id_06) == 0x06, "AnimPoseTriggerDesc anim_id_06 mismatch");
STATIC_ASSERT(offsetof(AnimPoseTriggerDesc, target_id_0c) == 0x0C, "AnimPoseTriggerDesc target_id_0c mismatch");

/* Scene visibility toggle descriptor passed to AnimPose_Update_0034/0046/0048. */
typedef struct AnimPoseSceneToggle {
    u32 reserved_00;    /* TODO: identify header word at 0x00 */
    u16 bit_index;      /* 0x04: bit index within render set */
    u16 reserved_06[2]; /* TODO: identify halfwords 0x06-0x09 */
    u16 group_index;    /* 0x0A: render set group index */
} AnimPoseSceneToggle;

STATIC_ASSERT(offsetof(AnimPoseSceneToggle, bit_index) == 0x04, "AnimPoseSceneToggle bit_index mismatch");
STATIC_ASSERT(offsetof(AnimPoseSceneToggle, group_index) == 0x0A, "AnimPoseSceneToggle group_index mismatch");

/* Target entity returned by ActorSlot_Calc_0031 in AnimPose_Update_0035. */
typedef struct AnimPoseSlotTarget {
    u32 reserved_00[0x328]; /* TODO: identify fields 0x000-0xC9F */
    s32 slot_ca0;           /* 0xCA0: target identifier written by trigger */
} AnimPoseSlotTarget;

STATIC_ASSERT(offsetof(AnimPoseSlotTarget, slot_ca0) == 0xCA0, "AnimPoseSlotTarget slot_ca0 mismatch");

/* Sub-info block on first entity returned by SwarmEntitySlot_GetFirstEntity. */
typedef struct AnimPoseEntitySubInfo {
    u8 reserved_00[0x32];   /* TODO: identify fields 0x00-0x31 */
    s8 flag_32;             /* 0x32: entity mode flag checked in AnimPose_Update_0040 */
} AnimPoseEntitySubInfo;

STATIC_ASSERT(offsetof(AnimPoseEntitySubInfo, flag_32) == 0x32, "AnimPoseEntitySubInfo flag_32 mismatch");

/* Entity record returned by SwarmEntitySlot_GetFirstEntity. */
typedef struct AnimPoseEntity {
    u32 reserved_00[0x15C];             /* TODO: identify fields 0x000-0x56F */
    AnimPoseEntitySubInfo *sub_info;    /* 0x570: entity sub-info descriptor */
} AnimPoseEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseEntity, sub_info) == 0x570, "AnimPoseEntity sub_info mismatch");
#endif

/* Global render state block overlaid at gRenderState_0108. */
typedef struct AnimPoseRenderState {
    u8 reserved_00[0x12D9]; /* TODO: identify fields 0x0000-0x12D8 */
    u8 mode_12d9;           /* 0x12D9: render state mode checked in AnimPose_Update_0040 */
} AnimPoseRenderState;

STATIC_ASSERT(offsetof(AnimPoseRenderState, mode_12d9) == 0x12D9, "AnimPoseRenderState mode_12d9 mismatch");

#endif /* ANIM_POSE_PART03_H */
