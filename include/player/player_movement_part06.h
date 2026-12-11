#ifndef PLAYER_MOVEMENT_PART06_H
#define PLAYER_MOVEMENT_PART06_H

#include "common.h"
#include "types/swarm_structs.h"

#define PLAYER_MOVE_ITEM_COUNT           17
#define PLAYER_MOVE_ASCII_SPACE          0x20U

#define PLAYER_MOVE_RENDER_FOG_DEPTH     128.0f
#define PLAYER_MOVE_DRY_FIRE_DELAY       0x2D
#define PLAYER_MOVE_DRY_FIRE_RETRIGGER   37.5
#define PLAYER_MOVE_RAPID_FIRE_SCALE     15.0f
#define PLAYER_MOVE_VIEW_SCALE_FACTOR    0.1f
#define PLAYER_MOVE_VIEW_OFFSET_SCALE    (-10.24f)
#define PLAYER_MOVE_TRACKED_MAX_DIST_SQ  4000000.0f
#define PLAYER_MOVE_TRACKED_INIT_TIMER   0x7D0

#define PLAYER_MOVE_SLOT_PAIR_LIMIT      2U
#define PLAYER_MOVE_SLOT_SPECIAL_MIN     0xEU
#define PLAYER_MOVE_SLOT_SPECIAL_MAX     0x10U
#define PLAYER_MOVE_SLOT_RANGE_MIN       5U
#define PLAYER_MOVE_SLOT_RANGE_MAX       0xBU

#define PLAYER_MOVE_WEAPON_ALT_LIGHT     0xE
#define PLAYER_MOVE_WEAPON_MESH_FORCE    0x10
#define PLAYER_MOVE_WEAPON_OVERLAY_TWO   2
#define PLAYER_MOVE_WEAPON_SPECIAL_CHECK 0xD
#define PLAYER_MOVE_WEAPON_RELOAD_SEVEN  7
#define PLAYER_MOVE_WEAPON_RELOAD_NINE   9

#define PLAYER_MOVE_ANIM_RELOAD_7        0x4EFC
#define PLAYER_MOVE_ANIM_RELOAD_9        0x4F06

#define PLAYER_MOVE_ACTOR_ALT_MODE_FLAG  0x00000080U
#define PLAYER_MOVE_ACTOR_FLAG_FIRE      0x00002000U
#define PLAYER_MOVE_ACTOR_FLAG_LOCKED    0x00004000U
#define PLAYER_MOVE_STATUS_FLAG_BUSY     0x00000400U

#define PLAYER_MOVE_ITEM_FLAG_NORMAL     0x00000001U
#define PLAYER_MOVE_ITEM_FLAG_ALT        0x00000002U
#define PLAYER_MOVE_ITEM_FLAG_RAPID      0x00000004U

#define PLAYER_MOVE_HUD_DRY_FIRE_ID      0x7F2
#define PLAYER_MOVE_DECAL_ANIM_ID        0x6B7
#define PLAYER_MOVE_EFFECT_FLAGS_4000    0x00004000U
#define PLAYER_MOVE_CLOCK_ITEM_LIMIT     3
#define PLAYER_MOVE_CLOCK_TIMER_SECS     0x5A
#define PLAYER_MOVE_STAGE_ID_CEB         0x0CEB
#define PLAYER_MOVE_STAGE_ID_106E        0x106E

#define PLAYER_MOVE_SCENE_MODE_KEEP      4
#define PLAYER_MOVE_TRACKED_SLOT_COUNT   4U

#define PLAYER_MOVE_EVT_SWITCH           1U
#define PLAYER_MOVE_EVT_IDLE             2U
#define PLAYER_MOVE_EVT_FIRE             4U
#define PLAYER_MOVE_EVT_ALT_ACTION       0xBU

/* Generic 32-bit unsigned word view for byte-array globals. */
typedef struct PlayerMoveWordSlot {
    u32 value; /* 0x00: unsigned 32-bit global value */
} PlayerMoveWordSlot;

STATIC_ASSERT(sizeof(PlayerMoveWordSlot) == 0x04U, "PlayerMoveWordSlot size mismatch");

/* Generic 32-bit signed word view for byte-array globals. */
typedef struct PlayerMoveS32Slot {
    s32 value; /* 0x00: signed 32-bit global value */
} PlayerMoveS32Slot;

STATIC_ASSERT(sizeof(PlayerMoveS32Slot) == 0x04U, "PlayerMoveS32Slot size mismatch");

/* Generic 32-bit float view for byte-array globals. */
typedef struct PlayerMoveFloatSlot {
    f32 value; /* 0x00: 32-bit floating-point global value */
} PlayerMoveFloatSlot;

STATIC_ASSERT(sizeof(PlayerMoveFloatSlot) == 0x04U, "PlayerMoveFloatSlot size mismatch");

/* Byte buffer view for trailing-space scan in PlayerMove_Get_0081. */
typedef struct PlayerMoveTextBuffer {
    u8 bytes[1]; /* 0x00: ASCII text characters */
} PlayerMoveTextBuffer;

/* Camera timing block overlaid at kCameraTable_0008. */
typedef struct PlayerMoveCameraTiming {
    u32 reserved_00;   /* TODO: identify word at 0x00 */
    f32 delta_time_04; /* 0x04: frame delta time subtracted from pose timer */
} PlayerMoveCameraTiming;

STATIC_ASSERT(offsetof(PlayerMoveCameraTiming, delta_time_04) == 0x04U,
              "PlayerMoveCameraTiming delta_time_04 mismatch");

/* 24-byte action table entry overlaid at kPlayerTable_0002. */
typedef struct PlayerMoveActionEntry {
    s16 event_mode_00;   /* 0x00: movement/weapon event mode ID */
    u8 reserved_02[0x16]; /* TODO: identify action entry bytes 0x02-0x17 */
} PlayerMoveActionEntry;

STATIC_ASSERT(sizeof(PlayerMoveActionEntry) == 0x18U, "PlayerMoveActionEntry size mismatch");

/* 24-byte per-frame lighting slot stored inline on PlayerMoveActor at 0x120. */
typedef struct PlayerMoveLightSlot {
    u32 words[6]; /* TODO: identify light slot fields */
} PlayerMoveLightSlot;

STATIC_ASSERT(sizeof(PlayerMoveLightSlot) == 0x18U, "PlayerMoveLightSlot size mismatch");

/* Render dispatch descriptor passed as p3 to PlayerMove_Dispatch_0082. */
typedef struct PlayerMoveRenderCtx {
    u32 reserved_00[3];   /* TODO: identify header words 0x00-0x0B */
    void *model_handle_0c; /* 0x0C: model handle queued to CoreCtx_Update_0015 */
} PlayerMoveRenderCtx;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveRenderCtx, model_handle_0c) == 0x0CU,
              "PlayerMoveRenderCtx model_handle_0c mismatch");
#endif

/* Ammo metadata sub-descriptor referenced by PlayerMoveItemDesc::ammo_desc_20. */
typedef struct PlayerMoveAmmoDesc {
    u16 reserved_00[3]; /* TODO: identify halfwords 0x00-0x05 */
    s16 min_ammo_06;    /* 0x06: minimum ammo required to fire weapon */
} PlayerMoveAmmoDesc;

STATIC_ASSERT(offsetof(PlayerMoveAmmoDesc, min_ammo_06) == 0x06U,
              "PlayerMoveAmmoDesc min_ammo_06 mismatch");

/* Weapon/item metadata descriptor referenced by kRenderTable_0017. */
typedef struct PlayerMoveItemDesc {
    u8 reserved_00[0x04];                  /* TODO: identify bytes 0x00-0x03 */
    u16 model_id_04;                       /* 0x04: model ID passed to RenderSet_Update_0011 */
    u8 reserved_06[0x0E];                  /* TODO: identify bytes 0x06-0x13 */
    u32 flags_14;                          /* 0x14: item mode/fire behavior flags */
    f32 speed_scale_18;                    /* 0x18: fire delay multiplier scaled by 15.0f */
    u32 reserved_1c;                       /* TODO: identify word at 0x1C-0x1F */
    const PlayerMoveAmmoDesc *ammo_desc_20; /* 0x20: ammo requirements descriptor */
    Vec3f view_offset_24;                  /* 0x24: first-person weapon view offset vector */
    u8 reserved_30[0x10];                  /* TODO: identify bytes 0x30-0x3F */
    void *slot_40;                         /* 0x40: state table pointer copied on weapon change */
    s32 slot_44;                           /* 0x44: value copied to PlayerMoveState::slot_118 */
    void (*on_update_48)(void *, void *);  /* 0x48: optional per-frame weapon update callback */
} PlayerMoveItemDesc;

STATIC_ASSERT(offsetof(PlayerMoveItemDesc, model_id_04) == 0x04U,
              "PlayerMoveItemDesc model_id_04 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, flags_14) == 0x14U,
              "PlayerMoveItemDesc flags_14 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, speed_scale_18) == 0x18U,
              "PlayerMoveItemDesc speed_scale_18 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, ammo_desc_20) == 0x20U,
              "PlayerMoveItemDesc ammo_desc_20 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, view_offset_24) == 0x24U,
              "PlayerMoveItemDesc view_offset_24 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, slot_40) == 0x40U,
              "PlayerMoveItemDesc slot_40 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, slot_44) == 0x44U,
              "PlayerMoveItemDesc slot_44 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveItemDesc, on_update_48) == 0x48U,
              "PlayerMoveItemDesc on_update_48 mismatch");
#endif

/* Sub-info descriptor block pointed to by PlayerMoveSubActor::sub_info_570. */
typedef struct PlayerMoveSubInfo {
    u8 reserved_00[0x32]; /* TODO: identify bytes 0x00-0x31 */
    s8 slot_32;           /* 0x32: fallback weapon slot mode when out of ammo */
    u8 reserved_33[0x0D]; /* TODO: identify bytes 0x33-0x3F */
    u8 flag_40;           /* 0x40: non-zero blocks weapon firing */
} PlayerMoveSubInfo;

STATIC_ASSERT(offsetof(PlayerMoveSubInfo, slot_32) == 0x32U, "PlayerMoveSubInfo slot_32 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubInfo, flag_40) == 0x40U, "PlayerMoveSubInfo flag_40 mismatch");

/* Camera/mount orientation and transform block at sub_actor->cam_transform_574. */
typedef struct PlayerMoveCamTransform {
    u8 reserved_00[0x130]; /* TODO: identify bytes 0x000-0x12F */
    Quat4f orient_130;     /* 0x130: orientation quaternion converted by Math_Calc_0054 */
    u8 reserved_140[0x10]; /* TODO: identify bytes 0x140-0x14F */
    Matrix4f transform_150; /* 0x150: transform matrix providing world position */
} PlayerMoveCamTransform;

STATIC_ASSERT(offsetof(PlayerMoveCamTransform, orient_130) == 0x130U,
              "PlayerMoveCamTransform orient_130 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveCamTransform, transform_150) == 0x150U,
              "PlayerMoveCamTransform transform_150 mismatch");

/* Sub-actor instance referenced by PlayerMoveActor::sub_actor_1bc. */
typedef struct PlayerMoveSubActor {
    u32 reserved_00;                           /* TODO: identify header word at 0x000 */
    Vec3f pos_04;                              /* 0x004: sub-actor world position */
    s32 sector_10;                             /* 0x010: world sector identifier */
    u32 reserved_14;                           /* TODO: identify word at 0x014 */
    Vec3f vel_18;                              /* 0x018: sub-actor velocity vector */
    u8 reserved_24[0x12C];                     /* TODO: identify bytes 0x024-0x14F */
    u32 flags_150;                             /* 0x150: actor mode flags (bit 0x80 alt mode) */
    u8 reserved_154[0x41C];                    /* TODO: identify bytes 0x154-0x56F */
    PlayerMoveSubInfo *sub_info_570;           /* 0x570: pointer to actor sub-info descriptor */
    PlayerMoveCamTransform *cam_transform_574; /* 0x574: camera/view transform owner */
    s32 variant_id_578;                        /* 0x578: actor variant ID (1 selects alt group) */
    u8 reserved_57c[0x32];                     /* TODO: identify bytes 0x57C-0x5AD */
    s8 owned_slots_5ae[PLAYER_MOVE_ITEM_COUNT]; /* 0x5AE: non-zero when weapon slot is owned */
    u8 reserved_5bf;                           /* TODO: identify alignment byte at 0x5BF */
    s16 weapon_slot_5c0;                       /* 0x5C0: active weapon slot index */
    u8 reserved_5c2[0x4E];                     /* TODO: identify bytes 0x5C2-0x60F */
    s16 action_state_610;                      /* 0x610: movement action index into kPlayerTable_0002 */
    u8 reserved_612[0x22];                     /* TODO: identify bytes 0x612-0x633 */
    f32 blend_timer_634;                       /* 0x634: positive value forces mesh render path */
    u8 reserved_638[0x34];                     /* TODO: identify bytes 0x638-0x66B */
    u32 flags_66c;                             /* 0x66C: input/action bitflags */
    u8 reserved_670[0xAC];                     /* TODO: identify bytes 0x670-0x71B */
    s16 equipped_weapon_71c;                   /* 0x71C: pending/equipped weapon slot index */
    u8 reserved_71e[0xD6];                     /* TODO: identify bytes 0x71E-0x7F3 */
    s32 slot_7f4;                              /* 0x7F4: non-zero disables weapon firing */
    u8 reserved_7f8[0x47C];                    /* TODO: identify bytes 0x7F8-0xC73 */
    s32 dry_fire_timer_c74;                    /* 0xC74: dry-fire HUD click cooldown timer */
    u8 reserved_c78[0x08];                     /* TODO: identify bytes 0xC78-0xC7F */
    s32 slot_c80;                              /* 0xC80: non-zero blocks weapon firing */
} PlayerMoveSubActor;

STATIC_ASSERT(offsetof(PlayerMoveSubActor, pos_04) == 0x004U, "PlayerMoveSubActor pos_04 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, sector_10) == 0x010U,
              "PlayerMoveSubActor sector_10 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, vel_18) == 0x018U, "PlayerMoveSubActor vel_18 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, flags_150) == 0x150U,
              "PlayerMoveSubActor flags_150 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveSubActor, sub_info_570) == 0x570U,
              "PlayerMoveSubActor sub_info_570 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, cam_transform_574) == 0x574U,
              "PlayerMoveSubActor cam_transform_574 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, variant_id_578) == 0x578U,
              "PlayerMoveSubActor variant_id_578 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, owned_slots_5ae) == 0x5AEU,
              "PlayerMoveSubActor owned_slots_5ae mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, weapon_slot_5c0) == 0x5C0U,
              "PlayerMoveSubActor weapon_slot_5c0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, action_state_610) == 0x610U,
              "PlayerMoveSubActor action_state_610 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, blend_timer_634) == 0x634U,
              "PlayerMoveSubActor blend_timer_634 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, flags_66c) == 0x66CU,
              "PlayerMoveSubActor flags_66c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, equipped_weapon_71c) == 0x71CU,
              "PlayerMoveSubActor equipped_weapon_71c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, slot_7f4) == 0x7F4U,
              "PlayerMoveSubActor slot_7f4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, dry_fire_timer_c74) == 0xC74U,
              "PlayerMoveSubActor dry_fire_timer_c74 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveSubActor, slot_c80) == 0xC80U,
              "PlayerMoveSubActor slot_c80 mismatch");
#endif

/* Outer player/weapon actor handle passed as p1 to movement callbacks. */
typedef struct PlayerMoveActor {
    u32 reserved_00;                         /* TODO: identify header word at 0x000 */
    Vec3f pos_04;                            /* 0x004: actor world position */
    void *sector_10;                         /* 0x010: target sector/surface pointer */
    u8 reserved_14[0x2C];                    /* TODO: identify bytes 0x014-0x03F */
    Vec3f scale_40;                          /* 0x040: actor model scale vector */
    u8 reserved_4c[0x18];                    /* TODO: identify bytes 0x04C-0x063 */
    Matrix4f world_mtx_64;                   /* 0x064: computed weapon world matrix */
    s32 mtx_addr_a4;                         /* 0x0A4: matrix handle queued to CoreCtx_Update_0015 */
    u8 reserved_a8[0x38];                    /* TODO: identify bytes 0x0A8-0x0DF */
    u32 status_flags_e0;                     /* 0x0E0: actor status flags (bit 0x400 busy) */
    u8 reserved_e4[0x3C];                    /* TODO: identify bytes 0x0E4-0x11F */
    PlayerMoveLightSlot frame_lights_120[2]; /* 0x120: double-buffered lighting slots */
    u8 reserved_150[0x6C];                   /* TODO: identify bytes 0x150-0x1BB */
    PlayerMoveSubActor *sub_actor_1bc;       /* 0x1BC: inner actor state block */
} PlayerMoveActor;

STATIC_ASSERT(offsetof(PlayerMoveActor, pos_04) == 0x004U, "PlayerMoveActor pos_04 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, sector_10) == 0x010U, "PlayerMoveActor sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveActor, scale_40) == 0x040U, "PlayerMoveActor scale_40 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, world_mtx_64) == 0x064U,
              "PlayerMoveActor world_mtx_64 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, mtx_addr_a4) == 0x0A4U,
              "PlayerMoveActor mtx_addr_a4 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, status_flags_e0) == 0x0E0U,
              "PlayerMoveActor status_flags_e0 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, frame_lights_120) == 0x120U,
              "PlayerMoveActor frame_lights_120 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveActor, sub_actor_1bc) == 0x1BCU,
              "PlayerMoveActor sub_actor_1bc mismatch");
#endif

/* Active state handler table referenced by PlayerMoveState::state_handler_30. */
typedef struct PlayerMoveStateHandler {
    u32 reserved_00[2];                   /* TODO: identify handler words 0x00-0x07 */
    void (*on_update_08)(void *, void *); /* 0x08: per-frame state handler callback */
} PlayerMoveStateHandler;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveStateHandler, on_update_08) == 0x08U,
              "PlayerMoveStateHandler on_update_08 mismatch");
#endif

/* Per-actor weapon/movement pose state block passed as p2 to callbacks. */
typedef struct PlayerMoveState {
    u8 reserved_00[0x2C];                          /* TODO: identify bytes 0x00-0x2B */
    void *slot_2c;                                 /* 0x2C: item metadata table pointer */
    const PlayerMoveStateHandler *state_handler_30; /* 0x30: active state handler table */
    s8 slot_34;                                    /* 0x34: reset to -1 on rapid-fire re-trigger */
    s8 slot_35;                                    /* 0x35: reset to -1 when fire event triggers */
    u8 reserved_36[0x96];                          /* TODO: identify bytes 0x36-0xCB */
    s16 anim_id_cc;                                /* 0xCC: current animation ID */
    u8 reserved_ce;                                /* TODO: identify byte at 0xCE */
    s8 anim_done_flag;                             /* 0xCF: non-zero when sequence finishes */
    u8 reserved_d0[0x48];                          /* TODO: identify bytes 0xD0-0x117 */
    s32 slot_118;                                  /* 0x118: item metadata slot_44 */
    s32 slot_11c;                                  /* 0x11C: trigger latch cleared on release */
    u32 reserved_120[2];                           /* TODO: identify words 0x120-0x127 */
    f32 timer_128;                                 /* 0x128: weapon fire cooldown timer */
    u32 reserved_12c[3];                           /* TODO: identify words 0x12C-0x137 */
    s32 slot_138;                                  /* 0x138: default render group index */
    s32 slot_13c;                                  /* 0x13C: muzzle/overlay pass active flag */
} PlayerMoveState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerMoveState, slot_2c) == 0x2CU, "PlayerMoveState slot_2c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, state_handler_30) == 0x30U,
              "PlayerMoveState state_handler_30 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_34) == 0x34U, "PlayerMoveState slot_34 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_35) == 0x35U, "PlayerMoveState slot_35 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, anim_id_cc) == 0xCCU, "PlayerMoveState anim_id_cc mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, anim_done_flag) == 0xCFU,
              "PlayerMoveState anim_done_flag mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_118) == 0x118U, "PlayerMoveState slot_118 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_11c) == 0x11CU, "PlayerMoveState slot_11c mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, timer_128) == 0x128U, "PlayerMoveState timer_128 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_138) == 0x138U, "PlayerMoveState slot_138 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveState, slot_13c) == 0x13CU, "PlayerMoveState slot_13c mismatch");
#endif

/* Minimal entity header read by tracked-slot proximity search in Update_0096. */
typedef struct PlayerMoveTrackedEntity {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    Vec3f pos_04;    /* 0x04..0x0F: entity world position */
} PlayerMoveTrackedEntity;

STATIC_ASSERT(offsetof(PlayerMoveTrackedEntity, pos_04) == 0x04U,
              "PlayerMoveTrackedEntity pos_04 mismatch");

/* 28-byte tracked slot entry in gPlayerState_0103 (4 slots total). */
typedef struct PlayerMoveTrackedSlot {
    u16 active_00;                    /* 0x00: tracked slot type/active flag (0 when free) */
    u16 reserved_02;                  /* TODO: identify halfword at 0x02-0x03 */
    Vec3f pos_04;                     /* 0x04..0x0F: cached entity world position */
    s32 sector_10;                    /* 0x10: world grid sector ID */
    s16 timer_14;                     /* 0x14: countdown timer initialized to 2000 */
    u16 reserved_16;                  /* TODO: identify halfword at 0x16-0x17 */
    PlayerMoveTrackedEntity *entity_18; /* 0x18: tracked entity pointer (NULL when free) */
} PlayerMoveTrackedSlot;

STATIC_ASSERT(offsetof(PlayerMoveTrackedSlot, active_00) == 0x00U,
              "PlayerMoveTrackedSlot active_00 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveTrackedSlot, pos_04) == 0x04U,
              "PlayerMoveTrackedSlot pos_04 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveTrackedSlot, sector_10) == 0x10U,
              "PlayerMoveTrackedSlot sector_10 mismatch");
STATIC_ASSERT(offsetof(PlayerMoveTrackedSlot, timer_14) == 0x14U,
              "PlayerMoveTrackedSlot timer_14 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(PlayerMoveTrackedSlot) == 0x1CU, "PlayerMoveTrackedSlot size mismatch");
STATIC_ASSERT(offsetof(PlayerMoveTrackedSlot, entity_18) == 0x18U,
              "PlayerMoveTrackedSlot entity_18 mismatch");
#endif

#endif /* PLAYER_MOVEMENT_PART06_H */
