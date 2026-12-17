#ifndef WORLD_TARGET_LOS_FOV_ACQUISITION_H
#define WORLD_TARGET_LOS_FOV_ACQUISITION_H

#include "common.h"
#include "types/swarm_structs.h"

/* Actor descriptor kind values and special subtype IDs. */
#define WORLD_EVT_ACTOR_KIND_PLAYER         1
#define WORLD_EVT_ACTOR_KIND_ALT            4
#define WORLD_EVT_ACTOR_KIND_DIRECT         5
#define WORLD_EVT_ACTOR_KIND_SKIP_SEARCH    0x0E

#define WORLD_EVT_ACTOR_SUBKIND_SPECIAL     2U
#define WORLD_EVT_ACTOR_TYPE_ANCHOR_A       0x00CBU
#define WORLD_EVT_ACTOR_TYPE_ANCHOR_B       0x00D6U
#define WORLD_EVT_ACTOR_TYPE_ANCHOR_C       0x00F3U

/* Actor runtime bitflags tested during target acquisition. */
#define WORLD_EVT_ACTOR_FLAG_SPECIAL_MASK   0x00000300U
#define WORLD_EVT_ACTOR_FLAG_SLOT_OWNER     0x00300000U

/* Actor descriptor tier filter bitmasks on WorldEvtActorDesc. */
#define WORLD_EVT_TIER_FLAG_0               0x00000040U
#define WORLD_EVT_TIER_FLAG_1               0x00000080U
#define WORLD_EVT_TIER_FLAG_2               0x00000100U
#define WORLD_EVT_TIER_MASK_0               0x001FU
#define WORLD_EVT_TIER_MASK_1               0x03E0U
#define WORLD_EVT_TIER_MASK_2               0x7C00U

/* Target tier identifiers stored on WorldEvtPoseState::target_tier_143. */
#define WORLD_EVT_TIER_GROUND               0
#define WORLD_EVT_TIER_AIR                  1
#define WORLD_EVT_TIER_WATER                2

/* Pose flags controlling periodic target refresh gating. */
#define WORLD_EVT_POSE_FLAG_HOLD_NAV_TGT    0x20000000U
#define WORLD_EVT_POSE_FLAG_HOLD_SIGHT_TGT  0x40000000U

/* Special state IDs and command opcodes checked during target dispatch. */
#define WORLD_EVT_STATE_ID_FLEE             6
#define WORLD_EVT_STATE_ID_CMD_OVERRIDE     0x0B
#define WORLD_EVT_STATE_ID_CMD_LOCK         0x44
#define WORLD_EVT_MODE_SLOT_CMD_LOCK        2

#define WORLD_EVT_CMD_OP_PENDING_A          1U
#define WORLD_EVT_CMD_OP_ACTIVE_A           2U
#define WORLD_EVT_CMD_OP_PENDING_B          3U
#define WORLD_EVT_CMD_OP_ACTIVE_B           4U
#define WORLD_EVT_WAYPOINT_FLAG_HAS_YAW     0x0001U

/* Slot mode flags and global command range limits. */
#define WORLD_EVT_SLOT_STATE_IGNORE         1
#define WORLD_EVT_SLOT_FLAG_STEALTH         0x00000080U
#define WORLD_EVT_CORECMD_MIN_ALLOW         10
#define WORLD_EVT_CORECMD_MAX_ALLOW         15

/* Navigation target selection modes returned by WorldEvt_Update_0018. */
#define WORLD_EVT_NAV_TARGET_DEFAULT        0
#define WORLD_EVT_NAV_TARGET_FLEE           1
#define WORLD_EVT_NAV_TARGET_PRIMARY        2
#define WORLD_EVT_NAV_TARGET_HOME           3
#define WORLD_EVT_NAV_TARGET_COMMAND        4
#define WORLD_EVT_NAV_TARGET_DIRECT         5
#define WORLD_EVT_NAV_TARGET_SELF           6
#define WORLD_EVT_NAV_TARGET_STANDOFF       7
#define WORLD_EVT_NAV_TARGET_LOCKED         8
#define WORLD_EVT_NAV_TARGET_GLOBAL         9
#define WORLD_EVT_NAV_TARGET_FALLBACK       10

/* Numeric vision, standoff, and steering constants from original .rodata. */
#define WORLD_EVT_DIST_MAX_SQ               3.4028234663852886e+38f
#define WORLD_EVT_OVERRIDE_FOV              6.265732765197754f
#define WORLD_EVT_DEFAULT_SIGHT_RANGE       6144.0f
#define WORLD_EVT_DEFAULT_HORIZ_FOV         2.4434611797332764f
#define WORLD_EVT_DEFAULT_VERT_FOV          1.832595944404602f
#define WORLD_EVT_STEALTH_FOV_SCALE         0.75f
#define WORLD_EVT_STEALTH_RANGE_SCALE       0.5f
#define WORLD_EVT_LOS_HEIGHT_RATIO          0.75f
#define WORLD_EVT_STANDOFF_MARGIN           51.19999694824219f
#define WORLD_EVT_PRIMARY_STANDOFF_PAD      102.39999389648438f
#define WORLD_EVT_EYE_HEIGHT_RATIO          0.9
#define WORLD_EVT_STEER_LOOKAHEAD_SCALE     1.5f
#define WORLD_EVT_MAX_CANDIDATES            128
#define WORLD_EVT_ACTOR_HEADER_WORDS        16
#define WORLD_EVT_ALERT_NOTIFY_KIND         3

/* Actor descriptor metadata pointed to by actor->desc_14. */
typedef struct WorldEvtActorDesc {
    s32 kind_00;           /* 0x00: actor class kind ID */
    u8 pad_04[0x3CU]; /* 0x04: unreferenced padding */
    f32 sight_range_40;    /* 0x40: maximum detection range */
    f32 horiz_fov_44;      /* 0x44: horizontal vision cone angle in radians */
    f32 vert_fov_48;       /* 0x48: vertical vision cone angle in radians */
    u8 pad_4c[0x08U]; /* 0x4C: unreferenced padding */
    u32 tier_flags_54;     /* 0x54: per-tier RenderSet_Update_0048 enable bits */
    u8 pad_58[0x18U]; /* 0x58: unreferenced padding */
    u8 sub_kind_70;        /* 0x70: secondary actor descriptor category */
    u8 pad_71[0x33U]; /* 0x71: unreferenced padding */
    u16 tier_mask_a4;      /* 0xA4: per-tier RenderSet_Calc_0049 enable masks */
} WorldEvtActorDesc;

STATIC_ASSERT(offsetof(WorldEvtActorDesc, sight_range_40) == 0x40U,
              "WorldEvtActorDesc sight_range_40 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorDesc, horiz_fov_44) == 0x44U,
              "WorldEvtActorDesc horiz_fov_44 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorDesc, vert_fov_48) == 0x48U,
              "WorldEvtActorDesc vert_fov_48 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorDesc, tier_flags_54) == 0x54U,
              "WorldEvtActorDesc tier_flags_54 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorDesc, sub_kind_70) == 0x70U,
              "WorldEvtActorDesc sub_kind_70 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorDesc, tier_mask_a4) == 0xA4U,
              "WorldEvtActorDesc tier_mask_a4 mismatch");

/* First 0x40 bytes of an actor record saved/restored around LOS raycasts. */
typedef struct WorldEvtActorHeader {
    u32 words[WORLD_EVT_ACTOR_HEADER_WORDS]; /* 0x00..0x3F: raw actor prefix snapshot */
} WorldEvtActorHeader;

STATIC_ASSERT(sizeof(WorldEvtActorHeader) == 0x40U,
              "WorldEvtActorHeader size mismatch");

/* Actor instance fields accessed during target search and dispatch. */
typedef struct WorldEvtActor {
    u32 pad_00;        /* 0x00: unreferenced padding */
    Vec3f pos;              /* 0x04..0x0F: world position */
    s32 surface_10;         /* 0x10: current nav surface handle */
    WorldEvtActorDesc *desc_14; /* 0x14: actor descriptor pointer */
    u8 pad_18[0x44U];  /* 0x18: unreferenced padding */
    f32 yaw_5c;             /* 0x5C: heading yaw angle in radians */
    f32 offset_y_60;        /* 0x60: vertical origin offset */
    u8 pad_64[0x60U];  /* 0x64: unreferenced padding */
    u16 type_c4;            /* 0xC4: actor subtype identifier */
    u8 pad_c6[0x1AU];  /* 0xC6: unreferenced padding */
    u32 flags_e0;           /* 0xE0: actor runtime flags */
    u8 pad_e4[0x6CU];  /* 0xE4: unreferenced padding */
    s32 alert_val_150;      /* 0x150: negative triggers RenderSet_Calc_0047 lookup */
    u8 pad_154[0x33U]; /* 0x154: unreferenced padding */
    s8 sight_override_187;  /* 0x187: nonzero uses wide 360-degree vision override */
    u8 pad_188[0x34U]; /* 0x188: unreferenced padding */
    void *owner_1bc;        /* 0x1BC: owner/profile proxy for ActorSlot_Calc_0032 */
    u8 pad_1c0[0xB4U]; /* 0x1C0: unreferenced padding */
    s32 target_block_274;   /* 0x274: zero allows AnimPose_Get_0133 fallback target */
    u8 pad_278[0x18U]; /* 0x278: unreferenced padding */
    s8 mode_slots_290[3];   /* 0x290..0x292: per-slot behavior mode tags */
    s8 mode_index_293;      /* 0x293: active index into mode_slots_290 */
    u8 pad_294[0x37CU]; /* 0x294: unreferenced padding */
    s16 slot_state_610;     /* 0x610: player/slot posture state index */
} WorldEvtActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtActor, pos) == 0x04U, "WorldEvtActor pos mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, surface_10) == 0x10U, "WorldEvtActor surface_10 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, desc_14) == 0x14U, "WorldEvtActor desc_14 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, yaw_5c) == 0x5CU, "WorldEvtActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, offset_y_60) == 0x60U, "WorldEvtActor offset_y_60 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, type_c4) == 0xC4U, "WorldEvtActor type_c4 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, flags_e0) == 0xE0U, "WorldEvtActor flags_e0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, alert_val_150) == 0x150U, "WorldEvtActor alert_val_150 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, sight_override_187) == 0x187U,
              "WorldEvtActor sight_override_187 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, owner_1bc) == 0x1BCU, "WorldEvtActor owner_1bc mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, target_block_274) == 0x274U,
              "WorldEvtActor target_block_274 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, mode_slots_290) == 0x290U,
              "WorldEvtActor mode_slots_290 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, mode_index_293) == 0x293U,
              "WorldEvtActor mode_index_293 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, slot_state_610) == 0x610U,
              "WorldEvtActor slot_state_610 mismatch");
#endif

/* Pose/navigation controller block passed as p2 across world event helpers. */
typedef struct WorldEvtPoseState {
    u32 flags_00;                /* 0x00: status and target-hold flags */
    u8 pad_04[0x30U];       /* 0x04: unreferenced padding */
    s8 requested_state_34;       /* 0x34: requested state ID */
    u8 pad_35[0x02U];       /* 0x35: unreferenced padding */
    s8 alert_flag_37;            /* 0x37: nonzero marks alert/combat engagement */
    u8 pad_38[0x34U];       /* 0x38: unreferenced padding */
    WorldEvtActor *primary_target_6c; /* 0x6C: primary target actor pointer */
    Vec3f goal_offset_70;        /* 0x70..0x7B: additive world goal offset */
    WorldEvtActor *forced_target_7c; /* 0x7C: forced override target actor */
    f32 forced_timer_80;         /* 0x80: forced target timer */
    WorldEvtActor *ref_actor_84; /* 0x84: sight/reference target actor */
    s32 excluded_poly_88;        /* 0x88: excluded nav poly handle */
    WorldEvtActor *nav_target_8c;/* 0x8C: active navigation target actor */
    f32 goal_yaw_90;             /* 0x90: computed navigation heading yaw */
    f32 goal_y_94;               /* 0x94: computed navigation goal elevation */
    SwarmCommandPacket cmd_98;   /* 0x98..0x9B: active command packet */
    u32 pad_9c;             /* 0x9C: unreferenced padding */
    f32 home_yaw_a0;             /* 0xA0: home facing yaw angle */
    Vec3f anchor_pos_a4;         /* 0xA4..0xAF: alternate anchor position */
    u32 pad_b0;             /* 0xB0: unreferenced padding */
    Vec3f home_pos_b4;           /* 0xB4..0xBF: home/anchor world position */
    s32 home_surface_c0;         /* 0xC0: home/anchor nav surface handle */
    u8 pad_c4[0x0EU];       /* 0xC4: unreferenced padding */
    s8 update_slot_d2;           /* 0xD2: frame-slot index for periodic refresh */
    u8 pad_d3[0x09U];       /* 0xD3: unreferenced padding */
    Vec3f locked_pos_dc;         /* 0xDC..0xE7: locked waypoint position */
    s32 locked_surface_e8;       /* 0xE8: locked waypoint nav surface handle */
    Vec3f fallback_pos_ec;       /* 0xEC..0xF7: fallback waypoint position */
    s32 fallback_surface_f8;     /* 0xF8: fallback waypoint nav surface handle */
    u8 pad_fc[0x47U];       /* 0xFC: unreferenced padding */
    s8 target_tier_143;          /* 0x143: actor movement/target tier (0/1/2) */
} WorldEvtPoseState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtPoseState, requested_state_34) == 0x34U,
              "WorldEvtPoseState requested_state_34 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, alert_flag_37) == 0x37U,
              "WorldEvtPoseState alert_flag_37 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, primary_target_6c) == 0x6CU,
              "WorldEvtPoseState primary_target_6c mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, goal_offset_70) == 0x70U,
              "WorldEvtPoseState goal_offset_70 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, forced_target_7c) == 0x7CU,
              "WorldEvtPoseState forced_target_7c mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, ref_actor_84) == 0x84U,
              "WorldEvtPoseState ref_actor_84 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, nav_target_8c) == 0x8CU,
              "WorldEvtPoseState nav_target_8c mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, goal_yaw_90) == 0x90U,
              "WorldEvtPoseState goal_yaw_90 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, goal_y_94) == 0x94U,
              "WorldEvtPoseState goal_y_94 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, cmd_98) == 0x98U,
              "WorldEvtPoseState cmd_98 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, home_yaw_a0) == 0xA0U,
              "WorldEvtPoseState home_yaw_a0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, anchor_pos_a4) == 0xA4U,
              "WorldEvtPoseState anchor_pos_a4 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, home_pos_b4) == 0xB4U,
              "WorldEvtPoseState home_pos_b4 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, home_surface_c0) == 0xC0U,
              "WorldEvtPoseState home_surface_c0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, update_slot_d2) == 0xD2U,
              "WorldEvtPoseState update_slot_d2 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, locked_pos_dc) == 0xDCU,
              "WorldEvtPoseState locked_pos_dc mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, locked_surface_e8) == 0xE8U,
              "WorldEvtPoseState locked_surface_e8 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, fallback_pos_ec) == 0xECU,
              "WorldEvtPoseState fallback_pos_ec mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, fallback_surface_f8) == 0xF8U,
              "WorldEvtPoseState fallback_surface_f8 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, target_tier_143) == 0x143U,
              "WorldEvtPoseState target_tier_143 mismatch");
#endif

/* Waypoint payload returned by SwarmCommand_Dispatch. */
typedef struct WorldEvtCommandWaypoint {
    Vec3f pos;         /* 0x00..0x0B: destination position */
    s32 surface_0c;    /* 0x0C: destination nav surface handle */
    f32 facing_yaw_10; /* 0x10: optional facing yaw angle when bit 0 of flags_14 is set */
    u16 flags_14;      /* 0x14: waypoint behavior flags */
    u16 pad_16;   /* 0x16: unreferenced padding */
} WorldEvtCommandWaypoint;

STATIC_ASSERT(offsetof(WorldEvtCommandWaypoint, surface_0c) == 0x0CU,
              "WorldEvtCommandWaypoint surface_0c mismatch");
STATIC_ASSERT(offsetof(WorldEvtCommandWaypoint, facing_yaw_10) == 0x10U,
              "WorldEvtCommandWaypoint facing_yaw_10 mismatch");
STATIC_ASSERT(offsetof(WorldEvtCommandWaypoint, flags_14) == 0x14U,
              "WorldEvtCommandWaypoint flags_14 mismatch");

/* 0x18-byte player/slot posture descriptor entry in kWorldTable_0022. */
typedef struct WorldEvtSlotModeEntry {
    const u32 *flags_ptr_00; /* 0x00: pointer to posture visibility flag word */
    u8 pad_04[0x14U];   /* 0x04: unreferenced padding */
} WorldEvtSlotModeEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldEvtSlotModeEntry) == 0x18U,
              "WorldEvtSlotModeEntry size mismatch");
#endif

/* Raycast hit record overlaid on gRenderState_0085. */
typedef struct WorldEvtRaycastHit {
    void *hit_actor_00; /* 0x00: actor hit by RenderFx_Update_0078 */
} WorldEvtRaycastHit;

/* 0x44-byte resolved target & steering result written by Dispatch_0021 / Dispatch_0022. */
typedef struct WorldEvtTargetInfo {
    s32 nav_mode_00;        /* 0x00: navigation mode from WorldEvt_Update_0018 */
    WorldEvtActor *target_04; /* 0x04: resolved target actor pointer (or NULL) */
    f32 yaw_delta_08;       /* 0x08: signed yaw delta toward goal */
    Vec3f goal_pos_0c;      /* 0x0C..0x17: 3D goal position */
    Vec3f delta_3d_18;      /* 0x18..0x23: 3D offset (goal_pos - actor->pos) */
    f32 dist_3d_24;         /* 0x24: 3D distance to goal */
    Vec3f flat_goal_pos_28; /* 0x28..0x33: goal position flattened to Y = 0 */
    Vec3f delta_xz_34;      /* 0x34..0x3F: horizontal offset with Y = 0 */
    f32 dist_xz_40;         /* 0x40: horizontal distance to goal */
} WorldEvtTargetInfo;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldEvtTargetInfo) == 0x44U,
              "WorldEvtTargetInfo size mismatch");
STATIC_ASSERT(offsetof(WorldEvtTargetInfo, goal_pos_0c) == 0x0CU,
              "WorldEvtTargetInfo goal_pos_0c mismatch");
STATIC_ASSERT(offsetof(WorldEvtTargetInfo, dist_3d_24) == 0x24U,
              "WorldEvtTargetInfo dist_3d_24 mismatch");
STATIC_ASSERT(offsetof(WorldEvtTargetInfo, flat_goal_pos_28) == 0x28U,
              "WorldEvtTargetInfo flat_goal_pos_28 mismatch");
STATIC_ASSERT(offsetof(WorldEvtTargetInfo, dist_xz_40) == 0x40U,
              "WorldEvtTargetInfo dist_xz_40 mismatch");
#endif

#endif /* WORLD_TARGET_LOS_FOV_ACQUISITION_H */
