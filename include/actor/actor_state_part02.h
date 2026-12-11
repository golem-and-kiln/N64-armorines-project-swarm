#ifndef ACTOR_ACTOR_STATE_PART02_H
#define ACTOR_ACTOR_STATE_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

/* Overlay text-table pointer slot for the low-health warning banner. */
#define ACTOR_STATE_TEXT_LOW_HEALTH_ADDR     0x004303E8U

/* N64 F3DEX2 / RDP display list opcodes and clip-ratio values emitted during actor rendering. */
#define ACTOR_STATE_GBI_RDP_PIPESYNC_HI      0xE7000000U
#define ACTOR_STATE_GBI_OTHERMODE_H_PERSP    0xE3000A01U
#define ACTOR_STATE_GBI_OTHERMODE_H_CYCLE    0xE3000C00U
#define ACTOR_STATE_GBI_OTHERMODE_H_TEXFILT  0xE3001201U
#define ACTOR_STATE_GBI_GEOMETRYMODE_HI      0xD9FFFFFFU
#define ACTOR_STATE_GBI_CLIP_RNX             0xDB040004U
#define ACTOR_STATE_GBI_CLIP_RNY             0xDB04000CU
#define ACTOR_STATE_GBI_CLIP_RPX             0xDB040014U
#define ACTOR_STATE_GBI_CLIP_RPY             0xDB04001CU

#define ACTOR_STATE_GBI_PERSP_VAL            0x00100000U
#define ACTOR_STATE_GBI_CYCLE_VAL            0x00080000U
#define ACTOR_STATE_GBI_TEXFILT_VAL          0x00002000U
#define ACTOR_STATE_GBI_GEOM_CULL_VAL        0x00010000U
#define ACTOR_STATE_GBI_CLIP_RATIO_1_POS     0x00000001U
#define ACTOR_STATE_GBI_CLIP_RATIO_1_NEG     0x0000FFFFU
#define ACTOR_STATE_GBI_CLIP_RATIO_2_POS     0x00000002U
#define ACTOR_STATE_GBI_CLIP_RATIO_2_NEG     0x0000FFFEU

/* Session, state, damage, and weapon constants. */
#define ACTOR_STATE_MODE_MP                  1U
#define ACTOR_STATE_MODE_COOP                2U
#define ACTOR_STATE_MP_SUBMODE_CTF           2U
#define ACTOR_STATE_WORLD_FLAG_SECTOR_GATE   0x00000001U
#define ACTOR_STATE_WORLD_FLAG_INF_AMMO      0x00000004U

#define ACTOR_STATE_FLAG_NO_HURT_SFX         0x00000080U
#define ACTOR_STATE_FLAG_CLEAR_ON_MP_DEATH   0xFF7FFFFFU
#define ACTOR_STATE_DMG_FLAG_HEAVY           0x02000000
#define ACTOR_STATE_DMG_FLAG_ALT             0x01000000

#define ACTOR_STATE_AMMO_SLOT_COUNT          15
#define ACTOR_STATE_WEAPON_OWNED_COUNT       17
#define ACTOR_STATE_MP_SPAWN_MAX             32
#define ACTOR_STATE_LOW_HEALTH_THRESHOLD     0x0F01
#define ACTOR_STATE_FLASH_MIN                0x80
#define ACTOR_STATE_FLASH_MAX                0xFF
#define ACTOR_STATE_FLASH_HIT_DURATION       0x1E
#define ACTOR_STATE_FLASH_DEATH_DURATION     0x0C
#define ACTOR_STATE_SFX_HURT_ALT             0x07F4
#define ACTOR_STATE_SFX_HURT_STD             0x0806
#define ACTOR_STATE_NONE                     (-1)

/* Floating-point constants for weapon recoil, damage boost, MP armor scaling, and hit shake. */
#define ACTOR_STATE_UNIT_F                   1.0f
#define ACTOR_STATE_ANIM_STEP_F              3.0f
#define ACTOR_STATE_BOOST_SCALE_F            4.0f
#define ACTOR_STATE_FIXED_INV_256_D          0.00390625
#define ACTOR_STATE_UNIT_D                   1.0
#define ACTOR_STATE_ARMOR_FACTOR_D           0.3
#define ACTOR_STATE_FIXED_256_D              256.0
#define ACTOR_STATE_DAMAGE_SHAKE_SCALE_F     0.06666667014360428f
#define ACTOR_STATE_DAMAGE_SHAKE_FREQ_F      51.19999694824219f

/* N64 64-bit display list command packet appended to gBootState_0044. */
typedef struct ActorStateRdpCommand {
    u32 w0;
    u32 w1;
} ActorStateRdpCommand;

STATIC_ASSERT(sizeof(ActorStateRdpCommand) == 0x08U, "ActorStateRdpCommand size mismatch");

/* Opaque byte view used to convert 32-bit addresses to void* without plain pointer casts. */
typedef struct ActorStateOpaqueView {
    u8 byte_00;
} ActorStateOpaqueView;

/* Overlay string pointer slot holding a 32-bit N64 pointer to localized text. */
typedef struct ActorStateTextPtrSlot {
    u32 text_addr;
} ActorStateTextPtrSlot;

/* Pointer slot wrapper used to read linked-list head pointers from raw byte buffers. */
typedef struct ActorStatePtrSlot {
    void *ptr;
} ActorStatePtrSlot;

/* Mission identifier word whose low byte (offset 0x03 on big-endian N64) is also read directly. */
typedef union ActorMissionWord {
    s32 id_word;
    u8 bytes[4];
} ActorMissionWord;

STATIC_ASSERT(sizeof(ActorMissionWord) == 0x04U, "ActorMissionWord size mismatch");

/* Global session and multiplayer state block overlaid at gWorldState_0093. */
typedef struct ActorWorldSessionState {
    u32 flags_00;                      /* 0x000: bit 0=sector damage gate, bit 2=infinite ammo */
    u8 reserved_04[0x15U];             /* TODO: identify fields 0x004-0x018 */
    u8 freeze_flag_19;                 /* 0x019: active game mode (matches gActorFreezeFlag) */
    u8 reserved_1a[0x09U];             /* TODO: identify fields 0x01A-0x022 */
    u8 mp_mode_23;                     /* 0x023: multiplayer submode (2 = flag capture) */
    u8 reserved_24[0x1F8U];            /* TODO: identify fields 0x024-0x21B */
    s32 team1_flag_held_21c;           /* 0x21C: team 1 flag carrier active state */
    s32 team0_flag_held_220;           /* 0x220: team 0 flag carrier active state */
    s32 team0_flag_drop_224;           /* 0x224: team 0 flag drop notification flag */
    s32 team1_flag_drop_228;           /* 0x228: team 1 flag drop notification flag */
    u8 reserved_22c[0x34U];            /* TODO: identify fields 0x22C-0x25F */
    ActorMissionWord mission_info_260; /* 0x260: mission progression word and byte at 0x263 */
    u8 reserved_264[0x0BU];            /* TODO: identify fields 0x264-0x26E */
    u8 slot_26f;                       /* 0x26F: saved mission equipment byte copied to actor+0x565 */
    u8 reserved_270[0x03U];            /* TODO: identify fields 0x270-0x272 */
    u8 slot_273;                       /* 0x273: saved mission equipment byte copied to actor+0x586 */
    s32 mission_active_274;            /* 0x274: non-zero when mission loadout carryover is active */
} ActorWorldSessionState;

STATIC_ASSERT(offsetof(ActorWorldSessionState, freeze_flag_19) == 0x019U,
              "ActorWorldSessionState freeze_flag_19 mismatch");
STATIC_ASSERT(offsetof(ActorWorldSessionState, mp_mode_23) == 0x023U,
              "ActorWorldSessionState mp_mode_23 mismatch");
STATIC_ASSERT(offsetof(ActorWorldSessionState, team1_flag_held_21c) == 0x21CU,
              "ActorWorldSessionState team1_flag_held_21c mismatch");
STATIC_ASSERT(offsetof(ActorWorldSessionState, team0_flag_held_220) == 0x220U,
              "ActorWorldSessionState team0_flag_held_220 mismatch");
STATIC_ASSERT(offsetof(ActorWorldSessionState, team0_flag_drop_224) == 0x224U,
              "ActorWorldSessionState team0_flag_drop_224 mismatch");
STATIC_ASSERT(offsetof(ActorWorldSessionState, team1_flag_drop_228) == 0x228U,
              "ActorWorldSessionState team1_flag_drop_228 mismatch");
STATIC_ASSERT(offsetof(ActorWorldSessionState, mission_info_260) == 0x260U,
              "ActorWorldSessionState mission_info_260 mismatch");
STATIC_ASSERT(offsetof(ActorWorldSessionState, slot_26f) == 0x26FU,
              "ActorWorldSessionState slot_26f mismatch");
STATIC_ASSERT(offsetof(ActorWorldSessionState, slot_273) == 0x273U,
              "ActorWorldSessionState slot_273 mismatch");
STATIC_ASSERT(offsetof(ActorWorldSessionState, mission_active_274) == 0x274U,
              "ActorWorldSessionState mission_active_274 mismatch");

/* Ammo cost field read as s16 for standard weapons or high/low byte for energy weapons. */
typedef union ActorAmmoCostField {
    s16 cost_s16;
    u8 bytes[2];
} ActorAmmoCostField;

STATIC_ASSERT(sizeof(ActorAmmoCostField) == 0x02U, "ActorAmmoCostField size mismatch");

/* Weapon ammo consumption and default action descriptor. */
typedef struct ActorAmmoDesc {
    s16 ammo_slot_00;          /* 0x00: index into actor ammo_counts_590[] */
    u16 reserved_02;           /* TODO: identify halfword at 0x02 */
    s16 action_id_04;          /* 0x04: default projectile/action ID */
    ActorAmmoCostField cost_06; /* 0x06: s16 ammo cost or byte[1] energy cost */
} ActorAmmoDesc;

STATIC_ASSERT(offsetof(ActorAmmoDesc, action_id_04) == 0x04U, "ActorAmmoDesc action_id_04 mismatch");
STATIC_ASSERT(offsetof(ActorAmmoDesc, cost_06) == 0x06U, "ActorAmmoDesc cost_06 mismatch");

/* Static weapon table descriptor stored in kRenderTable_0017. */
typedef struct ActorWeaponDesc {
    u8 reserved_00[0x20U];          /* TODO: identify fields 0x00-0x1F */
    const ActorAmmoDesc *ammo_desc_20; /* 0x20: optional ammo/action descriptor */
    u8 reserved_24[0x0CU];          /* TODO: identify fields 0x24-0x2F */
    f32 view_left_30;               /* 0x30: normalized first-person weapon viewport left */
    f32 view_top_34;                /* 0x34: normalized first-person weapon viewport top */
    f32 view_right_38;              /* 0x38: normalized first-person weapon viewport right */
    f32 view_bottom_3c;             /* 0x3C: normalized first-person weapon viewport bottom */
    s32 weapon_data_40;             /* 0x40: MP initial weapon model handle */
    s32 weapon_param_44;            /* 0x44: MP initial weapon auxiliary param */
} ActorWeaponDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorWeaponDesc, ammo_desc_20) == 0x20U, "ActorWeaponDesc ammo_desc_20 mismatch");
STATIC_ASSERT(offsetof(ActorWeaponDesc, view_left_30) == 0x30U, "ActorWeaponDesc view_left_30 mismatch");
STATIC_ASSERT(offsetof(ActorWeaponDesc, view_top_34) == 0x34U, "ActorWeaponDesc view_top_34 mismatch");
STATIC_ASSERT(offsetof(ActorWeaponDesc, view_right_38) == 0x38U, "ActorWeaponDesc view_right_38 mismatch");
STATIC_ASSERT(offsetof(ActorWeaponDesc, view_bottom_3c) == 0x3CU, "ActorWeaponDesc view_bottom_3c mismatch");
STATIC_ASSERT(offsetof(ActorWeaponDesc, weapon_data_40) == 0x40U, "ActorWeaponDesc weapon_data_40 mismatch");
STATIC_ASSERT(offsetof(ActorWeaponDesc, weapon_param_44) == 0x44U, "ActorWeaponDesc weapon_param_44 mismatch");
#endif

/* Split-screen viewport bounds passed to ActorState_Update_0014. */
typedef struct ActorStateViewport {
    u8 reserved_00[0x28CU]; /* TODO: identify camera fields 0x000-0x28B */
    f32 width_28c;          /* 0x28C: viewport width in pixels */
    f32 height_290;         /* 0x290: viewport height in pixels */
    f32 origin_x_294;       /* 0x294: viewport left X in pixels */
    f32 origin_y_298;       /* 0x298: viewport top Y in pixels */
} ActorStateViewport;

STATIC_ASSERT(offsetof(ActorStateViewport, width_28c) == 0x28CU, "ActorStateViewport width_28c mismatch");
STATIC_ASSERT(offsetof(ActorStateViewport, height_290) == 0x290U, "ActorStateViewport height_290 mismatch");
STATIC_ASSERT(offsetof(ActorStateViewport, origin_x_294) == 0x294U, "ActorStateViewport origin_x_294 mismatch");
STATIC_ASSERT(offsetof(ActorStateViewport, origin_y_298) == 0x298U, "ActorStateViewport origin_y_298 mismatch");

/* Camera state referenced by ActorStateEntity::camera_574. */
typedef struct ActorCameraState {
    u8 reserved_00[0x118U]; /* TODO: identify camera fields 0x000-0x117 */
    Vec3f view_pos_118;     /* 0x118: camera eye world position */
    u8 reserved_124[0x440U]; /* TODO: identify camera fields 0x124-0x563 */
    u32 cloaked_flag_564;   /* 0x564: non-zero prevents auto-aim targeting */
} ActorCameraState;

STATIC_ASSERT(offsetof(ActorCameraState, view_pos_118) == 0x118U, "ActorCameraState view_pos_118 mismatch");
STATIC_ASSERT(offsetof(ActorCameraState, cloaked_flag_564) == 0x564U,
              "ActorCameraState cloaked_flag_564 mismatch");

/* Player profile record referenced by ActorStateEntity::profile_570. */
typedef struct ActorStateProfileDesc {
    u8 reserved_00[0x32U]; /* TODO: identify profile fields 0x00-0x31 */
    s8 voice_type_32;      /* 0x32: character variant (0 or 1) */
    u8 reserved_33;        /* TODO: identify byte at 0x33 */
    u8 armor_level_34;     /* 0x34: multiplayer damage resistance level */
    u8 reserved_35[0x0BU]; /* TODO: identify profile fields 0x35-0x3F */
    u8 flag_40;            /* 0x40: special multiplayer player role flag */
} ActorStateProfileDesc;

STATIC_ASSERT(offsetof(ActorStateProfileDesc, voice_type_32) == 0x32U,
              "ActorStateProfileDesc voice_type_32 mismatch");
STATIC_ASSERT(offsetof(ActorStateProfileDesc, armor_level_34) == 0x34U,
              "ActorStateProfileDesc armor_level_34 mismatch");
STATIC_ASSERT(offsetof(ActorStateProfileDesc, flag_40) == 0x40U,
              "ActorStateProfileDesc flag_40 mismatch");

/* Controller/input context referenced by ActorStateEntity::controller_658. */
typedef struct ActorControllerState {
    u8 reserved_00[0x138U]; /* TODO: identify controller fields 0x000-0x137 */
    u8 rumble_slot_138;     /* 0x138: hit-feedback rumble/effect slot */
} ActorControllerState;

STATIC_ASSERT(offsetof(ActorControllerState, rumble_slot_138) == 0x138U,
              "ActorControllerState rumble_slot_138 mismatch");

/* Shared actor/object metadata descriptor referenced at offset 0x14. */
typedef struct ActorMetaDesc {
    s32 kind_00;           /* 0x00: scene object category (1=enemy, 4=prop, 11=player) */
    u8 reserved_04[0x08U]; /* TODO: identify fields 0x04-0x0B */
    s16 model_index_0c;    /* 0x0C: index into kActorTable_0009 for MP character model */
} ActorMetaDesc;

STATIC_ASSERT(offsetof(ActorMetaDesc, model_index_0c) == 0x0CU, "ActorMetaDesc model_index_0c mismatch");

/* Spawn point entry populated by LevelLoad_Update_0031. */
typedef struct ActorSpawnPoint {
    Vec3f pos;        /* 0x00: spawn world position */
    f32 yaw;          /* 0x0C: initial facing yaw */
    s16 reserved_10;  /* TODO: identify halfword at 0x10 */
    s16 sector_id_12; /* 0x12: level sector index */
} ActorSpawnPoint;

STATIC_ASSERT(sizeof(ActorSpawnPoint) == 0x14U, "ActorSpawnPoint size mismatch");
STATIC_ASSERT(offsetof(ActorSpawnPoint, yaw) == 0x0CU, "ActorSpawnPoint yaw mismatch");
STATIC_ASSERT(offsetof(ActorSpawnPoint, sector_id_12) == 0x12U, "ActorSpawnPoint sector_id_12 mismatch");

/* Damage forwarding packet passed to AnimPose_Update_0058 when mounted. */
typedef struct ActorDamagePacket {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    s32 damage_04;   /* 0x04: incoming damage amount */
    u32 reserved_08; /* TODO: identify word at 0x08 */
    s32 flags_0c;    /* 0x0C: incoming damage flags */
} ActorDamagePacket;

STATIC_ASSERT(offsetof(ActorDamagePacket, damage_04) == 0x04U, "ActorDamagePacket damage_04 mismatch");
STATIC_ASSERT(offsetof(ActorDamagePacket, flags_0c) == 0x0CU, "ActorDamagePacket flags_0c mismatch");

/* Mounted vehicle/turret target referenced by ActorStateEntity::target_7c4. */
typedef struct ActorMountedTarget {
    u8 reserved_00[0x150U]; /* TODO: identify fields 0x000-0x14F */
    u32 substate_150;       /* 0x150: substate passed to AnimPose_Update_0058 */
    s32 health_154;         /* 0x154: mounted target remaining health */
} ActorMountedTarget;

STATIC_ASSERT(offsetof(ActorMountedTarget, substate_150) == 0x150U,
              "ActorMountedTarget substate_150 mismatch");
STATIC_ASSERT(offsetof(ActorMountedTarget, health_154) == 0x154U,
              "ActorMountedTarget health_154 mismatch");

/* Player actor state structure accessed by weapon fire, loadout init, spawn, damage, and render. */
typedef struct ActorStateEntity {
    u32 reserved_00;                                      /* TODO: identify word at 0x000 */
    Vec3f pos;                                            /* 0x004: world position */
    void *sector_10;                                      /* 0x010: current level sector pointer */
    const ActorMetaDesc *meta_14;                         /* 0x014: actor metadata descriptor */
    Vec3f vel_18;                                         /* 0x018: world velocity vector */
    u8 reserved_24[0x38U];                                /* TODO: identify fields 0x024-0x05B */
    f32 yaw_5c;                                           /* 0x05C: facing yaw angle */
    u8 reserved_60[0x80U];                                /* TODO: identify fields 0x060-0x0DF */
    u32 flags_e0;                                         /* 0x0E0: actor status bitmask */
    f32 anim_timer_e4;                                    /* 0x0E4: fire animation timer */
    u8 reserved_e8[0x68U];                                /* TODO: identify fields 0x0E8-0x14F */
    u32 flags_150;                                        /* 0x150: combat/render flags */
    s32 sub_health_154;                                   /* 0x154: mirrored health field */
    u8 reserved_158[0x158U];                              /* TODO: identify fields 0x158-0x2AF */
    u32 weapon_model_sub_2b0;                             /* 0x2B0: first-person weapon sub-object */
    Vec3f weapon_view_pos_2b4;                            /* 0x2B4: weapon sub-object world position */
    void *weapon_view_sector_2c0;                         /* 0x2C0: weapon sub-object sector pointer */
    u8 reserved_2c4[0x48U];                               /* TODO: identify fields 0x2C4-0x30B */
    f32 weapon_view_yaw_30c;                              /* 0x30C: weapon sub-object yaw angle */
    u8 reserved_310[0xF4U];                               /* TODO: identify fields 0x310-0x403 */
    s32 alt_health_404;                                   /* 0x404: secondary mirrored health field */
    u8 reserved_408[0x24U];                               /* TODO: identify fields 0x408-0x42B */
    s32 weapon_model_42c;                                 /* 0x42C: active MP weapon model handle */
    u8 reserved_430[0xE8U];                               /* TODO: identify fields 0x430-0x517 */
    s32 weapon_param_518;                                 /* 0x518: active MP weapon auxiliary param */
    u8 reserved_51c[0x48U];                               /* TODO: identify fields 0x51C-0x563 */
    u8 energy_564;                                        /* 0x564: energy pool for weapons 14-15 */
    u8 slot_565;                                          /* 0x565: mission carryover byte */
    u8 reserved_566[0x02U];                               /* TODO: identify bytes 0x566-0x567 */
    s32 lives_568;                                        /* 0x568: co-op lives/respawn counter */
    s32 port_index_56c;                                   /* 0x56C: controller port index */
    ActorStateProfileDesc *profile_570;                   /* 0x570: player profile descriptor */
    ActorCameraState *camera_574;                         /* 0x574: associated camera state */
    s32 character_id_578;                                 /* 0x578: character selection (0 or 1) */
    s32 health_57c;                                       /* 0x57C: fixed-point 8.8 player health */
    u8 reserved_580[0x06U];                               /* TODO: identify bytes 0x580-0x585 */
    u8 slot_586;                                          /* 0x586: mission carryover byte */
    u8 slot_587;                                          /* 0x587: mission carryover byte */
    u8 reserved_588[0x08U];                               /* TODO: identify bytes 0x588-0x58F */
    s16 ammo_counts_590[ACTOR_STATE_AMMO_SLOT_COUNT];     /* 0x590: ammo counts per slot */
    u8 weapon_owned_5ae[ACTOR_STATE_WEAPON_OWNED_COUNT];  /* 0x5AE: owned weapon flags */
    u8 reserved_5bf;                                      /* TODO: identify byte at 0x5BF */
    s16 weapon_id_5c0;                                    /* 0x5C0: equipped weapon index */
    s16 slot_5c2;                                         /* 0x5C2: default secondary slot A */
    s16 slot_5c4;                                         /* 0x5C4: default secondary slot B */
    s16 slot_5c6;                                         /* 0x5C6: default secondary slot C */
    u32 checkpoint_mask_5c8;                              /* 0x5C8: visited spawn/checkpoint bitmask */
    u8 reserved_5cc[0x44U];                               /* TODO: identify fields 0x5CC-0x60F */
    s16 state_id_610;                                     /* 0x610: active actor state ID */
    u8 reserved_612[0x1EU];                               /* TODO: identify fields 0x612-0x62F */
    f32 damage_boost_timer_630;                           /* 0x630: quad-damage boost timer */
    u8 reserved_634[0x24U];                               /* TODO: identify fields 0x634-0x657 */
    ActorControllerState *controller_658;                 /* 0x658: input/rumble controller state */
    u8 reserved_65c[0x70U];                               /* TODO: identify fields 0x65C-0x6CB */
    s32 slot_6cc;                                         /* 0x6CC: posture/environment mode */
    u8 reserved_6d0[0x4CU];                               /* TODO: identify fields 0x6D0-0x71B */
    s16 prev_weapon_id_71c;                               /* 0x71C: secondary/initial weapon index */
    u8 reserved_71e[0x16U];                               /* TODO: identify fields 0x71E-0x733 */
    s32 reticle_state_734;                                /* 0x734: auto-aim lock state (2=locked) */
    u8 reserved_738[0x08U];                               /* TODO: identify fields 0x738-0x73F */
    void *lock_target_740;                                /* 0x740: locked auto-aim target */
    u8 reserved_744[0x44U];                               /* TODO: identify fields 0x744-0x787 */
    Quat4f aim_quat_788;                                  /* 0x788: weapon aim quaternion */
    s32 flag_carrier_798;                                 /* 0x798: non-zero while carrying CTF flag */
    s32 slot_79c;                                         /* 0x79C: scope/zoom state slot */
    u8 reserved_7a0[0x24U];                               /* TODO: identify fields 0x7A0-0x7C3 */
    ActorMountedTarget *target_7c4;                       /* 0x7C4: mounted vehicle/turret target */
    s32 target_type_7c8;                                  /* 0x7C8: mounted target subtype */
    u8 reserved_7cc[0x24U];                               /* TODO: identify fields 0x7CC-0x7EF */
    s32 team_id_7f0;                                      /* 0x7F0: multiplayer team index */
    u8 reserved_7f4[0x08U];                               /* TODO: identify fields 0x7F4-0x7FB */
    s32 anim_state_7fc;                                   /* 0x7FC: upper-body weapon anim state */
    u8 reserved_800[0x490U];                              /* TODO: identify fields 0x800-0xC8F */
    s32 slot_c90;                                         /* 0xC90: cleared on MP death */
    u8 reserved_c94[0x7CU];                               /* TODO: identify fields 0xC94-0xD0F */
    struct ActorStateEntity *next_d10;                    /* 0xD10: intrusive player list next link */
} ActorStateEntity;

STATIC_ASSERT(offsetof(ActorStateEntity, pos) == 0x004U, "ActorStateEntity pos mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, sector_10) == 0x010U, "ActorStateEntity sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateEntity, meta_14) == 0x014U, "ActorStateEntity meta_14 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, vel_18) == 0x018U, "ActorStateEntity vel_18 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, yaw_5c) == 0x05CU, "ActorStateEntity yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flags_e0) == 0x0E0U, "ActorStateEntity flags_e0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, anim_timer_e4) == 0x0E4U, "ActorStateEntity anim_timer_e4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flags_150) == 0x150U, "ActorStateEntity flags_150 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, sub_health_154) == 0x154U, "ActorStateEntity sub_health_154 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_model_sub_2b0) == 0x2B0U,
              "ActorStateEntity weapon_model_sub_2b0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_view_pos_2b4) == 0x2B4U,
              "ActorStateEntity weapon_view_pos_2b4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_view_sector_2c0) == 0x2C0U,
              "ActorStateEntity weapon_view_sector_2c0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_view_yaw_30c) == 0x30CU,
              "ActorStateEntity weapon_view_yaw_30c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, alt_health_404) == 0x404U, "ActorStateEntity alt_health_404 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_model_42c) == 0x42CU,
              "ActorStateEntity weapon_model_42c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_param_518) == 0x518U,
              "ActorStateEntity weapon_param_518 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, energy_564) == 0x564U, "ActorStateEntity energy_564 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, lives_568) == 0x568U, "ActorStateEntity lives_568 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, profile_570) == 0x570U, "ActorStateEntity profile_570 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, camera_574) == 0x574U, "ActorStateEntity camera_574 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, character_id_578) == 0x578U,
              "ActorStateEntity character_id_578 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, health_57c) == 0x57CU, "ActorStateEntity health_57c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, ammo_counts_590) == 0x590U, "ActorStateEntity ammo_counts_590 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_owned_5ae) == 0x5AEU,
              "ActorStateEntity weapon_owned_5ae mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_id_5c0) == 0x5C0U, "ActorStateEntity weapon_id_5c0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, checkpoint_mask_5c8) == 0x5C8U,
              "ActorStateEntity checkpoint_mask_5c8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, state_id_610) == 0x610U, "ActorStateEntity state_id_610 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, damage_boost_timer_630) == 0x630U,
              "ActorStateEntity damage_boost_timer_630 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, controller_658) == 0x658U, "ActorStateEntity controller_658 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_6cc) == 0x6CCU, "ActorStateEntity slot_6cc mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, prev_weapon_id_71c) == 0x71CU,
              "ActorStateEntity prev_weapon_id_71c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, reticle_state_734) == 0x734U,
              "ActorStateEntity reticle_state_734 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, lock_target_740) == 0x740U,
              "ActorStateEntity lock_target_740 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, aim_quat_788) == 0x788U, "ActorStateEntity aim_quat_788 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flag_carrier_798) == 0x798U,
              "ActorStateEntity flag_carrier_798 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, target_7c4) == 0x7C4U, "ActorStateEntity target_7c4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, target_type_7c8) == 0x7C8U, "ActorStateEntity target_type_7c8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, team_id_7f0) == 0x7F0U, "ActorStateEntity team_id_7f0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, anim_state_7fc) == 0x7FCU, "ActorStateEntity anim_state_7fc mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_c90) == 0xC90U, "ActorStateEntity slot_c90 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, next_d10) == 0xD10U, "ActorStateEntity next_d10 mismatch");
#endif

/* Generic world scene actor evaluated as damage source or auto-aim target candidate. */
typedef struct ActorSceneTarget {
    u32 reserved_00;              /* TODO: identify word at 0x000 */
    Vec3f pos;                    /* 0x004: world position */
    u32 reserved_10;              /* TODO: identify word at 0x010 */
    const ActorMetaDesc *meta_14; /* 0x014: category metadata descriptor */
    u8 reserved_18[0xACU];        /* TODO: identify fields 0x018-0x0C3 */
    u16 model_id_c4;              /* 0x0C4: actor model/archetype ID */
    u8 reserved_c6[0x8EU];        /* TODO: identify fields 0x0C6-0x153 */
    s32 health_154;               /* 0x154: target current health */
    u8 reserved_158[0x2CU];       /* TODO: identify fields 0x158-0x183 */
    s8 ai_state_184;              /* 0x184: AI/behavior state code */
    u8 reserved_185[0x37U];       /* TODO: identify fields 0x185-0x1BB */
    ActorStateEntity *actor_1bc;  /* 0x1BC: owning player actor for kind == 11 */
    u8 reserved_1c0[0xD0U];       /* TODO: identify fields 0x1C0-0x28F */
    s8 sub_states_290[3];         /* 0x290: indexed enemy sub-state bytes */
    s8 sub_idx_293;               /* 0x293: active index into sub_states_290 */
} ActorSceneTarget;

STATIC_ASSERT(offsetof(ActorSceneTarget, pos) == 0x004U, "ActorSceneTarget pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSceneTarget, meta_14) == 0x014U, "ActorSceneTarget meta_14 mismatch");
STATIC_ASSERT(offsetof(ActorSceneTarget, model_id_c4) == 0x0C4U, "ActorSceneTarget model_id_c4 mismatch");
STATIC_ASSERT(offsetof(ActorSceneTarget, health_154) == 0x154U, "ActorSceneTarget health_154 mismatch");
STATIC_ASSERT(offsetof(ActorSceneTarget, ai_state_184) == 0x184U, "ActorSceneTarget ai_state_184 mismatch");
STATIC_ASSERT(offsetof(ActorSceneTarget, actor_1bc) == 0x1BCU, "ActorSceneTarget actor_1bc mismatch");
STATIC_ASSERT(offsetof(ActorSceneTarget, sub_states_290) == 0x290U,
              "ActorSceneTarget sub_states_290 mismatch");
STATIC_ASSERT(offsetof(ActorSceneTarget, sub_idx_293) == 0x293U, "ActorSceneTarget sub_idx_293 mismatch");
#endif

#endif /* ACTOR_ACTOR_STATE_PART02_H */
