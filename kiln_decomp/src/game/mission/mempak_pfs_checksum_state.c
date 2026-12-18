/* Controller Pak (OSPfs) page checksum and file-state inspection helpers
 * (libultra __osPfsGetChecksum / osPfsFileState). */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mempak_pfs_checksum_state.h"

s32 MissionText_Update_0155(void *pfs_raw, s32 page, s32 sum_addr, s32 bank) {
    MissionPfs *pfs = pfs_raw;
    MissionPfsSumSlot *sum_out = (MissionPfsSumSlot *)(uintptr_t)(u32)sum_addr;
    u8 block_buf[MISSION_PFS_BLOCK_SIZE];
    u32 base_sector;
    s32 block_idx;
    s32 status;

    pfs->activebank = (u8)bank;
    status = LevelLoad_Update_0022(pfs);
    if (status != 0) {
        return status;
    }

    base_sector = ((u32)(u8)page) << 3;
    for (block_idx = 0; block_idx < MISSION_PFS_BLOCKS_PER_PAGE; block_idx++) {
        s32 sector = (s32)((base_sector + (u32)block_idx) & 0xFFFFU);
        s32 block_sum;

        status = __osSdkHelper_040(pfs->queue, pfs->channel, sector, block_buf);
        if (status != 0) {
            pfs->activebank = 0U;
            LevelLoad_Update_0022(pfs);
            return status;
        }

        block_sum = LevelLoad_Get_0019(block_buf, MISSION_PFS_BLOCK_SIZE);
        sum_out->value = (u16)(sum_out->value + (u16)block_sum);
    }

    pfs->activebank = 0U;
    return LevelLoad_Update_0022(pfs);
}

s32 MissionText_Update_0156(void *pfs_raw, s32 file_no, s32 state_addr) {
    MissionPfs *pfs = pfs_raw;
    MissionPfsState *state = (MissionPfsState *)(uintptr_t)(u32)state_addr;
    MissionPfsInode inode;
    MissionPfsDir dir_entry;
    s32 dir_sector;
    s32 status;
    s32 page_count;
    u16 cur_page;
    u8 bank;
    u8 page_idx;
    s32 i;

    if ((file_no >= pfs->dir_size) || (file_no < 0)) {
        return MISSION_PFS_ERR_INVALID;
    }
    if ((pfs->status & MISSION_PFS_STATUS_INITIALIZED) == 0) {
        return MISSION_PFS_ERR_INVALID;
    }

    if (LevelLoad_Update_0021(pfs) == MISSION_PFS_ERR_NEW_PACK) {
        return MISSION_PFS_ERR_NEW_PACK;
    }

    if (pfs->activebank != 0U) {
        pfs->activebank = 0U;
        status = LevelLoad_Update_0022(pfs);
        if (status != 0) {
            return status;
        }
    }

    dir_sector = (((s32)(u16)pfs->dir_table) + file_no) & 0xFFFF;
    status = __osSdkHelper_040(pfs->queue, pfs->channel, dir_sector, &dir_entry);
    if (status != 0) {
        return status;
    }

    if ((dir_entry.company_code == 0U) || (dir_entry.game_code == 0U)) {
        return MISSION_PFS_ERR_INVALID;
    }
    if ((s32)dir_entry.start_page < pfs->inode_start_page) {
        return MISSION_PFS_ERR_INCONSISTENT;
    }

    page_idx = (u8)(dir_entry.start_page & 0xFFU);
    bank = (u8)(dir_entry.start_page >> 8);
    page_count = 0;
    cur_page = 0U;

    while (bank < pfs->banks) {
        status = LevelLoad_Update_0018(pfs, &inode, MISSION_PFS_READ, (s32)bank);
        if (status != 0) {
            return status;
        }

        cur_page = inode.pages[page_idx];
        page_count++;

        while ((s32)cur_page >= pfs->inode_start_page) {
            cur_page = inode.pages[cur_page & 0xFFU];
            page_count++;

            if ((u8)(cur_page >> 8) != bank) {
                bank = (u8)(cur_page >> 8);
                page_idx = (u8)(cur_page & 0xFFU);
                break;
            }
        }

        if (cur_page == MISSION_PFS_EOF) {
            break;
        }
    }

    if (cur_page != MISSION_PFS_EOF) {
        return MISSION_PFS_ERR_INCONSISTENT;
    }

    state->file_size = ((u32)page_count) << MISSION_PFS_PAGE_SHIFT;
    state->company_code = dir_entry.company_code;
    state->game_code = dir_entry.game_code;

    for (i = 0; i < MISSION_PFS_GAME_NAME_LEN; i++) {
        state->game_name[i] = dir_entry.game_name[i];
    }
    for (i = 0; i < MISSION_PFS_EXT_NAME_LEN; i++) {
        state->ext_name[i] = dir_entry.ext_name[i];
    }

    return 0;
}
