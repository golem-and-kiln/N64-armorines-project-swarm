/* Texture channel swizzling, RDP texture/TLUT display-list setup, scene asset lookup, and texture cache reset. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "boot/texture_swizzle_tlut_setup.h"

#define BOOT_TEX_FMT_RGBA16_TLUT256 0U
#define BOOT_TEX_FMT_CI4_RGBA16     1U
#define BOOT_TEX_FMT_RGBA32         2U
#define BOOT_TEX_FMT_CI4_IA16       3U
#define BOOT_TEX_FMT_PRESET_CI4     4U
#define BOOT_TEX_FMT_PRESET_CI8     5U

#define BOOT_TEX_SUBFMT_CLAMP_OFF   0U
#define BOOT_TEX_SUBFMT_CLAMP_ON    1U
#define BOOT_TEX_SUBFMT_ALT_B       3U

#define BOOT_TEX_CHANNEL_SWAP_RG    1U
#define BOOT_TEX_CHANNEL_COPY_RG    2U
#define BOOT_TEX_CHANNEL_COPY_GR    3U

#define BOOT_RDP_CMD_DL_PUSH        0xDE000000U
#define BOOT_RDP_CMD_TEXTURE        0xD7000002U
#define BOOT_RDP_CMD_SETOTHERMODE_H 0xE3001001U
#define BOOT_RDP_CMD_SETOTHERMODE_L 0xE3000D01U
#define BOOT_RDP_CMD_LOADSYNC       0xE6000000U
#define BOOT_RDP_CMD_PIPESYNC       0xE7000000U
#define BOOT_RDP_CMD_TILESYNC       0xE8000000U
#define BOOT_RDP_CMD_LOADTLUT       0xF0000000U
#define BOOT_RDP_CMD_LOADBLOCK      0xF3000000U
#define BOOT_RDP_CMD_SETTILESIZE    0xF2000000U

#define BOOT_RDP_CMD_SETTIMG_16B    0xFD500000U
#define BOOT_RDP_CMD_SETTIMG_32B    0xFD180000U
#define BOOT_RDP_CMD_SETTIMG_TLUT   0xFD100000U
#define BOOT_RDP_CMD_SETTIMG_I8     0xFD900000U

#define BOOT_RDP_CMD_SETTILE_16B    0xF5500000U
#define BOOT_RDP_CMD_SETTILE_16B_R  0xF5480000U
#define BOOT_RDP_CMD_SETTILE_CI_R   0xF5400000U
#define BOOT_RDP_CMD_SETTILE_32B    0xF5180000U
#define BOOT_RDP_CMD_SETTILE_TLUT   0xF5000100U

#define BOOT_RDP_LOAD_TILE          7
#define BOOT_RDP_RENDER_TILE        0
#define BOOT_RDP_TILE_LOAD_WORD1    0x07000000U
#define BOOT_RDP_TLUT_256_COUNT     0x073FC000U
#define BOOT_RDP_TLUT_16_COUNT      0x0703C000U

#define BOOT_RDP_TT_RGBA16          0x00008000U
#define BOOT_RDP_TT_IA16            0x0000C000U
#define BOOT_RDP_OTHERMODE_ALT      0x00020000U

#define BOOT_TEX_LRS_MAX            0x7FF

static void Boot_EmitRdpCmd(u32 w0, u32 w1) {
    BootRdpCommand *cmd = (BootRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static u32 Boot_PackTileParams(s32 tile, s32 s_mode, s32 t_mode, u32 mask_s, u32 mask_t, s32 shift) {
    u32 shift_bits = (u32)shift & 0xFU;

    return (((u32)tile & 0x7U) << 24) |
           (((u32)t_mode & 0x3U) << 18) |
           ((mask_t & 0xFU) << 14) |
           (shift_bits << 10) |
           (((u32)s_mode & 0x3U) << 8) |
           ((mask_s & 0xFU) << 4) |
           shift_bits;
}

static u32 Boot_CalcDxt(s32 dxt_words) {
    s32 numerator = (dxt_words <= 0) ? 0x800 : (dxt_words + 0x7FF);

    if (dxt_words <= 0) {
        return (u32)numerator & 0xFFFU;
    }
    return (u32)(numerator / dxt_words) & 0xFFFU;
}

static void Boot_EmitBlockTextureLoad(u32 settimg_cmd,
                                      u32 settile_load_cmd,
                                      u32 settile_render_cmd,
                                      u32 othermode_val,
                                      const void *tex_data,
                                      u32 w_log2,
                                      u32 h_log2,
                                      s32 s_mode,
                                      s32 t_mode,
                                      u32 mask_s,
                                      u32 mask_t,
                                      s32 shift,
                                      s32 lrs,
                                      s32 dxt_words,
                                      s32 line_words) {
    s32 clamped_lrs = (lrs < 0x800) ? lrs : BOOT_TEX_LRS_MAX;
    u32 load_tile_w1 = Boot_PackTileParams(BOOT_RDP_LOAD_TILE, s_mode, t_mode, mask_s, mask_t, shift);
    u32 render_tile_w1 = Boot_PackTileParams(BOOT_RDP_RENDER_TILE, s_mode, t_mode, mask_s, mask_t, shift);
    u32 dxt = Boot_CalcDxt(dxt_words);
    u32 loadblock_w1 = BOOT_RDP_TILE_LOAD_WORD1 | (((u32)clamped_lrs & 0xFFFU) << 12) | dxt;
    s32 width = 1 << w_log2;
    s32 height = 1 << h_log2;
    u32 tilesize_w1 = (((((u32)width - 1U) << 2) & 0xFFFU) << 12) |
                      ((((u32)height - 1U) << 2) & 0xFFFU);

    Boot_EmitRdpCmd(settimg_cmd, (u32)(uintptr_t)tex_data);
    Boot_EmitRdpCmd(settile_load_cmd, load_tile_w1);
    Boot_EmitRdpCmd(BOOT_RDP_CMD_LOADSYNC, 0U);
    Boot_EmitRdpCmd(BOOT_RDP_CMD_LOADBLOCK, loadblock_w1);
    Boot_EmitRdpCmd(BOOT_RDP_CMD_PIPESYNC, 0U);
    Boot_EmitRdpCmd(settile_render_cmd | (((u32)line_words & 0x1FFU) << 9), render_tile_w1);
    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETTILESIZE, tilesize_w1);
    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETOTHERMODE_H, othermode_val);
}

static void Boot_EmitTlutLoad(const void *tlut_data, u32 loadtlut_w1) {
    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETTIMG_TLUT, (u32)(uintptr_t)tlut_data);
    Boot_EmitRdpCmd(BOOT_RDP_CMD_TILESYNC, 0U);
    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETTILE_TLUT, BOOT_RDP_TILE_LOAD_WORD1);
    Boot_EmitRdpCmd(BOOT_RDP_CMD_LOADSYNC, 0U);
    Boot_EmitRdpCmd(BOOT_RDP_CMD_LOADTLUT, loadtlut_w1);
    Boot_EmitRdpCmd(BOOT_RDP_CMD_PIPESYNC, 0U);
}

void Boot_Update_0055(void *unused_ctx, void *req_ptr) {
    BootTexLoadReq *req = req_ptr;
    u32 channel_mode;
    SwarmOffsetTable *tex_table;
    const BootTexHeader *header;
    SwarmOffsetTable *mip_table;
    s32 mip_count;
    s32 mip_idx;

    (void)unused_ctx;

    if (CoreList_Update_0015(req, 0) == 0) {
        return;
    }

    channel_mode = req->rom_addr_flags >> 30;
    if (channel_mode == 0U) {
        return;
    }

    tex_table = req->entry->table;
    if (tex_table->count == 0U) {
        return;
    }

    header = SwarmOffsetTable_GetEntry(tex_table, 0);
    if (header->format >= 2U) {
        return;
    }

    mip_table = SwarmOffsetTable_GetEntry(tex_table, 2);
    mip_count = (s32)mip_table->count;
    for (mip_idx = 0; mip_idx < mip_count; mip_idx++) {
        u32 mip_bytes = 0U;
        u16 *texels = CoreTable_Get_0003((s32)(uintptr_t)mip_table, mip_idx, &mip_bytes);
        u32 texel_count = mip_bytes >> 1;
        u32 texel_idx;

        for (texel_idx = 0U; texel_idx < texel_count; texel_idx++) {
            u16 texel = texels[texel_idx];
            u32 r5 = ((u32)texel >> 8) & 0xF8U;
            u32 g5 = ((u32)texel >> 3) & 0xF8U;
            u32 b5 = ((u32)texel << 2) & 0xF8U;
            u32 a1 = (u32)texel & 0x1U;

            if (channel_mode == BOOT_TEX_CHANNEL_SWAP_RG) {
                texels[texel_idx] = (u16)((g5 << 8) | (r5 << 3) | (b5 >> 2) | a1);
            } else if (channel_mode == BOOT_TEX_CHANNEL_COPY_RG) {
                texels[texel_idx] = (u16)((r5 << 8) | (r5 << 3) | (b5 >> 2) | a1);
            } else if (channel_mode == BOOT_TEX_CHANNEL_COPY_GR) {
                texels[texel_idx] = (u16)((g5 << 8) | (g5 << 3) | (b5 >> 2) | a1);
            }
        }
    }
}

s32 Boot_Dispatch_0056(s32 tex_id_addr,
                       s32 tex_handle_addr,
                       s32 frame_idx0,
                       s32 frame_idx1,
                       s32 tex_w,
                       s32 tex_h,
                       s32 s_mode,
                       s32 t_mode,
                       s32 shift) {
    BootTexIdSlot *tex_id_slot = (BootTexIdSlot *)(uintptr_t)(u32)tex_id_addr;
    BootTexCacheHandle *handle = (BootTexCacheHandle *)(uintptr_t)(u32)tex_handle_addr;
    void *cached_id_raw = kBootTable_0008;
    BootWordSlot *cached_tex_id = cached_id_raw;
    SwarmOffsetTable *tex_table;
    const BootTexHeader *tex_hdr;
    SwarmOffsetTable *frame_table0;
    void *tex_data;
    SwarmOffsetTable *frame_table1;
    void *aux_data = NULL;
    s32 need_load_aux = 0;
    s32 need_load_tex;
    u32 tile_level = 0U;

    Boot_Update_0020(NULL, handle);

    tex_table = handle->table;
    tex_hdr = SwarmOffsetTable_GetEntry(tex_table, 0);
    frame_table0 = SwarmOffsetTable_GetEntry(tex_table, 1);
    tex_data = SwarmOffsetTable_GetEntry(frame_table0, frame_idx0);
    frame_table1 = SwarmOffsetTable_GetEntry(tex_table, 2);

    if (frame_table1->count != 0U) {
        aux_data = SwarmOffsetTable_GetEntry(frame_table1, frame_idx1);
        if (cached_tex_id->value != tex_id_slot->id || gBootState_0041 != (u32)frame_idx1) {
            need_load_aux = 1;
        }
    }

    if (cached_tex_id->value == tex_id_slot->id &&
        gBootState_0040 == (u32)frame_idx0 &&
        gBootState_0042 == (u32)s_mode &&
        gBootState_0043 == (u32)t_mode) {
        need_load_tex = 0;
    } else {
        need_load_tex = 1;
    }

    if (need_load_tex == 0 && need_load_aux == 0) {
        Boot_EmitRdpCmd(BOOT_RDP_CMD_PIPESYNC, 0U);
    } else {
        u32 mask_s = ((s_mode & 2) != 0) ? 0U : (u32)tex_hdr->width_log2;
        u32 mask_t = ((t_mode & 2) != 0) ? 0U : (u32)tex_hdr->height_log2;
        s32 width = 1 << tex_hdr->width_log2;
        s32 texel_count = width << tex_hdr->height_log2;

        gBootState_0040 = (u32)frame_idx0;
        gBootState_0041 = (u32)frame_idx1;
        gBootState_0042 = (u32)s_mode;
        gBootState_0043 = (u32)t_mode;
        cached_tex_id->value = tex_id_slot->id;

        switch (tex_hdr->format) {
            case BOOT_TEX_FMT_RGBA16_TLUT256:
                if (need_load_tex != 0) {
                    s32 lrs = ((texel_count + 1) >> 1) - 1;
                    s32 dxt_words = ((width < 0) ? (width + 7) : width) >> 3;
                    s32 line_words = (width + 7) >> 3;

                    Boot_EmitBlockTextureLoad(BOOT_RDP_CMD_SETTIMG_16B,
                                              BOOT_RDP_CMD_SETTILE_16B,
                                              BOOT_RDP_CMD_SETTILE_16B_R,
                                              BOOT_RDP_TT_RGBA16,
                                              tex_data,
                                              tex_hdr->width_log2,
                                              tex_hdr->height_log2,
                                              s_mode,
                                              t_mode,
                                              mask_s,
                                              mask_t,
                                              shift,
                                              lrs,
                                              dxt_words,
                                              line_words);
                }
                if (need_load_aux != 0) {
                    Boot_EmitTlutLoad(aux_data, BOOT_RDP_TLUT_256_COUNT);
                }
                break;

            case BOOT_TEX_FMT_CI4_RGBA16:
            case BOOT_TEX_FMT_CI4_IA16:
                if (need_load_tex != 0) {
                    s32 lrs = ((texel_count + 3) >> 2) - 1;
                    s32 dxt_words = ((width < 0) ? (width + 15) : width) >> 4;
                    s32 line_words = ((width >> 1) + 7) >> 3;
                    u32 othermode_val = (tex_hdr->format == BOOT_TEX_FMT_CI4_RGBA16)
                                            ? BOOT_RDP_TT_RGBA16
                                            : BOOT_RDP_TT_IA16;

                    Boot_EmitBlockTextureLoad(BOOT_RDP_CMD_SETTIMG_16B,
                                              BOOT_RDP_CMD_SETTILE_16B,
                                              BOOT_RDP_CMD_SETTILE_CI_R,
                                              othermode_val,
                                              tex_data,
                                              tex_hdr->width_log2,
                                              tex_hdr->height_log2,
                                              s_mode,
                                              t_mode,
                                              mask_s,
                                              mask_t,
                                              shift,
                                              lrs,
                                              dxt_words,
                                              line_words);
                }
                if (need_load_aux != 0) {
                    Boot_EmitTlutLoad(aux_data, BOOT_RDP_TLUT_16_COUNT);
                }
                break;

            case BOOT_TEX_FMT_RGBA32:
                if (need_load_tex != 0) {
                    s32 width4 = 4 << tex_hdr->width_log2;
                    s32 dxt_words = ((width4 < 0) ? (width4 + 7) : width4) >> 3;
                    s32 line_words = ((2 << tex_hdr->width_log2) + 7) >> 3;

                    Boot_EmitBlockTextureLoad(BOOT_RDP_CMD_SETTIMG_32B,
                                              BOOT_RDP_CMD_SETTILE_32B,
                                              BOOT_RDP_CMD_SETTILE_32B,
                                              0U,
                                              tex_data,
                                              tex_hdr->width_log2,
                                              tex_hdr->height_log2,
                                              s_mode,
                                              t_mode,
                                              mask_s,
                                              mask_t,
                                              shift,
                                              texel_count - 1,
                                              dxt_words,
                                              line_words);
                }
                break;

            case BOOT_TEX_FMT_PRESET_CI4:
                if (need_load_tex != 0) {
                    void *dl_target;

                    Boot_EmitRdpCmd(BOOT_RDP_CMD_PIPESYNC, 0U);
                    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETTIMG_TLUT, (u32)(uintptr_t)tex_data);

                    if (tex_hdr->sub_format == BOOT_TEX_SUBFMT_CLAMP_ON) {
                        Boot_EmitRdpCmd(BOOT_RDP_CMD_SETOTHERMODE_L, BOOT_RDP_OTHERMODE_ALT);
                        dl_target = ((s_mode & 1) != 0) ? kBootTable_0002 : kBootTable_0001;
                    } else if (tex_hdr->sub_format == BOOT_TEX_SUBFMT_CLAMP_OFF) {
                        Boot_EmitRdpCmd(BOOT_RDP_CMD_SETOTHERMODE_L, 0U);
                        dl_target = ((s_mode & 1) != 0) ? kBootTable_0002 : kBootTable_0001;
                    } else if (tex_hdr->sub_format == BOOT_TEX_SUBFMT_ALT_B) {
                        dl_target = kBootTable_0004;
                    } else {
                        dl_target = kBootTable_0003;
                    }

                    Boot_EmitRdpCmd(BOOT_RDP_CMD_DL_PUSH, (u32)(uintptr_t)dl_target);
                }
                break;

            case BOOT_TEX_FMT_PRESET_CI8:
                if (need_load_tex != 0) {
                    Boot_EmitRdpCmd(BOOT_RDP_CMD_PIPESYNC, 0U);
                    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETTIMG_I8, (u32)(uintptr_t)tex_data);
                    Boot_EmitRdpCmd(BOOT_RDP_CMD_DL_PUSH, (u32)(uintptr_t)kBootTable_0005);
                }
                break;

            default:
                break;
        }
    }

    if (tex_hdr->format == BOOT_TEX_FMT_PRESET_CI4) {
        tile_level = 5U;
    } else if (tex_hdr->format == BOOT_TEX_FMT_PRESET_CI8) {
        tile_level = 6U;
    }

    Boot_EmitRdpCmd(BOOT_RDP_CMD_TEXTURE | (tile_level << 11),
                    ((u32)tex_w << 16) | ((u32)tex_h & 0xFFFFU));
    return 0;
}

void Boot_Update_0057(void *out_slot_ptr, s32 entry_index) {
    BootSceneEntrySlot *slot = out_slot_ptr;

    RenderSet_Update_0034(&gSceneRegistry, entry_index, &slot->data, &slot->size);
}

void *Boot_Update_0058(void *tex_desc_ptr) {
    const BootTexAssetDesc *desc = tex_desc_ptr;
    BootTexCacheHandle *handle = (BootTexCacheHandle *)(uintptr_t)(u32)Boot_Update_0003(
        0, desc->rom_addr, desc->size, 0, 0, (s32)(uintptr_t)&Boot_Update_0055, "texture", 1);

    return handle;
}

void *Boot_Update_0059(void *tex_desc_ptr) {
    const BootTexAssetDesc *desc = tex_desc_ptr;
    BootTexCacheHandle *handle = (BootTexCacheHandle *)(uintptr_t)(u32)Boot_Update_0003(
        0, desc->rom_addr, desc->size, 0, 0, (s32)(uintptr_t)&Boot_Update_0055, "texture", 0);

    return handle;
}

void Boot_Update_0060(void *tex_handle_ptr, void *out_info_ptr) {
    BootTexCacheHandle *handle = tex_handle_ptr;
    SwarmOffsetTable *tex_table = handle->table;
    BootTexInfo *info = out_info_ptr;

    if (tex_table->count != 0U) {
        SwarmOffsetTable *table1;
        SwarmOffsetTable *table2;

        info->header = SwarmOffsetTable_GetEntry(tex_table, 0);
        table1 = SwarmOffsetTable_GetEntry(tex_table, 1);
        info->divisor0 = (s32)table1->count;
        table2 = SwarmOffsetTable_GetEntry(tex_table, 2);
        info->divisor1 = (s32)table2->count;
        return;
    }

    info->header = NULL;
    info->divisor0 = 0;
    info->divisor1 = 0;
}

void Boot_Step_0061(void) {
    void *cached_id_raw = kBootTable_0008;
    BootWordSlot *cached_tex_id = cached_id_raw;

    cached_tex_id->value = 0U;
}
