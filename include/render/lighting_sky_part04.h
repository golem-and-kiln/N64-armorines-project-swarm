#ifndef RENDER_LIGHTING_SKY_PART04_H
#define RENDER_LIGHTING_SKY_PART04_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_LIGHT_EVT_SET_FLAG       0x6A8
#define RENDER_LIGHT_EVT_SET_PARAM_634  0x6A9
#define RENDER_LIGHT_EVT_SET_PARAM_630  0x6AA

#define RENDER_LIGHT_FLASH_ALPHA        ((s8)-128)
#define RENDER_LIGHT_FLASH_R            50
#define RENDER_LIGHT_FLASH_G            50
#define RENDER_LIGHT_FLASH_B            75
#define RENDER_LIGHT_FLASH_PARAM        0
#define RENDER_LIGHT_FLASH_FADE_OUT     2

#define RENDER_LIGHT_FLASH_RANGE        450.0f
#define RENDER_LIGHT_BONE_EXPAND_SCALE  1.5f
#define RENDER_LIGHT_RADIUS_PAD         1.0f
#define RENDER_LIGHT_RADIUS_MULT        1.5

#define RENDER_LIGHT_FLAG_QUERY_ACTIVE  0x40000000U
#define RENDER_LIGHT_FLAG_SKIP_TYPE_64F 0x20000000U
#define RENDER_LIGHT_FLAG_ORIENT_MASK   0x00300000U
#define RENDER_LIGHT_ACTOR_TYPE_SKIP    0x064FU
#define RENDER_LIGHT_OWNER_FLAG_64      0x00000040U

#define RENDER_LIGHT_ACTOR_KIND_ATTACH  2U
#define RENDER_LIGHT_DESC_KIND_1        1
#define RENDER_LIGHT_DESC_KIND_4        4
#define RENDER_LIGHT_EVT_MODE_CHECK_00  7

#define RENDER_LIGHT_MAX_CANDIDATES     0x80
#define RENDER_LIGHT_BOX_CORNERS        8
#define RENDER_LIGHT_BOX_FACES          6
#define RENDER_LIGHT_QUAD_VERTS         4
#define RENDER_LIGHT_INFO_CACHE_TAG     4

/* Typed 32-bit slot wrapper for converting integer addresses in legacy signatures. */
typedef struct RenderLightIntSlot {
    s32 value;
} RenderLightIntSlot;

STATIC_ASSERT(sizeof(RenderLightIntSlot) == 0x04U, "RenderLightIntSlot size mismatch");

/* Indirect handle wrapper returned by Boot_Update_0003 and RenderMesh_Update_0064. */
typedef struct RenderLightModelHandle {
    SwarmOffsetTable *table;
} RenderLightModelHandle;

/* Event packet passed to RenderLight_Update_0044. */
typedef struct RenderLightEventMsg {
    RenderLightIntSlot *text_id_ptr; /* 0x00: optional pointer to camera message ID */
    s16 event_id;                    /* 0x04: event command ID */
    s16 sound_id;                    /* 0x06: optional sound effect ID */
} RenderLightEventMsg;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightEventMsg, event_id) == 0x04U, "RenderLightEventMsg event_id mismatch");
STATIC_ASSERT(offsetof(RenderLightEventMsg, sound_id) == 0x06U, "RenderLightEventMsg sound_id mismatch");
#endif

/* Descriptor block referenced by RenderLightActor::desc. */
typedef struct RenderLightActorDesc {
    s32 kind; /* 0x00: actor/object kind */
} RenderLightActorDesc;

STATIC_ASSERT(offsetof(RenderLightActorDesc, kind) == 0x00U, "RenderLightActorDesc kind mismatch");

/* N64 RSP 16.16 fixed-point pose matrix with integer translation at 0x18..0x1D. */
typedef struct RenderLightPoseMtx {
    u32 int_part[6];  /* 0x00: integer matrix rows */
    s16 tx;           /* 0x18: translation X */
    s16 ty;           /* 0x1A: translation Y */
    s16 tz;           /* 0x1C: translation Z */
    s16 tw;           /* 0x1E: translation W */
    u32 frac_part[8]; /* 0x20: fractional matrix rows */
} RenderLightPoseMtx;

STATIC_ASSERT(sizeof(RenderLightPoseMtx) == 0x40U, "RenderLightPoseMtx size mismatch");
STATIC_ASSERT(offsetof(RenderLightPoseMtx, tx) == 0x18U, "RenderLightPoseMtx tx mismatch");
STATIC_ASSERT(offsetof(RenderLightPoseMtx, ty) == 0x1AU, "RenderLightPoseMtx ty mismatch");
STATIC_ASSERT(offsetof(RenderLightPoseMtx, tz) == 0x1CU, "RenderLightPoseMtx tz mismatch");

/* Per-bone OBB metadata entry stored inside model geometry offset tables (0x70 bytes). */
typedef struct RenderLightBoneMeta {
    Vec3f local_corners[RENDER_LIGHT_BOX_CORNERS]; /* 0x00: local-space bounding box corners */
    f32 radius_60;                                 /* 0x60: bounding sphere radius */
    s8 next_node_64;                               /* 0x64: linked node index */
    u8 flags_65;                                   /* 0x65: bone/part flags */
    u16 reserved_66;                               /* 0x66: TODO */
    u32 reserved_68;                               /* 0x68: TODO */
    u32 group_mask_6c;                             /* 0x6C: active mesh group bitmask */
} RenderLightBoneMeta;

STATIC_ASSERT(sizeof(RenderLightBoneMeta) == 0x70U, "RenderLightBoneMeta size mismatch");
STATIC_ASSERT(offsetof(RenderLightBoneMeta, radius_60) == 0x60U, "RenderLightBoneMeta radius_60 mismatch");
STATIC_ASSERT(offsetof(RenderLightBoneMeta, flags_65) == 0x65U, "RenderLightBoneMeta flags_65 mismatch");
STATIC_ASSERT(offsetof(RenderLightBoneMeta, group_mask_6c) == 0x6CU, "RenderLightBoneMeta group_mask_6c mismatch");

/* Global hit/scratch state referenced by gAnimState_0031 during ray/probe queries. */
typedef struct RenderLightHitState {
    void *actor_00;                  /* 0x00: active actor excluded for mode 7 */
    u32 word_04;                     /* 0x04: TODO */
    Vec3f vec_08;                    /* 0x08: TODO */
    u32 word_14;                     /* 0x14: TODO */
    RenderLightBoneMeta bone_meta_18; /* 0x18: copied bone metadata (0x70 bytes) */
} RenderLightHitState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightHitState, word_04) == 0x04U, "RenderLightHitState word_04 mismatch");
STATIC_ASSERT(offsetof(RenderLightHitState, vec_08) == 0x08U, "RenderLightHitState vec_08 mismatch");
STATIC_ASSERT(offsetof(RenderLightHitState, word_14) == 0x14U, "RenderLightHitState word_14 mismatch");
STATIC_ASSERT(offsetof(RenderLightHitState, bone_meta_18) == 0x18U, "RenderLightHitState bone_meta_18 mismatch");
#endif

/* Actor/object instance participating in ray/lighting queries and camera flashes. */
typedef struct RenderLightActor {
    u8 kind_00;                        /* 0x00: actor kind tag */
    u8 reserved_01[3];                 /* 0x01: TODO */
    Vec3f pos;                         /* 0x04: world position */
    u32 reserved_10;                   /* 0x10: TODO */
    const RenderLightActorDesc *desc;  /* 0x14: static descriptor */
    u8 reserved_18[0x28];              /* 0x18: TODO */
    Vec3f scale;                       /* 0x40: actor scale vector */
    u8 reserved_4c[0x18];              /* 0x4C: TODO */
    Matrix4f transform_mtx;            /* 0x64: world transform matrix */
    RenderLightPoseMtx *pose_array;    /* 0xA4: per-bone pose matrix array */
    u32 reserved_a8[2];                /* 0xA8: TODO */
    s32 anim_info_rom_addr;            /* 0xB0: anim object info ROM offset */
    u32 reserved_b4[2];                /* 0xB4: TODO */
    s32 anim_info_rom_size;            /* 0xBC: anim object info byte size */
    u32 reserved_c0;                   /* 0xC0: TODO */
    u16 actor_type_c4;                 /* 0xC4: actor type identifier */
    u16 reserved_c6;                   /* 0xC6: TODO */
    BBox3f world_bbox;                 /* 0xC8: world-space bounding box */
    u32 flags_e0;                      /* 0xE0: capability/render flags */
    u8 reserved_e4[0x1C];              /* 0xE4: TODO */
    const u32 *flags_ptr_100;          /* 0x100: owner flags pointer */
    u8 reserved_104[0x10];             /* 0x104: TODO */
    struct RenderLightActor *owner_114; /* 0x114: parent/owner actor */
    u8 reserved_118[0x44];             /* 0x118: TODO */
    u32 group_mask_15c;                /* 0x15C: active mesh group bitmask */
    u8 reserved_160[0x414];            /* 0x160: TODO */
    void *camera;                      /* 0x574: player camera target */
    u8 reserved_578[0xB8];             /* 0x578: TODO */
    f32 param_630;                     /* 0x630: TODO */
    f32 param_634;                     /* 0x634: TODO */
    u8 reserved_638[0x164];            /* 0x638: TODO */
    s32 flag_79c;                      /* 0x79C: TODO */
} RenderLightActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightActor, pos) == 0x04U, "RenderLightActor pos mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, desc) == 0x14U, "RenderLightActor desc mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, scale) == 0x40U, "RenderLightActor scale mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, transform_mtx) == 0x64U, "RenderLightActor transform_mtx mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, pose_array) == 0xA4U, "RenderLightActor pose_array mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, anim_info_rom_addr) == 0xB0U,
              "RenderLightActor anim_info_rom_addr mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, anim_info_rom_size) == 0xBCU,
              "RenderLightActor anim_info_rom_size mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, actor_type_c4) == 0xC4U, "RenderLightActor actor_type_c4 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, world_bbox) == 0xC8U, "RenderLightActor world_bbox mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, flags_e0) == 0xE0U, "RenderLightActor flags_e0 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, flags_ptr_100) == 0x100U, "RenderLightActor flags_ptr_100 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, owner_114) == 0x114U, "RenderLightActor owner_114 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, group_mask_15c) == 0x15CU, "RenderLightActor group_mask_15c mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, camera) == 0x574U, "RenderLightActor camera mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, param_630) == 0x630U, "RenderLightActor param_630 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, param_634) == 0x634U, "RenderLightActor param_634 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, flag_79c) == 0x79CU, "RenderLightActor flag_79c mismatch");
#endif

/* Configuration descriptor referenced by RenderLightRayQuery::config. */
typedef struct RenderLightQueryConfig {
    s32 flags_00;    /* 0x00: query filter and capability flags */
    s8 mode_04;      /* 0x04: primary query mode */
    s8 alt_mode_05;  /* 0x05: alternate hit mode when AnimPose_Get_0158 is nonzero */
    u16 reserved_06; /* 0x06: TODO */
    u32 reserved_08[2]; /* 0x08: TODO */
    f32 float_10;    /* 0x10: parameter forwarded to RenderFx_Dispatch_0081 */
} RenderLightQueryConfig;

STATIC_ASSERT(offsetof(RenderLightQueryConfig, mode_04) == 0x04U, "RenderLightQueryConfig mode_04 mismatch");
STATIC_ASSERT(offsetof(RenderLightQueryConfig, alt_mode_05) == 0x05U, "RenderLightQueryConfig alt_mode_05 mismatch");
STATIC_ASSERT(offsetof(RenderLightQueryConfig, float_10) == 0x10U, "RenderLightQueryConfig float_10 mismatch");

/* Ray/probe query state passed through RenderLight_Update_0049 -> 0048 -> 0047. */
typedef struct RenderLightRayQuery {
    RenderLightActor *origin_obj;         /* 0x00: originating actor/object */
    const RenderLightQueryConfig *config; /* 0x04: query configuration */
    f32 min_t;                            /* 0x08: closest normalized hit distance */
    u8 reserved_0c[0x28];                 /* 0x0C: TODO */
    void *hit_sub_34;                     /* 0x34: &hit_state->vec_08 */
    void *hit_sub_38;                     /* 0x38: &hit_state->word_04 */
    void *hit_sub_3c;                     /* 0x3C: &hit_state->word_14 */
    s32 part_index_40;                    /* 0x40: hit bone/part index (-1 if whole box) */
    RenderLightHitState *hit_state_44;    /* 0x44: gAnimState_0031 snapshot */
    void *hit_actor_48;                   /* 0x48: hit target actor */
    Vec3f end_pos;                        /* 0x4C: ray end position */
    Vec3f dir;                            /* 0x58: ray direction vector */
} RenderLightRayQuery;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightRayQuery, min_t) == 0x08U, "RenderLightRayQuery min_t mismatch");
STATIC_ASSERT(offsetof(RenderLightRayQuery, hit_sub_34) == 0x34U, "RenderLightRayQuery hit_sub_34 mismatch");
STATIC_ASSERT(offsetof(RenderLightRayQuery, part_index_40) == 0x40U, "RenderLightRayQuery part_index_40 mismatch");
STATIC_ASSERT(offsetof(RenderLightRayQuery, hit_actor_48) == 0x48U, "RenderLightRayQuery hit_actor_48 mismatch");
STATIC_ASSERT(offsetof(RenderLightRayQuery, end_pos) == 0x4CU, "RenderLightRayQuery end_pos mismatch");
STATIC_ASSERT(offsetof(RenderLightRayQuery, dir) == 0x58U, "RenderLightRayQuery dir mismatch");
#endif

/* Subset of gSceneRegistry storing collidable/light-queryable actors. */
typedef struct RenderLightSceneRegistry {
    u8 reserved_00[0x8F0];                             /* 0x000: TODO */
    RenderLightActor *actors[RENDER_LIGHT_MAX_CANDIDATES]; /* 0x8F0: actor pointer list */
    s32 actor_count;                                   /* 0xAF0: active actor count */
} RenderLightSceneRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightSceneRegistry, actors) == 0x8F0U,
              "RenderLightSceneRegistry actors mismatch");
STATIC_ASSERT(offsetof(RenderLightSceneRegistry, actor_count) == 0xAF0U,
              "RenderLightSceneRegistry actor_count mismatch");
#endif

/* Subset of gWorldState_0093 controlling actor orientation probing. */
typedef struct RenderLightWorldState {
    u8 reserved_00[0x19]; /* 0x00: TODO */
    u8 disable_orient_19; /* 0x19: nonzero skips oriented probe path */
} RenderLightWorldState;

STATIC_ASSERT(offsetof(RenderLightWorldState, disable_orient_19) == 0x19U,
              "RenderLightWorldState disable_orient_19 mismatch");

/* Scratch block (0x30 bytes) passed to RenderLight_Update_0034 / 0032. */
typedef struct RenderLightProbeCtx {
    u32 words[12];
} RenderLightProbeCtx;

STATIC_ASSERT(sizeof(RenderLightProbeCtx) == 0x30U, "RenderLightProbeCtx size mismatch");

/* Candidate entry sorted by hit distance in RenderLight_Update_0049. */
typedef struct RenderLightSortEntry {
    RenderLightActor *actor;
    f32 dist;
} RenderLightSortEntry;

/* Face definition for OBB ray intersection in RenderLight_Dispatch_0047. */
typedef struct RenderLightBoxFaceSpec {
    u8 quad_indices[RENDER_LIGHT_QUAD_VERTS];
    u8 normal_pos_idx;
    u8 normal_neg_idx;
} RenderLightBoxFaceSpec;

#endif /* RENDER_LIGHTING_SKY_PART04_H */
