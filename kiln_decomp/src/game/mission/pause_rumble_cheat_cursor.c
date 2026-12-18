/*
 * Pause/submenu audio transitions, rumble state hooks, countdown timer
 * callbacks, and cheat-code text-entry cursor drawing, navigation, and insertion.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/pause_rumble_cheat_cursor.h"

s32 MissionScript_Update_0145(s32 menu_stack_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2), ignores $a0, and forwards (menu_stack,
     * menu_ctx, &gMissionState_0578) to MissionScript_Update_0002; game_api.h
     * declares a 1-arg signature carrying menu_stack_addr.
     */
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;

    MissionScript_Update_0002(menu_stack, NULL, &gMissionState_0578);
    return 1;
}

void MissionScript_Update_0146(s32 menu_item_addr, s32 menu_ctx_addr, s32 menu_stack_addr) {
    const void *saved_mode_raw = kMissionTable_0630;
    const MissionWordSlot *saved_mode = saved_mode_raw;
    const void *pause_active_raw = kMissionTable_0631;
    const MissionWordSlot *pause_active = pause_active_raw;

    Hud_Update_0122(MISSION_AUDIO_FILTER_RESET);
    Hud_Update_0125(0);
    if (pause_active->value != 0) {
        Hud_Update_0130();
    }
    Hud_Update_0127(saved_mode->value);
    CoreCmd_Get_0083();

    /*
     * Note: in MIPS asm, all three arguments ($a0, $a1, $a2) are forwarded to
     * MissionScript_Update_0019, which consumes $a2 (menu_stack_addr);
     * game_api.h declares MissionScript_Update_0019 as a 1-arg function.
     */
    (void)menu_item_addr;
    (void)menu_ctx_addr;
    MissionScript_Update_0019(menu_stack_addr);
}

s32 MissionScript_Update_0147(s32 menu_ctx_addr, s32 menu_stack_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2) and ignores $a0; game_api.h declares a
     * 2-arg signature carrying (menu_ctx_addr, menu_stack_addr).
     */
    MissionMenuContext *menu_ctx = (MissionMenuContext *)(uintptr_t)(u32)menu_ctx_addr;
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    void *saved_mode_raw = kMissionTable_0630;
    MissionWordSlot *saved_mode = saved_mode_raw;
    void *pause_active_raw = kMissionTable_0631;
    MissionWordSlot *pause_active = pause_active_raw;
    const void *override_mode_raw = kMissionTable_0632;
    const MissionWordSlot *override_mode = override_mode_raw;

    Hud_Update_0122(MISSION_AUDIO_FILTER_PAUSE);
    Hud_Update_0132();
    saved_mode->value = Hud_Get_0126();
    Hud_Update_0127(override_mode->value);
    Hud_Update_0131();
    Hud_Update_0125(1);
    pause_active->value = 1;
    CoreCmd_Step_0082();
    MissionScript_Update_0002(menu_stack, menu_ctx, &gMissionState_0582);
    return 1;
}

void MissionScript_Update_0148(s32 text_ctx_addr) {
    MissionTextContext *text_ctx = (MissionTextContext *)(uintptr_t)(u32)text_ctx_addr;

    CoreCmd_Update_0080();
    MissionText_Get_0042(text_ctx, 1);
    Hud_Update_0146(SwarmAudio_GetStateBuffer());
}

void MissionScript_Update_0149(void) {
    CoreCmd_Update_0081();
}

void MissionScript_Update_0150(void) {
    /*
     * Note: in MIPS asm, this thunk forwards incoming ($a0, $a1) directly to
     * SwarmAi_Update_0120; game_api.h currently declares a (void) signature.
     */
    SwarmAi_Update_0120(NULL, 0);
}

s32 MissionScript_Update_0151(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying menu_ctx_raw.
     */
    const MissionMenuContext *menu_ctx = menu_ctx_raw;

    LevelLoad_Update_0065(menu_ctx->player_1c);
    return 1;
}

s32 MissionScript_Update_0152(void) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1). When gCoreState_0118 >= 3, it sets menu_ctx->player_1c->slot_568
     * to 5; game_api.h currently declares a (void) signature.
     */
    if (gCoreState_0118 < MISSION_MP_PLAYER_THRESHOLD) {
        MissionScript_Dispatch_0246(NULL);
    } else {
        MissionMenuContext *menu_ctx = NULL;

        if (menu_ctx != NULL && menu_ctx->player_1c != NULL) {
            menu_ctx->player_1c->slot_568 = MISSION_PLAYER_MODE_5;
        }
    }
    return 1;
}

void MissionScript_Calc_0153(void *screen_node_raw) {
    MissionScreenNode *screen_node = screen_node_raw;
    MissionScreenFlagTarget *flag_target = screen_node->target_0c;

    gMissionFloat_0710 = MISSION_DEMO_TIMEOUT_SECONDS;
    flag_target->flags_30 &= ~MISSION_SCREEN_FLAG_BIT26;
}

s32 MissionScript_Update_0154(void) {
    if ((f64)gMissionFloat_0710 <= 0.0) {
        CameraScript_Update_0032(gWorldState_0081);
        return 1;
    }
    return 0;
}

s32 MissionScript_Calc_0155(void) {
    void *countdown_raw = gWorldState_0099;
    MissionCountdownState *countdown = countdown_raw;
    const void *timing_raw = kCameraTable_0008;
    const MissionFrameTiming *frame_timing = timing_raw;
    f32 remaining = countdown->countdown_timer_10 - frame_timing->delta_time;

    countdown->countdown_timer_10 = remaining;
    if ((f64)remaining < 0.0) {
        countdown->countdown_timer_10 = 0.0f;
    }
    return 0;
}

s32 MissionScript_Get_0156(void) {
    gMissionState_0743 = MISSION_CHEAT_MATCH_NONE;
    return MISSION_CHEAT_MATCH_NONE;
}

void MissionScript_Update_0157(
    s32 menu_item_addr,
    void *layout_raw,
    s32 draw_flags,
    void *style_raw) {
    MissionMenuItem *menu_item = (MissionMenuItem *)(uintptr_t)(u32)menu_item_addr;
    const MissionMenuLayout *layout = layout_raw;
    const MissionMenuRenderStyle *style = style_raw;
    const void *input_raw = kMissionTable_0633;
    const MissionCheatInputState *input = input_raw;

    if ((f64)input->cursor_blink_time <= MISSION_CURSOR_VISIBLE_LIMIT) {
        const void *width_raw = kAnimTable_0016;
        const MissionWordSlot *screen_width = width_raw;
        void *render_cache_raw = kAiTable_0019;
        MissionWordSlot *render_cache = render_cache_raw;
        MissionFontDesc *font_desc =
            (MissionFontDesc *)(uintptr_t)(u32)MissionScript_Get_0038(menu_item_addr);
        s32 glyph_width = MissionScript_Get_0007(font_desc);
        f32 char_width = (f32)((glyph_width * screen_width->value) / MISSION_CURSOR_BASE_WIDTH);
        s32 cursor_x = (s32)((f32)layout->x_pos_14 + ((f32)input->cursor_pos * char_width));
        f32 cursor_alpha_f =
            style->master_alpha_30 * (style->fade_alpha_34 * MISSION_CURSOR_ALPHA_SCALE);
        u8 cursor_alpha = (u8)(u32)cursor_alpha_f;

        render_cache->value = -1;
        Ai_Update_0027();
        AudioMix_Get_0037(
            cursor_x,
            layout->y_pos_20,
            (s32)((f32)cursor_x + char_width),
            layout->y_pos_20 + MISSION_CURSOR_HEIGHT,
            0,
            0,
            MISSION_CURSOR_COLOR_MAX,
            MISSION_CURSOR_COLOR_MAX,
            MISSION_CURSOR_COLOR_MAX,
            cursor_alpha);
    }

    MissionScript_Update_0011(menu_item, layout_raw, draw_flags, style_raw);
}

s32 MissionScript_Update_0158(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying menu_ctx_raw.
     */
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    void *input_raw = kMissionTable_0633;
    MissionCheatInputState *input = input_raw;
    const void *timing_raw = kCameraTable_0008;
    const MissionFrameTiming *frame_timing = timing_raw;
    f64 blink_time;

    input->cursor_blink_time += frame_timing->delta_time;
    blink_time = (f64)input->cursor_blink_time;
    if (blink_time >= MISSION_CURSOR_BLINK_PERIOD) {
        input->cursor_blink_time = (f32)(blink_time - MISSION_CURSOR_BLINK_PERIOD);
    }

    if (menu_ctx->state_00 == MISSION_MENU_CTX_STATE_EDIT) {
        if ((CoreCmd_Update_0056(menu_ctx->ctrl_20) != 0) && (input->cursor_pos > 0)) {
            input->cursor_pos -= 1;
            input->cursor_blink_time = 0.0f;
        } else if ((CoreCmd_Update_0057(menu_ctx->ctrl_20) != 0) &&
                   (input->cursor_pos < input->length)) {
            input->cursor_pos += 1;
            input->cursor_blink_time = 0.0f;
        }
    }
    return 0;
}

s32 MissionScript_Stub_0159(void) {
    return 0;
}

s32 MissionScript_Get_0160(void *menu_item_raw) {
    const MissionMenuItem *menu_item = menu_item_raw;
    void *input_raw = kMissionTable_0633;
    MissionCheatInputState *input = input_raw;
    s32 shift_idx;

    gMissionState_0743 = MISSION_CHEAT_MATCH_NONE;
    input->cursor_blink_time = 0.0f;
    if (input->length == MISSION_CHEAT_MAX_LENGTH) {
        return 0;
    }

    for (shift_idx = MISSION_CHEAT_MAX_LENGTH; shift_idx > input->cursor_pos; shift_idx--) {
        kMissionTable_0635[shift_idx] = kMissionTable_0635[shift_idx - 1];
    }

    kMissionTable_0635[input->cursor_pos] = menu_item->label_ptr_14->text_ptr[0];
    input->cursor_pos += 1;
    input->length += 1;
    kMissionTable_0635[input->length] = 0U;
    return 0;
}
