#ifndef ANIM_ANIM_POSE_PART02_H
#define ANIM_ANIM_POSE_PART02_H

#include "common.h"

/* Callback signature stored in AnimPoseDesc::on_enter. */
typedef void (*AnimPoseEnterCallback)(void *actor, void *pose_state);

/* Animation descriptor entry referenced by AnimPoseState::cur_desc. */
typedef struct AnimPoseDesc {
    s32 anim_id;
    u32 slot_04; /* TODO */
    AnimPoseEnterCallback on_enter;
} AnimPoseDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseDesc, on_enter) == 0x08U, "AnimPoseDesc on_enter mismatch");
#endif

/* Static actor definition flags and pose-trigger parameters. */
typedef struct AnimPoseActorDef {
    u32 reserved_00[5]; /* TODO */
    u32 config_flags;
    u32 reserved_18[2]; /* TODO */
    s16 trigger_val_20; /* TODO */
    s16 reserved_22; /* TODO */
    u32 reserved_24; /* TODO */
    s16 trigger_val_28; /* TODO */
    s16 reserved_2a; /* TODO */
    u32 reserved_2c[4]; /* TODO */
    u32 event_flags;
} AnimPoseActorDef;

STATIC_ASSERT(offsetof(AnimPoseActorDef, config_flags) == 0x14U, "AnimPoseActorDef config_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActorDef, trigger_val_20) == 0x20U, "AnimPoseActorDef trigger_val_20 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActorDef, trigger_val_28) == 0x28U, "AnimPoseActorDef trigger_val_28 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActorDef, event_flags) == 0x3CU, "AnimPoseActorDef event_flags mismatch");

/* Actor instance subset accessed by animation pose callbacks. */
typedef struct AnimPoseActor {
    u32 reserved_00[5]; /* TODO */
    const AnimPoseActorDef *def;
    u32 reserved_18[50]; /* TODO */
    u32 status_flags;
    u32 reserved_e4[43]; /* TODO */
    f32 threshold_val; /* TODO */
} AnimPoseActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseActor, def) == 0x14U, "AnimPoseActor def mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, status_flags) == 0xE0U, "AnimPoseActor status_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, threshold_val) == 0x190U, "AnimPoseActor threshold_val mismatch");
#endif

/* Per-actor animation pose state block. */
typedef struct AnimPoseState {
    u32 reserved_00; /* TODO */
    s32 counter_04; /* TODO */
    u32 reserved_08[9]; /* TODO */
    void *anim_table;
    const AnimPoseDesc *cur_desc;
    u32 reserved_34[3]; /* TODO */
    f32 fade_progress;
    u32 reserved_44[34]; /* TODO */
    u8 reserved_cc[3]; /* TODO */
    s8 active_flag; /* TODO */
    u32 reserved_d0[12]; /* TODO */
    void *on_enter;
    void *on_update;
    u32 reserved_108[5]; /* TODO */
    s32 word_11c; /* TODO */
    s32 word_120; /* TODO */
    s32 word_124; /* TODO */
} AnimPoseState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseState, counter_04) == 0x04U, "AnimPoseState counter_04 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, anim_table) == 0x2CU, "AnimPoseState anim_table mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, cur_desc) == 0x30U, "AnimPoseState cur_desc mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, fade_progress) == 0x40U, "AnimPoseState fade_progress mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, active_flag) == 0xCFU, "AnimPoseState active_flag mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, on_enter) == 0x100U, "AnimPoseState on_enter mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, on_update) == 0x104U, "AnimPoseState on_update mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, word_11c) == 0x11CU, "AnimPoseState word_11c mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, word_120) == 0x120U, "AnimPoseState word_120 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, word_124) == 0x124U, "AnimPoseState word_124 mismatch");
#endif

/* Event/hit payload inspected by AnimPose_Update_0018. */
typedef struct AnimPoseHitInfo {
    u32 reserved_00; /* TODO */
    s32 amount;
    u32 reserved_08; /* TODO */
    u32 flags;
} AnimPoseHitInfo;

STATIC_ASSERT(offsetof(AnimPoseHitInfo, amount) == 0x04U, "AnimPoseHitInfo amount mismatch");
STATIC_ASSERT(offsetof(AnimPoseHitInfo, flags) == 0x0CU, "AnimPoseHitInfo flags mismatch");

/* Render-set descriptor passed to AnimPose_Update_0032. */
typedef struct AnimPoseRenderSlot {
    u32 reserved_00; /* TODO */
    u16 slot_04; /* TODO */
    u16 reserved_06[2]; /* TODO */
    u16 slot_0a; /* TODO */
} AnimPoseRenderSlot;

STATIC_ASSERT(offsetof(AnimPoseRenderSlot, slot_04) == 0x04U, "AnimPoseRenderSlot slot_04 mismatch");
STATIC_ASSERT(offsetof(AnimPoseRenderSlot, slot_0a) == 0x0AU, "AnimPoseRenderSlot slot_0a mismatch");

/* Header word view for gSceneRegistry. */
typedef struct AnimPoseSceneHeader {
    u32 mode;
} AnimPoseSceneHeader;

STATIC_ASSERT(sizeof(AnimPoseSceneHeader) == 0x04U, "AnimPoseSceneHeader size mismatch");

/* Word view for kBootTable_0018 fade enable flag. */
typedef struct AnimPoseFogState {
    u32 active;
} AnimPoseFogState;

STATIC_ASSERT(sizeof(AnimPoseFogState) == 0x04U, "AnimPoseFogState size mismatch");

/* Float view for kBootTable_0020 fade alpha output. */
typedef struct AnimPoseFadeValue {
    f32 alpha;
} AnimPoseFadeValue;

STATIC_ASSERT(sizeof(AnimPoseFadeValue) == 0x04U, "AnimPoseFadeValue size mismatch");

#endif /* ANIM_ANIM_POSE_PART02_H */
