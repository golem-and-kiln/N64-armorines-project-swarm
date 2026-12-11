#ifndef ACTOR_ACTOR_STATE_PART06_H
#define ACTOR_ACTOR_STATE_PART06_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_STATE_MODE_ACTIVE_A          4
#define ACTOR_STATE_MODE_ACTIVE_B          6
#define ACTOR_STATE_BOOT_STEP_FREEZE       8

#define ACTOR_STATE_LEVEL_SPECIAL_A        0x0CEB
#define ACTOR_STATE_LEVEL_SPECIAL_B        0x106E
#define ACTOR_STATE_REQ_COUNT_DEFAULT      2
#define ACTOR_STATE_REQ_COUNT_SPECIAL      3
#define ACTOR_STATE_HIT_FLAG_SECTOR        0x00400000
#define ACTOR_STATE_HIT_EFFECT_SECTOR      0x13
#define ACTOR_STATE_DISPATCH_SECTOR_CLEAR  0x8000U

#define ACTOR_STATE_SCORE_MODE_HOLD        3U
#define ACTOR_STATE_SCORE_MODE_CTF         2U
#define ACTOR_STATE_MAX_SCORE              9999U
#define ACTOR_STATE_CTF_BONUS_SCORE        10U

#define ACTOR_STATE_OVERLAY_LIMIT          999
#define ACTOR_STATE_OVERLAY_DURATION_F     4.0f
#define ACTOR_STATE_WATER_DEPTH_MAX_F      1024.0f
#define ACTOR_STATE_WATER_DEPTH_INV_F      0.0009765625f
#define ACTOR_STATE_DIST_ACCUM_FAST_D      0.021
#define ACTOR_STATE_DIST_ACCUM_SLOW_D      0.0001
#define ACTOR_STATE_HARD_LAND_VEL_Y_F      (-51.19999694824219f)
#define ACTOR_STATE_STANCE_HEIGHT_CROUCH_F 40.959999084472656f
#define ACTOR_STATE_STANCE_HEIGHT_PRONE_F  81.91999816894531f
#define ACTOR_STATE_STANCE_INTERP_RATE_F   0.25f
#define ACTOR_STATE_STANCE_SPEED_SCALE_F   15.0f
#define ACTOR_STATE_STANCE_CROUCH_THRESH_F 10.239999771118164f
#define ACTOR_STATE_IMPACT_DAMP_D          0.1
#define ACTOR_STATE_WORLD_RADIUS_SQ_F      400000000.0f
#define ACTOR_STATE_RAND_SCALE_F           100.0f
#define ACTOR_STATE_ALT_ANIM_CHANCE_D      0.4
#define ACTOR_STATE_WATER_FALL_LIMIT_F     (-20.479999542236328f)

#define ACTOR_STATE_FLAG_150_UNDERWATER    0x00000080U
#define ACTOR_STATE_FLAG_150_AIRBORNE      0x00000200U
#define ACTOR_STATE_FLAG_150_LOCK_STANCE   0x00006000U
#define ACTOR_STATE_FLAG_150_WATER_MASK    0x000C0200U

#define ACTOR_STATE_FLAG_E0_CLEAR_PRE      0x00020000U
#define ACTOR_STATE_FLAG_E0_FLASH          0x00800000U
#define ACTOR_STATE_FLAG_E0_HOLD_ANIM      0x00000400U

#define ACTOR_STATE_FLAG_624_MOUNTED       0x00008000U
#define ACTOR_STATE_INPUT_OVERLAY_BTN      0x00000020U
#define ACTOR_STATE_INPUT_STANCE_BTN       0x00000400U
#define ACTOR_STATE_SECTOR_FLAG_WATER      0x0040U

#define ACTOR_STATE_RES_FLAG_HAZARD        0x00004000U
#define ACTOR_STATE_RES_FLAG_TRIGGER       0x00040000U
#define ACTOR_STATE_RES_FLAG_EDGE_TRIGGER  0x00200000U
#define ACTOR_STATE_RES_FLAG_ZONE          0x04000000U
#define ACTOR_STATE_RES_FLAG_CHECKPOINT    0x08000000U
#define ACTOR_STATE_RES_SUBFLAG_MODE_ONE   0x0001U
#define ACTOR_STATE_RES_SUBFLAG_MOUNT_EVT  0x0008U

#define ACTOR_STATE_COL_FLAG_CROUCH        0x00000080U
#define ACTOR_STATE_SESSION_UNLOCK_ALL     0x00000002U
#define ACTOR_STATE_UNLOCK_SLOT_COUNT      14

#define ACTOR_STATE_MODEL_SP_A             0x03E8
#define ACTOR_STATE_MODEL_SP_B             0x03E9
#define ACTOR_STATE_MODEL_ALT_A            0x0066
#define ACTOR_STATE_MODEL_ALT_B            0x0067
#define ACTOR_STATE_FALLBACK_ANIM_ID       0x1B58
#define ACTOR_STATE_DAMAGE_HAZARD_AMOUNT   0x0003E700
#define ACTOR_STATE_DAMAGE_HAZARD_TYPE     0x17

#define ACTOR_STATE_ID_WATER_ENTER         0x08
#define ACTOR_STATE_ID_WATER_SURFACE       0x09
#define ACTOR_STATE_ID_SWIM_IDLE           0x0A
#define ACTOR_STATE_ID_SWIM_SUBMERGE       0x0B
#define ACTOR_STATE_ID_LADDER              0x0E
#define ACTOR_STATE_ID_LOCKED_A            0x10
#define ACTOR_STATE_ID_LOCKED_B            0x11
#define ACTOR_STATE_ID_LOCKED_C            0x12
#define ACTOR_STATE_ID_WATER_ALT           0x20

#define ACTOR_STATE_HIT_KIND_ACTOR         1U
#define ACTOR_STATE_HIT_KIND_LIGHT         3U

typedef void (*ActorStateStepFn)(void *actor, void *pose);

/* Single signed integer slot overlaid on untyped global buffers. */
typedef struct ActorStateIntSlot {
    s32 value;
} ActorStateIntSlot;

/* Frame delta timing block overlaid at kCameraTable_0008. */
typedef struct ActorStateFrameTiming {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    f32 delta_time;  /* 0x04: current frame delta time */
} ActorStateFrameTiming;

STATIC_ASSERT(offsetof(ActorStateFrameTiming, delta_time) == 0x04U, "ActorStateFrameTiming delta_time mismatch");

/* Session flags overlaid at gWorldState_0093. */
typedef struct ActorStateSessionFlags {
    u32 flags_00; /* 0x00: bit 0x02 unlocks all player slots */
} ActorStateSessionFlags;

/* Match / CTF counter state overlaid at gWorldState_0099. */
typedef struct ActorStateMatchState {
    u8 reserved_00[0x2CU]; /* TODO: identify match timer/list fields 0x00-0x2B */
    s32 team_b_score_2c;   /* 0x2C: team B capture counter */
    s32 team_a_score_30;   /* 0x30: team A capture counter */
    s32 team_a_flag_34;    /* 0x34: team A flag carry state */
    s32 team_b_flag_38;    /* 0x38: team B flag carry state */
    s32 team_b_event_3c;   /* 0x3C: team B capture event flag */
    s32 team_a_event_40;   /* 0x40: team A capture event flag */
} ActorStateMatchState;

STATIC_ASSERT(offsetof(ActorStateMatchState, team_b_score_2c) == 0x2CU, "ActorStateMatchState team_b_score_2c mismatch");
STATIC_ASSERT(offsetof(ActorStateMatchState, team_a_score_30) == 0x30U, "ActorStateMatchState team_a_score_30 mismatch");
STATIC_ASSERT(offsetof(ActorStateMatchState, team_a_flag_34) == 0x34U, "ActorStateMatchState team_a_flag_34 mismatch");
STATIC_ASSERT(offsetof(ActorStateMatchState, team_b_flag_38) == 0x38U, "ActorStateMatchState team_b_flag_38 mismatch");
STATIC_ASSERT(offsetof(ActorStateMatchState, team_b_event_3c) == 0x3CU, "ActorStateMatchState team_b_event_3c mismatch");
STATIC_ASSERT(offsetof(ActorStateMatchState, team_a_event_40) == 0x40U, "ActorStateMatchState team_a_event_40 mismatch");

/* Camera HUD overlay context overlaid at gWorldState_0088. */
typedef struct ActorStateOverlayContext {
    u8 primary_00[0x40U];   /* 0x00: primary camera overlay state */
    u8 secondary_40[0x40U]; /* 0x40: secondary overlay target buffer */
} ActorStateOverlayContext;

STATIC_ASSERT(offsetof(ActorStateOverlayContext, secondary_40) == 0x40U, "ActorStateOverlayContext secondary_40 mismatch");

/* Sector header referenced by ActorStatePlayer::sector_10. */
typedef struct ActorStateSector {
    u16 reserved_00; /* TODO: identify sector word at 0x00 */
    u16 flags_02;    /* 0x02: sector flags (bit 0x40 marks water sector) */
} ActorStateSector;

STATIC_ASSERT(offsetof(ActorStateSector, flags_02) == 0x02U, "ActorStateSector flags_02 mismatch");

/* Base pose descriptor referenced by ActorStatePlayer::desc_14. */
typedef struct ActorStateBaseDesc {
    u8 reserved_00[0x0CU]; /* TODO: identify descriptor fields 0x00-0x0B */
    s16 model_index_0c;    /* 0x0C: model lookup index into kActorTable_0009 */
} ActorStateBaseDesc;

STATIC_ASSERT(offsetof(ActorStateBaseDesc, model_index_0c) == 0x0CU, "ActorStateBaseDesc model_index_0c mismatch");

/* Player profile descriptor referenced by ActorStatePlayer::desc_570. */
typedef struct ActorStateProfile {
    u8 reserved_00[0x08U]; /* TODO: identify profile fields 0x00-0x07 */
    u16 score_08;          /* 0x08: player score counter */
    u8 reserved_0a[0x28U]; /* TODO: identify profile fields 0x0A-0x31 */
    s8 character_32;       /* 0x32: character/variant selector */
    u8 reserved_33[0x0DU]; /* TODO: identify profile fields 0x33-0x3F */
    u8 special_flag_40;    /* 0x40: special mode/team flag */
} ActorStateProfile;

STATIC_ASSERT(offsetof(ActorStateProfile, score_08) == 0x08U, "ActorStateProfile score_08 mismatch");
STATIC_ASSERT(offsetof(ActorStateProfile, character_32) == 0x32U, "ActorStateProfile character_32 mismatch");
STATIC_ASSERT(offsetof(ActorStateProfile, special_flag_40) == 0x40U, "ActorStateProfile special_flag_40 mismatch");

/* Sector/resource descriptor returned by SwarmAnimHandle_QueryResource. */
typedef struct ActorStateAnimResource {
    u8 reserved_00[0x44U]; /* TODO: identify resource fields 0x00-0x43 */
    u32 flags_44;          /* 0x44: sector behavior/trigger flags */
    u16 trigger_id_48;     /* 0x48: event trigger ID */
    u16 reserved_4a;       /* TODO: identify halfword at 0x4A */
    u16 zone_id_4c;        /* 0x4C: zone/checkpoint ID */
    u8 reserved_4e[0x06U]; /* TODO: identify fields 0x4E-0x53 */
    u16 subflags_54;       /* 0x54: secondary resource flags */
} ActorStateAnimResource;

STATIC_ASSERT(offsetof(ActorStateAnimResource, flags_44) == 0x44U, "ActorStateAnimResource flags_44 mismatch");
STATIC_ASSERT(offsetof(ActorStateAnimResource, trigger_id_48) == 0x48U, "ActorStateAnimResource trigger_id_48 mismatch");
STATIC_ASSERT(offsetof(ActorStateAnimResource, zone_id_4c) == 0x4CU, "ActorStateAnimResource zone_id_4c mismatch");
STATIC_ASSERT(offsetof(ActorStateAnimResource, subflags_54) == 0x54U, "ActorStateAnimResource subflags_54 mismatch");

/* Hit actor header pointed to by gRenderState_0085. */
typedef struct ActorStateHitActor {
    u8 kind_00; /* 0x00: hit target kind (1 = actor, 3 = light) */
} ActorStateHitActor;

/* Global hit-actor pointer slot overlaid at gRenderState_0085. */
typedef struct ActorStateHitSlot {
    ActorStateHitActor *actor; /* 0x00: last hit actor/light object */
} ActorStateHitSlot;

/* Position mirror object referenced by input_block_648.pos_holder_10. */
typedef struct ActorStatePosHolder {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    Vec3f pos;       /* 0x04: mirrored world position */
} ActorStatePosHolder;

STATIC_ASSERT(offsetof(ActorStatePosHolder, pos) == 0x04U, "ActorStatePosHolder pos mismatch");

/* Weapon model entry pointed to by kRenderTable_0017[weapon_index]. */
typedef struct ActorStateWeaponModelDesc {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    u16 model_id_04; /* 0x04: weapon viewmodel ID */
} ActorStateWeaponModelDesc;

STATIC_ASSERT(offsetof(ActorStateWeaponModelDesc, model_id_04) == 0x04U, "ActorStateWeaponModelDesc model_id_04 mismatch");

/* Stride-0x18 state update callback entry overlaid at kActorTable_0036. */
typedef struct ActorStateStepTableEntry {
    ActorStateStepFn step_fn;
    u8 reserved_tail[0x18U - sizeof(ActorStateStepFn)];
} ActorStateStepTableEntry;

STATIC_ASSERT(sizeof(ActorStateStepTableEntry) == 0x18U, "ActorStateStepTableEntry size mismatch");

/* Stride-0x18 collision profile pointer entry overlaid at kWorldTable_0022. */
typedef struct ActorStateCollisionTableEntry {
    s32 *collision_flags_ptr;
    u8 reserved_tail[0x18U - sizeof(s32 *)];
} ActorStateCollisionTableEntry;

STATIC_ASSERT(sizeof(ActorStateCollisionTableEntry) == 0x18U, "ActorStateCollisionTableEntry size mismatch");

/* Secondary/viewmodel pose block embedded at offset 0x2B0 of ActorStatePlayer. */
typedef struct ActorStateSecondaryPose {
    u32 header_00;                /* 0x00: pose header word */
    Vec3f pos;                    /* 0x04: mirrored world position */
    ActorStateSector *sector_10;  /* 0x10: mirrored sector pointer */
    u8 reserved_14[0x38U];        /* TODO: identify fields 0x14-0x4B */
    Quat4f quat_4c;               /* 0x4C: mirrored orientation quaternion */
    f32 yaw_5c;                   /* 0x5C: mirrored yaw angle */
} ActorStateSecondaryPose;

/* Snapshot/input block embedded at offset 0x648 of ActorStatePlayer (0x38 bytes on N64). */
typedef struct ActorStateInputBlock {
    u32 words_00[4];                    /* 0x00: buffered event/input state words */
    ActorStatePosHolder *pos_holder_10; /* 0x10: mirrored position target */
    u32 words_14[5];                    /* 0x14: buffered analog axis words */
    u32 input_flags;                    /* 0x28: button/action bitmask (0x670) */
    u32 input_word_2c;                  /* 0x2C: cleared after physics step (0x674) */
    u32 input_word_30;                  /* 0x30: cleared after physics step (0x678) */
    u32 input_word_34;                  /* 0x34: cleared after physics step (0x67C) */
} ActorStateInputBlock;

/* Minimal pose view passed as second argument to ActorState_Update_0032. */
typedef struct ActorStatePoseView {
    u8 reserved_00[0x18U]; /* TODO: identify fields 0x00-0x17 */
    Vec3f vel_18;          /* 0x18: linear velocity (vel_18.y at 0x1C) */
    u8 reserved_24[0x12CU]; /* TODO: identify fields 0x24-0x14F */
    u32 flags_150;         /* 0x150: contact/environment flags */
} ActorStatePoseView;

STATIC_ASSERT(offsetof(ActorStatePoseView, vel_18) == 0x18U, "ActorStatePoseView vel_18 mismatch");
STATIC_ASSERT(offsetof(ActorStatePoseView, flags_150) == 0x150U, "ActorStatePoseView flags_150 mismatch");

/* Primary player actor structure updated by ActorState_Update_0031 and ActorState_Update_0032. */
typedef struct ActorStatePlayer {
    u8 kind_00;                                 /* 0x000: actor kind tag */
    u8 reserved_01[3];                          /* TODO: identify header bytes 0x001-0x003 */
    Vec3f pos;                                  /* 0x004: world position */
    ActorStateSector *sector_10;                /* 0x010: current sector/resource handle */
    const ActorStateBaseDesc *desc_14;          /* 0x014: static actor base descriptor */
    Vec3f vel_18;                               /* 0x018: linear velocity */
    u8 reserved_24[0x28U];                      /* TODO: identify fields 0x024-0x04B */
    Quat4f quat_4c;                             /* 0x04C: orientation quaternion */
    f32 yaw_5c;                                 /* 0x05C: facing yaw angle */
    u8 reserved_60[0x80U];                      /* TODO: identify fields 0x060-0x0DF */
    u32 flags_e0;                               /* 0x0E0: status/render flags */
    u32 reserved_e4;                            /* TODO: identify field at 0x0E4 */
    s16 cur_anim_e8;                            /* 0x0E8: active mesh animation ID */
    u8 reserved_ea[4];                          /* TODO: identify fields 0x0EA-0x0ED */
    s8 anim_done_ee;                            /* 0x0EE: non-zero when animation cycle finished */
    u8 reserved_ef[0x61U];                      /* TODO: identify fields 0x0EF-0x14F */
    u32 flags_150;                              /* 0x150: environment/event flags */
    u8 reserved_154[0x68U];                     /* TODO: identify fields 0x154-0x1BB */
    void *self_1bc;                             /* 0x1BC: self back-pointer */
    u8 reserved_1c0[0xF0U];                     /* TODO: identify fields 0x1C0-0x2AF */
    ActorStateSecondaryPose secondary_pose_2b0; /* 0x2B0: secondary/viewmodel pose */
    u8 reserved_310[0xF0U];                     /* TODO: identify fields 0x310-0x3FF */
    u8 weapon_state_400[0x2CU];                 /* 0x400: weapon subsystem block */
    void *weapon_slot_42c;                      /* 0x42C: equipped weapon slot pointer */
    u8 reserved_430[0x3CU];                     /* TODO: identify fields 0x430-0x46B */
    void *self_46c;                             /* 0x46C: secondary self back-pointer */
    u8 reserved_470[0xF8U];                     /* TODO: identify fields 0x470-0x567 */
    s32 mode_568;                               /* 0x568: active update mode (4 or 6) */
    s32 port_index_56c;                         /* 0x56C: controller port index */
    ActorStateProfile *desc_570;                /* 0x570: player profile descriptor */
    u8 reserved_574[0x08U];                     /* TODO: identify fields 0x574-0x57B */
    s32 health_57c;                             /* 0x57C: player health / alive counter */
    u8 reserved_580[0x08U];                     /* TODO: identify fields 0x580-0x587 */
    s32 zone_id_588;                            /* 0x588: current zone ID */
    s32 checkpoint_zone_58c;                    /* 0x58C: last checkpoint zone ID */
    u8 reserved_590[0x1EU];                     /* TODO: identify fields 0x590-0x5AD */
    u8 unlocked_items_5ae[14];                  /* 0x5AE: unlocked item/weapon flags */
    u32 reserved_5bc;                           /* TODO: identify field at 0x5BC */
    s16 weapon_index_5c0;                       /* 0x5C0: active weapon model index */
    u8 reserved_5c2[0x4EU];                     /* TODO: identify fields 0x5C2-0x60F */
    s16 state_id_610;                           /* 0x610: current actor state ID */
    s16 prev_state_id_612;                      /* 0x612: previous actor state ID */
    s16 prev_step_state_614;                    /* 0x614: state ID before current sub-step */
    u16 reserved_616;                           /* TODO: identify halfword at 0x616 */
    f32 state_timer_618;                        /* 0x618: elapsed time in current state */
    u32 prev_step_flags_61c;                    /* 0x61C: flags_624 snapshot before sub-step */
    u32 prev_flags_620;                         /* 0x620: previous state flags */
    u32 flags_624;                              /* 0x624: current state flags */
    u32 reserved_628;                           /* TODO: identify field at 0x628 */
    f32 step_dt_62c;                            /* 0x62C: scaled delta time for current step */
    f32 timer_630;                              /* 0x630: cooldown timer A */
    f32 timer_634;                              /* 0x634: cooldown timer B */
    f32 timer_638;                              /* 0x638: action cooldown timer C */
    u8 reserved_63c[0x0CU];                     /* TODO: identify fields 0x63C-0x647 */
    ActorStateInputBlock input_block_648;       /* 0x648: buffered input/pose snapshot block */
    f32 move_speed_x_680;                       /* 0x680: forward movement speed */
    f32 move_speed_z_684;                       /* 0x684: strafe movement speed */
    f32 horiz_speed_688;                        /* 0x688: horizontal speed magnitude */
    f32 prev_vel_y_68c;                         /* 0x68C: previous vertical velocity */
    s32 was_on_ground_690;                      /* 0x690: previous grounded state */
    u8 reserved_694[0x10U];                     /* TODO: identify fields 0x694-0x6A3 */
    f32 air_time_6a4;                           /* 0x6A4: continuous airborne duration */
    Vec3f saved_pos_6a8;                        /* 0x6A8: position at start of sub-step */
    f32 timer_6b4;                              /* 0x6B4: recovery/cooldown timer */
    u8 reserved_6b8[0x10U];                     /* TODO: identify fields 0x6B8-0x6C7 */
    f32 stance_height_6c8;                      /* 0x6C8: interpolated crouch/prone offset */
    s32 stance_mode_6cc;                        /* 0x6CC: stance mode (0=stand, 1=crouch, 2=prone) */
    u8 reserved_6d0[0x34U];                     /* TODO: identify fields 0x6D0-0x703 */
    f32 distance_accum_704;                     /* 0x704: slow distance accumulator */
    f32 distance_accum_708;                     /* 0x708: fast stride/bob distance accumulator */
    u8 reserved_70c[0x14U];                     /* TODO: identify fields 0x70C-0x71F */
    Vec3f prev_frame_pos_720;                   /* 0x720: previous frame world position */
    f32 reserved_72c;                           /* TODO: identify field at 0x72C */
    f32 speed_scale_730;                        /* 0x730: animation/movement time multiplier */
    u8 reserved_734[0x64U];                     /* TODO: identify fields 0x734-0x797 */
    s32 carrying_flag_798;                      /* 0x798: non-zero when carrying CTF flag */
    s32 flag_79c;                               /* 0x79C: unlock-all flag set from session flags */
    u8 reserved_7a0[0x24U];                     /* TODO: identify fields 0x7A0-0x7C3 */
    void *target_7c4;                           /* 0x7C4: mounted/linked target handle */
    s32 target_type_7c8;                        /* 0x7C8: linked target subtype ID */
    Vec3f delta_pos_7cc;                        /* 0x7CC: frame displacement vector */
    u8 reserved_7d8[0x18U];                     /* TODO: identify fields 0x7D8-0x7EF */
    s32 team_7f0;                               /* 0x7F0: player team ID */
    u8 reserved_7f4[0x08U];                     /* TODO: identify fields 0x7F4-0x7FB */
    s32 anim_id_7fc;                            /* 0x7FC: requested animation ID */
    s32 prev_anim_id_800;                       /* 0x800: previously applied animation ID */
    u8 reserved_804[0xC4U];                     /* TODO: identify fields 0x804-0x8C7 */
    u8 wheel_state_8c8[0x3C8U];                 /* 0x8C8: auxiliary wheel/weapon state block */
    f32 flash_timer_c90;                        /* 0xC90: flash/invulnerability duration timer */
    u8 reserved_c94[0x0CU];                     /* TODO: identify fields 0xC94-0xC9F */
    s32 pending_trigger_ca0;                    /* 0xCA0: deferred trigger ID (-1 if none) */
} ActorStatePlayer;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorStateSecondaryPose) == 0x60U, "ActorStateSecondaryPose size mismatch");
STATIC_ASSERT(sizeof(ActorStateInputBlock) == 0x38U, "ActorStateInputBlock size mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, pos) == 0x004U, "ActorStatePlayer pos mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, sector_10) == 0x010U, "ActorStatePlayer sector_10 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, desc_14) == 0x014U, "ActorStatePlayer desc_14 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, vel_18) == 0x018U, "ActorStatePlayer vel_18 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, quat_4c) == 0x04CU, "ActorStatePlayer quat_4c mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, yaw_5c) == 0x05CU, "ActorStatePlayer yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, flags_e0) == 0x0E0U, "ActorStatePlayer flags_e0 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, cur_anim_e8) == 0x0E8U, "ActorStatePlayer cur_anim_e8 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, anim_done_ee) == 0x0EEU, "ActorStatePlayer anim_done_ee mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, flags_150) == 0x150U, "ActorStatePlayer flags_150 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, self_1bc) == 0x1BCU, "ActorStatePlayer self_1bc mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, secondary_pose_2b0) == 0x2B0U, "ActorStatePlayer secondary_pose_2b0 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, weapon_state_400) == 0x400U, "ActorStatePlayer weapon_state_400 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, weapon_slot_42c) == 0x42CU, "ActorStatePlayer weapon_slot_42c mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, self_46c) == 0x46CU, "ActorStatePlayer self_46c mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, mode_568) == 0x568U, "ActorStatePlayer mode_568 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, desc_570) == 0x570U, "ActorStatePlayer desc_570 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, health_57c) == 0x57CU, "ActorStatePlayer health_57c mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, zone_id_588) == 0x588U, "ActorStatePlayer zone_id_588 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, checkpoint_zone_58c) == 0x58CU, "ActorStatePlayer checkpoint_zone_58c mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, unlocked_items_5ae) == 0x5AEU, "ActorStatePlayer unlocked_items_5ae mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, weapon_index_5c0) == 0x5C0U, "ActorStatePlayer weapon_index_5c0 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, state_id_610) == 0x610U, "ActorStatePlayer state_id_610 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, state_timer_618) == 0x618U, "ActorStatePlayer state_timer_618 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, flags_624) == 0x624U, "ActorStatePlayer flags_624 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, step_dt_62c) == 0x62CU, "ActorStatePlayer step_dt_62c mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, timer_630) == 0x630U, "ActorStatePlayer timer_630 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, timer_638) == 0x638U, "ActorStatePlayer timer_638 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, input_block_648) == 0x648U, "ActorStatePlayer input_block_648 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, move_speed_x_680) == 0x680U, "ActorStatePlayer move_speed_x_680 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, move_speed_z_684) == 0x684U, "ActorStatePlayer move_speed_z_684 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, horiz_speed_688) == 0x688U, "ActorStatePlayer horiz_speed_688 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, prev_vel_y_68c) == 0x68CU, "ActorStatePlayer prev_vel_y_68c mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, was_on_ground_690) == 0x690U, "ActorStatePlayer was_on_ground_690 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, air_time_6a4) == 0x6A4U, "ActorStatePlayer air_time_6a4 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, saved_pos_6a8) == 0x6A8U, "ActorStatePlayer saved_pos_6a8 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, timer_6b4) == 0x6B4U, "ActorStatePlayer timer_6b4 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, stance_height_6c8) == 0x6C8U, "ActorStatePlayer stance_height_6c8 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, stance_mode_6cc) == 0x6CCU, "ActorStatePlayer stance_mode_6cc mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, distance_accum_704) == 0x704U, "ActorStatePlayer distance_accum_704 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, distance_accum_708) == 0x708U, "ActorStatePlayer distance_accum_708 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, prev_frame_pos_720) == 0x720U, "ActorStatePlayer prev_frame_pos_720 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, speed_scale_730) == 0x730U, "ActorStatePlayer speed_scale_730 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, carrying_flag_798) == 0x798U, "ActorStatePlayer carrying_flag_798 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, flag_79c) == 0x79CU, "ActorStatePlayer flag_79c mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, target_7c4) == 0x7C4U, "ActorStatePlayer target_7c4 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, target_type_7c8) == 0x7C8U, "ActorStatePlayer target_type_7c8 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, delta_pos_7cc) == 0x7CCU, "ActorStatePlayer delta_pos_7cc mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, team_7f0) == 0x7F0U, "ActorStatePlayer team_7f0 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, anim_id_7fc) == 0x7FCU, "ActorStatePlayer anim_id_7fc mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, prev_anim_id_800) == 0x800U, "ActorStatePlayer prev_anim_id_800 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, wheel_state_8c8) == 0x8C8U, "ActorStatePlayer wheel_state_8c8 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, flash_timer_c90) == 0xC90U, "ActorStatePlayer flash_timer_c90 mismatch");
STATIC_ASSERT(offsetof(ActorStatePlayer, pending_trigger_ca0) == 0xCA0U, "ActorStatePlayer pending_trigger_ca0 mismatch");
#endif

#endif /* ACTOR_ACTOR_STATE_PART06_H */
