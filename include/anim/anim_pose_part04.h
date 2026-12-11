#ifndef ANIM_POSE_PART04_H
#define ANIM_POSE_PART04_H

#include "common.h"

typedef void (*AnimPoseEventCallbackFn)(void *actor, void *pose);
typedef void (*AnimPoseHitCallbackFn)(void *actor, void *pose, void *hit_info);

/* Path command cursor embedded at AnimPoseState+0x98 (matches CoreCmdAnimState). */
typedef struct AnimPosePathCursor {
    s8 mode;        /* 0x00: active command direction/mode */
    u8 sub_id;      /* 0x01: path/animation track identifier */
    s16 frame;      /* 0x02: current path node index */
    s16 prev_frame; /* 0x04: previous path node index */
} AnimPosePathCursor;

STATIC_ASSERT(sizeof(AnimPosePathCursor) == 0x06, "AnimPosePathCursor size mismatch");
STATIC_ASSERT(offsetof(AnimPosePathCursor, sub_id) == 0x01, "AnimPosePathCursor sub_id mismatch");
STATIC_ASSERT(offsetof(AnimPosePathCursor, frame) == 0x02, "AnimPosePathCursor frame mismatch");
STATIC_ASSERT(offsetof(AnimPosePathCursor, prev_frame) == 0x04, "AnimPosePathCursor prev_frame mismatch");

/* Path node/segment descriptor returned by SwarmCommand_Dispatch and CoreCmd_Update_0044. */
typedef struct AnimPosePathNode {
    Vec3f pos;          /* 0x00: node world position */
    u32 reserved_0c[2]; /* TODO: identify fields 0x0C-0x13 */
    u16 flags_14;       /* 0x14: node behavior flags (bit 1 enables direction blending) */
    u16 reserved_16;    /* TODO: identify halfword at 0x16 */
    u32 reserved_18;    /* TODO: identify word at 0x18 */
    f32 radius_1c;      /* 0x1C: arrival threshold radius */
    f32 speed_20;       /* 0x20: direction blend rate on previous segment */
    f32 speed_24;       /* 0x24: base movement speed on target node */
} AnimPosePathNode;

STATIC_ASSERT(offsetof(AnimPosePathNode, flags_14) == 0x14, "AnimPosePathNode flags_14 mismatch");
STATIC_ASSERT(offsetof(AnimPosePathNode, radius_1c) == 0x1C, "AnimPosePathNode radius_1c mismatch");
STATIC_ASSERT(offsetof(AnimPosePathNode, speed_20) == 0x20, "AnimPosePathNode speed_20 mismatch");
STATIC_ASSERT(offsetof(AnimPosePathNode, speed_24) == 0x24, "AnimPosePathNode speed_24 mismatch");

/* Active audio voice entry tracked via kAnimTable_0012. */
typedef struct AnimPoseAudioEntry {
    u32 reserved_00[2]; /* TODO: identify list links 0x00-0x07 */
    s32 sound_handle;   /* 0x08: active sound handle (-1 when unassigned/finished) */
} AnimPoseAudioEntry;

STATIC_ASSERT(offsetof(AnimPoseAudioEntry, sound_handle) == 0x08, "AnimPoseAudioEntry sound_handle mismatch");

/* Pose animation event callback entry stored on pose state. */
typedef struct AnimPoseAnimEntry {
    u32 reserved_00[2];               /* TODO: identify fields 0x00-0x07 */
    AnimPoseEventCallbackFn on_event; /* 0x08: animation event callback */
} AnimPoseAnimEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseAnimEntry, on_event) == 0x08, "AnimPoseAnimEntry on_event mismatch");
#endif

/* Actor descriptor block pointed to by AnimPoseActor::desc. */
typedef struct AnimPoseDesc {
    u8 reserved_00[0x0E]; /* TODO: identify fields 0x00-0x0D */
    u8 slot_0e;           /* 0x0E: descriptor byte written by AnimPose_Get_0051 */
    u8 reserved_0f;       /* TODO: identify byte at 0x0F */
    u8 slot_10;           /* 0x10: descriptor byte written by AnimPose_Get_0051 */
    u8 reserved_11[7];    /* TODO: identify fields 0x11-0x17 */
    u8 mode_18;           /* 0x18: actor variant/mode selector */
} AnimPoseDesc;

STATIC_ASSERT(offsetof(AnimPoseDesc, slot_0e) == 0x0E, "AnimPoseDesc slot_0e mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, slot_10) == 0x10, "AnimPoseDesc slot_10 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, mode_18) == 0x18, "AnimPoseDesc mode_18 mismatch");

/* Actor instance fields accessed by anim_pose_part04 pose routines. */
typedef struct AnimPoseActor {
    u32 reserved_00;     /* TODO: identify header word at 0x00 */
    Vec3f pos;           /* 0x04: current world position */
    u32 reserved_10;     /* TODO: identify word at 0x10 */
    AnimPoseDesc *desc;  /* 0x14: actor/pose descriptor */
    u32 vel_x_18;        /* 0x18: velocity X component */
    u32 vel_y_1c;        /* 0x1C: velocity Y component */
    u32 vel_z_20;        /* 0x20: velocity Z component */
    u32 reserved_24[47]; /* TODO: identify fields 0x24-0xDF */
    u32 status_flags;    /* 0xE0: actor status bitflags */
    u32 reserved_e4[68]; /* TODO: identify fields 0xE4-0x1F3 */
    Vec3f saved_pos;     /* 0x1F4: saved/anchor world position */
} AnimPoseActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseActor, pos) == 0x04, "AnimPoseActor pos mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, desc) == 0x14, "AnimPoseActor desc mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, vel_x_18) == 0x18, "AnimPoseActor vel_x_18 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, vel_z_20) == 0x20, "AnimPoseActor vel_z_20 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, status_flags) == 0xE0, "AnimPoseActor status_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, saved_pos) == 0x1F4, "AnimPoseActor saved_pos mismatch");
#endif

/* Per-actor animation pose state block. */
typedef struct AnimPoseState {
    u32 reserved_00;                     /* TODO: identify word at 0x00 */
    s32 health_04;                       /* 0x04: pose/boss health counter */
    u32 reserved_08[9];                  /* TODO: identify fields 0x08-0x2B */
    void *anim_table;                    /* 0x2C: active animation table pointer */
    AnimPoseAnimEntry *anim_entry;       /* 0x30: active animation entry */
    s8 mode_34;                          /* 0x34: current pose state/mode id */
    u8 reserved_35[0x1F];                /* TODO: identify fields 0x35-0x53 */
    Vec3f target_pos_54;                 /* 0x54: computed step target position */
    u8 reserved_60[0x38];                /* TODO: identify fields 0x60-0x97 */
    AnimPosePathCursor cmd_state;        /* 0x98: path command cursor */
    u8 reserved_9e[0x62];                /* TODO: identify fields 0x9E-0xFF */
    AnimPoseEventCallbackFn callback_fn; /* 0x100: pose event callback */
    u32 reserved_104;                    /* TODO: identify word at 0x104 */
    AnimPoseHitCallbackFn on_hit_fn;     /* 0x108: pose hit callback */
    u32 reserved_10c[5];                 /* TODO: identify fields 0x10C-0x11F */
    f32 bank_vel_120;                    /* 0x120: banking angular velocity */
    f32 bank_angle_124;                  /* 0x124: banking angle */
    f32 cur_speed_128;                   /* 0x128: smoothed movement speed */
    u32 reserved_12c;                    /* TODO: identify word at 0x12C */
    Vec3f dir_130;                       /* 0x130: current movement direction */
    Vec3f blend_dir_13c;                 /* 0x13C: blended start direction */
    f32 blend_t_148;                     /* 0x148: direction blend factor */
} AnimPoseState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseState, health_04) == 0x04, "AnimPoseState health_04 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, anim_table) == 0x2C, "AnimPoseState anim_table mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, anim_entry) == 0x30, "AnimPoseState anim_entry mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, mode_34) == 0x34, "AnimPoseState mode_34 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, target_pos_54) == 0x54, "AnimPoseState target_pos_54 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, cmd_state) == 0x98, "AnimPoseState cmd_state mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, callback_fn) == 0x100, "AnimPoseState callback_fn mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, on_hit_fn) == 0x108, "AnimPoseState on_hit_fn mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, bank_vel_120) == 0x120, "AnimPoseState bank_vel_120 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, bank_angle_124) == 0x124, "AnimPoseState bank_angle_124 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, cur_speed_128) == 0x128, "AnimPoseState cur_speed_128 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, dir_130) == 0x130, "AnimPoseState dir_130 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, blend_dir_13c) == 0x13C, "AnimPoseState blend_dir_13c mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, blend_t_148) == 0x148, "AnimPoseState blend_t_148 mismatch");
#endif

/* Trigger/event descriptor byte parameter block passed to AnimPose_Get_0051. */
typedef struct AnimPoseTriggerInfo {
    u8 reserved_00[7]; /* TODO: identify bytes 0x00-0x06 */
    u8 value_07;       /* 0x07: descriptor byte value */
} AnimPoseTriggerInfo;

STATIC_ASSERT(offsetof(AnimPoseTriggerInfo, value_07) == 0x07, "AnimPoseTriggerInfo value_07 mismatch");

/* Hit/damage event block passed to AnimPose_Update_0058. */
typedef struct AnimPoseHitInfo {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    s32 amount_04;   /* 0x04: damage/decrement amount */
    u32 reserved_08; /* TODO: identify word at 0x08 */
    u32 flags_0c;    /* 0x0C: hit result bitflags */
} AnimPoseHitInfo;

STATIC_ASSERT(offsetof(AnimPoseHitInfo, amount_04) == 0x04, "AnimPoseHitInfo amount_04 mismatch");
STATIC_ASSERT(offsetof(AnimPoseHitInfo, flags_0c) == 0x0C, "AnimPoseHitInfo flags_0c mismatch");

/* Linked player actor record traversed from gAnimState_0048 in AnimPose_Update_0058. */
typedef struct AnimPosePlayerNode {
    u32 reserved_00[0x344];             /* TODO: identify fields 0x000-0xD0F */
    struct AnimPosePlayerNode *next_d10; /* 0xD10: next player node in list */
} AnimPosePlayerNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPosePlayerNode, next_d10) == 0xD10, "AnimPosePlayerNode next_d10 mismatch");
#endif

/* First entity record returned by SwarmEntitySlot_GetFirstEntity in AnimPose_Update_0052. */
typedef struct AnimPoseEntity {
    u32 reserved_00[0x19A]; /* TODO: identify fields 0x000-0x667 */
    f32 speed_factor_668;   /* 0x668: target speed scaling factor */
} AnimPoseEntity;

STATIC_ASSERT(offsetof(AnimPoseEntity, speed_factor_668) == 0x668, "AnimPoseEntity speed_factor_668 mismatch");

#endif /* ANIM_POSE_PART04_H */
