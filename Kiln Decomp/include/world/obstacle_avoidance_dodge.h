#ifndef WORLD_OBSTACLE_AVOIDANCE_DODGE_H
#define WORLD_OBSTACLE_AVOIDANCE_DODGE_H

#include "common.h"
#include "types/swarm_structs.h"

/* Actor runtime bitflags tested across steering, aim-cone, and update helpers. */
#define WORLD_EVT_ACTOR_FLAG_AVOID_OBSTACLES 0x00000200U
#define WORLD_EVT_ACTOR_FLAG_EXTRA_UPDATE    0x00010000U
#define WORLD_EVT_ACTOR_FLAG_SLOT_OWNER      0x00300000U

/* Owner proxy status flag required for player aim-cone dodge checks. */
#define WORLD_EVT_OWNER_FLAG_AIM_ACTIVE      0x00002000U

/* Surface hit flag bit tested after eye-level visibility raycasts. */
#define WORLD_EVT_SURFACE_FLAG_BLOCK         0x0002U

/* Actor descriptor kind IDs. */
#define WORLD_EVT_KIND_PRIMARY               1
#define WORLD_EVT_KIND_PRE_SYNC              2
#define WORLD_EVT_KIND_ALT                   4
#define WORLD_EVT_KIND_DESC_HP_A             7
#define WORLD_EVT_KIND_DESC_HP_B             13

/* World mode flag enabling hard-mode health scaling in WorldEvt_Calc_0027. */
#define WORLD_EVT_WORLD_MODE_HARD            0x20

/* Actor sub-state / AI-state gates checked in WorldEvt_Update_0024. */
#define WORLD_EVT_SUBSTATE_AIM_MIN           0x10CC
#define WORLD_EVT_AISTATE_AIM_ACTIVE         0x40

/* Steering, vision, and animation selection numeric constants from .rodata. */
#define WORLD_EVT_ACTOR_STRIDE               688U
#define WORLD_EVT_AVOID_MAX_STEPS            6
#define WORLD_EVT_AVOID_STEP_RAD             0.523598849773407f
#define WORLD_EVT_AVOID_MARGIN_RAD           0.2617994248867035f
#define WORLD_EVT_PI_RAD                     3.1415927410125732f
#define WORLD_EVT_SIDE_ANGLE_MIN_RAD         1.2217305898666382f
#define WORLD_EVT_SIDE_ANGLE_MAX_RAD         1.9198623895645142f
#define WORLD_EVT_EYE_HEIGHT_RATIO_AIM       0.9
#define WORLD_EVT_EYE_HEIGHT_RATIO_LOS       0.8
#define WORLD_EVT_EYE_HEIGHT_RATIO_SIGHT     0.75f
#define WORLD_EVT_HALF_CONE_SCALE            0.5
#define WORLD_EVT_DEFAULT_STAT_B             100.0f
#define WORLD_EVT_DEFAULT_STAT_C             128.0f
#define WORLD_EVT_HARD_STAT_C                255.0f
#define WORLD_EVT_HARD_HEALTH_SCALE          1.5
#define WORLD_EVT_STEER_LOOKAHEAD_SCALE      1.5f
#define WORLD_EVT_ANIM_POOL_WEIGHT           10
#define WORLD_EVT_TARGET_INFO_KIND_DEFAULT   3
#define WORLD_EVT_ACTOR_HEADER_WORDS         16

typedef void (*WorldEvtUpdateFn)(void *actor, void *state);

/* Frame delta timing view overlaid on kCameraTable_0008. */
typedef struct WorldEvtCameraTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 delta_time;  /* 0x04: per-frame step delta */
} WorldEvtCameraTiming;

STATIC_ASSERT(offsetof(WorldEvtCameraTiming, delta_time) == 0x04U,
              "WorldEvtCameraTiming delta_time mismatch");

/* Raycast hit actor record overlaid on gRenderState_0085. */
typedef struct WorldEvtRaycastHit {
    void *hit_actor_00; /* 0x00: actor hit by RenderFx_Update_0078 / ActorFx_Update_0002 */
} WorldEvtRaycastHit;

/* Global world difficulty/mode record overlaid on gWorldState_0094. */
typedef struct WorldEvtWorldMode {
    s32 mode_00; /* 0x00: active world mode/difficulty value */
} WorldEvtWorldMode;

/* Surface hit record pointed to by gAnimState_0034 and gAnimState_0036. */
typedef struct WorldEvtSurfaceHit {
    u16 pad_00; /* 0x00: unreferenced padding */
    u16 flags_02;    /* 0x02: collision surface flags */
} WorldEvtSurfaceHit;

STATIC_ASSERT(offsetof(WorldEvtSurfaceHit, flags_02) == 0x02U,
              "WorldEvtSurfaceHit flags_02 mismatch");

/* First 0x40 bytes of an actor saved and restored across LOS raycasts. */
typedef struct WorldEvtActorHeader {
    u32 words[WORLD_EVT_ACTOR_HEADER_WORDS]; /* 0x00..0x3F: raw actor prefix snapshot */
} WorldEvtActorHeader;

STATIC_ASSERT(sizeof(WorldEvtActorHeader) == 0x40U,
              "WorldEvtActorHeader size mismatch");

/* Actor descriptor metadata pointed to by actor->desc_14. */
typedef struct WorldEvtActorDesc {
    s32 kind_00;           /* 0x00: actor class kind ID */
    u8 pad_04[0x3CU]; /* 0x04: unreferenced padding */
    s16 base_health_40;    /* 0x40: base health value for descriptor-driven kinds */
} WorldEvtActorDesc;

STATIC_ASSERT(offsetof(WorldEvtActorDesc, base_health_40) == 0x40U,
              "WorldEvtActorDesc base_health_40 mismatch");

/* Slot-owner proxy structure pointed to by actor->owner_1bc. */
typedef struct WorldEvtOwnerProxy {
    u8 pad_00[0x5C0U];  /* 0x00: unreferenced padding */
    s16 slot_id_5c0;         /* 0x5C0: active weapon/slot identifier */
    u8 pad_5c2[0xAAU];  /* 0x5C2: unreferenced padding */
    u32 flags_66c;           /* 0x66C: owner combat/aim state flags */
} WorldEvtOwnerProxy;

STATIC_ASSERT(offsetof(WorldEvtOwnerProxy, slot_id_5c0) == 0x5C0U,
              "WorldEvtOwnerProxy slot_id_5c0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtOwnerProxy, flags_66c) == 0x66CU,
              "WorldEvtOwnerProxy flags_66c mismatch");

/* Actor instance fields accessed by obstacle_avoidance_dodge functions. */
typedef struct WorldEvtActor {
    u32 pad_00;             /* 0x00: unreferenced padding */
    Vec3f pos;                   /* 0x04..0x0F: world position */
    u32 pad_10;             /* 0x10: unreferenced padding */
    WorldEvtActorDesc *desc_14;  /* 0x14: actor descriptor pointer */
    u8 pad_18[0x44U];       /* 0x18: unreferenced padding */
    f32 yaw_5c;                  /* 0x5C: heading yaw angle in radians */
    f32 offset_y_60;             /* 0x60: vertical origin offset */
    u8 pad_64[0x7CU];       /* 0x64: unreferenced padding */
    u32 flags_e0;                /* 0xE0: actor runtime flags */
    u8 pad_e4[0x98U];       /* 0xE4: unreferenced padding */
    s32 active_17c;              /* 0x17C: nonzero when actor update is active */
    u32 pad_180;            /* 0x180: unreferenced padding */
    s8 ai_state_184;             /* 0x184: AI state identifier */
    u8 pad_185[0x37U];      /* 0x185: unreferenced padding */
    WorldEvtOwnerProxy *owner_1bc; /* 0x1BC: slot-owner proxy pointer */
    u8 pad_1c0[0x5CU];      /* 0x1C0: unreferenced padding */
    s16 sub_state_21c;           /* 0x21C: actor sub-state / weapon readiness value */
} WorldEvtActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtActor, pos) == 0x04U, "WorldEvtActor pos mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, desc_14) == 0x14U, "WorldEvtActor desc_14 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, yaw_5c) == 0x5CU, "WorldEvtActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, offset_y_60) == 0x60U, "WorldEvtActor offset_y_60 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, flags_e0) == 0xE0U, "WorldEvtActor flags_e0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, active_17c) == 0x17CU, "WorldEvtActor active_17c mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, ai_state_184) == 0x184U, "WorldEvtActor ai_state_184 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, owner_1bc) == 0x1BCU, "WorldEvtActor owner_1bc mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, sub_state_21c) == 0x21CU, "WorldEvtActor sub_state_21c mismatch");
#endif

/* Active looping sound handle tracked on WorldEvtPoseState::sound_handle_fc. */
typedef struct WorldEvtSoundHandle {
    u32 pad_00[3]; /* 0x00: unreferenced padding */
    s32 sound_id_0c;    /* 0x0C: active sound ID (-1 triggers cleanup) */
} WorldEvtSoundHandle;

STATIC_ASSERT(offsetof(WorldEvtSoundHandle, sound_id_0c) == 0x0CU,
              "WorldEvtSoundHandle sound_id_0c mismatch");

/* Actor pose/event controller state block. */
typedef struct WorldEvtPoseState {
    u32 pad_00;                     /* 0x00: unreferenced padding */
    s32 health_04;                       /* 0x04: current health (24.8 fixed-point) */
    s32 max_health_08;                   /* 0x08: maximum health (24.8 fixed-point) */
    s32 slot_0c;                         /* 0x0C: status/slot index (-1 when unset) */
    s8 stat_10;                          /* 0x10: primary stat byte from spawn desc */
    s8 sub_byte_11;                      /* 0x11: secondary tag byte from spawn desc */
    u8 pad_12[0x2EU];               /* 0x12: unreferenced padding */
    f32 elapsed_time_40;                 /* 0x40: accumulated frame time */
    u32 pad_44;                     /* 0x44: unreferenced padding */
    Vec3f prev_pos_48;                   /* 0x48..0x53: previous-frame world position */
    Vec3f curr_pos_54;                   /* 0x54..0x5F: current-frame world position */
    f32 prev_yaw_60;                     /* 0x60: previous-frame heading yaw */
    u8 pad_64[0x18U];               /* 0x64: unreferenced padding */
    s32 forced_target_7c;                /* 0x7C: forced override target handle */
    f32 forced_timer_80;                 /* 0x80: forced target countdown timer */
    s32 ref_actor_84;                    /* 0x84: primary reference target handle */
    u32 pad_88;                     /* 0x88: unreferenced padding */
    s32 nav_target_8c;                   /* 0x8C: secondary navigation target handle */
    u8 pad_90[0x40U];               /* 0x90: unreferenced padding */
    s8 stat_d0;                          /* 0xD0: difficulty/aggression stat byte */
    u8 skip_frames_d1;                   /* 0xD1: remaining update-skip frames */
    u8 pad_d2[0x2AU];               /* 0xD2: unreferenced padding */
    WorldEvtSoundHandle *sound_handle_fc;/* 0xFC: active sound handle */
    WorldEvtUpdateFn update_cb_100;      /* 0x100: optional per-frame state callback */
} WorldEvtPoseState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtPoseState, health_04) == 0x04U, "WorldEvtPoseState health_04 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, max_health_08) == 0x08U, "WorldEvtPoseState max_health_08 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, slot_0c) == 0x0CU, "WorldEvtPoseState slot_0c mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, stat_10) == 0x10U, "WorldEvtPoseState stat_10 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, sub_byte_11) == 0x11U, "WorldEvtPoseState sub_byte_11 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, elapsed_time_40) == 0x40U,
              "WorldEvtPoseState elapsed_time_40 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, prev_pos_48) == 0x48U, "WorldEvtPoseState prev_pos_48 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, curr_pos_54) == 0x54U, "WorldEvtPoseState curr_pos_54 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, prev_yaw_60) == 0x60U, "WorldEvtPoseState prev_yaw_60 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, forced_target_7c) == 0x7CU,
              "WorldEvtPoseState forced_target_7c mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, forced_timer_80) == 0x80U,
              "WorldEvtPoseState forced_timer_80 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, ref_actor_84) == 0x84U,
              "WorldEvtPoseState ref_actor_84 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, nav_target_8c) == 0x8CU,
              "WorldEvtPoseState nav_target_8c mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, stat_d0) == 0xD0U, "WorldEvtPoseState stat_d0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, skip_frames_d1) == 0xD1U,
              "WorldEvtPoseState skip_frames_d1 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, sound_handle_fc) == 0xFCU,
              "WorldEvtPoseState sound_handle_fc mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, update_cb_100) == 0x100U,
              "WorldEvtPoseState update_cb_100 mismatch");
#endif

/* Five-word event payload initialized by WorldEvt_Get_0026. */
typedef struct WorldEvtPacket {
    s32 kind_00;   /* 0x00: event kind or header word */
    s32 param0_04; /* 0x04: primary parameter (e.g. damage) */
    s32 param1_08; /* 0x08: secondary parameter / flags */
    s32 param2_0c; /* 0x0C: source/target handle or extra param */
    s32 param3_10; /* 0x10: auxiliary parameter */
} WorldEvtPacket;

STATIC_ASSERT(sizeof(WorldEvtPacket) == 0x14U, "WorldEvtPacket size mismatch");

/* Spawn configuration block read by WorldEvt_Calc_0027. */
typedef struct WorldEvtSpawnDesc {
    s32 kind_00;           /* 0x00: spawn descriptor class kind */
    u8 pad_04[0x0EU]; /* 0x04: unreferenced padding */
    s8 sub_byte_12;        /* 0x12: tag byte copied to pose state */
    u8 pad_13[0x05U]; /* 0x13: unreferenced padding */
    u32 health_18;         /* 0x18: unsigned base health count */
    u8 pad_1c[0x30U]; /* 0x1C: unreferenced padding */
    u8 stat_4c;            /* 0x4C: byte copied to pose state stat_d0 */
    u8 stat_4d;            /* 0x4D: byte copied to pose state stat_10 */
} WorldEvtSpawnDesc;

STATIC_ASSERT(offsetof(WorldEvtSpawnDesc, sub_byte_12) == 0x12U,
              "WorldEvtSpawnDesc sub_byte_12 mismatch");
STATIC_ASSERT(offsetof(WorldEvtSpawnDesc, health_18) == 0x18U,
              "WorldEvtSpawnDesc health_18 mismatch");
STATIC_ASSERT(offsetof(WorldEvtSpawnDesc, stat_4c) == 0x4CU,
              "WorldEvtSpawnDesc stat_4c mismatch");
STATIC_ASSERT(offsetof(WorldEvtSpawnDesc, stat_4d) == 0x4DU,
              "WorldEvtSpawnDesc stat_4d mismatch");

/* 0x3C-byte frame-to-frame motion delta filled by WorldEvt_Update_0029. */
typedef struct WorldEvtMotionDelta {
    Vec3f delta_3d; /* 0x00..0x0B: 3D position displacement */
    Vec3f dir_3d;   /* 0x0C..0x17: normalized 3D displacement */
    f32 dist_3d;    /* 0x18: 3D displacement magnitude */
    Vec3f delta_xz; /* 0x1C..0x27: horizontal displacement (Y = 0) */
    Vec3f dir_xz;   /* 0x28..0x33: normalized horizontal displacement */
    f32 dist_xz;    /* 0x34: horizontal displacement magnitude */
    f32 yaw_delta;  /* 0x38: heading yaw delta */
} WorldEvtMotionDelta;

STATIC_ASSERT(sizeof(WorldEvtMotionDelta) == 0x3CU, "WorldEvtMotionDelta size mismatch");
STATIC_ASSERT(offsetof(WorldEvtMotionDelta, dist_3d) == 0x18U,
              "WorldEvtMotionDelta dist_3d mismatch");
STATIC_ASSERT(offsetof(WorldEvtMotionDelta, dist_xz) == 0x34U,
              "WorldEvtMotionDelta dist_xz mismatch");
STATIC_ASSERT(offsetof(WorldEvtMotionDelta, yaw_delta) == 0x38U,
              "WorldEvtMotionDelta yaw_delta mismatch");

/* Bitmask-to-animation entry in tables scanned by WorldEvt_Update_0030. */
typedef struct WorldEvtAnimEntry {
    s32 mask;    /* 0x00: bitmask (-1 terminates table, 0 stops if pool non-empty) */
    s32 anim_id; /* 0x04: animation/event identifier */
} WorldEvtAnimEntry;

STATIC_ASSERT(sizeof(WorldEvtAnimEntry) == 0x08U, "WorldEvtAnimEntry size mismatch");

/* Weighted selection entry compatible with ActorFx_Stub_0074 / 0075 / 0076. */
typedef struct WorldEvtWeightedItem {
    s16 item_id; /* 0x00: candidate ID */
    s16 weight;  /* 0x02: relative selection weight */
} WorldEvtWeightedItem;

STATIC_ASSERT(sizeof(WorldEvtWeightedItem) == 0x04U, "WorldEvtWeightedItem size mismatch");

/* 0x68-byte weighted random selection pool for WorldEvt_Update_0030. */
typedef struct WorldEvtWeightedPool {
    s16 count;                        /* 0x00: number of populated items */
    WorldEvtWeightedItem entries[25]; /* 0x02..0x65: candidate slots + sentinel slot */
    s16 end_sentinel;                 /* 0x66: trailing alignment/sentinel slot */
} WorldEvtWeightedPool;

STATIC_ASSERT(sizeof(WorldEvtWeightedPool) == 0x68U, "WorldEvtWeightedPool size mismatch");

/* 0x44-byte target & steering result initialized by WorldEvt_Update_0036. */
typedef struct WorldEvtTargetInfo {
    s32 nav_mode_00;  /* 0x00: navigation mode (default 3) */
    s32 target_04;    /* 0x04: target handle (0 when unpopulated) */
    f32 yaw_delta_08; /* 0x08: signed yaw delta toward goal */
    Vec3f goal_pos_0c;/* 0x0C..0x17: 3D goal position */
    Vec3f delta_3d_18;/* 0x18..0x23: 3D offset */
    f32 dist_3d_24;   /* 0x24: 3D distance */
    Vec3f flat_pos_28;/* 0x28..0x33: goal position flattened to Y = 0 */
    Vec3f delta_xz_34;/* 0x34..0x3F: horizontal offset */
    f32 dist_xz_40;   /* 0x40: horizontal distance */
} WorldEvtTargetInfo;

STATIC_ASSERT(sizeof(WorldEvtTargetInfo) == 0x44U, "WorldEvtTargetInfo size mismatch");
STATIC_ASSERT(offsetof(WorldEvtTargetInfo, flat_pos_28) == 0x28U,
              "WorldEvtTargetInfo flat_pos_28 mismatch");

/* 0x88-byte paired target info block updated by WorldEvt_Update_0036. */
typedef struct WorldEvtTargetPair {
    WorldEvtTargetInfo primary;   /* 0x00..0x43: primary sight/reference target info */
    WorldEvtTargetInfo secondary; /* 0x44..0x87: secondary navigation target info */
} WorldEvtTargetPair;

STATIC_ASSERT(sizeof(WorldEvtTargetPair) == 0x88U, "WorldEvtTargetPair size mismatch");
STATIC_ASSERT(offsetof(WorldEvtTargetPair, secondary) == 0x44U,
              "WorldEvtTargetPair secondary mismatch");

#endif /* WORLD_OBSTACLE_AVOIDANCE_DODGE_H */
