#ifndef WORLD_ACTOR_HAZARD_VISION_NAV_H
#define WORLD_ACTOR_HAZARD_VISION_NAV_H

#include "common.h"
#include "types/swarm_structs.h"

/* Pose status flag bits maintained on WorldEvtPoseState::flags_00. */
#define WORLD_EVT_POSE_FLAG_CYCLE_DONE      0x00000001U
#define WORLD_EVT_POSE_FLAG_SUBMERGED       0x00000080U
#define WORLD_EVT_POSE_FLAG_ABOVE_WATER     0x00000100U
#define WORLD_EVT_POSE_FLAG_WADING          0x00000200U
#define WORLD_EVT_POSE_FLAG_ZONE_WATER_ALT  0x00000400U
#define WORLD_EVT_POSE_FLAG_ZONE_SPECIAL    0x00000800U
#define WORLD_EVT_POSE_FLAG_SURFACE_FX      0x00001000U
#define WORLD_EVT_POSE_FLAG_SURFACE_NEAR_A  0x00002000U
#define WORLD_EVT_POSE_FLAG_SURFACE_NEAR_B  0x00004000U
#define WORLD_EVT_POSE_FLAG_ENV_CLEAR_MASK  0x00007F80U
#define WORLD_EVT_POSE_FLAG_HAZARD_ACTIVE   0x00008000U
#define WORLD_EVT_POSE_FLAG_HAZARD_IMMUNE   0x000C0000U

/* Surface bitflags tested on WorldEvtSurface::flags_02. */
#define WORLD_EVT_SURF_FLAG_LIQUID          0x0001U
#define WORLD_EVT_SURF_FLAG_FX              0x0010U
#define WORLD_EVT_SURF_FLAG_NEAR_B          0x0080U
#define WORLD_EVT_SURF_FLAG_NEAR_A          0x0100U

/* Zone descriptor flags tested on WorldEvtZoneInfo::flags_44 / flags_54. */
#define WORLD_EVT_ZONE_FLAG_HAZARD          0x00080000U
#define WORLD_EVT_ZONE_FLAG_HAZARD_ALT      0x00400000U
#define WORLD_EVT_ZONE_FLAG_SPECIAL         0x01000000U
#define WORLD_EVT_ZONE_FLAG_WATER_ALT       0x20000000U
#define WORLD_EVT_ZONE_SUBFLAG_PLAYER_SKIP  0x0004U

/* Actor flags and state-entry flags. */
#define WORLD_EVT_ACTOR_FLAG_SCENE_MODE4    0x00000100U
#define WORLD_EVT_ACTOR_FLAG_HEIGHT_PROFILE 0x00300000U
#define WORLD_EVT_ACTOR_FLAG_FORCE_CYCLE    0x08000000U
#define WORLD_EVT_ACTOR_STATUS_KEEP_MASK    0x00000022U

#define WORLD_EVT_STATE_FLAG_STOP_VEL       0x00000004U
#define WORLD_EVT_STATE_FLAG_RAW_SPEED      0x00000010U
#define WORLD_EVT_STATE_FLAG_IGNORE_GLOBAL  0x00080000U
#define WORLD_EVT_STATE_FLAG_DIRECT_MOVE    0x00100000U

/* Scene registry modes tested by WorldEvt_Update_0016. */
#define WORLD_EVT_SCENE_MODE_LOCKED         2
#define WORLD_EVT_SCENE_MODE_MARK_ACTOR     4

/* Actor descriptor kind values and special target type IDs. */
#define WORLD_EVT_ACTOR_KIND_PLAYER         1
#define WORLD_EVT_ACTOR_KIND_ALT            4
#define WORLD_EVT_ACTOR_KIND_DIRECT         5
#define WORLD_EVT_TARGET_TYPE_STANDOFF      0x064FU

/* Special state IDs checked during navigation mode selection. */
#define WORLD_EVT_STATE_ID_FLEE             6
#define WORLD_EVT_STATE_ID_CMD_LOCK         0x44
#define WORLD_EVT_MODE_SLOT_CMD_LOCK        2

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

/* Numeric thresholds and timing constants from original .rodata. */
#define WORLD_EVT_SURFACE_PROXIMITY         15.359999656677246
#define WORLD_EVT_HAZARD_TIME_SCALE         0.06666666666666667
#define WORLD_EVT_HAZARD_PARAM_BITS         0x41CCCCCC
#define WORLD_EVT_HAZARD_EVT_FLAG_BASE      0x00100000
#define WORLD_EVT_HAZARD_EVT_FLAG_ALT       0x01100000
#define WORLD_EVT_EYE_HEIGHT_RATIO          0.9
#define WORLD_EVT_HALF_ANGLE_SCALE          0.5
#define WORLD_EVT_STANDOFF_MARGIN           51.19999694824219f
#define WORLD_EVT_STEP_HEIGHT_OFFSET        51.19999694824219f
#define WORLD_EVT_PI                        3.1415927410125732f

typedef void (*WorldEvtStateEnterFn)(void *actor, void *pose);
typedef s32 (*WorldEvtAnimSelectFn)(void *actor, void *pose);

/* Dummy tag struct used to encode boolean status returns for void *-typed APIs. */
typedef struct WorldEvtStatusTag {
    u8 unused_byte;
} WorldEvtStatusTag;

/* Frame delta timing view overlaid on kCameraTable_0008. */
typedef struct WorldEvtCameraTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 delta_time;  /* 0x04: per-frame step delta */
} WorldEvtCameraTiming;

STATIC_ASSERT(offsetof(WorldEvtCameraTiming, delta_time) == 0x04U,
              "WorldEvtCameraTiming delta_time mismatch");

/* Scene mode view overlaid on gSceneRegistry. */
typedef struct WorldEvtSceneRegistry {
    s32 mode_00; /* 0x00: current scene update mode */
} WorldEvtSceneRegistry;

/* Floor/polygon surface header referenced by actor->surface_10. */
typedef struct WorldEvtSurface {
    u16 pad_00; /* 0x00: unreferenced padding */
    u16 flags_02;    /* 0x02: liquid/fx/proximity flags */
} WorldEvtSurface;

STATIC_ASSERT(offsetof(WorldEvtSurface, flags_02) == 0x02U,
              "WorldEvtSurface flags_02 mismatch");

/* Zone metadata returned by RenderSet_Update_0012. */
typedef struct WorldEvtZoneInfo {
    u8 pad_00[0x28U]; /* 0x00: unreferenced padding */
    f32 hazard_period_28;  /* 0x28: interval between periodic hazard events */
    u8 pad_2c[0x18U]; /* 0x2C: unreferenced padding */
    u32 flags_44;          /* 0x44: zone behavior and hazard bitflags */
    u8 pad_48[0x08U]; /* 0x48: unreferenced padding */
    u16 hazard_dmg_50;     /* 0x50: hazard event payload parameter */
    u16 pad_52;       /* 0x52: unreferenced padding */
    u16 flags_54;          /* 0x54: secondary zone filter flags */
} WorldEvtZoneInfo;

STATIC_ASSERT(offsetof(WorldEvtZoneInfo, hazard_period_28) == 0x28U,
              "WorldEvtZoneInfo hazard_period_28 mismatch");
STATIC_ASSERT(offsetof(WorldEvtZoneInfo, flags_44) == 0x44U,
              "WorldEvtZoneInfo flags_44 mismatch");
STATIC_ASSERT(offsetof(WorldEvtZoneInfo, hazard_dmg_50) == 0x50U,
              "WorldEvtZoneInfo hazard_dmg_50 mismatch");
STATIC_ASSERT(offsetof(WorldEvtZoneInfo, flags_54) == 0x54U,
              "WorldEvtZoneInfo flags_54 mismatch");

/* 5-word event descriptor initialized by WorldEvt_Get_0026. */
typedef struct WorldEvtHazardData {
    s32 words[5]; /* 0x00..0x13: populated by WorldEvt_Get_0026 */
} WorldEvtHazardData;

STATIC_ASSERT(sizeof(WorldEvtHazardData) == 0x14U, "WorldEvtHazardData size mismatch");

/* Actor descriptor header pointed to by actor->desc_14. */
typedef struct WorldEvtActorDesc {
    s32 kind_00; /* 0x00: actor class kind ID */
} WorldEvtActorDesc;

/* Height profile referenced via actor->owner_1bc->profile_574. */
typedef struct WorldEvtHeightProfile {
    u8 pad_00[0x254U]; /* 0x00: unreferenced padding */
    f32 height_254;         /* 0x254: override top-of-body Y coordinate */
} WorldEvtHeightProfile;

STATIC_ASSERT(offsetof(WorldEvtHeightProfile, height_254) == 0x254U,
              "WorldEvtHeightProfile height_254 mismatch");

/* Owner proxy referenced via actor->owner_1bc. */
typedef struct WorldEvtOwnerProxy {
    u8 pad_00[0x574U];            /* 0x00: unreferenced padding */
    WorldEvtHeightProfile *profile_574;/* 0x574: height profile pointer */
} WorldEvtOwnerProxy;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtOwnerProxy, profile_574) == 0x574U,
              "WorldEvtOwnerProxy profile_574 mismatch");
#endif

/* Actor instance fields accessed across actor_hazard_vision_nav. */
typedef struct WorldEvtActor {
    u32 pad_00;             /* 0x00: unreferenced padding */
    Vec3f pos;                   /* 0x04..0x0F: world position */
    WorldEvtSurface *surface_10; /* 0x10: current floor/nav surface */
    WorldEvtActorDesc *desc_14;  /* 0x14: actor descriptor header */
    Vec3f vel_18;                /* 0x18..0x23: linear velocity */
    u8 pad_24[0x18U];       /* 0x24: unreferenced padding */
    s32 state_3c;                /* 0x3C: active state flag (nonzero skips hazard) */
    u8 pad_40[0x1CU];       /* 0x40: unreferenced padding */
    f32 yaw_5c;                  /* 0x5C: heading yaw angle in radians */
    f32 offset_y_60;             /* 0x60: vertical origin offset */
    u8 pad_64[0x60U];       /* 0x64: unreferenced padding */
    u16 type_c4;                 /* 0xC4: actor subtype identifier */
    u8 pad_c6[0x1AU];       /* 0xC6: unreferenced padding */
    u32 flags_e0;                /* 0xE0: actor runtime flags */
    f32 anim_frame_e4;           /* 0xE4: current animation frame cursor */
    s16 anim_slot_e8;            /* 0xE8: active animation slot index */
    s16 anim_target_slot_ea;     /* 0xEA: target/blend animation slot index */
    s16 anim_length_ec;          /* 0xEC: total frame count of active animation */
    s8 anim_done_ee;             /* 0xEE: nonzero when current animation wrapped */
    u8 dirty_ef;                 /* 0xEF: animation state change marker */
    u8 pad_f0[0x13U];       /* 0xF0: unreferenced padding */
    u8 dirty_103;                /* 0x103: secondary state change marker */
    u8 pad_104[0xB8U];      /* 0x104: unreferenced padding */
    WorldEvtOwnerProxy *owner_1bc;/* 0x1BC: owner/camera profile proxy */
    u8 pad_1c0[0xD0U];      /* 0x1C0: unreferenced padding */
    s8 mode_slots_290[3];        /* 0x290..0x292: per-slot behavior mode tags */
    s8 mode_index_293;           /* 0x293: active index into mode_slots_290 */
    u8 pad_294[0x10U];      /* 0x294: unreferenced padding */
    u32 status_2a4;              /* 0x2A4: status bits masked on state transition */
} WorldEvtActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtActor, pos) == 0x04U, "WorldEvtActor pos mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, surface_10) == 0x10U, "WorldEvtActor surface_10 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, desc_14) == 0x14U, "WorldEvtActor desc_14 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, vel_18) == 0x18U, "WorldEvtActor vel_18 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, state_3c) == 0x3CU, "WorldEvtActor state_3c mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, yaw_5c) == 0x5CU, "WorldEvtActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, offset_y_60) == 0x60U, "WorldEvtActor offset_y_60 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, type_c4) == 0xC4U, "WorldEvtActor type_c4 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, flags_e0) == 0xE0U, "WorldEvtActor flags_e0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, anim_frame_e4) == 0xE4U, "WorldEvtActor anim_frame_e4 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, anim_slot_e8) == 0xE8U, "WorldEvtActor anim_slot_e8 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, anim_target_slot_ea) == 0xEAU, "WorldEvtActor anim_target_slot_ea mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, anim_length_ec) == 0xECU, "WorldEvtActor anim_length_ec mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, anim_done_ee) == 0xEEU, "WorldEvtActor anim_done_ee mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, dirty_ef) == 0xEFU, "WorldEvtActor dirty_ef mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, dirty_103) == 0x103U, "WorldEvtActor dirty_103 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, owner_1bc) == 0x1BCU, "WorldEvtActor owner_1bc mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, mode_slots_290) == 0x290U, "WorldEvtActor mode_slots_290 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, mode_index_293) == 0x293U, "WorldEvtActor mode_index_293 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, status_2a4) == 0x2A4U, "WorldEvtActor status_2a4 mismatch");
#endif

/* 0x20-byte state table descriptor entry terminated by state_id_00 == -1. */
typedef struct WorldEvtStateEntry {
    s32 state_id_00;                  /* 0x00: state identifier (-1 terminates table) */
    WorldEvtStateEnterFn on_enter_04; /* 0x04: optional enter callback */
    u32 pad_08;                  /* 0x08: unreferenced padding */
    s32 nav_config_0c;                /* 0x0C: nav traversal config passed to pathfinding */
    void *anim_selector_10;           /* 0x10: anim ID, weighted table ptr, or selector fn */
    f32 anim_speed_14;                /* 0x14: animation playback speed (if >= 0.0) */
    u32 end_margin_18;                /* 0x18: frame margin before animation completion */
    u32 flags_1c;                     /* 0x1C: state behavior bitflags */
} WorldEvtStateEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldEvtStateEntry) == 0x20U, "WorldEvtStateEntry size mismatch");
STATIC_ASSERT(offsetof(WorldEvtStateEntry, on_enter_04) == 0x04U, "WorldEvtStateEntry on_enter_04 mismatch");
STATIC_ASSERT(offsetof(WorldEvtStateEntry, nav_config_0c) == 0x0CU, "WorldEvtStateEntry nav_config_0c mismatch");
STATIC_ASSERT(offsetof(WorldEvtStateEntry, anim_selector_10) == 0x10U, "WorldEvtStateEntry anim_selector_10 mismatch");
STATIC_ASSERT(offsetof(WorldEvtStateEntry, anim_speed_14) == 0x14U, "WorldEvtStateEntry anim_speed_14 mismatch");
STATIC_ASSERT(offsetof(WorldEvtStateEntry, end_margin_18) == 0x18U, "WorldEvtStateEntry end_margin_18 mismatch");
STATIC_ASSERT(offsetof(WorldEvtStateEntry, flags_1c) == 0x1CU, "WorldEvtStateEntry flags_1c mismatch");
#endif

/* Chained state table block referenced by pose->state_table_2c. */
typedef struct WorldEvtStateTable {
    struct WorldEvtStateTable *parent_00; /* 0x00: fallback parent state table */
    u8 pad_04[0x1CU];                /* 0x04: unreferenced padding */
    WorldEvtStateEntry entries_20[1];     /* 0x20: -1-terminated array of state entries */
} WorldEvtStateTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtStateTable, entries_20) == 0x20U,
              "WorldEvtStateTable entries_20 mismatch");
#endif

/* Waypoint payload returned by SwarmCommand_Dispatch. */
typedef struct WorldEvtCommandWaypoint {
    Vec3f pos;      /* 0x00..0x0B: destination position */
    s32 surface_0c; /* 0x0C: destination nav surface handle */
} WorldEvtCommandWaypoint;

STATIC_ASSERT(offsetof(WorldEvtCommandWaypoint, surface_0c) == 0x0CU,
              "WorldEvtCommandWaypoint surface_0c mismatch");

/* Pose/navigation controller block passed as p2 across world event helpers. */
typedef struct WorldEvtPoseState {
    u32 flags_00;                      /* 0x00: status and environment flags */
    s32 nav_active_04;                 /* 0x04: nonzero when navigation is enabled */
    u8 pad_08[0x24U];             /* 0x08: unreferenced padding */
    WorldEvtStateTable *state_table_2c;/* 0x2C: head of state definition chain */
    WorldEvtStateEntry *state_entry_30;/* 0x30: active state definition entry */
    s8 requested_state_34;             /* 0x34: requested state ID */
    s8 active_state_35;                /* 0x35: currently applied state ID */
    s8 prev_state_36;                  /* 0x36: previously requested state ID */
    u8 pad_37;                    /* 0x37: unreferenced padding */
    u32 prev_state_flags_38;           /* 0x38: previous state's flags_1c */
    u32 state_flags_3c;                /* 0x3C: active state's flags_1c */
    s32 state_timer_40;                /* 0x40: cleared on state transition */
    u8 pad_44[0x28U];             /* 0x44: unreferenced padding */
    void *primary_target_6c;           /* 0x6C: primary target actor pointer */
    u8 pad_70[0x14U];             /* 0x70: unreferenced padding */
    WorldEvtActor *ref_actor_84;       /* 0x84: reference actor for standoff vector */
    s32 excluded_poly_88;              /* 0x88: excluded nav poly handle for flee */
    u32 pad_8c;                   /* 0x8C: unreferenced padding */
    f32 goal_yaw_90;                   /* 0x90: computed navigation heading yaw */
    f32 goal_y_94;                     /* 0x94: computed navigation goal elevation */
    SwarmCommandPacket cmd_98;         /* 0x98..0x9B: active command packet */
    u8 pad_9c[0x18U];             /* 0x9C: unreferenced padding */
    Vec3f home_pos_b4;                 /* 0xB4..0xBF: home/anchor world position */
    s32 home_surface_c0;               /* 0xC0: home/anchor nav surface handle */
    f32 anim_rate_c4;                  /* 0xC4: base animation speed multiplier */
    f32 anim_speed_c8;                 /* 0xC8: per-state animation speed */
    s16 anim_id_cc;                    /* 0xCC: active animation resource ID */
    s8 anim_slot_ce;                   /* 0xCE: active animation slot index */
    u8 anim_loop_count_cf;             /* 0xCF: completed animation cycle counter */
    u32 pad_d0;                   /* 0xD0: unreferenced padding */
    f32 hazard_timer_d4;               /* 0xD4: accumulated hazard zone time */
    u32 pad_d8;                   /* 0xD8: unreferenced padding */
    Vec3f locked_pos_dc;               /* 0xDC..0xE7: locked waypoint position */
    s32 locked_surface_e8;             /* 0xE8: locked waypoint nav surface handle */
    Vec3f fallback_pos_ec;             /* 0xEC..0xF7: fallback waypoint position */
    s32 fallback_surface_f8;           /* 0xF8: fallback waypoint nav surface handle */
    void *sound_handle_fc;             /* 0xFC: active looping sound handle */
} WorldEvtPoseState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtPoseState, nav_active_04) == 0x04U, "WorldEvtPoseState nav_active_04 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, state_table_2c) == 0x2CU, "WorldEvtPoseState state_table_2c mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, state_entry_30) == 0x30U, "WorldEvtPoseState state_entry_30 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, requested_state_34) == 0x34U, "WorldEvtPoseState requested_state_34 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, active_state_35) == 0x35U, "WorldEvtPoseState active_state_35 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, prev_state_36) == 0x36U, "WorldEvtPoseState prev_state_36 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, prev_state_flags_38) == 0x38U, "WorldEvtPoseState prev_state_flags_38 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, state_flags_3c) == 0x3CU, "WorldEvtPoseState state_flags_3c mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, state_timer_40) == 0x40U, "WorldEvtPoseState state_timer_40 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, primary_target_6c) == 0x6CU, "WorldEvtPoseState primary_target_6c mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, ref_actor_84) == 0x84U, "WorldEvtPoseState ref_actor_84 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, excluded_poly_88) == 0x88U, "WorldEvtPoseState excluded_poly_88 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, goal_yaw_90) == 0x90U, "WorldEvtPoseState goal_yaw_90 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, goal_y_94) == 0x94U, "WorldEvtPoseState goal_y_94 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, cmd_98) == 0x98U, "WorldEvtPoseState cmd_98 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, home_pos_b4) == 0xB4U, "WorldEvtPoseState home_pos_b4 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, home_surface_c0) == 0xC0U, "WorldEvtPoseState home_surface_c0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, anim_rate_c4) == 0xC4U, "WorldEvtPoseState anim_rate_c4 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, anim_speed_c8) == 0xC8U, "WorldEvtPoseState anim_speed_c8 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, anim_id_cc) == 0xCCU, "WorldEvtPoseState anim_id_cc mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, anim_slot_ce) == 0xCEU, "WorldEvtPoseState anim_slot_ce mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, anim_loop_count_cf) == 0xCFU, "WorldEvtPoseState anim_loop_count_cf mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, hazard_timer_d4) == 0xD4U, "WorldEvtPoseState hazard_timer_d4 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, locked_pos_dc) == 0xDCU, "WorldEvtPoseState locked_pos_dc mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, locked_surface_e8) == 0xE8U, "WorldEvtPoseState locked_surface_e8 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, fallback_pos_ec) == 0xECU, "WorldEvtPoseState fallback_pos_ec mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, fallback_surface_f8) == 0xF8U, "WorldEvtPoseState fallback_surface_f8 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, sound_handle_fc) == 0xFCU, "WorldEvtPoseState sound_handle_fc mismatch");
#endif

#endif /* WORLD_ACTOR_HAZARD_VISION_NAV_H */
