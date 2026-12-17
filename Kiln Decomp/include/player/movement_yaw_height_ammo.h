#ifndef PLAYER_MOVEMENT_YAW_HEIGHT_AMMO_H
#define PLAYER_MOVEMENT_YAW_HEIGHT_AMMO_H

#include "common.h"
#include "types/swarm_structs.h"

#define PLAYER_MOVE_EASE_ONE               1.0f
#define PLAYER_MOVE_TILT_ANGLE_RAD         0.4014257788658142f
#define PLAYER_MOVE_SMOOTH_RATE            0.25f
#define PLAYER_MOVE_HEIGHT_STAGE_1         40.959999084472656f
#define PLAYER_MOVE_HEIGHT_STAGE_2         81.91999816894531f
#define PLAYER_MOVE_TIME_SCALE             15.0f
#define PLAYER_MOVE_HEIGHT_DONE_MARGIN     10.239999771118164f
#define PLAYER_MOVE_HALF_PI_RAD            1.5707964897155762f
#define PLAYER_MOVE_UNIT_SCALE             1.0f

#define PLAYER_MOVE_STATE_2                2
#define PLAYER_MOVE_STATE_3                3
#define PLAYER_MOVE_STATE_0E               0x0E
#define PLAYER_MOVE_STATE_1D               0x1D
#define PLAYER_MOVE_STATE_1E               0x1E

#define PLAYER_MOVE_INPUT_BLOCK_MASK       0x6000U
#define PLAYER_MOVE_ACTOR_TOGGLE_MASK      0x0400U
#define PLAYER_MOVE_OUT_HEIGHT_READY       0x0080U
#define PLAYER_MOVE_SECTOR_FLAG_ACTIVE     0x0040U

#define PLAYER_MOVE_WEAPON_SLOT_COUNT      0x11
#define PLAYER_MOVE_MAX_AMMO_SLOTS         0x0F

/* Scene sector resource entry returned by RenderSet_Update_0012 / SwarmAnimHandle_QueryResource. */
typedef struct PlayerMoveSectorResource {
    u8 pad_00[0x34U]; /* 0x00: unreferenced padding */
    Vec3f center_34;       /* 0x34: sector/resource reference position */
    u8 pad_40[0x12U]; /* 0x40: unreferenced padding */
    u16 flags_52;          /* 0x52: sector attribute bitflags */
} PlayerMoveSectorResource;

STATIC_ASSERT(offsetof(PlayerMoveSectorResource, center_34) == 0x34U,
              "PlayerMoveSectorResource center_34 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSectorResource, flags_52) == 0x52U,
              "PlayerMoveSectorResource flags_52 mismatch");

/* Target entity/handle passed to PlayerMove_Update_0034 (compatible with SwarmAnimHandle). */
typedef struct PlayerMoveTargetEntity {
    u32 pad_00;      /* 0x00: unreferenced padding */
    Vec3f pos;          /* 0x04: entity world position */
    void *resource_ptr; /* 0x10: sector/resource handle queried by SwarmAnimHandle_QueryResource */
} PlayerMoveTargetEntity;

STATIC_ASSERT(offsetof(PlayerMoveTargetEntity, pos) == 0x04U, "PlayerMoveTargetEntity pos mismatch");
STATIC_ASSERT(offsetof(PlayerMoveTargetEntity, resource_ptr) == 0x10U,
              "PlayerMoveTargetEntity resource_ptr mismatch");

/* Ammo capacity record pointed to by PlayerMoveItemDesc::ammo_cap_20. */
typedef struct PlayerMoveAmmoCapDesc {
    s16 ammo_index; /* 0x00: index into PlayerMoveActor::ammo_counts_590 */
    s16 max_ammo;   /* 0x02: maximum ammo capacity for this slot */
} PlayerMoveAmmoCapDesc;

STATIC_ASSERT(offsetof(PlayerMoveAmmoCapDesc, ammo_index) == 0x00U,
              "PlayerMoveAmmoCapDesc ammo_index mismatch");
STATIC_ASSERT(offsetof(PlayerMoveAmmoCapDesc, max_ammo) == 0x02U,
              "PlayerMoveAmmoCapDesc max_ammo mismatch");

/* Weapon/item descriptor referenced by kRenderTable_0017. */
typedef struct PlayerMoveItemDesc {
    u8 pad_00[0x20U];              /* 0x00: unreferenced padding */
    const PlayerMoveAmmoCapDesc *ammo_cap_20; /* 0x20: ammo slot index and capacity */
} PlayerMoveItemDesc;

STATIC_ASSERT(offsetof(PlayerMoveItemDesc, ammo_cap_20) == 0x20U,
              "PlayerMoveItemDesc ammo_cap_20 mismatch");

/* Stride-0x218 controller/port state entry in gActorState_0074. */
typedef struct PlayerMoveControllerSlot {
    u8 pad_00[0x218U]; /* 0x00: unreferenced padding */
} PlayerMoveControllerSlot;

STATIC_ASSERT(sizeof(PlayerMoveControllerSlot) == 0x218U, "PlayerMoveControllerSlot size mismatch");

/* Render node descriptor controlling roll/tilt step range and divisor. */
typedef struct PlayerMoveRenderDesc {
    u8 pad_00[0x18U]; /* 0x00: unreferenced padding */
    s8 min_step_18;        /* 0x18: minimum active step index */
    s8 max_step_19;        /* 0x19: maximum active step index */
    s8 divisor_1a;         /* 0x1A: angle divisor */
} PlayerMoveRenderDesc;

STATIC_ASSERT(offsetof(PlayerMoveRenderDesc, min_step_18) == 0x18U,
              "PlayerMoveRenderDesc min_step_18 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveRenderDesc, max_step_19) == 0x19U,
              "PlayerMoveRenderDesc max_step_19 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveRenderDesc, divisor_1a) == 0x1AU,
              "PlayerMoveRenderDesc divisor_1a mismatch");

/* Opaque movement velocity target passed to ActorSlot_Update_0013. */
typedef struct PlayerMoveVelTarget {
    u32 pad_00; /* 0x00: unreferenced padding */
} PlayerMoveVelTarget;

/* Player/actor state instance fields accessed by movement_yaw_height_ammo handlers. */
typedef struct PlayerMoveActor {
    u32 pad_00;                             /* 0x00: unreferenced padding */
    Vec3f pos;                                 /* 0x004: world position */
    void *sector_10;                           /* 0x010: current sector/resource ref */
    u8 pad_14[0x558U];                    /* 0x14: unreferenced padding */
    s32 port_index_56c;                        /* 0x56C: index into gActorState_0074 */
    u8 pad_570[0x20U];                    /* 0x570: unreferenced padding */
    s16 ammo_counts_590[PLAYER_MOVE_MAX_AMMO_SLOTS]; /* 0x590: per-slot ammo counts */
    s8 weapon_unlocked_5ae[PLAYER_MOVE_WEAPON_SLOT_COUNT]; /* 0x5AE: non-zero if weapon slot owned */
    u8 pad_5bf[0x51U];                    /* 0x5BF: unreferenced padding */
    s16 state_id_610;                          /* 0x610: movement state ID */
    u8 pad_612[0x36U];                    /* 0x612: unreferenced padding */
    u8 event_state_648[0x28U];                 /* 0x648: start of 0x38-byte block reset by WorldEvt_Step_0055 */
    u32 flags_670;                             /* 0x670: movement flags (bit 0x400 toggles mode 6CC) */
    u8 pad_674[0x0CU];                    /* 0x674: unreferenced padding */
    f32 move_speed_x_680;                      /* 0x680: horizontal speed X */
    f32 move_speed_z_684;                      /* 0x684: horizontal speed Z */
    f32 horiz_speed_688;                       /* 0x688: horizontal speed magnitude, cleared in Update_0047 */
    f32 prev_vel_y_68c;                        /* 0x68C: previous vertical velocity, cleared in Update_0047 */
    s32 slot_690;                              /* 0x690: reset to 1 in Update_0047 */
    s32 boost_fwd_694;                         /* 0x694: forward impulse burst speed bits, cleared in Update_0047 */
    s32 boost_strafe_698;                      /* 0x698: strafe impulse burst speed bits, cleared in Update_0047 */
    s32 impulse_cooldown_69c;                  /* 0x69C: impulse cooldown / phase accumulator bits, cleared in Update_0047 */
    f32 pad_6a0;                               /* 0x6A0: unreferenced padding */
    s32 jump_cooldown_6a4;                     /* 0x6A4: airborne/jump cooldown bits, cleared in Update_0047 */
    Vec3f saved_pos_6a8;                       /* 0x6A8: snapshot of pos copied in Update_0047 */
    u32 pad_6b4;                          /* 0x6B4: unreferenced padding */
    f32 slot_6b8;                              /* 0x6B8: base tilt/angle value */
    f32 slot_6bc;                              /* 0x6BC: working tilt/angle value */
    f32 slot_6c0;                              /* 0x6C0: target/offset tilt angle */
    f32 slot_6c4;                              /* 0x6C4: cleared in Calc_0040/0041/0047 */
    f32 slot_6c8;                              /* 0x6C8: smoothed height/offset value */
    s32 slot_6cc;                              /* 0x6CC: height mode (0, 1, or 2) */
    f32 slot_6d0;                              /* 0x6D0: body pitch/lean angle */
    f32 tilt_angle_6d4;                        /* 0x6D4: view tilt offset angle, cleared in Update_0047 */
    f32 lean_angle_6d8;                        /* 0x6D8: strafe/turn roll lean angle, cleared in Update_0047 */
    f32 view_rot_x_6dc;                        /* 0x6DC: view offset rotation X, cleared in Update_0047 */
    f32 view_rot_y_6e0;                        /* 0x6E0: view offset rotation Y, cleared in Update_0047 */
    f32 view_rot_z_6e4;                        /* 0x6E4: view offset rotation Z, cleared in Update_0047 */
    f32 eye_offset_x_6e8;                      /* 0x6E8: camera eye X offset, cleared in Update_0047 */
    f32 slot_6ec;                              /* 0x6EC: scalar initialized via ActorSlot_Calc_0064 */
    f32 eye_offset_z_6f0;                      /* 0x6F0: camera eye Z offset, cleared in Update_0047 */
    Vec3f slot_vec_6f4;                        /* 0x6F4: vector zeroed in Update_0047 */
    f32 slot_700;                              /* 0x700: reset to 1.0f in Update_0047 */
    s32 bob_amp_704;                           /* 0x704: idle breathing/bob amplitude bits, cleared in Update_0047 */
    s32 bob_freq_708;                          /* 0x708: idle breathing/bob frequency bits, cleared in Update_0047 */
    u8 pad_70c[0x20U];                    /* 0x70C: unreferenced padding */
    f32 slot_72c;                              /* 0x72C: zeroed in Update_0047 */
    f32 slot_730;                              /* 0x730: reset to 1.0f in Update_0047 */
    u8 pad_734[0x78U];                    /* 0x734: unreferenced padding */
    s32 slot_7ac;                              /* 0x7AC: cleared in Update_0034 */
    f32 target_yaw_7b0;                        /* 0x7B0: yaw toward sector center */
    void *resource_7b4;                        /* 0x7B4: cached resource pointer */
    Vec3f target_pos_7b8;                      /* 0x7B8: copied target entity position */
    u8 pad_7c4[0x104U];                   /* 0x7C4: unreferenced padding */
    SwarmSubsystemStatus subsystem_8c8;        /* 0x8C8: subsystem status cleared in Get_0035/0037 */
    u8 pad_a80[0x200U];                   /* 0xA80: unreferenced padding */
    s32 slot_c80;                              /* 0xC80: cleared in Get_0035/0037/Update_0047 */
} PlayerMoveActor;

STATIC_ASSERT(offsetof(PlayerMoveActor, pos) == 0x004U, "PlayerMoveActor pos mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, sector_10) == 0x010U, "PlayerMoveActor sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, port_index_56c) == 0x56CU,
              "PlayerMoveActor port_index_56c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, ammo_counts_590) == 0x590U,
              "PlayerMoveActor ammo_counts_590 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, weapon_unlocked_5ae) == 0x5AEU,
              "PlayerMoveActor weapon_unlocked_5ae mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, state_id_610) == 0x610U,
              "PlayerMoveActor state_id_610 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, event_state_648) == 0x648U,
              "PlayerMoveActor event_state_648 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, flags_670) == 0x670U,
              "PlayerMoveActor flags_670 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, move_speed_x_680) == 0x680U,
              "PlayerMoveActor move_speed_x_680 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, saved_pos_6a8) == 0x6A8U,
              "PlayerMoveActor saved_pos_6a8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_6b8) == 0x6B8U, "PlayerMoveActor slot_6b8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_6c8) == 0x6C8U, "PlayerMoveActor slot_6c8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_6cc) == 0x6CCU, "PlayerMoveActor slot_6cc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_6d0) == 0x6D0U, "PlayerMoveActor slot_6d0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_6ec) == 0x6ECU, "PlayerMoveActor slot_6ec mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_vec_6f4) == 0x6F4U,
              "PlayerMoveActor slot_vec_6f4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_700) == 0x700U, "PlayerMoveActor slot_700 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_72c) == 0x72CU, "PlayerMoveActor slot_72c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_730) == 0x730U, "PlayerMoveActor slot_730 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_7ac) == 0x7ACU, "PlayerMoveActor slot_7ac mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, target_yaw_7b0) == 0x7B0U,
              "PlayerMoveActor target_yaw_7b0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, resource_7b4) == 0x7B4U,
              "PlayerMoveActor resource_7b4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, target_pos_7b8) == 0x7B8U,
              "PlayerMoveActor target_pos_7b8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, subsystem_8c8) == 0x8C8U,
              "PlayerMoveActor subsystem_8c8 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_c80) == 0xC80U, "PlayerMoveActor slot_c80 mismatch");
#endif

/* Outer actor wrapper holding sub-actor pointer at 0x1BC. */
typedef struct PlayerMoveOuterActor {
    u8 pad_00[0x1BCU];     /* 0x00: unreferenced padding */
    PlayerMoveActor *sub_actor_1bc; /* 0x1BC: inner movement actor */
} PlayerMoveOuterActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveOuterActor, sub_actor_1bc) == 0x1BCU,
              "PlayerMoveOuterActor sub_actor_1bc mismatch");
#endif

/* Render node passed to PlayerMove_Update_0044. */
typedef struct PlayerMoveRenderNode {
    PlayerMoveOuterActor *owner_00;   /* 0x00: owning outer actor */
    u8 pad_04[0x10U];            /* 0x04: unreferenced padding */
    const PlayerMoveRenderDesc *desc_14; /* 0x14: step/divisor descriptor */
    u8 pad_18[0x78U];            /* 0x18: unreferenced padding */
    s32 step_90;                      /* 0x90: current node step index */
} PlayerMoveRenderNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveRenderNode, desc_14) == 0x14U,
              "PlayerMoveRenderNode desc_14 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveRenderNode, step_90) == 0x90U,
              "PlayerMoveRenderNode step_90 mismatch");
#endif

#endif /* PLAYER_MOVEMENT_YAW_HEIGHT_AMMO_H */
