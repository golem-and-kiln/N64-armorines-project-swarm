#ifndef PLAYER_LOADOUT_SNAPSHOT_HUD_PROJ_H
#define PLAYER_LOADOUT_SNAPSHOT_HUD_PROJ_H

#include "common.h"
#include "types/swarm_structs.h"

#define PLAYER_MOVE_HALF_HEIGHT_SCALE    0.5f
#define PLAYER_MOVE_UNIT_ONE_F64         1.0
#define PLAYER_MOVE_MAX_VEL_SQ           400000000.0f

#define PLAYER_MOVE_WORLD_MODE_32        0x20U
#define PLAYER_MOVE_HEALTH_FULL          0x6400

#define PLAYER_MOVE_AMMO_SLOT_COUNT      0x0F
#define PLAYER_MOVE_WEAPON_SLOT_COUNT    0x11
#define PLAYER_MOVE_EXTRA_SLOT_COUNT     3

#define PLAYER_MOVE_STATE_3              3
#define PLAYER_MOVE_STATE_0E             0x0E
#define PLAYER_MOVE_ACTION_MIN           0x7DF
#define PLAYER_MOVE_ACTION_MAX           0x7E4

#define PLAYER_MOVE_RESOURCE_FLAG_CLAMP  0x4000U
#define PLAYER_MOVE_FREEZE_MODE_1        1U

#define PLAYER_MOVE_SCREEN_MIN           (-64.0f)
#define PLAYER_MOVE_SCREEN_MARGIN        0x40
#define PLAYER_MOVE_SCREEN_BIAS          1.0f
#define PLAYER_MOVE_SPRITE_ZERO_X        0x2BE
#define PLAYER_MOVE_SPRITE_ZERO_Y        0x2BF

#define PLAYER_MOVE_LIGHT_HEIGHT_WEIGHT  0.5
#define PLAYER_MOVE_LIGHT_INTENSITY_ONE  1.0f
#define PLAYER_MOVE_TWO_PI_F32           6.283185958862305f

/* Generic 32-bit scalar slot overlaid on global integer tables. */
typedef struct PlayerMoveS32Slot {
    s32 value;
} PlayerMoveS32Slot;

/* World mode header overlaid on gWorldState_0094. */
typedef struct PlayerMoveWorldState94 {
    u32 active_mask; /* 0x00: mode mask checked against 0x20 */
} PlayerMoveWorldState94;

/* Global frame timing header overlaid on kCameraTable_0008. */
typedef struct PlayerMoveFrameTiming {
    u32 pad_00;  /* 0x00: unreferenced padding */
    f32 frame_step; /* 0x04: per-frame delta time */
} PlayerMoveFrameTiming;

STATIC_ASSERT(offsetof(PlayerMoveFrameTiming, frame_step) == 0x04U,
              "PlayerMoveFrameTiming frame_step mismatch");

/* Linked entity node traversed by PlayerMove_Update_0053. */
typedef struct PlayerMoveListEntity {
    u32 pad_00;                        /* 0x00: unreferenced padding */
    Vec3f pos;                            /* 0x04: world position */
    u8 pad_10[0x564U];               /* 0x10: unreferenced padding */
    s32 active_574;                       /* 0x574: non-zero includes entity in distance sum */
    u8 pad_578[0x798U];              /* 0x578: unreferenced padding */
    struct PlayerMoveListEntity *next_d10; /* 0xD10: next entity in linked list */
} PlayerMoveListEntity;

STATIC_ASSERT(offsetof(PlayerMoveListEntity, pos) == 0x004U, "PlayerMoveListEntity pos mismatch");
STATIC_ASSERT(offsetof(PlayerMoveListEntity, active_574) == 0x574U,
              "PlayerMoveListEntity active_574 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveListEntity, next_d10) == 0xD10U,
              "PlayerMoveListEntity next_d10 mismatch");

/* Handle structure passed to SwarmAnimHandle_QueryResource in PlayerMove_Update_0056. */
typedef struct PlayerMoveAnimHandle {
    u32 pad_00; /* 0x00: unreferenced padding */
    Vec3f pos;     /* 0x04: vector whose Y component is clamped */
} PlayerMoveAnimHandle;

STATIC_ASSERT(offsetof(PlayerMoveAnimHandle, pos) == 0x04U, "PlayerMoveAnimHandle pos mismatch");

/* Resource descriptor returned by SwarmAnimHandle_QueryResource. */
typedef struct PlayerMoveResourceInfo {
    u8 pad_00[0x44U]; /* 0x00: unreferenced padding */
    u32 flags_44;          /* 0x44: bit 0x4000 enables velocity/height clamp */
} PlayerMoveResourceInfo;

STATIC_ASSERT(offsetof(PlayerMoveResourceInfo, flags_44) == 0x44U,
              "PlayerMoveResourceInfo flags_44 mismatch");

/* Camera viewport and near frustum plane fields used by HUD sprite projection. */
typedef struct PlayerMoveCamera {
    u8 pad_00[0x28CU];  /* 0x00: unreferenced padding */
    f32 viewport_w;          /* 0x28C: viewport width for frozen/split scaling */
    f32 viewport_h;          /* 0x290: viewport height for frozen/split scaling */
    f32 viewport_x;          /* 0x294: viewport X origin */
    f32 viewport_y;          /* 0x298: viewport Y origin */
    u8 pad_29c[0x94U];  /* 0x29C: unreferenced padding */
    Vec4f frustum_plane_330; /* 0x330: plane equation tested before screen projection */
} PlayerMoveCamera;

STATIC_ASSERT(offsetof(PlayerMoveCamera, viewport_w) == 0x28CU, "PlayerMoveCamera viewport_w mismatch");
STATIC_ASSERT(offsetof(PlayerMoveCamera, viewport_h) == 0x290U, "PlayerMoveCamera viewport_h mismatch");
STATIC_ASSERT(offsetof(PlayerMoveCamera, viewport_x) == 0x294U, "PlayerMoveCamera viewport_x mismatch");
STATIC_ASSERT(offsetof(PlayerMoveCamera, viewport_y) == 0x298U, "PlayerMoveCamera viewport_y mismatch");
STATIC_ASSERT(offsetof(PlayerMoveCamera, frustum_plane_330) == 0x330U,
              "PlayerMoveCamera frustum_plane_330 mismatch");

/* Dynamic light node fields updated by PlayerMove_Update_0060. */
typedef struct PlayerMoveLightNode {
    u8 pad_00[0x0CU]; /* 0x00: unreferenced padding */
    f32 intensity;         /* 0x0C: light intensity scalar */
    s16 pos_x;             /* 0x10: truncated world X */
    s16 pos_y;             /* 0x12: truncated world Y + half pose height */
    s16 pos_z;             /* 0x14: truncated world Z */
    s16 active;            /* 0x16: active flag (1) */
} PlayerMoveLightNode;

STATIC_ASSERT(offsetof(PlayerMoveLightNode, intensity) == 0x0CU,
              "PlayerMoveLightNode intensity mismatch");
STATIC_ASSERT(offsetof(PlayerMoveLightNode, pos_x) == 0x10U, "PlayerMoveLightNode pos_x mismatch");
STATIC_ASSERT(offsetof(PlayerMoveLightNode, pos_y) == 0x12U, "PlayerMoveLightNode pos_y mismatch");
STATIC_ASSERT(offsetof(PlayerMoveLightNode, pos_z) == 0x14U, "PlayerMoveLightNode pos_z mismatch");
STATIC_ASSERT(offsetof(PlayerMoveLightNode, active) == 0x16U, "PlayerMoveLightNode active mismatch");

/* 28-byte sortable entry swapped by PlayerMove_Get_0063 and compared by PlayerMove_Calc_0064. */
typedef struct PlayerMoveSortEntry {
    u32 pad_00[3]; /* 0x00: unreferenced padding */
    f32 sort_key_0c; /* 0x0C: float comparison key */
    u32 pad_10[3]; /* 0x10: unreferenced padding */
} PlayerMoveSortEntry;

STATIC_ASSERT(sizeof(PlayerMoveSortEntry) == 0x1CU, "PlayerMoveSortEntry size mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSortEntry, sort_key_0c) == 0x0CU,
              "PlayerMoveSortEntry sort_key_0c mismatch");

/* Player/actor instance fields accessed by loadout_snapshot_hud_proj functions. */
typedef struct PlayerMoveActor {
    u32 pad_00;                                     /* 0x00: unreferenced padding */
    Vec3f pos;                                         /* 0x004: world position */
    u8 pad_10[0x50U];                             /* 0x10: unreferenced padding */
    f32 slot_60;                                       /* 0x060: vertical offset added in Update_0049 */
    u8 pad_64[0x518U];                            /* 0x64: unreferenced padding */
    s32 health_57c;                                    /* 0x57C: active health */
    s32 max_health_580;                                /* 0x580: stored health cap (0x6400) */
    u16 stage_kills_584;                               /* 0x584: per-stage kill counter */
    u8 pad_586[0x0AU];                            /* 0x586: unreferenced padding */
    u16 ammo_counts_590[PLAYER_MOVE_AMMO_SLOT_COUNT];  /* 0x590: active ammo counts */
    u8 weapon_unlocked_5ae[PLAYER_MOVE_WEAPON_SLOT_COUNT]; /* 0x5AE: active weapon unlock flags */
    u8 pad_5bf;                                   /* 0x5BF: unreferenced padding */
    u16 weapon_slot_5c0;                               /* 0x5C0: active weapon slot index */
    u16 zone_weapons_5c2[PLAYER_MOVE_EXTRA_SLOT_COUNT]; /* 0x5C2: last valid weapon ID per movement zone */
    u32 pad_5c8;                                  /* 0x5C8: unreferenced padding */
    s32 saved_health_5cc;                              /* 0x5CC: saved health_57c */
    s32 saved_5d0;                                     /* 0x5D0: saved max_health_580 */
    u16 saved_5d4;                                     /* 0x5D4: saved stage_kills_584 */
    u16 saved_ammo_5d6[PLAYER_MOVE_AMMO_SLOT_COUNT];   /* 0x5D6: saved ammo_counts_590 */
    u8 saved_weapons_5f4[PLAYER_MOVE_WEAPON_SLOT_COUNT]; /* 0x5F4: saved weapon_unlocked_5ae */
    u8 pad_605;                                   /* 0x605: unreferenced padding */
    u16 saved_weapon_slot_606;                         /* 0x606: saved weapon_slot_5c0 */
    u16 saved_extra_slots_608[PLAYER_MOVE_EXTRA_SLOT_COUNT]; /* 0x608: saved zone_weapons_5c2 */
    u16 pad_60e;                                  /* 0x60E: unreferenced padding */
    s16 state_id_610;                                  /* 0x610: movement state ID */
    u8 pad_612[0x10AU];                           /* 0x612: unreferenced padding */
    u16 equipped_weapon_71c;                           /* 0x71C: restored target for saved_weapon_slot_606 */
    u8 pad_71e[0xD6U];                            /* 0x71E: unreferenced padding */
    s32 slot_7f4;                                      /* 0x7F4: freeze-check gate flag */
    u32 pad_7f8;                                  /* 0x7F8: unreferenced padding */
    s32 action_code_7fc;                               /* 0x7FC: action/anim code */
} PlayerMoveActor;

STATIC_ASSERT(offsetof(PlayerMoveActor, pos) == 0x004U, "PlayerMoveActor pos mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_60) == 0x060U, "PlayerMoveActor slot_60 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, health_57c) == 0x57CU, "PlayerMoveActor health_57c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, ammo_counts_590) == 0x590U,
              "PlayerMoveActor ammo_counts_590 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, weapon_unlocked_5ae) == 0x5AEU,
              "PlayerMoveActor weapon_unlocked_5ae mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, weapon_slot_5c0) == 0x5C0U,
              "PlayerMoveActor weapon_slot_5c0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, zone_weapons_5c2) == 0x5C2U,
              "PlayerMoveActor zone_weapons_5c2 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, saved_health_5cc) == 0x5CCU,
              "PlayerMoveActor saved_health_5cc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, saved_ammo_5d6) == 0x5D6U,
              "PlayerMoveActor saved_ammo_5d6 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, saved_weapons_5f4) == 0x5F4U,
              "PlayerMoveActor saved_weapons_5f4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, saved_weapon_slot_606) == 0x606U,
              "PlayerMoveActor saved_weapon_slot_606 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, saved_extra_slots_608) == 0x608U,
              "PlayerMoveActor saved_extra_slots_608 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, state_id_610) == 0x610U,
              "PlayerMoveActor state_id_610 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, equipped_weapon_71c) == 0x71CU,
              "PlayerMoveActor equipped_weapon_71c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, slot_7f4) == 0x7F4U, "PlayerMoveActor slot_7f4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, action_code_7fc) == 0x7FCU,
              "PlayerMoveActor action_code_7fc mismatch");

#endif /* PLAYER_LOADOUT_SNAPSHOT_HUD_PROJ_H */
