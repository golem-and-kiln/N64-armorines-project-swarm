#ifndef ACTOR_ENTITY_SLOTS_PART05_H
#define ACTOR_ENTITY_SLOTS_PART05_H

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
    u8 reserved_00[0x18U]; /* TODO: identify descriptor fields 0x00-0x17 */
    u8 subtype_18;         /* 0x18: subtype checked in ActorSlot_Update_0039 (1 or 2) */
} ActorSlotEntityDesc;

STATIC_ASSERT(offsetof(ActorSlotEntityDesc, subtype_18) == 0x18U,
              "ActorSlotEntityDesc subtype_18 mismatch");

/* Embedded mirror/render-mesh block at offset 0x2B0 of ActorSlotEntity. */
typedef struct ActorSlotMeshMirror {
    u32 reserved_00;       /* TODO: identify mirror header word at 0x00 */
    Vec3f pos;             /* 0x04: mirrored world position */
    s32 sector_10;         /* 0x10: mirrored world grid sector */
    u8 reserved_14[0x38U]; /* TODO: identify mirror fields 0x14-0x4B */
    Vec4f quat_4c;         /* 0x4C: mirrored orientation/vector block */
    f32 yaw_5c;            /* 0x5C: mirrored yaw angle */
    u8 reserved_60[0x80U]; /* TODO: identify mirror fields 0x60-0xDF */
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
    u32 reserved_00; /* TODO: identify header word at 0x00 */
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
    u8 reserved_00[0xBCU]; /* TODO: share CoreCmdEngineConfig layout */
    s32 pending_actor_b;   /* 0xBC: active actor config ID */
} ActorSlotEngineConfig;

STATIC_ASSERT(offsetof(ActorSlotEngineConfig, pending_actor_b) == 0xBCU,
              "ActorSlotEngineConfig pending_actor_b mismatch");

/* Auxiliary sync state passed to ActorSlot_Update_0050 and ActorSlot_Update_0051. */
typedef struct ActorSlotSyncState {
    u32 reserved_00;       /* TODO: identify header word at 0x00 */
    s32 slot_04;           /* TODO: confirm tracked ID/value at 0x04 */
    u8 reserved_08[0xACU]; /* TODO: identify fields 0x08-0xB3 */
    s32 slot_b4;           /* TODO: confirm sync status (1 / 3) at 0xB4 */
} ActorSlotSyncState;

STATIC_ASSERT(offsetof(ActorSlotSyncState, slot_04) == 0x04U,
              "ActorSlotSyncState slot_04 mismatch");
STATIC_ASSERT(offsetof(ActorSlotSyncState, slot_b4) == 0xB4U,
              "ActorSlotSyncState slot_b4 mismatch");

/* Primary actor slot node accessed by entity_slots_part05. */
typedef struct ActorSlotEntity {
    u32 reserved_00;                              /* TODO: identify header word at 0x000 */
    Vec3f pos;                                    /* 0x004: world position */
    s32 sector_10;                                /* 0x010: world grid sector */
    const ActorSlotEntityDesc *desc;              /* 0x014: static actor descriptor */
    u8 reserved_18[0x34U];                        /* TODO: identify fields 0x018-0x04B */
    Vec4f quat_4c;                                /* 0x04C: orientation/vector block */
    f32 yaw_5c;                                   /* 0x05C: yaw angle */
    u8 reserved_60[0x80U];                        /* TODO: identify fields 0x060-0x0DF */
    u32 flags_e0;                                 /* 0x0E0: status/visibility flags */
    u8 reserved_e4[0x0AU];                        /* TODO: identify fields 0x0E4-0x0ED */
    s8 slot_ee;                                   /* TODO: confirm byte flag cleared on 0x7FC change */
    u8 reserved_ef[0x61U];                        /* TODO: identify fields 0x0EF-0x14F */
    u32 flags_150;                                /* 0x150: event payload flags */
    s32 slot_154;                                 /* TODO: confirm field written on subtype 2 mount */
    u8 reserved_158[0x11CU];                      /* TODO: identify fields 0x158-0x273 */
    f32 slot_274;                                 /* TODO: confirm float copied to slot_6d8 */
    u8 reserved_278[0x38U];                       /* TODO: identify fields 0x278-0x2AF */
    ActorSlotMeshMirror mirror_2b0;               /* 0x2B0: mirrored mesh/transform sub-block */
    u8 reserved_394[0x1D0U];                      /* TODO: identify fields 0x394-0x563 */
    u8 special_ammo_564;                          /* 0x564: saturating counter / special ammo */
    u8 reserved_565[3];                           /* TODO: identify padding/bytes 0x565-0x567 */
    s32 slot_568;                                 /* TODO: confirm slot state ID at 0x568 */
    s32 slot_56c;                                 /* TODO: confirm slot sub-ID at 0x56C */
    u8 reserved_570[0x0CU];                       /* TODO: identify fields 0x570-0x57B */
    s32 health_57c;                               /* 0x57C: fixed-point health */
    s32 slot_580;                                 /* TODO: confirm checkpointed word at 0x580 */
    u16 stat_584;                                 /* TODO: confirm checkpointed halfword at 0x584 */
    u8 reserved_586[0x0AU];                       /* TODO: identify fields 0x586-0x58F */
    u16 ammo[ACTOR_SLOT_AMMO_SLOTS];              /* 0x590: ammo counts */
    u8 owned_weapons[ACTOR_SLOT_WEAPON_SLOTS];    /* 0x5AE: owned weapon flags */
    u8 reserved_5bf;                              /* TODO: identify byte at 0x5BF */
    u16 weapon_limit_5c0;                         /* 0x5C0: active weapon limit / slot */
    u16 slot_5c2[ACTOR_SLOT_EXTRA_SLOTS];         /* TODO: confirm 3 halfword slots at 0x5C2 */
    u32 reserved_5c8;                             /* TODO: identify word at 0x5C8 */
    s32 saved_5cc;                                /* 0x5CC: saved health_57c */
    s32 saved_5d0;                                /* 0x5D0: saved slot_580 */
    u16 saved_5d4;                                /* 0x5D4: saved stat_584 */
    u16 saved_ammo_5d6[ACTOR_SLOT_AMMO_SLOTS];    /* 0x5D6: saved ammo counts */
    u8 saved_owned_5f4[ACTOR_SLOT_WEAPON_SLOTS];  /* 0x5F4: saved owned weapon flags */
    u8 reserved_605;                              /* TODO: identify byte at 0x605 */
    u16 saved_weapon_limit_606;                   /* 0x606: saved weapon_limit_5c0 */
    u16 saved_608[ACTOR_SLOT_EXTRA_SLOTS];        /* 0x608: saved slot_5c2 */
    u8 reserved_60e[0x4AU];                       /* TODO: identify fields 0x60E-0x657 */
    void *slot_658;                               /* TODO: confirm command handle at 0x658 */
    u8 reserved_65c[0x7CU];                       /* TODO: identify fields 0x65C-0x6D7 */
    f32 slot_6d8;                                 /* TODO: confirm mounted float at 0x6D8 */
    u8 reserved_6dc[0x40U];                       /* TODO: identify fields 0x6DC-0x71B */
    u16 equipped_slot_71c;                        /* 0x71C: equipped weapon slot */
    u8 reserved_71e[0xA6U];                       /* TODO: identify fields 0x71E-0x7C3 */
    void *target_7c4;                             /* 0x7C4: linked target entity */
    s32 target_type_7c8;                          /* 0x7C8: linked target subtype */
    u8 reserved_7cc[0x14U];                       /* TODO: identify fields 0x7CC-0x7DF */
    f32 slot_7e0;                                 /* TODO: confirm float scalar at 0x7E0 */
    u32 reserved_7e4;                             /* TODO: identify word at 0x7E4 */
    s32 slot_7e8;                                 /* TODO: confirm flag at 0x7E8 */
    u8 reserved_7ec[0x10U];                       /* TODO: identify fields 0x7EC-0x7FB */
    s32 slot_7fc;                                 /* TODO: confirm action/anim code at 0x7FC */
    u8 reserved_800[0x510U];                      /* TODO: identify fields 0x800-0xD0F */
    struct ActorSlotEntity *next;                 /* 0xD10: next entity in slot list */
} ActorSlotEntity;

STATIC_ASSERT(offsetof(ActorSlotEntity, pos) == 0x004U, "ActorSlotEntity pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, sector_10) == 0x010U, "ActorSlotEntity sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotEntity, desc) == 0x014U, "ActorSlotEntity desc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, quat_4c) == 0x04CU, "ActorSlotEntity quat_4c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, yaw_5c) == 0x05CU, "ActorSlotEntity yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_e0) == 0x0E0U, "ActorSlotEntity flags_e0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_ee) == 0x0EEU, "ActorSlotEntity slot_ee mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, flags_150) == 0x150U, "ActorSlotEntity flags_150 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_154) == 0x154U, "ActorSlotEntity slot_154 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_274) == 0x274U, "ActorSlotEntity slot_274 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, mirror_2b0) == 0x2B0U, "ActorSlotEntity mirror_2b0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, special_ammo_564) == 0x564U,
              "ActorSlotEntity special_ammo_564 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_568) == 0x568U, "ActorSlotEntity slot_568 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_56c) == 0x56CU, "ActorSlotEntity slot_56c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, health_57c) == 0x57CU, "ActorSlotEntity health_57c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_580) == 0x580U, "ActorSlotEntity slot_580 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, stat_584) == 0x584U, "ActorSlotEntity stat_584 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, ammo) == 0x590U, "ActorSlotEntity ammo mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, owned_weapons) == 0x5AEU,
              "ActorSlotEntity owned_weapons mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, weapon_limit_5c0) == 0x5C0U,
              "ActorSlotEntity weapon_limit_5c0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_5c2) == 0x5C2U, "ActorSlotEntity slot_5c2 mismatch");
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
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_658) == 0x658U, "ActorSlotEntity slot_658 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_6d8) == 0x6D8U, "ActorSlotEntity slot_6d8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, equipped_slot_71c) == 0x71CU,
              "ActorSlotEntity equipped_slot_71c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, target_7c4) == 0x7C4U, "ActorSlotEntity target_7c4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, target_type_7c8) == 0x7C8U,
              "ActorSlotEntity target_type_7c8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_7e0) == 0x7E0U, "ActorSlotEntity slot_7e0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_7e8) == 0x7E8U, "ActorSlotEntity slot_7e8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_7fc) == 0x7FCU, "ActorSlotEntity slot_7fc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, next) == 0xD10U, "ActorSlotEntity next mismatch");
#endif

#endif /* ACTOR_ENTITY_SLOTS_PART05_H */
