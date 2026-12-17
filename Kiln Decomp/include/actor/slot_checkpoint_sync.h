#ifndef ACTOR_SLOT_CHECKPOINT_SYNC_H
#define ACTOR_SLOT_CHECKPOINT_SYNC_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_SLOT_AMMO_SLOTS         0x0F
#define ACTOR_SLOT_WEAPON_SLOTS       0x11
#define ACTOR_SLOT_EXTRA_SLOTS        0x03

#define ACTOR_SLOT_SUBTYPE_MIN        1U
#define ACTOR_SLOT_SUBTYPE_MAX        2U
#define ACTOR_SLOT_MOUNT_EVENT_66     0x66U
#define ACTOR_SLOT_STATE_MOUNT_1F     0x1F
#define ACTOR_SLOT_MOUNT_BOOT_STEP_8  8
#define ACTOR_SLOT_FLAG_MOUNT_CLEAR   0x00012000U
#define ACTOR_SLOT_MIRROR_FLAG_20000  0x00020000U

#define ACTOR_SLOT_HEALTH_FULL        0x6400
#define ACTOR_SLOT_WORLD_MODE_32      0x20U

#define ACTOR_SLOT_STATE_WAIT_3       3
#define ACTOR_SLOT_STATE_HOLD_MIN     4
#define ACTOR_SLOT_STATE_HOLD_SPAN    2U
#define ACTOR_SLOT_STATE_ACTIVE_MIN   2
#define ACTOR_SLOT_STATE_ACTIVE_SPAN  2U

#define ACTOR_SLOT_CMD_FLAG_1         1
#define ACTOR_SLOT_SYNC_ACTIVE        1
#define ACTOR_SLOT_SYNC_CLEARED       3
#define ACTOR_SLOT_HUD_EVENT_012F     0x12F

#define ACTOR_SLOT_COUNTER_LIMIT      0x65U
#define ACTOR_SLOT_COUNTER_MAX        0x64U

#define ACTOR_SLOT_CALC_BASE_585      585.0f
#define ACTOR_SLOT_CALC_INV_15        0.06666667014360428f
#define ACTOR_SLOT_SCALE_ONE_F        1.0f
#define ACTOR_SLOT_SCALE_ONE_D        1.0

/* Static descriptor attached to an actor slot entity (0x14). */
typedef struct ActorSlotEntityDesc {
    u8 pad_00[0x18U]; /* 0x00: unreferenced padding */
    u8 subtype_18;         /* 0x18: subtype checked in ActorSlot_Update_0039 (1 or 2) */
} ActorSlotEntityDesc;

STATIC_ASSERT(offsetof(ActorSlotEntityDesc, subtype_18) == 0x18U,
              "ActorSlotEntityDesc subtype_18 mismatch");

/* Embedded mirror/render-mesh block at offset 0x2B0 of ActorSlotEntity. */
typedef struct ActorSlotMeshMirror {
    u32 pad_00;       /* 0x00: unreferenced padding */
    Vec3f pos;             /* 0x04: mirrored world position */
    s32 sector_10;         /* 0x10: mirrored world grid sector */
    u8 pad_14[0x38U]; /* 0x14: unreferenced padding */
    Vec4f quat_4c;         /* 0x4C: mirrored orientation/vector block */
    f32 yaw_5c;            /* 0x5C: mirrored yaw angle */
    u8 pad_60[0x80U]; /* 0x60: unreferenced padding */
    u32 flags_e0;          /* 0xE0: mirror flags cleared in ActorSlot_Update_0053 */
} ActorSlotMeshMirror;

STATIC_ASSERT(sizeof(ActorSlotMeshMirror) == 0xE4U, "ActorSlotMeshMirror size mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshMirror, pos) == 0x04U, "ActorSlotMeshMirror pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshMirror, sector_10) == 0x10U,
              "ActorSlotMeshMirror sector_10 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshMirror, quat_4c) == 0x4CU,
              "ActorSlotMeshMirror quat_4c mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshMirror, yaw_5c) == 0x5CU,
              "ActorSlotMeshMirror yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshMirror, flags_e0) == 0xE0U,
              "ActorSlotMeshMirror flags_e0 mismatch");

/* Global frame timing view overlaid at kCameraTable_0008. */
typedef struct ActorSlotFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;  /* 0x04: per-frame delta time */
} ActorSlotFrameTiming;

STATIC_ASSERT(offsetof(ActorSlotFrameTiming, frame_step) == 0x04U,
              "ActorSlotFrameTiming frame_step mismatch");

/* World state mask overlaid at gWorldState_0094. */
typedef struct ActorSlotWorldState94 {
    u32 active_mask; /* 0x00: active world mode mask */
} ActorSlotWorldState94;

/* World gate word overlaid at gWorldState_0098. */
typedef struct ActorSlotWorldGate {
    s32 disabled; /* 0x00: non-zero skips RenderMesh_Update_0060 */
} ActorSlotWorldGate;

/* Pointer slot overlaid at kActorTable_0049. */
typedef struct ActorSlotPtrSlot {
    void *value; /* 0x00: active actor/text table pointer */
} ActorSlotPtrSlot;

/* Engine config view at gEngineConfig exposing pending_actor_b at 0xBC. */
typedef struct ActorSlotEngineConfig {
    u8 pad_00[0xBCU]; /* 0x00: unreferenced padding */
    s32 pending_actor_b;   /* 0xBC: active actor config ID */
} ActorSlotEngineConfig;

STATIC_ASSERT(offsetof(ActorSlotEngineConfig, pending_actor_b) == 0xBCU,
              "ActorSlotEngineConfig pending_actor_b mismatch");

/* Auxiliary sync state passed to ActorSlot_Update_0050 and ActorSlot_Update_0051. */
typedef struct ActorSlotSyncState {
    u32 pad_00;       /* 0x00: unreferenced padding */
    s32 tracked_value_04;  /* 0x04: tracked sync value compared on update */
    u8 pad_08[0xACU]; /* 0x08: unreferenced padding */
    s32 sync_status_b4;    /* 0xB4: sync status state (1 = active, 3 = cleared) */
} ActorSlotSyncState;

STATIC_ASSERT(offsetof(ActorSlotSyncState, tracked_value_04) == 0x04U,
              "ActorSlotSyncState tracked_value_04 mismatch");
STATIC_ASSERT(offsetof(ActorSlotSyncState, sync_status_b4) == 0xB4U,
              "ActorSlotSyncState sync_status_b4 mismatch");

/* Primary actor slot node accessed by slot_checkpoint_sync. */
typedef struct ActorSlotEntity {
    u32 pad_00;                              /* 0x00: unreferenced padding */
    Vec3f pos;                                    /* 0x004: world position */
    s32 sector_10;                                /* 0x010: world grid sector */
    const ActorSlotEntityDesc *desc;              /* 0x014: static actor descriptor */
    u8 pad_18[0x34U];                        /* 0x18: unreferenced padding */
    Vec4f quat_4c;                                /* 0x04C: orientation/vector block */
    f32 yaw_5c;                                   /* 0x05C: yaw angle */
    u8 pad_60[0x80U];                        /* 0x60: unreferenced padding */
    u32 flags_e0;                                 /* 0x0E0: status/visibility flags */
    u8 pad_e4[0x0AU];                        /* 0xE4: unreferenced padding */
    s8 action_lock_ee;                            /* 0x0EE: byte flag cleared when action_code_7fc changes */
    u8 pad_ef[0x61U];                        /* 0xEF: unreferenced padding */
    u32 flags_150;                                /* 0x150: event payload flags */
    s32 health_154;                               /* 0x154: mirrored health written on subtype 2 mount */
    u8 pad_158[0x11CU];                      /* 0x158: unreferenced padding */
    f32 mount_lean_274;                           /* 0x274: scalar copied into entity->lean_angle_6d8 on mount */
    u8 pad_278[0x38U];                       /* 0x278: unreferenced padding */
    ActorSlotMeshMirror mirror_2b0;               /* 0x2B0: mirrored mesh/transform sub-block */
    u8 pad_394[0x1D0U];                      /* 0x394: unreferenced padding */
    u8 special_ammo_564;                          /* 0x564: saturating counter / special ammo */
    u8 pad_565[3];                           /* 0x565: unreferenced padding */
    s32 state_mode_568;                           /* 0x568: slot state mode ID */
    s32 port_index_56c;                           /* 0x56C: slot port/sub-ID compared against target_id */
    u8 pad_570[0x0CU];                       /* 0x570: unreferenced padding */
    s32 health_57c;                               /* 0x57C: fixed-point health */
    s32 mount_health_580;                         /* 0x580: checkpointed mount/auxiliary health word */
    u16 checkpoint_stat_584;                      /* 0x584: checkpointed 16-bit stat/counter */
    u8 pad_586[0x0AU];                       /* 0x586: unreferenced padding */
    u16 ammo[ACTOR_SLOT_AMMO_SLOTS];              /* 0x590: ammo counts */
    u8 owned_weapons[ACTOR_SLOT_WEAPON_SLOTS];    /* 0x5AE: owned weapon flags */
    u8 pad_5bf;                              /* 0x5BF: unreferenced padding */
    u16 weapon_limit_5c0;                         /* 0x5C0: active weapon limit / slot */
    u16 extra_slots_5c2[ACTOR_SLOT_EXTRA_SLOTS];  /* 0x5C2: 3 checkpointed halfword weapon/zone slots */
    u32 pad_5c8;                             /* 0x5C8: unreferenced padding */
    s32 saved_5cc;                                /* 0x5CC: saved health_57c */
    s32 saved_5d0;                                /* 0x5D0: saved mount_health_580 */
    u16 saved_5d4;                                /* 0x5D4: saved checkpoint_stat_584 */
    u16 saved_ammo_5d6[ACTOR_SLOT_AMMO_SLOTS];    /* 0x5D6: saved ammo counts */
    u8 saved_owned_5f4[ACTOR_SLOT_WEAPON_SLOTS];  /* 0x5F4: saved owned weapon flags */
    u8 pad_605;                              /* 0x605: unreferenced padding */
    u16 saved_weapon_limit_606;                   /* 0x606: saved weapon_limit_5c0 */
    u16 saved_608[ACTOR_SLOT_EXTRA_SLOTS];        /* 0x608: saved extra_slots_5c2 */
    u8 pad_60e[0x4AU];                       /* 0x60E: unreferenced padding */
    void *controller_658;                         /* 0x658: controller/command handle passed to CoreCmd_Update_* */
    u8 pad_65c[0x7CU];                       /* 0x65C: unreferenced padding */
    f32 lean_angle_6d8;                           /* 0x6D8: mounted lean/roll scalar copied from target->mount_lean_274 */
    u8 pad_6dc[0x40U];                       /* 0x6DC: unreferenced padding */
    u16 equipped_slot_71c;                        /* 0x71C: equipped weapon slot */
    u8 pad_71e[0xA6U];                       /* 0x71E: unreferenced padding */
    void *target_7c4;                             /* 0x7C4: linked target entity */
    s32 target_type_7c8;                          /* 0x7C8: linked target subtype */
    u8 pad_7cc[0x14U];                       /* 0x7CC: unreferenced padding */
    f32 submerge_timer_7e0;                       /* 0x7E0: submerge/hazard timer scaled from 585.0f */
    u32 pad_7e4;                             /* 0x7E4: unreferenced padding */
    s32 submerge_alert_7e8;                       /* 0x7E8: non-zero forces ActorSlot_Calc_0054 to return 0.0f */
    u8 pad_7ec[0x10U];                       /* 0x7EC: unreferenced padding */
    s32 action_code_7fc;                          /* 0x7FC: animation/action code monitored for transitions */
    u8 pad_800[0x510U];                      /* 0x800: unreferenced padding */
    struct ActorSlotEntity *next;                 /* 0xD10: next entity in slot list */
} ActorSlotEntity;

STATIC_ASSERT(offsetof(ActorSlotEntity, pos) == 0x004U, "ActorSlotEntity pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, sector_10) == 0x010U, "ActorSlotEntity sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotEntity, desc) == 0x014U, "ActorSlotEntity desc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, quat_4c) == 0x04CU, "ActorSlotEntity quat_4c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, yaw_5c) == 0x05CU, "ActorSlotEntity yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_e0) == 0x0E0U, "ActorSlotEntity flags_e0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, action_lock_ee) == 0x0EEU, "ActorSlotEntity action_lock_ee mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_150) == 0x150U, "ActorSlotEntity flags_150 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, health_154) == 0x154U, "ActorSlotEntity health_154 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, mount_lean_274) == 0x274U, "ActorSlotEntity mount_lean_274 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, mirror_2b0) == 0x2B0U, "ActorSlotEntity mirror_2b0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, special_ammo_564) == 0x564U,
              "ActorSlotEntity special_ammo_564 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, state_mode_568) == 0x568U, "ActorSlotEntity state_mode_568 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, port_index_56c) == 0x56CU, "ActorSlotEntity port_index_56c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, health_57c) == 0x57CU, "ActorSlotEntity health_57c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, mount_health_580) == 0x580U, "ActorSlotEntity mount_health_580 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, checkpoint_stat_584) == 0x584U, "ActorSlotEntity checkpoint_stat_584 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, ammo) == 0x590U, "ActorSlotEntity ammo mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, owned_weapons) == 0x5AEU,
              "ActorSlotEntity owned_weapons mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, weapon_limit_5c0) == 0x5C0U,
              "ActorSlotEntity weapon_limit_5c0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, extra_slots_5c2) == 0x5C2U, "ActorSlotEntity extra_slots_5c2 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, saved_5cc) == 0x5CCU, "ActorSlotEntity saved_5cc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, saved_5d0) == 0x5D0U, "ActorSlotEntity saved_5d0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, saved_5d4) == 0x5D4U, "ActorSlotEntity saved_5d4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, saved_ammo_5d6) == 0x5D6U,
              "ActorSlotEntity saved_ammo_5d6 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, saved_owned_5f4) == 0x5F4U,
              "ActorSlotEntity saved_owned_5f4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, saved_weapon_limit_606) == 0x606U,
              "ActorSlotEntity saved_weapon_limit_606 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, saved_608) == 0x608U, "ActorSlotEntity saved_608 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, controller_658) == 0x658U, "ActorSlotEntity controller_658 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, lean_angle_6d8) == 0x6D8U, "ActorSlotEntity lean_angle_6d8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, equipped_slot_71c) == 0x71CU,
              "ActorSlotEntity equipped_slot_71c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, target_7c4) == 0x7C4U, "ActorSlotEntity target_7c4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, target_type_7c8) == 0x7C8U,
              "ActorSlotEntity target_type_7c8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, submerge_timer_7e0) == 0x7E0U, "ActorSlotEntity submerge_timer_7e0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, submerge_alert_7e8) == 0x7E8U, "ActorSlotEntity submerge_alert_7e8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, action_code_7fc) == 0x7FCU, "ActorSlotEntity action_code_7fc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, next) == 0xD10U, "ActorSlotEntity next mismatch");
#endif

#endif /* ACTOR_SLOT_CHECKPOINT_SYNC_H */
