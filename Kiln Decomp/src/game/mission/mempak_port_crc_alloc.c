/* Controller Pak port selection, Rumble Pak detection, N64 character encoding,
 * CRC-32 hashing, and libultra OSPfs file allocation/deletion routines. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mempak_port_crc_alloc.h"

static const char kMissionPakN64Charset[MISSION_PAK_CHARSET_LEN + 1U] =
    " ~~~~~~~~~~~~~~ 0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ!\"#'*+,-./:=?@";

static s32 *MissionPak_GetPakTypes(void) {
    void *raw = gMissionState_0790;

    return raw;
}

static s32 *MissionPak_GetPakStatus(void) {
    void *raw = gMissionState_0791;

    return raw;
}

static MissionPakRumbleSlot *MissionPak_GetRumbleSlots(void) {
    void *raw = &gMissionState_0789;

    return raw;
}

static MissionPakContErrorSlot *MissionPak_GetContErrors(void) {
    void *raw = gCoreState_0101;

    return raw;
}

static MissionPakWordSlot *MissionPak_GetInitFlagSlot(void) {
    void *raw = kMissionTable_0689;

    return raw;
}

static s32 MissionPfs_ClearPageImpl(MissionPfs *pfs, s32 page, void *zero_block, s8 bank) {
    s32 status;
    s32 base_sector;
    s32 block_idx;

    pfs->activebank = (u8)bank;
    status = LevelLoad_Update_0022(pfs);
    if (status != 0) {
        return status;
    }

    base_sector = page << 3;
    for (block_idx = 0; block_idx < MISSION_PFS_BLOCKS_PER_PAGE; block_idx++) {
        s32 sector = (base_sector + block_idx) & 0xFFFF;

        status = __osSdkHelper_042(pfs->queue, pfs->channel, sector, zero_block, 0);
        if (status != 0) {
            break;
        }
    }

    pfs->activebank = 0U;
    return LevelLoad_Update_0022(pfs);
}

s32 MissionText_Get_0139(s32 port) {
    s32 *pak_types = MissionPak_GetPakTypes();
    s32 *pak_status = MissionPak_GetPakStatus();

    if (pak_types[port] == MISSION_PAK_TYPE_MEMPAK) {
        return pak_status[port] == MISSION_PAK_ERR_INCONSISTENT;
    }
    return 0;
}

s32 MissionText_Update_0140(void *out_port_raw, s32 current_port) {
    s32 *out_port = out_port_raw;
    s32 *pak_types = MissionPak_GetPakTypes();
    s32 *pak_status = MissionPak_GetPakStatus();
    s32 candidate = current_port + 1;

    MissionText_Update_0120();

    for (;;) {
        s32 status = MISSION_PAK_ERR_NO_PAK;

        if (candidate == MISSION_PAK_PORT_COUNT) {
            candidate = 0;
        }
        if (pak_types[candidate] == MISSION_PAK_TYPE_MEMPAK) {
            status = pak_status[candidate];
        }
        if (status != MISSION_PAK_ERR_NO_PAK) {
            *out_port = candidate;
            return 1;
        }
        if (candidate == current_port) {
            return 0;
        }
        candidate++;
    }
}

s32 MissionText_Update_0141(void *out_port_raw, s32 current_port) {
    s32 *out_port = out_port_raw;
    s32 *pak_types = MissionPak_GetPakTypes();
    s32 *pak_status = MissionPak_GetPakStatus();
    s32 candidate = current_port - 1;

    MissionText_Update_0120();

    for (;;) {
        s32 status = MISSION_PAK_ERR_NO_PAK;

        if (candidate < 0) {
            candidate = MISSION_PAK_PORT_COUNT - 1;
        }
        if (pak_types[candidate] == MISSION_PAK_TYPE_MEMPAK) {
            status = pak_status[candidate];
        }
        if (status != MISSION_PAK_ERR_NO_PAK) {
            *out_port = candidate;
            return 1;
        }
        if (candidate == current_port) {
            return 0;
        }
        candidate--;
    }
}

s32 MissionText_Update_0142(void *out_port_raw) {
    s32 *out_port = out_port_raw;
    s32 *pak_types = MissionPak_GetPakTypes();
    s32 *pak_status = MissionPak_GetPakStatus();
    s32 port;

    MissionText_Update_0120();

    for (port = 0; port < MISSION_PAK_PORT_COUNT; port++) {
        s32 status = MISSION_PAK_ERR_NO_PAK;

        if (pak_types[port] == MISSION_PAK_TYPE_MEMPAK) {
            status = pak_status[port];
        }
        if (status != MISSION_PAK_ERR_NO_PAK) {
            *out_port = port;
            return 1;
        }
    }
    return 0;
}

s32 MissionText_Update_0143(s32 port) {
    MissionPakRumbleSlot *rumble_slots = MissionPak_GetRumbleSlots();
    MissionPakContErrorSlot *cont_errors = MissionPak_GetContErrors();
    MissionPakRumbleSlot *slot = &rumble_slots[port];

    if (cont_errors[port].error_code == 0U) {
        u8 detected = (__osSdkHelper_039(&gCoreState_0103, &slot->pfs, (s8)port) == 0) ? 1U : 0U;

        slot->detected = detected;
        return (s32)detected;
    }

    slot->detected = 0U;
    return 0;
}

void MissionText_Get_0144(s32 src_addr, void *dst_raw, s32 length) {
    MissionPakByteBuffer *src = (MissionPakByteBuffer *)(uintptr_t)(u32)src_addr;
    u8 *dst = dst_raw;
    s32 i;

    for (i = 0; i < length; i++) {
        u8 code = src->bytes[i];

        if (code >= MISSION_PAK_CHARSET_LEN) {
            dst[i] = (u8)MISSION_PAK_INVALID_CHAR;
        } else {
            dst[i] = (u8)kMissionPakN64Charset[code];
        }
    }
}

void MissionText_Update_0145(void *ascii_raw, void *n64_raw, s32 length) {
    u8 *ascii_buf = ascii_raw;
    u8 *n64_buf = n64_raw;
    s32 reached_nul = 0;
    s32 i;

    for (i = 0; i < length; i++) {
        u8 upper_ch = (u8)AnimPose_Calc_0117((s32)ascii_buf[i]);

        ascii_buf[i] = upper_ch;
        if ((upper_ch == 0U) || (reached_nul != 0)) {
            reached_nul = 1;
            n64_buf[i] = 0U;
        } else {
            u32 code = 0U;

            while (code < MISSION_PAK_CHARSET_LEN) {
                if ((u8)kMissionPakN64Charset[code] == upper_ch) {
                    n64_buf[i] = (u8)code;
                    break;
                }
                code++;
            }
            if (code == MISSION_PAK_CHARSET_LEN) {
                n64_buf[i] = 0U;
            }
        }
    }
}

s32 MissionText_Get_0146(void *text_raw, s32 max_index) {
    const u8 *cursor = text_raw;
    s32 remaining = max_index;

    for (;;) {
        if (*cursor == (u8)MISSION_PAK_INVALID_CHAR) {
            return 1;
        }
        cursor++;
        remaining--;
        if (remaining == -1) {
            return 0;
        }
    }
}

u32 MissionText_Stub_0147(s32 byte_count) {
    return ((u32)(byte_count + (MISSION_PFS_PAGE_SIZE - 1))) >> MISSION_PFS_PAGE_SHIFT;
}

s32 MissionText_Get_0148(u32 data_addr, s32 length, s32 seed) {
    MissionPakByteBuffer *data = (MissionPakByteBuffer *)(uintptr_t)data_addr;
    u32 crc_table[MISSION_PAK_CRC32_TABLE_SIZE];
    u32 entry;
    u32 crc;
    s32 i;

    for (entry = 0U; entry < MISSION_PAK_CRC32_TABLE_SIZE; entry++) {
        u32 value = entry;
        u32 bit;

        for (bit = 0U; bit < 8U; bit++) {
            if ((value & 1U) != 0U) {
                value = (value >> 1) ^ MISSION_PAK_CRC32_POLY;
            } else {
                value >>= 1;
            }
        }
        crc_table[entry] = value;
    }

    crc = ~(u32)seed;
    for (i = 0; i < length; i++) {
        u8 byte_val = data->bytes[i];

        crc = crc_table[(crc ^ byte_val) & 0xFFU] ^ ((crc >> 8) & 0x00FFFFFFU);
    }

    return (s32)(~crc);
}

s32 MissionText_Get_0149(void) {
    return MissionPak_GetInitFlagSlot()->value;
}

s32 MissionText_Update_0150(
    void *pfs_raw,
    u16 company_code,
    s32 game_code,
    void *game_name_raw,
    void *ext_name_raw,
    s32 file_size_in_bytes,
    void *file_no_raw) {
    MissionPfs *pfs = pfs_raw;
    u8 *game_name = game_name_raw;
    u8 *ext_name = ext_name_raw;
    s32 *file_no = file_no_raw;
    MissionPfsInode inode;
    MissionPfsInode backup_inode;
    MissionPfsDir dir_entry;
    s32 bytes_free = 0;
    s32 start_page = -1;
    s32 decleared = 0;
    s32 last_page = 0;
    s32 old_last_page = 0;
    s32 pages_needed;
    s32 first_time = 0;
    s32 status;
    s32 dir_sector;
    s32 i;
    u16 first_start_page = 0U;
    u8 old_bank = 0U;
    u8 bank = 0U;

    if ((company_code == 0U) || (game_code == 0)) {
        return MISSION_PFS_ERR_INVALID;
    }

    pages_needed = (file_size_in_bytes + (MISSION_PFS_PAGE_SIZE - 1)) / MISSION_PFS_PAGE_SIZE;
    if ((pfs->status & MISSION_PFS_STATUS_INITIALIZED) == 0) {
        return MISSION_PFS_ERR_INVALID;
    }
    if (LevelLoad_Update_0021(pfs) == MISSION_PFS_ERR_NEW_PACK) {
        return MISSION_PFS_ERR_NEW_PACK;
    }

    status = LevelLoad_Update_0014(
        pfs,
        (s32)company_code,
        game_code,
        (s32)(uintptr_t)game_name,
        (s32)(uintptr_t)ext_name,
        file_no);
    if ((status != 0) && (status != MISSION_PFS_ERR_INVALID)) {
        return status;
    }
    if (*file_no != -1) {
        return MISSION_PFS_ERR_EXIST;
    }

    LevelLoad_Update_0001(pfs, &bytes_free);
    if (bytes_free < file_size_in_bytes) {
        return MISSION_PFS_ERR_DATA_FULL;
    }
    if (pages_needed == 0) {
        return MISSION_PFS_ERR_INVALID;
    }

    status = LevelLoad_Update_0014(pfs, 0, 0, 0, 0, file_no);
    if ((status != 0) && (status != MISSION_PFS_ERR_INVALID)) {
        return status;
    }
    if (*file_no == -1) {
        return MISSION_PFS_ERR_DIR_FULL;
    }

    for (bank = 0U; bank < pfs->banks; bank++) {
        status = LevelLoad_Update_0018(pfs, &inode, MISSION_PFS_READ, (s32)bank);
        if (status != 0) {
            return status;
        }

        status = MissionText_Update_0151(
            pfs,
            (s32)(uintptr_t)&inode,
            pages_needed,
            &start_page,
            bank,
            &decleared,
            &last_page);
        if (status != 0) {
            return status;
        }

        if (start_page != -1) {
            u16 packed_page = (u16)(((u16)bank << 8) | ((u16)start_page & 0xFFU));

            if (first_time == 0) {
                first_start_page = packed_page;
            } else {
                backup_inode.pages[old_last_page] = packed_page;
                status = LevelLoad_Update_0018(pfs, &backup_inode, MISSION_PFS_WRITE, (s32)old_bank);
                if (status != 0) {
                    return status;
                }
            }

            for (i = 0; i < MISSION_PFS_INODE_PAGES; i++) {
                backup_inode.pages[i] = inode.pages[i];
            }

            first_time++;
            old_bank = bank;
            old_last_page = last_page;
            if (decleared >= pages_needed) {
                pages_needed = 0;
                break;
            }
            pages_needed -= decleared;
        }
    }

    if ((pages_needed > 0) || (start_page == -1)) {
        return MISSION_PFS_ERR_INCONSISTENT;
    }

    backup_inode.pages[old_last_page] = (u16)(((u16)bank << 8) | ((u16)start_page & 0xFFU));
    status = LevelLoad_Update_0018(pfs, &backup_inode, MISSION_PFS_WRITE, (s32)old_bank);
    if (status != 0) {
        return status;
    }

    dir_entry.game_code = (u32)game_code;
    dir_entry.company_code = company_code;
    dir_entry.start_page = first_start_page;
    dir_entry.status = 0U;
    dir_entry.dir_reserve_09 = 0U;
    dir_entry.data_sum = 0U;

    for (i = 0; i < MISSION_PFS_GAME_NAME_LEN; i++) {
        dir_entry.game_name[i] = game_name[i];
    }
    for (i = 0; i < MISSION_PFS_EXT_NAME_LEN; i++) {
        dir_entry.ext_name[i] = ext_name[i];
    }

    dir_sector = (((s32)(u16)pfs->dir_table) + (*file_no)) & 0xFFFF;
    return __osSdkHelper_042(pfs->queue, pfs->channel, dir_sector, &dir_entry, 0);
}

s32 MissionText_Update_0151(
    void *pfs_raw,
    s32 inode_addr,
    s32 file_size_in_pages,
    void *first_page_raw,
    u8 bank,
    void *decleared_raw,
    void *last_page_raw) {
    MissionPfs *pfs = pfs_raw;
    MissionPfsInode *inode = (MissionPfsInode *)(uintptr_t)(u32)inode_addr;
    s32 *first_page = first_page_raw;
    s32 *decleared = decleared_raw;
    s32 *last_page = last_page_raw;
    u8 zero_block[MISSION_PFS_BLOCK_SIZE];
    s32 offset;
    s32 start_page;
    s32 old_page;
    s32 page_idx;
    s32 status;
    s32 i;

    offset = (bank == 0U) ? pfs->inode_start_page : 1;
    for (page_idx = offset; page_idx < MISSION_PFS_INODE_PAGES; page_idx++) {
        if (inode->pages[page_idx] == MISSION_PFS_PAGE_NOT_USED) {
            break;
        }
    }

    if (page_idx == MISSION_PFS_INODE_PAGES) {
        *first_page = -1;
        return 0;
    }

    for (i = 0; i < MISSION_PFS_BLOCK_SIZE; i++) {
        zero_block[i] = 0U;
    }

    *decleared = 1;
    old_page = page_idx;
    start_page = page_idx;
    page_idx = old_page + 1;

    while ((*decleared < file_size_in_pages) && (page_idx < MISSION_PFS_INODE_PAGES)) {
        if (inode->pages[page_idx] == MISSION_PFS_PAGE_NOT_USED) {
            inode->pages[old_page] = (u16)(((u16)bank << 8) | (u16)(u8)page_idx);
            status = MissionPfs_ClearPageImpl(pfs, old_page, zero_block, (s8)bank);
            old_page = page_idx;
            if (status != 0) {
                return status;
            }
            (*decleared)++;
        }
        page_idx++;
    }

    *first_page = start_page;
    if ((page_idx == MISSION_PFS_INODE_PAGES) && (*decleared < file_size_in_pages)) {
        *last_page = old_page;
        return 0;
    }

    inode->pages[old_page] = MISSION_PFS_EOF;
    status = MissionPfs_ClearPageImpl(pfs, old_page, zero_block, (s8)bank);
    *last_page = 0;
    return status;
}

void MissionText_Update_0152(void *pfs_raw, s32 page, s32 block_addr, s8 bank) {
    MissionPfs *pfs = pfs_raw;
    MissionPakByteBuffer *zero_block = (MissionPakByteBuffer *)(uintptr_t)(u32)block_addr;

    (void)MissionPfs_ClearPageImpl(pfs, page, zero_block, bank);
}

s32 MissionText_Update_0153(
    void *pfs_raw,
    s32 company_code,
    s32 game_code,
    s32 game_name_addr,
    s32 ext_name_addr) {
    MissionPfs *pfs = pfs_raw;
    MissionPfsInode inode;
    MissionPfsDir dir_entry;
    s32 file_no = -1;
    s32 dir_sector;
    s32 status;
    s32 i;
    u16 company_u16 = (u16)(company_code & 0xFFFF);
    u16 data_sum = 0U;
    u16 last_page = 0U;
    u8 start_page;
    u8 bank;

    if ((company_u16 == 0U) || (game_code == 0)) {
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

    status = LevelLoad_Update_0014(
        pfs,
        (s32)company_u16,
        game_code,
        game_name_addr,
        ext_name_addr,
        &file_no);
    if (status != 0) {
        return status;
    }
    if (file_no == -1) {
        return MISSION_PFS_ERR_INVALID;
    }

    dir_sector = (((s32)(u16)pfs->dir_table) + file_no) & 0xFFFF;
    status = __osSdkHelper_040(pfs->queue, pfs->channel, dir_sector, &dir_entry);
    if (status != 0) {
        return status;
    }

    start_page = (u8)(dir_entry.start_page & 0xFFU);
    bank = (u8)(dir_entry.start_page >> 8);

    while (bank < pfs->banks) {
        status = LevelLoad_Update_0018(pfs, &inode, MISSION_PFS_READ, (s32)bank);
        if (status != 0) {
            return status;
        }

        status = MissionText_Update_0154(
            pfs,
            (s32)(uintptr_t)&inode,
            (s32)start_page,
            (s32)(uintptr_t)&data_sum,
            bank,
            &last_page,
            1);
        if (status != 0) {
            return status;
        }

        status = LevelLoad_Update_0018(pfs, &inode, MISSION_PFS_WRITE, (s32)bank);
        if (status != 0) {
            return status;
        }

        if (last_page == MISSION_PFS_EOF) {
            break;
        }

        bank = (u8)(last_page >> 8);
        start_page = (u8)(last_page & 0xFFU);
    }

    if (bank >= pfs->banks) {
        return MISSION_PFS_ERR_INCONSISTENT;
    }

    dir_entry.game_code = 0U;
    dir_entry.company_code = 0U;
    dir_entry.start_page = 0U;
    dir_entry.data_sum = 0U;
    for (i = 0; i < MISSION_PFS_GAME_NAME_LEN; i++) {
        dir_entry.game_name[i] = 0U;
    }
    for (i = 0; i < MISSION_PFS_EXT_NAME_LEN; i++) {
        dir_entry.ext_name[i] = 0U;
    }
    dir_entry.status = 0U;

    return __osSdkHelper_042(pfs->queue, pfs->channel, dir_sector, &dir_entry, 0);
}

s32 MissionText_Update_0154(
    void *pfs_raw,
    s32 inode_addr,
    s32 initial_page,
    s32 sum_addr,
    u8 bank,
    void *last_page_raw,
    s32 flag) {
    MissionPfs *pfs = pfs_raw;
    MissionPfsInode *inode = (MissionPfsInode *)(uintptr_t)(u32)inode_addr;
    u16 *last_page = last_page_raw;
    u8 page_idx = (u8)(initial_page & 0xFF);
    u16 next_page = inode->pages[page_idx];
    s32 status;

    if (next_page != MISSION_PFS_EOF) {
        s32 min_page = ((next_page >> 8) == 0U) ? pfs->inode_start_page : 1;

        if ((s32)(next_page & 0xFFU) < min_page) {
            return MISSION_PFS_ERR_INCONSISTENT;
        }
    }

    *last_page = next_page;
    if (flag == 1) {
        inode->pages[page_idx] = MISSION_PFS_PAGE_NOT_USED;
    }

    status = MissionText_Update_0155(pfs, (s32)page_idx, sum_addr, (s32)bank);
    if (status != 0) {
        return status;
    }
    if (next_page == MISSION_PFS_EOF) {
        return 0;
    }

    if ((s32)next_page >= pfs->inode_start_page) {
        do {
            s32 cur_page = (s32)(next_page & 0xFFU);

            next_page = inode->pages[cur_page];
            inode->pages[cur_page] = MISSION_PFS_PAGE_NOT_USED;
            status = MissionText_Update_0155(pfs, cur_page, sum_addr, (s32)bank);
            if (status != 0) {
                return status;
            }
        } while (((u8)(next_page >> 8) == bank) && ((s32)next_page >= pfs->inode_start_page));
    }

    *last_page = next_page;
    return 0;
}
