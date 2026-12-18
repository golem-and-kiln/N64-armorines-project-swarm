/*
 * Multiplayer match timeout, team score label formatting, and pause/options
 * menu callbacks (handicap, control scheme, resume, and submenu transitions).
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mp_match_timeout_pause_ui.h"

static s32 MissionScript_HasActiveMatchFlag(void) {
    const void *match_raw = gWorldState_0099;
    const MissionMatchState *match_state = match_raw;

    if ((match_state->secondary_status_28 != 0) ||
        (match_state->completion_gate_1c != 0) ||
        (match_state->completion_latched_20 != 0)) {
        return 1;
    }
    return 0;
}

void MissionScript_Step_0065(void) {
    gMissionFloat_0739 = 0.0f;
}

s32 MissionScript_Update_0066(void) {
    const void *timing_raw = kCameraTable_0008;
    const MissionFrameTiming *frame_timing = timing_raw;
    f32 elapsed = gMissionFloat_0739 + frame_timing->delta_time;

    gMissionFloat_0739 = elapsed;
    if (MISSION_TIMEOUT_SECONDS <= (f64)elapsed) {
        void *match_raw = gWorldState_0099;
        MissionMatchState *match_state = match_raw;

        match_state->team_mode_24 = 0;
        ActorSlot_Update_0036(gRenderState_0108);
        return 1;
    }
    return 0;
}

s32 MissionScript_Update_0067(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    void *score_buf_raw = &gMissionState_0730;
    MissionScoreTextBuffer *score_buf = score_buf_raw;

    menu_item->label_ptr_14 = &gMissionState_0555;
    sprintf(score_buf->text, "Blue Team Score : %04d", gMissionState_0715);
    return 0;
}

s32 MissionScript_Update_0068(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    void *score_buf_raw = &gMissionState_0731;
    MissionScoreTextBuffer *score_buf = score_buf_raw;

    menu_item->label_ptr_14 = &gMissionState_0556;
    sprintf(score_buf->text, "Gold Team Score : %04d", gMissionState_0716);
    return 0;
}

s32 MissionScript_Stub_0069(void) {
    return 0;
}

s32 MissionScript_Get_0070(void) {
    return MissionScript_HasActiveMatchFlag();
}

s32 MissionScript_Update_0071(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx.
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;

    gMissionState_0717 = 0;
    CoreCmd_Update_0078(menu_ctx->ctrl_20);
    CoreCmd_Update_0051(menu_ctx->ctrl_20, 1);
    menu_ctx->player_1c->pause_flag_7f4 = 0;
    return 1;
}

s32 MissionScript_Get_0072(void) {
    return MissionScript_HasActiveMatchFlag();
}

s32 MissionScript_Update_0073(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx.
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionPlayerProfile *profile = menu_ctx->player_1c->profile_570;

    profile->handicap_34 = (u8)MissionScript_Update_0022(
        menu_ctx_raw,
        (s32)profile->handicap_34,
        1,
        (s32)MISSION_HANDICAP_NONE,
        (s32)MISSION_HANDICAP_MAX,
        0);
    return 0;
}

s32 MissionScript_Update_0074(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    u8 handicap = menu_ctx->player_1c->profile_570->handicap_34;

    if (handicap == MISSION_HANDICAP_NONE) {
        menu_item->label_ptr_14 = kMissionTable_0026;
    } else if (handicap == MISSION_HANDICAP_MAX) {
        menu_item->label_ptr_14 = kMissionTable_0027;
    } else {
        s32 port_index = menu_ctx->ctrl_20->port_index_00;
        void *buf_table_raw = &gMissionState_0732;
        MissionHandicapTextTable *buf_table = buf_table_raw;
        void *slot_table_raw = &gMissionState_0733;
        MissionLabelPtrTable *slot_table = slot_table_raw;
        char *port_text = buf_table->slots[port_index].text;
        void *label_slot = &slot_table->entries[port_index];

        sprintf(port_text, "handicap :   %02d", (s32)handicap);
        menu_item->label_ptr_14 = label_slot;
        Ai_Get_0044(label_slot, (s32)(uintptr_t)port_text);
    }
    return 0;
}

s32 MissionScript_Update_0075(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx.
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionPlayerProfile *profile = menu_ctx->player_1c->profile_570;

    profile->scheme_2d = (s8)MissionScript_Update_0022(
        menu_ctx_raw,
        (s32)profile->scheme_2d,
        1,
        MISSION_CONTROL_SCHEME_MIN,
        MISSION_CONTROL_SCHEME_MAX,
        1);
    return 0;
}

s32 MissionScript_Get_0076(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    const void *label_table_raw = kMissionTable_0616;
    const MissionLabelPtrTable *label_table = label_table_raw;
    s32 port_index = menu_ctx->ctrl_20->port_index_00;

    menu_item->label_ptr_14 = label_table->entries[port_index];
    return 0;
}

s32 MissionScript_Update_0077(s32 menu_stack_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2), ignores $a0, and forwards (menu_stack,
     * menu_ctx, &gMissionState_0557) to MissionScript_Update_0002; game_api.h
     * currently declares a 1-arg signature carrying menu_stack_addr.
     */
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;

    MissionScript_Update_0002(menu_stack, NULL, &gMissionState_0557);
    return 1;
}

s32 MissionScript_Stub_0078(void) {
    return 0;
}

void MissionScript_Stub_0079(void) {
}

void MissionScript_Stub_0080(void) {
}
