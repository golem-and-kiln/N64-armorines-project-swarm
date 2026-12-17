#ifndef WORLD_PFS_INIT_BLOCK_FILE_IO_H
#define WORLD_PFS_INIT_BLOCK_FILE_IO_H

#include "common.h"
#include "types/swarm_structs.h"

#define LEVEL_LOAD_PFS_ERR_NOPACK          1
#define LEVEL_LOAD_PFS_ERR_NEW_PACK        2
#define LEVEL_LOAD_PFS_ERR_INCONSISTENT    3
#define LEVEL_LOAD_PFS_ERR_CONTRFAIL       4
#define LEVEL_LOAD_PFS_ERR_INVALID         5
#define LEVEL_LOAD_PFS_ERR_BAD_DATA        6
#define LEVEL_LOAD_PFS_ERR_ID_FATAL        10
#define LEVEL_LOAD_PFS_ERR_DEVICE          11

#define LEVEL_LOAD_PFS_READ                0
#define LEVEL_LOAD_PFS_WRITE               1

#define LEVEL_LOAD_PFS_INITIALIZED         0x01
#define LEVEL_LOAD_PFS_CORRUPTED           0x02

#define LEVEL_LOAD_PFS_DIR_WRITTEN         0x02U

#define LEVEL_LOAD_PFS_EOF                 0x0001U
#define LEVEL_LOAD_PFS_PAGE_NOT_USED       0x0003U
#define LEVEL_LOAD_PFS_PAGE_HIGH_BIT       0x80U
#define LEVEL_LOAD_PFS_INVALID_BANK        0xFFU

#define LEVEL_LOAD_PFS_BLOCK_SIZE          32
#define LEVEL_LOAD_PFS_BLOCKS_PER_PAGE     8
#define LEVEL_LOAD_PFS_INODE_BLOCKS        8
#define LEVEL_LOAD_PFS_INODE_PAGES         128
#define LEVEL_LOAD_PFS_DIR_ENTRIES         16
#define LEVEL_LOAD_PFS_INODE_TABLE_START   8
#define LEVEL_LOAD_PFS_LABEL_SECTOR        7
#define LEVEL_LOAD_PFS_ID_SECTOR           1
#define LEVEL_LOAD_PFS_MAX_CONTROLLERS     4

#define LEVEL_LOAD_CONT_CARD_ON            0x01U
#define LEVEL_LOAD_CONT_CARD_PULL          0x02U
#define LEVEL_LOAD_CONT_ADDR_CRC_ER        0x04U
#define LEVEL_LOAD_CONT_ERR_MASK           0xC0U

#define LEVEL_LOAD_CONT_TX_SIZE            0x01U
#define LEVEL_LOAD_CONT_RX_SIZE            0x03U
#define LEVEL_LOAD_PIF_STATUS_SEND         0x01U
#define LEVEL_LOAD_PIF_SYNC_BYTE           0xFFU
#define LEVEL_LOAD_PIF_END_BYTE            0xFEU

#define LEVEL_LOAD_OS_MESG_BLOCK           1
#define LEVEL_LOAD_OS_READ                 0
#define LEVEL_LOAD_OS_WRITE                1
#define LEVEL_LOAD_PFS_PLUG_RETRIES        3

/* Opaque handle view for N64 OSMesgQueue pointers passed as 32-bit addresses. */
typedef struct LevelLoadMesgQueue {
    u32 queue_state; /* 0x00: opaque OSMesgQueue header word */
} LevelLoadMesgQueue;

/* 32-byte block view for sequential Controller Pak file read/write buffers. */
typedef struct LevelLoadPfsBlock {
    u8 bytes[32]; /* 0x00: 32-byte Controller Pak transfer block */
} LevelLoadPfsBlock;

STATIC_ASSERT(sizeof(LevelLoadPfsBlock) == 0x20U, "LevelLoadPfsBlock size mismatch");

/* N64 controller status response (OSContStatus). */
typedef struct LevelLoadContStatus {
    u16 type;   /* 0x00: controller device type */
    u8 status;  /* 0x02: controller and Controller Pak status flags */
    u8 err_no;  /* 0x03: SI/PIF communication error bits */
} LevelLoadContStatus;

STATIC_ASSERT(sizeof(LevelLoadContStatus) == 0x04U, "LevelLoadContStatus size mismatch");
STATIC_ASSERT(offsetof(LevelLoadContStatus, status) == 0x02U, "LevelLoadContStatus status mismatch");
STATIC_ASSERT(offsetof(LevelLoadContStatus, err_no) == 0x03U, "LevelLoadContStatus err_no mismatch");

/* 8-byte PIF RAM channel slot for controller status queries (__OSContRequesFormat). */
typedef struct LevelLoadPifContEntry {
    u8 lead_sync;  /* 0x00: leading sync byte (0xFF) */
    u8 tx_size;    /* 0x01: transmit byte count (1) */
    u8 rx_size;    /* 0x02: receive byte count (3) and error bits in bits 6-7 */
    u8 cmd;        /* 0x03: controller command opcode */
    u8 type_lo;    /* 0x04: low byte of controller type */
    u8 type_hi;    /* 0x05: high byte of controller type */
    u8 status;     /* 0x06: controller status byte */
    u8 trail_sync; /* 0x07: trailing sync byte (0xFF) */
} LevelLoadPifContEntry;

STATIC_ASSERT(sizeof(LevelLoadPifContEntry) == 0x08U, "LevelLoadPifContEntry size mismatch");

/* 64-byte PIF RAM packet buffer (gWorldState_0103). */
typedef union LevelLoadPifPayload {
    u8 bytes[60];
    LevelLoadPifContEntry entries[7];
} LevelLoadPifPayload;

typedef struct LevelLoadPifRam {
    LevelLoadPifPayload data; /* 0x00: PIF channel command/response stream */
    u32 pif_status;           /* 0x3C: PIF control/status word */
} LevelLoadPifRam;

STATIC_ASSERT(sizeof(LevelLoadPifRam) == 0x40U, "LevelLoadPifRam size mismatch");
STATIC_ASSERT(offsetof(LevelLoadPifRam, pif_status) == 0x3CU, "LevelLoadPifRam pif_status mismatch");

/* N64 Controller Pak (OSPfs) state structure. */
typedef struct LevelLoadPfs {
    s32 status;           /* 0x00: PFS status flags (bit 0 = initialized, bit 1 = corrupted) */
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
    u32 random;            /* 0x04: pseudo-random seed */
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
    u32 game_code;    /* 0x00: 4-byte game code */
    u16 company_code; /* 0x04: 2-byte company code */
    u16 start_page;   /* 0x06: first data page (high byte = bank, low byte = page) */
    u8 status;        /* 0x08: directory entry status flags */
    u8 reserved_09;   /* 0x09: reserved directory byte */
    u16 data_sum;     /* 0x0A: data checksum */
    u8 ext_name[4];   /* 0x0C: 4-byte file extension name */
    u8 game_name[16]; /* 0x10: 16-byte game/file note name */
} LevelLoadPfsDir;

STATIC_ASSERT(sizeof(LevelLoadPfsDir) == 0x20U, "LevelLoadPfsDir size mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfsDir, company_code) == 0x04U, "LevelLoadPfsDir company_code mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfsDir, start_page) == 0x06U, "LevelLoadPfsDir start_page mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfsDir, status) == 0x08U, "LevelLoadPfsDir status mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfsDir, data_sum) == 0x0AU, "LevelLoadPfsDir data_sum mismatch");

/* N64 Controller Pak 256-byte inode table page (128 halfword page links). */
typedef union LevelLoadPfsInode {
    u16 pages[128];
    u8 bytes[256];
} LevelLoadPfsInode;

STATIC_ASSERT(sizeof(LevelLoadPfsInode) == 0x100U, "LevelLoadPfsInode size mismatch");

/* Inode cache and cross-bank reference bitmap used by PFS consistency checker (__OSInodeCache). */
typedef struct LevelLoadPfsInodeCache {
    LevelLoadPfsInode inode; /* 0x000: cached inode table for `bank` */
    u8 bank;                 /* 0x100: currently cached bank index (0xFF = none) */
    u8 map[256];             /* 0x101: bitmask of banks referencing each (bank, page/4) bucket */
} LevelLoadPfsInodeCache;

STATIC_ASSERT(offsetof(LevelLoadPfsInodeCache, bank) == 0x100U, "LevelLoadPfsInodeCache bank mismatch");
STATIC_ASSERT(offsetof(LevelLoadPfsInodeCache, map) == 0x101U, "LevelLoadPfsInodeCache map mismatch");

#endif /* WORLD_PFS_INIT_BLOCK_FILE_IO_H */
