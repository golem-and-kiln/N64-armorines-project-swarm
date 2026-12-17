#ifndef BOOT_RDP_STATE_CACHE_HELPERS_H
#define BOOT_RDP_STATE_CACHE_HELPERS_H

#include "common.h"

typedef struct BootRdpCommand {
    u32 w0;
    u32 w1;
} BootRdpCommand;

STATIC_ASSERT(sizeof(BootRdpCommand) == 0x08U, "BootRdpCommand size mismatch");

typedef struct BootFlagWord {
    u32 value;
} BootFlagWord;

STATIC_ASSERT(sizeof(BootFlagWord) == 0x04U, "BootFlagWord size mismatch");

typedef enum BootFlagSource {
    BOOT_FLAG_NONE = 0,
    BOOT_FLAG_TABLE_16 = 1,
    BOOT_FLAG_TABLE_17 = 2
} BootFlagSource;

typedef struct BootOtherModeDesc {
    u32 base_bits;
    u32 alt_bits;
    u8 flag_source;
} BootOtherModeDesc;

#endif /* BOOT_RDP_STATE_CACHE_HELPERS_H */
