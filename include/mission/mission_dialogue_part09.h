#ifndef MISSION_MISSION_DIALOGUE_PART09_H
#define MISSION_MISSION_DIALOGUE_PART09_H

#include "common.h"

#define MEMPAK_PORT_COUNT        4
#define MEMPAK_MAX_NOTES         16
#define MEMPAK_PAGE_SIZE         256
#define MEMPAK_PAGE_ALIGN_MASK   (~0xFF)
#define MEMPAK_ALLOC_FLAGS       0x23
#define MEMPAK_EXT_NAME_LEN      4
#define MEMPAK_GAME_NAME_LEN     16
#define MEMPAK_CODE_BUF_LEN      8
#define MEMPAK_WRITE_MAX_RETRIES 4

#define MEMPAK_CORE_MODE_SI_BUSY 2

#define MEMPAK_PAK_TYPE_NONE     1
#define MEMPAK_PAK_TYPE_RUMBLE   2
#define MEMPAK_PAK_TYPE_MEMPAK   3

#define MEMPAK_ERR_OK            0
#define MEMPAK_ERR_IO            (-1)
#define MEMPAK_ERR_NO_PAK        (-2)
#define MEMPAK_ERR_INCONSISTENT  (-4)

/* Single 32-bit signed word slot overlaid on global byte buffers. */
typedef struct MempakWordSlot {
    s32 value; /* 0x00: 32-bit integer value */
} MempakWordSlot;

STATIC_ASSERT(sizeof(MempakWordSlot) == 0x04U,
              "MempakWordSlot size mismatch");

/* Allocation handle returned by Boot_Update_0012 whose first word points to payload data. */
typedef struct MempakAllocHandle {
    void *data_ptr; /* 0x00: pointer to allocated buffer */
} MempakAllocHandle;

/* Typed byte buffer view for integer-addressed memory regions. */
typedef struct MempakByteBuffer {
    u8 bytes[1]; /* 0x00: raw byte payload */
} MempakByteBuffer;

/* Cached 0x20-byte Controller Pak note descriptor matching N64 OSPfsState layout. */
typedef struct MempakNoteInfo {
    u32 file_size;                        /* 0x00: note size in bytes (0 when slot is empty) */
    u32 game_code;                        /* 0x04: 4-byte N64 game code */
    u16 company_code;                     /* 0x08: 2-byte N64 company code */
    char ext_name[MEMPAK_EXT_NAME_LEN];   /* 0x0A: 4-byte N64-encoded extension name */
    char game_name[MEMPAK_GAME_NAME_LEN]; /* 0x0E: 16-byte N64-encoded note name */
    u8 reserved_1e[2];                    /* 0x1E: trailing alignment bytes */
} MempakNoteInfo;

STATIC_ASSERT(sizeof(MempakNoteInfo) == 0x20U,
              "MempakNoteInfo size mismatch");
STATIC_ASSERT(offsetof(MempakNoteInfo, game_code) == 0x04U,
              "MempakNoteInfo game_code mismatch");
STATIC_ASSERT(offsetof(MempakNoteInfo, company_code) == 0x08U,
              "MempakNoteInfo company_code mismatch");
STATIC_ASSERT(offsetof(MempakNoteInfo, ext_name) == 0x0AU,
              "MempakNoteInfo ext_name mismatch");
STATIC_ASSERT(offsetof(MempakNoteInfo, game_name) == 0x0EU,
              "MempakNoteInfo game_name mismatch");

/* Per-controller cached Controller Pak directory state (0x204 bytes). */
typedef struct MempakPortState {
    s32 free_bytes;                         /* 0x00: free space remaining in bytes */
    MempakNoteInfo notes[MEMPAK_MAX_NOTES]; /* 0x04: cached metadata for 16 note slots */
} MempakPortState;

STATIC_ASSERT(sizeof(MempakPortState) == 0x204U,
              "MempakPortState size mismatch");
STATIC_ASSERT(offsetof(MempakPortState, notes) == 0x04U,
              "MempakPortState notes mismatch");

/* Full 4-port Controller Pak directory cache allocated at startup (0x810 bytes). */
typedef struct MempakStateTable {
    MempakPortState ports[MEMPAK_PORT_COUNT]; /* 0x000: per-port Controller Pak state */
} MempakStateTable;

STATIC_ASSERT(sizeof(MempakStateTable) == 0x810U,
              "MempakStateTable size mismatch");

/* Opaque 0x68-byte libultra OSPfs handle storage. */
typedef struct MempakPfsHandle {
    u8 state_bytes[0x68]; /* 0x00: libultra OSPfs state bytes */
} MempakPfsHandle;

STATIC_ASSERT(sizeof(MempakPfsHandle) == 0x68U,
              "MempakPfsHandle size mismatch");

/* Per-controller 0x70-byte Rumble Pak probe state and embedded OSPfs handle. */
typedef struct MempakRumbleSlot {
    u8 detected;         /* 0x00: nonzero when Rumble Pak init succeeded */
    u8 reserved_01[7];   /* 0x01: alignment bytes before OSPfs handle */
    MempakPfsHandle pfs; /* 0x08: 0x68-byte Rumble Pak OSPfs handle */
} MempakRumbleSlot;

STATIC_ASSERT(sizeof(MempakRumbleSlot) == 0x70U,
              "MempakRumbleSlot size mismatch");
STATIC_ASSERT(offsetof(MempakRumbleSlot, pfs) == 0x08U,
              "MempakRumbleSlot pfs mismatch");

/* 4-byte strided controller status error slot matching OSContStatus.errno stride. */
typedef struct MempakContErrorSlot {
    u8 error_code;     /* 0x00: controller status error byte */
    u8 reserved_01[3]; /* 0x01: remaining bytes to next controller status entry */
} MempakContErrorSlot;

STATIC_ASSERT(sizeof(MempakContErrorSlot) == 0x04U,
              "MempakContErrorSlot size mismatch");

/* Pointer slots overlaid on global static byte arrays for pakstate buffers. */
typedef struct MempakPortStateSlot {
    MempakPortState *ports; /* 0x00: base pointer to 4-port MempakPortState array */
} MempakPortStateSlot;

typedef struct MempakAllocHandleSlot {
    MempakAllocHandle *handle; /* 0x00: allocation handle for MempakStateTable */
} MempakAllocHandleSlot;

/* Output slot for functions returning a pointer to a cached note name or extension. */
typedef struct MempakStringPtrOut {
    char *ptr; /* 0x00: pointer into cached MempakNoteInfo string field */
} MempakStringPtrOut;

#endif /* MISSION_MISSION_DIALOGUE_PART09_H */
