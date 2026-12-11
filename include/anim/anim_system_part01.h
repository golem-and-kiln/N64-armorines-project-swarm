#ifndef ANIM_SYSTEM_PART01_H
#define ANIM_SYSTEM_PART01_H

#include "common.h"
#include "types/swarm_structs.h"

/* 32-bit word wrapper for scalar globals declared as byte arrays in swarm_globals.h. */
typedef struct AnimWordBox {
    s32 value; /* 0x00: scalar 32-bit word */
} AnimWordBox;

STATIC_ASSERT(sizeof(AnimWordBox) == 0x04, "AnimWordBox size mismatch");

/* Camera tick descriptor in kCameraTable_0008. */
typedef struct AnimCameraTick {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    f32 delta_time;  /* 0x04: per-frame step accumulator delta */
} AnimCameraTick;

STATIC_ASSERT(offsetof(AnimCameraTick, delta_time) == 0x04, "AnimCameraTick delta_time mismatch");

/* 8-byte fade color/duration table entry in kRenderTable_0003. */
typedef struct AnimFadeEntry {
    f32 duration;    /* 0x00: fade duration divisor (0 = inactive) */
    u8 r;            /* 0x04: red channel */
    u8 g;            /* 0x05: green channel */
    u8 b;            /* 0x06: blue channel */
    u8 reserved_07;  /* TODO: identify trailing byte at 0x07 */
} AnimFadeEntry;

STATIC_ASSERT(sizeof(AnimFadeEntry) == 0x08, "AnimFadeEntry size mismatch");
STATIC_ASSERT(offsetof(AnimFadeEntry, r) == 0x04, "AnimFadeEntry r mismatch");

/* 48-byte waypoint entry inside an animation/camera track block. */
typedef struct AnimTrackWaypoint {
    Vec3f pos;           /* 0x00: waypoint world position */
    u8 reserved_0c[0x24]; /* TODO: identify remaining waypoint fields 0x0C-0x2F */
} AnimTrackWaypoint;

STATIC_ASSERT(sizeof(AnimTrackWaypoint) == 0x30, "AnimTrackWaypoint size mismatch");

/* Track frame block header returned at offset-table index 1. */
typedef struct AnimTrackFrameBlock {
    s32 stride; /* 0x00: byte stride per frame entry */
    s32 count;  /* 0x04: number of entries */
    u8 data[1]; /* 0x08: packed frame entries */
} AnimTrackFrameBlock;

STATIC_ASSERT(offsetof(AnimTrackFrameBlock, count) == 0x04, "AnimTrackFrameBlock count mismatch");
STATIC_ASSERT(offsetof(AnimTrackFrameBlock, data) == 0x08, "AnimTrackFrameBlock data mismatch");

/* Track waypoint block view for 0x30-byte waypoint arrays. */
typedef struct AnimTrackWaypointBlock {
    s32 stride;                     /* 0x00: byte stride */
    s32 count;                      /* 0x04: waypoint count */
    AnimTrackWaypoint waypoints[1]; /* 0x08: waypoint array */
} AnimTrackWaypointBlock;

STATIC_ASSERT(offsetof(AnimTrackWaypointBlock, waypoints) == 0x08, "AnimTrackWaypointBlock waypoints mismatch");

/* Cache entry layout returned by Boot_Update_0026 for level-name loading. */
typedef struct AnimCacheDataEntry {
    void *data; /* 0x00: loaded data buffer pointer */
    s32 size;   /* 0x04: loaded data byte length */
} AnimCacheDataEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimCacheDataEntry, size) == 0x04, "AnimCacheDataEntry size mismatch");
#endif

/* Character buffer wrapper for level-name memcpy destination. */
typedef struct AnimLevelNameBuf {
    char text[64];
} AnimLevelNameBuf;

/* Actor descriptor inspected by Anim_Get_0001 and Anim_Update_0012. */
typedef struct AnimSceneActorDesc {
    s32 kind;          /* 0x00: descriptor kind tag */
    u8 reserved_04[8]; /* TODO: identify fields 0x04-0x0B */
    s16 tag_0c;        /* 0x0C: signed subtype/tag halfword */
    s16 reserved_0e;   /* TODO: identify halfword at 0x0E */
} AnimSceneActorDesc;

STATIC_ASSERT(offsetof(AnimSceneActorDesc, kind) == 0x00, "AnimSceneActorDesc kind mismatch");
STATIC_ASSERT(offsetof(AnimSceneActorDesc, tag_0c) == 0x0C, "AnimSceneActorDesc tag_0c mismatch");

/* 0x2B0-byte scene actor slot queried by Anim_Get_0001, Anim_Get_0009, and Anim_Update_0012. */
typedef struct AnimSceneActor {
    u32 reserved_00;                /* TODO: identify word at 0x00 */
    Vec3f pos;                      /* 0x04: world position */
    u32 reserved_10;                /* TODO: identify word at 0x10 */
    const AnimSceneActorDesc *desc; /* 0x14: actor descriptor */
    u8 reserved_18[0xAC];           /* TODO: identify fields 0x18-0xC3 */
    u16 subtype_c4;                 /* 0xC4: actor subtype identifier */
    u8 reserved_c6[0x1A];           /* TODO: identify fields 0xC6-0xDF */
    u32 flags_e0;                   /* 0xE0: actor status flags (0x80000 = excluded) */
    u8 reserved_e4[0x1CC];          /* TODO: identify fields 0xE4-0x2AF */
} AnimSceneActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(AnimSceneActor) == 0x2B0, "AnimSceneActor size mismatch");
STATIC_ASSERT(offsetof(AnimSceneActor, desc) == 0x14, "AnimSceneActor desc mismatch");
STATIC_ASSERT(offsetof(AnimSceneActor, subtype_c4) == 0xC4, "AnimSceneActor subtype_c4 mismatch");
STATIC_ASSERT(offsetof(AnimSceneActor, flags_e0) == 0xE0, "AnimSceneActor flags_e0 mismatch");
#endif

/* Region handle slot stored at AnimSceneState+0x15E4. */
typedef struct AnimSceneRegionHandleSlot {
    void *table_handle; /* 0x00: cached offset-table handle */
    void *bounds;       /* 0x04: region bounds descriptor */
} AnimSceneRegionHandleSlot;

/* Scene registry state accessed by anim_system_part01 functions. */
typedef struct AnimSceneState {
    u8 reserved_00[0x0C];                    /* TODO: identify fields 0x00-0x0B */
    s32 base_0c;                             /* 0x0C: base ROM/data address for level lookup */
    u8 reserved_10[0x28];                    /* TODO: identify fields 0x10-0x37 */
    s32 table_38;                            /* 0x38: level offset table address */
    u8 reserved_3c[0x2C];                    /* TODO: identify fields 0x3C-0x67 */
    SwarmOffsetTable *table_68;              /* 0x68: track/waypoint offset table */
    SwarmOffsetTable *table_6c;              /* 0x6C: primary scene bitset offset table */
    SwarmOffsetTable *table_70;              /* 0x70: secondary scene bitset offset table */
    u8 reserved_74[0x6C];                    /* TODO: identify fields 0x74-0xDF */
    AnimSceneActor *actors_e0;               /* 0xE0: contiguous scene actor array */
    s32 actor_start_e4;                      /* 0xE4: first active actor index */
    s32 actor_end_e8;                        /* 0xE8: actor array end index */
    u8 reserved_ec[0x800];                   /* TODO: identify fields 0xEC-0x8EB */
    s32 count_8ec;                           /* 0x8EC: cleared on reset/cleanup */
    u8 reserved_8f0[0x200];                  /* TODO: identify fields 0x8F0-0xAEF */
    s32 count_af0;                           /* 0xAF0: cleared on reset */
    void *obj_list_af4[64];                  /* 0xAF4: world object pointer list */
    s32 obj_count_bf4;                       /* 0xBF4: active world object count */
    AnimSceneActor *actors_bf8[128];         /* 0xBF8: actor pointer list for averaging */
    s32 count_df8;                           /* 0xDF8: count of pointers in actors_bf8 */
    u8 reserved_dfc[0x100];                  /* TODO: identify fields 0xDFC-0xEFB */
    s32 count_efc;                           /* 0xEFC: cleared on reset */
    u8 reserved_f00[0x84];                   /* TODO: identify fields 0xF00-0xF83 */
    s32 count_f84;                           /* 0xF84: cleared on reset */
    u8 reserved_f88[0x80];                   /* TODO: identify fields 0xF88-0x1007 */
    s32 count_1008;                          /* 0x1008: cleared on reset */
    u8 reserved_100c[0x40];                  /* TODO: identify fields 0x100C-0x104B */
    s32 count_104c;                          /* 0x104C: cleared on reset */
    u8 reserved_1050[0x40];                  /* TODO: identify fields 0x1050-0x108F */
    s32 count_1090;                          /* 0x1090: cleared on reset */
    u8 reserved_1094[0x80];                  /* TODO: identify fields 0x1094-0x1113 */
    s32 count_1114;                          /* 0x1114: cleared on reset */
    u8 reserved_1118[0x80];                  /* TODO: identify fields 0x1118-0x1197 */
    s32 count_1198;                          /* 0x1198: cleared on reset */
    s32 count_119c;                          /* 0x119C: cleared on reset/cleanup */
    u8 reserved_11a0[0x100];                 /* TODO: identify fields 0x11A0-0x129F */
    s32 pose_count_main_12a0;                /* 0x12A0: primary pose key count */
    s32 pose_count_alt_12a4;                 /* 0x12A4: alternate pose key count */
    s32 pose_table_main_12a8;                /* 0x12A8: primary pose key table address */
    s32 pose_table_alt_12ac;                 /* 0x12AC: alternate pose key table address */
    s32 pose_data_main_12b0;                 /* 0x12B0: primary pose entry array base address */
    s32 pose_data_alt_12b4;                  /* 0x12B4: alternate pose entry array base address */
    u8 reserved_12b8[0x328];                 /* TODO: identify fields 0x12B8-0x15DF */
    s32 region_count_15e0;                   /* 0x15E0: active region handle count */
    AnimSceneRegionHandleSlot regions[1];    /* 0x15E4: region handle array */
    u8 reserved_15ec[0x10D04];               /* TODO: identify fields 0x15EC-0x122EF */
    f32 tick_accum_122f0;                    /* 0x122F0: fractional frame tick accumulator */
    u8 reserved_122f4[0xEC];                 /* TODO: identify fields 0x122F4-0x123DF */
    s32 current_level_123e0;                 /* 0x123E0: active loaded level index */
    s32 fade_index_123e4;                    /* 0x123E4: fade entry index in kRenderTable_0003 */
    s32 fade_mode_123e8;                     /* 0x123E8: fade mode (active for 1..3) */
    f32 fade_alpha_123ec;                    /* 0x123EC: current fade timer/alpha value */
    u8 reserved_123f0[0xC8];                 /* TODO: identify fields 0x123F0-0x124B7 */
    Vec3f avg_pos_124b8;                     /* 0x124B8: averaged active actor position */
    s32 avg_sector_124c4;                    /* 0x124C4: grid sector for avg_pos_124b8 */
} AnimSceneState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimSceneState, base_0c) == 0x0C, "AnimSceneState base_0c mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, table_38) == 0x38, "AnimSceneState table_38 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, table_68) == 0x68, "AnimSceneState table_68 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, table_6c) == 0x6C, "AnimSceneState table_6c mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, table_70) == 0x70, "AnimSceneState table_70 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, actors_e0) == 0xE0, "AnimSceneState actors_e0 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, actor_start_e4) == 0xE4, "AnimSceneState actor_start_e4 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, actor_end_e8) == 0xE8, "AnimSceneState actor_end_e8 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, count_8ec) == 0x8EC, "AnimSceneState count_8ec mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, count_af0) == 0xAF0, "AnimSceneState count_af0 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, obj_list_af4) == 0xAF4, "AnimSceneState obj_list_af4 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, obj_count_bf4) == 0xBF4, "AnimSceneState obj_count_bf4 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, actors_bf8) == 0xBF8, "AnimSceneState actors_bf8 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, count_df8) == 0xDF8, "AnimSceneState count_df8 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, pose_count_main_12a0) == 0x12A0, "AnimSceneState pose_count_main_12a0 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, pose_data_alt_12b4) == 0x12B4, "AnimSceneState pose_data_alt_12b4 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, region_count_15e0) == 0x15E0, "AnimSceneState region_count_15e0 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, regions) == 0x15E4, "AnimSceneState regions mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, tick_accum_122f0) == 0x122F0, "AnimSceneState tick_accum_122f0 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, current_level_123e0) == 0x123E0, "AnimSceneState current_level_123e0 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, fade_alpha_123ec) == 0x123EC, "AnimSceneState fade_alpha_123ec mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, avg_pos_124b8) == 0x124B8, "AnimSceneState avg_pos_124b8 mismatch");
STATIC_ASSERT(offsetof(AnimSceneState, avg_sector_124c4) == 0x124C4, "AnimSceneState avg_sector_124c4 mismatch");
#endif

#endif /* ANIM_SYSTEM_PART01_H */
