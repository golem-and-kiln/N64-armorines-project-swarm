#ifndef BOOT_TEXTURE_SWIZZLE_TLUT_SETUP_H
#define BOOT_TEXTURE_SWIZZLE_TLUT_SETUP_H

#include "common.h"
#include "types/swarm_structs.h"

/* Single 32-bit word view over byte-typed boot global tables. */
typedef struct BootWordSlot {
    u32 value;
} BootWordSlot;

STATIC_ASSERT(sizeof(BootWordSlot) == 0x04U, "BootWordSlot size mismatch");

/* N64 RDP 64-bit display list command packet. */
typedef struct BootRdpCommand {
    u32 w0;
    u32 w1;
} BootRdpCommand;

STATIC_ASSERT(sizeof(BootRdpCommand) == 0x08U, "BootRdpCommand size mismatch");

/* Texture header metadata stored at entry 0 of a texture asset table. */
typedef struct BootTexHeader {
    u8 format;      /* 0x00: pixel/load format selector (0..5) */
    u8 frame_div;   /* 0x01: animation frame divisor */
    u8 width_log2;  /* 0x02: log2 texture width */
    u8 height_log2; /* 0x03: log2 texture height */
    u8 lod_frac;    /* 0x04: LOD fraction */
    u8 sub_format;  /* 0x05: preset DL selector for format 4 (0..3) */
} BootTexHeader;

STATIC_ASSERT(offsetof(BootTexHeader, format) == 0x00U, "BootTexHeader format mismatch");
STATIC_ASSERT(offsetof(BootTexHeader, width_log2) == 0x02U, "BootTexHeader width_log2 mismatch");
STATIC_ASSERT(offsetof(BootTexHeader, height_log2) == 0x03U, "BootTexHeader height_log2 mismatch");
STATIC_ASSERT(offsetof(BootTexHeader, sub_format) == 0x05U, "BootTexHeader sub_format mismatch");

/* Cache entry wrapper whose first word points to a SwarmOffsetTable. */
typedef struct BootTexCacheEntry {
    SwarmOffsetTable *table; /* 0x00: loaded texture asset offset table */
} BootTexCacheEntry;

/* Texture load request handle passed to Boot_Update_0055. */
typedef struct BootTexLoadReq {
    BootTexCacheEntry *entry; /* 0x00: cache entry holding texture offset table */
    u32 pad_04;              /* 0x04: unreferenced padding */
    u32 rom_addr_flags;       /* 0x08: ROM address with top 2 bits encoding channel mode */
} BootTexLoadReq;

STATIC_ASSERT(offsetof(BootTexLoadReq, entry) == 0x00U, "BootTexLoadReq entry mismatch");
STATIC_ASSERT(sizeof(void *) != 4U || offsetof(BootTexLoadReq, rom_addr_flags) == 0x08U,
              "BootTexLoadReq rom_addr_flags mismatch");

/* Handle returned by Boot_Update_0058 / Boot_Update_0059 pointing to a texture table. */
typedef struct BootTexCacheHandle {
    SwarmOffsetTable *table; /* 0x00: resident texture offset table */
} BootTexCacheHandle;

/* Material texture ROM address and byte-size descriptor passed to Boot_Update_0058/59. */
typedef struct BootTexAssetDesc {
    s32 rom_addr; /* 0x00: ROM address or asset key */
    s32 size;     /* 0x04: asset byte size */
} BootTexAssetDesc;

STATIC_ASSERT(sizeof(BootTexAssetDesc) == 0x08U, "BootTexAssetDesc size mismatch");

/* Texture identifier word slot passed to Boot_Dispatch_0056. */
typedef struct BootTexIdSlot {
    u32 id; /* 0x00: unique texture identifier */
} BootTexIdSlot;

/* Texture animation divisors and header summary populated by Boot_Update_0060. */
typedef struct BootTexInfo {
    s32 divisor0;          /* 0x00: frame count in sub-table 1 */
    s32 divisor1;          /* 0x04: frame count in sub-table 2 */
    BootTexHeader *header; /* 0x08: texture header metadata pointer */
} BootTexInfo;

STATIC_ASSERT(offsetof(BootTexInfo, divisor1) == 0x04U, "BootTexInfo divisor1 mismatch");
STATIC_ASSERT(offsetof(BootTexInfo, header) == 0x08U, "BootTexInfo header mismatch");

/* Scene registry output pair populated by Boot_Update_0057. */
typedef struct BootSceneEntrySlot {
    void *data; /* 0x00: resolved scene registry entry pointer */
    u32 size;   /* 0x04: entry byte size */
} BootSceneEntrySlot;

STATIC_ASSERT(offsetof(BootSceneEntrySlot, data) == 0x00U, "BootSceneEntrySlot data mismatch");
STATIC_ASSERT(sizeof(void *) != 4U || sizeof(BootSceneEntrySlot) == 0x08U,
              "BootSceneEntrySlot size mismatch");

#endif /* BOOT_TEXTURE_SWIZZLE_TLUT_SETUP_H */
