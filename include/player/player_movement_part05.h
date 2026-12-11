#ifndef PLAYER_MOVEMENT_PART05_H
#define PLAYER_MOVEMENT_PART05_H

#include "common.h"
#include "types/swarm_structs.h"

#define PLAYER_MOVE_ITEM_COUNT           17
#define PLAYER_MOVE_PRIMARY_SLOT_LIMIT   14U

#define PLAYER_MOVE_ACTOR_ALT_MODE_FLAG  0x00000080U
#define PLAYER_MOVE_ITEM_FLAG_NORMAL     0x00000001U
#define PLAYER_MOVE_ITEM_FLAG_ALT        0x00000002U

#define PLAYER_MOVE_SLOT_MODE_NORMAL     0
#define PLAYER_MOVE_SLOT_MODE_ALT        1
#define PLAYER_MOVE_SLOT_MODE_PAIR       2
#define PLAYER_MOVE_SPECIAL_PAIR_BASE    0x0E
#define PLAYER_MOVE_SPECIAL_PAIR_SPAN    2U

#define PLAYER_MOVE_FLAG_CAMERA_ALERT    0x00000020U
#define PLAYER_MOVE_CAMERA_ALERT_TAG     0x03E7
#define PLAYER_MOVE_CAMERA_ALERT_SEC     4.0f

#define PLAYER_MOVE_SURFACE_FLAG_ACTIVE  0x0040U
#define PLAYER_MOVE_PROXIMITY_MAX_DIST   1024.0f
#define PLAYER_MOVE_PROXIMITY_INV_DIST   0.0009765625f
#define PLAYER_MOVE_PROXIMITY_UNIT_ONE   1.0

#define PLAYER_MOVE_MOUNT_SUBTYPE_MIN    1U
#define PLAYER_MOVE_MOUNT_SUBTYPE_MAX    2U
#define PLAYER_MOVE_MOUNT_EVENT_66       0x66U
#define PLAYER_MOVE_STATE_MOUNT_1F       0x1F
#define PLAYER_MOVE_FLAG_MOUNT_CLEAR     0x00012000U
#define PLAYER_MOVE_MOUNT_BOOT_STEP_8    8

#define PLAYER_MOVE_HUD_DROP_EVENT       0x15E
#define PLAYER_MOVE_STATE_DROP_2         2

#define PLAYER_MOVE_ACTION_LOCKED_1144   0x1144
#define PLAYER_MOVE_ACTION_FORWARD_8A2   0x8A2
#define PLAYER_MOVE_ACTION_BACK_8A7      0x8A7
#define PLAYER_MOVE_ACTION_IDLE_14       0x14
#define PLAYER_MOVE_SPEED_POS_THRESHOLD  1.0239999771118165
#define PLAYER_MOVE_SPEED_NEG_THRESHOLD  (-1.0239999771118165)

#define PLAYER_MOVE_POSE_LOCK_MASK       0x000C0000U
#define PLAYER_MOVE_HEIGHT_SCALE_06      0.6
#define PLAYER_MOVE_HEIGHT_SMOOTH_RATE   0.5f

#define PLAYER_MOVE_FREEZE_MODE_1        1U
#define PLAYER_MOVE_STATE_0F             0x0F

#define PLAYER_MOVE_FLAG_BIT_23          0x00800000U
#define PLAYER_MOVE_FLAG_BIT_24          0x01000000U

#define PLAYER_MOVE_ACTOR_STRIDE         0x0D18
#define PLAYER_MOVE_ALLOC_FLAGS          0x23

#define PLAYER_MOVE_DESC_FILTER_PLAYER   0x0B
#define PLAYER_MOVE_DESC_FILTER_ANY      (-1)

/* Generic 32-bit slot view overlaid on global word buffers. */
typedef struct PlayerMoveS32Slot {
    s32 value; /* 0x00: scalar word or address */
} PlayerMoveS32Slot;

/* Camera manager header overlaid at gWorldState_0088. */
typedef struct PlayerMoveCameraManager {
    u8 reserved_00[0x40U]; /* TODO: identify camera manager header fields 0x00-0x3F */
    u8 view_40[1];         /* 0x40: primary camera view state passed to Camera_Update_0038 */
} PlayerMoveCameraManager;

STATIC_ASSERT(offsetof(PlayerMoveCameraManager, view_40) == 0x40U,
              "PlayerMoveCameraManager view_40 mismatch");

/* Surface descriptor passed to proximity HUD calculation in Update_0069. */
typedef struct PlayerMoveSurface {
    u16 reserved_00; /* TODO: identify halfword at 0x00-0x01 */
    u16 flags_02;    /* 0x02: surface flags (bit 0x40 enables height delta HUD update) */
} PlayerMoveSurface;

STATIC_ASSERT(offsetof(PlayerMoveSurface, flags_02) == 0x02U,
              "PlayerMoveSurface flags_02 mismatch");

/* Weapon/item metadata descriptor referenced by kRenderTable_0017. */
typedef struct PlayerMoveItemDesc {
    u8 reserved_00[0x0CU]; /* TODO: identify fields 0x00-0x0B */
    s16 linked_slot;       /* 0x0C: prerequisite/linked slot index */
    u16 reserved_0e;       /* TODO: identify halfword at 0x0E-0x0F */
    u32 reserved_10;       /* TODO: identify word at 0x10-0x13 */
    u32 flags_14;          /* 0x14: availability flags (bits 0 and 1) */
} PlayerMoveItemDesc;

STATIC_ASSERT(offsetof(PlayerMoveItemDesc, linked_slot) == 0x0CU,
              "PlayerMoveItemDesc linked_slot mismatch");
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, flags_14) == 0x14U,
              "PlayerMoveItemDesc flags_14 mismatch");

/* Single slot entry inside PlayerMoveWheel (0x18 bytes). */
typedef struct PlayerMoveWheelEntry {
    s32 slot_index;                /* 0x00: item/weapon slot ID */
    PlayerMoveItemDesc *item_desc; /* 0x04: descriptor pointer from kRenderTable_0017 */
    s32 available;                 /* 0x08: non-zero when slot is selectable */
    f32 weight_0c;                 /* TODO: confirm scalar weight at 0x0C */
    u32 reserved_10[2];            /* TODO: identify trailing entry words 0x10-0x17 */
} PlayerMoveWheelEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerMoveWheelEntry) == 0x18U, "PlayerMoveWheelEntry size mismatch");
STATIC_ASSERT(offsetof(PlayerMoveWheelEntry, item_desc) == 0x04U,
              "PlayerMoveWheelEntry item_desc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveWheelEntry, available) == 0x08U,
              "PlayerMoveWheelEntry available mismatch");
STATIC_ASSERT(offsetof(PlayerMoveWheelEntry, weight_0c) == 0x0CU,
              "PlayerMoveWheelEntry weight_0c mismatch");
#endif

/* Slot selector wheel state passed to Update_0065 and embedded at offset 0x8C8. */
typedef struct PlayerMoveWheel {
    u32 active;                                     /* 0x00: non-zero while wheel is active */
    f32 timer;                                      /* 0x04: wheel countdown timer */
    f32 slot_08;                                    /* TODO: confirm scalar cleared in Update_0080 */
    f32 selected_value_0c;                          /* TODO: confirm selected entry weight at 0x0C */
    u32 reserved_10[2];                             /* TODO: identify fields 0x10-0x17 */
    s32 entry_count;                                /* 0x18: populated entry count */
    PlayerMoveWheelEntry entries[PLAYER_MOVE_ITEM_COUNT]; /* 0x1C: 17 wheel entries */
    s32 selected_entry;                             /* 0x1B4: selected entry index (-1 if unset) */
} PlayerMoveWheel;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveWheel, timer) == 0x04U, "PlayerMoveWheel timer mismatch");
STATIC_ASSERT(offsetof(PlayerMoveWheel, slot_08) == 0x08U, "PlayerMoveWheel slot_08 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveWheel, entry_count) == 0x18U,
              "PlayerMoveWheel entry_count mismatch");
STATIC_ASSERT(offsetof(PlayerMoveWheel, entries) == 0x1CU, "PlayerMoveWheel entries mismatch");
STATIC_ASSERT(offsetof(PlayerMoveWheel, selected_entry) == 0x1B4U,
              "PlayerMoveWheel selected_entry mismatch");
#endif

/* Mount target static descriptor pointed to by PlayerMoveMountTarget::desc (0x14). */
typedef struct PlayerMoveTargetDesc {
    u8 reserved_00[0x18U]; /* TODO: identify descriptor fields 0x00-0x17 */
    u8 subtype_18;         /* 0x18: mount subtype (1 or 2) */
} PlayerMoveTargetDesc;

STATIC_ASSERT(offsetof(PlayerMoveTargetDesc, subtype_18) == 0x18U,
              "PlayerMoveTargetDesc subtype_18 mismatch");

/* Mount target entity passed as p2 to PlayerMove_Update_0070. */
typedef struct PlayerMoveMountTarget {
    u32 reserved_00;                  /* TODO: identify header word at 0x00 */
    Vec3f pos;                        /* 0x04: target world position */
    s32 sector_10;                    /* 0x10: target world grid sector */
    const PlayerMoveTargetDesc *desc; /* 0x14: static target descriptor */
    u8 reserved_18[0x44U];            /* TODO: identify fields 0x18-0x5B */
    f32 yaw_5c;                       /* 0x5C: target yaw angle */
    u8 reserved_60[0xF0U];            /* TODO: identify fields 0x60-0x14F */
    u32 flags_150;                    /* 0x150: event payload flags */
    s32 slot_154;                     /* 0x154: receives actor->slot_580 on subtype 2 */
    u8 reserved_158[0x11CU];          /* TODO: identify fields 0x158-0x273 */
    f32 slot_274;                     /* 0x274: float copied to actor->slot_6d8 */
} PlayerMoveMountTarget;

STATIC_ASSERT(offsetof(PlayerMoveMountTarget, pos) == 0x04U, "PlayerMoveMountTarget pos mismatch");
STATIC_ASSERT(offsetof(PlayerMoveMountTarget, sector_10) == 0x10U,
              "PlayerMoveMountTarget sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveMountTarget, desc) == 0x14U,
              "PlayerMoveMountTarget desc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveMountTarget, yaw_5c) == 0x5CU,
              "PlayerMoveMountTarget yaw_5c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveMountTarget, flags_150) == 0x150U,
              "PlayerMoveMountTarget flags_150 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveMountTarget, slot_154) == 0x154U,
              "PlayerMoveMountTarget slot_154 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveMountTarget, slot_274) == 0x274U,
              "PlayerMoveMountTarget slot_274 mismatch");
#endif

/* Pose/animation state passed as p2 to Update_0072 and Update_0074. */
typedef struct PlayerMovePoseState {
    u32 reserved_00;        /* TODO: identify header word at 0x00 */
    Vec3f pos;              /* 0x04: pose world position */
    u8 reserved_10[0x0CU];  /* TODO: identify fields 0x10-0x1B */
    f32 vel_y_1c;           /* 0x1C: vertical velocity / ground check scalar */
    u8 reserved_20[0x130U]; /* TODO: identify fields 0x20-0x14F */
    u32 flags_150;          /* 0x150: pose flags (0xC0000 gates surface height update) */
} PlayerMovePoseState;

STATIC_ASSERT(offsetof(PlayerMovePoseState, pos) == 0x04U, "PlayerMovePoseState pos mismatch");
STATIC_ASSERT(offsetof(PlayerMovePoseState, vel_y_1c) == 0x1CU,
              "PlayerMovePoseState vel_y_1c mismatch");
STATIC_ASSERT(offsetof(PlayerMovePoseState, flags_150) == 0x150U,
              "PlayerMovePoseState flags_150 mismatch");

/* Sub-info descriptor block pointed to by PlayerMoveActor::sub_info (0x570). */
typedef struct PlayerMoveSubInfo {
    u8 reserved_00[0x40U]; /* TODO: identify fields 0x00-0x3F */
    u8 flag_40;            /* 0x40: non-zero permits state 0x0F while frozen; set to 1 in Update_0080 */
} PlayerMoveSubInfo;

STATIC_ASSERT(offsetof(PlayerMoveSubInfo, flag_40) == 0x40U,
              "PlayerMoveSubInfo flag_40 mismatch");

/* Actor model/health descriptor resolved from gSceneRegistry in Update_0080. */
typedef struct PlayerMoveActorDesc {
    u8 reserved_00[0x18U]; /* TODO: identify descriptor fields 0x00-0x17 */
    s32 base_health_18;    /* 0x18: base health value shifted left by 8 */
    u32 reserved_1c[7];    /* TODO: identify fields 0x1C-0x37 */
    Vec3f scale_38;        /* 0x38: default actor scale vector */
} PlayerMoveActorDesc;

STATIC_ASSERT(offsetof(PlayerMoveActorDesc, base_health_18) == 0x18U,
              "PlayerMoveActorDesc base_health_18 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActorDesc, scale_38) == 0x38U,
              "PlayerMoveActorDesc scale_38 mismatch");

/* Boot cache handle header whose first word holds the allocated buffer address. */
typedef struct PlayerMoveAllocHandle {
    u32 data_addr; /* 0x00: base address of allocated player actor array */
} PlayerMoveAllocHandle;

/* Player actor pool header passed to Update_0078 and Update_0079. */
typedef struct PlayerMoveActorPool {
    u32 alloc_handle_00; /* 0x00: allocation handle returned by Boot_Update_0012 */
    u32 actors_04;       /* 0x04: base address of zeroed player actor array */
    s32 count_08;        /* 0x08: allocated player actor count */
} PlayerMoveActorPool;

STATIC_ASSERT(offsetof(PlayerMoveActorPool, alloc_handle_00) == 0x00U,
              "PlayerMoveActorPool alloc_handle_00 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActorPool, actors_04) == 0x04U,
              "PlayerMoveActorPool actors_04 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActorPool, count_08) == 0x08U,
              "PlayerMoveActorPool count_08 mismatch");

/* Player/actor instance fields accessed by player_movement_part05 handlers. */
typedef struct PlayerMoveActor {
    u32 reserved_00;                              /* TODO: identify header word at 0x000 */
    Vec3f pos;                                    /* 0x004: world position */
    s32 sector_10;                                /* 0x010: world grid sector */
    const PlayerMoveActorDesc *actor_desc_14;     /* 0x014: resolved actor descriptor */
    Vec3f vel;                                    /* 0x018: velocity vector */
    u8 reserved_24[0x1CU];                        /* TODO: identify fields 0x024-0x03F */
    Vec3f scale_40;                               /* 0x040: actor scale vector */
    u8 reserved_4c[0x10U];                        /* TODO: identify fields 0x04C-0x05B */
    f32 yaw_5c;                                   /* 0x05C: actor yaw angle */
    u8 reserved_60[0x80U];                        /* TODO: identify fields 0x060-0x0DF */
    u32 status_flags;                             /* 0x0E0: actor status bitflags */
    u8 reserved_e4[0x0AU];                        /* TODO: identify fields 0x0E4-0x0ED */
    s8 slot_ee;                                   /* 0x0EE: byte flag permitting state 0x0F while frozen */
    u8 reserved_ef[0x65U];                        /* TODO: identify fields 0x0EF-0x153 */
    s32 slot_154;                                 /* 0x154: initial scaled health copied from descriptor */
    u8 reserved_158[0x09U];                       /* TODO: identify fields 0x158-0x160 */
    s8 slot_161;                                  /* 0x161: initialized to -1 in Update_0080 */
    u8 reserved_162[0x14EU];                      /* TODO: identify fields 0x162-0x2AF */
    u8 mirror_2b0[0x150U];                        /* 0x2B0: mirror/transform block passed to WorldEvt_Update_0016 */
    u32 flags_400;                                /* 0x400: mode flags (bit 0x80 selects alt items) */
    u8 reserved_404[0x16CU];                      /* TODO: identify fields 0x404-0x56F */
    PlayerMoveSubInfo *sub_info;                  /* 0x570: pointer to actor sub-info descriptor */
    u32 reserved_574;                             /* TODO: identify field 0x574 */
    s32 variant_id_578;                           /* 0x578: actor variant ID passed to RenderSet_Update_0061 */
    s32 health_57c;                               /* 0x57C: fixed-point health initialized in Update_0080 */
    s32 slot_580;                                 /* 0x580: actor value copied to subtype 2 mount target */
    u8 reserved_584[0x2AU];                       /* TODO: identify fields 0x584-0x5AD */
    s8 owned_slots[PLAYER_MOVE_ITEM_COUNT];       /* 0x5AE: non-zero when item/weapon slot is owned */
    u8 reserved_5bf[0xB1U];                       /* TODO: identify fields 0x5BF-0x66F */
    u32 flags_670;                                /* 0x670: movement flags (bit 0x20 triggers camera alert) */
    u8 reserved_674[0x0CU];                       /* TODO: identify fields 0x674-0x67F */
    f32 move_speed_x_680;                         /* 0x680: horizontal speed thresholded in Calc_0073 */
    u8 reserved_684[0x28U];                       /* TODO: identify fields 0x684-0x6AB */
    f32 slot_6ac;                                 /* 0x6AC: smoothed target height in Update_0074 */
    u8 reserved_6b0[0x28U];                       /* TODO: identify fields 0x6B0-0x6D7 */
    f32 slot_6d8;                                 /* 0x6D8: float copied from mount target slot_274 */
    u8 reserved_6dc[0x10U];                       /* TODO: identify fields 0x6DC-0x6EB */
    f32 slot_6ec;                                 /* 0x6EC: height offset scaled by 0.6 in Update_0074 */
    u8 reserved_6f0[0xD4U];                       /* TODO: identify fields 0x6F0-0x7C3 */
    void *target_7c4;                             /* 0x7C4: linked mount target entity */
    s32 target_type_7c8;                          /* 0x7C8: linked mount target subtype */
    u8 reserved_7cc[0x30U];                       /* TODO: identify fields 0x7CC-0x7FB */
    s32 action_code_7fc;                          /* 0x7FC: player movement action/anim code */
    u8 reserved_800[0xC8U];                       /* TODO: identify fields 0x800-0x8C7 */
    PlayerMoveWheel wheel_8c8;                    /* 0x8C8: embedded slot wheel state */
    u8 reserved_a80[0x200U];                      /* TODO: identify fields 0xA80-0xC7F */
    s32 slot_c80;                                 /* 0xC80: cleared to 0 in Update_0080 */
    u8 reserved_c84[0x0CU];                       /* TODO: identify fields 0xC84-0xC8F */
    s32 slot_c90;                                 /* 0xC90: cleared to 0 in Get_0077 */
} PlayerMoveActor;

STATIC_ASSERT(offsetof(PlayerMoveActor, pos) == 0x004U, "PlayerMoveActor pos mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, sector_10) == 0x010U, "PlayerMoveActor sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, actor_desc_14) == 0x014U,
              "PlayerMoveActor actor_desc_14 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, vel) == 0x018U, "PlayerMoveActor vel mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, scale_40) == 0x040U, "PlayerMoveActor scale_40 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, yaw_5c) == 0x05CU, "PlayerMoveActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, status_flags) == 0x0E0U,
              "PlayerMoveActor status_flags mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_ee) == 0x0EEU, "PlayerMoveActor slot_ee mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_154) == 0x154U, "PlayerMoveActor slot_154 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_161) == 0x161U, "PlayerMoveActor slot_161 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, mirror_2b0) == 0x2B0U,
              "PlayerMoveActor mirror_2b0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, flags_400) == 0x400U,
              "PlayerMoveActor flags_400 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, sub_info) == 0x570U, "PlayerMoveActor sub_info mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, variant_id_578) == 0x578U,
              "PlayerMoveActor variant_id_578 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, health_57c) == 0x57CU,
              "PlayerMoveActor health_57c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_580) == 0x580U, "PlayerMoveActor slot_580 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, owned_slots) == 0x5AEU,
              "PlayerMoveActor owned_slots mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, flags_670) == 0x670U,
              "PlayerMoveActor flags_670 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, move_speed_x_680) == 0x680U,
              "PlayerMoveActor move_speed_x_680 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_6ac) == 0x6ACU, "PlayerMoveActor slot_6ac mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_6d8) == 0x6D8U, "PlayerMoveActor slot_6d8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_6ec) == 0x6ECU, "PlayerMoveActor slot_6ec mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, target_7c4) == 0x7C4U,
              "PlayerMoveActor target_7c4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, target_type_7c8) == 0x7C8U,
              "PlayerMoveActor target_type_7c8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, action_code_7fc) == 0x7FCU,
              "PlayerMoveActor action_code_7fc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, wheel_8c8) == 0x8C8U,
              "PlayerMoveActor wheel_8c8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_c80) == 0xC80U, "PlayerMoveActor slot_c80 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_c90) == 0xC90U, "PlayerMoveActor slot_c90 mismatch");
#endif

#endif /* PLAYER_MOVEMENT_PART05_H */
