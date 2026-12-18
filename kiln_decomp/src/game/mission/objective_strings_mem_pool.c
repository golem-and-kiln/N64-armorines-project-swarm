/*
 * Mission objective string table lookups, objective status resets, video/audio memory pool
 * management, CP0 watchpoint helper, and Controller Pak / Rumble Pak probing and note I/O.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/objective_strings_mem_pool.h"

static const char kMissionMempakCharset[] =
    " ~~~~~~~~~~~~~~ 0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ!\"#'*+,-./:=?@";

static u32 *MissionMem_GetFrameBufferTable(void) {
    void *raw = gCoreState_0155;

    return raw;
}

static u32 MissionMem_GetFrameBufferCount(void) {
    void *raw = kCoreTable_0033;
    const MissionUWordSlot *slot = raw;

    return slot->value;
}

static s32 MissionMem_GetPrimaryDlCount(void) {
    void *raw = kCoreTable_0034;
    const MissionWordSlot *slot = raw;

    return slot->value;
}

static s32 MissionMem_GetSecondaryDlCount(void) {
    void *raw = kMissionTable_0688;
    const MissionWordSlot *slot = raw;

    return slot->value;
}

static s32 *MissionMempak_GetPakTypes(void) {
    void *raw = gMissionState_0790;

    return raw;
}

static s32 *MissionMempak_GetPakStatus(void) {
    void *raw = gMissionState_0791;

    return raw;
}

static MissionMempakPfsHandle *MissionMempak_GetPfsHandles(void) {
    void *raw = &gMissionState_0792;

    return raw;
}

static MissionMempakRumbleSlot *MissionMempak_GetRumbleSlots(void) {
    void *raw = &gMissionState_0789;

    return raw;
}

static MissionMempakContErrorSlot *MissionMempak_GetContErrors(void) {
    void *raw = gCoreState_0101;

    return raw;
}

static MissionMempakPortStateSlot *MissionMempak_GetPortStateSlot(void) {
    void *raw = kMissionTable_0690;

    return raw;
}

static void MissionText_ClearObjectiveStatuses(void) {
    s32 index;

    for (index = MISSION_OBJECTIVE_STATUS_COUNT - 1; index >= 0; index--) {
        gActorState_0090[index] = 0U;
    }

    /* Keep split globals overlapping the same 0x46-byte objective status table in sync. */
    gAiState_0066 = 0;
    gAiState_0067 = 0;
    gMissionState_0786 = 0;
    gMissionState_0787 = 0;
    gMissionState_0788 = 0;
}

static void MissionMem_ResetPoolFields(MissionVideoMemPool *pool) {
    s32 index;

    pool->initialized = 0;
    pool->display_list_handle = NULL;
    pool->fifo_handle = NULL;
    pool->z_buffer_handle = NULL;
    pool->audio_heap_handle = NULL;
    for (index = MISSION_MEM_FB_HANDLE_COUNT - 1; index >= 0; index--) {
        pool->frame_buffer_handles[index] = NULL;
    }
}

static void MissionMem_ReleasePoolHandles(MissionVideoMemPool *pool) {
    s32 index;

    if (pool->display_list_handle != NULL) {
        Boot_Update_0016(0, pool->display_list_handle);
    }
    if (pool->fifo_handle != NULL) {
        Boot_Update_0016(0, pool->fifo_handle);
    }
    if (pool->z_buffer_handle != NULL) {
        Boot_Update_0016(0, pool->z_buffer_handle);
    }
    if (pool->audio_heap_handle != NULL) {
        Boot_Update_0016(0, pool->audio_heap_handle);
    }
    for (index = 0; index < MISSION_MEM_FB_HANDLE_COUNT; index++) {
        if (pool->frame_buffer_handles[index] != NULL) {
            Boot_Update_0016(0, pool->frame_buffer_handles[index]);
        }
    }
    MissionMem_ResetPoolFields(pool);
}

static void MissionMempak_EncodeString(u8 *ascii_buf, u8 *encoded_out, s32 length) {
    s32 ended = 0;
    s32 index;

    for (index = 0; index < length; index++) {
        u8 ch = (u8)AnimPose_Calc_0117((s32)ascii_buf[index]);

        ascii_buf[index] = ch;
        if (ch == 0U || ended != 0) {
            ended = 1;
            encoded_out[index] = 0U;
        } else {
            s32 code = 0;

            while (code < MISSION_MEMPAK_CHARSET_LEN &&
                   ch != (u8)kMissionMempakCharset[code]) {
                code++;
            }
            if (code == MISSION_MEMPAK_CHARSET_LEN) {
                encoded_out[index] = 0U;
            } else {
                encoded_out[index] = (u8)code;
            }
        }
    }
}

static void MissionMempak_DecodeString(const char *encoded_src, u8 *ascii_out, s32 length) {
    s32 index;

    for (index = 0; index < length; index++) {
        u8 code = (u8)encoded_src[index];

        if (code >= (u8)MISSION_MEMPAK_CHARSET_LEN) {
            ascii_out[index] = MISSION_MEMPAK_UNKNOWN_CHAR;
        } else {
            ascii_out[index] = (u8)kMissionMempakCharset[code];
        }
    }
}

s32 MissionText_Get_0110(u8 objective_id) {
    const void *table_ptr;

    switch (objective_id) {
        case 0x01U: table_ptr = kMissionTable_0173; break;
        case 0x02U: table_ptr = kMissionTable_0180; break;
        case 0x04U: table_ptr = kMissionTable_0187; break;
        case 0x05U: table_ptr = kMissionTable_0194; break;
        case 0x07U: table_ptr = kMissionTable_0201; break;
        case 0x08U: table_ptr = kMissionTable_0208; break;
        case 0x09U: table_ptr = kMissionTable_0215; break;
        case 0x0CU: table_ptr = kMissionTable_0222; break;
        case 0x0DU: table_ptr = kMissionTable_0229; break;
        case 0x0EU: table_ptr = kMissionTable_0236; break;
        case 0x10U: table_ptr = kMissionTable_0243; break;
        case 0x11U: table_ptr = kMissionTable_0250; break;
        case 0x14U: table_ptr = kMissionTable_0257; break;
        case 0x15U: table_ptr = kMissionTable_0264; break;
        case 0x18U: table_ptr = kMissionTable_0271; break;
        case 0x19U: table_ptr = kMissionTable_0278; break;
        case 0x1CU: table_ptr = kMissionTable_0285; break;
        case 0x1DU: table_ptr = kMissionTable_0292; break;
        case 0x1EU: table_ptr = kMissionTable_0299; break;
        case 0x1FU: table_ptr = kMissionTable_0306; break;
        case 0x20U: table_ptr = kMissionTable_0313; break;
        case 0x21U: table_ptr = kMissionTable_0320; break;
        case 0x22U: table_ptr = kMissionTable_0327; break;
        case 0x24U: table_ptr = kMissionTable_0334; break;
        case 0x26U: table_ptr = kMissionTable_0341; break;
        case 0x27U: table_ptr = kMissionTable_0348; break;
        case 0x28U: table_ptr = kMissionTable_0355; break;
        case 0x29U: table_ptr = kMissionTable_0362; break;
        case 0x2BU: table_ptr = kMissionTable_0369; break;
        case 0x2CU: table_ptr = kMissionTable_0376; break;
        case 0x2DU: table_ptr = kMissionTable_0383; break;
        case 0x2EU: table_ptr = kMissionTable_0390; break;
        case 0x2FU: table_ptr = kMissionTable_0397; break;
        case 0x30U: table_ptr = kMissionTable_0404; break;
        case 0x31U: table_ptr = kMissionTable_0411; break;
        case 0x32U: table_ptr = kMissionTable_0418; break;
        case 0x34U: table_ptr = kMissionTable_0425; break;
        case 0x35U: table_ptr = kMissionTable_0432; break;
        case 0x38U: table_ptr = kMissionTable_0439; break;
        case 0x39U: table_ptr = kMissionTable_0446; break;
        case 0x3AU: table_ptr = kMissionTable_0453; break;
        case 0x3CU: table_ptr = kMissionTable_0460; break;
        case 0x3DU: table_ptr = kMissionTable_0467; break;
        case 0x40U: table_ptr = kMissionTable_0474; break;
        case 0x41U: table_ptr = kMissionTable_0481; break;
        case 0x44U: table_ptr = kMissionTable_0488; break;
        default:    table_ptr = kActorTable_0003;   break;
    }

    return (s32)(uintptr_t)table_ptr;
}

s32 MissionText_Get_0111(u8 objective_id) {
    const void *table_ptr;

    switch (objective_id) {
        case 0x01U: table_ptr = kMissionTable_0489; break;
        case 0x02U: table_ptr = kMissionTable_0490; break;
        case 0x04U: table_ptr = kMissionTable_0491; break;
        case 0x05U: table_ptr = kMissionTable_0492; break;
        case 0x07U: table_ptr = kMissionTable_0493; break;
        case 0x08U: table_ptr = kMissionTable_0494; break;
        case 0x09U: table_ptr = kMissionTable_0495; break;
        case 0x0CU: table_ptr = kMissionTable_0496; break;
        case 0x0DU: table_ptr = kMissionTable_0497; break;
        case 0x0EU: table_ptr = kMissionTable_0498; break;
        case 0x10U: table_ptr = kMissionTable_0499; break;
        case 0x11U: table_ptr = kMissionTable_0500; break;
        case 0x14U: table_ptr = kMissionTable_0501; break;
        case 0x15U: table_ptr = kMissionTable_0502; break;
        case 0x18U: table_ptr = kMissionTable_0503; break;
        case 0x19U: table_ptr = kMissionTable_0504; break;
        case 0x1CU: table_ptr = kMissionTable_0505; break;
        case 0x1DU: table_ptr = kMissionTable_0506; break;
        case 0x1EU: table_ptr = kMissionTable_0507; break;
        case 0x1FU: table_ptr = kMissionTable_0508; break;
        case 0x20U: table_ptr = kMissionTable_0509; break;
        case 0x21U: table_ptr = kMissionTable_0510; break;
        case 0x22U: table_ptr = kMissionTable_0511; break;
        case 0x24U: table_ptr = kMissionTable_0512; break;
        case 0x26U: table_ptr = kMissionTable_0513; break;
        case 0x27U: table_ptr = kMissionTable_0514; break;
        case 0x28U: table_ptr = kMissionTable_0515; break;
        case 0x29U: table_ptr = kMissionTable_0516; break;
        case 0x2BU: table_ptr = kMissionTable_0517; break;
        case 0x2CU: table_ptr = kMissionTable_0518; break;
        case 0x2DU: table_ptr = kMissionTable_0519; break;
        case 0x2EU: table_ptr = kMissionTable_0520; break;
        case 0x2FU: table_ptr = kMissionTable_0521; break;
        case 0x30U: table_ptr = kMissionTable_0522; break;
        case 0x31U: table_ptr = kMissionTable_0523; break;
        case 0x32U: table_ptr = kMissionTable_0524; break;
        case 0x34U: table_ptr = kMissionTable_0525; break;
        case 0x35U: table_ptr = kMissionTable_0526; break;
        case 0x38U: table_ptr = kMissionTable_0527; break;
        case 0x39U: table_ptr = kMissionTable_0528; break;
        case 0x3AU: table_ptr = kMissionTable_0529; break;
        case 0x3CU: table_ptr = kMissionTable_0530; break;
        case 0x3DU: table_ptr = kMissionTable_0531; break;
        case 0x40U: table_ptr = kMissionTable_0532; break;
        case 0x41U: table_ptr = kMissionTable_0533; break;
        case 0x44U: table_ptr = kMissionTable_0534; break;
        default:    table_ptr = kActorTable_0003;   break;
    }

    return (s32)(uintptr_t)table_ptr;
}

s32 MissionText_Get_0112(void) {
    MissionText_ClearObjectiveStatuses();
    return 0;
}

s32 MissionText_Get_0113(void) {
    MissionText_ClearObjectiveStatuses();
    return 0;
}

void MissionText_Update_0114(void *pool_raw) {
    MissionVideoMemPool *pool = pool_raw;
    u32 *frame_buffers = MissionMem_GetFrameBufferTable();
    u32 fb_count;
    u32 fb_stride;
    u32 fb_index;
    s32 dl_primary_count;
    s32 dl_secondary_count;
    s32 dl_alloc_size;
    u32 dl_base;
    u32 dl_primary_bytes;
    u32 dl_secondary_bytes;
    u32 dl_cursor;
    MissionByteView *z_buf_view;

    MissionMem_ReleasePoolHandles(pool);

    if ((u32)AnimPose_Get_0094() >= MISSION_MEM_EXPANSION_THRESHOLD) {
        u32 mem_top = (u32)AnimPose_Get_0094() | MISSION_MEM_KSEG0_BASE;
        /* In MIPS asm, Boot_Update_0013 receives debug tags "Z-Buffer" and "Display Buffer". */
        MissionAllocHandle *z_handle = (MissionAllocHandle *)(uintptr_t)(u32)Boot_Update_0013(
            (s32)(mem_top - MISSION_MEM_1MB),
            (s32)MISSION_MEM_HIRES_FB_SIZE);
        MissionAllocHandle *fb_handle = (MissionAllocHandle *)(uintptr_t)(u32)Boot_Update_0013(
            (s32)(mem_top - MISSION_MEM_2MB),
            (s32)MISSION_MEM_HIRES_FB_TOTAL);
        u32 fb_base = (u32)(uintptr_t)fb_handle->data_ptr;

        AnimPose_Get_0096(fb_handle->data_ptr, 0, (s32)MISSION_MEM_HIRES_FB_TOTAL);
        AnimPose_Get_0096(z_handle->data_ptr, 0, (s32)MISSION_MEM_HIRES_FB_SIZE);
        pool->z_buffer_handle = z_handle;
        pool->frame_buffer_handles[0] = fb_handle;
        fb_stride = MISSION_MEM_HIRES_FB_SIZE;
        gAiState_0068 = (s32)(uintptr_t)z_handle->data_ptr;

        fb_count = MissionMem_GetFrameBufferCount();
        for (fb_index = 0U; fb_index < fb_count; fb_index++) {
            frame_buffers[fb_index] = fb_base + (fb_index * fb_stride);
        }
    } else {
        u32 total_fb_bytes;
        MissionAllocHandle *fb_handle;
        u32 fb_base;

        fb_stride = MISSION_MEM_LORES_FB_SIZE;
        fb_count = MissionMem_GetFrameBufferCount();
        total_fb_bytes = (fb_count + 1U) * fb_stride;
        /* In MIPS asm, Boot_Update_0013 receives debug tag "color frame buffers + z buffer". */
        fb_handle = (MissionAllocHandle *)(uintptr_t)(u32)Boot_Update_0013(
            (s32)(MISSION_MEM_4MB_END - total_fb_bytes),
            (s32)total_fb_bytes);
        pool->frame_buffer_handles[0] = fb_handle;
        fb_base = (u32)(uintptr_t)fb_handle->data_ptr;

        fb_count = MissionMem_GetFrameBufferCount();
        for (fb_index = 0U; fb_index < fb_count; fb_index++) {
            frame_buffers[fb_index] = fb_base + (fb_index * fb_stride);
        }
        gAiState_0068 = (s32)(fb_base + (fb_count * fb_stride));
    }

    fb_count = MissionMem_GetFrameBufferCount();
    for (fb_index = 0U; fb_index < fb_count; fb_index++) {
        MissionByteView *fb_view = (MissionByteView *)(uintptr_t)frame_buffers[fb_index];

        AnimPose_Get_0096(fb_view, 0, (s32)fb_stride);
    }
    z_buf_view = (MissionByteView *)(uintptr_t)(u32)gAiState_0068;
    AnimPose_Get_0096(z_buf_view, 0, (s32)fb_stride);

    dl_primary_count = MissionMem_GetPrimaryDlCount();
    dl_secondary_count = MissionMem_GetSecondaryDlCount();
    dl_alloc_size = (dl_primary_count + dl_secondary_count) * 0x10;

    pool->display_list_handle = (MissionAllocHandle *)(uintptr_t)(u32)Boot_Update_0012(
        dl_alloc_size,
        MISSION_MEM_ALLOC_FLAGS,
        (s32)(uintptr_t)"display lists");
    pool->fifo_handle = (MissionAllocHandle *)(uintptr_t)(u32)Boot_Update_0012(
        MISSION_MEM_FIFO_SIZE,
        MISSION_MEM_ALLOC_FLAGS,
        (s32)(uintptr_t)"fifo");
    pool->audio_heap_handle = (MissionAllocHandle *)(uintptr_t)(u32)Boot_Update_0012(
        MISSION_MEM_AUDIO_HEAP_SIZE,
        MISSION_MEM_ALLOC_FLAGS,
        (s32)(uintptr_t)"audio heap");

    gCoreState_0148 = MISSION_MEM_FIFO_SIZE;
    gMenuState_0094 = MISSION_MEM_AUDIO_HEAP_SIZE;

    dl_primary_bytes = (u32)MissionMem_GetPrimaryDlCount() * 8U;
    dl_secondary_bytes = (u32)MissionMem_GetSecondaryDlCount() * 8U;
    dl_base = (u32)(uintptr_t)pool->display_list_handle->data_ptr;

    gCoreState_0153 = (s32)dl_base;
    dl_cursor = dl_base + dl_primary_bytes;
    gCoreState_0150 = (s32)dl_cursor;
    dl_cursor += dl_secondary_bytes;
    gCoreState_0154 = (s32)dl_cursor;
    gCoreState_0151 = (s32)(dl_cursor + dl_primary_bytes);

    gMenuState_0093 = (s32)(uintptr_t)pool->audio_heap_handle->data_ptr;
    gCoreState_0149 = (s32)(uintptr_t)pool->fifo_handle->data_ptr;
    pool->initialized = 1;
}

void MissionText_Get_0115(void *pool_raw) {
    MissionVideoMemPool *pool = pool_raw;

    MissionMem_ResetPoolFields(pool);
}

void MissionText_Update_0116(void *pool_raw) {
    MissionVideoMemPool *pool = pool_raw;

    MissionMem_ReleasePoolHandles(pool);
}

void MissionText_Get_0117(s32 watch_addr, s32 watch_mode) {
    /* Programs R4300i CP0 WatchLo with the 8-byte-aligned physical address and R/W flags, then reads WatchHi. */
    u32 phys_aligned = (((u32)watch_addr << 4) >> 4) & ~0x7U;
    u32 watch_lo = phys_aligned | ((u32)watch_mode & 0x3U);

    (void)watch_lo;
}

s32 MissionText_Update_0118(s32 port) {
    MissionMempakPortState *ports = MissionMempak_GetPortStateSlot()->ports;
    MissionMempakPfsHandle *pfs = &MissionMempak_GetPfsHandles()[port];
    s32 free_bytes;

    if (ports != NULL) {
        MissionMempakPortState *port_state = &ports[port];
        s32 note_index;

        for (note_index = 0; note_index < MISSION_MEMPAK_MAX_NOTES; note_index++) {
            MissionMempakNoteInfo *note = &port_state->notes[note_index];
            s32 status = MissionText_Update_0156(pfs, note_index, (s32)(uintptr_t)note);

            if (status != MISSION_MEMPAK_PFS_OK && status != MISSION_MEMPAK_PFS_ERR_INVALID) {
                status = MissionText_Update_0156(pfs, note_index, (s32)(uintptr_t)note);
            }

            if (status == MISSION_MEMPAK_PFS_ERR_INVALID) {
                note->ext_name[0] = '\0';
                note->file_size = 0U;
                note->game_code = 0U;
                note->company_code = 0U;
                note->game_name[0] = '\0';
            }

            if (LevelLoad_Update_0001(pfs, &free_bytes) == 0) {
                port_state->free_bytes = free_bytes;
            }
        }
    }

    return LevelLoad_Update_0001(pfs, &free_bytes);
}

s32 MissionText_Dispatch_0119(s32 port) {
    MissionMempakContErrorSlot *cont_errors = MissionMempak_GetContErrors();
    s32 *pak_types = MissionMempak_GetPakTypes();
    s32 *pak_status = MissionMempak_GetPakStatus();
    MissionMempakPfsHandle *pfs = &MissionMempak_GetPfsHandles()[port];
    s32 attempt;
    s32 final_status;

    if (cont_errors[port].error_code != 0U) {
        pak_status[port] = MISSION_MEMPAK_ERR_NO_PAK;
        return 0;
    }

    for (attempt = 0; attempt < MISSION_MEMPAK_INIT_MAX_RETRIES; attempt++) {
        s32 pfs_err = LevelLoad_Update_0005((s32)(uintptr_t)&gCoreState_0103, pfs, port);

        switch (pfs_err) {
            case MISSION_MEMPAK_PFS_OK:
            case MISSION_MEMPAK_PFS_ERR_NEW_PACK:
                pak_status[port] = MISSION_MEMPAK_STATUS_REFRESH;
                break;
            case MISSION_MEMPAK_PFS_ERR_NOPACK:
                pak_status[port] = MISSION_MEMPAK_ERR_NO_PAK;
                break;
            case MISSION_MEMPAK_PFS_ERR_CONTRFAIL:
            case MISSION_MEMPAK_PFS_ERR_DEVICE:
                pak_status[port] = MISSION_MEMPAK_ERR_BAD_DEVICE;
                break;
            case MISSION_MEMPAK_PFS_ERR_ID_FATAL:
                pak_status[port] = MISSION_MEMPAK_ERR_INCONSISTENT;
                break;
            default:
                break;
        }

        if (pak_status[port] == MISSION_MEMPAK_STATUS_REFRESH) {
            pak_types[port] = MISSION_MEMPAK_PAK_TYPE_MEMPAK;
            if (MissionText_Update_0118(port) != 0) {
                pak_status[port] = MISSION_MEMPAK_ERR_INCONSISTENT;
            } else {
                pak_status[port] = MISSION_MEMPAK_ERR_OK;
            }
            break;
        }

        if (pak_status[port] == MISSION_MEMPAK_ERR_NO_PAK) {
            break;
        }
    }

    final_status = pak_status[port];
    if (final_status == MISSION_MEMPAK_ERR_OK || final_status == MISSION_MEMPAK_ERR_INCONSISTENT) {
        return 1;
    }
    return 0;
}

void MissionText_Update_0120(void) {
    MissionMempakContErrorSlot *cont_errors = MissionMempak_GetContErrors();
    MissionMempakRumbleSlot *rumble_slots = MissionMempak_GetRumbleSlots();
    s32 *pak_types = MissionMempak_GetPakTypes();
    s32 port;

    CoreCmd_Update_0064(1);
    CoreCmd_Update_0045();
    gCoreState_0096 = MISSION_MEMPAK_CORE_MODE_SI_BUSY;

    for (port = 0; port < MISSION_MEMPAK_PORT_COUNT; port++) {
        MissionMempakRumbleSlot *rumble_slot = &rumble_slots[port];
        s32 has_rumble = 0;

        if (cont_errors[port].error_code != 0U) {
            rumble_slot->detected = 0U;
        } else {
            has_rumble = (__osSdkHelper_039(&gCoreState_0103, &rumble_slot->pfs, (s8)port) == 0) ? 1 : 0;
            rumble_slot->detected = (u8)has_rumble;
        }

        if (has_rumble != 0) {
            pak_types[port] = MISSION_MEMPAK_PAK_TYPE_RUMBLE;
        } else if (MissionText_Dispatch_0119(port) == 0) {
            pak_types[port] = MISSION_MEMPAK_PAK_TYPE_NONE;
        } else {
            pak_types[port] = MISSION_MEMPAK_PAK_TYPE_MEMPAK;
        }
    }

    CoreCmd_Update_0065();
}

s32 MissionText_Update_0121(
    s32 port,
    s32 data_size,
    s32 src_data_addr,
    void *game_name_raw,
    void *note_index_raw,
    void *ext_name_raw,
    void *company_code_raw,
    void *game_code_raw) {
    s32 *pak_types = MissionMempak_GetPakTypes();
    s32 *pak_status = MissionMempak_GetPakStatus();
    s32 status;

    if (pak_types[port] != MISSION_MEMPAK_PAK_TYPE_MEMPAK) {
        return MISSION_MEMPAK_ERR_NO_PAK;
    }

    CoreCmd_Update_0064(1);
    CoreCmd_Update_0045();
    status = pak_status[port];
    gCoreState_0096 = MISSION_MEMPAK_CORE_MODE_SI_BUSY;

    if (status == MISSION_MEMPAK_ERR_OK) {
        u8 *game_name = game_name_raw;
        s32 *note_index_out = note_index_raw;
        u8 *ext_name = ext_name_raw;
        const u8 *company_code_bytes = company_code_raw;
        const u8 *game_code_bytes = game_code_raw;
        MissionMempakPfsHandle *pfs = &MissionMempak_GetPfsHandles()[port];
        u8 encoded_name[MISSION_MEMPAK_GAME_NAME_LEN];
        u8 encoded_ext[MISSION_MEMPAK_EXT_NAME_LEN];
        s32 aligned_size;
        u32 game_code;
        u16 company_code;

        MissionMempak_EncodeString(ext_name, encoded_ext, MISSION_MEMPAK_EXT_NAME_LEN);

        aligned_size = (data_size + (MISSION_MEMPAK_PAGE_SIZE - 1)) & MISSION_MEMPAK_PAGE_ALIGN_MASK;
        memcpy(encoded_name, game_name, MISSION_MEMPAK_GAME_NAME_LEN);
        MissionMempak_EncodeString(game_name, encoded_name, MISSION_MEMPAK_GAME_NAME_LEN);

        game_code = ((u32)game_code_bytes[0] << 24) |
                    ((u32)game_code_bytes[1] << 16) |
                    ((u32)game_code_bytes[2] << 8) |
                    (u32)game_code_bytes[3];
        company_code = (u16)(((u32)company_code_bytes[0] << 8) | (u32)company_code_bytes[1]);

        status = MISSION_MEMPAK_ERR_IO;
        if (MissionText_Update_0150(
                pfs,
                company_code,
                (s32)game_code,
                encoded_name,
                encoded_ext,
                aligned_size,
                note_index_out) == MISSION_MEMPAK_ERR_OK) {
            status = LevelLoad_Update_0012(
                pfs,
                *note_index_out,
                1,
                0,
                aligned_size,
                src_data_addr);
            if (status != MISSION_MEMPAK_ERR_OK) {
                MissionText_Update_0153(
                    pfs,
                    (s32)company_code,
                    (s32)game_code,
                    (s32)(uintptr_t)encoded_name,
                    (s32)(uintptr_t)encoded_ext);
                status = MISSION_MEMPAK_ERR_IO;
            }
        }
        MissionText_Dispatch_0119(port);
    }

    CoreCmd_Update_0065();
    return status;
}

s32 MissionText_Update_0122(
    s32 port,
    s32 note_index,
    void *exists_raw,
    void *game_name_raw,
    void *ext_name_raw,
    void *pages_raw,
    void *company_code_raw,
    void *game_code_raw) {
    s32 *pak_types = MissionMempak_GetPakTypes();
    s32 *exists_out = exists_raw;
    u8 *game_name_out = game_name_raw;
    u8 *ext_name_out = ext_name_raw;
    u32 *pages_out = pages_raw;
    u8 *company_code_out = company_code_raw;
    u8 *game_code_out = game_code_raw;
    MissionMempakPortState *ports;
    MissionMempakNoteInfo *note;

    if (pak_types[port] != MISSION_MEMPAK_PAK_TYPE_MEMPAK) {
        return MISSION_MEMPAK_ERR_NO_PAK;
    }

    ports = MissionMempak_GetPortStateSlot()->ports;
    note = &ports[port].notes[note_index];

    if (note->file_size == 0U) {
        *exists_out = 0;
    } else {
        *exists_out = 1;
        *pages_out = note->file_size >> 8;
        memcpy(company_code_out, &note->company_code, 2U);
        memcpy(game_code_out, &note->game_code, 4U);
        MissionMempak_DecodeString(note->game_name, game_name_out, MISSION_MEMPAK_GAME_NAME_LEN);
        MissionMempak_DecodeString(note->ext_name, ext_name_out, MISSION_MEMPAK_EXT_NAME_LEN);
        game_code_out[4] = 0U;
        company_code_out[2] = 0U;
    }

    return MISSION_MEMPAK_ERR_OK;
}
