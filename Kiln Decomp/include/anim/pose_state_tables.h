#ifndef ANIM_POSE_STATE_TABLES_H
#define ANIM_POSE_STATE_TABLES_H

#include "common.h"

/* Callback signature for pose state entry/update handlers. */
typedef void (*AnimPoseStateUpdateFn)(void *actor, void *pose_ctrl);

/* Opaque single-byte view for returning integer pose IDs through void * API signatures. */
typedef struct AnimPoseIdResult {
    u8 byte;
} AnimPoseIdResult;

/* Scene registry header exposing the active scene mode at offset 0x00. */
typedef struct AnimPoseSceneRegistry {
    s32 mode; /* 0x00: active scene/gameplay mode (4 = in-game active) */
} AnimPoseSceneRegistry;

STATIC_ASSERT(offsetof(AnimPoseSceneRegistry, mode) == 0x00U, "AnimPoseSceneRegistry mode mismatch");

/* Pose state table entry (0x20 bytes) stored in kAnimTable_0007 / kAnimTable_0008. */
typedef struct AnimPoseStateDesc {
    s32 state_id;                    /* 0x00: pose state identifier (-1 = sentinel) */
    void *on_enter;                  /* 0x04: entry callback */
    AnimPoseStateUpdateFn on_update; /* 0x08: per-frame update callback */
    void *shared_data;               /* 0x0C: shared pose data pointer */
    void *get_sound_id;              /* 0x10: sound/pose ID query callback */
    f32 scale;                       /* 0x14: playback scale */
    s32 pad_18;                 /* 0x18: unreferenced padding */
    u32 enter_flags;                 /* 0x1C: entry flag mask */
} AnimPoseStateDesc;

/* Pose controller block passed as the second parameter to pose callbacks. */
typedef struct AnimPoseController {
    u32 pad_00;                 /* 0x00: unreferenced padding */
    s32 active_flag;                 /* 0x04: non-zero keeps ANIM_POSE_FLAG_BIT_16 set in AnimPose_Update_0008 */
    u32 pad_08[9];              /* 0x08: unreferenced padding */
    void *state_table;               /* 0x2C: active pose state descriptor table */
    AnimPoseStateDesc *active_state; /* 0x30: currently selected state descriptor */
    u8 pad_34[0x9BU];           /* 0x34: unreferenced padding */
    s8 anim_done_flag;               /* 0xCF: non-zero when current pose sequence finishes */
    u32 pad_d0[12];             /* 0xD0: unreferenced padding */
    void *update_fn;                 /* 0x100: primary pose update callback */
    void *post_update_fn;            /* 0x104: secondary/post-update callback */
    void *alt_update_fn;             /* 0x108: alternate pose update callback */
} AnimPoseController;

/* Per-state HUD and world-event dispatch block (0x14 bytes) inside AnimPoseDetailDesc. */
typedef struct AnimPoseSlotParams {
    s32 pose_id;   /* 0x00: pose/effect parameter (0 clears active pose flags) */
    s32 evt_id;    /* 0x04: world event ID (-1 = none) */
    s32 hud_param; /* 0x08: packed HUD parameter (-1 = none; low s16 is HUD ID) */
    s32 evt_flags; /* 0x0C: world event flags */
    s32 evt_extra; /* 0x10: trailing event slot parameter */
} AnimPoseSlotParams;

STATIC_ASSERT(sizeof(AnimPoseSlotParams) == 0x14U, "AnimPoseSlotParams size mismatch");

/* Actor detail descriptor block referenced from AnimPoseActor::desc (0x14). */
typedef struct AnimPoseDetailDesc {
    u32 pad_00[15];         /* 0x00: unreferenced padding */
    u32 action_flags;            /* 0x3C: pose transition/completion flag bits */
    u32 pad_40[3];          /* 0x40: unreferenced padding */
    s32 default_sound_id;        /* 0x4C: sound ID for state 0xC9 (fallback 0x5334) */
    u32 pad_50;             /* 0x50: unreferenced padding */
    AnimPoseSlotParams primary;  /* 0x54: state 0xCA slot parameters */
    AnimPoseSlotParams secondary;/* 0x68: state 0xCB slot parameters */
} AnimPoseDetailDesc;

STATIC_ASSERT(offsetof(AnimPoseDetailDesc, action_flags) == 0x3CU, "AnimPoseDetailDesc action_flags mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetailDesc, default_sound_id) == 0x4CU, "AnimPoseDetailDesc default_sound_id mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetailDesc, primary) == 0x54U, "AnimPoseDetailDesc primary mismatch");
STATIC_ASSERT(offsetof(AnimPoseDetailDesc, secondary) == 0x68U, "AnimPoseDetailDesc secondary mismatch");

/* Actor instance view used by pose state setup, enter, and update callbacks. */
typedef struct AnimPoseActor {
    u32 pad_00;         /* 0x00: unreferenced padding */
    s32 pos_x;               /* 0x04: actor X position */
    s32 pos_y;               /* 0x08: actor Y position */
    s32 pos_z;               /* 0x0C: actor Z position */
    u32 pad_10;         /* 0x10: unreferenced padding */
    AnimPoseDetailDesc *desc;/* 0x14: pointer to actor pose/effect descriptor */
    u32 pad_18[50];     /* 0x18: unreferenced padding */
    u32 status_flags;        /* 0xE0: actor status flag mask */
    u32 pad_e4[43];     /* 0xE4: unreferenced padding */
    f32 pose_timer;          /* 0x190: elapsed pose timer compared against 7.5f */
    u32 pad_194[68];    /* 0x194: unreferenced padding */
    s32 counter_2a4;         /* 0x2A4: reset to 0 on entering state 0xCC */
} AnimPoseActor;

#endif /* ANIM_POSE_STATE_TABLES_H */
