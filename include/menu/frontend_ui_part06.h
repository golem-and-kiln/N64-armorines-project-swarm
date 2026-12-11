#ifndef MENU_FRONTEND_UI_PART06_H
#define MENU_FRONTEND_UI_PART06_H

#include "common.h"

/* N64 RCP scheduler task types, state bits, flags, and queue constants */
#define FRONTEND_PART06_TASK_GFX                    1U
#define FRONTEND_PART06_TASK_AUDIO                  2U

#define FRONTEND_PART06_SC_STATE_ACTIVE_MASK        0x03U
#define FRONTEND_PART06_SC_STATE_YIELD              0x10U
#define FRONTEND_PART06_SC_STATE_YIELD_CLEAR_MASK   0x30U

#define FRONTEND_PART06_SC_FLAG_SWAPBUFFER          0x20U
#define FRONTEND_PART06_SC_FLAG_SWAP_LAST_MASK      0x60U

#define FRONTEND_PART06_SCHED_INTERRUPT_Q_OFFSET    0x40
#define FRONTEND_PART06_SCHED_CMD_MSG               6U
#define FRONTEND_PART06_OS_MESG_NOBLOCK             0
#define FRONTEND_PART06_OS_MESG_BLOCK               1

#define FRONTEND_PART06_CORE_PRIO_STATE_SET         2

/* Crash-screen bitmap console geometry, font bounds, and RGBA5551 colors */
#define FRONTEND_PART06_CONSOLE_LEFT_MARGIN_COL     2U
#define FRONTEND_PART06_CONSOLE_TAB_WIDTH           8U
#define FRONTEND_PART06_FONT_ASCII_START            0x20
#define FRONTEND_PART06_FONT_GLYPH_COUNT            0x60
#define FRONTEND_PART06_FONT_FALLBACK_GLYPH         0x1F
#define FRONTEND_PART06_FONT_GLYPH_WIDTH            8
#define FRONTEND_PART06_FONT_GLYPH_HEIGHT           16

#define FRONTEND_PART06_COLOR_DEFAULT               0xA529U
#define FRONTEND_PART06_COLOR_HIGHLIGHT             0xF7A9U

#define FRONTEND_PART06_STACK_PRINT_LIMIT           6

typedef struct FrontendPart06S32Slot {
    s32 value;
} FrontendPart06S32Slot;

typedef struct FrontendPart06U32Slot {
    u32 value;
} FrontendPart06U32Slot;

typedef struct FrontendPart06U16Slot {
    u16 value;
} FrontendPart06U16Slot;

typedef struct FrontendPart06PixelBuf {
    u16 pixels[1];
} FrontendPart06PixelBuf;

typedef struct FrontendPart06SchedMsg {
    u32 code;
} FrontendPart06SchedMsg;

/* Embedded N64 OSTask header layout inside an OSScTask. */
typedef struct FrontendPart06OsTask {
    u32 type;
    u32 flags;
    void *ucode_boot;
    u32 ucode_boot_size;
    void *ucode;
    u32 ucode_size;
    void *ucode_data;
    u32 ucode_data_size;
    void *dram_stack;
    u32 dram_stack_size;
    void *output_buff;
    u64 *output_buff_size;
} FrontendPart06OsTask;

/* N64 RCP scheduler task node (OSScTask). */
typedef struct FrontendPart06SchedTask {
    struct FrontendPart06SchedTask *next;
    u32 state;
    u32 flags;
    void *framebuffer;
    FrontendPart06OsTask list;
} FrontendPart06SchedTask;

/* Opaque N64 OSMesgQueue storage slot (0x18 bytes on N64). */
typedef struct FrontendPart06MesgQueue {
    u32 words[6];
} FrontendPart06MesgQueue;

STATIC_ASSERT(sizeof(FrontendPart06MesgQueue) == 0x18U,
              "FrontendPart06MesgQueue size mismatch");

/* N64 RCP scheduler state (OSSched). */
typedef struct FrontendPart06Sched {
    u8 reserved_00[0x40U]; /* retrace/prenmi messages and scheduler header */
    FrontendPart06MesgQueue interrupt_q;
    u8 reserved_58[0x20U]; /* interrupt queue message buffer */
    FrontendPart06MesgQueue cmd_q;
    u8 reserved_90[0x264U]; /* command buffer, thread, and client queues */
    FrontendPart06SchedTask *cur_rsp_task;
    FrontendPart06SchedTask *cur_rdp_task;
    void *client_list;
    s32 do_audio;
} FrontendPart06Sched;

STATIC_ASSERT(offsetof(FrontendPart06Sched, interrupt_q) == 0x40U,
              "FrontendPart06Sched interrupt_q mismatch");
STATIC_ASSERT(offsetof(FrontendPart06Sched, cmd_q) == 0x78U,
              "FrontendPart06Sched cmd_q mismatch");

/* Register bitfield descriptor table entry for crash-screen register dumps. */
typedef struct FrontendPart06RegBitDesc {
    u32 mask;
    u32 match_value;
    const u8 *name;
} FrontendPart06RegBitDesc;

/* Partial view of N64 __OSThreadContext exposing the low 32-bit SP word at 0xD4. */
typedef struct FrontendPart06ThreadContext {
    u8 reserved_00[0xD0U]; /* saved general registers before $sp */
    u32 reg_sp_hi;
    u32 reg_sp_lo;
} FrontendPart06ThreadContext;

STATIC_ASSERT(offsetof(FrontendPart06ThreadContext, reg_sp_lo) == 0xD4U,
              "FrontendPart06ThreadContext reg_sp_lo mismatch");

#endif /* MENU_FRONTEND_UI_PART06_H */
