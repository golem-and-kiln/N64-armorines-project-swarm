#ifndef ACTOR_PLAYER_HUD_RADAR_BARS_H
#define ACTOR_PLAYER_HUD_RADAR_BARS_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_STATE_EMPTY_AMMO_TEXT_PTR_ADDR 0x004303ECU

#define ACTOR_STATE_NONE                     (-1)
#define ACTOR_STATE_RDP_SET_ENV_COLOR        0xFB000000U
#define ACTOR_STATE_RDP_ENV_CYAN_RGB         0x00FFFF00U
#define ACTOR_STATE_RDP_ENV_WHITE_RGB        0xFFFFFF00U

#define ACTOR_STATE_RADAR_BG_SPRITE          0x452
#define ACTOR_STATE_RADAR_ENEMY_SPRITE       0x454
#define ACTOR_STATE_RADAR_ALLY_SPRITE        0x455
#define ACTOR_STATE_RADAR_TARGET_SPRITE      0x456
#define ACTOR_STATE_BANNER_BG_SPRITE         0xA5
#define ACTOR_STATE_HEALTH_BAR_SPRITE        0x1F4

#define ACTOR_STATE_SCENE_KIND_ACTOR         1
#define ACTOR_STATE_SCENE_KIND_TARGET        8
#define ACTOR_STATE_RADAR_SUBTYPE_ALT        2
#define ACTOR_STATE_SCENE_ACTOR_MAX          512

#define ACTOR_STATE_POSE_MODE_SUPPRESS_BAR   0x400000
#define ACTOR_STATE_BOOT_FLAG_BLINK          0x00000002U
#define ACTOR_STATE_FREEZE_HUD_MODE          1U
#define ACTOR_STATE_PROFILE_FLAG_ACTIVE      1U

#define ACTOR_STATE_MOUNT_TYPE_A             1
#define ACTOR_STATE_MOUNT_TYPE_B             2
#define ACTOR_STATE_MOUNT_TYPE_LIMIT         3
#define ACTOR_STATE_MOUNT_MAX_HEALTH         0x64

#define ACTOR_STATE_WEAPON_MOUNT_A           0x0E
#define ACTOR_STATE_WEAPON_MOUNT_B           0x0F
#define ACTOR_STATE_WEAPON_SPECIAL           0x10
#define ACTOR_STATE_WEAPON_RANGE_UPPER       0x11
#define ACTOR_STATE_WEAPON_MOUNT_SPAN        2U

#define ACTOR_STATE_SPECIAL_AMMO_MIN         5U
#define ACTOR_STATE_SPECIAL_AMMO_ENTER       0x1EU
#define ACTOR_STATE_SWIM_STATE_MIN           0x0AU
#define ACTOR_STATE_SWIM_STATE_SPAN          2U
#define ACTOR_STATE_FLAG_ACTIVE_MOUNT        0x00008000U

#define ACTOR_STATE_ZONE_LAND                0
#define ACTOR_STATE_ZONE_WATER               1
#define ACTOR_STATE_ZONE_MOUNT               2
#define ACTOR_STATE_ZONE_FLAG_LAND           0x00000001U
#define ACTOR_STATE_ZONE_FLAG_WATER          0x00000002U
#define ACTOR_STATE_ZONE_SLOTS               3

#define ACTOR_STATE_CAM_MODE_ORBIT           6
#define ACTOR_STATE_INPUT_ORBIT_RIGHT        0x00000100U
#define ACTOR_STATE_INPUT_ORBIT_LEFT         0x00000200U
#define ACTOR_STATE_INPUT_ORBIT_OUT          0x00000400U
#define ACTOR_STATE_INPUT_ORBIT_IN           0x00000800U
#define ACTOR_STATE_INPUT_SPECIAL            0x00000800U

#define ACTOR_STATE_RADAR_CENTER_X           29.0f
#define ACTOR_STATE_RADAR_CENTER_Y           26.0f
#define ACTOR_STATE_RADAR_BLIP_SCALE         0.009999999776482582f
#define ACTOR_STATE_RADAR_RANGE_SQ           8000000.0f

#define ACTOR_STATE_BANNER_FADE_STEP         0.10000000149011612f
#define ACTOR_STATE_UNIT_SCALE_F             1.0f
#define ACTOR_STATE_HALF_F                   0.5f
#define ACTOR_STATE_BANNER_Y_OFFSET          10.0f
#define ACTOR_STATE_FREEZE_ICON_PAD_X        0x1C
#define ACTOR_STATE_FREEZE_ICON_PAD_Y        0x14
#define ACTOR_STATE_AMMO_FREEZE_SHIFT_X      16.0f
#define ACTOR_STATE_AMMO_NUM_OFFSET_X        85.0f
#define ACTOR_STATE_AMMO_NUM_OFFSET_Y        6.0f
#define ACTOR_STATE_HEALTH_NUM_OFFSET_X      5.0f
#define ACTOR_STATE_HEALTH_NUM_OFFSET_Y      6.0f
#define ACTOR_STATE_SCORE_OFFSET_X           40.0f
#define ACTOR_STATE_SCORE_OFFSET_Y           25.0f
#define ACTOR_STATE_PROMPT_INV_480           0.0020833334419876337f
#define ACTOR_STATE_PROMPT_INV_360           0.0027777778450399637f
#define ACTOR_STATE_PROMPT_Y_STEP            10.0f

#define ACTOR_STATE_CAM_MIN_HEIGHT           10.239999771118164f
#define ACTOR_STATE_CAM_SLOT_60_VAL          3.0f
#define ACTOR_STATE_ORBIT_ANGLE_STEP         0.06981317698955536f
#define ACTOR_STATE_ORBIT_RADIUS_STEP_D      4.095999908447266
#define ACTOR_STATE_ORBIT_CAM_Y_OFFSET       81.91999816894531f

/* N64 RDP 64-bit display list command packet appended to gBootState_0044. */
typedef struct ActorStateRdpCommand {
    u32 w0;
    u32 w1;
} ActorStateRdpCommand;

STATIC_ASSERT(sizeof(ActorStateRdpCommand) == 0x08U, "ActorStateRdpCommand size mismatch");

/* Overlay string pointer slot read at ACTOR_STATE_EMPTY_AMMO_TEXT_PTR_ADDR. */
typedef struct ActorStateTextPtrSlot {
    s32 text_addr;
} ActorStateTextPtrSlot;

/* World gate flag overlaid at gWorldState_0098. */
typedef struct ActorStateWorldGate {
    s32 active_00; /* 0x00: selects alternate HUD slide tables when non-zero */
} ActorStateWorldGate;

/* Global boot flags overlaid at kBootTable_0028. */
typedef struct ActorStateBootFlags {
    u32 flags_00; /* 0x00: bit 1 gates flashing empty-ammo prompt */
} ActorStateBootFlags;

/* Orbit camera state overlaid at gActorFloat_0039. */
typedef struct ActorStateOrbitCam {
    f32 angle_00;  /* 0x00: orbit yaw offset in radians */
    f32 radius_04; /* 0x04: orbit radius from actor */
} ActorStateOrbitCam;

STATIC_ASSERT(offsetof(ActorStateOrbitCam, radius_04) == 0x04U, "ActorStateOrbitCam radius_04 mismatch");

/* Ammo descriptor referenced by ActorStateItemDesc::ammo_desc. */
typedef struct ActorStateAmmoDesc {
    s16 ammo_type; /* 0x00: ammo slot index (-1 if none) */
} ActorStateAmmoDesc;

/* Weapon/item metadata descriptor stored in kRenderTable_0017. */
typedef struct ActorStateItemDesc {
    u8 pad_00[6];                   /* 0x00: unreferenced padding */
    u16 icon_id_06;                      /* 0x06: weapon HUD icon sprite ID */
    u8 pad_08[0x0CU];               /* 0x08: unreferenced padding */
    u32 zone_flags_14;                   /* 0x14: allowed zone bitmask (bit 0 land, bit 1 water) */
    u8 pad_18[8];                   /* 0x18: unreferenced padding */
    const ActorStateAmmoDesc *ammo_desc; /* 0x20: optional ammo type descriptor */
} ActorStateItemDesc;

STATIC_ASSERT(offsetof(ActorStateItemDesc, icon_id_06) == 0x06U, "ActorStateItemDesc icon_id_06 mismatch");
STATIC_ASSERT(offsetof(ActorStateItemDesc, zone_flags_14) == 0x14U,
              "ActorStateItemDesc zone_flags_14 mismatch");
STATIC_ASSERT(offsetof(ActorStateItemDesc, ammo_desc) == 0x20U, "ActorStateItemDesc ammo_desc mismatch");

/* Static actor descriptor referenced by ActorStateEntity::desc_14 and ActorStateSceneActor::desc_14. */
typedef struct ActorStateActorDesc {
    s32 kind_00;           /* 0x00: actor category (1 = actor, 8 = radar target) */
    u8 pad_04[0x14U]; /* 0x04: unreferenced padding */
    s32 max_health_18;     /* 0x18: maximum health divisor for HUD bar */
} ActorStateActorDesc;

STATIC_ASSERT(offsetof(ActorStateActorDesc, kind_00) == 0x00U, "ActorStateActorDesc kind_00 mismatch");
STATIC_ASSERT(offsetof(ActorStateActorDesc, max_health_18) == 0x18U,
              "ActorStateActorDesc max_health_18 mismatch");

/* Scene actor / mount target referenced by gSceneRegistry and ActorStateEntity::target_7c4. */
typedef struct ActorStateSceneActor {
    u32 pad_00;                    /* 0x00: unreferenced padding */
    Vec3f pos;                          /* 0x004: world position */
    u32 pad_10;                    /* 0x10: unreferenced padding */
    const ActorStateActorDesc *desc_14; /* 0x014: static actor descriptor */
    u8 pad_18[0x13CU];             /* 0x18: unreferenced padding */
    s32 health_154;                     /* 0x154: fixed-point health / active value */
    u8 pad_158[0x138U];            /* 0x158: unreferenced padding */
    s8 radar_kind_290[3];               /* 0x290: radar blip classification table */
    s8 radar_kind_idx_293;              /* 0x293: index into radar_kind_290 */
} ActorStateSceneActor;

STATIC_ASSERT(offsetof(ActorStateSceneActor, pos) == 0x004U, "ActorStateSceneActor pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateSceneActor, desc_14) == 0x014U, "ActorStateSceneActor desc_14 mismatch");
STATIC_ASSERT(offsetof(ActorStateSceneActor, health_154) == 0x154U,
              "ActorStateSceneActor health_154 mismatch");
STATIC_ASSERT(offsetof(ActorStateSceneActor, radar_kind_290) == 0x290U,
              "ActorStateSceneActor radar_kind_290 mismatch");
STATIC_ASSERT(offsetof(ActorStateSceneActor, radar_kind_idx_293) == 0x293U,
              "ActorStateSceneActor radar_kind_idx_293 mismatch");
#endif

/* Active scene actor registry view overlaid at gSceneRegistry. */
typedef struct ActorStateSceneRegistry {
    u8 pad_00[0xECU];                               /* 0x00: unreferenced padding */
    ActorStateSceneActor *actors_ec[ACTOR_STATE_SCENE_ACTOR_MAX]; /* 0x0EC: active actor pointer list */
} ActorStateSceneRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateSceneRegistry, actors_ec) == 0xECU,
              "ActorStateSceneRegistry actors_ec mismatch");
#endif

/* Static player profile descriptor referenced by ActorStateEntity::desc_570. */
typedef struct ActorStateProfileDesc {
    u8 pad_00[8];     /* 0x00: unreferenced padding */
    u16 score_08;          /* 0x08: HUD counter drawn in freeze/multiplayer mode */
    u8 pad_0a[0x36U]; /* 0x0A: unreferenced padding */
    u8 special_role_40;      /* 0x40: triggers ActorSlot_Update_0089 when equal to 1 */
} ActorStateProfileDesc;

STATIC_ASSERT(offsetof(ActorStateProfileDesc, score_08) == 0x08U,
              "ActorStateProfileDesc score_08 mismatch");
STATIC_ASSERT(offsetof(ActorStateProfileDesc, special_role_40) == 0x40U,
              "ActorStateProfileDesc special_role_40 mismatch");

/* Viewport and HUD layout context passed to ActorState_Update_0027 and ActorState_Update_0028. */
typedef struct ActorStateViewport {
    u8 pad_00[0x24U];        /* 0x000: unreferenced padding */
    s32 slot_24;             /* 0x024: zero enables ActorState_Update_0001 */
    u8 pad_28[0x264U];  /* 0x28: unreferenced padding */
    f32 width_28c;           /* 0x28C: viewport width in pixels */
    f32 height_290;          /* 0x290: viewport height in pixels */
    f32 origin_x_294;        /* 0x294: viewport left X origin */
    f32 origin_y_298;        /* 0x298: viewport top Y origin */
    u8 pad_29c[0x2B8U]; /* 0x29C: unreferenced padding */
    u8 mission_state_554[4]; /* 0x554: mission script status block */
} ActorStateViewport;

STATIC_ASSERT(offsetof(ActorStateViewport, slot_24) == 0x024U, "ActorStateViewport slot_24 mismatch");
STATIC_ASSERT(offsetof(ActorStateViewport, width_28c) == 0x28CU, "ActorStateViewport width_28c mismatch");
STATIC_ASSERT(offsetof(ActorStateViewport, height_290) == 0x290U,
              "ActorStateViewport height_290 mismatch");
STATIC_ASSERT(offsetof(ActorStateViewport, origin_x_294) == 0x294U,
              "ActorStateViewport origin_x_294 mismatch");
STATIC_ASSERT(offsetof(ActorStateViewport, origin_y_298) == 0x298U,
              "ActorStateViewport origin_y_298 mismatch");
STATIC_ASSERT(offsetof(ActorStateViewport, mission_state_554) == 0x554U,
              "ActorStateViewport mission_state_554 mismatch");

/* Secondary actor pose state passed to ActorState_Update_0029. */
typedef struct ActorStatePose {
    u32 pad_00;       /* 0x00: unreferenced padding */
    Vec3f pos;             /* 0x04: world position */
    void *sector_10;       /* 0x10: current sector pointer */
    u8 pad_14[0x38U]; /* 0x14: unreferenced padding */
    s32 orient_quat_x_4c;  /* 0x4C: orientation quaternion X word passed to Camera_Update_0013 */
    s32 orient_quat_y_50;  /* 0x50: orientation quaternion Y word passed to Camera_Update_0013 */
    s32 orient_quat_z_54;  /* 0x54: orientation quaternion Z word passed to Camera_Update_0013 */
    s32 orient_quat_w_58;  /* 0x58: orientation quaternion W word passed to Camera_Update_0013 */
    f32 yaw_5c;            /* 0x5C: facing yaw angle in radians */
} ActorStatePose;

STATIC_ASSERT(offsetof(ActorStatePose, pos) == 0x04U, "ActorStatePose pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStatePose, sector_10) == 0x10U, "ActorStatePose sector_10 mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, orient_quat_x_4c) == 0x4CU, "ActorStatePose orient_quat_x_4c mismatch");
STATIC_ASSERT(offsetof(ActorStatePose, yaw_5c) == 0x5CU, "ActorStatePose yaw_5c mismatch");
#endif

/* Animated 0x3C-byte HUD panel element updated by AudioMix_Calc_0035 and Ai_Update_0015. */
typedef struct ActorStateHudElem {
    s32 active_00;         /* 0x00: non-zero when HUD element is enabled */
    u32 pad_04;       /* 0x04: unreferenced padding */
    s32 state_08;          /* 0x08: non-zero when visible/active */
    u32 pad_0c;       /* 0x0C: unreferenced padding */
    f32 offset_x;          /* 0x10: normalized X screen offset */
    f32 offset_y;          /* 0x14: normalized Y screen offset */
    u8 pad_18[0x20U]; /* 0x18: unreferenced padding */
    s32 value_38;          /* 0x38: cached numeric display value */
} ActorStateHudElem;

STATIC_ASSERT(sizeof(ActorStateHudElem) == 0x3CU, "ActorStateHudElem size mismatch");
STATIC_ASSERT(offsetof(ActorStateHudElem, state_08) == 0x08U, "ActorStateHudElem state_08 mismatch");
STATIC_ASSERT(offsetof(ActorStateHudElem, offset_x) == 0x10U, "ActorStateHudElem offset_x mismatch");
STATIC_ASSERT(offsetof(ActorStateHudElem, offset_y) == 0x14U, "ActorStateHudElem offset_y mismatch");
STATIC_ASSERT(offsetof(ActorStateHudElem, value_38) == 0x38U, "ActorStateHudElem value_38 mismatch");

/* Primary player actor state accessed by ActorState_Update_0027..0030. */
typedef struct ActorStateEntity {
    u32 pad_00;                                      /* 0x000: unreferenced padding */
    Vec3f pos;                                       /* 0x004: world position */
    u32 pad_10;                                 /* 0x10: unreferenced padding */
    const ActorStateActorDesc *desc_14;              /* 0x014: static actor descriptor */
    u8 pad_18[0x44U];                           /* 0x18: unreferenced padding */
    f32 yaw_5c;                                      /* 0x05C: facing yaw angle in radians */
    u8 pad_60[0x250U];                          /* 0x60: unreferenced padding */
    u8 mesh_mirror_2b0[0x150U];                      /* 0x2B0: primary weapon/mesh mirror block */
    u8 slot_400[0x160U];                             /* 0x400: secondary state block passed to PlayerMove_Update_0090 */
    s32 saved_weapon_560;                            /* 0x560: weapon saved before activating special weapon */
    u8 special_ammo_564;                             /* 0x564: special weapon energy/ammo gauge */
    u8 pad_565[3];                              /* 0x565: unreferenced padding */
    s32 cam_mode_568;                                /* 0x568: camera mode (6 = orbit debug/view) */
    u32 pad_56c;                                /* 0x56C: unreferenced padding */
    const ActorStateProfileDesc *desc_570;           /* 0x570: player profile descriptor */
    void *camera_574;                                /* 0x574: associated camera context */
    u32 pad_578;                                /* 0x578: unreferenced padding */
    s32 health_57c;                                  /* 0x57C: fixed-point player health */
    u8 pad_580[0x3EU];                          /* 0x580: unreferenced padding */
    s8 slot_5be;                                     /* 0x5BE: non-zero enables special weapon hold */
    u8 pad_5bf;                                 /* 0x5BF: unreferenced padding */
    s16 weapon_id_5c0;                               /* 0x5C0: currently active weapon ID */
    s16 zone_weapons_5c2[ACTOR_STATE_ZONE_SLOTS];    /* 0x5C2: last valid weapon ID per movement zone */
    u8 pad_5c8[0x48U];                          /* 0x5C8: unreferenced padding */
    u16 state_id_610;                                /* 0x610: actor movement state ID */
    u8 pad_612[0x12U];                          /* 0x612: unreferenced padding */
    u32 flags_624;                                   /* 0x624: actor status flags (0x8000 = mounted) */
    u8 pad_628[0x44U];                          /* 0x628: unreferenced padding */
    u32 input_bits_66c;                              /* 0x66C: controller button bitmask */
    u8 pad_670[0x48U];                          /* 0x670: unreferenced padding */
    f32 cam_pitch_offset_6b8;                        /* 0x6B8: camera pitch offset subtracted from pitch angle */
    u8 pad_6bc[0x0CU];                          /* 0x6BC: unreferenced padding */
    f32 stance_height_6c8;                           /* 0x6C8: interpolated crouch/prone offset subtracted from eye height */
    u32 pad_6cc;                                /* 0x6CC: unreferenced padding */
    f32 pitch_angle_6d0;                             /* 0x6D0: smoothed camera pitch angle base */
    f32 tilt_angle_6d4;                              /* 0x6D4: smoothed camera yaw/tilt base */
    f32 lean_angle_6d8;                              /* 0x6D8: smoothed camera roll/lean base */
    f32 view_rot_x_6dc;                              /* 0x6DC: camera pitch delta offset */
    f32 view_rot_y_6e0;                              /* 0x6E0: camera yaw/tilt delta offset */
    f32 view_rot_z_6e4;                              /* 0x6E4: camera roll/lean delta offset */
    f32 slot_6e8;                                    /* 0x6E8: camera world X offset */
    f32 slot_6ec;                                    /* 0x6EC: camera base eye height */
    f32 slot_6f0;                                    /* 0x6F0: camera world Z offset */
    u8 pad_6f4[0x28U];                          /* 0x6F4: unreferenced padding */
    s16 equipped_slot_71c;                           /* 0x71C: pending/selected weapon slot ID */
    u8 pad_71e[0x0EU];                          /* 0x71E: unreferenced padding */
    f32 slot_72c;                                    /* 0x72C: camera eye height delta */
    u8 pad_730[0x74U];                          /* 0x730: unreferenced padding */
    f32 slot_7a4;                                    /* 0x7A4: camera underwater/bob timer parameter */
    u8 pad_7a8[0x1CU];                          /* 0x7A8: unreferenced padding */
    const ActorStateSceneActor *target_7c4;          /* 0x7C4: mounted target actor */
    s32 target_type_7c8;                             /* 0x7C8: mounted target subtype (1 or 2) */
    u8 pad_7cc[0x3CU];                          /* 0x7CC: unreferenced padding */
    u8 slot_808[0x28CU];                             /* 0x808: crosshair/overlay state block */
    ActorStateHudElem hud_elem_a94;                  /* 0xA94: ammo HUD panel */
    ActorStateHudElem hud_elem_ad0;                  /* 0xAD0: health HUD panel */
    ActorStateHudElem hud_elem_b0c;                  /* 0xB0C: radar HUD panel */
    u8 pad_b48[0xB4U];                          /* 0xB48: unreferenced padding */
    ActorStateHudElem hud_elem_bfc;                  /* 0xBFC: auxiliary HUD panel A */
    ActorStateHudElem hud_elem_c38;                  /* 0xC38: auxiliary HUD panel B */
    s32 banner_timer_c74;                            /* 0xC74: weapon switch banner hold timer */
    f32 banner_alpha_c78;                            /* 0xC78: weapon switch banner scale/fade [0..1] */
    u8 pad_c7c[0x18U];                          /* 0xC7C: unreferenced padding */
    s32 weapon_zone_prev_c94;                        /* 0xC94: previous movement zone (0=land, 1=water, 2=mount) */
    s32 weapon_zone_cur_c98;                         /* 0xC98: current movement zone (0=land, 1=water, 2=mount) */
} ActorStateEntity;

STATIC_ASSERT(offsetof(ActorStateEntity, pos) == 0x004U, "ActorStateEntity pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateEntity, desc_14) == 0x014U, "ActorStateEntity desc_14 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, yaw_5c) == 0x05CU, "ActorStateEntity yaw_5c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, mesh_mirror_2b0) == 0x2B0U,
              "ActorStateEntity mesh_mirror_2b0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_400) == 0x400U, "ActorStateEntity slot_400 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, saved_weapon_560) == 0x560U,
              "ActorStateEntity saved_weapon_560 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, special_ammo_564) == 0x564U,
              "ActorStateEntity special_ammo_564 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, cam_mode_568) == 0x568U,
              "ActorStateEntity cam_mode_568 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, desc_570) == 0x570U, "ActorStateEntity desc_570 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, camera_574) == 0x574U, "ActorStateEntity camera_574 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, health_57c) == 0x57CU, "ActorStateEntity health_57c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_5be) == 0x5BEU, "ActorStateEntity slot_5be mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_id_5c0) == 0x5C0U,
              "ActorStateEntity weapon_id_5c0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, zone_weapons_5c2) == 0x5C2U,
              "ActorStateEntity zone_weapons_5c2 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, state_id_610) == 0x610U,
              "ActorStateEntity state_id_610 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flags_624) == 0x624U, "ActorStateEntity flags_624 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, input_bits_66c) == 0x66CU,
              "ActorStateEntity input_bits_66c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, cam_pitch_offset_6b8) == 0x6B8U, "ActorStateEntity cam_pitch_offset_6b8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, stance_height_6c8) == 0x6C8U, "ActorStateEntity stance_height_6c8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, pitch_angle_6d0) == 0x6D0U, "ActorStateEntity pitch_angle_6d0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_6f0) == 0x6F0U, "ActorStateEntity slot_6f0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, equipped_slot_71c) == 0x71CU,
              "ActorStateEntity equipped_slot_71c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_72c) == 0x72CU, "ActorStateEntity slot_72c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_7a4) == 0x7A4U, "ActorStateEntity slot_7a4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, target_7c4) == 0x7C4U, "ActorStateEntity target_7c4 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, target_type_7c8) == 0x7C8U,
              "ActorStateEntity target_type_7c8 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_808) == 0x808U, "ActorStateEntity slot_808 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, hud_elem_a94) == 0xA94U,
              "ActorStateEntity hud_elem_a94 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, hud_elem_ad0) == 0xAD0U,
              "ActorStateEntity hud_elem_ad0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, hud_elem_b0c) == 0xB0CU,
              "ActorStateEntity hud_elem_b0c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, hud_elem_bfc) == 0xBFCU,
              "ActorStateEntity hud_elem_bfc mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, hud_elem_c38) == 0xC38U,
              "ActorStateEntity hud_elem_c38 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, banner_timer_c74) == 0xC74U,
              "ActorStateEntity banner_timer_c74 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, banner_alpha_c78) == 0xC78U,
              "ActorStateEntity banner_alpha_c78 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_zone_prev_c94) == 0xC94U,
              "ActorStateEntity weapon_zone_prev_c94 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_zone_cur_c98) == 0xC98U,
              "ActorStateEntity weapon_zone_cur_c98 mismatch");
#endif

#endif /* ACTOR_PLAYER_HUD_RADAR_BARS_H */
