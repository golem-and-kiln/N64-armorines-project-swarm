#ifndef ANIM_POSE_HIT_FADE_TRANSITIONS_H
#define ANIM_POSE_HIT_FADE_TRANSITIONS_H

#include "common.h"

/* Callback signature stored in AnimPoseDesc::on_enter. */
typedef void (*AnimPoseEnterCallback)(void *actor, void *pose_state);

/* Animation descriptor entry referenced by AnimPoseState::cur_desc. */
typedef struct AnimPoseDesc {
    s32 anim_id;
    u32 pad_04; /* 0x04: unreferenced padding */
    AnimPoseEnterCallback on_enter;
} AnimPoseDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseDesc, on_enter) == 0x08U, "AnimPoseDesc on_enter mismatch");
#endif

/* Static actor definition flags and pose-trigger parameters. */
typedef struct AnimPoseActorDef {
    u32 pad_00[5]; /* 0x00: unreferenced padding */
    u32 config_flags;
    u32 pad_18[2]; /* 0x18: unreferenced padding */
    s16 trigger_val_20; /* 0x20: non-zero enables ANIM_ACTOR_FLAG_2000 in AnimPose_Get_0024 */
    s16 pad_22; /* 0x22: unreferenced padding */
    u32 pad_24; /* 0x24: unreferenced padding */
    s16 trigger_val_28; /* 0x28: non-zero enables ANIM_ACTOR_FLAG_2000; zero clears ANIM_ACTOR_FLAG_0100 */
    s16 pad_2a; /* 0x2A: unreferenced padding */
    u32 pad_2c[4]; /* 0x2C: unreferenced padding */
    u32 event_flags;
} AnimPoseActorDef;

STATIC_ASSERT(offsetof(AnimPoseActorDef, config_flags) == 0x14U, "AnimPoseActorDef config_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActorDef, trigger_val_20) == 0x20U, "AnimPoseActorDef trigger_val_20 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActorDef, trigger_val_28) == 0x28U, "AnimPoseActorDef trigger_val_28 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActorDef, event_flags) == 0x3CU, "AnimPoseActorDef event_flags mismatch");

/* Actor instance subset accessed by animation pose callbacks. */
typedef struct AnimPoseActor {
    u32 pad_00[5]; /* 0x00: unreferenced padding */
    const AnimPoseActorDef *def;
    u32 pad_18[50]; /* 0x18: unreferenced padding */
    u32 status_flags;
    u32 pad_e4[43]; /* 0xE4: unreferenced padding */
    f32 threshold_val; /* 0x190: scalar threshold compared against ANIM_CALC_THRESHOLD (30.0f) */
} AnimPoseActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseActor, def) == 0x14U, "AnimPoseActor def mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, status_flags) == 0xE0U, "AnimPoseActor status_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, threshold_val) == 0x190U, "AnimPoseActor threshold_val mismatch");
#endif

/* Per-actor animation pose state block. */
typedef struct AnimPoseState {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 hit_counter_04; /* 0x04: hit-event countdown decremented by hit_info->amount */
    u32 pad_08[9]; /* 0x08: unreferenced padding */
    void *anim_table;
    const AnimPoseDesc *cur_desc;
    u32 pad_34[3]; /* 0x34: unreferenced padding */
    f32 fade_progress;
    u32 pad_44[34]; /* 0x44: unreferenced padding */
    u8 pad_cc[3]; /* 0xCC: unreferenced padding */
    s8 active_flag; /* 0xCF: non-zero enables hit-fade status flag clear and state 0 transition */
    u32 pad_d0[12]; /* 0xD0: unreferenced padding */
    void *on_enter;
    void *on_update;
    u32 pad_108[5]; /* 0x108: unreferenced padding */
    s32 pitch_bits_11c; /* 0x11C: pose pitch/state word cleared to 0 in AnimPose_Get_0022 */
    s32 roll_gate_120; /* 0x120: pose roll/gate word cleared in AnimPose_Get_0022 and tested != 0 in AnimPose_Update_0028 */
    s32 transition_state_124; /* 0x124: pose transition word cleared in AnimPose_Get_0022 and AnimPose_Update_0025 */
} AnimPoseState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseState, hit_counter_04) == 0x04U, "AnimPoseState hit_counter_04 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, anim_table) == 0x2CU, "AnimPoseState anim_table mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, cur_desc) == 0x30U, "AnimPoseState cur_desc mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, fade_progress) == 0x40U, "AnimPoseState fade_progress mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, active_flag) == 0xCFU, "AnimPoseState active_flag mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, on_enter) == 0x100U, "AnimPoseState on_enter mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, on_update) == 0x104U, "AnimPoseState on_update mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, pitch_bits_11c) == 0x11CU, "AnimPoseState pitch_bits_11c mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, roll_gate_120) == 0x120U, "AnimPoseState roll_gate_120 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, transition_state_124) == 0x124U, "AnimPoseState transition_state_124 mismatch");
#endif

/* Event/hit payload inspected by AnimPose_Update_0018. */
typedef struct AnimPoseHitInfo {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 amount;
    u32 pad_08; /* 0x08: unreferenced padding */
    u32 flags;
} AnimPoseHitInfo;

STATIC_ASSERT(offsetof(AnimPoseHitInfo, amount) == 0x04U, "AnimPoseHitInfo amount mismatch");
STATIC_ASSERT(offsetof(AnimPoseHitInfo, flags) == 0x0CU, "AnimPoseHitInfo flags mismatch");

/* Render-set descriptor passed to AnimPose_Update_0032. */
typedef struct AnimPoseRenderSlot {
    u32 pad_00; /* 0x00: unreferenced padding */
    u16 bit_index; /* 0x04: render-set visibility bit index */
    u16 pad_06[2]; /* 0x06: unreferenced padding */
    u16 group_index; /* 0x0A: render-set visibility group index */
} AnimPoseRenderSlot;

STATIC_ASSERT(offsetof(AnimPoseRenderSlot, bit_index) == 0x04U, "AnimPoseRenderSlot bit_index mismatch");
STATIC_ASSERT(offsetof(AnimPoseRenderSlot, group_index) == 0x0AU, "AnimPoseRenderSlot group_index mismatch");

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

#endif /* ANIM_POSE_HIT_FADE_TRANSITIONS_H */
