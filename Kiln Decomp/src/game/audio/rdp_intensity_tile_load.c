/* Appends RDP display-list commands to load 16x16 or 16x8 4-bit intensity textures. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "audio/rdp_intensity_tile_load.h"

/**
 * Writes one 64-bit RDP command word pair and advances the display-list cursor.
 */
static void AudioMix_EmitRdpCommand(AudioRdpCommand **cursor, u32 w0, u32 w1) {
    AudioRdpCommand *cmd = *cursor;

    cmd->w0 = w0;
    cmd->w1 = w1;
    *cursor = cmd + 1;
}

/**
 * Emits a 7-command RDP texture-load sequence when the texture table pointer is non-zero.
 */
static void AudioMix_LoadIntensityTile(s32 state_mode, u32 tile_mask_bits, u32 load_block_word,
                                       u32 tile_size_word) {
    s32 texture_addr = Ai_Get_0036();
    AudioRdpCommand *dl_cursor;

    if (texture_addr == 0) {
        return;
    }

    gAudioState_0018 = state_mode;
    gAudioState_0016 = state_mode;

    dl_cursor = (AudioRdpCommand *)(uintptr_t)gBootState_0044;
    AudioMix_EmitRdpCommand(&dl_cursor, RDP_CMD_SETTIMG_I16, (u32)texture_addr);
    AudioMix_EmitRdpCommand(&dl_cursor, RDP_CMD_SETTILE_I16_TMEM100,
                            RDP_TILE_LOAD_FLAG | tile_mask_bits);
    AudioMix_EmitRdpCommand(&dl_cursor, RDP_CMD_LOADSYNC, 0U);
    AudioMix_EmitRdpCommand(&dl_cursor, RDP_CMD_LOADBLOCK, load_block_word);
    AudioMix_EmitRdpCommand(&dl_cursor, RDP_CMD_PIPESYNC, 0U);
    AudioMix_EmitRdpCommand(&dl_cursor, RDP_CMD_SETTILE_I4_TMEM100, tile_mask_bits);
    AudioMix_EmitRdpCommand(&dl_cursor, RDP_CMD_SETTILESIZE, tile_size_word);
    gBootState_0044 += (u32)(RDP_LOAD_TILE_CMD_COUNT * sizeof(AudioRdpCommand));
}

/**
 * Loads the 16x16 4-bit intensity texture tile and sets audio state flags to 0.
 */
void AudioMix_Update_0040(void) {
    AudioMix_LoadIntensityTile(0, RDP_TILE_MASK_16X16, RDP_LOADBLOCK_16X16_I4, RDP_TILESIZE_16X16);
}

/**
 * Loads the 16x8 4-bit intensity texture tile and sets audio state flags to 1.
 */
void AudioMix_Update_0041(void) {
    AudioMix_LoadIntensityTile(1, RDP_TILE_MASK_16X8, RDP_LOADBLOCK_16X8_I4, RDP_TILESIZE_16X8);
}
