#ifndef ANIM_SYSTEM_PART05_H
#define ANIM_SYSTEM_PART05_H

#include "common.h"
#include "types/swarm_structs.h"

#define ANIM_ENTITY_FLAG_ACTIVE_DL       0x00000100U
#define ANIM_ENTITY_FLAG_COLLIDED        0x00001000U
#define ANIM_ENTITY_FLAG_NO_TRAIL        0x00008000U
#define ANIM_ENTITY_FLAG_MODE_10000      0x00010000U
#define ANIM_ENTITY_FLAG_MODE_20000      0x00020000U
#define ANIM_ENTITY_FLAG_FALLING         0x00040000U
#define ANIM_ENTITY_FLAG_SKIP_ANIM_MASK  0x00030000U
#define ANIM_ENTITY_FLAG_SKIP_FX_MASK    0x00072000U
#define ANIM_ENTITY_FLAG_SKIP_ACCEL_MASK 0x00070000U
#define ANIM_ENTITY_FLAG_REVERSE_BOUNCE  0x04000000U

#define ANIM_TYPE_FLAG_LINEAR_SCALE      0x00001000U
#define ANIM_TYPE_FLAG_HOMING            0x00040000U
#define ANIM_TYPE_FLAG_MARK_HIT          0x00000800U
#define ANIM_TYPE_FLAG_SKIP_PRIMARY_DL   0x10000000U
#define ANIM_TYPE_FLAG_SKIP_ALT_DL       0x20000000U

#define ANIM_HIT_FLAG_PRIMARY_ALT_DL     0x01000000U
#define ANIM_ACTOR_FLAG_PLAYER_GROUP     0x00300000U
#define ANIM_ACTOR_FLAG_INACTIVE_BIT8    0x00000100U

#define ANIM_FX_PRIMARY_FLAG_ACTOR       4U
#define ANIM_FX_PRIMARY_FLAG_KIND        0x40U
#define ANIM_FX_SECONDARY_FLAG_ACTOR     8U

#define ANIM_MODE_BOUNCE_START           (-7)
#define ANIM_MODE_GROUNDED               (-3)

#define ANIM_TABLE_0006_ENTRY_COUNT      1

typedef s32 (*AnimCollisionHookFn)(void *player, void *entry);

/* Camera tick descriptor in kCameraTable_0008. */
typedef struct AnimCameraTick {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    f32 delta_time;  /* 0x04: per-frame step delta */
} AnimCameraTick;

STATIC_ASSERT(offsetof(AnimCameraTick, delta_time) == 0x04U, "AnimCameraTick delta_time mismatch");

/* Acceleration and speed limit effect IDs referenced from AnimObjectType+0x30. */
typedef struct AnimAccelConfig {
    u8 reserved_00[0x10]; /* TODO: identify fields 0x00-0x0F */
    u16 accel_fx_id;      /* 0x10: acceleration lookup key passed to ActorFx_Calc_0066 */
    u16 max_speed_fx_id;  /* 0x12: speed limit lookup key passed to ActorFx_Calc_0066 */
} AnimAccelConfig;

STATIC_ASSERT(offsetof(AnimAccelConfig, accel_fx_id) == 0x10U, "AnimAccelConfig accel_fx_id mismatch");
STATIC_ASSERT(offsetof(AnimAccelConfig, max_speed_fx_id) == 0x12U, "AnimAccelConfig max_speed_fx_id mismatch");

/* Shared object type descriptor referenced at AnimEntity+0x100. */
typedef struct AnimObjectType {
    u32 flags;                        /* 0x00: type behavior bitflags */
    u8 reserved_04[0x0A];             /* TODO: identify fields 0x04-0x0D */
    s16 turn_rate_deg;                /* 0x0E: homing turn limit in degrees */
    u32 reserved_10[8];               /* TODO: identify fields 0x10-0x2F */
    const AnimAccelConfig *accel_cfg; /* 0x30: acceleration parameter block */
} AnimObjectType;

STATIC_ASSERT(offsetof(AnimObjectType, flags) == 0x00U, "AnimObjectType flags mismatch");
STATIC_ASSERT(offsetof(AnimObjectType, turn_rate_deg) == 0x0EU, "AnimObjectType turn_rate_deg mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimObjectType, accel_cfg) == 0x30U, "AnimObjectType accel_cfg mismatch");
#endif

/* Actor/target structure referenced at AnimEntity+0x114 and AnimEntity+0x11C. */
typedef struct AnimTargetActor {
    u8 active_type;       /* 0x00: active type tag (1 = active) */
    u8 reserved_01[3];    /* TODO: identify bytes 0x01-0x03 */
    Vec3f pos;            /* 0x04: world position */
    void *sector;         /* 0x10: current ground sector pointer */
    u8 reserved_14[0xCC]; /* TODO: identify fields 0x14-0xDF */
    u32 status_flags;     /* 0xE0: actor capability/status flags */
} AnimTargetActor;

STATIC_ASSERT(offsetof(AnimTargetActor, active_type) == 0x00U, "AnimTargetActor active_type mismatch");
STATIC_ASSERT(offsetof(AnimTargetActor, pos) == 0x04U, "AnimTargetActor pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimTargetActor, sector) == 0x10U, "AnimTargetActor sector mismatch");
STATIC_ASSERT(offsetof(AnimTargetActor, status_flags) == 0xE0U, "AnimTargetActor status_flags mismatch");
#endif

/* Descriptor header referenced at AnimEntity+0x14. */
typedef struct AnimEntityDesc {
    s32 kind; /* 0x00: entity descriptor kind tag */
} AnimEntityDesc;

STATIC_ASSERT(offsetof(AnimEntityDesc, kind) == 0x00U, "AnimEntityDesc kind mismatch");

/* Linked player node iterated via gAnimState_0048. */
typedef struct AnimPlayerNode {
    u32 reserved_00;               /* TODO: identify word at 0x00 */
    Vec3f pos;                     /* 0x04: player world position */
    u8 reserved_10[0x50];          /* TODO: identify fields 0x10-0x5F */
    f32 y_offset;                  /* 0x60: vertical base offset */
    u8 reserved_64[0x518];         /* TODO: identify fields 0x64-0x57B */
    s32 active_flag;               /* 0x57C: non-zero when player node is active */
    u8 reserved_580[0x90];         /* TODO: identify fields 0x580-0x60F */
    s16 state_id;                  /* 0x610: player state identifier (2 = inactive) */
    u16 reserved_612;              /* TODO: identify halfword at 0x612 */
    u8 reserved_614[0x6FC];        /* TODO: identify fields 0x614-0xD0F */
    struct AnimPlayerNode *next;   /* 0xD10: next player node in list */
} AnimPlayerNode;

STATIC_ASSERT(offsetof(AnimPlayerNode, pos) == 0x04U, "AnimPlayerNode pos mismatch");
STATIC_ASSERT(offsetof(AnimPlayerNode, y_offset) == 0x60U, "AnimPlayerNode y_offset mismatch");
STATIC_ASSERT(offsetof(AnimPlayerNode, active_flag) == 0x57CU, "AnimPlayerNode active_flag mismatch");
STATIC_ASSERT(offsetof(AnimPlayerNode, state_id) == 0x610U, "AnimPlayerNode state_id mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimPlayerNode, next) == 0xD10U, "AnimPlayerNode next mismatch");
#endif

/* Animated projectile/effect entity updated by Anim_Update_0065..0067. */
typedef struct AnimEntity {
    u16 slot_00;                  /* TODO: identify halfword at 0x00 */
    u16 instance_id;              /* 0x02: entity instance/variant identifier */
    Vec3f pos;                    /* 0x04: world position */
    void *surface;                /* 0x10: current ground sector/surface pointer */
    const AnimEntityDesc *desc;   /* 0x14: entity descriptor pointer */
    Vec3f vel;                    /* 0x18: linear velocity vector */
    u8 reserved_24[0x28];         /* TODO: identify fields 0x24-0x4B */
    u32 flags;                    /* 0x4C: entity state flags */
    u8 reserved_50[0xB0];         /* TODO: identify fields 0x50-0xFF */
    const AnimObjectType *type_desc; /* 0x100: shared object type descriptor */
    u8 reserved_104[0x10];        /* TODO: identify fields 0x104-0x113 */
    const AnimTargetActor *owner_114; /* 0x114: owner/source actor reference */
    u32 reserved_118;             /* TODO: identify word at 0x118 */
    AnimTargetActor *target_11c;  /* 0x11C: homing/impact target actor */
    u32 reserved_120;             /* TODO: identify word at 0x120 */
    f32 lifetime_124;             /* 0x124: remaining lifetime (< 0 skips update) */
    f32 anim_timer_128;           /* 0x128: animation phase accumulator */
    f32 rate_12c;                 /* 0x12C: playback/decay rate multiplier */
    s16 phase_130;                /* 0x130: discrete phase/countdown counter */
    u16 reserved_132;             /* TODO: identify halfword at 0x132 */
    f32 scale_x_134;              /* 0x134: X scale parameter */
    f32 scale_y_138;              /* 0x138: Y scale parameter */
    f32 scale_z_13c;              /* 0x13C: Z scale parameter */
    f32 scale_rate_x_140;         /* 0x140: X scale rate/target multiplier */
    f32 scale_rate_y_144;         /* 0x144: Y scale rate/target multiplier */
    f32 scale_rate_z_148;         /* 0x148: Z scale rate/target multiplier */
    Vec3f prev_pos;               /* 0x14C: previous frame world position */
    Vec3f dir;                    /* 0x158: normalized facing/travel direction */
    Vec3f ang_rot;                /* 0x164: angular orientation vector */
    Vec3f ang_vel;                /* 0x170: angular velocity vector */
    u8 reserved_17c[0x1C];        /* TODO: identify fields 0x17C-0x197 */
    u32 hit_flags_198;            /* 0x198: collision/hit state flags */
    u8 reserved_19c;              /* TODO: identify byte at 0x19C */
    u8 hit_flag_19d;              /* 0x19D: primary display-list hit flag */
    u16 reserved_19e;             /* TODO: identify halfword at 0x19E */
    f32 contact_val_1a0;          /* 0x1A0: surface contact scalar */
    u8 reserved_1a4[0x10];        /* TODO: identify fields 0x1A4-0x1B3 */
    s8 anim_mode;                 /* 0x1B4: animation/bounce state mode */
    s8 alpha_1b5;                 /* 0x1B5: signed fade/alpha byte */
} AnimEntity;

STATIC_ASSERT(offsetof(AnimEntity, instance_id) == 0x02U, "AnimEntity instance_id mismatch");
STATIC_ASSERT(offsetof(AnimEntity, pos) == 0x04U, "AnimEntity pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimEntity, surface) == 0x10U, "AnimEntity surface mismatch");
STATIC_ASSERT(offsetof(AnimEntity, desc) == 0x14U, "AnimEntity desc mismatch");
STATIC_ASSERT(offsetof(AnimEntity, vel) == 0x18U, "AnimEntity vel mismatch");
STATIC_ASSERT(offsetof(AnimEntity, flags) == 0x4CU, "AnimEntity flags mismatch");
STATIC_ASSERT(offsetof(AnimEntity, type_desc) == 0x100U, "AnimEntity type_desc mismatch");
STATIC_ASSERT(offsetof(AnimEntity, owner_114) == 0x114U, "AnimEntity owner_114 mismatch");
STATIC_ASSERT(offsetof(AnimEntity, target_11c) == 0x11CU, "AnimEntity target_11c mismatch");
STATIC_ASSERT(offsetof(AnimEntity, lifetime_124) == 0x124U, "AnimEntity lifetime_124 mismatch");
STATIC_ASSERT(offsetof(AnimEntity, anim_timer_128) == 0x128U, "AnimEntity anim_timer_128 mismatch");
STATIC_ASSERT(offsetof(AnimEntity, rate_12c) == 0x12CU, "AnimEntity rate_12c mismatch");
STATIC_ASSERT(offsetof(AnimEntity, phase_130) == 0x130U, "AnimEntity phase_130 mismatch");
STATIC_ASSERT(offsetof(AnimEntity, scale_x_134) == 0x134U, "AnimEntity scale_x_134 mismatch");
STATIC_ASSERT(offsetof(AnimEntity, prev_pos) == 0x14CU, "AnimEntity prev_pos mismatch");
STATIC_ASSERT(offsetof(AnimEntity, dir) == 0x158U, "AnimEntity dir mismatch");
STATIC_ASSERT(offsetof(AnimEntity, ang_rot) == 0x164U, "AnimEntity ang_rot mismatch");
STATIC_ASSERT(offsetof(AnimEntity, ang_vel) == 0x170U, "AnimEntity ang_vel mismatch");
STATIC_ASSERT(offsetof(AnimEntity, hit_flags_198) == 0x198U, "AnimEntity hit_flags_198 mismatch");
STATIC_ASSERT(offsetof(AnimEntity, hit_flag_19d) == 0x19DU, "AnimEntity hit_flag_19d mismatch");
STATIC_ASSERT(offsetof(AnimEntity, contact_val_1a0) == 0x1A0U, "AnimEntity contact_val_1a0 mismatch");
STATIC_ASSERT(offsetof(AnimEntity, anim_mode) == 0x1B4U, "AnimEntity anim_mode mismatch");
STATIC_ASSERT(offsetof(AnimEntity, alpha_1b5) == 0x1B5U, "AnimEntity alpha_1b5 mismatch");
#endif

/* Velocity mirror context referenced by gAnimState_0031. */
typedef struct AnimState31Ctx {
    u8 reserved_00[0xD8]; /* TODO: identify fields 0x00-0xD7 */
    Vec3f vel;            /* 0xD8: mirrored entity velocity vector */
} AnimState31Ctx;

STATIC_ASSERT(offsetof(AnimState31Ctx, vel) == 0xD8U, "AnimState31Ctx vel mismatch");

/* Collision state block overlaid on gRenderState_0085. */
typedef struct AnimRenderCollisionState {
    SwarmActorInstance *primary_actor; /* 0x00: primary hit actor pointer */
    u32 reserved_04;                   /* TODO: identify word at 0x04 */
    Vec3f primary_pos;                 /* 0x08: primary hit contact position */
    u8 reserved_14[0x74];              /* TODO: identify fields 0x14-0x87 */
    s32 slot_88_active;                /* 0x88: secondary slot A active flag */
    u32 reserved_8c;                   /* TODO: identify word at 0x8C */
    Vec3f slot_90_pos;                 /* 0x90: secondary slot A position */
    s32 slot_9c_active;                /* 0x9C: secondary slot B active flag */
    Vec3f slot_a0_pos;                 /* 0xA0: secondary slot B position */
    u32 reserved_ac[2];                /* TODO: identify words at 0xAC-0xB3 */
    s32 slot_b4_active;                /* 0xB4: secondary slot C active flag */
    Vec3f slot_b8_pos;                 /* 0xB8: secondary slot C position */
    s32 slot_c4_active;                /* 0xC4: secondary slot D active flag */
    Vec3f slot_c8_pos;                 /* 0xC8: secondary slot D position */
} AnimRenderCollisionState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimRenderCollisionState, primary_pos) == 0x08U,
              "AnimRenderCollisionState primary_pos mismatch");
STATIC_ASSERT(offsetof(AnimRenderCollisionState, slot_88_active) == 0x88U,
              "AnimRenderCollisionState slot_88_active mismatch");
STATIC_ASSERT(offsetof(AnimRenderCollisionState, slot_90_pos) == 0x90U,
              "AnimRenderCollisionState slot_90_pos mismatch");
STATIC_ASSERT(offsetof(AnimRenderCollisionState, slot_9c_active) == 0x9CU,
              "AnimRenderCollisionState slot_9c_active mismatch");
STATIC_ASSERT(offsetof(AnimRenderCollisionState, slot_a0_pos) == 0xA0U,
              "AnimRenderCollisionState slot_a0_pos mismatch");
STATIC_ASSERT(offsetof(AnimRenderCollisionState, slot_b4_active) == 0xB4U,
              "AnimRenderCollisionState slot_b4_active mismatch");
STATIC_ASSERT(offsetof(AnimRenderCollisionState, slot_b8_pos) == 0xB8U,
              "AnimRenderCollisionState slot_b8_pos mismatch");
STATIC_ASSERT(offsetof(AnimRenderCollisionState, slot_c4_active) == 0xC4U,
              "AnimRenderCollisionState slot_c4_active mismatch");
STATIC_ASSERT(offsetof(AnimRenderCollisionState, slot_c8_pos) == 0xC8U,
              "AnimRenderCollisionState slot_c8_pos mismatch");
#endif

/* Scalar word view for gAnimState_0037. */
typedef struct AnimFlagBox {
    s32 active; /* 0x00: active state flag */
} AnimFlagBox;

STATIC_ASSERT(sizeof(AnimFlagBox) == 0x04U, "AnimFlagBox size mismatch");

/* Entry in kAnimTable_0006 matching an entity instance_id to a player-collision callback. */
typedef struct AnimCollisionHookEntry {
    u32 reserved_00;                /* TODO: identify word at 0x00 */
    s16 instance_id;                /* 0x04: entity instance ID to match */
    u16 reserved_06;                /* TODO: identify halfword at 0x06 */
    u32 reserved_08;                /* TODO: identify word at 0x08 */
    AnimCollisionHookFn on_collide; /* 0x0C: callback invoked on player proximity match */
} AnimCollisionHookEntry;

STATIC_ASSERT(offsetof(AnimCollisionHookEntry, instance_id) == 0x04U,
              "AnimCollisionHookEntry instance_id mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(AnimCollisionHookEntry) == 0x10U, "AnimCollisionHookEntry size mismatch");
STATIC_ASSERT(offsetof(AnimCollisionHookEntry, on_collide) == 0x0CU,
              "AnimCollisionHookEntry on_collide mismatch");
#endif

#endif /* ANIM_SYSTEM_PART05_H */
