#ifndef PLAYER_MOVEMENT_PART04_H
#define PLAYER_MOVEMENT_PART04_H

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
    u32 header_00;  /* TODO: identify header word at 0x00 */
    f32 frame_step; /* 0x04: per-frame delta time */
} PlayerMoveFrameTiming;

STATIC_ASSERT(offsetof(PlayerMoveFrameTiming, frame_step) == 0x04U,
              "PlayerMoveFrameTiming frame_step mismatch");

/* Linked entity node traversed by PlayerMove_Update_0053. */
typedef struct PlayerMoveListEntity {
    u32 header_00;                        /* TODO: identify header word at 0x00 */
    Vec3f pos;                            /* 0x04: world position */
    u8 reserved_10[0x564U];               /* TODO: identify fields 0x010-0x573 */
    s32 active_574;                       /* 0x574: non-zero includes entity in distance sum */
    u8 reserved_578[0x798U];              /* TODO: identify fields 0x578-0xD0F */
    struct PlayerMoveListEntity *next_d10; /* 0xD10: next entity in linked list */
} PlayerMoveListEntity;

STATIC_ASSERT(offsetof(PlayerMoveListEntity, pos) == 0x004U, "PlayerMoveListEntity pos mismatch");
STATIC_ASSERT(offsetof(PlayerMoveListEntity, active_574) == 0x574U,
              "PlayerMoveListEntity active_574 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveListEntity, next_d10) == 0xD10U,
              "PlayerMoveListEntity next_d10 mismatch");

/* Handle structure passed to SwarmAnimHandle_QueryResource in PlayerMove_Update_0056. */
typedef struct PlayerMoveAnimHandle {
    u32 header_00; /* TODO: identify header word at 0x00 */
    Vec3f pos;     /* 0x04: vector whose Y component is clamped */
} PlayerMoveAnimHandle;

STATIC_ASSERT(offsetof(PlayerMoveAnimHandle, pos) == 0x04U, "PlayerMoveAnimHandle pos mismatch");

/* Resource descriptor returned by SwarmAnimHandle_QueryResource. */
typedef struct PlayerMoveResourceInfo {
    u8 reserved_00[0x44U]; /* TODO: identify fields 0x00-0x43 */
    u32 flags_44;          /* 0x44: bit 0x4000 enables velocity/height clamp */
} PlayerMoveResourceInfo;

STATIC_ASSERT(offsetof(PlayerMoveResourceInfo, flags_44) == 0x44U,
              "PlayerMoveResourceInfo flags_44 mismatch");

/* Camera viewport and near frustum plane fields used by HUD sprite projection. */
typedef struct PlayerMoveCamera {
    u8 reserved_00[0x28CU];  /* TODO: identify fields 0x000-0x28B */
    f32 viewport_w;          /* 0x28C: viewport width for frozen/split scaling */
    f32 viewport_h;          /* 0x290: viewport height for frozen/split scaling */
    f32 viewport_x;          /* 0x294: viewport X origin */
    f32 viewport_y;          /* 0x298: viewport Y origin */
    u8 reserved_29c[0x94U];  /* TODO: identify fields 0x29C-0x32F */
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
    u8 reserved_00[0x0CU]; /* TODO: identify link/descriptor fields 0x00-0x0B */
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
    u32 words_00[3]; /* TODO: identify leading payload words 0x00-0x0B */
    f32 sort_key_0c; /* 0x0C: float comparison key */
    u32 words_10[3]; /* TODO: identify trailing payload words 0x10-0x1B */
} PlayerMoveSortEntry;

STATIC_ASSERT(sizeof(PlayerMoveSortEntry) == 0x1CU, "PlayerMoveSortEntry size mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSortEntry, sort_key_0c) == 0x0CU,
              "PlayerMoveSortEntry sort_key_0c mismatch");

/* Player/actor instance fields accessed by player_movement_part04 functions. */
typedef struct PlayerMoveActor {
    u32 header_00;                                     /* TODO: identify header word at 0x000 */
    Vec3f pos;                                         /* 0x004: world position */
    u8 reserved_10[0x50U];                             /* TODO: identify fields 0x010-0x05F */
    f32 slot_60;                                       /* 0x060: vertical offset added in Update_0049 */
    u8 reserved_64[0x518U];                            /* TODO: identify fields 0x064-0x57B */
    s32 health_57c;                                    /* 0x57C: active health */
    s32 slot_580;                                      /* TODO: identify field 0x580 */
    u16 slot_584;                                      /* TODO: identify field 0x584 */
    u8 reserved_586[0x0AU];                            /* TODO: identify fields 0x586-0x58F */
    u16 ammo_counts_590[PLAYER_MOVE_AMMO_SLOT_COUNT];  /* 0x590: active ammo counts */
    u8 weapon_unlocked_5ae[PLAYER_MOVE_WEAPON_SLOT_COUNT]; /* 0x5AE: active weapon unlock flags */
    u8 reserved_5bf;                                   /* TODO: identify byte at 0x5BF */
    u16 weapon_slot_5c0;                               /* 0x5C0: active weapon slot index */
    u16 extra_slots_5c2[PLAYER_MOVE_EXTRA_SLOT_COUNT]; /* TODO: identify 3 halfwords 0x5C2-0x5C7 */
    u32 reserved_5c8;                                  /* TODO: identify word at 0x5C8 */
    s32 saved_health_5cc;                              /* 0x5CC: saved health_57c */
    s32 saved_5d0;                                     /* 0x5D0: saved slot_580 */
    u16 saved_5d4;                                     /* 0x5D4: saved slot_584 */
    u16 saved_ammo_5d6[PLAYER_MOVE_AMMO_SLOT_COUNT];   /* 0x5D6: saved ammo_counts_590 */
    u8 saved_weapons_5f4[PLAYER_MOVE_WEAPON_SLOT_COUNT]; /* 0x5F4: saved weapon_unlocked_5ae */
    u8 reserved_605;                                   /* TODO: identify byte at 0x605 */
    u16 saved_weapon_slot_606;                         /* 0x606: saved weapon_slot_5c0 */
    u16 saved_extra_slots_608[PLAYER_MOVE_EXTRA_SLOT_COUNT]; /* 0x608: saved extra_slots_5c2 */
    u16 reserved_60e;                                  /* TODO: identify halfword at 0x60E */
    s16 state_id_610;                                  /* 0x610: movement state ID */
    u8 reserved_612[0x10AU];                           /* TODO: identify fields 0x612-0x71B */
    u16 equipped_weapon_71c;                           /* 0x71C: restored target for saved_weapon_slot_606 */
    u8 reserved_71e[0xD6U];                            /* TODO: identify fields 0x71E-0x7F3 */
    s32 slot_7f4;                                      /* 0x7F4: freeze-check gate flag */
    u32 reserved_7f8;                                  /* TODO: identify word at 0x7F8 */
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
STATIC_ASSERT(offsetof(PlayerMoveActor, extra_slots_5c2) == 0x5C2U,
              "PlayerMoveActor extra_slots_5c2 mismatch");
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

#endif /* PLAYER_MOVEMENT_PART04_H */
