#ifndef ACTOR_WEAPON_PREVIEW_KILLFEED_H
#define ACTOR_WEAPON_PREVIEW_KILLFEED_H

#include "common.h"
#include "types/swarm_structs.h"

/* Overlay text-table pointer slots used for multiplayer killfeed messages. */
#define ACTOR_STATE_TEXT_SPECIAL_KILL_ADDR   0x00430268U
#define ACTOR_STATE_TEXT_VICTIM_ALT_ADDR     0x0043027CU
#define ACTOR_STATE_TEXT_ATTACKER_ALT_ADDR   0x00430280U
#define ACTOR_STATE_TEXT_VICTIM_STD_ADDR     0x00430284U
#define ACTOR_STATE_TEXT_ATTACKER_STD_ADDR   0x00430288U
#define ACTOR_STATE_TEXT_SUICIDE_ADDR        0x0043028CU

/* N64 RDP othermode commands emitted around 3D weapon preview rendering. */
#define ACTOR_STATE_RDP_SET_OTHERMODE_H_A    0xE3001801U
#define ACTOR_STATE_RDP_SET_OTHERMODE_H_B    0xE3000C00U
#define ACTOR_STATE_RDP_SET_OTHERMODE_H_C    0xE3001201U
#define ACTOR_STATE_RDP_MODE_VAL_A           0x000000C0U
#define ACTOR_STATE_RDP_MODE_VAL_B           0x00080000U
#define ACTOR_STATE_RDP_MODE_VAL_C           0x00002000U

#define ACTOR_STATE_PREVIEW_ALPHA_OVERRIDE   0x20U
#define ACTOR_STATE_SPLIT_MODE_DOUBLE_X      2
#define ACTOR_STATE_PREVIEW_STATE_HIDDEN     0
#define ACTOR_STATE_PREVIEW_STATE_OPEN       1
#define ACTOR_STATE_PREVIEW_STATE_CLOSE      3
#define ACTOR_STATE_HUD_EVT_SCOPE_TOGGLE     0x12F

#define ACTOR_STATE_ZOOM_FLAG_MANUAL         0x00000001U
#define ACTOR_STATE_ZOOM_FLAG_ADJUSTING      0x00000002U
#define ACTOR_STATE_ZOOM_FLAG_GROUP          0x00000004U
#define ACTOR_STATE_INPUT_ZOOM_OUT           0x00000004U
#define ACTOR_STATE_INPUT_ZOOM_IN            0x00000008U
#define ACTOR_STATE_INPUT_ZOOM_MOD           0x00000010U
#define ACTOR_STATE_INPUT_SCOPE_TOGGLE       0x00000100U
#define ACTOR_STATE_INPUT_GROUP_TOGGLE       0x00000200U

#define ACTOR_STATE_FREEZE_MODE_MP           1U
#define ACTOR_STATE_FREEZE_MODE_COOP         2U
#define ACTOR_STATE_WORLD_FLAG_SECTOR_CHECK  0x00000001U
#define ACTOR_STATE_MP_FLAG_TEAM_MODE        0x01U
#define ACTOR_STATE_MP_FLAG_FRIENDLY_FIRE    0x02U
#define ACTOR_STATE_SCORE_MODE_SUPPRESS      3U
#define ACTOR_STATE_DOUBLE_DAMAGE_MODE       0x20
#define ACTOR_STATE_OBJ_KIND_PLAYER          1U
#define ACTOR_STATE_OBJ_KIND_PROJECTILE      2U
#define ACTOR_STATE_OBJ_FLAG_PLAYER_MASK     0x00300000U
#define ACTOR_STATE_HIT_INFO_MASK            0x03U

#define ACTOR_STATE_TINT_MODE_OFF            0
#define ACTOR_STATE_TINT_MODE_CLOAK          1
#define ACTOR_STATE_TINT_MODE_MP_COLOR       3
#define ACTOR_STATE_CLOAK_MIN_ALPHA          15
#define ACTOR_STATE_MESH_SUBPASS_MIN_LOD     10
#define ACTOR_STATE_MSG_RING_COUNT           4
#define ACTOR_STATE_MSG_SLOT_LEN             0x19U
#define ACTOR_STATE_MSG_NAME_OFFSET_VICTIM   10
#define ACTOR_STATE_MSG_NAME_OFFSET_ATTACKER 11
#define ACTOR_STATE_INIT_STATE_ID            2
#define ACTOR_STATE_NONE                     (-1)

/* Floating-point constants for preview aspect, scope zoom, cloak fade, and MP tinting. */
#define ACTOR_STATE_UNIT_F                   1.0f
#define ACTOR_STATE_HALF_F                   0.5f
#define ACTOR_STATE_DOUBLE_X_SCALE_F         2.0f
#define ACTOR_STATE_ZOOM_DEFAULT_F           0.4000000059604645f
#define ACTOR_STATE_ZOOM_STEP_D              0.025
#define ACTOR_STATE_ZOOM_MAX_D               0.7
#define ACTOR_STATE_ZOOM_MAX_F               0.699999988079071f
#define ACTOR_STATE_ZOOM_MIN_D               0.2
#define ACTOR_STATE_ZOOM_MIN_F               0.20000000298023224f
#define ACTOR_STATE_ZOOM_EPSILON_F           0.009999999776482582f
#define ACTOR_STATE_KILLFEED_DURATION_F      1.5f
#define ACTOR_STATE_SELF_DAMAGE_SCALE_F      0.25f
#define ACTOR_STATE_CLOAK_FADE_WINDOW_F      7.0f
#define ACTOR_STATE_CLOAK_ALPHA_RANGE_F      240.0f
#define ACTOR_STATE_CLOAK_ALPHA_BASE_F       15.0f
#define ACTOR_STATE_CLOAK_END_START_F        443.0f
#define ACTOR_STATE_CLOAK_DURATION_F         450.0f
#define ACTOR_STATE_TINT_ALPHA_MP_F          70.0f
#define ACTOR_STATE_TINT_SCALE_FULL_F        255.0f
#define ACTOR_STATE_COLOR_255_F              255.0f
#define ACTOR_STATE_COLOR_192_F              192.0f
#define ACTOR_STATE_COLOR_128_F              128.0f
#define ACTOR_STATE_COLOR_64_F               64.0f

/* N64 RDP 64-bit display list command packet appended to gBootState_0044. */
typedef struct ActorStateRdpCommand {
    u32 w0;
    u32 w1;
} ActorStateRdpCommand;

STATIC_ASSERT(sizeof(ActorStateRdpCommand) == 0x08U, "ActorStateRdpCommand size mismatch");

/* Opaque byte view used to convert 32-bit addresses/tokens to void* without plain pointer casts. */
typedef struct ActorStateOpaqueView {
    u8 pad_00; /* 0x00: unreferenced padding */
} ActorStateOpaqueView;

/* Overlay string pointer slot holding a 32-bit N64 pointer to localized text. */
typedef struct ActorStateTextPtrSlot {
    u32 text_addr;
} ActorStateTextPtrSlot;

/* Single 32-bit signed scalar view for global/table slots. */
typedef struct ActorStateIntSlot {
    s32 value;
} ActorStateIntSlot;

/* Single 32-bit unsigned scalar view for global/table slots. */
typedef struct ActorStateUintSlot {
    u32 value;
} ActorStateUintSlot;

/* Stride-0x218 controller/port state entry in gActorState_0074. */
typedef struct ActorStateControllerSlot {
    u8 pad_00[0x218U]; /* 0x00: unreferenced padding */
} ActorStateControllerSlot;

STATIC_ASSERT(sizeof(ActorStateControllerSlot) == 0x218U, "ActorStateControllerSlot size mismatch");

/* Global tint/fog render mode state overlaid at kBootTable_0018. */
typedef struct ActorStateTintConfig {
    s32 mode_00;    /* 0x00: 0=off, 1=cloak alpha, 3=multiplayer team/player tint */
    f32 color_r_04; /* 0x04: tint red channel (0..255) */
    f32 color_g_08; /* 0x08: tint green channel (0..255) */
    f32 color_b_0c; /* 0x0C: tint blue channel (0..255) */
} ActorStateTintConfig;

STATIC_ASSERT(offsetof(ActorStateTintConfig, color_r_04) == 0x04U, "ActorStateTintConfig color_r_04 mismatch");
STATIC_ASSERT(offsetof(ActorStateTintConfig, color_g_08) == 0x08U, "ActorStateTintConfig color_g_08 mismatch");
STATIC_ASSERT(offsetof(ActorStateTintConfig, color_b_0c) == 0x0CU, "ActorStateTintConfig color_b_0c mismatch");

/* Global fade/tint intensity pair overlaid at kBootTable_0020. */
typedef struct ActorStateFadeConfig {
    f32 alpha_00; /* 0x00: alpha or tint blend intensity */
    f32 scale_04; /* 0x04: secondary tint scale factor */
} ActorStateFadeConfig;

STATIC_ASSERT(offsetof(ActorStateFadeConfig, scale_04) == 0x04U, "ActorStateFadeConfig scale_04 mismatch");

/* 64-byte N64 fixed-point Mtx buffer slot. */
typedef struct ActorStateFixedMtx {
    u8 bytes[0x40U];
} ActorStateFixedMtx;

STATIC_ASSERT(sizeof(ActorStateFixedMtx) == 0x40U, "ActorStateFixedMtx size mismatch");

/* 24-byte per-frame animation/render packet slot. */
typedef struct ActorStateAnimPacket {
    u8 bytes[0x18U];
} ActorStateAnimPacket;

STATIC_ASSERT(sizeof(ActorStateAnimPacket) == 0x18U, "ActorStateAnimPacket size mismatch");

/* 3D HUD weapon/scope preview state embedded at ActorStateEntity::preview_808. */
typedef struct ActorStateWeaponPreview {
    u32 pad_00;                 /* 0x00: unreferenced padding */
    s32 item_model_id_04;            /* 0x04: active weapon preview model ID */
    s32 model_handle_08;             /* 0x08: loaded 3D model render handle */
    u32 pad_0c;                 /* 0x0C: unreferenced padding */
    ActorStateFixedMtx fixed_mtx_10[2]; /* 0x10: double-buffered N64 fixed-point matrices */
    Vec3f scale_90;                  /* 0x90: preview model scale vector */
    f32 pitch_9c;                    /* 0x9C: preview pitch rotation */
    f32 yaw_a0;                      /* 0xA0: preview yaw rotation */
    u32 pad_a4;                 /* 0xA4: unreferenced padding */
    Vec3f offset_a8;                 /* 0xA8: preview translation offset */
    s32 state_b4;                    /* 0xB4: 0=hidden, 1=opening, 3=closing (actor offset 0x8BC) */
} ActorStateWeaponPreview;

STATIC_ASSERT(sizeof(ActorStateWeaponPreview) == 0xB8U, "ActorStateWeaponPreview size mismatch");
STATIC_ASSERT(offsetof(ActorStateWeaponPreview, item_model_id_04) == 0x04U,
              "ActorStateWeaponPreview item_model_id_04 mismatch");
STATIC_ASSERT(offsetof(ActorStateWeaponPreview, model_handle_08) == 0x08U,
              "ActorStateWeaponPreview model_handle_08 mismatch");
STATIC_ASSERT(offsetof(ActorStateWeaponPreview, fixed_mtx_10) == 0x10U,
              "ActorStateWeaponPreview fixed_mtx_10 mismatch");
STATIC_ASSERT(offsetof(ActorStateWeaponPreview, scale_90) == 0x90U,
              "ActorStateWeaponPreview scale_90 mismatch");
STATIC_ASSERT(offsetof(ActorStateWeaponPreview, pitch_9c) == 0x9CU,
              "ActorStateWeaponPreview pitch_9c mismatch");
STATIC_ASSERT(offsetof(ActorStateWeaponPreview, yaw_a0) == 0xA0U,
              "ActorStateWeaponPreview yaw_a0 mismatch");
STATIC_ASSERT(offsetof(ActorStateWeaponPreview, offset_a8) == 0xA8U,
              "ActorStateWeaponPreview offset_a8 mismatch");
STATIC_ASSERT(offsetof(ActorStateWeaponPreview, state_b4) == 0xB4U,
              "ActorStateWeaponPreview state_b4 mismatch");

/* Split-screen viewport rectangle passed to ActorState_Update_0001. */
typedef struct ActorStateViewport {
    u8 pad_00[0x28CU];      /* 0x000: unreferenced padding */
    f32 width_28c;          /* 0x28C: viewport width in pixels */
    f32 height_290;         /* 0x290: viewport height in pixels */
    f32 origin_x_294;       /* 0x294: viewport left X in pixels */
    f32 origin_y_298;       /* 0x298: viewport top Y in pixels */
} ActorStateViewport;

STATIC_ASSERT(offsetof(ActorStateViewport, width_28c) == 0x28CU, "ActorStateViewport width_28c mismatch");
STATIC_ASSERT(offsetof(ActorStateViewport, height_290) == 0x290U, "ActorStateViewport height_290 mismatch");
STATIC_ASSERT(offsetof(ActorStateViewport, origin_x_294) == 0x294U, "ActorStateViewport origin_x_294 mismatch");
STATIC_ASSERT(offsetof(ActorStateViewport, origin_y_298) == 0x298U, "ActorStateViewport origin_y_298 mismatch");

/* Ammo/action descriptor referenced by ActorStateItemDesc::ammo_desc_20. */
typedef struct ActorStateAmmoDesc {
    u8 pad_00[0x04U]; /* 0x00: unreferenced padding */
    s16 action_id_04;      /* 0x04: matching animation/action ID for default weapons */
} ActorStateAmmoDesc;

STATIC_ASSERT(offsetof(ActorStateAmmoDesc, action_id_04) == 0x04U, "ActorStateAmmoDesc action_id_04 mismatch");

/* Static weapon descriptor stored in kRenderTable_0017. */
typedef struct ActorStateItemDesc {
    u8 pad_00[0x08U];                /* 0x00: unreferenced padding */
    s16 preview_model_08;                 /* 0x08: scope/preview model ID (> 0 enables scope) */
    u8 pad_0a[0x16U];                /* 0x0A: unreferenced padding */
    const ActorStateAmmoDesc *ammo_desc_20; /* 0x20: optional ammo/action descriptor */
} ActorStateItemDesc;

STATIC_ASSERT(offsetof(ActorStateItemDesc, preview_model_08) == 0x08U,
              "ActorStateItemDesc preview_model_08 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateItemDesc, ammo_desc_20) == 0x20U,
              "ActorStateItemDesc ammo_desc_20 mismatch");
#endif

/* Weapon hit metadata referenced by ActorStateDamageEvent::hit_info_10. */
typedef struct ActorStateWeaponHitInfo {
    u8 pad_00[0x65U]; /* 0x00: unreferenced padding */
    u8 flags_65;           /* 0x65: low 2 bits equal 1 for special killfeed text */
} ActorStateWeaponHitInfo;

STATIC_ASSERT(offsetof(ActorStateWeaponHitInfo, flags_65) == 0x65U,
              "ActorStateWeaponHitInfo flags_65 mismatch");

/* Player profile and multiplayer scoreboard record referenced by ActorStateEntity::profile_570. */
typedef struct ActorStateProfileDesc {
    u16 suicides_00;                 /* 0x00: self-kill count */
    u16 deaths_02;                   /* 0x02: deaths caused by other players */
    u16 kills_04;                    /* 0x04: standard player kills */
    u16 alt_kills_06;                /* 0x06: kills against players with special_role_40 == 1 */
    u16 score_08;                    /* 0x08: net multiplayer score */
    u8 pad_0a[0x10U];           /* 0x0A: unreferenced padding */
    u16 killed_by_counts_1a[4];      /* 0x1A: deaths broken down by killer slot */
    u16 kills_against_counts_22[4];  /* 0x22: kills broken down by victim slot */
    u8 pad_2a[0x0BU];           /* 0x2A: unreferenced padding */
    char name_35[9];                 /* 0x35: player display name string */
    u8 death_recorded_3e;            /* 0x3E: non-zero once current death has been scored */
    u8 pad_3f;                  /* 0x3F: unreferenced padding */
    u8 special_role_40;              /* 0x40: special player status/role flag */
} ActorStateProfileDesc;

STATIC_ASSERT(offsetof(ActorStateProfileDesc, suicides_00) == 0x00U,
              "ActorStateProfileDesc suicides_00 mismatch");
STATIC_ASSERT(offsetof(ActorStateProfileDesc, deaths_02) == 0x02U,
              "ActorStateProfileDesc deaths_02 mismatch");
STATIC_ASSERT(offsetof(ActorStateProfileDesc, kills_04) == 0x04U,
              "ActorStateProfileDesc kills_04 mismatch");
STATIC_ASSERT(offsetof(ActorStateProfileDesc, alt_kills_06) == 0x06U,
              "ActorStateProfileDesc alt_kills_06 mismatch");
STATIC_ASSERT(offsetof(ActorStateProfileDesc, score_08) == 0x08U,
              "ActorStateProfileDesc score_08 mismatch");
STATIC_ASSERT(offsetof(ActorStateProfileDesc, killed_by_counts_1a) == 0x1AU,
              "ActorStateProfileDesc killed_by_counts_1a mismatch");
STATIC_ASSERT(offsetof(ActorStateProfileDesc, kills_against_counts_22) == 0x22U,
              "ActorStateProfileDesc kills_against_counts_22 mismatch");
STATIC_ASSERT(offsetof(ActorStateProfileDesc, name_35) == 0x35U,
              "ActorStateProfileDesc name_35 mismatch");
STATIC_ASSERT(offsetof(ActorStateProfileDesc, death_recorded_3e) == 0x3EU,
              "ActorStateProfileDesc death_recorded_3e mismatch");
STATIC_ASSERT(offsetof(ActorStateProfileDesc, special_role_40) == 0x40U,
              "ActorStateProfileDesc special_role_40 mismatch");

/* Primary player actor state accessed by scope zoom, killfeed, damage, rendering, and reset. */
typedef struct ActorStateEntity {
    u32 pad_00;                                                     /* 0x000: unreferenced padding */
    Vec3f pos;                                                      /* 0x004: world position */
    u8 pad_10[0x55CU];                                         /* 0x10: unreferenced padding */
    s32 port_index_56c;                                             /* 0x56C: index into gActorState_0074 */
    ActorStateProfileDesc *profile_570;                             /* 0x570: player profile and score record */
    void *camera_574;                                               /* 0x574: associated camera/view context */
    u32 pad_578;                                               /* 0x578: unreferenced padding */
    s32 health_57c;                                                 /* 0x57C: fixed-point player health */
    u8 pad_580[0x40U];                                         /* 0x580: unreferenced padding */
    s16 weapon_id_5c0;                                              /* 0x5C0: equipped weapon table index */
    u8 pad_5c2[0x56U];                                         /* 0x5C2: unreferenced padding */
    s32 state_timer_618;                                            /* 0x618: elapsed state timer zeroed on actor init */
    u8 pad_61c[0x0CU];                                         /* 0x61C: unreferenced padding */
    s32 init_word_628;                                              /* 0x628: status word zeroed on actor init */
    f32 slot_62c;                                                   /* 0x62C: velocity delta scale */
    u32 pad_630;                                               /* 0x630: unreferenced padding */
    f32 cloak_timer_634;                                            /* 0x634: active cloak/stealth timer */
    u8 pad_638[0x10U];                                         /* 0x638: unreferenced padding */
    u8 event_state_648[0x24U];                                      /* 0x648: input/event block reset by WorldEvt_Step_0055 */
    u32 input_held_66c;                                             /* 0x66C: currently held input mask */
    u32 input_pressed_670;                                          /* 0x670: newly pressed input mask */
    u8 pad_674[0x0CU];                                         /* 0x674: unreferenced padding */
    f32 move_speed_x_680;                                           /* 0x680: forward movement speed */
    f32 move_speed_z_684;                                           /* 0x684: strafe movement speed */
    f32 horiz_speed_688;                                            /* 0x688: horizontal speed zeroed on actor init */
    f32 prev_vel_y_68c;                                             /* 0x68C: previous vertical velocity zeroed on actor init */
    s32 slot_690;                                                   /* 0x690: reset to 1 on actor init */
    f32 boost_fwd_694;                                              /* 0x694: forward impulse speed zeroed on actor init */
    f32 boost_strafe_698;                                           /* 0x698: strafe impulse speed zeroed on actor init */
    f32 impulse_cooldown_69c;                                       /* 0x69C: impulse cooldown timer zeroed on actor init */
    u32 pad_6a0;                                               /* 0x6A0: unreferenced padding */
    s32 jump_cooldown_6a4;                                          /* 0x6A4: jump cooldown timer zeroed on actor init */
    Vec3f saved_pos_6a8;                                            /* 0x6A8: snapshot of actor world position */
    f32 mount_angle_6b4;                                            /* 0x6B4: mount angle/cooldown float zeroed on actor init */
    f32 cam_pitch_offset_6b8;                                       /* 0x6B8: camera pitch offset zeroed on actor init */
    f32 cam_offset_6bc;                                             /* 0x6BC: camera offset zeroed on actor init */
    f32 cam_offset_6c0;                                             /* 0x6C0: camera offset zeroed on actor init */
    f32 cam_offset_6c4;                                             /* 0x6C4: camera offset zeroed on actor init */
    f32 eye_height_offset_6c8;                                      /* 0x6C8: vertical eye/crouch offset */
    f32 stance_offset_6cc;                                          /* 0x6CC: stance offset zeroed as float on actor init */
    f32 pitch_angle_6d0;                                            /* 0x6D0: smoothed camera pitch angle zeroed on actor init */
    f32 tilt_angle_6d4;                                             /* 0x6D4: smoothed camera tilt angle zeroed on actor init */
    f32 lean_angle_6d8;                                             /* 0x6D8: smoothed roll/lean angle zeroed on actor init */
    f32 view_rot_x_6dc;                                             /* 0x6DC: view offset rotation X zeroed on actor init */
    f32 view_rot_y_6e0;                                             /* 0x6E0: view offset rotation Y zeroed on actor init */
    f32 view_rot_z_6e4;                                             /* 0x6E4: view offset rotation Z zeroed on actor init */
    f32 eye_offset_x_6e8;                                           /* 0x6E8: camera eye X offset zeroed on actor init */
    f32 slot_6ec;                                                   /* 0x6EC: height scalar initialized via ActorSlot_Calc_0064 */
    f32 eye_offset_z_6f0;                                           /* 0x6F0: camera eye Z offset zeroed on actor init */
    Vec3f slot_vec_6f4;                                             /* 0x6F4: vector zeroed on state reset */
    f32 slot_700;                                                   /* 0x700: reset to 1.0f on state reset */
    s32 bob_amp_704;                                                /* 0x704: idle bob amplitude zeroed on actor init */
    s32 bob_freq_708;                                               /* 0x708: idle bob frequency zeroed on actor init */
    u8 pad_70c[0x20U];                                         /* 0x70C: unreferenced padding */
    f32 eye_height_delta_72c;                                       /* 0x72C: smoothed eye height delta zeroed on actor init */
    f32 slot_730;                                                   /* 0x730: reset to 1.0f on state reset */
    s32 reticle_state_734;                                          /* 0x734: auto-aim reticle state */
    f32 lock_timer_738;                                             /* 0x738: auto-aim lock timer */
    s32 reticle_lock_param_73c;                                     /* 0x73C: reticle lock parameter zeroed on actor init */
    void *lock_target_740;                                          /* 0x740: locked target actor */
    s32 reticle_icon_744;                                           /* 0x744: primary reticle sprite ID (-1 = none) */
    Vec3f reticle_pos_748;                                          /* 0x748: primary reticle position */
    Vec3f reticle_vel_754;                                          /* 0x754: primary reticle spring velocity */
    void *pending_target_760;                                       /* 0x760: pending lock-switch target */
    s32 aux_reticle_icon_764;                                       /* 0x764: secondary reticle sprite ID (-1 = none) */
    u32 pad_768;                                               /* 0x768: unreferenced padding */
    s32 reticle_screen_mode_76c;                                    /* 0x76C: 2D screen reticle mode flag */
    Vec3f aux_reticle_pos_770;                                      /* 0x770: secondary reticle position */
    Vec3f aux_reticle_vel_77c;                                      /* 0x77C: secondary reticle velocity */
    Quat4f aim_quat_788;                                            /* 0x788: aim orientation quaternion */
    s32 flag_carrier_798;                                           /* 0x798: non-zero selects alternate MP team tint */
    s32 slot_79c;                                                   /* 0x79C: gates group scope toggle on input 0x200 */
    u32 zoom_flags_7a0;                                             /* 0x7A0: bit 0=manual zoom, bit 1=adjusting, bit 2=group */
    f32 zoom_current_7a4;                                           /* 0x7A4: smoothed current zoom value */
    f32 zoom_target_7a8;                                            /* 0x7A8: target zoom value */
    u8 pad_7ac[0x18U];                                         /* 0x7AC: unreferenced padding */
    void *target_7c4;                                               /* 0x7C4: mounted/linked target pose */
    s32 target_type_7c8;                                            /* 0x7C8: mounted/linked target subtype */
    u8 pad_7cc[0x0CU];                                         /* 0x7CC: unreferenced padding */
    Vec3f slot_vec_7d8;                                             /* 0x7D8: vector zeroed on state reset */
    u32 pad_7e4;                                               /* 0x7E4: unreferenced padding */
    s32 exit_alert_use_pos_7e8;                                     /* 0x7E8: alert/surface flag zeroed on actor init */
    u32 pad_7ec;                                               /* 0x7EC: unreferenced padding */
    s32 team_id_7f0;                                                /* 0x7F0: multiplayer team index */
    u8 pad_7f4[0x14U];                                         /* 0x7F4: unreferenced padding */
    ActorStateWeaponPreview preview_808;                            /* 0x808: embedded 3D scope/weapon preview state */
    u8 pad_8c0[0x3C0U];                                        /* 0x8C0: unreferenced padding */
    s32 slot_c80;                                                   /* 0xC80: aiming suppression flag */
    u8 pad_c84[0x20U];                                         /* 0xC84: unreferenced padding */
    s32 msg_ring_idx_ca4;                                           /* 0xCA4: next killfeed message ring slot (0..3) */
    char msg_ring_ca8[ACTOR_STATE_MSG_RING_COUNT][ACTOR_STATE_MSG_SLOT_LEN]; /* 0xCA8: 4x25-byte killfeed buffers */
    u8 pad_d0c[0x04U];                                         /* 0xD0C: unreferenced padding */
    struct ActorStateEntity *next_d10;                              /* 0xD10: intrusive next pointer in player list */
} ActorStateEntity;

STATIC_ASSERT(offsetof(ActorStateEntity, pos) == 0x004U, "ActorStateEntity pos mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, port_index_56c) == 0x56CU, "ActorStateEntity port_index_56c mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateEntity, profile_570) == 0x570U, "ActorStateEntity profile_570 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, camera_574) == 0x574U, "ActorStateEntity camera_574 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, health_57c) == 0x57CU, "ActorStateEntity health_57c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_id_5c0) == 0x5C0U, "ActorStateEntity weapon_id_5c0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, cloak_timer_634) == 0x634U, "ActorStateEntity cloak_timer_634 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, event_state_648) == 0x648U, "ActorStateEntity event_state_648 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, input_held_66c) == 0x66CU, "ActorStateEntity input_held_66c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, input_pressed_670) == 0x670U, "ActorStateEntity input_pressed_670 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, saved_pos_6a8) == 0x6A8U, "ActorStateEntity saved_pos_6a8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_6ec) == 0x6ECU, "ActorStateEntity slot_6ec mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, reticle_state_734) == 0x734U, "ActorStateEntity reticle_state_734 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, aim_quat_788) == 0x788U, "ActorStateEntity aim_quat_788 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flag_carrier_798) == 0x798U, "ActorStateEntity flag_carrier_798 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, zoom_flags_7a0) == 0x7A0U, "ActorStateEntity zoom_flags_7a0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, zoom_current_7a4) == 0x7A4U, "ActorStateEntity zoom_current_7a4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, zoom_target_7a8) == 0x7A8U, "ActorStateEntity zoom_target_7a8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, team_id_7f0) == 0x7F0U, "ActorStateEntity team_id_7f0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, preview_808) == 0x808U, "ActorStateEntity preview_808 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_c80) == 0xC80U, "ActorStateEntity slot_c80 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, msg_ring_idx_ca4) == 0xCA4U, "ActorStateEntity msg_ring_idx_ca4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, msg_ring_ca8) == 0xCA8U, "ActorStateEntity msg_ring_ca8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, next_d10) == 0xD10U, "ActorStateEntity next_d10 mismatch");
#endif

/* World scene object wrapper owning an ActorStateEntity (passed to damage/render callbacks). */
typedef struct ActorStateSceneObject {
    u8 kind_00;                                 /* 0x000: 1=player actor, 2=projectile */
    u8 pad_01[0x0FU];                      /* 0x01: unreferenced padding */
    s32 sector_10;                              /* 0x010: sector handle passed to ActorFx_Update_0056 */
    u8 pad_14[0x90U];                      /* 0x14: unreferenced padding */
    s32 slot_a4;                                /* 0x0A4: model/material param passed to CoreCtx_Update_0015 */
    u8 pad_a8[0x38U];                      /* 0xA8: unreferenced padding */
    u32 flags_e0;                               /* 0x0E0: object flags (0x300000 identifies player attacker) */
    u8 pad_e4[0x30U];                      /* 0xE4: unreferenced padding */
    struct ActorStateSceneObject *owner_114;    /* 0x114: projectile owner object or player reference */
    u8 pad_118[0x08U];                     /* 0x118: unreferenced padding */
    ActorStateAnimPacket anim_buf_120[2];       /* 0x120: double-buffered 24-byte render subpass packets */
    u8 pad_150[0x11U];                     /* 0x150: unreferenced padding */
    s8 slot_161;                                /* 0x161: signed byte forwarded to CoreCtx_Update_0015 */
    u8 pad_162[0x5AU];                     /* 0x162: unreferenced padding */
    ActorStateEntity *actor_1bc;                /* 0x1BC: associated player actor state */
} ActorStateSceneObject;

STATIC_ASSERT(offsetof(ActorStateSceneObject, sector_10) == 0x010U, "ActorStateSceneObject sector_10 mismatch");
STATIC_ASSERT(offsetof(ActorStateSceneObject, slot_a4) == 0x0A4U, "ActorStateSceneObject slot_a4 mismatch");
STATIC_ASSERT(offsetof(ActorStateSceneObject, flags_e0) == 0x0E0U, "ActorStateSceneObject flags_e0 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateSceneObject, owner_114) == 0x114U, "ActorStateSceneObject owner_114 mismatch");
STATIC_ASSERT(offsetof(ActorStateSceneObject, anim_buf_120) == 0x120U, "ActorStateSceneObject anim_buf_120 mismatch");
STATIC_ASSERT(offsetof(ActorStateSceneObject, slot_161) == 0x161U, "ActorStateSceneObject slot_161 mismatch");
STATIC_ASSERT(offsetof(ActorStateSceneObject, actor_1bc) == 0x1BCU, "ActorStateSceneObject actor_1bc mismatch");
#endif

/* Damage event descriptor passed to ActorState_Update_0003 and ActorState_Update_0004. */
typedef struct ActorStateDamageEvent {
    ActorStateSceneObject *source_00;          /* 0x00: damaging actor or projectile object */
    s32 amount_04;                             /* 0x04: damage magnitude (scaled in place) */
    u32 pad_08;                           /* 0x08: unreferenced padding */
    s32 damage_type_0c;                        /* 0x0C: damage category passed to ActorState_Update_0012 */
    const ActorStateWeaponHitInfo *hit_info_10; /* 0x10: optional weapon hit descriptor */
} ActorStateDamageEvent;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateDamageEvent, amount_04) == 0x04U, "ActorStateDamageEvent amount_04 mismatch");
STATIC_ASSERT(offsetof(ActorStateDamageEvent, damage_type_0c) == 0x0CU,
              "ActorStateDamageEvent damage_type_0c mismatch");
STATIC_ASSERT(offsetof(ActorStateDamageEvent, hit_info_10) == 0x10U,
              "ActorStateDamageEvent hit_info_10 mismatch");
#endif

/* Mesh render pass context passed to ActorState_Update_0005. */
typedef struct ActorStateRenderCtx {
    u8 pad_00[0x0CU];            /* 0x00: unreferenced padding */
    SwarmOffsetTable **table_slot_0c; /* 0x0C: pointer to active offset table handle */
    u8 pad_10[0x08U];            /* 0x10: unreferenced padding */
    s32 lod_index_18;                 /* 0x18: current LOD/pass index checked against table entry 2 */
} ActorStateRenderCtx;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateRenderCtx, table_slot_0c) == 0x0CU, "ActorStateRenderCtx table_slot_0c mismatch");
STATIC_ASSERT(offsetof(ActorStateRenderCtx, lod_index_18) == 0x18U, "ActorStateRenderCtx lod_index_18 mismatch");
#endif

#endif /* ACTOR_WEAPON_PREVIEW_KILLFEED_H */
