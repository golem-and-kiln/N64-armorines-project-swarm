#ifndef ACTOR_ACTOR_STATE_PART03_H
#define ACTOR_ACTOR_STATE_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_AIM_NONE_ICON            (-1)
#define ACTOR_AIM_NONE_WEAPON          (-1)
#define ACTOR_AIM_SPECIAL_WEAPON_578   0x578
#define ACTOR_AIM_CROSSHAIR_ICON_2C0   0x2C0
#define ACTOR_AIM_EDGE_BAR_LEFT_ICON   0x2BE
#define ACTOR_AIM_EDGE_BAR_TOP_ICON    0x2BF
#define ACTOR_AIM_HUD_FULL_ALPHA       0xFF
#define ACTOR_AIM_SCREEN_MARGIN_PX     64

#define ACTOR_AIM_STATE_OFF            0
#define ACTOR_AIM_STATE_SEARCHING      1
#define ACTOR_AIM_STATE_LOCKED         2

#define ACTOR_AIM_HALF_D               0.5
#define ACTOR_AIM_HALF_F               0.5f
#define ACTOR_AIM_UNIT_F               1.0f
#define ACTOR_AIM_MAX_TARGET_DIST_F    2560.0f
#define ACTOR_AIM_AIM_RANGE_F          1024.0f
#define ACTOR_AIM_SPRING_578_STIFF_F   0.4000000059604645f
#define ACTOR_AIM_SPRING_578_DAMP_F    0.30000001192092896f
#define ACTOR_AIM_SPRING_DEF_COEFF_F   0.6000000238418579f
#define ACTOR_AIM_AUX_SPRING_STIFF_F   0.2f
#define ACTOR_AIM_AUX_SPRING_DAMP_F    0.65f
#define ACTOR_AIM_SCREEN_LERP_D        0.6
#define ACTOR_AIM_SCREEN_CLIP_MIN_F    (-64.0f)
#define ACTOR_AIM_EDGE_BAR_OFFSET_F    3.0f
#define ACTOR_AIM_EDGE_BAR_SCALE_F     2.0f
#define ACTOR_AIM_EDGE_BAR_LEFT_PAD_F  5.0f

/* Output pointer slot receiving the chosen auto-aim target handle. */
typedef struct ActorAimTargetSlot {
    void *target;
} ActorAimTargetSlot;

/* Static weapon descriptor referenced by kRenderTable_0017[weapon_id]. */
typedef struct ActorAimWeaponDesc {
    u8 reserved_00[0x0EU];      /* TODO: identify weapon descriptor fields 0x00-0x0D */
    s16 reticle_icon_0e;        /* 0x0E: default reticle sprite ID (-1 disables reticle) */
    s16 locked_reticle_icon_10; /* 0x10: locked-on reticle sprite ID */
    u8 reserved_12[0x0AU];      /* TODO: identify weapon descriptor fields 0x12-0x1B */
    f32 auto_aim_cone_1c;       /* 0x1C: full auto-aim cone angle in radians (0 disables) */
} ActorAimWeaponDesc;

STATIC_ASSERT(offsetof(ActorAimWeaponDesc, reticle_icon_0e) == 0x0EU, "ActorAimWeaponDesc reticle_icon_0e mismatch");
STATIC_ASSERT(offsetof(ActorAimWeaponDesc, locked_reticle_icon_10) == 0x10U, "ActorAimWeaponDesc locked_reticle_icon_10 mismatch");
STATIC_ASSERT(offsetof(ActorAimWeaponDesc, auto_aim_cone_1c) == 0x1CU, "ActorAimWeaponDesc auto_aim_cone_1c mismatch");

/* Weapon descriptor pointer table overlaid onto kRenderTable_0017. */
typedef struct ActorAimWeaponTable {
    const ActorAimWeaponDesc *entries[1];
} ActorAimWeaponTable;

/* Static actor descriptor referenced by ActorAimEntity::desc_570. */
typedef struct ActorAimDesc {
    u8 reserved_00[0x30U]; /* TODO: identify actor descriptor fields 0x00-0x2F */
    u8 auto_aim_enabled_30; /* 0x30: non-zero enables auto-aim cone query */
    u8 reserved_31[0x0FU]; /* TODO: identify actor descriptor fields 0x31-0x3F */
    u8 hide_reticle_40;    /* 0x40: equals 1 when HUD reticle rendering is suppressed */
} ActorAimDesc;

STATIC_ASSERT(offsetof(ActorAimDesc, auto_aim_enabled_30) == 0x30U, "ActorAimDesc auto_aim_enabled_30 mismatch");
STATIC_ASSERT(offsetof(ActorAimDesc, hide_reticle_40) == 0x40U, "ActorAimDesc hide_reticle_40 mismatch");

/* Camera viewport and forward frustum plane accessed during reticle projection. */
typedef struct ActorAimCamera {
    u8 reserved_00[0x28CU];   /* TODO: identify camera fields 0x000-0x28B */
    f32 viewport_w_28c;       /* 0x28C: split-screen viewport width */
    f32 viewport_h_290;       /* 0x290: split-screen viewport height */
    f32 viewport_x_294;       /* 0x294: split-screen viewport left X */
    f32 viewport_y_298;       /* 0x298: split-screen viewport top Y */
    u8 reserved_29c[0x94U];   /* TODO: identify camera fields 0x29C-0x32F */
    Vec3f frustum_normal_330; /* 0x330: near/view plane normal */
    f32 frustum_dist_33c;     /* 0x33C: near/view plane distance threshold */
} ActorAimCamera;

STATIC_ASSERT(offsetof(ActorAimCamera, viewport_w_28c) == 0x28CU, "ActorAimCamera viewport_w_28c mismatch");
STATIC_ASSERT(offsetof(ActorAimCamera, viewport_h_290) == 0x290U, "ActorAimCamera viewport_h_290 mismatch");
STATIC_ASSERT(offsetof(ActorAimCamera, viewport_x_294) == 0x294U, "ActorAimCamera viewport_x_294 mismatch");
STATIC_ASSERT(offsetof(ActorAimCamera, viewport_y_298) == 0x298U, "ActorAimCamera viewport_y_298 mismatch");
STATIC_ASSERT(offsetof(ActorAimCamera, frustum_normal_330) == 0x330U, "ActorAimCamera frustum_normal_330 mismatch");
STATIC_ASSERT(offsetof(ActorAimCamera, frustum_dist_33c) == 0x33CU, "ActorAimCamera frustum_dist_33c mismatch");

/* Targetable world actor record referenced from gRenderState_0102. */
typedef struct ActorAimTarget {
    u8 reserved_00[0x30U]; /* TODO: identify target fields 0x00-0x2F */
    Vec3f aim_pos_30;      /* 0x30: world-space aim/center position */
} ActorAimTarget;

STATIC_ASSERT(offsetof(ActorAimTarget, aim_pos_30) == 0x30U, "ActorAimTarget aim_pos_30 mismatch");

/* Active targetable actor pointer table overlaid onto gRenderState_0102. */
typedef struct ActorAimTargetTable {
    ActorAimTarget *entries[1];
} ActorAimTargetTable;

/* Frame timing block overlaid onto kCameraTable_0008. */
typedef struct ActorAimFrameTiming {
    u32 reserved_00; /* TODO: identify timing word at 0x00 */
    f32 frame_dt;    /* 0x04: elapsed frame delta time */
} ActorAimFrameTiming;

STATIC_ASSERT(offsetof(ActorAimFrameTiming, frame_dt) == 0x04U, "ActorAimFrameTiming frame_dt mismatch");

/* World reticle draw gate overlaid onto gWorldState_0098. */
typedef struct ActorAimWorldGate {
    s32 suppressed_00; /* 0x00: non-zero suppresses HUD reticle rendering */
} ActorAimWorldGate;

/* Screen dimension scalar overlaid onto kAnimTable_0016 / kAnimTable_0017. */
typedef struct ActorAimScreenDim {
    s32 pixels_00; /* 0x00: framebuffer dimension in pixels */
} ActorAimScreenDim;

/* Primary player/actor state accessed by auto-aim search, reticle spring update, and reticle HUD draw. */
typedef struct ActorAimEntity {
    u32 reserved_00;                /* TODO: identify header word at 0x000 */
    Vec3f pos;                      /* 0x004: world position */
    u8 reserved_10[0x50U];          /* TODO: identify fields 0x010-0x05F */
    f32 center_y_offset_60;         /* 0x060: vertical target center offset */
    u8 reserved_64[0x50CU];         /* TODO: identify fields 0x064-0x56F */
    const ActorAimDesc *desc_570;   /* 0x570: static actor descriptor */
    ActorAimCamera *camera_574;     /* 0x574: associated camera context */
    u8 reserved_578[0x48U];         /* TODO: identify fields 0x578-0x5BF */
    s16 weapon_id_5c0;              /* 0x5C0: equipped weapon index into kRenderTable_0017 */
    u8 reserved_5c2[0x106U];        /* TODO: identify fields 0x5C2-0x6C7 */
    f32 eye_height_offset_6c8;      /* 0x6C8: vertical eye/crouch offset subtracted when unmounted */
    u8 reserved_6cc[0x1CU];         /* TODO: identify fields 0x6CC-0x6E7 */
    Vec3f aim_offset_6e8;           /* 0x6E8: unmounted aim origin offset */
    u8 reserved_6f4[0x40U];         /* TODO: identify fields 0x6F4-0x733 */
    s32 reticle_state_734;          /* 0x734: 0=off, 1=searching, 2=locked */
    f32 lock_timer_738;             /* 0x738: elapsed lock acquisition/switch timer */
    u32 reserved_73c;               /* TODO: identify field at 0x73C */
    void *lock_target_740;          /* 0x740: currently locked target actor */
    s32 reticle_icon_744;           /* 0x744: active primary reticle sprite ID */
    Vec3f reticle_pos_748;          /* 0x748: primary reticle world position (or 2D screen X/Y) */
    Vec3f reticle_vel_754;          /* 0x754: primary reticle spring velocity */
    void *pending_target_760;       /* 0x760: candidate target held during lock switch */
    s32 aux_reticle_icon_764;       /* 0x764: secondary reticle sprite ID (-1 disables) */
    f32 reticle_anim_time_768;      /* 0x768: reticle sprite animation time accumulator */
    s32 reticle_screen_mode_76c;    /* 0x76C: non-zero when reticle_pos_748 holds 2D screen coords */
    Vec3f aux_reticle_pos_770;      /* 0x770: secondary reticle world position */
    Vec3f aux_reticle_vel_77c;      /* 0x77C: secondary reticle spring velocity */
    Quat4f aim_quat_788;            /* 0x788: active aim orientation quaternion */
    u8 reserved_798[0x08U];         /* TODO: identify fields 0x798-0x79F */
    u32 flags_7a0;                  /* 0x7A0: non-zero disables auto-aim search */
    u8 reserved_7a4[0x24U];         /* TODO: identify fields 0x7A4-0x7C7 */
    s32 target_type_7c8;            /* 0x7C8: linked/mounted target subtype (0 = on foot) */
    u8 reserved_7cc[0x28U];         /* TODO: identify fields 0x7CC-0x7F3 */
    s32 split_hide_7f4;             /* 0x7F4: non-zero hides reticle in split-screen mode */
    u8 reserved_7f8[0x518U];        /* TODO: identify fields 0x7F8-0xD0F */
    struct ActorAimEntity *next_d10; /* 0xD10: intrusive next pointer in player list */
} ActorAimEntity;

/* Player linked-list head overlaid onto gAnimState_0048. */
typedef struct ActorAimPlayerListHead {
    ActorAimEntity *head;
} ActorAimPlayerListHead;

STATIC_ASSERT(offsetof(ActorAimEntity, pos) == 0x004U, "ActorAimEntity pos mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, center_y_offset_60) == 0x060U, "ActorAimEntity center_y_offset_60 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorAimEntity, desc_570) == 0x570U, "ActorAimEntity desc_570 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, camera_574) == 0x574U, "ActorAimEntity camera_574 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, weapon_id_5c0) == 0x5C0U, "ActorAimEntity weapon_id_5c0 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, eye_height_offset_6c8) == 0x6C8U, "ActorAimEntity eye_height_offset_6c8 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, aim_offset_6e8) == 0x6E8U, "ActorAimEntity aim_offset_6e8 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, reticle_state_734) == 0x734U, "ActorAimEntity reticle_state_734 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, lock_timer_738) == 0x738U, "ActorAimEntity lock_timer_738 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, lock_target_740) == 0x740U, "ActorAimEntity lock_target_740 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, reticle_icon_744) == 0x744U, "ActorAimEntity reticle_icon_744 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, reticle_pos_748) == 0x748U, "ActorAimEntity reticle_pos_748 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, reticle_vel_754) == 0x754U, "ActorAimEntity reticle_vel_754 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, pending_target_760) == 0x760U, "ActorAimEntity pending_target_760 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, aux_reticle_icon_764) == 0x764U, "ActorAimEntity aux_reticle_icon_764 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, reticle_anim_time_768) == 0x768U, "ActorAimEntity reticle_anim_time_768 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, reticle_screen_mode_76c) == 0x76CU, "ActorAimEntity reticle_screen_mode_76c mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, aux_reticle_pos_770) == 0x770U, "ActorAimEntity aux_reticle_pos_770 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, aux_reticle_vel_77c) == 0x77CU, "ActorAimEntity aux_reticle_vel_77c mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, aim_quat_788) == 0x788U, "ActorAimEntity aim_quat_788 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, flags_7a0) == 0x7A0U, "ActorAimEntity flags_7a0 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, target_type_7c8) == 0x7C8U, "ActorAimEntity target_type_7c8 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, split_hide_7f4) == 0x7F4U, "ActorAimEntity split_hide_7f4 mismatch");
STATIC_ASSERT(offsetof(ActorAimEntity, next_d10) == 0xD10U, "ActorAimEntity next_d10 mismatch");
#endif

#endif /* ACTOR_ACTOR_STATE_PART03_H */
