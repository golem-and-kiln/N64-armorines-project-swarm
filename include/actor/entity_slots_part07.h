#ifndef ACTOR_ENTITY_SLOTS_PART07_H
#define ACTOR_ENTITY_SLOTS_PART07_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_SLOT_DESC_FILTER_PLAYER    0x0B
#define ACTOR_SLOT_DESC_FILTER_ANY       (-1)

#define ACTOR_SLOT_WORLD_MODE_ALT        1U
#define ACTOR_SLOT_MODEL_SINGLE_LOW      0x0066U
#define ACTOR_SLOT_MODEL_SINGLE_HIGH     0x0067U
#define ACTOR_SLOT_MODEL_MULTI_LOW       0x03E8U
#define ACTOR_SLOT_MODEL_MULTI_HIGH      0x03E9U

#define ACTOR_SLOT_SPECIAL_MIN           0x0E
#define ACTOR_SLOT_SPECIAL_MAX           0x10

#define ACTOR_SLOT_ANIM_INFO_LOAD_FLAG   0x00040000U
#define ACTOR_SLOT_ANIM_INFO_TAG         4

#define ACTOR_SLOT_POSE_FLAG_ACTIVE_7    0x00000080U
#define ACTOR_SLOT_POSE_FLAG_LOCK_8      0x00000100U
#define ACTOR_SLOT_POSE_FLAG_MASK_C0000  0x000C0000U

#define ACTOR_SLOT_RES_FLAG_ACTIVE       0x0001U
#define ACTOR_SLOT_RES_FLAG_SCALE_RATE   0x0800U

#define ACTOR_SLOT_STATE_EVENT_CODE      0x16
#define ACTOR_SLOT_STATE_ENTER_PARAM     0x0258
#define ACTOR_SLOT_STATE_ENTER_FLAGS     0x02000000

#define ACTOR_SLOT_ENV_TIMER_LIMIT       600.0f
#define ACTOR_SLOT_ENV_TIMER_STEP        37.5
#define ACTOR_SLOT_ENV_HEALTH_REF        150
#define ACTOR_SLOT_ENV_DAMAGE_DIVISOR    25
#define ACTOR_SLOT_RATE_BLEND_ALPHA      0.2
#define ACTOR_SLOT_DEFAULT_ANIM_RATE     1.0f

/* Actor model/health descriptor resolved from gSceneRegistry offset table 0x64. */
typedef struct ActorSlotDesc {
    u8 reserved_00[0x0CU];   /* TODO: identify descriptor fields 0x00-0x0B */
    s16 model_table_idx_0c;  /* 0x0C: index into kActorTable_0009 */
    s16 reserved_0e;         /* TODO: identify halfword at 0x0E */
    u32 reserved_10[2];      /* TODO: identify fields 0x10-0x17 */
    s32 base_health_18;      /* 0x18: base health value shifted left by 8 */
    u32 reserved_1c[7];      /* TODO: identify fields 0x1C-0x37 */
    Vec3f scale_38;          /* 0x38: default actor scale vector */
} ActorSlotDesc;

STATIC_ASSERT(offsetof(ActorSlotDesc, model_table_idx_0c) == 0x0CU,
              "ActorSlotDesc model_table_idx_0c mismatch");
STATIC_ASSERT(offsetof(ActorSlotDesc, base_health_18) == 0x18U,
              "ActorSlotDesc base_health_18 mismatch");
STATIC_ASSERT(offsetof(ActorSlotDesc, scale_38) == 0x38U,
              "ActorSlotDesc scale_38 mismatch");

/* Item/weapon table entry stored in kRenderTable_0017. */
typedef struct ActorSlotItemDesc {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    u16 model_id_04; /* 0x04: secondary render-set model ID */
    u16 reserved_06; /* TODO: identify halfword at 0x06 */
    s16 slot_08;     /* TODO: confirm semantic name of positive threshold at 0x08 */
} ActorSlotItemDesc;

STATIC_ASSERT(offsetof(ActorSlotItemDesc, model_id_04) == 0x04U,
              "ActorSlotItemDesc model_id_04 mismatch");
STATIC_ASSERT(offsetof(ActorSlotItemDesc, slot_08) == 0x08U,
              "ActorSlotItemDesc slot_08 mismatch");

/* Auxiliary actor sub-record referenced at offset 0x42C. */
typedef struct ActorSlotAux42C {
    u32 reserved_00[4]; /* TODO: identify fields 0x00-0x0F */
    s32 slot_10;        /* TODO: confirm semantic name of 0x10 field */
} ActorSlotAux42C;

STATIC_ASSERT(offsetof(ActorSlotAux42C, slot_10) == 0x10U, "ActorSlotAux42C slot_10 mismatch");

/* Actor profile/character config referenced at offset 0x570. */
typedef struct ActorSlotProfile {
    u8 reserved_00[0x32U]; /* TODO: identify fields 0x00-0x31 */
    s8 role_32;            /* 0x32: character selector (0 vs non-zero) */
    u8 reserved_33[0x0DU]; /* TODO: identify fields 0x33-0x3F */
    u8 alt_model_flag_40;  /* 0x40: selects kActorTable_0009[0] when enabled */
} ActorSlotProfile;

STATIC_ASSERT(offsetof(ActorSlotProfile, role_32) == 0x32U, "ActorSlotProfile role_32 mismatch");
STATIC_ASSERT(offsetof(ActorSlotProfile, alt_model_flag_40) == 0x40U,
              "ActorSlotProfile alt_model_flag_40 mismatch");

/* Camera target reference checked in ActorSlot_Get_0077. */
typedef struct ActorSlotTarget {
    u32 reserved_00[5]; /* TODO: identify fields 0x00-0x13 */
    void *desc_14;      /* 0x14: descriptor pointer compared against &gActorState_0005 */
} ActorSlotTarget;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotTarget, desc_14) == 0x14U, "ActorSlotTarget desc_14 mismatch");
#endif

/* Camera/controller context referenced by ActorSlotEntity::camera. */
typedef struct ActorSlotCamera {
    u8 reserved_00[0x118U];    /* TODO: identify fields 0x000-0x117 */
    Vec3f world_pos;           /* 0x118: camera world position */
    u8 reserved_124[0x2CU];    /* TODO: identify fields 0x124-0x14F */
    Matrix4f transform_mtx;    /* 0x150: transform matrix used by ActorSlot_Update_0071 */
    u8 reserved_190[0x3C4U];   /* TODO: identify fields 0x190-0x553 */
    ActorSlotTarget *target_554; /* 0x554: optional target object */
    u32 reserved_558[3];       /* TODO: identify fields 0x558-0x563 */
    u32 slot_564;              /* TODO: confirm semantic name of 0x564 active flag */
} ActorSlotCamera;

STATIC_ASSERT(offsetof(ActorSlotCamera, world_pos) == 0x118U, "ActorSlotCamera world_pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotCamera, transform_mtx) == 0x150U,
              "ActorSlotCamera transform_mtx mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotCamera, target_554) == 0x554U,
              "ActorSlotCamera target_554 mismatch");
STATIC_ASSERT(offsetof(ActorSlotCamera, slot_564) == 0x564U, "ActorSlotCamera slot_564 mismatch");
#endif

/* Secondary detail block referenced by ActorSlotEntity::detail_1bc. */
typedef struct ActorSlotDetail {
    u8 reserved_00[0x574U]; /* TODO: identify fields 0x000-0x573 */
    ActorSlotCamera *camera; /* 0x574: associated camera controller */
} ActorSlotDetail;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotDetail, camera) == 0x574U, "ActorSlotDetail camera mismatch");
#endif

/* Pose descriptor referenced by ActorSlotPose::desc. */
typedef struct ActorSlotPoseDesc {
    u8 reserved_00[0x1CU]; /* TODO: identify fields 0x00-0x1B */
    f32 scale_1c;          /* 0x1C: base animation rate multiplier */
} ActorSlotPoseDesc;

STATIC_ASSERT(offsetof(ActorSlotPoseDesc, scale_1c) == 0x1CU,
              "ActorSlotPoseDesc scale_1c mismatch");

/* Pose/physics actor state passed as secondary argument to ActorSlot_Update_0081..0086. */
typedef struct ActorSlotPose {
    u8 reserved_00[0x14U];        /* TODO: identify fields 0x000-0x013 */
    const ActorSlotPoseDesc *desc;/* 0x14: pose descriptor */
    u8 reserved_18[0x138U];       /* TODO: identify fields 0x018-0x14F */
    u32 flags_150;                /* 0x150: bitmask flags (0x80, 0x100, 0xC0000) */
} ActorSlotPose;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotPose, desc) == 0x14U, "ActorSlotPose desc mismatch");
STATIC_ASSERT(offsetof(ActorSlotPose, flags_150) == 0x150U, "ActorSlotPose flags_150 mismatch");
#endif

/* Animation resource entry passed as arg2 to 0081/0086 and queried in 0085. */
typedef struct ActorSlotAnimResource {
    u8 reserved_00[0x2CU]; /* TODO: identify fields 0x00-0x2B */
    f32 slot_2c;           /* TODO: confirm semantic name of 0x2C target float */
    f32 scale_30;          /* 0x30: animation rate multiplier */
    u8 reserved_34[0x1EU]; /* TODO: identify fields 0x34-0x51 */
    u16 flags_52;          /* 0x52: animation resource flags (0x1, 0x800) */
} ActorSlotAnimResource;

STATIC_ASSERT(offsetof(ActorSlotAnimResource, slot_2c) == 0x2CU,
              "ActorSlotAnimResource slot_2c mismatch");
STATIC_ASSERT(offsetof(ActorSlotAnimResource, scale_30) == 0x30U,
              "ActorSlotAnimResource scale_30 mismatch");
STATIC_ASSERT(offsetof(ActorSlotAnimResource, flags_52) == 0x52U,
              "ActorSlotAnimResource flags_52 mismatch");

/* World session state overlaid on gWorldState_0093. */
typedef struct ActorSlotWorldState {
    u8 reserved_00[0x19U]; /* TODO: identify fields 0x000-0x018 */
    u8 mode_19;            /* 0x19: active mode (1 enables table/rate scaling) */
    u8 reserved_1a[0x02U]; /* TODO: identify bytes 0x1A-0x1B */
    f32 speed_scale_1c;    /* 0x1C: global animation rate scale when mode_19 == 1 */
    u8 reserved_20[0x20CU];/* TODO: identify fields 0x020-0x22B */
    s32 flag_22c;          /* TODO: confirm semantic name of 0x22C flag */
} ActorSlotWorldState;

STATIC_ASSERT(offsetof(ActorSlotWorldState, mode_19) == 0x19U,
              "ActorSlotWorldState mode_19 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, speed_scale_1c) == 0x1CU,
              "ActorSlotWorldState speed_scale_1c mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, flag_22c) == 0x22CU,
              "ActorSlotWorldState flag_22c mismatch");

/* Frame timing block overlaid on kCameraTable_0008. */
typedef struct ActorSlotCameraTiming {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    f32 delta_time;  /* 0x04: per-frame step delta */
} ActorSlotCameraTiming;

STATIC_ASSERT(offsetof(ActorSlotCameraTiming, delta_time) == 0x04U,
              "ActorSlotCameraTiming delta_time mismatch");

/* World gate word overlaid on gWorldState_0098. */
typedef struct ActorSlotWorldGate {
    s32 disabled; /* 0x00: non-zero forces ActorSlot_Get_0077 to return 1 */
} ActorSlotWorldGate;

/* Primary actor slot controller state accessed by ActorSlot_*_0071..0086. */
typedef struct ActorSlotEntity {
    u32 reserved_00;                   /* TODO: identify header word at 0x000 */
    Vec3f pos;                         /* 0x004: world position */
    u32 reserved_10;                   /* TODO: identify sector/word at 0x010 */
    const ActorSlotDesc *desc;         /* 0x014: resolved actor descriptor */
    u8 reserved_18[0x28U];             /* TODO: identify fields 0x018-0x03F */
    Vec3f scale;                       /* 0x040: actor scale vector copied from desc->scale_38 */
    u8 reserved_4c[0x64U];             /* TODO: identify fields 0x04C-0x0AF */
    s32 anim_info_rom_addr;            /* 0x0B0: ROM address for anim object info */
    u32 reserved_b4[2];                /* TODO: identify fields 0x0B4-0x0BB */
    s32 anim_info_rom_size;            /* 0x0BC: byte size for anim object info */
    u8 reserved_c0[0x20U];             /* TODO: identify fields 0x0C0-0x0DF */
    u32 status_flags;                  /* 0x0E0: status bitflags (0x40000 enables anim info load) */
    u8 reserved_e4[0x70U];             /* TODO: identify fields 0x0E4-0x153 */
    s32 health_154;                    /* 0x154: mirrored fixed-point health */
    u8 reserved_158[0x09U];            /* TODO: identify fields 0x158-0x160 */
    s8 slot_161;                       /* TODO: confirm semantic name of byte at 0x161 */
    u8 reserved_162[0x5AU];            /* TODO: identify fields 0x162-0x1BB */
    ActorSlotDetail *detail_1bc;       /* 0x1BC: secondary detail context */
    u8 reserved_1c0[0xF0U];            /* TODO: identify fields 0x1C0-0x2AF */
    u8 secondary_actor_2b0[0x17CU];    /* TODO: identify secondary actor block 0x2B0-0x42B */
    const ActorSlotAux42C *slot_42c;   /* 0x42C: auxiliary sub-record */
    u8 reserved_430[0x140U];           /* TODO: identify fields 0x430-0x56F */
    const ActorSlotProfile *profile_570; /* 0x570: character profile descriptor */
    ActorSlotCamera *camera;           /* 0x574: camera/controller context */
    s32 variant_id_578;                /* 0x578: descriptor lookup variant ID */
    s32 health_57c;                    /* 0x57C: primary fixed-point health */
    u8 reserved_580[0x40U];            /* TODO: identify fields 0x580-0x5BF */
    s16 weapon_id_5c0;                 /* 0x5C0: active weapon/item index */
    u8 reserved_5c2[0x4EU];            /* TODO: identify fields 0x5C2-0x60F */
    u16 state_id_610;                  /* 0x610: current actor state ID */
    u8 reserved_612[0x11AU];           /* TODO: identify fields 0x612-0x72B */
    f32 slot_72c;                      /* TODO: confirm smoothed scalar at 0x72C */
    f32 slot_730;                      /* 0x730: computed animation playback rate */
    u8 reserved_734[0xACU];            /* TODO: identify fields 0x734-0x7DF */
    f32 slot_7e0;                      /* 0x7E0: accumulated hazard timer */
    u32 reserved_7e4;                  /* TODO: identify word at 0x7E4 */
    s32 slot_7e8;                      /* 0x7E8: hazard active flag set on damage tick */
    u8 reserved_7ec[0x10U];            /* TODO: identify fields 0x7EC-0x7FB */
    s32 slot_7fc;                      /* TODO: confirm field at 0x7FC */
} ActorSlotEntity;

STATIC_ASSERT(offsetof(ActorSlotEntity, pos) == 0x004U, "ActorSlotEntity pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotEntity, desc) == 0x014U, "ActorSlotEntity desc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, scale) == 0x040U, "ActorSlotEntity scale mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, anim_info_rom_addr) == 0x0B0U,
              "ActorSlotEntity anim_info_rom_addr mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, anim_info_rom_size) == 0x0BCU,
              "ActorSlotEntity anim_info_rom_size mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, status_flags) == 0x0E0U,
              "ActorSlotEntity status_flags mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, health_154) == 0x154U,
              "ActorSlotEntity health_154 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_161) == 0x161U,
              "ActorSlotEntity slot_161 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, detail_1bc) == 0x1BCU,
              "ActorSlotEntity detail_1bc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, secondary_actor_2b0) == 0x2B0U,
              "ActorSlotEntity secondary_actor_2b0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_42c) == 0x42CU,
              "ActorSlotEntity slot_42c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, profile_570) == 0x570U,
              "ActorSlotEntity profile_570 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, camera) == 0x574U,
              "ActorSlotEntity camera mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, variant_id_578) == 0x578U,
              "ActorSlotEntity variant_id_578 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, health_57c) == 0x57CU,
              "ActorSlotEntity health_57c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, weapon_id_5c0) == 0x5C0U,
              "ActorSlotEntity weapon_id_5c0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, state_id_610) == 0x610U,
              "ActorSlotEntity state_id_610 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_72c) == 0x72CU,
              "ActorSlotEntity slot_72c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_730) == 0x730U,
              "ActorSlotEntity slot_730 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_7e0) == 0x7E0U,
              "ActorSlotEntity slot_7e0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_7e8) == 0x7E8U,
              "ActorSlotEntity slot_7e8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_7fc) == 0x7FCU,
              "ActorSlotEntity slot_7fc mismatch");
#endif

#endif /* ACTOR_ENTITY_SLOTS_PART07_H */
