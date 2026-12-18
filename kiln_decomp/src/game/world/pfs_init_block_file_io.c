/* N64 Controller Pak (PFS) initialization, status probing, free-block counting, filesystem checking, and file read/write routines. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/pfs_init_block_file_io.h"

static s32 LevelLoad_SelectBankZero(LevelLoadPfs *pfs) {
    if (pfs->activebank != 0U) {
        pfs->activebank = 0U;
        return LevelLoad_Update_0022(pfs);
    }
    return 0;
}

static s32 LevelLoad_IsValidPage(const LevelLoadPfs *pfs, u16 page_unit) {
    u32 bank = (u32)page_unit >> 8;
    u32 page = (u32)page_unit & 0xFFU;

    if (((s32)page_unit < pfs->inode_start_page) ||
        (bank >= (u32)pfs->banks) ||
        (page == 0U) ||
        ((page & LEVEL_LOAD_PFS_PAGE_HIGH_BIT) != 0U)) {
        return 0;
    }
    return 1;
}

static s32 LevelLoad_ValidatePage(const LevelLoadPfs *pfs, u16 page_unit) {
    if (LevelLoad_IsValidPage(pfs, page_unit) == 0) {
        if (page_unit == LEVEL_LOAD_PFS_EOF) {
            return LEVEL_LOAD_PFS_ERR_INVALID;
        }
        return LEVEL_LOAD_PFS_ERR_INCONSISTENT;
    }
    return 0;
}

static s32 LevelLoad_ApplyPackId(LevelLoadPfs *pfs, const LevelLoadPackId *pack_id) {
    s32 byte_idx;

    for (byte_idx = 0; byte_idx < LEVEL_LOAD_PFS_BLOCK_SIZE; byte_idx++) {
        pfs->id[byte_idx] = pack_id->bytes[byte_idx];
    }

    pfs->version = (s32)pack_id->fields.version;
    pfs->dir_size = LEVEL_LOAD_PFS_DIR_ENTRIES;
    pfs->inode_table = LEVEL_LOAD_PFS_INODE_TABLE_START;
    pfs->banks = pack_id->fields.banks;
    pfs->inode_start_page = ((s32)pfs->banks * 2) + 3;
    pfs->minode_table = ((s32)pfs->banks + 1) * LEVEL_LOAD_PFS_INODE_BLOCKS;
    pfs->dir_table = pfs->minode_table + ((s32)pfs->banks * LEVEL_LOAD_PFS_INODE_BLOCKS);

    return __osSdkHelper_040(pfs->queue, pfs->channel, LEVEL_LOAD_PFS_LABEL_SECTOR, pfs->label);
}

s32 LevelLoad_Update_0001(void *pfs_raw, void *bytes_free_raw) {
    LevelLoadPfs *pfs = pfs_raw;
    s32 *bytes_free = bytes_free_raw;
    LevelLoadPfsInode inode;
    s32 free_pages = 0;
    s32 bank_idx;
    s32 status;

    if ((pfs->status & LEVEL_LOAD_PFS_INITIALIZED) == 0) {
        return LEVEL_LOAD_PFS_ERR_INVALID;
    }

    if (LevelLoad_Update_0021(pfs) == LEVEL_LOAD_PFS_ERR_NEW_PACK) {
        return LEVEL_LOAD_PFS_ERR_NEW_PACK;
    }

    for (bank_idx = 0; bank_idx < (s32)pfs->banks; bank_idx++) {
        s32 start_page;
        s32 page_idx;

        status = LevelLoad_Update_0018(pfs, &inode, LEVEL_LOAD_PFS_READ, bank_idx);
        if (status != 0) {
            return status;
        }

        start_page = (bank_idx == 0) ? pfs->inode_start_page : 1;
        for (page_idx = start_page; page_idx < LEVEL_LOAD_PFS_INODE_PAGES; page_idx++) {
            if (inode.pages[page_idx] == LEVEL_LOAD_PFS_PAGE_NOT_USED) {
                free_pages++;
            }
        }
    }

    *bytes_free = free_pages << 8;
    return 0;
}

s32 LevelLoad_Update_0002(s32 queue_addr, s32 channel) {
    LevelLoadMesgQueue *queue = (LevelLoadMesgQueue *)(uintptr_t)(u32)queue_addr;
    LevelLoadContStatus cont_status;
    void *recv_mesg = NULL;
    s32 dma_status;

    LevelLoad_Get_0003(channel);
    __osPfsSelectBank(LEVEL_LOAD_OS_WRITE, gWorldState_0103);
    osRecvMesg(queue, &recv_mesg, LEVEL_LOAD_OS_MESG_BLOCK);

    dma_status = __osPfsSelectBank(LEVEL_LOAD_OS_READ, gWorldState_0103);
    osRecvMesg(queue, &recv_mesg, LEVEL_LOAD_OS_MESG_BLOCK);

    LevelLoad_Get_0004(channel, &cont_status);

    if (((cont_status.status & LEVEL_LOAD_CONT_CARD_ON) != 0U) &&
        ((cont_status.status & LEVEL_LOAD_CONT_CARD_PULL) != 0U)) {
        return LEVEL_LOAD_PFS_ERR_NEW_PACK;
    }

    if ((cont_status.err_no != 0U) ||
        ((cont_status.status & LEVEL_LOAD_CONT_CARD_ON) == 0U)) {
        return LEVEL_LOAD_PFS_ERR_NOPACK;
    }

    if ((cont_status.status & LEVEL_LOAD_CONT_ADDR_CRC_ER) != 0U) {
        return LEVEL_LOAD_PFS_ERR_CONTRFAIL;
    }

    return dma_status;
}

void LevelLoad_Get_0003(s32 channel) {
    void *pif_raw = gWorldState_0103;
    LevelLoadPifRam *pif_ram = pif_raw;
    s32 offset;

    pif_ram->pif_status = LEVEL_LOAD_PIF_STATUS_SEND;
    gWorldState_0102 = 0;

    for (offset = 0; offset < channel; offset++) {
        pif_ram->data.bytes[offset] = 0U;
    }

    pif_ram->data.bytes[offset + 0] = LEVEL_LOAD_CONT_TX_SIZE;
    pif_ram->data.bytes[offset + 1] = LEVEL_LOAD_CONT_RX_SIZE;
    pif_ram->data.bytes[offset + 2] = 0U;
    pif_ram->data.bytes[offset + 3] = LEVEL_LOAD_PIF_SYNC_BYTE;
    pif_ram->data.bytes[offset + 4] = LEVEL_LOAD_PIF_SYNC_BYTE;
    pif_ram->data.bytes[offset + 5] = LEVEL_LOAD_PIF_SYNC_BYTE;
    pif_ram->data.bytes[offset + 6] = LEVEL_LOAD_PIF_END_BYTE;
}

void LevelLoad_Get_0004(s32 channel, void *status_out_raw) {
    void *pif_raw = gWorldState_0103;
    const LevelLoadPifRam *pif_ram = pif_raw;
    LevelLoadContStatus *status_out = status_out_raw;
    s32 offset = (channel > 0) ? channel : 0;
    u8 err_no = (u8)((pif_ram->data.bytes[offset + 1] & LEVEL_LOAD_CONT_ERR_MASK) >> 4);

    status_out->err_no = err_no;
    if (err_no == 0U) {
        u32 type_lo = (u32)pif_ram->data.bytes[offset + 3];
        u32 type_hi = (u32)pif_ram->data.bytes[offset + 4];

        status_out->type = (u16)(type_lo | (type_hi << 8));
        status_out->status = pif_ram->data.bytes[offset + 5];
    }
}

s32 LevelLoad_Update_0005(s32 queue_addr, void *pfs_raw, s32 channel) {
    LevelLoadPfs *pfs = pfs_raw;
    LevelLoadPackId primary_id;
    LevelLoadPackId repaired_id;
    LevelLoadPackId *active_id;
    u16 checksum;
    u16 inverted_checksum;
    s32 status;

    __osSdkHelper_046();
    status = LevelLoad_Update_0002(queue_addr, channel);
    __osSdkHelper_047(0);
    if (status != 0) {
        return status;
    }

    pfs->queue = queue_addr;
    pfs->channel = channel;
    pfs->status = 0;
    pfs->activebank = 0U;

    status = LevelLoad_Update_0022(pfs);
    if (status != 0) {
        return status;
    }

    status = __osSdkHelper_040(pfs->queue, pfs->channel, LEVEL_LOAD_PFS_ID_SECTOR, primary_id.bytes);
    if (status != 0) {
        return status;
    }

    LevelLoad_Get_0020(&primary_id, &checksum, &inverted_checksum);
    active_id = &primary_id;

    if ((primary_id.fields.checksum != checksum) ||
        (primary_id.fields.inverted_checksum != inverted_checksum)) {
        status = LevelLoad_Update_0016(pfs, active_id);
        if (status != 0) {
            return status;
        }
    }

    if ((active_id->fields.device_id & 1U) == 0U) {
        LevelLoadPackId *bad_id = active_id;

        active_id = &repaired_id;
        status = LevelLoad_Update_0015(pfs, bad_id, active_id);
        if (status != 0) {
            return status;
        }
        if ((repaired_id.fields.device_id & 1U) == 0U) {
            return LEVEL_LOAD_PFS_ERR_DEVICE;
        }
    }

    status = LevelLoad_ApplyPackId(pfs, active_id);
    if (status != 0) {
        return status;
    }

    status = LevelLoad_Update_0006(pfs);
    pfs->status |= LEVEL_LOAD_PFS_INITIALIZED;
    return status;
}

s32 LevelLoad_Update_0006(void *pfs_raw) {
    LevelLoadPfs *pfs = pfs_raw;
    LevelLoadPfsInode checked_inode;
    LevelLoadPfsInode loaded_inode;
    LevelLoadPfsDir dir_entry;
    u16 start_pages[LEVEL_LOAD_PFS_DIR_ENTRIES];
    LevelLoadPfsInodeCache cache;
    s32 repaired_count = 0;
    s32 dir_idx;
    s32 bank_idx;
    s32 status;

    status = LevelLoad_Update_0021(pfs);
    if (status == LEVEL_LOAD_PFS_ERR_NEW_PACK) {
        status = LevelLoad_Update_0017(pfs);
    }
    if (status != 0) {
        return status;
    }

    status = LevelLoad_Update_0007(pfs, &cache);
    if (status != 0) {
        return status;
    }

    for (dir_idx = 0; dir_idx < pfs->dir_size; dir_idx++) {
        s32 dir_sector = (pfs->dir_table + dir_idx) & 0xFFFF;
        s32 needs_clear = 0;

        status = __osSdkHelper_040(pfs->queue, pfs->channel, dir_sector, &dir_entry);
        if (status != 0) {
            return status;
        }

        if ((dir_entry.company_code != 0U) || (dir_entry.game_code != 0U)) {
            if ((dir_entry.company_code == 0U) || (dir_entry.game_code == 0U)) {
                needs_clear = 1;
            } else {
                s32 expected_refs = 0;
                s32 ref_diff = 0;
                u16 cur_page = dir_entry.start_page;
                u32 loaded_bank = LEVEL_LOAD_PFS_INVALID_BANK;

                while (LevelLoad_IsValidPage(pfs, cur_page) != 0) {
                    u32 cur_bank = (u32)cur_page >> 8;
                    s32 packed_page;

                    if (loaded_bank != cur_bank) {
                        loaded_bank = cur_bank;
                        status = LevelLoad_Update_0018(pfs, &loaded_inode, LEVEL_LOAD_PFS_READ, (s32)cur_bank);
                        if ((status != 0) && (status != LEVEL_LOAD_PFS_ERR_INCONSISTENT)) {
                            return status;
                        }
                    }

                    packed_page = (s32)((u32)cur_page << 16);
                    ref_diff = LevelLoad_Update_0008(pfs, packed_page, &cache) - expected_refs;
                    expected_refs = 1;
                    if (ref_diff != 0) {
                        break;
                    }

                    cur_page = loaded_inode.pages[cur_page & 0xFFU];
                }

                if ((ref_diff != 0) || (cur_page != LEVEL_LOAD_PFS_EOF)) {
                    needs_clear = 1;
                }
            }
        }

        if (needs_clear != 0) {
            dir_entry.company_code = 0U;
            dir_entry.game_code = 0U;
            dir_entry.start_page = 0U;
            dir_entry.status = 0U;
            dir_entry.data_sum = 0U;

            status = LevelLoad_SelectBankZero(pfs);
            if (status != 0) {
                return status;
            }

            status = __osSdkHelper_042(pfs->queue, pfs->channel, dir_sector, &dir_entry, 0);
            repaired_count++;
            if (status != 0) {
                return status;
            }
        }
    }

    for (dir_idx = 0; dir_idx < pfs->dir_size; dir_idx++) {
        s32 dir_sector = (pfs->dir_table + dir_idx) & 0xFFFF;

        status = __osSdkHelper_040(pfs->queue, pfs->channel, dir_sector, &dir_entry);
        if (status != 0) {
            return status;
        }

        if ((dir_entry.company_code == 0U) ||
            (dir_entry.game_code == 0U) ||
            (dir_entry.start_page < (u16)pfs->inode_start_page)) {
            start_pages[dir_idx] = 0U;
        } else {
            start_pages[dir_idx] = dir_entry.start_page;
        }
    }

    for (bank_idx = 0; bank_idx < (s32)pfs->banks; bank_idx++) {
        s32 start_page;
        s32 page_idx;

        status = LevelLoad_Update_0018(pfs, &loaded_inode, LEVEL_LOAD_PFS_READ, bank_idx);
        if ((status != 0) && (status != LEVEL_LOAD_PFS_ERR_INCONSISTENT)) {
            return status;
        }

        start_page = (bank_idx == 0) ? pfs->inode_start_page : 1;
        for (page_idx = 0; page_idx < start_page; page_idx++) {
            checked_inode.pages[page_idx] = loaded_inode.pages[page_idx];
        }
        for (; page_idx < LEVEL_LOAD_PFS_INODE_PAGES; page_idx++) {
            checked_inode.pages[page_idx] = LEVEL_LOAD_PFS_PAGE_NOT_USED;
        }

        for (dir_idx = 0; dir_idx < pfs->dir_size; dir_idx++) {
            while ((((u32)start_pages[dir_idx] >> 8) == (u32)bank_idx) &&
                   (start_pages[dir_idx] >= (u16)pfs->inode_start_page)) {
                u8 page_num = (u8)(start_pages[dir_idx] & 0xFFU);
                u16 next_page = loaded_inode.pages[page_num];

                checked_inode.pages[page_num] = next_page;
                start_pages[dir_idx] = next_page;
            }
        }

        status = LevelLoad_Update_0018(pfs, &checked_inode, LEVEL_LOAD_PFS_WRITE, bank_idx);
        if (status != 0) {
            return status;
        }
    }

    if (repaired_count != 0) {
        pfs->status |= LEVEL_LOAD_PFS_CORRUPTED;
    } else {
        pfs->status &= ~LEVEL_LOAD_PFS_CORRUPTED;
    }

    return 0;
}

s32 LevelLoad_Update_0007(void *pfs_raw, void *cache_raw) {
    LevelLoadPfs *pfs = pfs_raw;
    LevelLoadPfsInodeCache *cache = cache_raw;
    LevelLoadPfsInode loaded_inode;
    s32 idx;
    s32 bank_idx;

    for (idx = 0; idx < 256; idx++) {
        cache->map[idx] = 0U;
    }
    cache->bank = LEVEL_LOAD_PFS_INVALID_BANK;

    for (bank_idx = 0; bank_idx < (s32)pfs->banks; bank_idx++) {
        s32 start_page = (bank_idx == 0) ? pfs->inode_start_page : 1;
        s32 status = LevelLoad_Update_0018(pfs, &loaded_inode, LEVEL_LOAD_PFS_READ, bank_idx);
        s32 page_idx;

        if ((status != 0) && (status != LEVEL_LOAD_PFS_ERR_INCONSISTENT)) {
            return status;
        }

        for (page_idx = start_page; page_idx < LEVEL_LOAD_PFS_INODE_PAGES; page_idx++) {
            u16 entry = loaded_inode.pages[page_idx];

            if ((s32)entry >= pfs->inode_start_page) {
                u32 ref_bank = (u32)entry >> 8;

                if (ref_bank != (u32)bank_idx) {
                    u32 map_idx = (((u32)entry & 0xFFU) >> 2) + ((ref_bank & 7U) << 5);

                    cache->map[map_idx] |= (u8)(1U << ((u32)bank_idx & 7U));
                }
            }
        }
    }

    return 0;
}

s32 LevelLoad_Update_0008(void *pfs_raw, s32 target_page_packed, void *cache_raw) {
    LevelLoadPfs *pfs = pfs_raw;
    LevelLoadPfsInodeCache *cache = cache_raw;
    u16 target_page = (u16)((u32)target_page_packed >> 16);
    u32 target_bank = (u32)target_page >> 8;
    u32 map_idx = (((u32)target_page & 0xFFU) >> 2) + ((target_bank & 7U) << 5);
    s32 ref_count = 0;
    s32 bank_idx;

    for (bank_idx = 0; bank_idx < (s32)pfs->banks; bank_idx++) {
        s32 start_page = (bank_idx == 0) ? pfs->inode_start_page : 1;
        s32 page_idx;

        if ((u32)bank_idx != target_bank) {
            if (((cache->map[map_idx] >> ((u32)bank_idx & 7U)) & 1U) == 0U) {
                continue;
            }
        }

        if ((u32)bank_idx != (u32)cache->bank) {
            s32 status = LevelLoad_Update_0018(pfs, &cache->inode, LEVEL_LOAD_PFS_READ, bank_idx);

            if ((status != 0) && (status != LEVEL_LOAD_PFS_ERR_INCONSISTENT)) {
                return status;
            }
            cache->bank = (u8)bank_idx;
        }

        for (page_idx = start_page; (page_idx < LEVEL_LOAD_PFS_INODE_PAGES) && (ref_count < 2); page_idx++) {
            if (cache->inode.pages[page_idx] == target_page) {
                ref_count++;
            }
        }

        if (ref_count >= 2) {
            return 2;
        }
    }

    return ref_count;
}

s32 LevelLoad_Update_0009(s32 queue_addr, void *pattern_out_raw) {
    LevelLoadMesgQueue *queue = (LevelLoadMesgQueue *)(uintptr_t)(u32)queue_addr;
    u8 *pattern_out = pattern_out_raw;
    LevelLoadContStatus cont_statuses[LEVEL_LOAD_PFS_MAX_CONTROLLERS];
    void *recv_mesg = NULL;
    u8 cont_bitpattern = 0U;
    u8 pak_bitpattern = 0U;
    s32 retries = LEVEL_LOAD_PFS_PLUG_RETRIES;
    s32 dma_status;
    s32 idx;

    __osSdkHelper_046();

    do {
        LevelLoad_Get_0010(0);
        __osPfsSelectBank(LEVEL_LOAD_OS_WRITE, gWorldState_0103);
        osRecvMesg(queue, &recv_mesg, LEVEL_LOAD_OS_MESG_BLOCK);

        dma_status = __osPfsSelectBank(LEVEL_LOAD_OS_READ, gWorldState_0103);
        osRecvMesg(queue, &recv_mesg, LEVEL_LOAD_OS_MESG_BLOCK);

        LevelLoad_Get_0011(&cont_bitpattern, cont_statuses);

        for (idx = 0; idx < (s32)gWorldState_0101; idx++) {
            if ((cont_statuses[idx].status & LEVEL_LOAD_CONT_ADDR_CRC_ER) == 0U) {
                retries--;
                break;
            }
        }
        if (idx == (s32)gWorldState_0101) {
            retries = 0;
        }
    } while (retries > 0);

    for (idx = 0; idx < (s32)gWorldState_0101; idx++) {
        if ((cont_statuses[idx].err_no == 0U) &&
            ((cont_statuses[idx].status & LEVEL_LOAD_CONT_CARD_ON) != 0U)) {
            pak_bitpattern |= (u8)(1U << idx);
        }
    }

    __osSdkHelper_047(idx);
    *pattern_out = pak_bitpattern;
    return dma_status;
}

void LevelLoad_Get_0010(s8 cmd) {
    void *pif_raw = gWorldState_0103;
    LevelLoadPifRam *pif_ram = pif_raw;
    s32 idx;

    gWorldState_0102 = cmd;
    pif_ram->pif_status = LEVEL_LOAD_PIF_STATUS_SEND;

    for (idx = 0; idx < (s32)gWorldState_0101; idx++) {
        pif_ram->data.entries[idx].lead_sync = LEVEL_LOAD_PIF_SYNC_BYTE;
        pif_ram->data.entries[idx].tx_size = LEVEL_LOAD_CONT_TX_SIZE;
        pif_ram->data.entries[idx].rx_size = LEVEL_LOAD_CONT_RX_SIZE;
        pif_ram->data.entries[idx].cmd = (u8)cmd;
        pif_ram->data.entries[idx].type_lo = LEVEL_LOAD_PIF_SYNC_BYTE;
        pif_ram->data.entries[idx].type_hi = LEVEL_LOAD_PIF_SYNC_BYTE;
        pif_ram->data.entries[idx].status = LEVEL_LOAD_PIF_SYNC_BYTE;
        pif_ram->data.entries[idx].trail_sync = LEVEL_LOAD_PIF_SYNC_BYTE;
    }

    pif_ram->data.bytes[idx * 8] = LEVEL_LOAD_PIF_END_BYTE;
}

s32 LevelLoad_Get_0011(void *pattern_out_raw, void *status_out_raw) {
    void *pif_raw = gWorldState_0103;
    const LevelLoadPifRam *pif_ram = pif_raw;
    u8 *pattern_out = pattern_out_raw;
    LevelLoadContStatus *status_out = status_out_raw;
    u8 bitpattern = 0U;
    s32 idx;

    for (idx = 0; idx < (s32)gWorldState_0101; idx++) {
        const LevelLoadPifContEntry *entry = &pif_ram->data.entries[idx];
        u8 err_no = (u8)((entry->rx_size & LEVEL_LOAD_CONT_ERR_MASK) >> 4);

        status_out[idx].err_no = err_no;
        if (err_no == 0U) {
            status_out[idx].type = (u16)((u32)entry->type_lo | ((u32)entry->type_hi << 8));
            status_out[idx].status = entry->status;
            bitpattern |= (u8)(1U << idx);
        }
    }

    *pattern_out = bitpattern;
    return 0;
}

s32 LevelLoad_Update_0012(
    void *pfs_raw,
    s32 file_no,
    s32 flag,
    s32 offset,
    s32 nbytes,
    s32 data_buf_addr) {
    LevelLoadPfs *pfs = pfs_raw;
    LevelLoadPfsBlock *data_buf = (LevelLoadPfsBlock *)(uintptr_t)(u32)data_buf_addr;
    LevelLoadPfsDir dir_entry;
    LevelLoadPfsInode inode;
    u8 rw_flag = (u8)flag;
    u8 cached_bank = LEVEL_LOAD_PFS_INVALID_BANK;
    u16 cur_page;
    s32 dir_sector;
    s32 block_in_page;
    s32 blocks_remaining;
    s32 status;

    if ((file_no >= pfs->dir_size) || (file_no < 0)) {
        return LEVEL_LOAD_PFS_ERR_INVALID;
    }
    if ((nbytes <= 0) || ((nbytes & (LEVEL_LOAD_PFS_BLOCK_SIZE - 1)) != 0)) {
        return LEVEL_LOAD_PFS_ERR_INVALID;
    }
    if ((offset < 0) || ((offset & (LEVEL_LOAD_PFS_BLOCK_SIZE - 1)) != 0)) {
        return LEVEL_LOAD_PFS_ERR_INVALID;
    }
    if ((pfs->status & LEVEL_LOAD_PFS_INITIALIZED) == 0) {
        return LEVEL_LOAD_PFS_ERR_INVALID;
    }

    if (LevelLoad_Update_0021(pfs) == LEVEL_LOAD_PFS_ERR_NEW_PACK) {
        return LEVEL_LOAD_PFS_ERR_NEW_PACK;
    }

    status = LevelLoad_SelectBankZero(pfs);
    if (status != 0) {
        return status;
    }

    dir_sector = (pfs->dir_table + file_no) & 0xFFFF;
    status = __osSdkHelper_040(pfs->queue, pfs->channel, dir_sector, &dir_entry);
    if (status != 0) {
        return status;
    }

    if ((dir_entry.company_code == 0U) || (dir_entry.game_code == 0U)) {
        return LEVEL_LOAD_PFS_ERR_INVALID;
    }

    status = LevelLoad_ValidatePage(pfs, dir_entry.start_page);
    if (status != 0) {
        return status;
    }

    if ((rw_flag == LEVEL_LOAD_PFS_READ) && ((dir_entry.status & LEVEL_LOAD_PFS_DIR_WRITTEN) == 0U)) {
        return LEVEL_LOAD_PFS_ERR_BAD_DATA;
    }

    block_in_page = offset / LEVEL_LOAD_PFS_BLOCK_SIZE;
    cur_page = dir_entry.start_page;

    while (block_in_page >= LEVEL_LOAD_PFS_BLOCKS_PER_PAGE) {
        u8 cur_bank = (u8)(cur_page >> 8);

        if (cur_bank != cached_bank) {
            cached_bank = cur_bank;
            status = LevelLoad_Update_0018(pfs, &inode, LEVEL_LOAD_PFS_READ, (s32)cur_bank);
            if (status != 0) {
                return status;
            }
        }

        cur_page = inode.pages[cur_page & 0xFFU];
        status = LevelLoad_ValidatePage(pfs, cur_page);
        if (status != 0) {
            return status;
        }
        block_in_page -= LEVEL_LOAD_PFS_BLOCKS_PER_PAGE;
    }

    blocks_remaining = nbytes / LEVEL_LOAD_PFS_BLOCK_SIZE;
    while (blocks_remaining > 0) {
        u8 cur_bank;
        s32 sector;

        if (block_in_page == LEVEL_LOAD_PFS_BLOCKS_PER_PAGE) {
            cur_bank = (u8)(cur_page >> 8);
            if (cur_bank != cached_bank) {
                cached_bank = cur_bank;
                status = LevelLoad_Update_0018(pfs, &inode, LEVEL_LOAD_PFS_READ, (s32)cur_bank);
                if (status != 0) {
                    return status;
                }
            }

            cur_page = inode.pages[cur_page & 0xFFU];
            status = LevelLoad_ValidatePage(pfs, cur_page);
            if (status != 0) {
                return status;
            }
            block_in_page = 0;
        }

        cur_bank = (u8)(cur_page >> 8);
        if (pfs->activebank != cur_bank) {
            pfs->activebank = cur_bank;
            status = LevelLoad_Update_0022(pfs);
            if (status != 0) {
                return status;
            }
        }

        sector = ((((s32)(cur_page & 0xFFU)) << 3) + block_in_page) & 0xFFFF;
        if (rw_flag == LEVEL_LOAD_PFS_READ) {
            status = __osSdkHelper_040(pfs->queue, pfs->channel, sector, data_buf->bytes);
        } else {
            status = __osSdkHelper_042(pfs->queue, pfs->channel, sector, data_buf->bytes, 0);
        }
        if (status != 0) {
            return status;
        }

        data_buf++;
        blocks_remaining--;
        block_in_page++;
    }

    if ((rw_flag == LEVEL_LOAD_PFS_WRITE) && ((dir_entry.status & LEVEL_LOAD_PFS_DIR_WRITTEN) == 0U)) {
        dir_entry.status |= LEVEL_LOAD_PFS_DIR_WRITTEN;
        pfs->activebank = 0U;
        status = LevelLoad_Update_0022(pfs);
        if (status != 0) {
            return status;
        }

        status = __osSdkHelper_042(pfs->queue, pfs->channel, dir_sector, &dir_entry, 0);
        if (status != 0) {
            return status;
        }
    }

    return 0;
}

s32 LevelLoad_Update_0013(void *pfs_raw) {
    LevelLoadPfs *pfs = pfs_raw;
    LevelLoadPackId primary_id;
    LevelLoadPackId repaired_id;
    LevelLoadPackId *active_id;
    u16 checksum;
    u16 inverted_checksum;
    s32 status;

    status = LevelLoad_SelectBankZero(pfs);
    if (status != 0) {
        return status;
    }

    status = __osSdkHelper_040(pfs->queue, pfs->channel, LEVEL_LOAD_PFS_ID_SECTOR, primary_id.bytes);
    if (status != 0) {
        return status;
    }

    LevelLoad_Get_0020(&primary_id, &checksum, &inverted_checksum);
    active_id = &primary_id;

    if ((primary_id.fields.checksum != checksum) ||
        (primary_id.fields.inverted_checksum != inverted_checksum)) {
        status = LevelLoad_Update_0016(pfs, active_id);
        if (status == LEVEL_LOAD_PFS_ERR_ID_FATAL) {
            LevelLoadPackId *bad_id = active_id;

            active_id = &repaired_id;
            status = LevelLoad_Update_0015(pfs, bad_id, active_id);
            if (status != 0) {
                return status;
            }
        } else if (status != 0) {
            return status;
        }
    }

    if ((active_id->fields.device_id & 1U) == 0U) {
        LevelLoadPackId *bad_id = active_id;

        active_id = &repaired_id;
        status = LevelLoad_Update_0015(pfs, bad_id, active_id);
        if (status != 0) {
            return status;
        }
        if ((repaired_id.fields.device_id & 1U) == 0U) {
            return LEVEL_LOAD_PFS_ERR_DEVICE;
        }
    }

    return LevelLoad_ApplyPackId(pfs, active_id);
}
