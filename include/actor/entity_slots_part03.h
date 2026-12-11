#ifndef ACTOR_ENTITY_SLOTS_PART03_H
#define ACTOR_ENTITY_SLOTS_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_SLOT_ENTITY_STRIDE          0x0D18U
#define ACTOR_SLOT_MESH_BODY_SIZE         0x02B0U
#define ACTOR_SLOT_VARIANT_RECORD_STRIDE  0x0042U

#define ACTOR_SLOT_STATE_MODE_1           1
#define ACTOR_SLOT_STATE_MODE_3           3
#define ACTOR_SLOT_STATE_ACTIVE_4         4
#define ACTOR_SLOT_STATE_INACTIVE_5       5

#define ACTOR_SLOT_FREEZE_INACTIVE        0U
#define ACTOR_SLOT_FREEZE_ACTIVE          1U
#define ACTOR_SLOT_FREEZE_SPLIT           2U

#define ACTOR_SLOT_TEAM_COUNT             4
#define ACTOR_SLOT_HEALTH_FULL            0x6400
#define ACTOR_SLOT_SUBSYS_NONE            0xFFFFFFFFU

#define ACTOR_SLOT_MOUNT_TYPE_1           1
#define ACTOR_SLOT_MOUNT_TYPE_2           2
#define ACTOR_SLOT_MOUNT_SUBTYPE_MIN      1U
#define ACTOR_SLOT_MOUNT_SUBTYPE_MAX      2U
#define ACTOR_SLOT_MOUNT_EVENT_66         0x66U
#define ACTOR_SLOT_STATE_MOUNT_1F         0x1F
#define ACTOR_SLOT_MOUNT_BOOT_STEP_8      8
#define ACTOR_SLOT_FLAG_MOUNT_CLEAR       0x00012000U

#define ACTOR_SLOT_TURN_RATE_TYPE1        16.0f
#define ACTOR_SLOT_TURN_RATE_TYPE2        20.0f
#define ACTOR_SLOT_DEG_TO_RAD             0.01745329424738884f
#define ACTOR_SLOT_ANGLE_SMOOTH_RATE      0.30000001192092896f
#define ACTOR_SLOT_SEAT_OFFSET_LEFT_X     (-51.19999694824219f)
#define ACTOR_SLOT_SEAT_OFFSET_RIGHT_X    51.19999694824219f
#define ACTOR_SLOT_YAW_HALF_TURN          3.1415929794311523f
#define ACTOR_SLOT_SEAT_OFFSET_REAR_Z     245.75999450683594f
#define ACTOR_SLOT_HALF_F                 0.5f
#define ACTOR_SLOT_TURRET_LIMIT_TYPE1_POS 1.2217305898666382f
#define ACTOR_SLOT_TURRET_LIMIT_TYPE1_NEG (-1.2217305898666382f)
#define ACTOR_SLOT_TURRET_LIMIT_TYPE2_POS 2.094395399093628f
#define ACTOR_SLOT_TURRET_LIMIT_TYPE2_NEG (-2.094395399093628f)
#define ACTOR_SLOT_MOUNT_COLLIDE_DIST_SQ  94371.828125f

#define ACTOR_SLOT_COLLIDE_KIND_1         1
#define ACTOR_SLOT_COLLIDE_KIND_4         4
#define ACTOR_SLOT_COLLIDE_DAMAGE_700     0x0700
#define ACTOR_SLOT_COLLIDE_FLAGS_400000   0x00400000
#define ACTOR_SLOT_COLLIDE_TYPE_13        0x13

#define ACTOR_SLOT_HUD_PAUSE_PARAM        0x012C
#define ACTOR_SLOT_RESPAWN_INPUT_MASK     0x1000U
#define ACTOR_SLOT_RESPAWN_TIMER_MAX_D    900.0
#define ACTOR_SLOT_ACTIVE_RECLAIM_MIN     2U

#define ACTOR_SLOT_SPIN_PHASE_WAIT        1
#define ACTOR_SLOT_SPIN_PHASE_CYCLE       2
#define ACTOR_SLOT_SPIN_PHASE_DONE        3
#define ACTOR_SLOT_SPIN_BASE_SLOTS        5
#define ACTOR_SLOT_SPIN_STEP_MULT         20
#define ACTOR_SLOT_DESC_FILTER_PLAYER     0x0B
#define ACTOR_SLOT_DESC_FILTER_ANY        (-1)

#define ACTOR_SLOT_MESH_FLAG_200          0x00000200U
#define ACTOR_SLOT_MESH_FLAG_20000        0x00020000U
#define ACTOR_SLOT_MESH_FLAG_40000        0x00040000U
#define ACTOR_SLOT_COUNTER_LIMIT          0x65U
#define ACTOR_SLOT_COUNTER_MAX            0x64U

#define ACTOR_SLOT_INV_60_D               0.016666666666666666
#define ACTOR_SLOT_SECONDS_PER_MIN_D      60.0
#define ACTOR_SLOT_BLINK_MIN_THRESH       1.0f
#define ACTOR_SLOT_BLINK_SEC_THRESH       30.0f
#define ACTOR_SLOT_BLINK_MOD              15U
#define ACTOR_SLOT_BLINK_HIDE_FRAMES      5U
#define ACTOR_SLOT_HALF_D                 0.5
#define ACTOR_SLOT_TIMER_Y_MODE_1         20.0f
#define ACTOR_SLOT_TIMER_Y_OFFSET_25      25
#define ACTOR_SLOT_TIMER_MIN_STEP_MULT_D  6.0
#define ACTOR_SLOT_TIMER_SCALE_ONE_F      1.0f

/* Generic signed 32-bit scalar word overlay for global state buffers. */
typedef struct ActorSlotS32Word {
    s32 value; /* 0x00: scalar integer value */
} ActorSlotS32Word;

/* Generic unsigned 32-bit scalar word overlay for frame counter buffers. */
typedef struct ActorSlotU32Word {
    u32 value; /* 0x00: scalar unsigned integer value */
} ActorSlotU32Word;

/* Mission camera mode parameter pair overlaid at kMissionTable_0138. */
typedef struct ActorSlotMissionPair {
    s32 mode_1_arg; /* 0x00: argument passed to Camera_Update_0029 when slot_568 == 1 */
    s32 mode_3_arg; /* 0x04: argument passed to Camera_Update_0029 when slot_568 == 3 */
} ActorSlotMissionPair;

STATIC_ASSERT(offsetof(ActorSlotMissionPair, mode_3_arg) == 0x04U,
              "ActorSlotMissionPair mode_3_arg mismatch");

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct ActorSlotFrameTiming {
    u32 word_00;    /* TODO: identify header word at 0x00 */
    f32 frame_step; /* 0x04: per-frame delta time */
} ActorSlotFrameTiming;

STATIC_ASSERT(offsetof(ActorSlotFrameTiming, frame_step) == 0x04U,
              "ActorSlotFrameTiming frame_step mismatch");

/* Stride-0x42 player variant record overlaid at gActorState_0085. */
typedef struct ActorSlotVariantRecord {
    s8 variant_00;                                      /* 0x00: player armor/character variant */
    u8 reserved_01[ACTOR_SLOT_VARIANT_RECORD_STRIDE - 1U]; /* TODO: identify bytes 0x01-0x41 */
} ActorSlotVariantRecord;

STATIC_ASSERT(sizeof(ActorSlotVariantRecord) == ACTOR_SLOT_VARIANT_RECORD_STRIDE,
              "ActorSlotVariantRecord size mismatch");

/* Resource allocation handle returned by Boot_Update_0003. */
typedef struct ActorSlotResourceHandle {
    SwarmOffsetTable *table; /* 0x00: root offset table pointer */
} ActorSlotResourceHandle;

/* World match/roulette state overlaid at gWorldState_0099. */
typedef struct ActorSlotWorldState {
    u8 reserved_00[0x14U]; /* TODO: identify fields 0x00-0x13 */
    f32 timer_14;          /* 0x14: countdown match timer */
    s32 score_limit_18;    /* 0x18: target score limit */
    s32 flag_1c;           /* 0x1C: completion active gate (0 = running) */
    s32 flag_20;           /* 0x20: completion latched flag */
    s32 team_mode_24;      /* 0x24: non-zero enables team score aggregation */
    u32 reserved_28[7];    /* TODO: identify fields 0x28-0x43 */
    s32 mode_flag_44;      /* 0x44: non-zero enables ActorSlot_Update_0016 roulette */
    s32 spin_step_48;      /* 0x48: current roulette selection counter */
    s32 spin_start_4c;     /* 0x4C: initial random roulette offset */
    s32 phase_50;          /* 0x50: roulette state machine phase (0..3) */
} ActorSlotWorldState;

STATIC_ASSERT(offsetof(ActorSlotWorldState, timer_14) == 0x14U,
              "ActorSlotWorldState timer_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, score_limit_18) == 0x18U,
              "ActorSlotWorldState score_limit_18 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, flag_1c) == 0x1CU,
              "ActorSlotWorldState flag_1c mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, team_mode_24) == 0x24U,
              "ActorSlotWorldState team_mode_24 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, mode_flag_44) == 0x44U,
              "ActorSlotWorldState mode_flag_44 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, spin_step_48) == 0x48U,
              "ActorSlotWorldState spin_step_48 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, spin_start_4c) == 0x4CU,
              "ActorSlotWorldState spin_start_4c mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, phase_50) == 0x50U,
              "ActorSlotWorldState phase_50 mismatch");

/* Session configuration header overlaid at gWorldState_0093. */
typedef struct ActorSlotSessionState {
    u8 reserved_00[0x19U];          /* TODO: identify fields 0x00-0x18 */
    u8 mode_19;                     /* 0x19: session mode flag (1 = multiplayer/split) */
    u8 reserved_1a[0x1CEU];         /* TODO: identify fields 0x1A-0x1E7 */
    ActorSlotWorldState world_1e8;  /* 0x1E8: embedded world match state */
} ActorSlotSessionState;

STATIC_ASSERT(offsetof(ActorSlotSessionState, mode_19) == 0x19U,
              "ActorSlotSessionState mode_19 mismatch");
STATIC_ASSERT(offsetof(ActorSlotSessionState, world_1e8) == 0x1E8U,
              "ActorSlotSessionState world_1e8 mismatch");

/* Top-level mission/pause controller overlaid at gActorState_0083. */
typedef struct ActorSlotMissionState {
    u8 reserved_00[0xD0DU];         /* TODO: identify fields 0x000-0xD0C */
    u8 byte_d0d;                    /* 0xD0D: pause block flag when world_edc.flag_1c != 0 */
    u8 reserved_d0e[0x1BEU];        /* TODO: identify fields 0xD0E-0xECB */
    s32 flag_ecc;                   /* 0xECC: set to 1 when triggering pause mission script */
    u8 reserved_ed0[0x0CU];         /* TODO: identify fields 0xED0-0xEDB */
    ActorSlotWorldState world_edc;  /* 0xEDC: embedded world state view */
} ActorSlotMissionState;

STATIC_ASSERT(offsetof(ActorSlotMissionState, byte_d0d) == 0xD0DU,
              "ActorSlotMissionState byte_d0d mismatch");
STATIC_ASSERT(offsetof(ActorSlotMissionState, flag_ecc) == 0xECCU,
              "ActorSlotMissionState flag_ecc mismatch");
STATIC_ASSERT(offsetof(ActorSlotMissionState, world_edc) == 0xEDCU,
              "ActorSlotMissionState world_edc mismatch");

/* Static descriptor attached to mountable or world collision entities. */
typedef struct ActorSlotMountDesc {
    s32 kind_00;           /* 0x00: entity kind tested against 1 and 4 during mount collisions */
    u8 reserved_04[0x14U]; /* TODO: identify fields 0x04-0x17 */
    u8 subtype_18;         /* 0x18: mount subtype (1 or 2) */
} ActorSlotMountDesc;

STATIC_ASSERT(offsetof(ActorSlotMountDesc, kind_00) == 0x00U,
              "ActorSlotMountDesc kind_00 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMountDesc, subtype_18) == 0x18U,
              "ActorSlotMountDesc subtype_18 mismatch");

/* Static descriptor resolved for player entities from gSceneRegistry. */
typedef struct ActorSlotPlayerDesc {
    u8 reserved_00[0x18U]; /* TODO: identify fields 0x00-0x17 */
    s32 base_health_18;    /* 0x18: base health value shifted left by 8 */
    u32 reserved_1c[7];    /* TODO: identify fields 0x1C-0x37 */
    Vec3f scale_38;        /* 0x38: default entity scale vector */
} ActorSlotPlayerDesc;

STATIC_ASSERT(offsetof(ActorSlotPlayerDesc, base_health_18) == 0x18U,
              "ActorSlotPlayerDesc base_health_18 mismatch");
STATIC_ASSERT(offsetof(ActorSlotPlayerDesc, scale_38) == 0x38U,
              "ActorSlotPlayerDesc scale_38 mismatch");

/* World/mountable entity referenced by ActorSlotEntity::target_7c4 and gRenderState_0102. */
typedef struct ActorSlotMountTarget {
    u32 reserved_00;                  /* TODO: identify header word at 0x000 */
    Vec3f pos;                        /* 0x004: world position */
    s32 sector_10;                    /* 0x010: world grid sector */
    const ActorSlotMountDesc *desc_14; /* 0x014: static target descriptor */
    u8 reserved_18[0x34U];            /* TODO: identify fields 0x018-0x04B */
    Quat4f quat_4c;                   /* 0x04C: orientation quaternion */
    f32 yaw_5c;                       /* 0x05C: yaw angle in radians */
    f32 seat_height_60;               /* 0x060: local vertical seat offset */
    u8 reserved_64[0xECU];            /* TODO: identify fields 0x064-0x14F */
    u32 flags_150;                    /* 0x150: world event flags block */
    s32 health_154;                   /* 0x154: health / hit points */
    u8 reserved_158[0x9CU];           /* TODO: identify fields 0x158-0x1F3 */
    Vec3f attach_pos_1f4;             /* 0x1F4: rider attachment world position */
    u8 reserved_200[0x74U];           /* TODO: identify fields 0x200-0x273 */
    f32 slot_274;                     /* 0x274: scalar copied into actor->slot_6d8 */
} ActorSlotMountTarget;

STATIC_ASSERT(offsetof(ActorSlotMountTarget, pos) == 0x004U,
              "ActorSlotMountTarget pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotMountTarget, sector_10) == 0x010U,
              "ActorSlotMountTarget sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotMountTarget, desc_14) == 0x014U,
              "ActorSlotMountTarget desc_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMountTarget, quat_4c) == 0x04CU,
              "ActorSlotMountTarget quat_4c mismatch");
STATIC_ASSERT(offsetof(ActorSlotMountTarget, yaw_5c) == 0x05CU,
              "ActorSlotMountTarget yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorSlotMountTarget, seat_height_60) == 0x060U,
              "ActorSlotMountTarget seat_height_60 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMountTarget, flags_150) == 0x150U,
              "ActorSlotMountTarget flags_150 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMountTarget, health_154) == 0x154U,
              "ActorSlotMountTarget health_154 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMountTarget, attach_pos_1f4) == 0x1F4U,
              "ActorSlotMountTarget attach_pos_1f4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMountTarget, slot_274) == 0x274U,
              "ActorSlotMountTarget slot_274 mismatch");
#endif

/* Stack-allocated damage event payload passed to WorldEvt_Get_0044. */
typedef struct ActorSlotDamageEvent {
    void *attacker; /* 0x00: attacking entity pointer */
    s32 damage;     /* 0x04: damage amount */
    s32 slot_08;    /* TODO: identify unused/reserved word at 0x08 */
    s32 flags;      /* 0x0C: damage event flags (0x400000) */
} ActorSlotDamageEvent;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotDamageEvent, damage) == 0x04U,
              "ActorSlotDamageEvent damage mismatch");
STATIC_ASSERT(offsetof(ActorSlotDamageEvent, flags) == 0x0CU,
              "ActorSlotDamageEvent flags mismatch");
#endif

/* Active camera script record referenced by ActorSlotCamera::script_554. */
typedef struct ActorSlotCameraScript {
    u8 reserved_00[0x14U]; /* TODO: identify fields 0x00-0x13 */
    const void *target_14; /* 0x14: script target compared against &gActorState_0005 */
} ActorSlotCameraScript;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotCameraScript, target_14) == 0x14U,
              "ActorSlotCameraScript target_14 mismatch");
#endif

/* Camera context referenced by ActorSlotEntity::camera. */
typedef struct ActorSlotCamera {
    u8 reserved_00[0x24U];                    /* TODO: identify fields 0x000-0x023 */
    s32 mode_24;                              /* 0x024: camera mode (0 = first-person) */
    u8 reserved_28[0x52CU];                   /* TODO: identify fields 0x028-0x553 */
    const ActorSlotCameraScript *script_554;  /* 0x554: active camera script handle */
    u8 reserved_558[0x0CU];                   /* TODO: identify fields 0x558-0x563 */
    s32 slot_564;                             /* 0x564: non-zero blocks pause/roulette selection */
} ActorSlotCamera;

STATIC_ASSERT(offsetof(ActorSlotCamera, mode_24) == 0x024U,
              "ActorSlotCamera mode_24 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotCamera, script_554) == 0x554U,
              "ActorSlotCamera script_554 mismatch");
STATIC_ASSERT(offsetof(ActorSlotCamera, slot_564) == 0x564U,
              "ActorSlotCamera slot_564 mismatch");
#endif

/* View context passed to ActorSlot_Update_0019 for countdown HUD placement. */
typedef struct ActorSlotView {
    u8 reserved_00[0x28CU]; /* TODO: identify fields 0x000-0x28B */
    f32 scale_28c;          /* 0x28C: horizontal spacing scale numerator */
} ActorSlotView;

STATIC_ASSERT(offsetof(ActorSlotView, scale_28c) == 0x28CU,
              "ActorSlotView scale_28c mismatch");

/* Static player/entity stats descriptor referenced by ActorSlotEntity::desc_570. */
typedef struct ActorSlotEntityDesc {
    u8 reserved_00[0x22U];              /* TODO: identify fields 0x00-0x21 */
    u16 scores_22[ACTOR_SLOT_TEAM_COUNT]; /* 0x22: per-slot kill/score counters */
    u8 active_2a;                       /* 0x2A: set to session mode on respawn */
    u8 reserved_2b[0x15U];              /* TODO: identify fields 0x2B-0x3F */
    u8 flag_40;                         /* 0x40: selected target flag set by roulette */
} ActorSlotEntityDesc;

STATIC_ASSERT(offsetof(ActorSlotEntityDesc, scores_22) == 0x22U,
              "ActorSlotEntityDesc scores_22 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntityDesc, active_2a) == 0x2AU,
              "ActorSlotEntityDesc active_2a mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntityDesc, flag_40) == 0x40U,
              "ActorSlotEntityDesc flag_40 mismatch");

/* Controller/command substate referenced by ActorSlotEntity::substate_658. */
typedef struct ActorSlotSubstate {
    s8 text_id_00;         /* 0x00: signed ID passed to MissionText_Update_0127/Get_0129 */
    u8 reserved_01[0xAFU]; /* TODO: identify fields 0x01-0xAF */
    u32 flags_b0;          /* 0xB0: input button mask tested against 0x1000 */
} ActorSlotSubstate;

STATIC_ASSERT(offsetof(ActorSlotSubstate, flags_b0) == 0xB0U,
              "ActorSlotSubstate flags_b0 mismatch");

/* 0x2B0-byte actor mesh/transform body (used for both main body at 0x000 and mirror at 0x2B0). */
typedef struct ActorSlotMeshBody {
    u32 reserved_00;                     /* TODO: identify header word at 0x000 */
    Vec3f pos;                           /* 0x004: world position */
    s32 sector_10;                       /* 0x010: world grid sector */
    const ActorSlotPlayerDesc *desc_14;  /* 0x014: player model/health descriptor */
    u8 reserved_18[0x28U];               /* TODO: identify fields 0x018-0x03F */
    Vec3f scale_40;                      /* 0x040: model scale vector */
    Quat4f quat_4c;                      /* 0x04C: orientation quaternion */
    f32 yaw_5c;                          /* 0x05C: yaw angle in radians */
    u8 reserved_60[0x50U];               /* TODO: identify fields 0x060-0x0AF */
    s32 rom_addr_b0;                     /* 0x0B0: animation info ROM offset */
    u8 reserved_b4[0x08U];               /* TODO: identify fields 0x0B4-0x0BB */
    s32 rom_size_bc;                     /* 0x0BC: animation info byte size */
    u8 reserved_c0[0x20U];               /* TODO: identify fields 0x0C0-0x0DF */
    u32 flags_e0;                        /* 0x0E0: mesh state/load flags */
    u8 reserved_e4[0x0AU];               /* TODO: identify fields 0x0E4-0x0ED */
    u8 slot_ee;                          /* 0x0EE: cleared when slot_7fc changes */
    u8 reserved_ef[0x61U];               /* TODO: identify fields 0x0EF-0x14F */
    u32 flags_150;                       /* 0x150: world event flags block */
    s32 health_154;                      /* 0x154: mirrored fixed-point health */
    u8 reserved_158[0x09U];              /* TODO: identify fields 0x158-0x160 */
    s8 slot_161;                         /* 0x161: reset to -1 on descriptor update */
    u8 reserved_162[0x14EU];             /* TODO: identify fields 0x162-0x2AF */
} ActorSlotMeshBody;

STATIC_ASSERT(offsetof(ActorSlotMeshBody, pos) == 0x004U, "ActorSlotMeshBody pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshBody, sector_10) == 0x010U,
              "ActorSlotMeshBody sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorSlotMeshBody) == ACTOR_SLOT_MESH_BODY_SIZE,
              "ActorSlotMeshBody size mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshBody, desc_14) == 0x014U,
              "ActorSlotMeshBody desc_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshBody, scale_40) == 0x040U,
              "ActorSlotMeshBody scale_40 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshBody, quat_4c) == 0x04CU,
              "ActorSlotMeshBody quat_4c mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshBody, yaw_5c) == 0x05CU,
              "ActorSlotMeshBody yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshBody, rom_addr_b0) == 0x0B0U,
              "ActorSlotMeshBody rom_addr_b0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshBody, rom_size_bc) == 0x0BCU,
              "ActorSlotMeshBody rom_size_bc mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshBody, flags_e0) == 0x0E0U,
              "ActorSlotMeshBody flags_e0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshBody, slot_ee) == 0x0EEU,
              "ActorSlotMeshBody slot_ee mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshBody, flags_150) == 0x150U,
              "ActorSlotMeshBody flags_150 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshBody, health_154) == 0x154U,
              "ActorSlotMeshBody health_154 mismatch");
STATIC_ASSERT(offsetof(ActorSlotMeshBody, slot_161) == 0x161U,
              "ActorSlotMeshBody slot_161 mismatch");
#endif

/* Intrusive 0xD18-byte player actor entity node managed by ActorSlotContainer. */
typedef struct ActorSlotEntity {
    ActorSlotMeshBody main_body;            /* 0x000: primary third-person mesh/transform body */
    ActorSlotMeshBody mirror_2b0;           /* 0x2B0: secondary first-person/mirror mesh body */
    u32 reserved_560;                       /* TODO: identify word at 0x560 */
    u8 special_ammo_564;                    /* 0x564: frame counter clamped at 0x64 */
    u8 reserved_565[0x03U];                 /* TODO: identify bytes 0x565-0x567 */
    s32 slot_568;                           /* 0x568: actor slot lifecycle state (1..5) */
    s32 port_index_56c;                     /* 0x56C: player controller port index */
    ActorSlotEntityDesc *desc_570;          /* 0x570: static entity descriptor/stats */
    ActorSlotCamera *camera;                /* 0x574: assigned camera context */
    s32 variant_id_578;                     /* 0x578: character/armor variant ID */
    s32 health_57c;                         /* 0x57C: primary fixed-point health */
    s32 slot_580;                           /* 0x580: stored health cap (0x6400) */
    u8 reserved_584[0xC4U];                 /* TODO: identify fields 0x584-0x647 */
    u8 event_state_648[0x10U];              /* 0x648: input/event state passed to WorldEvt_Calc_0054 */
    ActorSlotSubstate *substate_658;        /* 0x658: command/input substate handle */
    f32 slot_65c;                           /* 0x65C: angular turn input scalar */
    u8 reserved_660[0x74U];                 /* TODO: identify fields 0x660-0x6D3 */
    f32 slot_6d4;                           /* 0x6D4: smoothed and clamped turret yaw offset */
    f32 slot_6d8;                           /* 0x6D8: scalar synced from mount target slot_274 */
    u8 reserved_6dc[0xE8U];                 /* TODO: identify fields 0x6DC-0x7C3 */
    ActorSlotMountTarget *target_7c4;       /* 0x7C4: mounted vehicle/turret entity */
    s32 target_type_7c8;                    /* 0x7C8: mounted target subtype (1 or 2) */
    Vec3f vec_7cc;                          /* 0x7CC: delta vector computed by Math_Calc_0007 */
    u8 reserved_7d8[0x18U];                 /* TODO: identify fields 0x7D8-0x7EF */
    s32 team_id_7f0;                        /* 0x7F0: team index (0 or 1) in team mode */
    s32 slot_7f4;                           /* 0x7F4: cleared to 0 on spawn/reset */
    u32 reserved_7f8;                       /* TODO: identify word at 0x7F8 */
    s32 slot_7fc;                           /* 0x7FC: animation/action code tracked across mirror update */
    u8 reserved_800[0xC8U];                 /* TODO: identify fields 0x800-0x8C7 */
    SwarmSubsystemStatus subsystem_status;  /* 0x8C8: embedded subsystem status block */
    u8 reserved_a80[0x200U];                /* TODO: identify fields 0xA80-0xC7F */
    s32 slot_c80;                           /* 0xC80: cleared to 0 on roulette select */
    s32 sound_handle_a_c84;                 /* 0xC84: primary looping sound handle */
    s32 sound_handle_b_c88;                 /* 0xC88: secondary looping sound handle */
    u32 reserved_c8c;                       /* TODO: identify word at 0xC8C */
    s32 slot_c90;                           /* 0xC90: cleared to 0 on reactivation */
    u32 reserved_c94[2];                    /* TODO: identify fields 0xC94-0xC9B */
    s32 slot_c9c;                           /* 0xC9C: cleared to 0 on reactivation */
    s32 slot_ca0;                           /* 0xCA0: reset to -1 on reactivation */
    u8 reserved_ca4[0x6CU];                 /* TODO: identify fields 0xCA4-0xD0F */
    struct ActorSlotEntity *next;           /* 0xD10: intrusive singly-linked next entity */
    u32 reserved_d14;                       /* TODO: identify trailing word at 0xD14 */
} ActorSlotEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorSlotEntity) == ACTOR_SLOT_ENTITY_STRIDE,
              "ActorSlotEntity stride mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, mirror_2b0) == 0x2B0U,
              "ActorSlotEntity mirror_2b0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, special_ammo_564) == 0x564U,
              "ActorSlotEntity special_ammo_564 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_568) == 0x568U,
              "ActorSlotEntity slot_568 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, desc_570) == 0x570U,
              "ActorSlotEntity desc_570 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, camera) == 0x574U,
              "ActorSlotEntity camera mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, health_57c) == 0x57CU,
              "ActorSlotEntity health_57c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, event_state_648) == 0x648U,
              "ActorSlotEntity event_state_648 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, substate_658) == 0x658U,
              "ActorSlotEntity substate_658 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_6d4) == 0x6D4U,
              "ActorSlotEntity slot_6d4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, target_7c4) == 0x7C4U,
              "ActorSlotEntity target_7c4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, vec_7cc) == 0x7CCU,
              "ActorSlotEntity vec_7cc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, team_id_7f0) == 0x7F0U,
              "ActorSlotEntity team_id_7f0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_7fc) == 0x7FCU,
              "ActorSlotEntity slot_7fc mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, subsystem_status) == 0x8C8U,
              "ActorSlotEntity subsystem_status mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_c80) == 0xC80U,
              "ActorSlotEntity slot_c80 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, sound_handle_a_c84) == 0xC84U,
              "ActorSlotEntity sound_handle_a_c84 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_c90) == 0xC90U,
              "ActorSlotEntity slot_c90 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, slot_ca0) == 0xCA0U,
              "ActorSlotEntity slot_ca0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, next) == 0xD10U,
              "ActorSlotEntity next mismatch");
#endif

/* Entity slot container header managing inactive and active intrusive actor lists. */
typedef struct ActorSlotContainer {
    void *alloc_handle_00;          /* 0x00: allocation handle released in ActorSlot_Update_0023 */
    ActorSlotEntity *entities_base; /* 0x04: base pointer of actor pool array */
    s32 capacity_08;                /* 0x08: allocated entity count */
    SwarmListHeader inactive_list;  /* 0x0C: inactive/waiting actor list */
    SwarmListHeader active_list;    /* 0x20: active actor list (head at 0x20, count at 0x30) */
} ActorSlotContainer;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorSlotContainer) == 0x34U, "ActorSlotContainer size mismatch");
STATIC_ASSERT(offsetof(ActorSlotContainer, inactive_list) == 0x0CU,
              "ActorSlotContainer inactive_list mismatch");
STATIC_ASSERT(offsetof(ActorSlotContainer, active_list) == 0x20U,
              "ActorSlotContainer active_list mismatch");
#endif

/* Global pointer slot wrapper overlaid at gAnimState_0048. */
typedef struct ActorSlotEntityPtrSlot {
    ActorSlotEntity *entity; /* 0x00: head of anim-state entity list */
} ActorSlotEntityPtrSlot;

/* Global pointer slot wrapper overlaid at kActorTable_0006. */
typedef struct ActorSlotMountPtrSlot {
    ActorSlotMountTarget *target; /* 0x00: pending mount target pointer */
} ActorSlotMountPtrSlot;

#endif /* ACTOR_ENTITY_SLOTS_PART03_H */
