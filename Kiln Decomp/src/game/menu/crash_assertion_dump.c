/* On-screen crash and assertion dump renderer for faulted OS threads. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/crash_assertion_dump.h"

static void FrontendPart07_PrintBytes(const u8 *text) {
    while (*text != 0U) {
        Menu_Get_0087((s32)*text);
        text++;
    }
}

static void FrontendPart07_PrintLiteral(const char *text) {
    while (*text != '\0') {
        Menu_Get_0087((s32)(u8)*text);
        text++;
    }
}

static void FrontendPart07_PrintDecimal(s32 value) {
    char digits[16];
    char *cursor = &digits[sizeof(digits) - 1U];
    u32 remaining;

    if (value < 0) {
        Menu_Get_0087('-');
        remaining = 0U - (u32)value;
    } else {
        remaining = (u32)value;
    }

    *cursor = '\0';
    do {
        cursor--;
        *cursor = (char)((remaining % 10U) + (u32)'0');
        remaining /= 10U;
    } while (remaining != 0U);

    SysInit_Update_0009(cursor);
}

static void FrontendPart07_ClearFramebuffer(SwarmPixelBuf *fb_buf,
                                            const SwarmS32Slot *width_slot,
                                            const SwarmS32Slot *height_slot,
                                            const SwarmU16Slot *bg_color_slot) {
    s32 pixel_index = 0;

    while (pixel_index < (width_slot->value * height_slot->value)) {
        fb_buf->pixels[pixel_index] = bg_color_slot->value;
        pixel_index++;
    }
}

void Menu_Update_0093(void *thread_ptr) {
    CrashAssertionDumpThread *thread = thread_ptr;
    CrashAssertionDumpThreadContext *ctx = &thread->context;
    void *fb_slot_raw = gCoreState_0155;
    const CrashAssertionDumpFbPtrSlot *fb_slot = fb_slot_raw;
    void *width_raw = kAnimTable_0016;
    const SwarmS32Slot *width_slot = width_raw;
    void *height_raw = kAnimTable_0017;
    const SwarmS32Slot *height_slot = height_raw;
    void *bg_color_raw = kMenuTable_0039;
    SwarmU16Slot *bg_color_slot = bg_color_raw;
    void *build_info_raw = &gAudioState_0022;
    const CrashAssertionDumpStringView *build_info = build_info_raw;
    void *level_info_raw = &gAudioState_0019;
    const CrashAssertionDumpStringView *level_info = level_info_raw;
    void *player_list_raw = gAnimState_0048;
    const CrashAssertionDumpPlayerListSlot *player_list = player_list_raw;
    void *assert_file_raw = kMenuTable_0002;
    const CrashAssertionDumpStrPtrSlot *assert_file_slot = assert_file_raw;
    void *halt_flag_raw = kMenuTable_0041;
    const volatile SwarmS32Slot *halt_flag = halt_flag_raw;
    u64 start_time;
    f32 elapsed_wait;
    SwarmPixelBuf *framebuffer;
    SwarmPixelBuf *console_fb;
    CrashAssertionDumpPlayerNode *player;
    s32 player_index;
    void *stack_base;
    s32 stack_size;

    start_time = __osSdkHelper_074();
    do {
        u64 elapsed = __osSdkHelper_074() - start_time;
        u64 scaled_cycles = (elapsed << 6) / 3ULL;

        elapsed_wait = (f32)scaled_cycles * FRONTEND_PART07_WAIT_SCALE;
    } while (elapsed_wait < FRONTEND_PART07_WAIT_LIMIT);

    MissionText_Update_0023(1);
    __osSdkHelper_067(fb_slot->framebuffer);

    gMenuState_0092 = (s16)FRONTEND_PART07_COLOR_INIT_FG;
    bg_color_slot->value = FRONTEND_PART07_COLOR_CLEAR_BG;
    framebuffer = fb_slot->framebuffer;
    gMenuState_0091 = (s32)(uintptr_t)framebuffer;

    FrontendPart07_ClearFramebuffer(framebuffer, width_slot, height_slot, bg_color_slot);
    console_fb = (SwarmPixelBuf *)(uintptr_t)(u32)gMenuState_0091;
    FrontendPart07_ClearFramebuffer(console_fb, width_slot, height_slot, bg_color_slot);

    gMenuState_0092 = (s16)FRONTEND_PART07_COLOR_TEXT_FG;

    FrontendPart07_PrintLiteral("TUROK2 BUILD ");
    FrontendPart07_PrintBytes(build_info->chars);
    FrontendPart07_PrintLiteral("\n");
    FrontendPart07_PrintBytes(level_info->chars);
    FrontendPart07_PrintLiteral(" ");

    if (gAudioState_0020 != 0) {
        FrontendPart07_PrintLiteral("WARP ID   ");
        FrontendPart07_PrintDecimal(gActorState_0077);
    } else {
        FrontendPart07_PrintLiteral("NO WARP ID");
    }
    FrontendPart07_PrintLiteral("\n");

    player = player_list->head;
    player_index = 0;
    while (player != NULL) {
        FrontendPart07_PrintLiteral("PLAYER");
        FrontendPart07_PrintDecimal(player_index);
        FrontendPart07_PrintLiteral(" XYZ ");
        FrontendPart07_PrintLiteral(" ");
        FrontendPart07_PrintDecimal((s32)(player->pos_x * FRONTEND_PART07_PLAYER_COORD_SCALE));
        FrontendPart07_PrintLiteral(" ");
        FrontendPart07_PrintDecimal((s32)(player->pos_y * FRONTEND_PART07_PLAYER_COORD_SCALE));
        FrontendPart07_PrintLiteral(" ");
        FrontendPart07_PrintDecimal((s32)(player->pos_z * FRONTEND_PART07_PLAYER_COORD_SCALE));
        FrontendPart07_PrintLiteral("\n");
        player = player->next;
        player_index++;
    }
    FrontendPart07_PrintLiteral("\n");

    if (assert_file_slot->text != NULL) {
        FrontendPart07_PrintLiteral("ASSERTION FAILED!! in thread ");
        FrontendPart07_PrintDecimal(thread->id);
        FrontendPart07_PrintLiteral("\nFile: ");
        FrontendPart07_PrintBytes(assert_file_slot->text);
        FrontendPart07_PrintLiteral("  Line: ");
        FrontendPart07_PrintDecimal(gMenuState_0047);
        FrontendPart07_PrintLiteral("\n");

        if (gMenuState_0048 != 0U) {
            const CrashAssertionDumpStringView *expr_view =
                (const CrashAssertionDumpStringView *)(uintptr_t)gMenuState_0048;

            FrontendPart07_PrintLiteral("(");
            FrontendPart07_PrintBytes(expr_view->chars);
            FrontendPart07_PrintLiteral(") = 0");
        }
        FrontendPart07_PrintLiteral("\n");
    } else {
        FrontendPart07_PrintLiteral("Fault in thread ");
        FrontendPart07_PrintDecimal(thread->id);
        FrontendPart07_PrintLiteral("\n");
        Menu_Update_0088(ctx->reg_cause, "cause", kMenuTable_0040);
    }
    FrontendPart07_PrintLiteral("\n");

    Menu_Update_0089("pc", ctx->reg_pc, "sp", (u32)ctx->reg_sp);
    Menu_Update_0089("ra", (u32)ctx->reg_ra, "badvaddr", ctx->reg_badvaddr);
    Menu_Update_0089("a0", (u32)ctx->reg_a0, "a1", (u32)ctx->reg_a1);
    Menu_Update_0089("a2", (u32)ctx->reg_a2, "a3", (u32)ctx->reg_a3);
    Menu_Update_0089("v0", (u32)ctx->reg_v0, "v1", (u32)ctx->reg_v1);
    Menu_Update_0089("sr", ctx->reg_sr, "fpcsr", ctx->reg_fpcsr);

    stack_base = NULL;
    stack_size = 0;
    switch (thread->id) {
        case FRONTEND_PART07_THREAD_0:
            stack_base = gCoreState_0035;
            stack_size = FRONTEND_PART07_STACK_SIZE_THREAD_0;
            break;
        case FRONTEND_PART07_THREAD_1:
            stack_base = &gCoreState_0036;
            stack_size = FRONTEND_PART07_STACK_SIZE_THREAD_1;
            break;
        case FRONTEND_PART07_THREAD_7:
            stack_base = gCoreState_0037;
            stack_size = FRONTEND_PART07_STACK_SIZE_THREAD_7;
            break;
        case FRONTEND_PART07_THREAD_8:
            stack_base = kMenuTable_0046;
            stack_size = FRONTEND_PART07_STACK_SIZE_THREAD_8;
            break;
        default:
            break;
    }

    if (stack_base != NULL) {
        Menu_Update_0092(stack_base, stack_size, ctx, (s32)((u32)thread->id & 0xFFU));
    }

    osWritebackDCacheAll();
    while (halt_flag->value == 0) {
    }
}
