#ifndef ANIM_POSE_PART06_H
#define ANIM_POSE_PART06_H

#include "common.h"
#include "types/swarm_structs.h"

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct AnimPoseFrameTiming {
    u32 header_word; /* TODO: identify header word at 0x00 */
    f32 frame_step;  /* 0x04: per-frame delta time */
} AnimPoseFrameTiming;

STATIC_ASSERT(offsetof(AnimPoseFrameTiming, frame_step) == 0x04, "AnimPoseFrameTiming frame_step mismatch");

/* Per-frame lighting slot stored inline on AnimPoseActor at 0x120 (0x18-byte stride). */
typedef struct AnimPoseLightSlot {
    u8 bytes[0x18]; /* TODO: identify light slot fields */
} AnimPoseLightSlot;

STATIC_ASSERT(sizeof(AnimPoseLightSlot) == 0x18, "AnimPoseLightSlot size mismatch");

/* Actor descriptor block referenced from AnimPoseActor::desc (0x14). */
typedef struct AnimPoseDesc {
    u8 reserved_00[0x0E]; /* TODO: identify fields 0x00-0x0D */
    s8 group_0e;          /* 0x0E: primary render group index */
    s8 reserved_0f;       /* TODO: identify byte at 0x0F */
    s8 shadow_group_10;   /* 0x10: secondary render group index */
    u8 reserved_11[0x0B]; /* TODO: identify fields 0x11-0x1B */
    u32 field_1c;         /* 0x1C: descriptor state/mode value checked in AnimPose_Update_0083 */
} AnimPoseDesc;

STATIC_ASSERT(offsetof(AnimPoseDesc, group_0e) == 0x0E, "AnimPoseDesc group_0e mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, shadow_group_10) == 0x10, "AnimPoseDesc shadow_group_10 mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, field_1c) == 0x1C, "AnimPoseDesc field_1c mismatch");

/* Actor instance fields accessed by anim_pose_part06 routines. */
typedef struct AnimPoseActor {
    u32 reserved_00[4];                /* TODO: identify fields 0x00-0x0F */
    void *slot_10;                     /* 0x10: render set slot handle */
    AnimPoseDesc *desc;                /* 0x14: actor descriptor */
    Vec3f vel;                         /* 0x18: velocity vector (0x18..0x23) */
    u32 reserved_24[14];               /* TODO: identify fields 0x24-0x5B */
    s32 yaw_5c;                        /* 0x5C: actor yaw angle bits */
    u32 reserved_60[17];               /* TODO: identify fields 0x60-0xA3 */
    s32 mtx_addr;                      /* 0xA4: model transform matrix address */
    u32 reserved_a8[14];               /* TODO: identify fields 0xA8-0xDF */
    u32 status_flags;                  /* 0xE0: actor status bitflags */
    u32 reserved_e4[15];               /* TODO: identify fields 0xE4-0x11F */
    AnimPoseLightSlot frame_lights[2]; /* 0x120: double-buffered lighting slots */
    u32 reserved_150[3];               /* TODO: identify fields 0x150-0x15B */
    u32 group_mask_15c;                /* 0x15C: bitmask of active mesh groups (bits 0..2) */
    u8 reserved_160;                   /* TODO: identify byte at 0x160 */
    s8 anim_frame_161;                 /* 0x161: animation frame index passed to CoreCtx_Update_0004 */
    u8 reserved_162[0x2E];             /* TODO: identify fields 0x162-0x18F */
    f32 field_190;                     /* 0x190: threshold value compared against 15.0f in AnimPose_Update_0082 */
    u8 reserved_194[0xFF];             /* TODO: identify fields 0x194-0x292 */
    s8 inline_mode_293;                /* 0x293: inline pose mode (inline_pose + 0x143) */
    u8 reserved_294[0x10];             /* TODO: identify fields 0x294-0x2A3 */
    u32 field_2a4;                     /* 0x2A4: counter/handle cleared in AnimPose_Update_0081 */
} AnimPoseActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseActor, desc) == 0x14, "AnimPoseActor desc mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, vel) == 0x18, "AnimPoseActor vel mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, yaw_5c) == 0x5C, "AnimPoseActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, mtx_addr) == 0xA4, "AnimPoseActor mtx_addr mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, status_flags) == 0xE0, "AnimPoseActor status_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, frame_lights) == 0x120, "AnimPoseActor frame_lights mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, group_mask_15c) == 0x15C, "AnimPoseActor group_mask_15c mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, anim_frame_161) == 0x161, "AnimPoseActor anim_frame_161 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, field_190) == 0x190, "AnimPoseActor field_190 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, inline_mode_293) == 0x293, "AnimPoseActor inline_mode_293 mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, field_2a4) == 0x2A4, "AnimPoseActor field_2a4 mismatch");
#endif

/* Per-actor animation pose state block. */
typedef struct AnimPoseState {
    u32 state_flags_00;     /* 0x00: pose state bitflags */
    s32 active_flag_04;     /* 0x04: active flag (0 disables update) */
    u32 reserved_08;        /* TODO: identify word at 0x08 */
    u32 field_0c;           /* 0x0C: pose phase/flag bits (set to 3 or XORed with 6) */
    u8 reserved_10[0x24];   /* TODO: identify fields 0x10-0x33 */
    s8 mode_34;             /* 0x34: current pose state mode */
    s8 blend_flag_35;       /* 0x35: blend reset sentinel */
    s8 prev_mode_36;        /* 0x36: previous pose state mode */
    s8 sub_state_37;        /* 0x37: sub-state phase counter */
    u32 reserved_38[2];     /* TODO: identify fields 0x38-0x3F */
    f32 timer_40;           /* 0x40: secondary timer compared against PlayerWep_Calc_0021 */
    f32 timer_44;           /* 0x44: countdown timer for active sub-state */
    u8 reserved_48[0x1C];   /* TODO: identify fields 0x48-0x63 */
    f32 timer_64;           /* 0x64: accumulated elapsed timer in AnimPose_Update_0090 */
    u32 reserved_68[2];     /* TODO: identify fields 0x68-0x6F */
    Vec3f jitter_vec_70;    /* 0x70: random vector populated in AnimPose_Update_0088 */
    u32 reserved_7c[2];     /* TODO: identify fields 0x7C-0x83 */
    void *target_entity_84; /* 0x84: tracked target entity pointer */
    u8 reserved_88[0x47];   /* TODO: identify fields 0x88-0xCE */
    s8 dirty_flag_cf;       /* 0xCF: pending command/state reset flag */
    u8 reserved_d0[0x34];   /* TODO: identify fields 0xD0-0x103 */
    void *post_update_fn;   /* 0x104: pose event render/context callback */
    u32 reserved_108[5];    /* TODO: identify fields 0x108-0x11B */
    f32 pitch_11c;          /* 0x11C: smoothed pitch angle */
    f32 roll_120;           /* 0x120: smoothed roll angle */
    u8 reserved_124[0x18];  /* TODO: identify fields 0x124-0x13B */
    f32 timer_13c;          /* 0x13C: randomized state cooldown timer */
    s8 reserved_140[3];     /* TODO: identify bytes 0x140-0x142 */
    s8 flight_mode_143;     /* 0x143: flight/pose sub-mode (1 = active banking/climb) */
} AnimPoseState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseState, active_flag_04) == 0x04, "AnimPoseState active_flag_04 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, field_0c) == 0x0C, "AnimPoseState field_0c mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, mode_34) == 0x34, "AnimPoseState mode_34 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, blend_flag_35) == 0x35, "AnimPoseState blend_flag_35 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, sub_state_37) == 0x37, "AnimPoseState sub_state_37 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, timer_40) == 0x40, "AnimPoseState timer_40 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, timer_44) == 0x44, "AnimPoseState timer_44 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, timer_64) == 0x64, "AnimPoseState timer_64 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, jitter_vec_70) == 0x70, "AnimPoseState jitter_vec_70 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, target_entity_84) == 0x84, "AnimPoseState target_entity_84 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, dirty_flag_cf) == 0xCF, "AnimPoseState dirty_flag_cf mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, post_update_fn) == 0x104, "AnimPoseState post_update_fn mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, pitch_11c) == 0x11C, "AnimPoseState pitch_11c mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, roll_120) == 0x120, "AnimPoseState roll_120 mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, timer_13c) == 0x13C, "AnimPoseState timer_13c mismatch");
STATIC_ASSERT(offsetof(AnimPoseState, flight_mode_143) == 0x143, "AnimPoseState flight_mode_143 mismatch");
#endif

/* Pose event descriptor passed to AnimPose_Update_0087 and AnimPose_Update_0093. */
typedef struct AnimPoseEventDesc {
    u32 reserved_00[3];   /* TODO: identify fields 0x00-0x0B */
    void *model_handle;   /* 0x0C: model slot handle */
    u32 reserved_10[2];   /* TODO: identify fields 0x10-0x17 */
    s32 group_idx;        /* 0x18: primary render group index */
    s32 shadow_group_idx; /* 0x1C: secondary render group index */
} AnimPoseEventDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPoseEventDesc, model_handle) == 0x0C, "AnimPoseEventDesc model_handle mismatch");
STATIC_ASSERT(offsetof(AnimPoseEventDesc, group_idx) == 0x18, "AnimPoseEventDesc group_idx mismatch");
STATIC_ASSERT(offsetof(AnimPoseEventDesc, shadow_group_idx) == 0x1C, "AnimPoseEventDesc shadow_group_idx mismatch");
#endif

/* Single target/sense block (0x44 bytes) populated by WorldEvt_Update_0036. */
typedef struct AnimPoseSenseBlock {
    s32 mode;              /* 0x00: sense result mode (2 = active target) */
    AnimPoseActor *entity; /* 0x04: detected target actor handle */
    f32 angle;             /* 0x08: target yaw/angle delta */
    u8 reserved_0c[0x10];  /* TODO: identify fields 0x0C-0x1B */
    f32 climb_rate_1c;     /* 0x1C: target vertical delta / climb input */
    f32 distance;          /* 0x20: TODO verify 0x20-0x24 layout */
    u8 reserved_24[0x20];  /* TODO: identify fields 0x24-0x43 */
} AnimPoseSenseBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(AnimPoseSenseBlock) == 0x44, "AnimPoseSenseBlock size mismatch");
STATIC_ASSERT(offsetof(AnimPoseSenseBlock, entity) == 0x04, "AnimPoseSenseBlock entity mismatch");
STATIC_ASSERT(offsetof(AnimPoseSenseBlock, angle) == 0x08, "AnimPoseSenseBlock angle mismatch");
STATIC_ASSERT(offsetof(AnimPoseSenseBlock, climb_rate_1c) == 0x1C, "AnimPoseSenseBlock climb_rate_1c mismatch");
#endif

/* Paired sense result buffer (0x88 bytes) passed to WorldEvt_Update_0036. */
typedef struct AnimPoseSensePair {
    AnimPoseSenseBlock primary;   /* 0x00: primary sensor result */
    AnimPoseSenseBlock secondary; /* 0x44: secondary sensor result */
} AnimPoseSensePair;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(AnimPoseSensePair) == 0x88, "AnimPoseSensePair size mismatch");
#endif

/* Scratch target kinematics buffer (0x3C bytes) populated by WorldEvt_Update_0029. */
typedef struct AnimPoseTargetInfo {
    u8 reserved_00[0x18]; /* TODO: identify fields 0x00-0x17 */
    f32 distance;         /* 0x18: Euclidean distance to target */
    u8 reserved_1c[0x20]; /* TODO: identify fields 0x1C-0x3B */
} AnimPoseTargetInfo;

STATIC_ASSERT(sizeof(AnimPoseTargetInfo) == 0x3C, "AnimPoseTargetInfo size mismatch");
STATIC_ASSERT(offsetof(AnimPoseTargetInfo, distance) == 0x18, "AnimPoseTargetInfo distance mismatch");

/* Typed memory buffer views for address-based copy helper AnimPose_Get_0095. */
typedef struct AnimPoseByteBuf {
    u8 bytes[1];
} AnimPoseByteBuf;

typedef struct AnimPoseWordBuf {
    s32 words[1];
} AnimPoseWordBuf;

#endif /* ANIM_POSE_PART06_H */
