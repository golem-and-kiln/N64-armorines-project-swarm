#ifndef ACTOR_ENTITY_SLOTS_PART06_H
#define ACTOR_ENTITY_SLOTS_PART06_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_SLOT_BITMASK_WIDTH     5
#define ACTOR_SLOT_SPECIAL_MIN       0x0E
#define ACTOR_SLOT_SPECIAL_MAX       0x10
#define ACTOR_SLOT_WEAPON_SLOTS      0x11
#define ACTOR_SLOT_AMMO_SLOTS        0x0F
#define ACTOR_SLOT_OWNED_SLOTS       0x12
#define ACTOR_SLOT_NONE              (-1)
#define ACTOR_SLOT_QUERY_AMMO_CAP    0xC8
#define ACTOR_SLOT_HEALTH_FULL       0x6400

#define ACTOR_SLOT_DESC_FALLBACK_A   82.94400024414062f
#define ACTOR_SLOT_DESC_SCALE_09     0.9
#define ACTOR_SLOT_DESC_FALLBACK_B   92.15999603271484f

#define ACTOR_SESSION_SHARED_AMMO    0x00000004U

/* Ammo type and capacity pair referenced by ActorSlotItemDesc::ammo_desc. */
typedef struct ActorSlotAmmoDesc {
    s16 ammo_type; /* 0x00: ammo slot index (-1 if none) */
    s16 max_ammo;  /* 0x02: maximum ammo capacity */
} ActorSlotAmmoDesc;

STATIC_ASSERT(offsetof(ActorSlotAmmoDesc, ammo_type) == 0x00U, "ActorSlotAmmoDesc ammo_type mismatch");
STATIC_ASSERT(offsetof(ActorSlotAmmoDesc, max_ammo) == 0x02U, "ActorSlotAmmoDesc max_ammo mismatch");

/* Item/weapon table entry stored in kRenderTable_0017. */
typedef struct ActorSlotItemDesc {
    u8 reserved_00[0x20U];        /* TODO: identify item fields 0x00-0x1F */
    ActorSlotAmmoDesc *ammo_desc; /* 0x20: optional ammo type/capacity descriptor */
} ActorSlotItemDesc;

STATIC_ASSERT(offsetof(ActorSlotItemDesc, ammo_desc) == 0x20U, "ActorSlotItemDesc ammo_desc mismatch");

/* Pickup table entry returned by RenderLight_Get_0038. */
typedef struct ActorSlotPickupEntry {
    u8 reserved_00[0x08U]; /* TODO: identify pickup header fields 0x00-0x07 */
    s16 ammo_type;         /* 0x08: ammo slot index (-1 if none) */
} ActorSlotPickupEntry;

STATIC_ASSERT(offsetof(ActorSlotPickupEntry, ammo_type) == 0x08U, "ActorSlotPickupEntry ammo_type mismatch");

/* Static actor descriptor referenced by ActorSlotEntity::desc. */
typedef struct ActorSlotEntityDesc {
    u8 reserved_00[0x30U]; /* TODO: identify descriptor fields 0x00-0x2F */
    f32 height_30;         /* 0x30: base height scaled by 0.9 in ActorSlot_Calc_0064 */
} ActorSlotEntityDesc;

STATIC_ASSERT(offsetof(ActorSlotEntityDesc, height_30) == 0x30U, "ActorSlotEntityDesc height_30 mismatch");

/* Camera/target state referenced by ActorSlotEntity::camera. */
typedef struct ActorSlotCamera {
    u8 reserved_00[0x118U]; /* TODO: identify camera fields 0x000-0x117 */
    Vec3f world_pos;        /* 0x118: world position passed to Hud_Update_0143 */
} ActorSlotCamera;

STATIC_ASSERT(offsetof(ActorSlotCamera, world_pos) == 0x118U, "ActorSlotCamera world_pos mismatch");

/* Active audio handle stored on ActorSlotEntity::sound_handle_a / sound_handle_b. */
typedef struct ActorSlotSoundHandle {
    u32 reserved_00[3]; /* TODO: identify sound handle fields 0x00-0x0B */
    s32 sound_id;       /* 0x0C: active sound ID passed to Hud_Update_0119 */
} ActorSlotSoundHandle;

STATIC_ASSERT(offsetof(ActorSlotSoundHandle, sound_id) == 0x0CU, "ActorSlotSoundHandle sound_id mismatch");

/* Session flags word overlaid at gWorldState_0093. */
typedef struct ActorSlotSessionFlags {
    u32 flags_00; /* 0x00: session flags (bit 2 selects max owned ammo) */
} ActorSlotSessionFlags;

/* World gate word overlaid at gWorldState_0098. */
typedef struct ActorSlotWorldGate {
    s32 disabled; /* 0x00: non-zero disables sound handle updates */
} ActorSlotWorldGate;

/* Primary actor slot controller state accessed by ActorSlot_*_0055..0070. */
typedef struct ActorSlotEntity {
    u32 reserved_00;                         /* TODO: identify header word at 0x000 */
    Vec3f pos;                               /* 0x004: current world position */
    s32 sector_10;                           /* 0x010: current world grid sector */
    const ActorSlotEntityDesc *desc;         /* 0x014: static actor descriptor */
    u8 reserved_18[0x29CU];                  /* TODO: identify fields 0x018-0x2B3 */
    Vec3f prev_pos;                          /* 0x2B4: mirrored world position */
    s32 prev_sector_2c0;                     /* 0x2C0: mirrored world grid sector */
    u8 reserved_2c4[0x2A0U];                 /* TODO: identify fields 0x2C4-0x563 */
    u8 special_ammo_564;                     /* 0x564: ammo count for special weapons 14 and 15 */
    u8 reserved_565[0x0FU];                  /* TODO: identify fields 0x565-0x573 */
    ActorSlotCamera *camera;                 /* 0x574: camera context holding world_pos at 0x118 */
    u32 reserved_578;                        /* TODO: identify field at 0x578 */
    s32 health_57c;                          /* 0x57C: fixed-point health compared against 0x6400 */
    u8 reserved_580[0x06U];                  /* TODO: identify fields 0x580-0x585 */
    u8 bit_flags_586;                        /* 0x586: 5-bit status/flag mask */
    u8 reserved_587[0x07U];                  /* TODO: identify fields 0x587-0x58D */
    s16 slot_58e;                            /* 0x58E: sentinel slot accessed when ammo_type is -1 */
    s16 ammo[ACTOR_SLOT_AMMO_SLOTS];         /* 0x590: ammo counts indexed by ammo_type */
    s8 owned_weapons[ACTOR_SLOT_OWNED_SLOTS];/* 0x5AE: owned weapon flags indexed by weapon ID */
    s16 weapon_limit_5c0;                    /* 0x5C0: active weapon / threshold ID */
    u8 reserved_5c2[0x6C2U];                 /* TODO: identify fields 0x5C2-0xC83 */
    ActorSlotSoundHandle *sound_handle_a;    /* 0xC84: primary actor sound handle */
    ActorSlotSoundHandle *sound_handle_b;    /* 0xC88: secondary actor sound handle */
} ActorSlotEntity;

STATIC_ASSERT(offsetof(ActorSlotEntity, pos) == 0x004U, "ActorSlotEntity pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, sector_10) == 0x010U, "ActorSlotEntity sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotEntity, desc) == 0x014U, "ActorSlotEntity desc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, prev_pos) == 0x2B4U, "ActorSlotEntity prev_pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, prev_sector_2c0) == 0x2C0U, "ActorSlotEntity prev_sector_2c0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, special_ammo_564) == 0x564U,
              "ActorSlotEntity special_ammo_564 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, camera) == 0x574U, "ActorSlotEntity camera mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, health_57c) == 0x57CU, "ActorSlotEntity health_57c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, bit_flags_586) == 0x586U, "ActorSlotEntity bit_flags_586 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_58e) == 0x58EU, "ActorSlotEntity slot_58e mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, ammo) == 0x590U, "ActorSlotEntity ammo mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, owned_weapons) == 0x5AEU, "ActorSlotEntity owned_weapons mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, weapon_limit_5c0) == 0x5C0U,
              "ActorSlotEntity weapon_limit_5c0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, sound_handle_a) == 0xC84U, "ActorSlotEntity sound_handle_a mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, sound_handle_b) == 0xC88U, "ActorSlotEntity sound_handle_b mismatch");
#endif

#endif /* ACTOR_ENTITY_SLOTS_PART06_H */
