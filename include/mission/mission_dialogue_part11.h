#ifndef MISSION_MISSION_DIALOGUE_PART11_H
#define MISSION_MISSION_DIALOGUE_PART11_H

#include "common.h"
#include "types/swarm_structs.h"

#define MISSION_PFS_STATUS_INITIALIZED 0x01
#define MISSION_PFS_READ               0
#define MISSION_PFS_EOF                1U

#define MISSION_PFS_ERR_NEW_PACK       2
#define MISSION_PFS_ERR_INCONSISTENT   3
#define MISSION_PFS_ERR_INVALID        5

#define MISSION_PFS_BLOCK_SIZE         32
#define MISSION_PFS_BLOCKS_PER_PAGE    8
#define MISSION_PFS_PAGE_SHIFT         8
#define MISSION_PFS_INODE_PAGES        128
#define MISSION_PFS_GAME_NAME_LEN      16
#define MISSION_PFS_EXT_NAME_LEN       4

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
STATIC_ASSERT(offsetof(MissionPfs, dir_size) == 0x50U, "MissionPfs dir_size mismatch");
STATIC_ASSERT(offsetof(MissionPfs, dir_table) == 0x5CU, "MissionPfs dir_table mismatch");
STATIC_ASSERT(offsetof(MissionPfs, inode_start_page) == 0x60U, "MissionPfs inode_start_page mismatch");
STATIC_ASSERT(offsetof(MissionPfs, banks) == 0x64U, "MissionPfs banks mismatch");
STATIC_ASSERT(offsetof(MissionPfs, activebank) == 0x65U, "MissionPfs activebank mismatch");

/* N64 Controller Pak 32-byte directory entry. */
typedef struct MissionPfsDir {
    u32 game_code;                          /* 0x00: 4-byte game code */
    u16 company_code;                       /* 0x04: 2-byte company code */
    u16 start_page;                         /* 0x06: packed bank (high byte) and start page (low byte) */
    u8 status;                              /* 0x08: directory entry status flags */
    u8 reserved_09;                         /* 0x09: TODO: reserved directory entry byte */
    u16 data_sum;                           /* 0x0A: stored file data checksum */
    u8 ext_name[MISSION_PFS_EXT_NAME_LEN];  /* 0x0C: 4-byte file extension name */
    u8 game_name[MISSION_PFS_GAME_NAME_LEN];/* 0x10: 16-byte note name */
} MissionPfsDir;

STATIC_ASSERT(sizeof(MissionPfsDir) == 0x20U, "MissionPfsDir size mismatch");
STATIC_ASSERT(offsetof(MissionPfsDir, company_code) == 0x04U, "MissionPfsDir company_code mismatch");
STATIC_ASSERT(offsetof(MissionPfsDir, start_page) == 0x06U, "MissionPfsDir start_page mismatch");
STATIC_ASSERT(offsetof(MissionPfsDir, ext_name) == 0x0CU, "MissionPfsDir ext_name mismatch");
STATIC_ASSERT(offsetof(MissionPfsDir, game_name) == 0x10U, "MissionPfsDir game_name mismatch");

/* N64 Controller Pak 256-byte inode table page (128 packed bank/page links). */
typedef struct MissionPfsInode {
    u16 pages[MISSION_PFS_INODE_PAGES]; /* 0x00: next-page chain entries */
} MissionPfsInode;

STATIC_ASSERT(sizeof(MissionPfsInode) == 0x100U, "MissionPfsInode size mismatch");

/* Output file metadata populated by MissionText_Update_0156 (OSPfsState). */
typedef struct MissionPfsState {
    u32 file_size;                          /* 0x00: total file size in bytes (pages * 256) */
    u32 game_code;                          /* 0x04: 4-byte game code */
    u16 company_code;                       /* 0x08: 2-byte company code */
    u8 ext_name[MISSION_PFS_EXT_NAME_LEN];  /* 0x0A: 4-byte file extension name */
    u8 game_name[MISSION_PFS_GAME_NAME_LEN];/* 0x0E: 16-byte note name */
} MissionPfsState;

STATIC_ASSERT(offsetof(MissionPfsState, file_size) == 0x00U, "MissionPfsState file_size mismatch");
STATIC_ASSERT(offsetof(MissionPfsState, game_code) == 0x04U, "MissionPfsState game_code mismatch");
STATIC_ASSERT(offsetof(MissionPfsState, company_code) == 0x08U, "MissionPfsState company_code mismatch");
STATIC_ASSERT(offsetof(MissionPfsState, ext_name) == 0x0AU, "MissionPfsState ext_name mismatch");
STATIC_ASSERT(offsetof(MissionPfsState, game_name) == 0x0EU, "MissionPfsState game_name mismatch");

/* Output 16-bit checksum accumulator slot for MissionText_Update_0155. */
typedef struct MissionPfsSumSlot {
    u16 value; /* 0x00: running 16-bit checksum total */
} MissionPfsSumSlot;

STATIC_ASSERT(sizeof(MissionPfsSumSlot) == 0x02U, "MissionPfsSumSlot size mismatch");

#endif /* MISSION_MISSION_DIALOGUE_PART11_H */
