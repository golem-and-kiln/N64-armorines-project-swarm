#ifndef CORE_INTRUSIVE_LIST_RNC_LOAD_H
#define CORE_INTRUSIVE_LIST_RNC_LOAD_H

#include "common.h"

#define RNC_MAGIC_MASK  0xFFFFFF00U
#define RNC_MAGIC_VALUE 0x524E4300U
#define RNC_METHOD_1    1U
#define RNC_METHOD_2    2U

typedef union RncHeaderMagic {
    u32 word;
    u8 bytes[4];
} RncHeaderMagic;

typedef struct RncArchiveHeader {
    RncHeaderMagic magic;
    u32 unpacked_size;
    u32 packed_size;
    u16 unpacked_crc;
    u16 packed_crc;
    u8 leeway;
    u8 pack_chunks;
    u8 payload[2];
} RncArchiveHeader;

STATIC_ASSERT(offsetof(RncArchiveHeader, unpacked_size) == 0x04, "RncArchiveHeader unpacked_size mismatch");
STATIC_ASSERT(offsetof(RncArchiveHeader, packed_size) == 0x08, "RncArchiveHeader packed_size mismatch");
STATIC_ASSERT(offsetof(RncArchiveHeader, payload) == 0x12, "RncArchiveHeader payload mismatch");

typedef struct CoreAllocSlot {
    void *data;
    u32 size;
} CoreAllocSlot;

STATIC_ASSERT(offsetof(CoreAllocSlot, data) == 0x00, "CoreAllocSlot data mismatch");

#endif /* CORE_INTRUSIVE_LIST_RNC_LOAD_H */
