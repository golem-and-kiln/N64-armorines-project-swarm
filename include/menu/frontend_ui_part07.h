#ifndef MENU_FRONTEND_UI_PART07_H
#define MENU_FRONTEND_UI_PART07_H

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

typedef struct FrontendPart07S32Slot {
    s32 value;
} FrontendPart07S32Slot;

typedef struct FrontendPart07U16Slot {
    u16 value;
} FrontendPart07U16Slot;

typedef struct FrontendPart07PixelBuf {
    u16 pixels[1];
} FrontendPart07PixelBuf;

typedef struct FrontendPart07FbPtrSlot {
    FrontendPart07PixelBuf *framebuffer;
} FrontendPart07FbPtrSlot;

typedef struct FrontendPart07StringView {
    u8 chars[1];
} FrontendPart07StringView;

typedef struct FrontendPart07StrPtrSlot {
    const u8 *text;
} FrontendPart07StrPtrSlot;

/* Intrusive player list node overlaid at gAnimState_0048. */
typedef struct FrontendPart07PlayerNode {
    u32 header_word; /* TODO: identify player header word at 0x00 */
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 reserved_10[0xD00U]; /* TODO: identify player fields 0x10-0xD0F */
    struct FrontendPart07PlayerNode *next;
} FrontendPart07PlayerNode;

STATIC_ASSERT(offsetof(FrontendPart07PlayerNode, pos_x) == 0x04U,
              "FrontendPart07PlayerNode pos_x mismatch");
STATIC_ASSERT(offsetof(FrontendPart07PlayerNode, pos_y) == 0x08U,
              "FrontendPart07PlayerNode pos_y mismatch");
STATIC_ASSERT(offsetof(FrontendPart07PlayerNode, pos_z) == 0x0CU,
              "FrontendPart07PlayerNode pos_z mismatch");
STATIC_ASSERT(offsetof(FrontendPart07PlayerNode, next) == 0xD10U,
              "FrontendPart07PlayerNode next mismatch");

typedef struct FrontendPart07PlayerListSlot {
    FrontendPart07PlayerNode *head;
} FrontendPart07PlayerListSlot;

/* N64 libultra __OSThreadContext layout embedded at offset 0x20 of OSThread. */
typedef struct FrontendPart07ThreadContext {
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
} FrontendPart07ThreadContext;

STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_v0) == 0x08U,
              "FrontendPart07ThreadContext reg_v0 mismatch");
STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_v1) == 0x10U,
              "FrontendPart07ThreadContext reg_v1 mismatch");
STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_a0) == 0x18U,
              "FrontendPart07ThreadContext reg_a0 mismatch");
STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_a1) == 0x20U,
              "FrontendPart07ThreadContext reg_a1 mismatch");
STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_a2) == 0x28U,
              "FrontendPart07ThreadContext reg_a2 mismatch");
STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_a3) == 0x30U,
              "FrontendPart07ThreadContext reg_a3 mismatch");
STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_sp) == 0xD0U,
              "FrontendPart07ThreadContext reg_sp mismatch");
STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_ra) == 0xE0U,
              "FrontendPart07ThreadContext reg_ra mismatch");
STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_sr) == 0xF8U,
              "FrontendPart07ThreadContext reg_sr mismatch");
STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_pc) == 0xFCU,
              "FrontendPart07ThreadContext reg_pc mismatch");
STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_cause) == 0x100U,
              "FrontendPart07ThreadContext reg_cause mismatch");
STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_badvaddr) == 0x104U,
              "FrontendPart07ThreadContext reg_badvaddr mismatch");
STATIC_ASSERT(offsetof(FrontendPart07ThreadContext, reg_fpcsr) == 0x10CU,
              "FrontendPart07ThreadContext reg_fpcsr mismatch");

/* N64 libultra OSThread header and saved CPU context. */
typedef struct FrontendPart07Thread {
    u32 next_addr;
    s32 priority;
    u32 queue_addr;
    u32 tlnext_addr;
    u16 state;
    u16 flags;
    s32 id;
    s32 fp;
    u32 thprof_addr;
    FrontendPart07ThreadContext context;
} FrontendPart07Thread;

STATIC_ASSERT(offsetof(FrontendPart07Thread, id) == 0x14U,
              "FrontendPart07Thread id mismatch");
STATIC_ASSERT(offsetof(FrontendPart07Thread, context) == 0x20U,
              "FrontendPart07Thread context mismatch");

#endif /* MENU_FRONTEND_UI_PART07_H */
