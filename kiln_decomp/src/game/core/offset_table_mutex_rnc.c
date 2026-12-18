/* Packed offset tables, 2D byte-grid buffers, mutex barrier helpers, worker thread init, and RNC2 unpacker. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/offset_table_mutex_rnc.h"

static u32 CoreTable_Rnc2NextBit(CoreTableBitReader *reader) {
    u32 bit;

    reader->bit_buf <<= 1;
    if ((reader->bit_buf & 0xFFU) == 0U) {
        reader->bit_buf = ((u32)(*reader->src++) << 1) | 1U;
    }
    bit = (reader->bit_buf >> 8) & 1U;
    reader->bit_buf &= 0xFFU;
    return bit;
}

static u32 CoreTable_Rnc2DecodeDistHigh(CoreTableBitReader *reader) {
    u32 dist_high = 0U;

    if (CoreTable_Rnc2NextBit(reader) == 0U) {
        return 0U;
    }

    dist_high = CoreTable_Rnc2NextBit(reader);
    if (CoreTable_Rnc2NextBit(reader) != 0U) {
        dist_high = (dist_high << 1) | CoreTable_Rnc2NextBit(reader) | 4U;
        if (CoreTable_Rnc2NextBit(reader) == 0U) {
            dist_high = (dist_high << 1) | CoreTable_Rnc2NextBit(reader);
        }
    } else {
        if (dist_high == 0U) {
            dist_high = 1U;
        }
        dist_high = (dist_high << 1) | CoreTable_Rnc2NextBit(reader);
    }

    return (dist_high & 0xFFU) << 8;
}

s32 CoreTable_Update_0001(const void *src_ptr, void *dst_ptr) {
    const u8 *src = src_ptr;
    u8 *dst_cur = dst_ptr;
    u32 unpacked_size = ((u32)src[4] << 24) | ((u32)src[5] << 16) | ((u32)src[6] << 8) | (u32)src[7];
    u32 packed_size = ((u32)src[8] << 24) | ((u32)src[9] << 16) | ((u32)src[10] << 8) | (u32)src[11];
    CoreTableBitReader reader;

    (void)unpacked_size;
    (void)packed_size;

    reader.src = src + 18;
    reader.bit_buf = 0x80U;
    (void)CoreTable_Rnc2NextBit(&reader);
    (void)CoreTable_Rnc2NextBit(&reader);

    for (;;) {
        u32 len;
        u32 dist_high;
        u32 dist;
        const u8 *match_src;
        u32 idx;

        while (CoreTable_Rnc2NextBit(&reader) == 0U) {
            *dst_cur++ = *reader.src++;
        }

        len = 2U;
        dist_high = 0U;

        if (CoreTable_Rnc2NextBit(&reader) == 0U) {
            len = (len << 1) | CoreTable_Rnc2NextBit(&reader);
            if (CoreTable_Rnc2NextBit(&reader) != 0U) {
                len = ((len - 1U) << 1) | CoreTable_Rnc2NextBit(&reader);
                if (len == 9U) {
                    u32 raw_blocks = 0U;
                    u32 raw_bytes;

                    for (idx = 0U; idx < 4U; idx++) {
                        raw_blocks = (raw_blocks << 1) | CoreTable_Rnc2NextBit(&reader);
                    }
                    raw_bytes = (raw_blocks + 3U) * 4U;
                    for (idx = 0U; idx < raw_bytes; idx++) {
                        *dst_cur++ = *reader.src++;
                    }
                    continue;
                }
            }
            dist_high = CoreTable_Rnc2DecodeDistHigh(&reader);
        } else if (CoreTable_Rnc2NextBit(&reader) != 0U) {
            len = 3U;
            if (CoreTable_Rnc2NextBit(&reader) != 0U) {
                len = (u32)(*reader.src++);
                if (len == 0U) {
                    if (CoreTable_Rnc2NextBit(&reader) != 0U) {
                        continue;
                    }
                    break;
                }
                len += 8U;
            }
            dist_high = CoreTable_Rnc2DecodeDistHigh(&reader);
        }

        dist = dist_high | (u32)(*reader.src++);
        match_src = dst_cur - dist - 1;
        for (idx = 0U; idx < len; idx++) {
            *dst_cur++ = *match_src++;
        }
    }

    return 0;
}

s32 CoreTable_Update_0002(void *table) {
    void *table_out = NULL;
    s32 total_size = 0;

    CoreTable_Get_0006(table, &table_out, &total_size);
    return total_size;
}

void *SwarmOffsetTable_GetEntry(SwarmOffsetTable *table, s32 index) {
    void *raw = table;
    u8 *bytes = raw;
    return bytes + table->offsets[index];
}

void *CoreTable_Get_0003(s32 table_addr, s32 index, void *out_size) {
    SwarmOffsetTable *table = (SwarmOffsetTable *)(uintptr_t)(u32)table_addr;
    void *raw = table;
    u8 *bytes = raw;
    u32 *size_ptr = out_size;

    *size_ptr = table->offsets[index + 1] - table->offsets[index];
    return bytes + table->offsets[index];
}

u32 SwarmOffsetTable_GetEntrySize(const SwarmOffsetTable *table, s32 index) {
    return table->offsets[index + 1] - table->offsets[index];
}

void *CoreTable_Get_0004(s32 table_addr, s32 base_addr, s32 index) {
    const SwarmOffsetTable *table = (const SwarmOffsetTable *)(uintptr_t)(u32)table_addr;
    CoreTableByteView *base_view = (CoreTableByteView *)(uintptr_t)(u32)base_addr;
    void *base_raw = base_view;
    u8 *base_bytes = base_raw;

    return base_bytes + table->offsets[index];
}

void *SwarmOffsetTable_GetEntryWithSize(const SwarmOffsetTable *table, void *base_data, s32 index, u32 *out_size) {
    u8 *bytes = base_data;
    *out_size = table->offsets[index + 1] - table->offsets[index];
    return bytes + table->offsets[index];
}

void *CoreTable_Get_0005(s32 table_addr, s32 index, void *out_size) {
    const SwarmOffsetTable *table = (const SwarmOffsetTable *)(uintptr_t)(u32)table_addr;
    u32 *size_ptr = out_size;
    u32 entry_offset = table->offsets[index];
    CoreTableByteView *offset_view = (CoreTableByteView *)(uintptr_t)entry_offset;
    void *result = offset_view;

    *size_ptr = table->offsets[index + 1] - entry_offset;
    return result;
}

void CoreTable_Get_0006(void *table_raw, void *out_table, void *out_size) {
    const SwarmOffsetTable *table = table_raw;
    void **table_ptr = out_table;
    u32 *size_ptr = out_size;

    *table_ptr = table_raw;
    *size_ptr = table->offsets[table->count];
}

void *CoreTable_Get_0007(void *grid_raw) {
    const CoreGridBuffer *grid = grid_raw;
    u32 total_size = (u32)(grid->rows * grid->cols) + 8U;
    CoreTableByteView *size_view = (CoreTableByteView *)(uintptr_t)total_size;
    void *result = size_view;

    return result;
}

void CoreTable_Get_0008(void *grid_raw, void *out_grid, void *out_size) {
    const CoreGridBuffer *grid = grid_raw;
    void **grid_ptr = out_grid;
    s32 *size_ptr = out_size;

    *grid_ptr = grid_raw;
    *size_ptr = (grid->rows * grid->cols) + 8;
}

s32 CoreTable_Get_0009(s32 grid_addr, s32 out_size_addr) {
    CoreGridBuffer *grid = (CoreGridBuffer *)(uintptr_t)(u32)grid_addr;
    CoreTableIntSlot *size_slot = (CoreTableIntSlot *)(uintptr_t)(u32)out_size_addr;

    size_slot->value = grid->rows * grid->cols;
    return (s32)(uintptr_t)grid->data;
}

void CoreTable_Update_0010(void *src_raw, void *dst_raw, s32 copy_back) {
    CoreGridBuffer *src = src_raw;
    CoreGridBuffer *dst = dst_raw;
    s32 cols = src->cols;
    s32 rows = src->rows;
    u8 *dst_data = dst->data;
    s32 col;

    memcpy(dst, src, 8U);
    for (col = 0; col < cols; col++) {
        s32 row;
        s32 src_idx = col;

        for (row = 0; row < rows; row++) {
            *dst_data++ = src->data[src_idx];
            src_idx += cols;
        }
    }

    if (copy_back != 0) {
        memcpy(src, dst, (size_t)((cols * rows) + 8));
    }
}

void CoreTable_Update_0011(void *mutex_raw) {
    CoreTableMutex *mutex = mutex_raw;

    if (mutex->lock_count != 0) {
        u32 int_mask = __osDisableInt();
        s32 count = mutex->lock_count + 1;

        mutex->lock_count = count;
        __osRestoreInt(int_mask);
        if (count != 1) {
            osRecvMesg(mutex, NULL, 1);
        }

        int_mask = __osDisableInt();
        count = mutex->lock_count - 1;
        mutex->lock_count = count;
        __osRestoreInt(int_mask);
        if (count != 0) {
            osSendMesg(mutex, NULL, 1);
        }
    }
}

void CoreTable_Update_0012(void *mutex_raw) {
    CoreTableMutex *mutex = mutex_raw;

    mutex->lock_count = 0;
    __osSdkHelper_070(mutex, &mutex->mesg_slot, 1);
}

void CoreTable_Update_0013(s32 worker_addr, s32 thread_id) {
    CoreWorkerThread *worker = (CoreWorkerThread *)(uintptr_t)(u32)worker_addr;
    void *pri_raw = kCoreTable_0022;
    const s32 *priority_ptr = pri_raw;

    __osSdkHelper_070(worker->queue_words, worker->mesg_buf, 0x80);
    AnimPose_Get_0096(worker->stack_buf, (s8)(thread_id & 0xFF), 0x1000);
    __osSdkHelper_071(worker, thread_id, CoreTable_Update_0017, worker_addr, &worker->stack_top_word, *priority_ptr);
    osStartThread(worker);
}
