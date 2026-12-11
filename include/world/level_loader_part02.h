#ifndef WORLD_LEVEL_LOADER_PART02_H
#define WORLD_LEVEL_LOADER_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

#define LEVEL_LOAD_PFS_ERR_NOPACK          1
#define LEVEL_LOAD_PFS_ERR_NEW_PACK        2
#define LEVEL_LOAD_PFS_ERR_INCONSISTENT    3
#define LEVEL_LOAD_PFS_ERR_INVALID         5
#define LEVEL_LOAD_PFS_ERR_ID_FATAL        10
#define LEVEL_LOAD_PFS_ERR_DEVICE          11

#define LEVEL_LOAD_PFS_READ                0
#define LEVEL_LOAD_PFS_WRITE               1

#define LEVEL_LOAD_PFS_BLOCK_SIZE          32
#define LEVEL_LOAD_PFS_ID_HALFWORDS        14
#define LEVEL_LOAD_PFS_MAX_BANKS           62
#define LEVEL_LOAD_PFS_BANK_TAG_BIT        0x80U
#define LEVEL_LOAD_PFS_BANK_SELECT_ADDR    0x0400
#define LEVEL_LOAD_PFS_INODE_BLOCKS        8
#define LEVEL_LOAD_PFS_INODE_PAGES         128
#define LEVEL_LOAD_PFS_DIR_ENTRIES         16
#define LEVEL_LOAD_PFS_INODE_TABLE_START   8
#define LEVEL_LOAD_PFS_LABEL_SECTOR        7
#define LEVEL_LOAD_PFS_ID_SECTOR_COUNT     4
#define LEVEL_LOAD_PFS_GAME_NAME_LEN       16
#define LEVEL_LOAD_PFS_EXT_NAME_LEN        4

#define LEVEL_LOAD_CART_OBJECTS_IDX        0
#define LEVEL_LOAD_CART_INTELLIGENCE_IDX   1
#define LEVEL_LOAD_CART_OBJECT_TYPES_IDX   2
#define LEVEL_LOAD_CART_TEX_SETS_IDX       3
#define LEVEL_LOAD_CART_PARTICLES_IDX      4
#define LEVEL_LOAD_CART_LEVELS_IDX         5
#define LEVEL_LOAD_CART_BANK_A_IDX         6
#define LEVEL_LOAD_CART_BANK_B_IDX         7
#define LEVEL_LOAD_CART_BINARIES_IDX       9
#define LEVEL_LOAD_CART_OBJ_TYPES_ALT_IDX  10
#define LEVEL_LOAD_CART_SWOOSHES_IDX       11
#define LEVEL_LOAD_CART_DYN_LIGHTS_IDX     12
#define LEVEL_LOAD_CART_CURVES_IDX         13
#define LEVEL_LOAD_CART_RUMBLES_IDX        14
#define LEVEL_LOAD_CART_RUMBLE_TYPES_IDX   15
#define LEVEL_LOAD_CART_GRAPHICSET_IDX     16
#define LEVEL_LOAD_CART_GRAPHICSET_TYPE    17
#define LEVEL_LOAD_CART_CINEMAS_IDX        18
#define LEVEL_LOAD_CART_LINK_GROUPS_IDX    19

#define LEVEL_LOAD_SPECIAL_OBJ_ID          0x0CE6
#define LEVEL_LOAD_OBJ_INDEX_BYTES         0x18
#define LEVEL_LOAD_LIGHT_DIR_SCALE         127.0f
#define LEVEL_LOAD_DEFAULT_SCALE           1.0f

/* Generic signed 32-bit word view for global buffer arrays. */
typedef struct LevelLoadWordSlot {
    s32 value; /* 0x00: signed 32-bit flag or scalar */
} LevelLoadWordSlot;

/* Generic byte buffer view for address-passed byte arrays. */
typedef struct LevelLoadByteBuf {
    u8 bytes[32]; /* 0x00: raw byte buffer */
} LevelLoadByteBuf;

/* Resource handle returned by Boot_Update_0003 / Boot_Update_0026. */
typedef struct LevelLoadResourceHandle {
    void *data; /* 0x00: loaded resource payload or SwarmOffsetTable */
} LevelLoadResourceHandle;

/* N64 Controller Pak (OSPfs) state structure. */
typedef struct LevelLoadPfs {
    s32 status;           /* 0x00: PFS status flags */
    s32 queue;            /* 0x04: SI message queue handle */
    s32 channel;          /* 0x08: controller port channel */
    u8 id[32];            /* 0x0C: cached 32-byte pack ID block */
    u8 label[32];         /* 0x2C: 32-byte pack label from sector 7 */
    s32 version;          /* 0x4C: pack format version */
    s32 dir_size;         /* 0x50: number of directory slots (16) */
    s32 inode_table;      /* 0x54: primary inode table starting sector */
    s32 minode_table;     /* 0x58: backup inode table starting sector */
    s32 dir_table;        /* 0x5C: directory table starting sector */
    s32 inode_start_page; /* 0x60: first data page index */
    u8 banks;             /* 0x64: number of detected RAM banks */
    u8 activebank;        /* 0x65: currently selected bank index */
} LevelLoadPfs;

STATIC_ASSERT(offsetof(LevelLoadPfs, id) == 0x0CU, "LevelLoadPfs id mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfs, label) == 0x2CU, "LevelLoadPfs label mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfs, version) == 0x4CU, "LevelLoadPfs version mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfs, dir_size) == 0x50U, "LevelLoadPfs dir_size mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfs, inode_table) == 0x54U, "LevelLoadPfs inode_table mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfs, minode_table) == 0x58U, "LevelLoadPfs minode_table mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfs, dir_table) == 0x5CU, "LevelLoadPfs dir_table mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfs, inode_start_page) == 0x60U, "LevelLoadPfs inode_start_page mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfs, banks) == 0x64U, "LevelLoadPfs banks mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfs, activebank) == 0x65U, "LevelLoadPfs activebank mismatch");

/* N64 Controller Pak 32-byte ID sector layout (OSPackId). */
typedef struct LevelLoadPackIdFields {
    u32 repaired;          /* 0x00: repair marker word (-1 when repaired) */
    u32 random;            /* 0x04: pseudo-random seed (SR register snapshot) */
    u32 serial_mid_0;      /* 0x08: upper 32 bits of mid serial */
    u32 serial_mid_1;      /* 0x0C: lower 32 bits of mid serial */
    u32 serial_low_0;      /* 0x10: upper 32 bits of low serial */
    u32 serial_low_1;      /* 0x14: lower 32 bits of low serial */
    u16 device_id;         /* 0x18: device capability bits (bit 0 = RAM present) */
    u8 banks;              /* 0x1A: bank count */
    u8 version;            /* 0x1B: pack format version */
    u16 checksum;          /* 0x1C: sum of first 14 halfwords */
    u16 inverted_checksum; /* 0x1E: sum of bitwise-inverted first 14 halfwords */
} LevelLoadPackIdFields;

typedef union LevelLoadPackId {
    LevelLoadPackIdFields fields;
    u8 bytes[32];
    u16 halfwords[16];
} LevelLoadPackId;

STATIC_ASSERT(sizeof(LevelLoadPackId) == 0x20U, "LevelLoadPackId size mismatch");
STATIC_ASSERT(offsetof(LevelLoadPackIdFields, device_id) == 0x18U, "LevelLoadPackId device_id mismatch");
STATIC_ASSERT(offsetof(LevelLoadPackIdFields, banks) == 0x1AU, "LevelLoadPackId banks mismatch");
STATIC_ASSERT(offsetof(LevelLoadPackIdFields, version) == 0x1BU, "LevelLoadPackId version mismatch");
STATIC_ASSERT(offsetof(LevelLoadPackIdFields, checksum) == 0x1CU, "LevelLoadPackId checksum mismatch");
STATIC_ASSERT(offsetof(LevelLoadPackIdFields, inverted_checksum) == 0x1EU, "LevelLoadPackId inverted_checksum mismatch");

/* N64 Controller Pak 32-byte directory entry (OSPfsDir). */
typedef struct LevelLoadPfsDir {
    u32 game_code;     /* 0x00: 4-byte game code */
    u16 company_code;  /* 0x04: 2-byte company code */
    u16 start_page;    /* 0x06: first data page */
    u8 status;         /* 0x08: directory entry status */
    u8 reserved_09;    /* 0x09: reserved directory byte */
    u16 data_sum;      /* 0x0A: data checksum */
    u8 ext_name[4];    /* 0x0C: 4-byte file extension name */
    u8 game_name[16];  /* 0x10: 16-byte game/file note name */
} LevelLoadPfsDir;

STATIC_ASSERT(sizeof(LevelLoadPfsDir) == 0x20U, "LevelLoadPfsDir size mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfsDir, company_code) == 0x04U, "LevelLoadPfsDir company_code mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfsDir, ext_name) == 0x0CU, "LevelLoadPfsDir ext_name mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfsDir, game_name) == 0x10U, "LevelLoadPfsDir game_name mismatch");

/* N64 Controller Pak 256-byte inode table page (8 x 32-byte sectors). */
typedef union LevelLoadPfsInode {
    u8 bytes[256];
    u8 blocks[8][32];
} LevelLoadPfsInode;

STATIC_ASSERT(sizeof(LevelLoadPfsInode) == 0x100U, "LevelLoadPfsInode size mismatch");

/* Per-frame matrix ring allocator header initialized by LevelLoad_Update_0023. */
typedef struct LevelLoadMtxPool {
    u32 base_addr; /* 0x00: base address of 0x40-byte N64 matrix buffer */
    s32 capacity;  /* 0x04: per-frame matrix capacity (total_count / 2) */
} LevelLoadMtxPool;

STATIC_ASSERT(sizeof(LevelLoadMtxPool) == 0x08U, "LevelLoadMtxPool size mismatch");
STATIC_ASSERT(offsetof(LevelLoadMtxPool, capacity) == 0x04U, "LevelLoadMtxPool capacity mismatch");

/* Active level lighting/environment config block referenced by config_12288. */
typedef struct LevelLoadEnvConfig {
    u8 reserved_00[0x0AU]; /* TODO: identify config fields 0x00-0x09 */
    u8 diffuse_rgb[3];     /* 0x0A: directional diffuse light RGB color */
    u8 ambient_rgb[3];     /* 0x0D: ambient light RGB color */
    u8 flags_10;           /* 0x10: environment flag bits */
    s8 light_dir[3];       /* 0x11: signed directional light vector (x, y, z) */
} LevelLoadEnvConfig;

STATIC_ASSERT(offsetof(LevelLoadEnvConfig, diffuse_rgb) == 0x0AU, "LevelLoadEnvConfig diffuse_rgb mismatch");
STATIC_ASSERT(offsetof(LevelLoadEnvConfig, ambient_rgb) == 0x0DU, "LevelLoadEnvConfig ambient_rgb mismatch");
STATIC_ASSERT(offsetof(LevelLoadEnvConfig, light_dir) == 0x11U, "LevelLoadEnvConfig light_dir mismatch");

/* N64 Lights1 default lighting structure (ambient + 1 directional light). */
typedef struct LevelLoadDefaultLight {
    u8 ambient_col[3];       /* 0x00: ambient light RGB */
    u8 ambient_alpha;        /* 0x03: ambient alignment byte */
    u8 ambient_col_copy[3];  /* 0x04: mirrored ambient RGB (kWorldTable_0002 in ROM) */
    u8 ambient_alpha_copy;   /* 0x07: mirrored ambient alignment byte */
    u8 diffuse_col[3];       /* 0x08: directional diffuse light RGB */
    u8 diffuse_alpha;        /* 0x0B: diffuse alignment byte */
    u8 diffuse_col_copy[3];  /* 0x0C: mirrored diffuse RGB (kWorldTable_0003 in ROM) */
    u8 diffuse_alpha_copy;   /* 0x0F: mirrored diffuse alignment byte */
    s8 dir[3];               /* 0x10: directional light vector (kWorldTable_0004 in ROM) */
    s8 dir_align;            /* 0x13: direction alignment byte */
    u32 trailing_word;       /* 0x14: trailing zero word */
} LevelLoadDefaultLight;

STATIC_ASSERT(sizeof(LevelLoadDefaultLight) == 0x18U, "LevelLoadDefaultLight size mismatch");
STATIC_ASSERT(offsetof(LevelLoadDefaultLight, diffuse_col) == 0x08U, "LevelLoadDefaultLight diffuse_col mismatch");
STATIC_ASSERT(offsetof(LevelLoadDefaultLight, dir) == 0x10U, "LevelLoadDefaultLight dir mismatch");

/* 7-word geometry entry copied into LevelLoadInitContext::cached_geom_1249c. */
typedef struct LevelLoadGeomEntry {
    u32 word_00; /* 0x00: geometry header word 0 */
    u32 word_04; /* 0x04: geometry header word 1 */
    u32 word_08; /* 0x08: geometry header word 2 (cleared if object 0xCE6 missing) */
    u32 word_0c; /* 0x0C: geometry header word 3 */
    u32 word_10; /* 0x10: geometry header word 4 */
    u32 word_14; /* 0x14: geometry header word 5 */
    u32 word_18; /* 0x18: geometry header word 6 */
} LevelLoadGeomEntry;

STATIC_ASSERT(sizeof(LevelLoadGeomEntry) == 0x1CU, "LevelLoadGeomEntry size mismatch");

/* Main level loader context initialized in LevelLoad_Update_0024 and updated in LevelLoad_Update_0025. */
typedef struct LevelLoadInitContext {
    s32 slot_00;                         /* 0x0000: cleared to 0 on level loader init */
    s32 slot_04;                         /* 0x0004: cleared to 0 on level loader init */
    s32 slot_08;                         /* 0x0008: cleared to 0 on level loader init */
    s32 levels_rom_0c;                   /* 0x000C: ROM base address of "levels index" */
    s32 tex_sets_rom_10;                 /* 0x0010: ROM base address of "texture sets index" */
    s32 objects_rom_14;                  /* 0x0014: ROM base address of "objects index" */
    s32 binaries_rom_18;                 /* 0x0018: ROM base address of "binaries index" */
    s32 graphicset_rom_1c;               /* 0x001C: ROM base address of "graphicset index" */
    u32 reserved_20;                     /* TODO: identify word at 0x0020 */
    s32 cinemas_rom_24;                  /* 0x0024: ROM base address of "Cinemas index" */
    s32 slot_28;                         /* 0x0028: ROM base of cartridge chunk 6 */
    s32 slot_2c;                         /* 0x002C: ROM base of cartridge chunk 7 */
    u32 slot_30;                         /* 0x0030: byte size of cartridge chunk 6 */
    u32 slot_34;                         /* 0x0034: byte size of cartridge chunk 7 */
    void *levels_index_38;               /* 0x0038: loaded "levels index" offset table */
    void *tex_sets_index_3c;             /* 0x003C: loaded "texture sets index" offset table */
    void *objects_index_40;              /* 0x0040: loaded "objects index" offset table */
    void *binaries_index_44;             /* 0x0044: loaded "binaries index" offset table */
    void *graphicset_index_48;           /* 0x0048: loaded "graphicset index" offset table */
    u8 reserved_4c[0x10U];               /* TODO: identify fields 0x004C-0x005B */
    void *particle_swooshes_5c;          /* 0x005C: loaded "particle swooshes" data */
    void *cinemas_index_60;              /* 0x0060: loaded "Cinemas index" offset table */
    void *intelligence_64;               /* 0x0064: loaded "intelligence" data */
    u32 reserved_68;                     /* TODO: identify word at 0x0068 */
    void *boot_buf_6c;                   /* 0x006C: points to gBootState_0046 */
    void *boot_buf_70;                   /* 0x0070: points to gBootState_0045 */
    void *object_types_74;               /* 0x0074: loaded "object types" (chunk 2) data */
    void *object_types_alt_78;           /* 0x0078: loaded "object types" (chunk 10) data */
    void *graphicset_type_7c;            /* 0x007C: loaded "graphicset type" data */
    void *dynamic_lights_80;             /* 0x0080: loaded "dynamic lights" data */
    void *curves_84;                     /* 0x0084: loaded "curves" data */
    void *rumble_types_88;               /* 0x0088: loaded "rumble types" data */
    void *rumbles_8c;                    /* 0x008C: loaded "rumbles" data */
    void *link_group_types_90;           /* 0x0090: loaded "link group types" data */
    void *particle_effects_handle_94;    /* 0x0094: resource handle for "particle effects" */
    u8 reserved_98[0x121F0U];            /* TODO: identify fields 0x0098-0x12287 */
    const LevelLoadEnvConfig *config_12288; /* 0x12288: active level lighting/config block */
    Vec3s light_dir_1228c;               /* 0x1228C: normalized directional light (scale 127) */
    u8 reserved_12292[0x4AU];            /* TODO: identify fields 0x12292-0x122DB */
    s32 slot_122dc;                      /* 0x122DC: cleared to 0 on level loader init */
    Vec3f vec_122e0;                     /* 0x122E0: cleared to (0, 0, 0) on init */
    f32 scale_122ec;                     /* 0x122EC: initialized to 1.0f */
    f32 tick_accum_122f0;                /* 0x122F0: cleared to 0.0f on init */
    u8 reserved_122f4[0xECU];            /* TODO: identify fields 0x122F4-0x123DF */
    s32 current_area_id_123e0;           /* 0x123E0: initialized to -1 */
    u8 reserved_123e4[0xB8U];            /* TODO: identify fields 0x123E4-0x1249B */
    LevelLoadGeomEntry cached_geom_1249c; /* 0x1249C: cached geometry entry for object 0xCE6 */
    u8 reserved_124b8[0x14U];            /* TODO: identify fields 0x124B8-0x124CB */
    s32 slot_124cc;                      /* 0x124CC: cleared to 0 on level loader init */
} LevelLoadInitContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(LevelLoadInitContext, levels_index_38) == 0x0038U,
              "LevelLoadInitContext levels_index_38 mismatch");
STATIC_ASSERT(offsetof(LevelLoadInitContext, particle_swooshes_5c) == 0x005CU,
              "LevelLoadInitContext particle_swooshes_5c mismatch");
STATIC_ASSERT(offsetof(LevelLoadInitContext, boot_buf_6c) == 0x006CU,
              "LevelLoadInitContext boot_buf_6c mismatch");
STATIC_ASSERT(offsetof(LevelLoadInitContext, particle_effects_handle_94) == 0x0094U,
              "LevelLoadInitContext particle_effects_handle_94 mismatch");
STATIC_ASSERT(offsetof(LevelLoadInitContext, config_12288) == 0x12288U,
              "LevelLoadInitContext config_12288 mismatch");
STATIC_ASSERT(offsetof(LevelLoadInitContext, light_dir_1228c) == 0x1228CU,
              "LevelLoadInitContext light_dir_1228c mismatch");
STATIC_ASSERT(offsetof(LevelLoadInitContext, slot_122dc) == 0x122DCU,
              "LevelLoadInitContext slot_122dc mismatch");
STATIC_ASSERT(offsetof(LevelLoadInitContext, vec_122e0) == 0x122E0U,
              "LevelLoadInitContext vec_122e0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadInitContext, scale_122ec) == 0x122ECU,
              "LevelLoadInitContext scale_122ec mismatch");
STATIC_ASSERT(offsetof(LevelLoadInitContext, tick_accum_122f0) == 0x122F0U,
              "LevelLoadInitContext tick_accum_122f0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadInitContext, current_area_id_123e0) == 0x123E0U,
              "LevelLoadInitContext current_area_id_123e0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadInitContext, cached_geom_1249c) == 0x1249CU,
              "LevelLoadInitContext cached_geom_1249c mismatch");
STATIC_ASSERT(offsetof(LevelLoadInitContext, slot_124cc) == 0x124CCU,
              "LevelLoadInitContext slot_124cc mismatch");
#endif

#endif /* WORLD_LEVEL_LOADER_PART02_H */
