#ifndef WORLD_LEVEL_LOADER_PART06_H
#define WORLD_LEVEL_LOADER_PART06_H

#include "common.h"
#include "types/swarm_structs.h"

#define LEVEL_LOAD_ACTOR_STRIDE          0x0D18
#define LEVEL_LOAD_ACTOR_PREV_OFFSET     0x0D0CU
#define LEVEL_LOAD_ACTOR_NEXT_OFFSET     0x0D10U
#define LEVEL_LOAD_ALLOC_FLAGS           0x23
#define LEVEL_LOAD_MULTI_CONFIG_COUNT    4U

#define LEVEL_LOAD_FREEZE_INACTIVE       0U
#define LEVEL_LOAD_FREEZE_ACTIVE         1U
#define LEVEL_LOAD_FREEZE_OVERRIDE       2U

#define LEVEL_LOAD_WORLD_MODE_GAMEPLAY   0x0C
#define LEVEL_LOAD_MOUNT_SEARCH_TYPE     0x0672
#define LEVEL_LOAD_MOUNT_SEARCH_LIMIT    0x0E
#define LEVEL_LOAD_MOUNT_EVENT_FOUND     0x67U
#define LEVEL_LOAD_MOUNT_EVENT_ATTACH    0x66U
#define LEVEL_LOAD_MOUNT_SUBTYPE_MIN     1U
#define LEVEL_LOAD_MOUNT_SUBTYPE_MAX     2U
#define LEVEL_LOAD_MOUNT_SUBTYPE_STORE   2U
#define LEVEL_LOAD_MOUNT_STATE_1F        0x1F
#define LEVEL_LOAD_MOUNT_CLEAR_FLAGS     0x00012000U
#define LEVEL_LOAD_MOUNT_BOOT_STEP       8

#define LEVEL_LOAD_HEALTH_FULL           0x6400
#define LEVEL_LOAD_ACTOR_STAT_INIT       0x64U
#define LEVEL_LOAD_STATE_0F              0x0F
#define LEVEL_LOAD_HUD_RESPAWN_EVENT     2U

#define LEVEL_LOAD_GLYPH_PAIR_COUNT      0x71
#define LEVEL_LOAD_GLYPH_TABLE_BYTES     (LEVEL_LOAD_GLYPH_PAIR_COUNT * 2)
#define LEVEL_LOAD_GLYPH_LUT_SIZE        0x100U
#define LEVEL_LOAD_AIM_RANGE_40          0x28

/* Generic 32-bit signed scalar slot view for global word buffers. */
typedef struct LevelLoadS32Slot {
    s32 value; /* 0x00: scalar word value */
} LevelLoadS32Slot;

/* Generic 32-bit unsigned scalar slot view for global pointer/word buffers. */
typedef struct LevelLoadU32Slot {
    u32 value; /* 0x00: unsigned word or address */
} LevelLoadU32Slot;

/* Stride-0x218 per-port controller input block in gActorState_0074. */
typedef struct LevelLoadControllerSlot {
    u8 reserved_00[0x218U]; /* TODO: identify controller slot fields */
} LevelLoadControllerSlot;

STATIC_ASSERT(sizeof(LevelLoadControllerSlot) == 0x218U,
              "LevelLoadControllerSlot size mismatch");

/* Stride-0x42 per-player configuration record inside gWorldState_0093. */
typedef struct LevelLoadPlayerConfig {
    u8 reserved_00[0x2AU]; /* TODO: identify fields 0x00-0x29 */
    u8 active_2a;          /* 0x2A: non-zero activates player slot on level load */
    u8 reserved_2b[0x06U]; /* TODO: identify fields 0x2B-0x30 */
    s8 port_31;            /* 0x31: single-player controller port index */
    s8 variant_32;         /* 0x32: character/armor variant passed to LevelLoad_Update_0056 */
    u8 reserved_33[0x0DU]; /* TODO: identify fields 0x33-0x3F */
    u8 flag_40;            /* 0x40: non-zero allows state 0x0F transition while frozen */
    u8 reserved_41;        /* TODO: identify trailing byte at 0x41 */
} LevelLoadPlayerConfig;

STATIC_ASSERT(sizeof(LevelLoadPlayerConfig) == 0x42U, "LevelLoadPlayerConfig size mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerConfig, active_2a) == 0x2AU,
              "LevelLoadPlayerConfig active_2a mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerConfig, port_31) == 0x31U,
              "LevelLoadPlayerConfig port_31 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerConfig, variant_32) == 0x32U,
              "LevelLoadPlayerConfig variant_32 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerConfig, flag_40) == 0x40U,
              "LevelLoadPlayerConfig flag_40 mismatch");

/* Session configuration header overlaid at gWorldState_0093. */
typedef struct LevelLoadSessionState {
    u8 reserved_00[0x19U];                                        /* TODO: identify fields 0x00-0x18 */
    u8 mode_19;                                                   /* 0x19: session mode flag (0=init cmd, 1=slot update) */
    u8 reserved_1a[0x26U];                                        /* TODO: identify fields 0x1A-0x3F */
    LevelLoadPlayerConfig single_config;                          /* 0x40: single-player configuration */
    LevelLoadPlayerConfig multi_configs[LEVEL_LOAD_MULTI_CONFIG_COUNT]; /* 0x82: multiplayer configurations */
} LevelLoadSessionState;

STATIC_ASSERT(offsetof(LevelLoadSessionState, mode_19) == 0x19U,
              "LevelLoadSessionState mode_19 mismatch");
STATIC_ASSERT(offsetof(LevelLoadSessionState, single_config) == 0x40U,
              "LevelLoadSessionState single_config mismatch");
STATIC_ASSERT(offsetof(LevelLoadSessionState, multi_configs) == 0x82U,
              "LevelLoadSessionState multi_configs mismatch");

/* Static descriptor referenced by LevelLoadMountTarget::desc (0x14). */
typedef struct LevelLoadMountDesc {
    u8 reserved_00[0x18U]; /* TODO: identify fields 0x00-0x17 */
    u8 subtype_18;         /* 0x18: mount target subtype (1 or 2) */
} LevelLoadMountDesc;

STATIC_ASSERT(offsetof(LevelLoadMountDesc, subtype_18) == 0x18U,
              "LevelLoadMountDesc subtype_18 mismatch");

/* Mountable world entity returned by RenderSet_Calc_0047 in LevelLoad_Update_0060. */
typedef struct LevelLoadMountTarget {
    u32 reserved_00;                  /* TODO: identify header word at 0x00 */
    Vec3f pos;                        /* 0x04: target world position */
    s32 sector_10;                    /* 0x10: target world grid sector */
    const LevelLoadMountDesc *desc;   /* 0x14: static target descriptor */
    u8 reserved_18[0x44U];            /* TODO: identify fields 0x18-0x5B */
    f32 yaw_5c;                       /* 0x5C: target yaw angle */
    u8 reserved_60[0xF0U];            /* TODO: identify fields 0x60-0x14F */
    u32 flags_150;                    /* 0x150: event payload flags */
    s32 slot_154;                     /* 0x154: receives actor->slot_580 when subtype == 2 */
    u8 reserved_158[0x11CU];          /* TODO: identify fields 0x158-0x273 */
    f32 slot_274;                     /* 0x274: scalar copied to actor->slot_6d8 */
} LevelLoadMountTarget;

STATIC_ASSERT(offsetof(LevelLoadMountTarget, pos) == 0x04U,
              "LevelLoadMountTarget pos mismatch");
STATIC_ASSERT(offsetof(LevelLoadMountTarget, sector_10) == 0x10U,
              "LevelLoadMountTarget sector_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(LevelLoadMountTarget, desc) == 0x14U,
              "LevelLoadMountTarget desc mismatch");
STATIC_ASSERT(offsetof(LevelLoadMountTarget, yaw_5c) == 0x5CU,
              "LevelLoadMountTarget yaw_5c mismatch");
STATIC_ASSERT(offsetof(LevelLoadMountTarget, flags_150) == 0x150U,
              "LevelLoadMountTarget flags_150 mismatch");
STATIC_ASSERT(offsetof(LevelLoadMountTarget, slot_154) == 0x154U,
              "LevelLoadMountTarget slot_154 mismatch");
STATIC_ASSERT(offsetof(LevelLoadMountTarget, slot_274) == 0x274U,
              "LevelLoadMountTarget slot_274 mismatch");
#endif

/* 0xD18-byte player actor instance managed by the player actor pool. */
typedef struct LevelLoadPlayerActor {
    u32 reserved_00;                      /* TODO: identify header word at 0x000 */
    Vec3f pos;                            /* 0x004: world position */
    s32 sector_10;                        /* 0x010: world grid sector */
    u8 reserved_14[0x48U];                /* TODO: identify fields 0x014-0x05B */
    f32 yaw_5c;                           /* 0x05C: actor yaw angle */
    u8 reserved_60[0x80U];                /* TODO: identify fields 0x060-0x0DF */
    u32 status_flags;                     /* 0x0E0: actor status bitflags */
    u8 reserved_e4[0x0AU];                /* TODO: identify fields 0x0E4-0x0ED */
    s8 slot_ee;                           /* 0x0EE: non-zero permits state 0x0F while frozen */
    u8 reserved_ef[0x65U];                /* TODO: identify fields 0x0EF-0x153 */
    s32 slot_154;                         /* 0x154: secondary health/status value */
    u8 reserved_158[0x158U];              /* TODO: identify fields 0x158-0x2AF */
    u8 mirror_2b0[0x150U];                /* 0x2B0: mirror/transform block passed to WorldEvt_Update_0016 */
    u8 flags_block_400[0x160U];           /* 0x400: actor flags block passed to WorldEvt_Update_0016 */
    s32 slot_560;                         /* 0x560: cleared to 0 on actor init */
    u8 slot_564;                          /* 0x564: initialized to 0x64 on actor init */
    u8 slot_565;                          /* 0x565: initialized to 1 on actor init */
    u8 reserved_566[0x02U];               /* TODO: identify padding bytes 0x566-0x567 */
    s32 slot_568;                         /* 0x568: active/spawn state flag */
    s32 port_index_56c;                   /* 0x56C: controller port index */
    LevelLoadPlayerConfig *sub_info;      /* 0x570: player configuration descriptor */
    void *slot_574;                       /* 0x574: command/entity handle passed to CoreCmd_Update_0023 */
    s32 variant_id_578;                   /* 0x578: character/armor variant ID */
    s32 health_57c;                       /* 0x57C: fixed-point health value */
    s32 slot_580;                         /* 0x580: stored health/state cap (0x6400) */
    u8 reserved_584[0x02U];               /* TODO: identify bytes 0x584-0x585 */
    u8 slot_586;                          /* 0x586: cleared to 0 on actor init */
    u8 reserved_587;                      /* TODO: identify byte at 0x587 */
    s32 slot_588;                         /* 0x588: respawn/warp state ID */
    s32 slot_58c;                         /* 0x58C: cleared to 0 on actor init */
    u8 reserved_590[0xB8U];               /* TODO: identify fields 0x590-0x647 */
    u8 input_state_648[0x10U];            /* 0x648: input/aim state reset by WorldEvt_Step_0055 */
    void *slot_658;                       /* 0x658: handle passed to CoreCmd_Update_0051 */
    u8 reserved_65c[0x7CU];               /* TODO: identify fields 0x65C-0x6D7 */
    f32 slot_6d8;                         /* 0x6D8: scalar copied from mount target slot_274 */
    u8 reserved_6dc[0xE8U];               /* TODO: identify fields 0x6DC-0x7C3 */
    LevelLoadMountTarget *target_7c4;     /* 0x7C4: linked mount target */
    s32 target_type_7c8;                  /* 0x7C8: linked mount target subtype */
    u8 reserved_7cc[0x28U];               /* TODO: identify fields 0x7CC-0x7F3 */
    s32 slot_7f4;                         /* 0x7F4: cleared to 0 on respawn */
    u8 reserved_7f8[0x47CU];              /* TODO: identify fields 0x7F8-0xC73 */
    s32 slot_c74;                         /* 0xC74: cleared to 0 on actor init */
    s32 slot_c78;                         /* 0xC78: cleared to 0 on actor init */
    u8 reserved_c7c[0x08U];               /* TODO: identify fields 0xC7C-0xC83 */
    s32 slot_c84;                         /* 0xC84: primary HUD stat value */
    s32 slot_c88;                         /* 0xC88: secondary HUD stat value */
    u8 reserved_c8c[0x04U];               /* TODO: identify word at 0xC8C */
    s32 slot_c90;                         /* 0xC90: cleared to 0 on reset/respawn */
    u8 reserved_c94[0x08U];               /* TODO: identify fields 0xC94-0xC9B */
    s32 slot_c9c;                         /* 0xC9C: cleared to 0 on reset/respawn */
    s32 slot_ca0;                         /* 0xCA0: initialized to -1 */
    u8 reserved_ca4[0x68U];               /* TODO: identify fields 0xCA4-0xD0B */
    struct LevelLoadPlayerActor *prev_d0c; /* 0xD0C: intrusive list prev pointer */
    struct LevelLoadPlayerActor *next_d10; /* 0xD10: intrusive list next pointer */
    u32 reserved_d14;                     /* TODO: identify trailing word at 0xD14 */
} LevelLoadPlayerActor;

STATIC_ASSERT(offsetof(LevelLoadPlayerActor, pos) == 0x004U,
              "LevelLoadPlayerActor pos mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, sector_10) == 0x010U,
              "LevelLoadPlayerActor sector_10 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, yaw_5c) == 0x05CU,
              "LevelLoadPlayerActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, status_flags) == 0x0E0U,
              "LevelLoadPlayerActor status_flags mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_ee) == 0x0EEU,
              "LevelLoadPlayerActor slot_ee mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_154) == 0x154U,
              "LevelLoadPlayerActor slot_154 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, mirror_2b0) == 0x2B0U,
              "LevelLoadPlayerActor mirror_2b0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, flags_block_400) == 0x400U,
              "LevelLoadPlayerActor flags_block_400 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_560) == 0x560U,
              "LevelLoadPlayerActor slot_560 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_568) == 0x568U,
              "LevelLoadPlayerActor slot_568 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, port_index_56c) == 0x56CU,
              "LevelLoadPlayerActor port_index_56c mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(LevelLoadPlayerActor) == 0xD18U,
              "LevelLoadPlayerActor size mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, sub_info) == 0x570U,
              "LevelLoadPlayerActor sub_info mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_574) == 0x574U,
              "LevelLoadPlayerActor slot_574 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, health_57c) == 0x57CU,
              "LevelLoadPlayerActor health_57c mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_580) == 0x580U,
              "LevelLoadPlayerActor slot_580 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_588) == 0x588U,
              "LevelLoadPlayerActor slot_588 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, input_state_648) == 0x648U,
              "LevelLoadPlayerActor input_state_648 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_658) == 0x658U,
              "LevelLoadPlayerActor slot_658 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_6d8) == 0x6D8U,
              "LevelLoadPlayerActor slot_6d8 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, target_7c4) == 0x7C4U,
              "LevelLoadPlayerActor target_7c4 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, target_type_7c8) == 0x7C8U,
              "LevelLoadPlayerActor target_type_7c8 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_7f4) == 0x7F4U,
              "LevelLoadPlayerActor slot_7f4 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_c74) == 0xC74U,
              "LevelLoadPlayerActor slot_c74 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_c84) == 0xC84U,
              "LevelLoadPlayerActor slot_c84 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_c90) == 0xC90U,
              "LevelLoadPlayerActor slot_c90 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_ca0) == 0xCA0U,
              "LevelLoadPlayerActor slot_ca0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, prev_d0c) == 0xD0CU,
              "LevelLoadPlayerActor prev_d0c mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, next_d10) == 0xD10U,
              "LevelLoadPlayerActor next_d10 mismatch");
#endif

/* Allocation handle returned by Boot_Update_0012 whose first word holds the array pointer. */
typedef struct LevelLoadAllocHandle {
    LevelLoadPlayerActor *actors; /* 0x00: base pointer of allocated player actor array */
} LevelLoadAllocHandle;

/* 0x34-byte player actor pool header managing free and active intrusive actor lists. */
typedef struct LevelLoadActorPool {
    LevelLoadAllocHandle *alloc_handle; /* 0x00: allocation handle from Boot_Update_0012 */
    LevelLoadPlayerActor *actors;       /* 0x04: base pointer of zeroed actor array */
    s32 count;                          /* 0x08: allocated actor slot count */
    SwarmListHeader free_list;          /* 0x0C: free player actor list */
    SwarmListHeader active_list;        /* 0x20: active player actor list */
} LevelLoadActorPool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(LevelLoadActorPool) == 0x34U, "LevelLoadActorPool size mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorPool, count) == 0x08U,
              "LevelLoadActorPool count mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorPool, free_list) == 0x0CU,
              "LevelLoadActorPool free_list mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorPool, active_list) == 0x20U,
              "LevelLoadActorPool active_list mismatch");
#endif

/* Font/character glyph mapping context initialized by LevelLoad_Update_0068. */
typedef struct LevelLoadFontMapper {
    u8 reserved_00[0x90U];                              /* TODO: identify fields 0x00-0x8F */
    s32 slot_90;                                        /* 0x90: cleared to 0 */
    s32 slot_94;                                        /* 0x94: cleared to 0 */
    s32 slot_98;                                        /* 0x98: cleared to 0 */
    s32 slot_9c;                                        /* 0x9C: cleared to 0 */
    u8 reserved_a0[0x28U];                              /* TODO: identify fields 0xA0-0xC7 */
    u8 glyph_lut_primary[LEVEL_LOAD_GLYPH_LUT_SIZE];    /* 0xC8: primary char-to-glyph LUT */
    u8 glyph_lut_secondary[LEVEL_LOAD_GLYPH_LUT_SIZE];  /* 0x1C8: secondary char-to-glyph LUT */
} LevelLoadFontMapper;

STATIC_ASSERT(offsetof(LevelLoadFontMapper, slot_90) == 0x90U,
              "LevelLoadFontMapper slot_90 mismatch");
STATIC_ASSERT(offsetof(LevelLoadFontMapper, slot_9c) == 0x9CU,
              "LevelLoadFontMapper slot_9c mismatch");
STATIC_ASSERT(offsetof(LevelLoadFontMapper, glyph_lut_primary) == 0xC8U,
              "LevelLoadFontMapper glyph_lut_primary mismatch");
STATIC_ASSERT(offsetof(LevelLoadFontMapper, glyph_lut_secondary) == 0x1C8U,
              "LevelLoadFontMapper glyph_lut_secondary mismatch");

/* 0x48-byte AI/audio sweep channel initialized in pairs by LevelLoad_Update_0070. */
typedef struct LevelLoadAimChannel {
    u8 reserved_00[0x40U]; /* TODO: identify channel state fields 0x00-0x3F */
    s32 slot_40;           /* 0x40: cleared to 0 before channel init */
    u32 reserved_44;       /* TODO: identify trailing word at 0x44 */
} LevelLoadAimChannel;

STATIC_ASSERT(sizeof(LevelLoadAimChannel) == 0x48U, "LevelLoadAimChannel size mismatch");
STATIC_ASSERT(offsetof(LevelLoadAimChannel, slot_40) == 0x40U,
              "LevelLoadAimChannel slot_40 mismatch");

/* Paired 0x90-byte channel block passed to LevelLoad_Update_0070. */
typedef struct LevelLoadAimPair {
    LevelLoadAimChannel channels[2]; /* 0x00, 0x48: primary and secondary channels */
} LevelLoadAimPair;

STATIC_ASSERT(sizeof(LevelLoadAimPair) == 0x90U, "LevelLoadAimPair size mismatch");
STATIC_ASSERT(offsetof(LevelLoadAimPair, channels) == 0x00U,
              "LevelLoadAimPair channels mismatch");

#endif /* WORLD_LEVEL_LOADER_PART06_H */
