#ifndef CORE_OFFSET_TABLE_MUTEX_RNC_H
#define CORE_OFFSET_TABLE_MUTEX_RNC_H

#include "common.h"

typedef struct CoreTableByteView {
    u8 byte;
} CoreTableByteView;

typedef struct CoreTableIntSlot {
    s32 value;
} CoreTableIntSlot;

typedef struct CoreTableBitReader {
    const u8 *src;
    u32 bit_buf;
} CoreTableBitReader;

typedef struct CoreGridBuffer {
    s32 rows;
    s32 cols;
    u8 data[1];
} CoreGridBuffer;

STATIC_ASSERT(offsetof(CoreGridBuffer, data) == 0x08, "CoreGridBuffer data offset mismatch");

typedef struct CoreTableMutex {
    u32 queue_words[6];
    u32 mesg_slot;
    s32 lock_count;
} CoreTableMutex;

STATIC_ASSERT(sizeof(CoreTableMutex) == 0x20, "CoreTableMutex size mismatch");
STATIC_ASSERT(offsetof(CoreTableMutex, mesg_slot) == 0x18, "CoreTableMutex mesg_slot offset mismatch");
STATIC_ASSERT(offsetof(CoreTableMutex, lock_count) == 0x1C, "CoreTableMutex lock_count offset mismatch");

typedef struct CoreWorkerThread {
    u8 thread_obj[0x230];
    u32 queue_words[6];
    u32 mesg_buf[0x80];
    u8 stack_buf[0x1000];
    s32 stack_top_word;
} CoreWorkerThread;

STATIC_ASSERT(offsetof(CoreWorkerThread, queue_words) == 0x230, "CoreWorkerThread queue_words offset mismatch");
STATIC_ASSERT(offsetof(CoreWorkerThread, mesg_buf) == 0x248, "CoreWorkerThread mesg_buf offset mismatch");
STATIC_ASSERT(offsetof(CoreWorkerThread, stack_buf) == 0x448, "CoreWorkerThread stack_buf offset mismatch");
STATIC_ASSERT(offsetof(CoreWorkerThread, stack_top_word) == 0x1448, "CoreWorkerThread stack_top_word offset mismatch");

#endif /* CORE_OFFSET_TABLE_MUTEX_RNC_H */
