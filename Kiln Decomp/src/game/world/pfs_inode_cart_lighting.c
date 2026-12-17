/* N64 Controller Pak (PFS) file/ID/inode helpers, matrix ring initialization, cartridge index loading, and level lighting setup. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/pfs_inode_cart_lighting.h"

/* Default scene Lights1 block whose mirrored fields correspond to kWorldTable_0002..0004. */
static LevelLoadDefaultLight sDefaultSceneLight = {
    { 0x38U, 0x38U, 0x38U }, 0U,
    { 0x38U, 0x38U, 0x38U }, 0U,
    { 0xFFU, 0xFFU, 0xFFU }, 0U,
    { 0xFFU, 0xFFU, 0xFFU }, 0U,
    { -42, 30, -36 }, 0,
    0U
};

static s32 LevelLoad_SelectBankZero(LevelLoadPfs *pfs) {
    if (pfs->activebank != 0U) {
        pfs->activebank = 0U;
        return LevelLoad_Update_0022(pfs);
    }
    return 0;
}

static void LevelLoad_LoadCartSubIndex(
    void *cart_index,
    s32 cart_rom_addr,
    s32 chunk_index,
    s32 *out_rom_addr,
    void **out_index_ptr,
    void *debug_name) {
    s32 sub_rom_addr = (s32)(uintptr_t)CoreTable_Get_0004(
        (s32)(uintptr_t)cart_index,
        cart_rom_addr,
        chunk_index);

    *out_rom_addr = sub_rom_addr;
    Boot_Update_0025(0, out_index_ptr, sub_rom_addr, debug_name);
}

static void *LevelLoad_LoadCartChunkData(
    void *cart_index,
    s32 chunk_index,
    s32 cart_rom_addr,
    LevelLoadInitContext *level,
    s32 callback_addr,
    void *debug_name) {
    s32 handle_addr = Boot_Update_0026(
        0,
        cart_index,
        chunk_index,
        cart_rom_addr,
        (s32)(uintptr_t)level,
        callback_addr,
        debug_name);
    LevelLoadResourceHandle *handle = (LevelLoadResourceHandle *)(uintptr_t)(u32)handle_addr;

    return handle->data;
}

s32 LevelLoad_Update_0014(
    void *pfs_raw,
    s32 company_code,
    s32 game_code,
    s32 game_name_addr,
    s32 ext_name_addr,
    void *out_file_no_raw) {
    LevelLoadPfs *pfs = pfs_raw;
    const LevelLoadByteBuf *game_name = (const LevelLoadByteBuf *)(uintptr_t)(u32)game_name_addr;
    const LevelLoadByteBuf *ext_name = (const LevelLoadByteBuf *)(uintptr_t)(u32)ext_name_addr;
    s32 *out_file_no = out_file_no_raw;
    LevelLoadPfsDir dir_entry;
    s32 file_idx;

    if (LevelLoad_Update_0021(pfs) == LEVEL_LOAD_PFS_ERR_NEW_PACK) {
        return LEVEL_LOAD_PFS_ERR_NEW_PACK;
    }

    for (file_idx = 0; file_idx < pfs->dir_size; file_idx++) {
        s32 sector = (pfs->dir_table + file_idx) & 0xFFFF;
        s32 status = __osSdkHelper_040(pfs->queue, pfs->channel, sector, &dir_entry);

        if (status != 0) {
            return status;
        }

        if ((dir_entry.company_code == (u16)company_code) &&
            (dir_entry.game_code == (u32)game_code)) {
            s32 mismatch = 0;
            s32 char_idx;

            if (game_name != NULL) {
                for (char_idx = 0; char_idx < LEVEL_LOAD_PFS_GAME_NAME_LEN; char_idx++) {
                    if (dir_entry.game_name[char_idx] != game_name->bytes[char_idx]) {
                        mismatch = 1;
                        break;
                    }
                }
            }

            if ((ext_name != NULL) && (mismatch == 0)) {
                for (char_idx = 0; char_idx < LEVEL_LOAD_PFS_EXT_NAME_LEN; char_idx++) {
                    if (dir_entry.ext_name[char_idx] != ext_name->bytes[char_idx]) {
                        mismatch = 1;
                        break;
                    }
                }
            }

            if (mismatch == 0) {
                *out_file_no = file_idx;
                return 0;
            }
        }
    }

    *out_file_no = -1;
    return LEVEL_LOAD_PFS_ERR_INVALID;
}

s32 LevelLoad_Update_0015(void *pfs_raw, void *bad_id_raw, void *new_id_raw) {
    static const u16 kIdSectors[LEVEL_LOAD_PFS_ID_SECTOR_COUNT] = { 1U, 3U, 4U, 6U };
    LevelLoadPfs *pfs = pfs_raw;
    const LevelLoadPackId *bad_id = bad_id_raw;
    LevelLoadPackId *new_id = new_id_raw;
    LevelLoadByteBuf probe_buf;
    LevelLoadByteBuf verify_buf;
    s32 status;
    s32 bank_count;
    s32 byte_idx;
    s32 sector_idx;

    status = LevelLoad_SelectBankZero(pfs);
    if (status != 0) {
        return status;
    }

    new_id->fields.repaired = 0xFFFFFFFFU;
    new_id->fields.random = (u32)__osGetSR();
    new_id->fields.serial_mid_0 = bad_id->fields.serial_mid_0;
    new_id->fields.serial_mid_1 = bad_id->fields.serial_mid_1;
    new_id->fields.serial_low_0 = bad_id->fields.serial_low_0;
    new_id->fields.serial_low_1 = bad_id->fields.serial_low_1;

    for (bank_count = 0; bank_count < LEVEL_LOAD_PFS_MAX_BANKS; bank_count++) {
        pfs->activebank = (u8)bank_count;
        status = LevelLoad_Update_0022(pfs);
        if (status != 0) {
            return status;
        }

        status = __osSdkHelper_040(pfs->queue, pfs->channel, 0, probe_buf.bytes);
        if (status != 0) {
            return status;
        }

        probe_buf.bytes[0] = (u8)((u32)bank_count | LEVEL_LOAD_PFS_BANK_TAG_BIT);
        for (byte_idx = 1; byte_idx < LEVEL_LOAD_PFS_BLOCK_SIZE; byte_idx++) {
            probe_buf.bytes[byte_idx] = (u8)(~probe_buf.bytes[byte_idx]);
        }

        status = __osSdkHelper_042(pfs->queue, pfs->channel, 0, probe_buf.bytes, 0);
        if (status != 0) {
            return status;
        }

        status = __osSdkHelper_040(pfs->queue, pfs->channel, 0, verify_buf.bytes);
        if (status != 0) {
            return status;
        }

        for (byte_idx = 0; byte_idx < LEVEL_LOAD_PFS_BLOCK_SIZE; byte_idx++) {
            if (verify_buf.bytes[byte_idx] != probe_buf.bytes[byte_idx]) {
                break;
            }
        }
        if (byte_idx != LEVEL_LOAD_PFS_BLOCK_SIZE) {
            break;
        }

        if (bank_count > 0) {
            pfs->activebank = 0U;
            status = LevelLoad_Update_0022(pfs);
            if (status != 0) {
                return status;
            }

            status = __osSdkHelper_040(pfs->queue, pfs->channel, 0, probe_buf.bytes);
            if (status != 0) {
                return status;
            }

            if (probe_buf.bytes[0] != LEVEL_LOAD_PFS_BANK_TAG_BIT) {
                break;
            }
        }
    }

    pfs->activebank = 0U;
    status = LevelLoad_Update_0022(pfs);
    if (status != 0) {
        return status;
    }

    new_id->fields.banks = (u8)bank_count;
    new_id->fields.device_id = (u16)((bad_id->fields.device_id & 0xFFFEU) | ((bank_count > 0) ? 1U : 0U));
    new_id->fields.version = bad_id->fields.version;
    LevelLoad_Get_0020(new_id, &new_id->fields.checksum, &new_id->fields.inverted_checksum);

    for (sector_idx = 0; sector_idx < LEVEL_LOAD_PFS_ID_SECTOR_COUNT; sector_idx++) {
        status = __osSdkHelper_042(pfs->queue, pfs->channel, (s32)kIdSectors[sector_idx], new_id->bytes, 1);
        if (status != 0) {
            return status;
        }
    }

    status = __osSdkHelper_040(pfs->queue, pfs->channel, 1, probe_buf.bytes);
    if (status != 0) {
        return status;
    }

    for (byte_idx = 0; byte_idx < LEVEL_LOAD_PFS_BLOCK_SIZE; byte_idx++) {
        if (probe_buf.bytes[byte_idx] != new_id->bytes[byte_idx]) {
            return LEVEL_LOAD_PFS_ERR_ID_FATAL;
        }
    }

    return 0;
}

s32 LevelLoad_Update_0016(void *pfs_raw, void *pack_id_raw) {
    static const u16 kIdSectors[LEVEL_LOAD_PFS_ID_SECTOR_COUNT] = { 1U, 3U, 4U, 6U };
    LevelLoadPfs *pfs = pfs_raw;
    LevelLoadPackId *pack_id = pack_id_raw;
    s32 status;
    s32 valid_idx;
    s32 sector_idx;

    status = LevelLoad_SelectBankZero(pfs);
    if (status != 0) {
        return status;
    }

    for (valid_idx = 1; valid_idx < LEVEL_LOAD_PFS_ID_SECTOR_COUNT; valid_idx++) {
        u16 checksum;
        u16 inverted_checksum;

        status = __osSdkHelper_040(pfs->queue, pfs->channel, (s32)kIdSectors[valid_idx], pack_id->bytes);
        if (status != 0) {
            return status;
        }

        LevelLoad_Get_0020(pack_id, &checksum, &inverted_checksum);
        if ((pack_id->fields.checksum == checksum) &&
            (pack_id->fields.inverted_checksum == inverted_checksum)) {
            break;
        }
    }

    if (valid_idx == LEVEL_LOAD_PFS_ID_SECTOR_COUNT) {
        return LEVEL_LOAD_PFS_ERR_ID_FATAL;
    }

    for (sector_idx = 0; sector_idx < LEVEL_LOAD_PFS_ID_SECTOR_COUNT; sector_idx++) {
        if (sector_idx != valid_idx) {
            status = __osSdkHelper_042(pfs->queue, pfs->channel, (s32)kIdSectors[sector_idx], pack_id->bytes, 1);
            if (status != 0) {
                return status;
            }
        }
    }

    return 0;
}

s32 LevelLoad_Update_0017(void *pfs_raw) {
    LevelLoadPfs *pfs = pfs_raw;
    LevelLoadPackId primary_id;
    LevelLoadPackId repaired_id;
    LevelLoadPackId *active_id;
    u16 checksum;
    u16 inverted_checksum;
    s32 status;
    s32 byte_idx;

    status = LevelLoad_SelectBankZero(pfs);
    if (status != 0) {
        return status;
    }

    status = __osSdkHelper_040(pfs->queue, pfs->channel, 1, primary_id.bytes);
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

    for (byte_idx = 0; byte_idx < LEVEL_LOAD_PFS_BLOCK_SIZE; byte_idx++) {
        pfs->id[byte_idx] = active_id->bytes[byte_idx];
    }

    pfs->version = (s32)active_id->fields.version;
    pfs->dir_size = LEVEL_LOAD_PFS_DIR_ENTRIES;
    pfs->inode_table = LEVEL_LOAD_PFS_INODE_TABLE_START;
    pfs->banks = active_id->fields.banks;
    pfs->inode_start_page = ((s32)pfs->banks * 2) + 3;
    pfs->minode_table = ((s32)pfs->banks + 1) * LEVEL_LOAD_PFS_INODE_BLOCKS;
    pfs->dir_table = pfs->minode_table + ((s32)pfs->banks * LEVEL_LOAD_PFS_INODE_BLOCKS);

    status = __osSdkHelper_040(pfs->queue, pfs->channel, LEVEL_LOAD_PFS_LABEL_SECTOR, pfs->label);
    return status;
}

s32 LevelLoad_Update_0018(void *pfs_raw, void *inode_raw, s32 flag, s32 bank) {
    LevelLoadPfs *pfs = pfs_raw;
    LevelLoadPfsInode *inode = inode_raw;
    u8 rw_flag = (u8)flag;
    u8 bank_idx = (u8)bank;
    s32 start_page;
    s32 bank_sector_offset;
    s32 block_idx;
    s32 status;

    status = LevelLoad_SelectBankZero(pfs);
    if (status != 0) {
        return status;
    }

    start_page = (bank_idx > 0U) ? 1 : pfs->inode_start_page;

    if (rw_flag == LEVEL_LOAD_PFS_WRITE) {
        s32 checksum = LevelLoad_Get_0019(
            &inode->bytes[start_page * 2],
            (LEVEL_LOAD_PFS_INODE_PAGES - start_page) * 2);

        inode->bytes[1] = (u8)checksum;
    }

    bank_sector_offset = (s32)bank_idx * LEVEL_LOAD_PFS_INODE_BLOCKS;
    for (block_idx = 0; block_idx < LEVEL_LOAD_PFS_INODE_BLOCKS; block_idx++) {
        s32 primary_sector = (pfs->inode_table + bank_sector_offset + block_idx) & 0xFFFF;
        s32 mirror_sector = (pfs->minode_table + bank_sector_offset + block_idx) & 0xFFFF;

        if (rw_flag == LEVEL_LOAD_PFS_WRITE) {
            __osSdkHelper_042(pfs->queue, pfs->channel, primary_sector, inode->blocks[block_idx], 0);
            status = __osSdkHelper_042(pfs->queue, pfs->channel, mirror_sector, inode->blocks[block_idx], 0);
        } else {
            status = __osSdkHelper_040(pfs->queue, pfs->channel, primary_sector, inode->blocks[block_idx]);
        }

        if (status != 0) {
            return status;
        }
    }

    if (rw_flag == LEVEL_LOAD_PFS_READ) {
        s32 checksum = LevelLoad_Get_0019(
            &inode->bytes[start_page * 2],
            (LEVEL_LOAD_PFS_INODE_PAGES - start_page) * 2);

        if ((u8)checksum != inode->bytes[1]) {
            for (block_idx = 0; block_idx < LEVEL_LOAD_PFS_INODE_BLOCKS; block_idx++) {
                s32 mirror_sector = (pfs->minode_table + bank_sector_offset + block_idx) & 0xFFFF;

                __osSdkHelper_040(pfs->queue, pfs->channel, mirror_sector, inode->blocks[block_idx]);
            }

            if ((u8)checksum != inode->bytes[1]) {
                return LEVEL_LOAD_PFS_ERR_INCONSISTENT;
            }

            for (block_idx = 0; block_idx < LEVEL_LOAD_PFS_INODE_BLOCKS; block_idx++) {
                s32 primary_sector = (pfs->inode_table + bank_sector_offset + block_idx) & 0xFFFF;

                __osSdkHelper_042(pfs->queue, pfs->channel, primary_sector, inode->blocks[block_idx], 0);
            }
            return 0;
        }

        for (block_idx = 0; block_idx < LEVEL_LOAD_PFS_INODE_BLOCKS; block_idx++) {
            s32 mirror_sector = (pfs->minode_table + bank_sector_offset + block_idx) & 0xFFFF;

            __osSdkHelper_042(pfs->queue, pfs->channel, mirror_sector, inode->blocks[block_idx], 0);
        }
    }

    return 0;
}

s32 LevelLoad_Get_0019(void *data_raw, s32 length) {
    const u8 *bytes = data_raw;
    u16 sum = 0U;
    s32 i;

    for (i = 0; i < length; i++) {
        sum = (u16)(sum + bytes[i]);
    }
    return (s32)sum;
}

s32 LevelLoad_Get_0020(void *data_raw, void *sum_out_raw, void *inv_sum_out_raw) {
    const LevelLoadPackId *pack_id = data_raw;
    u16 *sum_out = sum_out_raw;
    u16 *inv_sum_out = inv_sum_out_raw;
    s32 i;

    *sum_out = 0U;
    *inv_sum_out = 0U;
    for (i = 0; i < LEVEL_LOAD_PFS_ID_HALFWORDS; i++) {
        u16 word = pack_id->halfwords[i];

        *sum_out = (u16)(*sum_out + word);
        *inv_sum_out = (u16)(*inv_sum_out + (u16)(~word));
    }
    return 0;
}

s32 LevelLoad_Update_0021(void *pfs_raw) {
    LevelLoadPfs *pfs = pfs_raw;
    LevelLoadByteBuf id_buf;
    s32 status;
    s32 byte_idx;

    status = LevelLoad_SelectBankZero(pfs);
    if (status != 0) {
        return status;
    }

    status = __osSdkHelper_040(pfs->queue, pfs->channel, 1, id_buf.bytes);
    if (status != 0) {
        if (status == LEVEL_LOAD_PFS_ERR_NEW_PACK) {
            status = __osSdkHelper_040(pfs->queue, pfs->channel, 1, id_buf.bytes);
            if (status != 0) {
                return status;
            }
        } else {
            return status;
        }
    }

    for (byte_idx = 0; byte_idx < LEVEL_LOAD_PFS_BLOCK_SIZE; byte_idx++) {
        if (pfs->id[byte_idx] != id_buf.bytes[byte_idx]) {
            return LEVEL_LOAD_PFS_ERR_NEW_PACK;
        }
    }

    return 0;
}

s32 LevelLoad_Update_0022(void *pfs_raw) {
    LevelLoadPfs *pfs = pfs_raw;
    u8 bank_buf[LEVEL_LOAD_PFS_BLOCK_SIZE];
    s32 i;

    for (i = 0; i < LEVEL_LOAD_PFS_BLOCK_SIZE; i++) {
        bank_buf[i] = pfs->activebank;
    }
    return __osSdkHelper_042(
        pfs->queue,
        pfs->channel,
        LEVEL_LOAD_PFS_BANK_SELECT_ADDR,
        bank_buf,
        0);
}

void LevelLoad_Update_0023(void *pool_raw, s32 matrices_addr, s32 total_count) {
    LevelLoadMtxPool *pool = pool_raw;
    Matrix4f *matrices = (Matrix4f *)(uintptr_t)(u32)matrices_addr;
    s32 i;

    pool->base_addr = (u32)matrices_addr;
    pool->capacity = total_count / 2;
    for (i = 0; i < total_count; i++) {
        guMtxIdent(&matrices[i]);
    }
    Boot_Get_0053(pool);
}

void LevelLoad_Update_0024(void *level_raw, s32 cart_rom_addr) {
    LevelLoadInitContext *level = level_raw;
    void *world_gate_raw = kWorldTable_0030;
    LevelLoadWordSlot *world_gate = world_gate_raw;
    void *cart_index = NULL;
    void *cart_rom_base = (LevelLoadByteBuf *)(uintptr_t)(u32)cart_rom_addr;
    s32 particle_handle_addr;
    s32 special_obj_slot;

    Anim_Step_0007(level);
    level->slot_00 = 0;
    LevelLoad_Get_0036(level);
    level->slot_04 = 0;
    level->slot_08 = 0;
    level->current_area_id_123e0 = -1;
    level->tick_accum_122f0 = 0.0f;
    level->slot_122dc = 0;
    LevelLoad_Update_0060(gRenderState_0108);

    level->vec_122e0.z = 0.0f;
    level->vec_122e0.y = 0.0f;
    level->vec_122e0.x = 0.0f;
    level->scale_122ec = LEVEL_LOAD_DEFAULT_SCALE;

    Boot_Update_0017();
    Boot_Update_0025(0, &cart_index, cart_rom_addr, "cartridge index");

    LevelLoad_LoadCartSubIndex(
        cart_index, cart_rom_addr, LEVEL_LOAD_CART_LEVELS_IDX,
        &level->levels_rom_0c, &level->levels_index_38, "levels index");

    LevelLoad_LoadCartSubIndex(
        cart_index, cart_rom_addr, LEVEL_LOAD_CART_TEX_SETS_IDX,
        &level->tex_sets_rom_10, &level->tex_sets_index_3c, "texture sets index");

    level->object_types_74 = LevelLoad_LoadCartChunkData(
        cart_index, LEVEL_LOAD_CART_OBJECT_TYPES_IDX, cart_rom_addr, level, 0, "object types");

    LevelLoad_LoadCartSubIndex(
        cart_index, cart_rom_addr, LEVEL_LOAD_CART_OBJECTS_IDX,
        &level->objects_rom_14, &level->objects_index_40, "objects index");

    level->intelligence_64 = LevelLoad_LoadCartChunkData(
        cart_index, LEVEL_LOAD_CART_INTELLIGENCE_IDX, cart_rom_addr, level,
        (s32)(uintptr_t)LevelLoad_Dispatch_0045, "intelligence");

    particle_handle_addr = Boot_Update_0026(
        0,
        cart_index,
        LEVEL_LOAD_CART_PARTICLES_IDX,
        cart_rom_addr,
        (s32)(uintptr_t)level,
        (s32)(uintptr_t)LevelLoad_Update_0044,
        "particle effects");
    level->particle_effects_handle_94 = (LevelLoadResourceHandle *)(uintptr_t)(u32)particle_handle_addr;

    level->object_types_alt_78 = LevelLoad_LoadCartChunkData(
        cart_index, LEVEL_LOAD_CART_OBJ_TYPES_ALT_IDX, cart_rom_addr, level, 0, "object types");

    LevelLoad_LoadCartSubIndex(
        cart_index, cart_rom_addr, LEVEL_LOAD_CART_BINARIES_IDX,
        &level->binaries_rom_18, &level->binaries_index_44, "binaries index");

    level->particle_swooshes_5c = LevelLoad_LoadCartChunkData(
        cart_index, LEVEL_LOAD_CART_SWOOSHES_IDX, cart_rom_addr, level, 0, "particle swooshes");

    level->dynamic_lights_80 = LevelLoad_LoadCartChunkData(
        cart_index, LEVEL_LOAD_CART_DYN_LIGHTS_IDX, cart_rom_addr, level, 0, "dynamic lights");

    level->boot_buf_6c = gBootState_0046;
    level->slot_28 = (s32)(uintptr_t)SwarmOffsetTable_GetEntryWithSize(
        cart_index, cart_rom_base, LEVEL_LOAD_CART_BANK_A_IDX, &level->slot_30);

    level->boot_buf_70 = gBootState_0045;
    level->slot_2c = (s32)(uintptr_t)SwarmOffsetTable_GetEntryWithSize(
        cart_index, cart_rom_base, LEVEL_LOAD_CART_BANK_B_IDX, &level->slot_34);

    level->curves_84 = LevelLoad_LoadCartChunkData(
        cart_index, LEVEL_LOAD_CART_CURVES_IDX, cart_rom_addr, level,
        (s32)(uintptr_t)CoreList_Update_0014, "curves");

    level->rumbles_8c = LevelLoad_LoadCartChunkData(
        cart_index, LEVEL_LOAD_CART_RUMBLES_IDX, cart_rom_addr, level,
        (s32)(uintptr_t)CoreList_Update_0014, "rumbles");

    level->rumble_types_88 = LevelLoad_LoadCartChunkData(
        cart_index, LEVEL_LOAD_CART_RUMBLE_TYPES_IDX, cart_rom_addr, level,
        (s32)(uintptr_t)CoreList_Update_0014, "rumble types");

    level->graphicset_type_7c = LevelLoad_LoadCartChunkData(
        cart_index, LEVEL_LOAD_CART_GRAPHICSET_TYPE, cart_rom_addr, level, 0, "graphicset type");

    LevelLoad_LoadCartSubIndex(
        cart_index, cart_rom_addr, LEVEL_LOAD_CART_GRAPHICSET_IDX,
        &level->graphicset_rom_1c, &level->graphicset_index_48, "graphicset index");

    LevelLoad_LoadCartSubIndex(
        cart_index, cart_rom_addr, LEVEL_LOAD_CART_CINEMAS_IDX,
        &level->cinemas_rom_24, &level->cinemas_index_60, "Cinemas index");

    level->link_group_types_90 = LevelLoad_LoadCartChunkData(
        cart_index, LEVEL_LOAD_CART_LINK_GROUPS_IDX, cart_rom_addr, level, 0, "link group types");

    LevelLoad_Update_0032(level);
    world_gate->value = 1;

    special_obj_slot = RenderSet_Get_0010(level, LEVEL_LOAD_SPECIAL_OBJ_ID);
    if (special_obj_slot == -1) {
        level->cached_geom_1249c.header_w2_08 = 0U;
    } else {
        s32 obj_rom_addr = RenderSet_Update_0035(level, special_obj_slot);
        s32 idx_handle_addr = Boot_Update_0003(
            0, obj_rom_addr, LEVEL_LOAD_OBJ_INDEX_BYTES, 0, 0, 0, "object index", 1);
        LevelLoadResourceHandle *idx_handle =
            (LevelLoadResourceHandle *)(uintptr_t)(u32)idx_handle_addr;

        if (idx_handle != NULL) {
            u32 geom_size = 0U;
            void *obj_rom_base = (LevelLoadByteBuf *)(uintptr_t)(u32)obj_rom_addr;
            void *geom_rom = SwarmOffsetTable_GetEntryWithSize(
                idx_handle->data, obj_rom_base, 1, &geom_size);
            s32 geom_handle_addr = Boot_Update_0003(
                0,
                (s32)(uintptr_t)geom_rom,
                (s32)geom_size,
                0,
                0,
                (s32)(uintptr_t)CoreCtx_Update_0009,
                "geometry",
                1);
            LevelLoadResourceHandle *geom_handle =
                (LevelLoadResourceHandle *)(uintptr_t)(u32)geom_handle_addr;

            if (geom_handle != NULL) {
                SwarmOffsetTable *sub_a = SwarmOffsetTable_GetEntry(geom_handle->data, 2);
                SwarmOffsetTable *sub_b = SwarmOffsetTable_GetEntry(sub_a, 0);
                SwarmOffsetTable *sub_c = SwarmOffsetTable_GetEntry(sub_b, 0);
                const LevelLoadGeomEntry *geom_entry = SwarmOffsetTable_GetEntry(sub_c, 0);

                level->cached_geom_1249c = *geom_entry;
                Boot_Update_0016(0, geom_handle);
            }
            Boot_Update_0016(0, idx_handle);
        }
    }

    level->slot_124cc = 0;
    LevelLoad_Update_0026(level, 0, 0);
}

void LevelLoad_Update_0025(void *level_raw) {
    LevelLoadInitContext *level = level_raw;
    const LevelLoadEnvConfig *config = level->config_12288;
    Vec3f dir_vec;
    f32 dir_len;
    s32 i;

    for (i = 0; i < 3; i++) {
        u8 ambient_ch = config->ambient_rgb[i];
        u8 diffuse_ch = config->diffuse_rgb[i];

        sDefaultSceneLight.ambient_col[i] = ambient_ch;
        kWorldTable_0002[i] = ambient_ch;
        sDefaultSceneLight.diffuse_col[i] = diffuse_ch;
        kWorldTable_0003[i] = diffuse_ch;
        kWorldTable_0004[i] = (u8)config->light_dir[i];
    }

    dir_vec.x = (f32)config->light_dir[0];
    dir_vec.y = (f32)config->light_dir[1];
    dir_vec.z = (f32)config->light_dir[2];

    dir_len = sqrtf((dir_vec.x * dir_vec.x) + (dir_vec.y * dir_vec.y) + (dir_vec.z * dir_vec.z));
    if (dir_len != 0.0f) {
        Math_Calc_0008(&dir_vec, &dir_vec, LEVEL_LOAD_LIGHT_DIR_SCALE / dir_len);
        level->light_dir_1228c.x = (s16)(s32)dir_vec.x;
        level->light_dir_1228c.y = (s16)(s32)dir_vec.y;
        level->light_dir_1228c.z = (s16)(s32)dir_vec.z;
    }
}
