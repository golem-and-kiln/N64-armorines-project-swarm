#ifndef MENU_RCP_SCHEDULER_INTERRUPTS_H
#define MENU_RCP_SCHEDULER_INTERRUPTS_H

#include "common.h"

/* Menu trigger and configuration table constants */
#define FRONTEND_PART05_TRIGGER_CMD_ID          0x99
#define FRONTEND_PART05_CONFIG_ENTRY_COUNT      7

#define FRONTEND_PART05_CONFIG_WORD_0           0x0043004CU
#define FRONTEND_PART05_CONFIG_WORD_1           0x004300E8U
#define FRONTEND_PART05_CONFIG_WORD_2           0x004300ECU
#define FRONTEND_PART05_CONFIG_WORD_3           0x004300F0U
#define FRONTEND_PART05_CONFIG_WORD_4           0x004300F4U
#define FRONTEND_PART05_CONFIG_WORD_5           0x004300F8U
#define FRONTEND_PART05_CONFIG_WORD_6           0x00430058U

/* N64 RCP scheduler task types, state masks, flags, events, and messages */
#define FRONTEND_PART05_TASK_GFX                1U
#define FRONTEND_PART05_TASK_AUDIO              2U

#define FRONTEND_PART05_SC_STATE_RDP            0x01U
#define FRONTEND_PART05_SC_STATE_SP             0x02U
#define FRONTEND_PART05_SC_STATE_ACTIVE_MASK    0x03U
#define FRONTEND_PART05_SC_STATE_YIELD          0x10U
#define FRONTEND_PART05_SC_STATE_YIELDED        0x20U
#define FRONTEND_PART05_SC_STATE_YIELDED_GFX    0x32U

#define FRONTEND_PART05_SC_TYPE_MASK            0x07U
#define FRONTEND_PART05_SC_TYPE_SP              0x02U
#define FRONTEND_PART05_SC_TYPE_XBUS            0x03U
#define FRONTEND_PART05_SC_TYPE_DRAM_SP         0x06U
#define FRONTEND_PART05_SC_TYPE_DRAM_BOTH       0x07U
#define FRONTEND_PART05_SC_FLAG_PARALLEL        0x10U
#define FRONTEND_PART05_SC_FLAG_SWAPBUFFER      0x20U

#define FRONTEND_PART05_RCP_RDP                 1
#define FRONTEND_PART05_RCP_RSP                 2
#define FRONTEND_PART05_RCP_BOTH                3

#define FRONTEND_PART05_SC_RETRACE_MSG          1U
#define FRONTEND_PART05_SC_PRE_NMI_MSG          4U

#define FRONTEND_PART05_MSG_CMD                 6U
#define FRONTEND_PART05_MSG_VIDEO               0x29AU
#define FRONTEND_PART05_MSG_RSP_DONE            0x29BU
#define FRONTEND_PART05_MSG_RDP_DONE            0x29CU
#define FRONTEND_PART05_MSG_PRE_NMI             0x29DU

#define FRONTEND_PART05_EVENT_SP                4U
#define FRONTEND_PART05_EVENT_DP                9U
#define FRONTEND_PART05_EVENT_PRENMI            14U

#define FRONTEND_PART05_OS_MESG_NOBLOCK         0
#define FRONTEND_PART05_OS_MESG_BLOCK           1
#define FRONTEND_PART05_OS_IM_NONE              1

#define FRONTEND_PART05_VI_GAMMA_OFF            2
#define FRONTEND_PART05_PRENMI_SHUTDOWN_FRAMES  20
#define FRONTEND_PART05_WATCHDOG_FRAME_LIMIT    0x4B0
#define FRONTEND_PART05_SCHED_QUEUE_LEN         8
#define FRONTEND_PART05_SCHED_THREAD_ID         7
#define FRONTEND_PART05_SCHED_CMD_Q_OFFSET      0x78
#define FRONTEND_PART05_FB_SLOT_COUNT           3
#define FRONTEND_PART05_NS_TO_MS                1.0e-6f

typedef struct RcpSchedulerInterruptsF32Slot {
    f32 value;
} RcpSchedulerInterruptsF32Slot;

/* Opaque handle types for typed pointer conversions from integer addresses. */
typedef struct RcpSchedulerInterruptsMsg {
    u32 code;
} RcpSchedulerInterruptsMsg;

typedef struct RcpSchedulerInterruptsFramebuffer {
    u8 pixels[1];
} RcpSchedulerInterruptsFramebuffer;

/* Nested actor sub-state accessed at +0xEDC inside gActorState_0083. */
typedef struct RcpSchedulerInterruptsActorSubState {
    u8 pad_00[0x54U]; /* 0x00: unreferenced padding */
    s32 triggered;
} RcpSchedulerInterruptsActorSubState;

STATIC_ASSERT(offsetof(RcpSchedulerInterruptsActorSubState, triggered) == 0x54U,
              "RcpSchedulerInterruptsActorSubState triggered mismatch");

typedef struct RcpSchedulerInterruptsActorState {
    u8 pad_00[0xEDCU]; /* 0x00: unreferenced padding */
    RcpSchedulerInterruptsActorSubState sub_state;
} RcpSchedulerInterruptsActorState;

STATIC_ASSERT(offsetof(RcpSchedulerInterruptsActorState, sub_state) == 0xEDCU,
              "RcpSchedulerInterruptsActorState sub_state mismatch");

/* Menu context holding the trigger-suppression flag at +0x1D598. */
typedef struct RcpSchedulerInterruptsMenuContext {
    u8 pad_00[0x1D598U]; /* 0x00: unreferenced padding */
    s32 suppress_trigger;
} RcpSchedulerInterruptsMenuContext;

STATIC_ASSERT(offsetof(RcpSchedulerInterruptsMenuContext, suppress_trigger) == 0x1D598U,
              "RcpSchedulerInterruptsMenuContext suppress_trigger mismatch");

/* Fixed-stride menu configuration entry initialized by Menu_Get_0069. */
typedef struct RcpSchedulerInterruptsConfigEntry {
    u32 config_word;
    u8 pad_04[0x24U]; /* 0x04: unreferenced padding */
} RcpSchedulerInterruptsConfigEntry;

STATIC_ASSERT(sizeof(RcpSchedulerInterruptsConfigEntry) == 0x28U,
              "RcpSchedulerInterruptsConfigEntry size mismatch");

typedef struct RcpSchedulerInterruptsConfigTable {
    u8 pad_00[0x64U]; /* 0x00: unreferenced padding */
    RcpSchedulerInterruptsConfigEntry entries[FRONTEND_PART05_CONFIG_ENTRY_COUNT];
} RcpSchedulerInterruptsConfigTable;

STATIC_ASSERT(offsetof(RcpSchedulerInterruptsConfigTable, entries) == 0x64U,
              "RcpSchedulerInterruptsConfigTable entries mismatch");

/* Framebuffer descriptor entry stored in the 3-entry table at gWorldState_0081. */
typedef struct RcpSchedulerInterruptsFbDesc {
    u8 pad_00[0x110U]; /* 0x00: unreferenced padding */
    u32 framebuffer_addr;
    s32 frame_id;
    u8 pad_118[0x0CU]; /* 0x118: unreferenced padding */
    u32 min_retraces;
    u8 pad_128[0x10U]; /* 0x128: unreferenced padding */
} RcpSchedulerInterruptsFbDesc;

STATIC_ASSERT(sizeof(RcpSchedulerInterruptsFbDesc) == 0x138U,
              "RcpSchedulerInterruptsFbDesc size mismatch");
STATIC_ASSERT(offsetof(RcpSchedulerInterruptsFbDesc, framebuffer_addr) == 0x110U,
              "RcpSchedulerInterruptsFbDesc framebuffer_addr mismatch");
STATIC_ASSERT(offsetof(RcpSchedulerInterruptsFbDesc, frame_id) == 0x114U,
              "RcpSchedulerInterruptsFbDesc frame_id mismatch");
STATIC_ASSERT(offsetof(RcpSchedulerInterruptsFbDesc, min_retraces) == 0x124U,
              "RcpSchedulerInterruptsFbDesc min_retraces mismatch");

typedef struct RcpSchedulerInterruptsFbTable {
    RcpSchedulerInterruptsFbDesc entries[FRONTEND_PART05_FB_SLOT_COUNT];
} RcpSchedulerInterruptsFbTable;

typedef struct RcpSchedulerInterruptsFbQueue {
    RcpSchedulerInterruptsFbDesc *entries[1];
} RcpSchedulerInterruptsFbQueue;

/* N64 OSScMsg storage (0x20 bytes). */
typedef struct RcpSchedulerInterruptsSchedMsg {
    u16 type;
    u8 payload[0x1EU];
} RcpSchedulerInterruptsSchedMsg;

STATIC_ASSERT(sizeof(RcpSchedulerInterruptsSchedMsg) == 0x20U,
              "RcpSchedulerInterruptsSchedMsg size mismatch");

/* N64 OSScClient intrusive list node. */
typedef struct RcpSchedulerInterruptsSchedClient {
    struct RcpSchedulerInterruptsSchedClient *next;
    SwarmMesgQueueWords *msg_q;
} RcpSchedulerInterruptsSchedClient;

/* Embedded N64 OSTask header layout inside an OSScTask. */
typedef struct RcpSchedulerInterruptsOsTask {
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
    void *data_ptr;
    u32 data_size;
    void *yield_data_ptr;
    u32 yield_data_size;
} RcpSchedulerInterruptsOsTask;

/* N64 RCP scheduler task node (OSScTask). */
typedef struct RcpSchedulerInterruptsSchedTask {
    struct RcpSchedulerInterruptsSchedTask *next;
    u32 state;
    u32 flags;
    void *framebuffer;
    RcpSchedulerInterruptsOsTask list;
    SwarmMesgQueueWords *msg_q;
    void *msg;
} RcpSchedulerInterruptsSchedTask;

/* N64 RCP scheduler state (OSSched). */
typedef struct RcpSchedulerInterruptsSched {
    RcpSchedulerInterruptsSchedMsg retrace_msg;
    RcpSchedulerInterruptsSchedMsg prenmi_msg;
    SwarmMesgQueueWords interrupt_q;
    u32 int_buf[FRONTEND_PART05_SCHED_QUEUE_LEN];
    SwarmMesgQueueWords cmd_q;
    u32 cmd_buf[FRONTEND_PART05_SCHED_QUEUE_LEN];
    u8 thread_storage[0x230U]; /* OSThread and trailing scheduler padding */
    RcpSchedulerInterruptsSchedClient *client_list;
    RcpSchedulerInterruptsSchedTask *audio_list_head;
    RcpSchedulerInterruptsSchedTask *gfx_list_head;
    RcpSchedulerInterruptsSchedTask *audio_list_tail;
    RcpSchedulerInterruptsSchedTask *gfx_list_tail;
    RcpSchedulerInterruptsSchedTask *cur_rsp_task;
    RcpSchedulerInterruptsSchedTask *cur_rdp_task;
    s32 frame_count;
    s32 do_audio;
} RcpSchedulerInterruptsSched;

STATIC_ASSERT(offsetof(RcpSchedulerInterruptsSched, prenmi_msg) == 0x20U,
              "RcpSchedulerInterruptsSched prenmi_msg mismatch");
STATIC_ASSERT(offsetof(RcpSchedulerInterruptsSched, interrupt_q) == 0x40U,
              "RcpSchedulerInterruptsSched interrupt_q mismatch");
STATIC_ASSERT(offsetof(RcpSchedulerInterruptsSched, int_buf) == 0x58U,
              "RcpSchedulerInterruptsSched int_buf mismatch");
STATIC_ASSERT(offsetof(RcpSchedulerInterruptsSched, cmd_q) == 0x78U,
              "RcpSchedulerInterruptsSched cmd_q mismatch");
STATIC_ASSERT(offsetof(RcpSchedulerInterruptsSched, cmd_buf) == 0x90U,
              "RcpSchedulerInterruptsSched cmd_buf mismatch");
STATIC_ASSERT(offsetof(RcpSchedulerInterruptsSched, thread_storage) == 0xB0U,
              "RcpSchedulerInterruptsSched thread_storage mismatch");
STATIC_ASSERT(offsetof(RcpSchedulerInterruptsSched, client_list) == 0x2E0U,
              "RcpSchedulerInterruptsSched client_list mismatch");

#endif /* MENU_RCP_SCHEDULER_INTERRUPTS_H */
