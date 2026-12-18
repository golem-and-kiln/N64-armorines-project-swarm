#ifndef AUDIO_RDP_INTENSITY_TILE_LOAD_H
#define AUDIO_RDP_INTENSITY_TILE_LOAD_H

#include "common.h"

/* N64 RDP 64-bit display list command packet. */
typedef struct AudioRdpCommand {
    u32 w0;
    u32 w1;
} AudioRdpCommand;

STATIC_ASSERT(sizeof(AudioRdpCommand) == 0x08U, "AudioRdpCommand size mismatch");

/* RDP opcode headers used when loading 4-bit intensity textures into TMEM 0x100. */
#define RDP_CMD_SETTIMG_I16       0xFD900000U
#define RDP_CMD_SETTILE_I16_TMEM100 0xF5900100U
#define RDP_CMD_LOADSYNC          0xE6000000U
#define RDP_CMD_LOADBLOCK         0xF3000000U
#define RDP_CMD_PIPESYNC          0xE7000000U
#define RDP_CMD_SETTILE_I4_TMEM100 0xF5800300U
#define RDP_CMD_SETTILESIZE       0xF2000000U

#define RDP_TILE_LOAD_FLAG        0x07000000U
#define RDP_TILE_MASK_16X16       0x00010040U
#define RDP_TILE_MASK_16X8        0x0000C040U
#define RDP_LOADBLOCK_16X16_I4    0x0703F800U
#define RDP_LOADBLOCK_16X8_I4     0x0701F800U
#define RDP_TILESIZE_16X16        0x0003C03CU
#define RDP_TILESIZE_16X8         0x0003C01CU
#define RDP_LOAD_TILE_CMD_COUNT   7U

#endif /* AUDIO_RDP_INTENSITY_TILE_LOAD_H */
