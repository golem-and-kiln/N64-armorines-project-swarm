#ifndef MENU_FRONTEND_UI_PART05_H
#define MENU_FRONTEND_UI_PART05_H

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

typedef struct FrontendPart05S32Slot {
    s32 value;
} FrontendPart05S32Slot;

typedef struct FrontendPart05U32Slot {
    u32 value;
} FrontendPart05U32Slot;

typedef struct FrontendPart05F32Slot {
    f32 value;
} FrontendPart05F32Slot;

/* Opaque handle types for typed pointer conversions from integer addresses. */
typedef struct FrontendPart05Msg {
    u32 code;
} FrontendPart05Msg;

typedef struct FrontendPart05Framebuffer {
    u8 pixels[1];
} FrontendPart05Framebuffer;

/* Nested actor sub-state accessed at +0xEDC inside gActorState_0083. */
typedef struct FrontendPart05ActorSubState {
    u8 reserved_00[0x54U]; /* TODO: verify actor sub-state fields before trigger flag */
    s32 triggered;
} FrontendPart05ActorSubState;

STATIC_ASSERT(offsetof(FrontendPart05ActorSubState, triggered) == 0x54U,
              "FrontendPart05ActorSubState triggered mismatch");

typedef struct FrontendPart05ActorState {
    u8 reserved_00[0xEDCU]; /* TODO: verify actor state fields before sub-state */
    FrontendPart05ActorSubState sub_state;
} FrontendPart05ActorState;

STATIC_ASSERT(offsetof(FrontendPart05ActorState, sub_state) == 0xEDCU,
              "FrontendPart05ActorState sub_state mismatch");

/* Menu context holding the trigger-suppression flag at +0x1D598. */
typedef struct FrontendPart05MenuContext {
    u8 reserved_00[0x1D598U]; /* TODO: verify menu context fields before suppress_trigger */
    s32 suppress_trigger;
} FrontendPart05MenuContext;

STATIC_ASSERT(offsetof(FrontendPart05MenuContext, suppress_trigger) == 0x1D598U,
              "FrontendPart05MenuContext suppress_trigger mismatch");

/* Fixed-stride menu configuration entry initialized by Menu_Get_0069. */
typedef struct FrontendPart05ConfigEntry {
    u32 config_word;
    u8 reserved_04[0x24U]; /* TODO: verify remaining entry fields */
} FrontendPart05ConfigEntry;

STATIC_ASSERT(sizeof(FrontendPart05ConfigEntry) == 0x28U,
              "FrontendPart05ConfigEntry size mismatch");

typedef struct FrontendPart05ConfigTable {
    u8 reserved_00[0x64U]; /* TODO: verify header fields before config entries */
    FrontendPart05ConfigEntry entries[FRONTEND_PART05_CONFIG_ENTRY_COUNT];
} FrontendPart05ConfigTable;

STATIC_ASSERT(offsetof(FrontendPart05ConfigTable, entries) == 0x64U,
              "FrontendPart05ConfigTable entries mismatch");

/* Framebuffer descriptor entry stored in the 3-entry table at gWorldState_0081. */
typedef struct FrontendPart05FbDesc {
    u8 reserved_00[0x110U]; /* TODO: verify display-list fields before framebuffer address */
    u32 framebuffer_addr;
    s32 frame_id;
    u8 reserved_118[0x0CU]; /* TODO: verify sync fields before min_retraces */
    u32 min_retraces;
    u8 reserved_128[0x10U]; /* TODO: verify trailing descriptor fields */
} FrontendPart05FbDesc;

STATIC_ASSERT(sizeof(FrontendPart05FbDesc) == 0x138U,
              "FrontendPart05FbDesc size mismatch");
STATIC_ASSERT(offsetof(FrontendPart05FbDesc, framebuffer_addr) == 0x110U,
              "FrontendPart05FbDesc framebuffer_addr mismatch");
STATIC_ASSERT(offsetof(FrontendPart05FbDesc, frame_id) == 0x114U,
              "FrontendPart05FbDesc frame_id mismatch");
STATIC_ASSERT(offsetof(FrontendPart05FbDesc, min_retraces) == 0x124U,
              "FrontendPart05FbDesc min_retraces mismatch");

typedef struct FrontendPart05FbTable {
    FrontendPart05FbDesc entries[FRONTEND_PART05_FB_SLOT_COUNT];
} FrontendPart05FbTable;

typedef struct FrontendPart05FbQueue {
    FrontendPart05FbDesc *entries[1];
} FrontendPart05FbQueue;

/* Opaque N64 OSMesgQueue storage (0x18 bytes on N64). */
typedef struct FrontendPart05MesgQueue {
    u32 words[6];
} FrontendPart05MesgQueue;

STATIC_ASSERT(sizeof(FrontendPart05MesgQueue) == 0x18U,
              "FrontendPart05MesgQueue size mismatch");

/* N64 OSScMsg storage (0x20 bytes). */
typedef struct FrontendPart05SchedMsg {
    u16 type;
    u8 payload[0x1EU];
} FrontendPart05SchedMsg;

STATIC_ASSERT(sizeof(FrontendPart05SchedMsg) == 0x20U,
              "FrontendPart05SchedMsg size mismatch");

/* N64 OSScClient intrusive list node. */
typedef struct FrontendPart05SchedClient {
    struct FrontendPart05SchedClient *next;
    FrontendPart05MesgQueue *msg_q;
} FrontendPart05SchedClient;

/* Embedded N64 OSTask header layout inside an OSScTask. */
typedef struct FrontendPart05OsTask {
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
} FrontendPart05OsTask;

/* N64 RCP scheduler task node (OSScTask). */
typedef struct FrontendPart05SchedTask {
    struct FrontendPart05SchedTask *next;
    u32 state;
    u32 flags;
    void *framebuffer;
    FrontendPart05OsTask list;
    FrontendPart05MesgQueue *msg_q;
    void *msg;
} FrontendPart05SchedTask;

/* N64 RCP scheduler state (OSSched). */
typedef struct FrontendPart05Sched {
    FrontendPart05SchedMsg retrace_msg;
    FrontendPart05SchedMsg prenmi_msg;
    FrontendPart05MesgQueue interrupt_q;
    u32 int_buf[FRONTEND_PART05_SCHED_QUEUE_LEN];
    FrontendPart05MesgQueue cmd_q;
    u32 cmd_buf[FRONTEND_PART05_SCHED_QUEUE_LEN];
    u8 thread_storage[0x230U]; /* OSThread and trailing scheduler padding */
    FrontendPart05SchedClient *client_list;
    FrontendPart05SchedTask *audio_list_head;
    FrontendPart05SchedTask *gfx_list_head;
    FrontendPart05SchedTask *audio_list_tail;
    FrontendPart05SchedTask *gfx_list_tail;
    FrontendPart05SchedTask *cur_rsp_task;
    FrontendPart05SchedTask *cur_rdp_task;
    s32 frame_count;
    s32 do_audio;
} FrontendPart05Sched;

STATIC_ASSERT(offsetof(FrontendPart05Sched, prenmi_msg) == 0x20U,
              "FrontendPart05Sched prenmi_msg mismatch");
STATIC_ASSERT(offsetof(FrontendPart05Sched, interrupt_q) == 0x40U,
              "FrontendPart05Sched interrupt_q mismatch");
STATIC_ASSERT(offsetof(FrontendPart05Sched, int_buf) == 0x58U,
              "FrontendPart05Sched int_buf mismatch");
STATIC_ASSERT(offsetof(FrontendPart05Sched, cmd_q) == 0x78U,
              "FrontendPart05Sched cmd_q mismatch");
STATIC_ASSERT(offsetof(FrontendPart05Sched, cmd_buf) == 0x90U,
              "FrontendPart05Sched cmd_buf mismatch");
STATIC_ASSERT(offsetof(FrontendPart05Sched, thread_storage) == 0xB0U,
              "FrontendPart05Sched thread_storage mismatch");
STATIC_ASSERT(offsetof(FrontendPart05Sched, client_list) == 0x2E0U,
              "FrontendPart05Sched client_list mismatch");

#endif /* MENU_FRONTEND_UI_PART05_H */
