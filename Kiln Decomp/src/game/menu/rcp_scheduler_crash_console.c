/* N64 RCP scheduler task execution helpers and crash-screen bitmap text
 * console routines for printing formatted registers and call stacks. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/rcp_scheduler_crash_console.h"

static void FrontendPart06_PrintBytes(const u8 *text) {
    while (*text != 0U) {
        Menu_Get_0087((s32)*text);
        text++;
    }
}

static void FrontendPart06_PrintLiteral(const char *text) {
    while (*text != '\0') {
        Menu_Get_0087((s32)(u8)*text);
        text++;
    }
}

static void FrontendPart06_PrintHex32(u32 value) {
    s32 byte_index;

    for (byte_index = 0; byte_index < 4; byte_index++) {
        u32 shifted = value >> ((3 - byte_index) * 8);
        SysInit_Update_0003((s32)shifted);
    }
}

static void FrontendPart06_PrintLabeledHex(const u8 *label, u32 value) {
    FrontendPart06_PrintBytes(label);
    FrontendPart06_PrintLiteral(": ");
    FrontendPart06_PrintHex32(value);
}

static void FrontendPart06_AdvanceLine(s32 fb_height,
                                       SwarmU32Slot *col_slot,
                                       SwarmU32Slot *row_slot) {
    u32 next_row;
    u32 max_rows;

    col_slot->value = FRONTEND_PART06_CONSOLE_LEFT_MARGIN_COL;
    next_row = row_slot->value + 1U;
    row_slot->value = next_row;

    max_rows = (u32)((fb_height / FRONTEND_PART06_FONT_GLYPH_HEIGHT) - 1);
    if (next_row >= max_rows) {
        row_slot->value = 0U;
    }
}

s32 Menu_Update_0081(void *task_ptr) {
    RcpSchedulerCrashConsoleSchedTask *task = task_ptr;

    if ((task->state & FRONTEND_PART06_SC_STATE_ACTIVE_MASK) != 0U) {
        return 0;
    }

    if ((task->list.type == FRONTEND_PART06_TASK_GFX) &&
        ((task->flags & FRONTEND_PART06_SC_FLAG_SWAP_LAST_MASK) ==
         FRONTEND_PART06_SC_FLAG_SWAP_LAST_MASK)) {
        __osSdkHelper_067(task->framebuffer);
    }

    return 1;
}

void Menu_Update_0082(void *sched_ptr, void *sp_task_ptr, void *dp_task_ptr) {
    RcpSchedulerCrashConsoleSched *sched = sched_ptr;
    RcpSchedulerCrashConsoleSchedTask *sp_task = sp_task_ptr;
    RcpSchedulerCrashConsoleSchedTask *dp_task = dp_task_ptr;
    void *rdp_active_raw = kMenuTable_0033;
    SwarmS32Slot *rdp_active_slot = rdp_active_raw;
    void *rdp_count_raw = kMenuTable_0034;
    SwarmS32Slot *rdp_count_slot = rdp_count_raw;

    if ((dp_task != NULL) &&
        ((dp_task->flags & FRONTEND_PART06_SC_FLAG_SWAPBUFFER) != 0U) &&
        ((dp_task->state & FRONTEND_PART06_SC_STATE_YIELD) == 0U)) {
        u64 now = __osSdkHelper_074();

        gMenuState_0087 = (s32)(now >> 32);
        gMenuState_0088 = (u32)now;
    }

    if (sp_task != NULL) {
        RcpSchedulerCrashConsoleOsTask *os_task = &sp_task->list;

        if (os_task->type == FRONTEND_PART06_TASK_AUDIO) {
            u64 now;

            osWritebackDCacheAll();
            now = __osSdkHelper_074();
            gMenuState_0082 = (s32)(now >> 32);
            gMenuState_0083 = (u32)now;
        } else if ((sp_task->flags & FRONTEND_PART06_SC_FLAG_SWAPBUFFER) != 0U) {
            u64 now = __osSdkHelper_074();

            gMenuState_0085 = (s32)(now >> 32);
            gMenuState_0086 = (u32)now;
            if ((sp_task->state & FRONTEND_PART06_SC_STATE_YIELD) == 0U) {
                gMenuState_0089 = (s32)(now >> 32);
                gMenuState_0090 = (u32)now;
                gMenuFloat_0084 = 0.0f;
            }
        }

        sp_task->state &= ~FRONTEND_PART06_SC_STATE_YIELD_CLEAR_MASK;
        __osSdkHelper_050(os_task);
        __osSdkHelper_051(os_task);
        sched->cur_rsp_task = sp_task;
        if (sp_task == dp_task) {
            sched->cur_rdp_task = dp_task;
        }
    }

    if ((dp_task != NULL) && (dp_task != sp_task)) {
        osDpSetNextBuffer(dp_task->list.output_buff, *dp_task->list.output_buff_size);
        rdp_active_slot->value = 1;
        rdp_count_slot->value = 0;
        sched->cur_rdp_task = dp_task;
    }
}

void Menu_Update_0083(void *sched_ptr) {
    RcpSchedulerCrashConsoleSched *sched = sched_ptr;
    RcpSchedulerCrashConsoleSchedTask *rsp_task = sched->cur_rsp_task;

    if (rsp_task->list.type == FRONTEND_PART06_TASK_GFX) {
        rsp_task->state |= FRONTEND_PART06_SC_STATE_YIELD;
        __osSdkHelper_055(rsp_task);
    }
}

void Menu_Update_0084(void *sched_ptr) {
    RcpSchedulerCrashConsoleSched *sched = sched_ptr;
    void *core_state_raw = kCoreTable_0019;
    SwarmS32Slot *core_state_slot = core_state_raw;
    void *core_pri_raw = kCoreTable_0024;
    const SwarmS32Slot *core_pri_slot = core_pri_raw;
    void *queued_msg = NULL;
    void *next_sp_task = NULL;
    void *next_dp_task = NULL;
    s32 avail_mask;

    while (osRecvMesg(&sched->cmd_q, &queued_msg, FRONTEND_PART06_OS_MESG_NOBLOCK) != -1) {
        RcpSchedulerCrashConsoleSchedTask *task = queued_msg;

        if ((task->list.type == FRONTEND_PART06_TASK_GFX) &&
            ((task->flags & FRONTEND_PART06_SC_FLAG_SWAPBUFFER) != 0U) &&
            (core_state_slot->value == 0)) {
            core_state_slot->value = FRONTEND_PART06_CORE_PRIO_STATE_SET;
            __osSdkHelper_077((s32)(uintptr_t)&gCoreState_0040, core_pri_slot->value);
        }

        Menu_Get_0079(sched, task);
    }

    if ((sched->do_audio != 0) && (sched->cur_rsp_task != NULL)) {
        Menu_Update_0083(sched);
        return;
    }

    avail_mask = ((sched->cur_rsp_task == NULL) ? 2 : 0) |
                 ((sched->cur_rdp_task == NULL) ? 1 : 0);
    if (Menu_Dispatch_0074(sched, &next_sp_task, &next_dp_task, avail_mask) != avail_mask) {
        Menu_Update_0082(sched, next_sp_task, next_dp_task);
    }
}

s32 Menu_Stub_0085(s32 sched_addr) {
    return sched_addr + FRONTEND_PART06_SCHED_INTERRUPT_Q_OFFSET;
}

void Menu_Update_0086(void *sched_ptr, void *task_msg) {
    RcpSchedulerCrashConsoleSched *sched = sched_ptr;
    RcpSchedulerCrashConsoleSchedMsg *cmd_notify =
        (RcpSchedulerCrashConsoleSchedMsg *)(uintptr_t)FRONTEND_PART06_SCHED_CMD_MSG;

    osSendMesg(&sched->cmd_q, task_msg, FRONTEND_PART06_OS_MESG_BLOCK);
    osSendMesg(&sched->interrupt_q, cmd_notify, FRONTEND_PART06_OS_MESG_BLOCK);
}

void Menu_Get_0087(s32 ch) {
    void *width_raw = kAnimTable_0016;
    const SwarmS32Slot *width_slot = width_raw;
    void *height_raw = kAnimTable_0017;
    const SwarmS32Slot *height_slot = height_raw;
    void *col_raw = kMenuTable_0037;
    SwarmU32Slot *col_slot = col_raw;
    void *row_raw = kMenuTable_0038;
    SwarmU32Slot *row_slot = row_raw;
    void *bg_color_raw = kMenuTable_0039;
    const SwarmU16Slot *bg_color_slot = bg_color_raw;
    const u8 *font_bitmap = kMenuTable_0036;
    SwarmPixelBuf *framebuffer;
    s32 glyph_index;
    s32 fb_width;
    s32 base_x;
    s32 base_y;
    s32 row;
    s32 col;
    u32 max_cols;

    switch (ch) {
        case '\n':
            FrontendPart06_AdvanceLine(height_slot->value, col_slot, row_slot);
            return;
        case '\t':
            col_slot->value += FRONTEND_PART06_CONSOLE_TAB_WIDTH;
            max_cols = (u32)((width_slot->value / FRONTEND_PART06_FONT_GLYPH_WIDTH) - 1);
            if (col_slot->value >= max_cols) {
                FrontendPart06_AdvanceLine(height_slot->value, col_slot, row_slot);
            }
            return;
        case '\f':
            row_slot->value = 0U;
            col_slot->value = FRONTEND_PART06_CONSOLE_LEFT_MARGIN_COL;
            return;
        case '\r':
            col_slot->value = FRONTEND_PART06_CONSOLE_LEFT_MARGIN_COL;
            return;
        default:
            break;
    }

    glyph_index = ch - FRONTEND_PART06_FONT_ASCII_START;
    if ((glyph_index < 0) || (glyph_index >= FRONTEND_PART06_FONT_GLYPH_COUNT)) {
        glyph_index = FRONTEND_PART06_FONT_FALLBACK_GLYPH;
    }

    fb_width = width_slot->value;
    framebuffer = (SwarmPixelBuf *)(uintptr_t)(u32)gMenuState_0091;
    base_y = (s32)(row_slot->value * (u32)FRONTEND_PART06_FONT_GLYPH_HEIGHT);
    base_x = (s32)(col_slot->value * (u32)FRONTEND_PART06_FONT_GLYPH_WIDTH);

    for (row = 0; row < FRONTEND_PART06_FONT_GLYPH_HEIGHT; row++) {
        u8 glyph_row = font_bitmap[(glyph_index * FRONTEND_PART06_FONT_GLYPH_HEIGHT) + row];
        s32 row_offset = ((base_y + row) * fb_width) + base_x;

        for (col = 0; col < FRONTEND_PART06_FONT_GLYPH_WIDTH; col++) {
            s32 bit = ((s32)glyph_row >> (7 - col)) & 1;

            if (bit == 0) {
                framebuffer->pixels[row_offset + col] = bg_color_slot->value;
            } else {
                framebuffer->pixels[row_offset + col] = (u16)gMenuState_0092;
            }
        }
    }

    col_slot->value++;
    max_cols = (u32)((width_slot->value / FRONTEND_PART06_FONT_GLYPH_WIDTH) - 1);
    if (col_slot->value >= max_cols) {
        FrontendPart06_AdvanceLine(height_slot->value, col_slot, row_slot);
    }
}

void Menu_Update_0088(u32 reg_value, void *label_ptr, void *desc_table_ptr) {
    const u8 *label = label_ptr;
    const RcpSchedulerCrashConsoleRegBitDesc *desc = desc_table_ptr;
    s32 is_first = 1;

    FrontendPart06_PrintLabeledHex(label, reg_value);
    FrontendPart06_PrintLiteral("<");

    while (desc->mask != 0U) {
        if ((reg_value & desc->mask) == desc->match_value) {
            if (is_first != 0) {
                is_first = 0;
            } else {
                FrontendPart06_PrintLiteral(",");
            }
            FrontendPart06_PrintBytes(desc->name);
        }
        desc++;
    }

    FrontendPart06_PrintLiteral(">\n");
}

void Menu_Update_0089(void *label1_ptr, u32 value1, void *label2_ptr, u32 value2) {
    const u8 *label1 = label1_ptr;
    const u8 *label2 = label2_ptr;

    FrontendPart06_PrintLabeledHex(label1, value1);
    FrontendPart06_PrintLiteral("   ");
    FrontendPart06_PrintLabeledHex(label2, value2);
    FrontendPart06_PrintLiteral("\n");
}

void Menu_Update_0090(void *label1_ptr, u32 value1, void *label2_ptr, u32 value2) {
    const u8 *label1 = label1_ptr;
    const u8 *label2 = label2_ptr;

    FrontendPart06_PrintLabeledHex(label1, value1);
    FrontendPart06_PrintLiteral("   ");

    gMenuState_0092 = (s16)FRONTEND_PART06_COLOR_HIGHLIGHT;
    FrontendPart06_PrintLabeledHex(label2, value2);
    gMenuState_0092 = (s16)FRONTEND_PART06_COLOR_DEFAULT;
    FrontendPart06_PrintLiteral("\n");
}

void Menu_Update_0091(void *label1_ptr, u32 value1, void *label2_ptr, u32 value2,
                      void *label3_ptr, u32 value3, void *label4_ptr, u32 value4) {
    const u8 *label1 = label1_ptr;
    const u8 *label2 = label2_ptr;
    const u8 *label3 = label3_ptr;
    const u8 *label4 = label4_ptr;

    FrontendPart06_PrintLabeledHex(label1, value1);
    FrontendPart06_PrintLiteral("   ");
    FrontendPart06_PrintLabeledHex(label2, value2);
    FrontendPart06_PrintLiteral("   ");
    FrontendPart06_PrintLabeledHex(label3, value3);
    FrontendPart06_PrintLiteral("   ");
    FrontendPart06_PrintLabeledHex(label4, value4);
    FrontendPart06_PrintLiteral("\n");
}

void Menu_Update_0092(void *stack_base_ptr, s32 stack_size, void *context_ptr, s32 fill_byte) {
    const u8 *stack_bottom = stack_base_ptr;
    const u8 *stack_top = stack_bottom + stack_size;
    const u8 *stack_low = stack_bottom;
    const RcpSchedulerCrashConsoleThreadContext *ctx = context_ptr;
    const SwarmU32Slot *scan_word;
    u8 sentinel = (u8)((u32)fill_byte & 0xFFU);
    s32 printed_count = 1;

    while (*stack_low == sentinel) {
        stack_low++;
    }

    FrontendPart06_PrintLiteral("\n");
    FrontendPart06_PrintLiteral("Call stack ");
    FrontendPart06_PrintLiteral("(top:");
    FrontendPart06_PrintHex32((u32)(uintptr_t)stack_top);
    FrontendPart06_PrintLiteral(" bot:");
    FrontendPart06_PrintHex32((u32)(uintptr_t)stack_bottom);
    FrontendPart06_PrintLiteral(" low:");
    FrontendPart06_PrintHex32((u32)(uintptr_t)stack_low);
    FrontendPart06_PrintLiteral(")\n");

    scan_word = (const SwarmU32Slot *)(uintptr_t)ctx->reg_sp_lo;
    gMenuState_0092 = (s16)FRONTEND_PART06_COLOR_HIGHLIGHT;

    while (((uintptr_t)scan_word < (uintptr_t)stack_top) &&
           (printed_count < FRONTEND_PART06_STACK_PRINT_LIMIT)) {
        u32 candidate_addr = scan_word->value;

        if (AnimPose_Get_0102(candidate_addr) != 0) {
            FrontendPart06_PrintHex32(candidate_addr);
            FrontendPart06_PrintLiteral("\n");
            printed_count++;
        }
        scan_word++;
    }

    gMenuState_0092 = (s16)FRONTEND_PART06_COLOR_DEFAULT;
}
