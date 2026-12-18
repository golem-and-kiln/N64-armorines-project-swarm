#ifndef MENU_CRASH_ASSERTION_DUMP_H
#define MENU_CRASH_ASSERTION_DUMP_H

#include "common.h"

#define FRONTEND_PART07_WAIT_SCALE          9.999999974752427e-07f
#define FRONTEND_PART07_WAIT_LIMIT          4.0f
#define FRONTEND_PART07_PLAYER_COORD_SCALE  0.09765625f

#define FRONTEND_PART07_COLOR_INIT_FG       0xA529U
#define FRONTEND_PART07_COLOR_TEXT_FG       0xF7A9U
#define FRONTEND_PART07_COLOR_CLEAR_BG      0x2955U

#define FRONTEND_PART07_THREAD_0            0
#define FRONTEND_PART07_THREAD_1            1
#define FRONTEND_PART07_THREAD_7            7
#define FRONTEND_PART07_THREAD_8            8

#define FRONTEND_PART07_STACK_SIZE_THREAD_0 0x80
#define FRONTEND_PART07_STACK_SIZE_THREAD_1 0x8000
#define FRONTEND_PART07_STACK_SIZE_THREAD_7 0x2000
#define FRONTEND_PART07_STACK_SIZE_THREAD_8 0x2800

typedef struct CrashAssertionDumpFbPtrSlot {
    SwarmPixelBuf *framebuffer;
} CrashAssertionDumpFbPtrSlot;

typedef struct CrashAssertionDumpStringView {
    u8 chars[1];
} CrashAssertionDumpStringView;

typedef struct CrashAssertionDumpStrPtrSlot {
    const u8 *text;
} CrashAssertionDumpStrPtrSlot;

/* Intrusive player list node overlaid at gAnimState_0048. */
typedef struct CrashAssertionDumpPlayerNode {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_10[0xD00U]; /* 0x10: unreferenced padding */
    struct CrashAssertionDumpPlayerNode *next;
} CrashAssertionDumpPlayerNode;

STATIC_ASSERT(offsetof(CrashAssertionDumpPlayerNode, pos_x) == 0x04U,
              "CrashAssertionDumpPlayerNode pos_x mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpPlayerNode, pos_y) == 0x08U,
              "CrashAssertionDumpPlayerNode pos_y mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpPlayerNode, pos_z) == 0x0CU,
              "CrashAssertionDumpPlayerNode pos_z mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpPlayerNode, next) == 0xD10U,
              "CrashAssertionDumpPlayerNode next mismatch");

typedef struct CrashAssertionDumpPlayerListSlot {
    CrashAssertionDumpPlayerNode *head;
} CrashAssertionDumpPlayerListSlot;

/* N64 libultra __OSThreadContext layout embedded at offset 0x20 of OSThread. */
typedef struct CrashAssertionDumpThreadContext {
    u64 reg_at;
    u64 reg_v0;
    u64 reg_v1;
    u64 reg_a0;
    u64 reg_a1;
    u64 reg_a2;
    u64 reg_a3;
    u64 reg_t0;
    u64 reg_t1;
    u64 reg_t2;
    u64 reg_t3;
    u64 reg_t4;
    u64 reg_t5;
    u64 reg_t6;
    u64 reg_t7;
    u64 reg_s0;
    u64 reg_s1;
    u64 reg_s2;
    u64 reg_s3;
    u64 reg_s4;
    u64 reg_s5;
    u64 reg_s6;
    u64 reg_s7;
    u64 reg_t8;
    u64 reg_t9;
    u64 reg_gp;
    u64 reg_sp;
    u64 reg_s8;
    u64 reg_ra;
    u64 reg_lo;
    u64 reg_hi;
    u32 reg_sr;
    u32 reg_pc;
    u32 reg_cause;
    u32 reg_badvaddr;
    u32 reg_rcp;
    u32 reg_fpcsr;
} CrashAssertionDumpThreadContext;

STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_v0) == 0x08U,
              "CrashAssertionDumpThreadContext reg_v0 mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_v1) == 0x10U,
              "CrashAssertionDumpThreadContext reg_v1 mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_a0) == 0x18U,
              "CrashAssertionDumpThreadContext reg_a0 mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_a1) == 0x20U,
              "CrashAssertionDumpThreadContext reg_a1 mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_a2) == 0x28U,
              "CrashAssertionDumpThreadContext reg_a2 mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_a3) == 0x30U,
              "CrashAssertionDumpThreadContext reg_a3 mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_sp) == 0xD0U,
              "CrashAssertionDumpThreadContext reg_sp mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_ra) == 0xE0U,
              "CrashAssertionDumpThreadContext reg_ra mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_sr) == 0xF8U,
              "CrashAssertionDumpThreadContext reg_sr mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_pc) == 0xFCU,
              "CrashAssertionDumpThreadContext reg_pc mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_cause) == 0x100U,
              "CrashAssertionDumpThreadContext reg_cause mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_badvaddr) == 0x104U,
              "CrashAssertionDumpThreadContext reg_badvaddr mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThreadContext, reg_fpcsr) == 0x10CU,
              "CrashAssertionDumpThreadContext reg_fpcsr mismatch");

/* N64 libultra OSThread header and saved CPU context. */
typedef struct CrashAssertionDumpThread {
    u32 next_addr;
    s32 priority;
    u32 queue_addr;
    u32 tlnext_addr;
    u16 state;
    u16 flags;
    s32 id;
    s32 fp;
    u32 thprof_addr;
    CrashAssertionDumpThreadContext context;
} CrashAssertionDumpThread;

STATIC_ASSERT(offsetof(CrashAssertionDumpThread, id) == 0x14U,
              "CrashAssertionDumpThread id mismatch");
STATIC_ASSERT(offsetof(CrashAssertionDumpThread, context) == 0x20U,
              "CrashAssertionDumpThread context mismatch");

#endif /* MENU_CRASH_ASSERTION_DUMP_H */
