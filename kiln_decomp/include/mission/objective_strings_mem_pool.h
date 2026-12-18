#ifndef MISSION_OBJECTIVE_STRINGS_MEM_POOL_H
#define MISSION_OBJECTIVE_STRINGS_MEM_POOL_H

#include "common.h"

#define MISSION_OBJECTIVE_STATUS_COUNT    0x46

/* Framebuffer, Z-buffer, display list, RDP FIFO, and audio heap pool constants. */
#define MISSION_MEM_EXPANSION_THRESHOLD   0x600000U
#define MISSION_MEM_KSEG0_BASE            0x80000000U
#define MISSION_MEM_4MB_END               0x80400000U
#define MISSION_MEM_1MB                   0x100000U
#define MISSION_MEM_2MB                   0x200000U
#define MISSION_MEM_HIRES_FB_SIZE         0x54600U
#define MISSION_MEM_HIRES_FB_TOTAL        0xFD200U
#define MISSION_MEM_LORES_FB_SIZE         0x25800U
#define MISSION_MEM_FIFO_SIZE             0x8000
#define MISSION_MEM_AUDIO_HEAP_SIZE       0x22000
#define MISSION_MEM_ALLOC_FLAGS           0x23
#define MISSION_MEM_FB_HANDLE_COUNT       3

/* Controller Pak (Mempak) and Rumble Pak constants. */
#define MISSION_MEMPAK_PORT_COUNT         4
#define MISSION_MEMPAK_MAX_NOTES          16
#define MISSION_MEMPAK_INIT_MAX_RETRIES   4
#define MISSION_MEMPAK_PAGE_SIZE          256
#define MISSION_MEMPAK_PAGE_ALIGN_MASK    (~0xFF)
#define MISSION_MEMPAK_EXT_NAME_LEN       4
#define MISSION_MEMPAK_GAME_NAME_LEN      16
#define MISSION_MEMPAK_CHARSET_LEN        0x42
#define MISSION_MEMPAK_UNKNOWN_CHAR       0x7EU
#define MISSION_MEMPAK_CORE_MODE_SI_BUSY  2

#define MISSION_MEMPAK_PAK_TYPE_NONE      1
#define MISSION_MEMPAK_PAK_TYPE_RUMBLE    2
#define MISSION_MEMPAK_PAK_TYPE_MEMPAK    3

#define MISSION_MEMPAK_PFS_OK             0
#define MISSION_MEMPAK_PFS_ERR_NOPACK     1
#define MISSION_MEMPAK_PFS_ERR_NEW_PACK   2
#define MISSION_MEMPAK_PFS_ERR_CONTRFAIL  4
#define MISSION_MEMPAK_PFS_ERR_INVALID    5
#define MISSION_MEMPAK_PFS_ERR_ID_FATAL   10
#define MISSION_MEMPAK_PFS_ERR_DEVICE     11

#define MISSION_MEMPAK_ERR_OK             0
#define MISSION_MEMPAK_ERR_IO             (-1)
#define MISSION_MEMPAK_ERR_NO_PAK         (-2)
#define MISSION_MEMPAK_ERR_BAD_DEVICE     (-3)
#define MISSION_MEMPAK_ERR_INCONSISTENT   (-4)
#define MISSION_MEMPAK_STATUS_REFRESH     (-5)

/* Byte view for converting integer addresses to void * without plain pointer casts. */
typedef struct MissionByteView {
    u8 byte; /* 0x00: leading byte at addressed memory */
} MissionByteView;

/* Signed 32-bit word slot overlaid on global byte buffers. */
typedef struct MissionWordSlot {
    s32 value; /* 0x00: 32-bit signed integer value */
} MissionWordSlot;

STATIC_ASSERT(sizeof(MissionWordSlot) == 0x04U,
              "MissionWordSlot size mismatch");

/* Unsigned 32-bit word slot overlaid on global byte buffers. */
typedef struct MissionUWordSlot {
    u32 value; /* 0x00: 32-bit unsigned integer value */
} MissionUWordSlot;

STATIC_ASSERT(sizeof(MissionUWordSlot) == 0x04U,
              "MissionUWordSlot size mismatch");

/* Allocation handle returned by Boot_Update_0012/0013 whose first word points to payload data. */
typedef struct MissionAllocHandle {
    void *data_ptr; /* 0x00: pointer to allocated buffer */
} MissionAllocHandle;

/* Video/audio memory pool tracking framebuffer, Z-buffer, display list, FIFO, and audio allocations. */
typedef struct MissionVideoMemPool {
    s32 initialized;                                                       /* 0x00: nonzero once pool is active */
    MissionAllocHandle *display_list_handle;                               /* 0x04: display list buffer handle */
    MissionAllocHandle *fifo_handle;                                       /* 0x08: RDP FIFO buffer handle */
    MissionAllocHandle *frame_buffer_handles[MISSION_MEM_FB_HANDLE_COUNT]; /* 0x0C: color framebuffer handles */
    MissionAllocHandle *z_buffer_handle;                                   /* 0x18: Z-buffer handle (8MB mode) */
    MissionAllocHandle *audio_heap_handle;                                 /* 0x1C: audio heap handle */
} MissionVideoMemPool;

/* Cached 0x20-byte Controller Pak note descriptor matching N64 OSPfsState layout. */
typedef struct MissionMempakNoteInfo {
    u32 file_size;                                /* 0x00: note size in bytes (0 when empty) */
    u32 game_code;                                /* 0x04: 4-byte N64 game code */
    u16 company_code;                             /* 0x08: 2-byte N64 company code */
    char ext_name[MISSION_MEMPAK_EXT_NAME_LEN];   /* 0x0A: 4-byte N64-encoded extension name */
    char game_name[MISSION_MEMPAK_GAME_NAME_LEN]; /* 0x0E: 16-byte N64-encoded note name */
    u8 reserved_1e[2];                            /* 0x1E: trailing alignment bytes */
} MissionMempakNoteInfo;

STATIC_ASSERT(sizeof(MissionMempakNoteInfo) == 0x20U,
              "MissionMempakNoteInfo size mismatch");
STATIC_ASSERT(offsetof(MissionMempakNoteInfo, game_code) == 0x04U,
              "MissionMempakNoteInfo game_code mismatch");
STATIC_ASSERT(offsetof(MissionMempakNoteInfo, company_code) == 0x08U,
              "MissionMempakNoteInfo company_code mismatch");
STATIC_ASSERT(offsetof(MissionMempakNoteInfo, ext_name) == 0x0AU,
              "MissionMempakNoteInfo ext_name mismatch");
STATIC_ASSERT(offsetof(MissionMempakNoteInfo, game_name) == 0x0EU,
              "MissionMempakNoteInfo game_name mismatch");

/* Per-controller cached Controller Pak directory state (0x204 bytes). */
typedef struct MissionMempakPortState {
    s32 free_bytes;                                      /* 0x00: free space remaining in bytes */
    MissionMempakNoteInfo notes[MISSION_MEMPAK_MAX_NOTES]; /* 0x04: cached metadata for 16 note slots */
} MissionMempakPortState;

STATIC_ASSERT(sizeof(MissionMempakPortState) == 0x204U,
              "MissionMempakPortState size mismatch");
STATIC_ASSERT(offsetof(MissionMempakPortState, notes) == 0x04U,
              "MissionMempakPortState notes mismatch");

/* Opaque 0x68-byte libultra OSPfs handle storage. */
typedef struct MissionMempakPfsHandle {
    u8 state_bytes[0x68]; /* 0x00: libultra OSPfs state bytes */
} MissionMempakPfsHandle;

STATIC_ASSERT(sizeof(MissionMempakPfsHandle) == 0x68U,
              "MissionMempakPfsHandle size mismatch");

/* Per-controller 0x70-byte Rumble Pak probe state and embedded OSPfs handle. */
typedef struct MissionMempakRumbleSlot {
    u8 detected;                /* 0x00: nonzero when Rumble Pak init succeeded */
    u8 reserved_01[7];          /* 0x01: alignment bytes before OSPfs handle */
    MissionMempakPfsHandle pfs; /* 0x08: 0x68-byte Rumble Pak OSPfs handle */
} MissionMempakRumbleSlot;

STATIC_ASSERT(sizeof(MissionMempakRumbleSlot) == 0x70U,
              "MissionMempakRumbleSlot size mismatch");
STATIC_ASSERT(offsetof(MissionMempakRumbleSlot, pfs) == 0x08U,
              "MissionMempakRumbleSlot pfs mismatch");

/* 4-byte strided controller status error slot matching OSContStatus.errno stride. */
typedef struct MissionMempakContErrorSlot {
    u8 error_code;     /* 0x00: controller status error byte */
    u8 reserved_01[3]; /* 0x01: remaining bytes to next controller status entry */
} MissionMempakContErrorSlot;

STATIC_ASSERT(sizeof(MissionMempakContErrorSlot) == 0x04U,
              "MissionMempakContErrorSlot size mismatch");

/* Pointer slot overlaid on global static byte array for pakstate directory buffer. */
typedef struct MissionMempakPortStateSlot {
    MissionMempakPortState *ports; /* 0x00: base pointer to 4-port MissionMempakPortState array */
} MissionMempakPortStateSlot;

#endif /* MISSION_OBJECTIVE_STRINGS_MEM_POOL_H */
