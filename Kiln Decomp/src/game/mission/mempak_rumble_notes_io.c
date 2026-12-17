/*
 * Controller Pak (Mempak) and Rumble Pak lifecycle, directory queries, note
 * read/write/delete/repair operations, and unique extension-name selection.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mempak_rumble_notes_io.h"

static char kMempakCompanyCode[] = "51";

static s32 *MissionMempak_GetPakTypes(void) {
    void *raw = gMissionState_0790;

    return raw;
}

static s32 *MissionMempak_GetPakStatus(void) {
    void *raw = gMissionState_0791;

    return raw;
}

static MempakPfsHandle *MissionMempak_GetPfsHandles(void) {
    void *raw = &gMissionState_0792;

    return raw;
}

static MempakRumbleSlot *MissionMempak_GetRumbleSlots(void) {
    void *raw = &gMissionState_0789;

    return raw;
}

static MempakContErrorSlot *MissionMempak_GetContErrors(void) {
    void *raw = gCoreState_0101;

    return raw;
}

static MempakWordSlot *MissionMempak_GetInitFlagSlot(void) {
    void *raw = kMissionTable_0689;

    return raw;
}

static MempakPortStateSlot *MissionMempak_GetPortStateSlot(void) {
    void *raw = kMissionTable_0690;

    return raw;
}

static MempakAllocHandleSlot *MissionMempak_GetAllocHandleSlot(void) {
    void *raw = kMissionTable_0691;

    return raw;
}

s32 MissionText_Update_0123(s32 port, s32 note_index) {
    s32 *pak_types = MissionMempak_GetPakTypes();
    s32 *pak_status = MissionMempak_GetPakStatus();
    s32 status;

    if (pak_types[port] != MEMPAK_PAK_TYPE_MEMPAK) {
        return MEMPAK_ERR_NO_PAK;
    }

    CoreCmd_Update_0064(1);
    CoreCmd_Update_0045();
    status = pak_status[port];
    gCoreState_0096 = MEMPAK_CORE_MODE_SI_BUSY;

    if (status == MEMPAK_ERR_OK) {
        MempakPfsHandle *pfs_handles = MissionMempak_GetPfsHandles();
        MempakPortState *ports = MissionMempak_GetPortStateSlot()->ports;
        MempakNoteInfo *note = &ports[port].notes[note_index];

        status = MissionText_Update_0153(
            &pfs_handles[port],
            (s32)note->company_code,
            (s32)note->game_code,
            (s32)(uintptr_t)note->game_name,
            (s32)(uintptr_t)note->ext_name);
        if (status != MEMPAK_ERR_OK) {
            status = MEMPAK_ERR_IO;
        }
        MissionText_Dispatch_0119(port);
    }

    CoreCmd_Update_0065();
    return status;
}

s32 MissionText_Update_0124(
    s32 port,
    s32 data_size,
    s32 src_data_addr,
    s32 game_name_addr,
    s32 ext_name_addr,
    s32 game_code_addr) {
    s32 *pak_types = MissionMempak_GetPakTypes();
    s32 aligned_size = (data_size + (MEMPAK_PAGE_SIZE - 1)) & MEMPAK_PAGE_ALIGN_MASK;
    MempakAllocHandle *verify_handle;
    void *verify_buf;
    MempakByteBuffer *game_name_buf;
    MempakByteBuffer *ext_name_buf;
    MempakByteBuffer *game_code_buf;
    s32 note_index;
    s32 retry_count;
    s32 write_status;
    s32 handle_addr;

    if (pak_types[port] != MEMPAK_PAK_TYPE_MEMPAK) {
        return MEMPAK_ERR_NO_PAK;
    }

    /*
     * Note: in MIPS asm, Boot_Update_0012 receives (0, aligned_size, 0x23,
     * "Mempak write temp data"); rom_cache_pin_memmap.c prepends the leading 0.
     */
    handle_addr = Boot_Update_0012(
        aligned_size,
        MEMPAK_ALLOC_FLAGS,
        (s32)(uintptr_t)"Mempak write temp data");
    verify_handle = (MempakAllocHandle *)(uintptr_t)(u32)handle_addr;
    verify_buf = verify_handle->data_ptr;

    game_name_buf = (MempakByteBuffer *)(uintptr_t)(u32)game_name_addr;
    ext_name_buf = (MempakByteBuffer *)(uintptr_t)(u32)ext_name_addr;
    game_code_buf = (MempakByteBuffer *)(uintptr_t)(u32)game_code_addr;

    retry_count = 0;
    do {
        s32 read_status;

        write_status = MissionText_Update_0121(
            port,
            data_size,
            src_data_addr,
            game_name_buf,
            &note_index,
            ext_name_buf,
            kMempakCompanyCode,
            game_code_buf);
        if (write_status != MEMPAK_ERR_OK) {
            break;
        }

        read_status = MissionText_Update_0130(
            port,
            note_index,
            (s32)(uintptr_t)verify_buf,
            aligned_size);
        if (read_status == MEMPAK_ERR_OK &&
            AnimPose_Get_0097((u32)(uintptr_t)verify_buf, src_data_addr, data_size) == 0) {
            break;
        }

        retry_count++;
        if (MissionText_Update_0123(port, note_index) != MEMPAK_ERR_OK) {
            break;
        }
    } while (retry_count < MEMPAK_WRITE_MAX_RETRIES);

    Boot_Update_0017();
    if (verify_handle != NULL) {
        Boot_Update_0016(0, verify_handle);
    }
    return write_status;
}

void MissionText_Update_0125(void) {
    s32 handle_addr = Boot_Update_0012(
        (s32)sizeof(MempakStateTable),
        MEMPAK_ALLOC_FLAGS,
        (s32)(uintptr_t)"Mempak pakstate");
    MempakAllocHandle *alloc_handle = (MempakAllocHandle *)(uintptr_t)(u32)handle_addr;
    MempakPortState *ports = alloc_handle->data_ptr;

    MissionMempak_GetAllocHandleSlot()->handle = alloc_handle;
    MissionMempak_GetPortStateSlot()->ports = ports;
    AnimPose_Get_0096(ports, 0, (s32)sizeof(MempakStateTable));
    MissionMempak_GetInitFlagSlot()->value = 1;
}

void MissionText_Update_0126(void) {
    MempakAllocHandleSlot *handle_slot = MissionMempak_GetAllocHandleSlot();

    Boot_Update_0017();
    if (handle_slot->handle != NULL) {
        Boot_Update_0016(0, handle_slot->handle);
        handle_slot->handle = NULL;
        MissionMempak_GetPortStateSlot()->ports = NULL;
    }
    MissionMempak_GetInitFlagSlot()->value = 0;
}

void MissionText_Update_0127(s32 port) {
    MempakRumbleSlot *rumble_slot = &MissionMempak_GetRumbleSlots()[port];
    MempakContErrorSlot *cont_errors = MissionMempak_GetContErrors();
    s32 *pak_types = MissionMempak_GetPakTypes();
    s32 has_rumble;

    CoreCmd_Update_0064(1);
    CoreCmd_Update_0045();
    gCoreState_0096 = MEMPAK_CORE_MODE_SI_BUSY;

    if (cont_errors[port].error_code != 0U) {
        rumble_slot->detected = 0U;
        has_rumble = 0;
    } else {
        has_rumble = (__osSdkHelper_039(&gCoreState_0103, &rumble_slot->pfs, (s8)port) == 0) ? 1 : 0;
        rumble_slot->detected = (u8)has_rumble;
    }

    if (has_rumble != 0) {
        pak_types[port] = MEMPAK_PAK_TYPE_RUMBLE;
    } else if (MissionText_Dispatch_0119(port) != 0) {
        pak_types[port] = MEMPAK_PAK_TYPE_MEMPAK;
    } else {
        pak_types[port] = MEMPAK_PAK_TYPE_NONE;
    }

    CoreCmd_Update_0065();
}

s32 MissionText_Get_0128(s32 port) {
    s32 *pak_types = MissionMempak_GetPakTypes();
    s32 *pak_status = MissionMempak_GetPakStatus();

    if (pak_types[port] == MEMPAK_PAK_TYPE_MEMPAK) {
        return pak_status[port];
    }
    return MEMPAK_ERR_NO_PAK;
}

s32 MissionText_Get_0129(s32 port) {
    s32 *pak_types = MissionMempak_GetPakTypes();

    return (pak_types[port] == MEMPAK_PAK_TYPE_RUMBLE) ? 1 : 0;
}

s32 MissionText_Update_0130(s32 port, s32 note_index, s32 dst_buf_addr, s32 read_size) {
    s32 *pak_types = MissionMempak_GetPakTypes();
    s32 *pak_status = MissionMempak_GetPakStatus();
    s32 aligned_size = (read_size + (MEMPAK_PAGE_SIZE - 1)) & MEMPAK_PAGE_ALIGN_MASK;
    s32 handle_addr;
    MempakAllocHandle *read_handle;
    void *read_buf;
    s32 status;

    if (pak_types[port] != MEMPAK_PAK_TYPE_MEMPAK) {
        return MEMPAK_ERR_NO_PAK;
    }

    handle_addr = Boot_Update_0012(
        aligned_size,
        MEMPAK_ALLOC_FLAGS,
        (s32)(uintptr_t)"Mempak read temp data");
    read_handle = (MempakAllocHandle *)(uintptr_t)(u32)handle_addr;
    read_buf = read_handle->data_ptr;

    CoreCmd_Update_0064(1);
    CoreCmd_Update_0045();
    status = pak_status[port];
    gCoreState_0096 = MEMPAK_CORE_MODE_SI_BUSY;

    if (status == MEMPAK_ERR_OK) {
        MempakPfsHandle *pfs_handles = MissionMempak_GetPfsHandles();

        status = LevelLoad_Update_0012(
            &pfs_handles[port],
            note_index,
            0,
            0,
            aligned_size,
            (s32)(uintptr_t)read_buf);
        if (status != MEMPAK_ERR_OK) {
            status = MEMPAK_ERR_IO;
        } else {
            MempakByteBuffer *dst_buf = (MempakByteBuffer *)(uintptr_t)(u32)dst_buf_addr;

            memcpy(dst_buf, read_buf, (size_t)read_size);
        }
    }

    CoreCmd_Update_0065();
    Boot_Update_0017();
    if (read_handle != NULL) {
        Boot_Update_0016(0, read_handle);
    }
    return status;
}

s32 MissionText_Get_0131(s32 port, void *out_free_notes_ptr) {
    s32 *pak_types = MissionMempak_GetPakTypes();
    s32 *pak_status = MissionMempak_GetPakStatus();
    s32 *out_free_notes = out_free_notes_ptr;

    if (pak_types[port] != MEMPAK_PAK_TYPE_MEMPAK) {
        return MEMPAK_ERR_NO_PAK;
    }

    *out_free_notes = 0;
    if (pak_status[port] == MEMPAK_ERR_OK) {
        MempakPortState *ports = MissionMempak_GetPortStateSlot()->ports;
        s32 note_index;

        for (note_index = 0; note_index < MEMPAK_MAX_NOTES; note_index++) {
            if (ports[port].notes[note_index].file_size == 0U) {
                *out_free_notes += 1;
            }
        }
    }

    return pak_status[port];
}

s32 MissionText_Get_0132(s32 port, void *out_free_pages_ptr) {
    s32 *pak_types = MissionMempak_GetPakTypes();
    s32 *pak_status = MissionMempak_GetPakStatus();
    s32 *out_free_pages = out_free_pages_ptr;

    if (pak_types[port] != MEMPAK_PAK_TYPE_MEMPAK) {
        return MEMPAK_ERR_NO_PAK;
    }

    if (pak_status[port] != MEMPAK_ERR_OK) {
        *out_free_pages = 0;
    } else {
        MempakPortState *ports = MissionMempak_GetPortStateSlot()->ports;

        *out_free_pages = ports[port].free_bytes / MEMPAK_PAGE_SIZE;
    }

    return pak_status[port];
}

s32 MissionText_Update_0133(s32 port) {
    s32 *pak_types = MissionMempak_GetPakTypes();
    s32 *pak_status = MissionMempak_GetPakStatus();
    s32 status;

    if (pak_types[port] != MEMPAK_PAK_TYPE_MEMPAK) {
        return MEMPAK_ERR_NO_PAK;
    }

    CoreCmd_Update_0064(1);
    CoreCmd_Update_0045();
    status = pak_status[port];
    gCoreState_0096 = MEMPAK_CORE_MODE_SI_BUSY;

    if (status == MEMPAK_ERR_INCONSISTENT) {
        MempakPfsHandle *pfs_handles = MissionMempak_GetPfsHandles();

        status = LevelLoad_Update_0013(&pfs_handles[port]);
        if (status != MEMPAK_ERR_OK) {
            status = MEMPAK_ERR_IO;
        }
        MissionText_Dispatch_0119(port);
    }

    CoreCmd_Update_0065();
    return status;
}

s32 MissionText_Update_0134(s32 port) {
    s32 *pak_types = MissionMempak_GetPakTypes();
    MempakPfsHandle *pfs_handles = MissionMempak_GetPfsHandles();
    s32 status;

    if (pak_types[port] != MEMPAK_PAK_TYPE_MEMPAK) {
        return MEMPAK_ERR_NO_PAK;
    }

    CoreCmd_Update_0064(1);
    CoreCmd_Update_0045();
    gCoreState_0096 = MEMPAK_CORE_MODE_SI_BUSY;

    status = LevelLoad_Update_0013(&pfs_handles[port]);
    if (status != MEMPAK_ERR_OK) {
        status = MEMPAK_ERR_IO;
    }
    MissionText_Dispatch_0119(port);

    CoreCmd_Update_0065();
    return status;
}

s32 MissionText_Get_0135(s32 port, s32 note_index, void *out_game_name_ptr) {
    s32 *pak_types = MissionMempak_GetPakTypes();

    if (pak_types[port] == MEMPAK_PAK_TYPE_MEMPAK) {
        MempakPortState *ports = MissionMempak_GetPortStateSlot()->ports;
        MempakStringPtrOut *out_game_name = out_game_name_ptr;

        out_game_name->ptr = ports[port].notes[note_index].game_name;
        return MEMPAK_ERR_OK;
    }

    return MEMPAK_ERR_NO_PAK;
}

s32 MissionText_Get_0136(s32 port, s32 note_index, void *out_ext_name_ptr) {
    s32 *pak_types = MissionMempak_GetPakTypes();

    if (pak_types[port] == MEMPAK_PAK_TYPE_MEMPAK) {
        MempakPortState *ports = MissionMempak_GetPortStateSlot()->ports;
        MempakStringPtrOut *out_ext_name = out_ext_name_ptr;

        out_ext_name->ptr = ports[port].notes[note_index].ext_name;
        return MEMPAK_ERR_OK;
    }

    return MEMPAK_ERR_NO_PAK;
}

s32 MissionText_Update_0137(s32 port, s32 note_index, void *out_pages_ptr) {
    s32 *pak_types = MissionMempak_GetPakTypes();

    if (pak_types[port] == MEMPAK_PAK_TYPE_MEMPAK) {
        MempakPortState *ports = MissionMempak_GetPortStateSlot()->ports;
        u32 *out_pages = out_pages_ptr;

        *out_pages = MissionText_Stub_0147((s32)ports[port].notes[note_index].file_size);
        return MEMPAK_ERR_OK;
    }

    return MEMPAK_ERR_NO_PAK;
}

s32 MissionText_Update_0138(s32 port, void *out_ext_name_ptr) {
    s32 *pak_types = MissionMempak_GetPakTypes();
    u8 *out_ext_name = out_ext_name_ptr;
    u32 used_letter_mask = 0U;
    char company_code[MEMPAK_CODE_BUF_LEN];
    char game_code[MEMPAK_CODE_BUF_LEN];
    char game_name[MEMPAK_GAME_NAME_LEN];
    s32 note_used;
    s32 note_pages;
    s32 note_index;
    s32 letter_index;

    if (pak_types[port] != MEMPAK_PAK_TYPE_MEMPAK) {
        return MEMPAK_ERR_NO_PAK;
    }

    for (note_index = 0; note_index < MEMPAK_MAX_NOTES; note_index++) {
        if (MissionText_Update_0122(
                port,
                note_index,
                &note_used,
                game_name,
                out_ext_name,
                &note_pages,
                company_code,
                game_code) != MEMPAK_ERR_OK) {
            return MEMPAK_ERR_IO;
        }
        if (note_used != 0) {
            u32 bit_shift = (u32)(((s32)out_ext_name[0] - (s32)'A') & 0x1F);

            used_letter_mask |= (1U << bit_shift);
        }
    }

    out_ext_name[0] = (u8)'A';
    out_ext_name[1] = 0U;
    out_ext_name[2] = 0U;
    out_ext_name[3] = 0U;

    for (letter_index = 0; letter_index < MEMPAK_MAX_NOTES; letter_index++) {
        if ((used_letter_mask & (1U << (u32)letter_index) & 0xFFFFU) == 0U) {
            break;
        }
        out_ext_name[0] = (u8)(out_ext_name[0] + 1U);
    }

    return (letter_index < MEMPAK_MAX_NOTES) ? MEMPAK_ERR_OK : MEMPAK_ERR_IO;
}
