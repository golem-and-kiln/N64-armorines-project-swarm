#ifndef RENDER_GEOMETRY_MESH_PART02_H
#define RENDER_GEOMETRY_MESH_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_MESH_FLAG_SKIP_TARGET       0x00000001U
#define RENDER_MESH_FLAG_SHADOW_INIT       0x00000008U
#define RENDER_MESH_FLAG_SCENE_INIT        0x00000100U
#define RENDER_MESH_FLAG_SKIP_CULL         0x00000200U
#define RENDER_MESH_FLAG_LOCK_ANIM         0x00000400U
#define RENDER_MESH_FLAG_FREEZE_ORIENT     0x00001000U
#define RENDER_MESH_FLAG_ACTIVE            0x00002000U
#define RENDER_MESH_FLAG_HIT_TEST          0x00010000U
#define RENDER_MESH_FLAG_ROOT_MOTION       0x00020000U
#define RENDER_MESH_FLAG_ANIM_INFO         0x00040000U
#define RENDER_MESH_FLAG_ORIENT_LOCKED     0x00300000U

#define RENDER_MESH_EXT_FLAG_HIT_ACTIVE    0x00080000U
#define RENDER_MESH_EXT_FLAG_BLEND_FORCE   0x00800000U

#define RENDER_MESH_TRI_FLAG_LOCK_UP       0x0001U
#define RENDER_MESH_META_FLAG_TRIGGER      0x0100U

#define RENDER_MESH_SCENE_MODE_CUTSCENE    4
#define RENDER_MESH_ACTOR_KIND_STANDARD    1
#define RENDER_MESH_ACTOR_KIND_PLAYER      0x0BU
#define RENDER_MESH_ACTOR_KIND_SPECIAL_C   0x0C
#define RENDER_MESH_ACTOR_KIND_SPECIAL_E   0x0E
#define RENDER_MESH_ACTOR_KIND_LIMIT       0x10U

#define RENDER_MESH_ANIM_CACHE_TAG         4
#define RENDER_MESH_ANIM_INDEX_BYTES       0x18
#define RENDER_MESH_ANIM_WEIGHT_DEFAULT    10
#define RENDER_MESH_VEHICLE_TYPE_BASE      0x2B0CU
#define RENDER_MESH_VEHICLE_TYPE_COUNT     8U

#define RENDER_MESH_FX_PRIM_HIT            0x20U
#define RENDER_MESH_FX_SEC_ENTER           0x40U
#define RENDER_MESH_FX_SEC_LEAVE           0x80U
#define RENDER_MESH_FX_PRIM_SURFACE        0x200U

#define RENDER_MESH_SHORT_ANGLE_TO_RAD     9.5876726845745e-05f
#define RENDER_MESH_GROUND_SNAP_MAX_DELTA  51.19999694824219f
#define RENDER_MESH_ORIENT_FAST_SCALE      0.125f
#define RENDER_MESH_ORIENT_SLOW_SCALE      0.0375
#define RENDER_MESH_HERMITE_C3_BIAS        (-2.0)
#define RENDER_MESH_HERMITE_C2_BASE        3.0

/* Frame timing block overlaid on kCameraTable_0008. */
typedef struct RenderMeshTiming {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    f32 frame_step;  /* 0x04: frame delta scale */
} RenderMeshTiming;

STATIC_ASSERT(offsetof(RenderMeshTiming, frame_step) == 0x04U, "RenderMeshTiming frame_step mismatch");

/* Single-word pointer view for byte-array globals such as gRenderState_0085. */
typedef struct RenderMeshActorPtrSlot {
    void *actor;
} RenderMeshActorPtrSlot;

/* Per-actor animation playback slot (0x14 bytes, embedded at 0xE4 and 0xF8). */
typedef struct RenderMeshAnimSlot {
    f32 frame;          /* 0x00: current animation frame */
    s16 anim_id;        /* 0x04: active animation slot index (-1 if none) */
    s16 target_id;      /* 0x06: requested animation slot index */
    s16 frame_count;    /* 0x08: total frames in active animation */
    u8 loop_flag;       /* 0x0A: loop/pause flag set on cutscene tick */
    u8 dirty_flag;      /* 0x0B: pending animation update flag */
    s32 word_0c;        /* 0x0C: header parameter copied from animation slot 3 */
    void *cache_handle; /* 0x10: streamed animation buffer handle */
} RenderMeshAnimSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderMeshAnimSlot) == 0x14U, "RenderMeshAnimSlot size mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimSlot, anim_id) == 0x04U, "RenderMeshAnimSlot anim_id mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimSlot, target_id) == 0x06U, "RenderMeshAnimSlot target_id mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimSlot, frame_count) == 0x08U, "RenderMeshAnimSlot frame_count mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimSlot, loop_flag) == 0x0AU, "RenderMeshAnimSlot loop_flag mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimSlot, dirty_flag) == 0x0BU, "RenderMeshAnimSlot dirty_flag mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimSlot, word_0c) == 0x0CU, "RenderMeshAnimSlot word_0c mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimSlot, cache_handle) == 0x10U, "RenderMeshAnimSlot cache_handle mismatch");
#endif

/* Animation root-yaw header returned by SwarmOffsetTable_GetEntry(anim_table, 0). */
typedef struct RenderMeshAnimAngleHeader {
    u8 reserved_00[6]; /* TODO: identify fields 0x00-0x05 */
    u16 frame_count;   /* 0x06: total animation frames */
    s16 angles[1];     /* 0x08: packed yaw angle samples */
} RenderMeshAnimAngleHeader;

STATIC_ASSERT(offsetof(RenderMeshAnimAngleHeader, frame_count) == 0x06U,
              "RenderMeshAnimAngleHeader frame_count mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimAngleHeader, angles) == 0x08U,
              "RenderMeshAnimAngleHeader angles mismatch");

/* Animation blend header returned by RenderMesh_Update_0015. */
typedef struct RenderMeshAnimHeader {
    u16 blend_frames;  /* 0x00: blend duration in frames */
    u16 slot_02;       /* 0x02: header value copied to anim slot word_0c */
    u8 reserved_04;    /* TODO: identify byte at 0x04 */
    u8 blend_ease_in;  /* 0x05: Hermite ease-in tangent */
    u8 reserved_06;    /* TODO: identify byte at 0x06 */
    u8 blend_ease_out; /* 0x07: Hermite ease-out tangent */
} RenderMeshAnimHeader;

STATIC_ASSERT(sizeof(RenderMeshAnimHeader) == 0x08U, "RenderMeshAnimHeader size mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimHeader, slot_02) == 0x02U, "RenderMeshAnimHeader slot_02 mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimHeader, blend_ease_in) == 0x05U,
              "RenderMeshAnimHeader blend_ease_in mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimHeader, blend_ease_out) == 0x07U,
              "RenderMeshAnimHeader blend_ease_out mismatch");

/* Animation info key list returned by SwarmOffsetTable_GetEntry(info_table, 1). */
typedef struct RenderMeshAnimInfoList {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    s32 count;       /* 0x04: number of entries */
    s32 entries[1];  /* 0x08: animation ID array */
} RenderMeshAnimInfoList;

STATIC_ASSERT(offsetof(RenderMeshAnimInfoList, count) == 0x04U, "RenderMeshAnimInfoList count mismatch");
STATIC_ASSERT(offsetof(RenderMeshAnimInfoList, entries) == 0x08U, "RenderMeshAnimInfoList entries mismatch");

/* Per-group FX descriptor entry returned by SwarmOffsetTable_GetEntry(anim_table, 4). */
typedef struct RenderMeshFxGroupEntry {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    s32 fx_count;    /* 0x04: effect marker count */
    s32 fx_data[1];  /* 0x08: effect marker stream */
} RenderMeshFxGroupEntry;

STATIC_ASSERT(offsetof(RenderMeshFxGroupEntry, fx_count) == 0x04U, "RenderMeshFxGroupEntry fx_count mismatch");
STATIC_ASSERT(offsetof(RenderMeshFxGroupEntry, fx_data) == 0x08U, "RenderMeshFxGroupEntry fx_data mismatch");

/* Weighted animation selection pool passed to ActorFx_Stub_0074/Get_0075/Update_0076. */
typedef struct RenderMeshWeightedAnim {
    s16 anim_id;
    s16 weight;
} RenderMeshWeightedAnim;

typedef struct RenderMeshWeightedPool {
    s16 count;
    RenderMeshWeightedAnim entries[25];
    s16 end_sentinel;
} RenderMeshWeightedPool;

STATIC_ASSERT(sizeof(RenderMeshWeightedPool) == 0x68U, "RenderMeshWeightedPool size mismatch");

/* Per-frame lighting slot stored inline on RenderMeshActor at 0x120 (0x18-byte stride). */
typedef struct RenderMeshLightSlot {
    u32 words[6]; /* TODO: identify individual light words */
} RenderMeshLightSlot;

STATIC_ASSERT(sizeof(RenderMeshLightSlot) == 0x18U, "RenderMeshLightSlot size mismatch");

/* Static actor descriptor referenced by RenderMeshActor::desc. */
typedef struct RenderMeshActorDesc {
    s32 actor_kind; /* 0x00: actor class/kind */
} RenderMeshActorDesc;

/* Surface triangle referenced by RenderMeshActor::tri_10. */
typedef struct RenderMeshTriSurface {
    u16 surface_id_00; /* 0x00: surface identifier */
    u16 flags_02;      /* 0x02: surface flags (bit 0 locks orientation) */
} RenderMeshTriSurface;

STATIC_ASSERT(offsetof(RenderMeshTriSurface, flags_02) == 0x02U, "RenderMeshTriSurface flags_02 mismatch");

/* Surface metadata returned by RenderSet_Update_0012. */
typedef struct RenderMeshTriMeta {
    u8 reserved_00[0x54]; /* TODO: identify fields 0x00-0x53 */
    u16 flags_54;         /* 0x54: surface trigger flags */
} RenderMeshTriMeta;

STATIC_ASSERT(offsetof(RenderMeshTriMeta, flags_54) == 0x54U, "RenderMeshTriMeta flags_54 mismatch");

/* Hit/movement context referenced by RenderMeshSubObj180 or gRenderState_0098. */
typedef struct RenderMeshHitCtx {
    u32 reserved_00[2]; /* TODO: identify fields 0x00-0x07 */
    f32 slot_08;        /* 0x08: vertical step/clearance override */
} RenderMeshHitCtx;

STATIC_ASSERT(offsetof(RenderMeshHitCtx, slot_08) == 0x08U, "RenderMeshHitCtx slot_08 mismatch");

/* Sub-object attached at RenderMeshActor+0x180. */
typedef struct RenderMeshSubObj180 {
    u32 reserved_00[3];        /* TODO: identify fields 0x00-0x0B */
    RenderMeshHitCtx *hit_ctx; /* 0x0C: movement/collision hit context */
} RenderMeshSubObj180;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshSubObj180, hit_ctx) == 0x0CU, "RenderMeshSubObj180 hit_ctx mismatch");
#endif

/* Player slot table entry (0xD18 bytes) referenced via gRenderState_0109. */
typedef struct RenderMeshPlayerSlot {
    u8 primary_actor[0x2B0];              /* TODO: primary player actor storage */
    u8 secondary_actor[0xD18U - 0x2B0U]; /* TODO: secondary player actor storage */
} RenderMeshPlayerSlot;

STATIC_ASSERT(sizeof(RenderMeshPlayerSlot) == 0xD18U, "RenderMeshPlayerSlot size mismatch");
STATIC_ASSERT(offsetof(RenderMeshPlayerSlot, secondary_actor) == 0x2B0U,
              "RenderMeshPlayerSlot secondary_actor mismatch");

/* Scene registry fields accessed by mesh update routines. */
typedef struct RenderMeshSceneRegistry {
    s32 mode;                          /* 0x00: scene mode (4 = cutscene) */
    u32 reserved_04[4];                /* TODO: identify fields 0x04-0x13 */
    void *base_data_14;                /* 0x14: base data pointer for offset_table_40 */
    u32 reserved_18[10];               /* TODO: identify fields 0x18-0x3F */
    SwarmOffsetTable *offset_table_40; /* 0x40: scene entry offset table */
} RenderMeshSceneRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshSceneRegistry, base_data_14) == 0x14U,
              "RenderMeshSceneRegistry base_data_14 mismatch");
STATIC_ASSERT(offsetof(RenderMeshSceneRegistry, offset_table_40) == 0x40U,
              "RenderMeshSceneRegistry offset_table_40 mismatch");
#endif

/* Full mesh actor instance layout accessed by geometry_mesh_part02 functions. */
typedef struct RenderMeshActor {
    u8 active_type;                       /* 0x00: active entity marker */
    u8 reserved_01;                       /* TODO: identify byte at 0x01 */
    s16 type_id_02;                       /* 0x02: actor model/type table ID */
    Vec3f pos;                            /* 0x04: world position */
    RenderMeshTriSurface *tri_10;         /* 0x10: current floor/surface triangle */
    RenderMeshActorDesc *desc;            /* 0x14: static actor descriptor */
    Vec3f vel;                            /* 0x18: linear velocity */
    Vec3f accel_24;                       /* 0x24: linear acceleration */
    Vec3f ang_vel_30;                     /* 0x30: angular velocity */
    s32 word_3c;                          /* 0x3C: cleared on spawn */
    Vec3f scale;                          /* 0x40: actor scale */
    Quat4f orient_quat_4c;                /* 0x4C: orientation quaternion */
    f32 yaw;                              /* 0x5C: actor yaw angle */
    f32 height_offset_60;                 /* 0x60: vertical aim offset */
    Matrix4f transform_mtx;               /* 0x64: world transform matrix */
    s32 mtx_addr;                         /* 0xA4: fixed-point bone matrix table address */
    s32 prev_mtx_addr;                    /* 0xA8: previous bone matrix table address */
    s32 word_ac;                          /* 0xAC: cleared on spawn */
    s32 anim_info_rom_addr;               /* 0xB0: anim object info ROM offset */
    s32 anim_table_rom_addr;              /* 0xB4: animations index ROM offset */
    s32 geom_rom_addr;                    /* 0xB8: anim geometry ROM offset */
    s32 anim_info_rom_size;               /* 0xBC: anim object info byte size */
    u32 geom_rom_size;                    /* 0xC0: anim geometry byte size */
    u16 actor_type_c4;                    /* 0xC4: actor type ID */
    u16 anim_key_c6;                      /* 0xC6: animation lookup count */
    BBox3f bounds_c8;                     /* 0xC8: world bounding box */
    u32 status_flags;                     /* 0xE0: actor status bitflags */
    RenderMeshAnimSlot anim_slot_e4;      /* 0xE4: primary animation slot */
    RenderMeshAnimSlot blend_slot_f8;     /* 0xF8: previous/blending animation slot */
    u16 blend_duration_10c;               /* 0x10C: animation blend duration in frames */
    u16 reserved_10e;                     /* TODO: identify halfword at 0x10E */
    f32 blend_weight_110;                 /* 0x110: evaluated Hermite blend factor */
    f32 blend_elapsed_114;                /* 0x114: elapsed blend frames */
    u8 blend_ease_in_118;                 /* 0x118: blend ease-in parameter */
    u8 blend_ease_out_119;                /* 0x119: blend ease-out parameter */
    u8 reserved_11a;                      /* TODO: identify byte at 0x11A */
    u8 byte_11b;                          /* 0x11B: cleared on spawn */
    u32 reserved_11c;                     /* TODO: identify word at 0x11C */
    RenderMeshLightSlot frame_lights[2];  /* 0x120: double-buffered lighting slots */
    u32 world_evt_150[12];                /* 0x150: world-event sub-block */
    RenderMeshSubObj180 *sub_obj_180;     /* 0x180: attached movement sub-object */
    u8 reserved_184;                      /* TODO: identify byte at 0x184 */
    s8 byte_185;                          /* 0x185: reset to -1 on mesh load */
    u8 reserved_186[2];                   /* TODO: identify bytes 0x186-0x187 */
    u32 reserved_188;                     /* TODO: identify word at 0x188 */
    u32 flags_18c;                        /* 0x18C: extended render flags */
    u32 reserved_190[5];                  /* TODO: identify fields 0x190-0x1A3 */
    Vec3f vel_scale_1a4;                  /* 0x1A4: displacement scale vector */
    u32 reserved_1b0[3];                  /* TODO: identify fields 0x1B0-0x1BB */
    void *sub_obj_1bc;                    /* 0x1BC: cleared on spawn */
    u32 reserved_1c0[6];                  /* TODO: identify fields 0x1C0-0x1D7 */
    RenderMeshTriSurface *prev_tri_1d8;   /* 0x1D8: previous floor/surface triangle */
    u32 reserved_1dc[3];                  /* TODO: identify fields 0x1DC-0x1E7 */
    u8 cmd_state_1e8[0x34];               /* 0x1E8: command state block */
    u16 type_21c;                         /* 0x21C: entity subtype ID */
    s8 anim_index_21e;                    /* 0x21E: cached initial animation index */
    u8 reserved_21f;                      /* TODO: identify byte at 0x21F */
    u32 reserved_220[13];                 /* TODO: identify fields 0x220-0x253 */
    void (*render_cb)(void *actor, void *world_evt, void *draw_pkt); /* 0x254 */
    u32 reserved_258;                     /* TODO: identify word at 0x258 */
    void (*post_move_cb)(void *actor, void *world_evt, void *hit_ctx); /* 0x25C */
    u32 reserved_260;                     /* TODO: identify word at 0x260 */
    void (*pre_transform_cb)(void *actor, void *world_evt); /* 0x264 */
    u32 reserved_268[15];                 /* TODO: identify fields 0x268-0x2A3 */
    s32 word_2a4;                         /* 0x2A4: initialized to 2 on spawn */
    s32 tick_id_2a8;                      /* 0x2A8: shifted WorldObj_Get_0017 tick ID */
} RenderMeshActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderMeshActor, pos) == 0x04U, "RenderMeshActor pos mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, tri_10) == 0x10U, "RenderMeshActor tri_10 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, desc) == 0x14U, "RenderMeshActor desc mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, vel) == 0x18U, "RenderMeshActor vel mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, word_3c) == 0x3CU, "RenderMeshActor word_3c mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, scale) == 0x40U, "RenderMeshActor scale mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, orient_quat_4c) == 0x4CU, "RenderMeshActor orient_quat_4c mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, yaw) == 0x5CU, "RenderMeshActor yaw mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, transform_mtx) == 0x64U, "RenderMeshActor transform_mtx mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_info_rom_addr) == 0xB0U,
              "RenderMeshActor anim_info_rom_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_table_rom_addr) == 0xB4U,
              "RenderMeshActor anim_table_rom_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, geom_rom_addr) == 0xB8U, "RenderMeshActor geom_rom_addr mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_info_rom_size) == 0xBCU,
              "RenderMeshActor anim_info_rom_size mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, geom_rom_size) == 0xC0U, "RenderMeshActor geom_rom_size mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, actor_type_c4) == 0xC4U, "RenderMeshActor actor_type_c4 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_key_c6) == 0xC6U, "RenderMeshActor anim_key_c6 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, bounds_c8) == 0xC8U, "RenderMeshActor bounds_c8 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, status_flags) == 0xE0U, "RenderMeshActor status_flags mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_slot_e4) == 0xE4U, "RenderMeshActor anim_slot_e4 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, blend_slot_f8) == 0xF8U, "RenderMeshActor blend_slot_f8 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, blend_duration_10c) == 0x10CU,
              "RenderMeshActor blend_duration_10c mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, blend_weight_110) == 0x110U,
              "RenderMeshActor blend_weight_110 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, blend_elapsed_114) == 0x114U,
              "RenderMeshActor blend_elapsed_114 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, blend_ease_in_118) == 0x118U,
              "RenderMeshActor blend_ease_in_118 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, blend_ease_out_119) == 0x119U,
              "RenderMeshActor blend_ease_out_119 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, byte_11b) == 0x11BU, "RenderMeshActor byte_11b mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, frame_lights) == 0x120U, "RenderMeshActor frame_lights mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, world_evt_150) == 0x150U, "RenderMeshActor world_evt_150 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, sub_obj_180) == 0x180U, "RenderMeshActor sub_obj_180 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, byte_185) == 0x185U, "RenderMeshActor byte_185 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, flags_18c) == 0x18CU, "RenderMeshActor flags_18c mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, vel_scale_1a4) == 0x1A4U, "RenderMeshActor vel_scale_1a4 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, sub_obj_1bc) == 0x1BCU, "RenderMeshActor sub_obj_1bc mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, prev_tri_1d8) == 0x1D8U, "RenderMeshActor prev_tri_1d8 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, cmd_state_1e8) == 0x1E8U, "RenderMeshActor cmd_state_1e8 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, type_21c) == 0x21CU, "RenderMeshActor type_21c mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, anim_index_21e) == 0x21EU,
              "RenderMeshActor anim_index_21e mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, render_cb) == 0x254U, "RenderMeshActor render_cb mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, post_move_cb) == 0x25CU, "RenderMeshActor post_move_cb mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, pre_transform_cb) == 0x264U,
              "RenderMeshActor pre_transform_cb mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, word_2a4) == 0x2A4U, "RenderMeshActor word_2a4 mismatch");
STATIC_ASSERT(offsetof(RenderMeshActor, tick_id_2a8) == 0x2A8U, "RenderMeshActor tick_id_2a8 mismatch");
#endif

#endif /* RENDER_GEOMETRY_MESH_PART02_H */
