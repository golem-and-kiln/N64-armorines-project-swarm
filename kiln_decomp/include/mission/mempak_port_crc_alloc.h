#ifndef MISSION_MEMPAK_PORT_CRC_ALLOC_H
#define MISSION_MEMPAK_PORT_CRC_ALLOC_H

#include "common.h"
#include "types/swarm_structs.h"

#define MISSION_PAK_PORT_COUNT        4
#define MISSION_PAK_TYPE_MEMPAK       3
#define MISSION_PAK_ERR_NO_PAK        (-2)
#define MISSION_PAK_ERR_INCONSISTENT  (-4)

#define MISSION_PAK_CHARSET_LEN       0x42U
#define MISSION_PAK_INVALID_CHAR      0x7EU
#define MISSION_PAK_CRC32_POLY        0xEDB88320U
#define MISSION_PAK_CRC32_TABLE_SIZE  256U

#define MISSION_PFS_STATUS_INITIALIZED 0x01
#define MISSION_PFS_READ               0
#define MISSION_PFS_WRITE              1
#define MISSION_PFS_EOF                1U
#define MISSION_PFS_PAGE_NOT_USED      3U

#define MISSION_PFS_ERR_NEW_PACK       2
#define MISSION_PFS_ERR_INCONSISTENT   3
#define MISSION_PFS_ERR_INVALID        5
#define MISSION_PFS_ERR_DATA_FULL      7
#define MISSION_PFS_ERR_DIR_FULL       8
#define MISSION_PFS_ERR_EXIST          9

#define MISSION_PFS_BLOCK_SIZE         32
#define MISSION_PFS_BLOCKS_PER_PAGE    8
#define MISSION_PFS_PAGE_SIZE          256
#define MISSION_PFS_PAGE_SHIFT         8
#define MISSION_PFS_INODE_PAGES        128
#define MISSION_PFS_GAME_NAME_LEN      16
#define MISSION_PFS_EXT_NAME_LEN       4

/* Single 32-bit signed word slot overlaid on global byte buffers. */
typedef struct MissionPakWordSlot {
    s32 value; /* 0x00: 32-bit integer value */
} MissionPakWordSlot;

STATIC_ASSERT(sizeof(MissionPakWordSlot) == 0x04U, "MissionPakWordSlot size mismatch");

/* Typed byte buffer view for integer-addressed memory regions. */
typedef struct MissionPakByteBuffer {
    u8 bytes[1]; /* 0x00: raw byte payload */
} MissionPakByteBuffer;

/* 4-byte strided controller status error slot matching OSContStatus.errno stride. */
typedef struct MissionPakContErrorSlot {
    u8 error_code;     /* 0x00: controller status error byte */
    u8 reserved_01[3]; /* 0x01: remaining bytes to next controller status entry */
} MissionPakContErrorSlot;

STATIC_ASSERT(sizeof(MissionPakContErrorSlot) == 0x04U, "MissionPakContErrorSlot size mismatch");

/* Opaque 0x68-byte libultra OSPfs handle storage. */
typedef struct MissionPakHandleStorage {
    u8 state_bytes[0x68]; /* 0x00: libultra OSPfs state bytes */
} MissionPakHandleStorage;

STATIC_ASSERT(sizeof(MissionPakHandleStorage) == 0x68U, "MissionPakHandleStorage size mismatch");

/* Per-controller 0x70-byte Rumble Pak probe state and embedded OSPfs handle. */
typedef struct MissionPakRumbleSlot {
    u8 detected;                 /* 0x00: nonzero when Rumble Pak init succeeded */
    u8 reserved_01[7];           /* 0x01: alignment bytes before OSPfs handle */
    MissionPakHandleStorage pfs; /* 0x08: 0x68-byte Rumble Pak OSPfs handle */
} MissionPakRumbleSlot;

STATIC_ASSERT(sizeof(MissionPakRumbleSlot) == 0x70U, "MissionPakRumbleSlot size mismatch");
STATIC_ASSERT(offsetof(MissionPakRumbleSlot, pfs) == 0x08U, "MissionPakRumbleSlot pfs mismatch");

/* N64 Controller Pak (OSPfs) state handle. */
typedef struct MissionPfs {
    s32 status;           /* 0x00: PFS status bitfield (bit 0 = initialized) */
    s32 queue;            /* 0x04: SI message queue handle */
    s32 channel;          /* 0x08: controller channel index */
    u8 id[32];            /* 0x0C: cached 32-byte pack ID block */
    u8 label[32];         /* 0x2C: cached 32-byte pack label */
    s32 version;          /* 0x4C: pack format version */
    s32 dir_size;         /* 0x50: maximum number of directory entries */
    s32 inode_table;      /* 0x54: primary inode table sector */
    s32 minode_table;     /* 0x58: backup inode table sector */
    s32 dir_table;        /* 0x5C: directory table starting sector */
    s32 inode_start_page; /* 0x60: first allocatable data page index */
    u8 banks;             /* 0x64: number of RAM banks on pack */
    u8 activebank;        /* 0x65: currently selected RAM bank */
} MissionPfs;

STATIC_ASSERT(offsetof(MissionPfs, queue) == 0x04U, "MissionPfs queue mismatch");
STATIC_ASSERT(offsetof(MissionPfs, channel) == 0x08U, "MissionPfs channel mismatch");
STATIC_ASSERT(offsetof(MissionPfs, dir_table) == 0x5CU, "MissionPfs dir_table mismatch");
STATIC_ASSERT(offsetof(MissionPfs, inode_start_page) == 0x60U, "MissionPfs inode_start_page mismatch");
STATIC_ASSERT(offsetof(MissionPfs, banks) == 0x64U, "MissionPfs banks mismatch");
STATIC_ASSERT(offsetof(MissionPfs, activebank) == 0x65U, "MissionPfs activebank mismatch");

/* N64 Controller Pak 32-byte directory entry. */
typedef struct MissionPfsDir {
    u32 game_code;                           /* 0x00: 4-byte game code */
    u16 company_code;                        /* 0x04: 2-byte company code */
    u16 start_page;                          /* 0x06: packed bank (high byte) and start page (low byte) */
    u8 status;                               /* 0x08: directory entry status flags */
    u8 dir_reserve_09;                       /* 0x09: OSPfsDir reserved directory byte cleared to 0 on creation */
    u16 data_sum;                            /* 0x0A: stored file data checksum */
    u8 ext_name[MISSION_PFS_EXT_NAME_LEN];   /* 0x0C: 4-byte file extension name */
    u8 game_name[MISSION_PFS_GAME_NAME_LEN]; /* 0x10: 16-byte note name */
} MissionPfsDir;

STATIC_ASSERT(sizeof(MissionPfsDir) == 0x20U, "MissionPfsDir size mismatch");
STATIC_ASSERT(offsetof(MissionPfsDir, company_code) == 0x04U, "MissionPfsDir company_code mismatch");
STATIC_ASSERT(offsetof(MissionPfsDir, start_page) == 0x06U, "MissionPfsDir start_page mismatch");
STATIC_ASSERT(offsetof(MissionPfsDir, status) == 0x08U, "MissionPfsDir status mismatch");
STATIC_ASSERT(offsetof(MissionPfsDir, data_sum) == 0x0AU, "MissionPfsDir data_sum mismatch");
STATIC_ASSERT(offsetof(MissionPfsDir, ext_name) == 0x0CU, "MissionPfsDir ext_name mismatch");
STATIC_ASSERT(offsetof(MissionPfsDir, game_name) == 0x10U, "MissionPfsDir game_name mismatch");

/* N64 Controller Pak 256-byte inode table page (128 packed bank/page links). */
typedef struct MissionPfsInode {
    u16 pages[MISSION_PFS_INODE_PAGES]; /* 0x00: next-page chain entries */
} MissionPfsInode;

STATIC_ASSERT(sizeof(MissionPfsInode) == 0x100U, "MissionPfsInode size mismatch");

#endif /* MISSION_MEMPAK_PORT_CRC_ALLOC_H */
