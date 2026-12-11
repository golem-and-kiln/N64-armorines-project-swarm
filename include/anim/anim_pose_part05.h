#ifndef ANIM_POSE_PART05_H
#define ANIM_POSE_PART05_H

#include "common.h"
#include "types/swarm_structs.h"

typedef void (*AnimPoseEventDispatchFn)(void *actor, void *pose, void *event_desc);

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct AnimPoseFrameTiming {
    u32 word_00;    /* TODO: identify header word at 0x00 */
    f32 frame_step; /* 0x04: per-frame delta time */
} AnimPoseFrameTiming;

STATIC_ASSERT(offsetof(AnimPoseFrameTiming, frame_step) == 0x04, "AnimPoseFrameTiming frame_step mismatch");

/* Actor descriptor block referenced from AnimPoseActor::desc (0x14). */
typedef struct AnimPoseDesc {
    u8 reserved_00[0x0C];   /* TODO: identify fields 0x00-0x0B */
    s16 sound_param_0c;     /* 0x0C: sound/effect parameter forwarded to Hud_Update_0144 */
    s8 group_0e;            /* 0x0E: primary render group index */
    s8 reserved_0f;         /* TODO: identify byte at 0x0F */
    s8 shadow_group_10;     /* 0x10: secondary render group index */
    s8 reserved_11;         /* TODO: identify byte at 0x11 */
    s8 anim_frame_12;       /* 0x12: animation frame index passed to CoreCtx_Update_0015 */
    u8 reserved_13;         /* TODO: identify byte at 0x13 */
    u32 variant_flags_14;   /* 0x14: variant bitflags (bit 1 clears actor bit 13 on enter) */
    s32 sound_id_18;        /* 0x18: ambient sound ID (0 skips sound gating in calc) */
    s32 volume_1c;          /* 0x1C: peak volume byte scaled by 1/255 */
    f32 min_range_20;       /* 0x20: inner attenuation radius */
    f32 speed_or_range_24;  /* 0x24: animation speed or outer attenuation radius */
} AnimPoseDesc;

STATIC_ASSERT(offsetof(AnimPoseDesc, sound_param_0c) == 0x0C, "AnimPoseDesc sound_param_0c mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, group_0e) == 0x0E, "AnimPoseDesc group_0e mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, shadow_group_10) == 0x10, "AnimPoseDesc shadow_group_10 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, anim_frame_12) == 0x12, "AnimPoseDesc anim_frame_12 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, variant_flags_14) == 0x14, "AnimPoseDesc variant_flags_14 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, sound_id_18) == 0x18, "AnimPoseDesc sound_id_18 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, volume_1c) == 0x1C, "AnimPoseDesc volume_1c mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, min_range_20) == 0x20, "AnimPoseDesc min_range_20 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, speed_or_range_24) == 0x24, "AnimPoseDesc speed_or_range_24 mismatch");

/* Per-frame lighting slot stored inline on AnimPoseActor at 0x120 (0x18-byte stride). */
typedef struct AnimPoseLightSlot {
    u8 bytes[0x18]; /* TODO: identify light slot fields */
} AnimPoseLightSlot;

STATIC_ASSERT(sizeof(AnimPoseLightSlot) == 0x18, "AnimPoseLightSlot size mismatch");

/* Shared 32-bit slot at offset 0x11C of the actor-inline pose/audio state block (actor+0x26C). */
typedef union AnimPoseInlineChannel {
    f32 anim_time;      /* 0x11C: playback frame accumulator */
    s32 sound_handle;   /* 0x11C: active looping sound handle */
} AnimPoseInlineChannel;

/* Inline pose/audio sub-block embedded inside AnimPoseActor at offset 0x150. */
typedef struct AnimPoseInlineState {
    u8 reserved_00[0x11C];          /* TODO: identify inline pose fields 0x00-0x11B */
    AnimPoseInlineChannel channel;  /* 0x11C: anim_time (f32) or sound_handle (s32) */
    f32 sound_volume;               /* 0x120: normalized sound/pose weight */
} AnimPoseInlineState;

STATIC_ASSERT(offsetof(AnimPoseInlineState, channel) == 0x11C, "AnimPoseInlineState channel mismatch");
STATIC_ASSERT(offsetof(AnimPoseInlineState, sound_volume) == 0x120, "AnimPoseInlineState sound_volume mismatch");

/* Actor position view allowing raw 32-bit IEEE-754 bit forwarding and Vec3f access. */
typedef union AnimPoseVecBits {
    Vec3f vec;
    s32 bits[3];
} AnimPoseVecBits;

/* Actor instance fields accessed by anim_pose_part05 pose and proximity routines. */
typedef struct AnimPoseActor {
    u32 reserved_00;                    /* TODO: identify header word at 0x00 */
    AnimPoseVecBits pos;                /* 0x04: world position (Vec3f / raw s32 bits) */
    void *slot_10;                      /* 0x10: render set slot handle */
    AnimPoseDesc *desc;                 /* 0x14: actor descriptor */
    u32 reserved_18[35];                /* TODO: identify fields 0x18-0xA3 */
    s32 mtx_addr;                       /* 0xA4: model transform matrix address */
    u32 reserved_a8[14];                /* TODO: identify fields 0xA8-0xDF */
    u32 status_flags;                   /* 0xE0: actor status bitflags */
    u32 reserved_e4[15];                /* TODO: identify fields 0xE4-0x11F */
    AnimPoseLightSlot frame_lights[2];  /* 0x120: double-buffered lighting slots */
    AnimPoseInlineState inline_pose;    /* 0x150: inline pose/audio sub-block */
} AnimPoseActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseActor, pos) == 0x04, "AnimPoseActor pos mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, slot_10) == 0x10, "AnimPoseActor slot_10 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, desc) == 0x14, "AnimPoseActor desc mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, mtx_addr) == 0xA4, "AnimPoseActor mtx_addr mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, status_flags) == 0xE0, "AnimPoseActor status_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, frame_lights) == 0x120, "AnimPoseActor frame_lights mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, inline_pose) == 0x150, "AnimPoseActor inline_pose mismatch");
#endif

/* Per-actor animation pose state block. */
typedef struct AnimPoseState {
    u32 state_flags_00;                     /* 0x00: pose state bitflags */
    s32 active_flag_04;                     /* 0x04: active flag (0 disables timer tick) */
    u8 reserved_08[0x2C];                   /* TODO: identify fields 0x08-0x33 */
    s8 mode_34;                             /* 0x34: current pose state mode */
    s8 blend_flag_35;                       /* 0x35: blend reset sentinel */
    s8 prev_mode_36;                        /* 0x36: previous pose state mode */
    s8 sub_state_37;                        /* 0x37: sub-state phase counter */
    u32 reserved_38;                        /* TODO: identify word at 0x38 */
    u32 flags_3c;                           /* 0x3C: pose capability flags (0x400 extends sight range) */
    u32 reserved_40;                        /* TODO: identify word at 0x40 */
    f32 timer_44;                           /* 0x44: countdown timer for active sub-state */
    u8 reserved_48[0x3C];                   /* TODO: identify fields 0x48-0x83 */
    void *target_entity_84;                 /* 0x84: tracked target entity handle */
    u32 reserved_88[4];                     /* TODO: identify fields 0x88-0x97 */
    SwarmCommandPacket cmd;                 /* 0x98: embedded command packet */
    u8 reserved_9c[0x33];                   /* TODO: identify fields 0x9C-0xCE */
    s8 dirty_flag_cf;                       /* 0xCF: pending command/state reset flag */
    u8 reserved_d0[0x34];                   /* TODO: identify fields 0xD0-0x103 */
    AnimPoseEventDispatchFn post_update_fn; /* 0x104: pose event render/context callback */
    u32 reserved_108[5];                    /* TODO: identify fields 0x108-0x11B */
    f32 anim_time;                          /* 0x11C: playback frame cursor */
    s32 clamp_flag;                         /* 0x120: non-zero clamps at end instead of looping */
} AnimPoseState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseState, active_flag_04) == 0x04, "AnimPoseState active_flag_04 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, mode_34) == 0x34, "AnimPoseState mode_34 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, blend_flag_35) == 0x35, "AnimPoseState blend_flag_35 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, prev_mode_36) == 0x36, "AnimPoseState prev_mode_36 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, sub_state_37) == 0x37, "AnimPoseState sub_state_37 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, flags_3c) == 0x3C, "AnimPoseState flags_3c mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, timer_44) == 0x44, "AnimPoseState timer_44 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, target_entity_84) == 0x84, "AnimPoseState target_entity_84 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, cmd) == 0x98, "AnimPoseState cmd mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, dirty_flag_cf) == 0xCF, "AnimPoseState dirty_flag_cf mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, post_update_fn) == 0x104, "AnimPoseState post_update_fn mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, anim_time) == 0x11C, "AnimPoseState anim_time mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, clamp_flag) == 0x120, "AnimPoseState clamp_flag mismatch");
#endif

/* Model slot header storing the animation offset table at offset 0x00. */
typedef struct AnimPoseModelSlot {
    SwarmOffsetTable *anim_table; /* 0x00: animation frame count and offset table */
} AnimPoseModelSlot;

/* Pose event descriptor passed to AnimPose_Update_0066. */
typedef struct AnimPoseEventDesc {
    u32 reserved_00[3];             /* TODO: identify fields 0x00-0x0B */
    AnimPoseModelSlot *model_handle;/* 0x0C: model slot handle */
    u32 reserved_10[2];             /* TODO: identify fields 0x10-0x17 */
    s32 group_idx;                  /* 0x18: primary render group index */
    s32 shadow_group_idx;           /* 0x1C: secondary render group index */
} AnimPoseEventDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseEventDesc, model_handle) == 0x0C, "AnimPoseEventDesc model_handle mismatch");
STATIC_ASSERT(offsetof(AnimPoseEventDesc, group_idx) == 0x18, "AnimPoseEventDesc group_idx mismatch");
STATIC_ASSERT(offsetof(AnimPoseEventDesc, shadow_group_idx) == 0x1C, "AnimPoseEventDesc shadow_group_idx mismatch");
#endif

/* Entity record returned by SwarmEntitySlot_GetFirstEntity in AnimPose_Update_0071. */
typedef struct AnimPoseEntity {
    u32 reserved_00;    /* TODO: identify header word at 0x00 */
    Vec3f pos;          /* 0x04: entity world position */
} AnimPoseEntity;

STATIC_ASSERT(offsetof(AnimPoseEntity, pos) == 0x04, "AnimPoseEntity pos mismatch");

/* Output voice/gain parameters written by AnimPose_Calc_0072. */
typedef struct AnimPoseAudioOut {
    u8 reserved_00[0x2C];   /* TODO: identify fields 0x00-0x2B */
    f32 left_gain;          /* 0x2C: left channel gain/weight */
    f32 right_gain;         /* 0x30: right channel gain/weight */
} AnimPoseAudioOut;

STATIC_ASSERT(offsetof(AnimPoseAudioOut, left_gain) == 0x2C, "AnimPoseAudioOut left_gain mismatch");
STATIC_ASSERT(offsetof(AnimPoseAudioOut, right_gain) == 0x30, "AnimPoseAudioOut right_gain mismatch");

/* Single target/sense block (0x44 bytes) populated by WorldEvt_Update_0036. */
typedef struct AnimPoseSenseBlock {
    s32 mode;               /* 0x00: sense result mode (4 = active) */
    void *entity_slot;      /* 0x04: detected entity handle */
    f32 angle;              /* 0x08: target yaw/angle delta */
    u8 reserved_0c[0x18];   /* TODO: identify fields 0x0C-0x23 */
    f32 distance;           /* 0x24: distance to sensed target */
    u8 reserved_28[0x1C];   /* TODO: identify fields 0x28-0x43 */
} AnimPoseSenseBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(AnimPoseSenseBlock) == 0x44, "AnimPoseSenseBlock size mismatch");
STATIC_ASSERT(offsetof(AnimPoseSenseBlock, entity_slot) == 0x04, "AnimPoseSenseBlock entity_slot mismatch");
STATIC_ASSERT(offsetof(AnimPoseSenseBlock, angle) == 0x08, "AnimPoseSenseBlock angle mismatch");
STATIC_ASSERT(offsetof(AnimPoseSenseBlock, distance) == 0x24, "AnimPoseSenseBlock distance mismatch");
#endif

/* Paired sense result buffer (0x88 bytes) passed to WorldEvt_Update_0036. */
typedef struct AnimPoseSensePair {
    AnimPoseSenseBlock primary;     /* 0x00: primary sensor result */
    AnimPoseSenseBlock secondary;   /* 0x44: secondary sensor result */
} AnimPoseSensePair;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(AnimPoseSensePair) == 0x88, "AnimPoseSensePair size mismatch");
#endif

/* Scratch target kinematics buffer (0x3C bytes) populated by WorldEvt_Update_0029. */
typedef struct AnimPoseTargetInfo {
    u8 bytes[0x3C]; /* TODO: identify target info fields */
} AnimPoseTargetInfo;

STATIC_ASSERT(sizeof(AnimPoseTargetInfo) == 0x3C, "AnimPoseTargetInfo size mismatch");

/* Command dispatch result descriptor returned by SwarmCommand_Dispatch. */
typedef struct AnimPoseCmdResult {
    u8 reserved_00[0x14];   /* TODO: identify fields 0x00-0x13 */
    u16 flags_14;           /* 0x14: command completion bitflags */
} AnimPoseCmdResult;

STATIC_ASSERT(offsetof(AnimPoseCmdResult, flags_14) == 0x14, "AnimPoseCmdResult flags_14 mismatch");

/* Render entry descriptor returned by RenderSet_Update_0012. */
typedef struct AnimPoseRenderEntry {
    u8 reserved_00[0x54];   /* TODO: identify fields 0x00-0x53 */
    u16 flags_54;           /* 0x54: render entry status flags */
} AnimPoseRenderEntry;

STATIC_ASSERT(offsetof(AnimPoseRenderEntry, flags_54) == 0x54, "AnimPoseRenderEntry flags_54 mismatch");

#endif /* ANIM_POSE_PART05_H */
