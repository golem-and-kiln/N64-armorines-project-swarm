/*
 * Player options menu callbacks (profile toggles, display/HUD settings,
 * profile propagation on menu exit) and multiplayer team scoreboard tallying.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/player_options_menu_ui.h"

static MissionSessionPlayerSlot *MissionScript_ResolvePlayerProfile(
    const MissionMenuContext *menu_ctx) {
    void *fallback_raw = gMissionState_0703;
    MissionSessionPlayerSlot *profile = fallback_raw;
    MissionPlayerActor *player = menu_ctx->player_1c;

    if ((player != NULL) && (player->profile_570 != NULL)) {
        profile = player->profile_570;
    }
    return profile;
}

static MissionSessionPlayerSlot *MissionScript_ResolvePlayerProfileDirect(
    const MissionMenuContext *menu_ctx) {
    void *fallback_raw = gMissionState_0703;
    MissionSessionPlayerSlot *profile = fallback_raw;
    MissionPlayerActor *player = menu_ctx->player_1c;

    if (player != NULL) {
        profile = player->profile_570;
    }
    return profile;
}

static s32 MissionScript_ClampTeamScore(s32 value) {
    if (value > MISSION_TEAM_SCORE_MAX) {
        return MISSION_TEAM_SCORE_MAX;
    }
    if (value < MISSION_TEAM_SCORE_MIN) {
        return MISSION_TEAM_SCORE_MIN;
    }
    return value;
}

static void MissionScript_FormatScoreSlot(void *slot_raw, s32 value) {
    MissionTextPtrSlot *slot = slot_raw;

    sprintf(slot->buf_00, "%d", value);
}

s32 MissionScript_Update_0209(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying menu_ctx_raw.
     */
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);

    profile->toggle_30 = (u8)MissionScript_Update_0022(
        menu_ctx_raw,
        (s32)profile->toggle_30,
        1,
        MISSION_TOGGLE_MIN,
        MISSION_TOGGLE_MAX,
        1);
    return 0;
}

s32 MissionScript_Get_0210(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    const MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);

    switch (profile->toggle_30) {
        case 0U:
            menu_item->label_ptr_14 = kMissionTable_0013;
            break;
        case 1U:
            menu_item->label_ptr_14 = kMissionTable_0012;
            break;
        default:
            break;
    }
    return 0;
}

s32 MissionScript_Update_0211(s32 menu_ctx_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying menu_ctx_addr.
     */
    MissionMenuContext *menu_ctx = (MissionMenuContext *)(uintptr_t)(u32)menu_ctx_addr;

    gCameraState_0063 = (u8)MissionScript_Update_0022(
        menu_ctx,
        (s32)gCameraState_0063,
        1,
        MISSION_TOGGLE_MIN,
        MISSION_TOGGLE_MAX,
        1);
    return 0;
}

s32 MissionScript_Get_0212(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *display_mode_raw = kActorTable_0052;
    const MissionWordSlot *display_mode = display_mode_raw;
    const void *world_gate_raw = gWorldState_0097;
    const MissionWordSlot *world_gate = world_gate_raw;

    if (display_mode->value == MISSION_DISPLAY_MODE_LOCKED) {
        gCameraState_0063 = 1U;
    }

    if (((world_gate->value != MISSION_WORLD_STATE_GATE_12) || (gActorFreezeFlag != 0U)) &&
        (display_mode->value != MISSION_DISPLAY_MODE_LOCKED)) {
        menu_item->flags_08 |= MISSION_MENU_ITEM_ENABLED_FLAG;
    } else {
        menu_item->flags_08 &= ~MISSION_MENU_ITEM_ENABLED_FLAG;
    }

    switch (gCameraState_0063) {
        case 0U:
            menu_item->label_ptr_14 = kMissionTable_0014;
            break;
        case 1U:
            menu_item->label_ptr_14 = kMissionTable_0015;
            break;
        default:
            break;
    }
    return 0;
}

s32 MissionScript_Update_0213(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *opacity_raw = gMissionState_0696;
    const MissionHudOpacityState *opacity_state = opacity_raw;
    const void *fmt_entry_raw = kMissionTable_0017;
    const MissionFormattedLabelEntry *fmt_entry = fmt_entry_raw;
    void *label_buf_raw = &gMissionState_0748;
    MissionOptionTextBuffer *label_buf = label_buf_raw;
    s32 opacity_step = (s32)((u32)opacity_state->hud_opacity_00 >> 4);

    if (opacity_step == 0) {
        menu_item->label_ptr_14 = kMissionTable_0016;
    } else if (opacity_step == MISSION_HUD_OPACITY_MAX_STEP) {
        menu_item->label_ptr_14 = kMissionTable_0017;
    } else {
        menu_item->label_ptr_14 = &gMissionState_0586;
        sprintf(label_buf->text, fmt_entry->format_str_04, opacity_step);
    }
    return 0;
}

s32 MissionScript_Update_0214(s32 menu_ctx_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying menu_ctx_addr.
     */
    MissionMenuContext *menu_ctx = (MissionMenuContext *)(uintptr_t)(u32)menu_ctx_addr;
    void *opacity_raw = gMissionState_0696;
    MissionHudOpacityState *opacity_state = opacity_raw;
    u16 updated_opacity = (u16)MissionScript_Update_0022(
        menu_ctx,
        (s32)opacity_state->hud_opacity_00,
        MISSION_HUD_OPACITY_STEP,
        MISSION_HUD_OPACITY_MIN,
        MISSION_HUD_OPACITY_MAX,
        0);

    opacity_state->hud_opacity_00 = updated_opacity;
    if (updated_opacity < MISSION_HUD_ALPHA_MAX) {
        opacity_state->hud_alpha_02 = (u8)updated_opacity;
    } else {
        opacity_state->hud_alpha_02 = (u8)MISSION_HUD_ALPHA_MAX;
    }
    return 0;
}

s32 MissionScript_Update_0215(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying menu_ctx_raw.
     */
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);

    profile->setting_2b = (u8)MissionScript_Update_0022(
        menu_ctx_raw,
        (s32)profile->setting_2b,
        MISSION_SETTING_STEP,
        MISSION_SETTING_MIN,
        MISSION_SETTING_MAX,
        0);
    return 0;
}

s32 MissionScript_Update_0216(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    const MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);
    const void *fmt_entry_raw = kMissionTable_0018;
    const MissionFormattedLabelEntry *fmt_entry = fmt_entry_raw;
    void *label_buf_raw = &gMissionState_0749;
    MissionOptionTextBuffer *label_buf = label_buf_raw;
    s32 offset_step = ((s32)profile->setting_2b - MISSION_SETTING_MIDPOINT) / MISSION_SETTING_STEP;

    if (offset_step == 0) {
        menu_item->label_ptr_14 = kMissionTable_0018;
    } else {
        menu_item->label_ptr_14 = &gMissionState_0587;
        sprintf(label_buf->text, fmt_entry->format_str_04, offset_step);
    }
    return 0;
}

s32 MissionScript_Update_0217(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying menu_ctx_raw.
     */
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);

    profile->setting_2c = (u8)MissionScript_Update_0022(
        menu_ctx_raw,
        (s32)profile->setting_2c,
        MISSION_SETTING_STEP,
        MISSION_SETTING_MIN,
        MISSION_SETTING_MAX,
        0);
    return 0;
}

s32 MissionScript_Update_0218(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    const MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);
    const void *fmt_entry_raw = kMissionTable_0019;
    const MissionFormattedLabelEntry *fmt_entry = fmt_entry_raw;
    void *label_buf_raw = &gMissionState_0750;
    MissionOptionTextBuffer *label_buf = label_buf_raw;
    s32 offset_step = ((s32)profile->setting_2c - MISSION_SETTING_MIDPOINT) / MISSION_SETTING_STEP;

    if (offset_step == 0) {
        menu_item->label_ptr_14 = kMissionTable_0019;
    } else {
        menu_item->label_ptr_14 = &gMissionState_0588;
        sprintf(label_buf->text, fmt_entry->format_str_04, offset_step);
    }
    return 0;
}

s32 MissionScript_Get_0219(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    const MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfileDirect(menu_ctx);

    if (profile->slot_33 == 1U) {
        menu_item->label_ptr_14 = kMissionTable_0020;
    } else {
        menu_item->label_ptr_14 = kMissionTable_0021;
    }
    return 0;
}

s32 MissionScript_Get_0220(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying menu_ctx_raw.
     */
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfileDirect(menu_ctx);

    if (profile->slot_33 != 1U) {
        profile->slot_33 = 1U;
    } else {
        profile->slot_33 = 0U;
    }
    return 0;
}

s32 MissionScript_Update_0221(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *timing_raw = kCameraTable_0008;
    const MissionFrameTiming *frame_timing = timing_raw;
    f32 remaining = gMissionFloat_0752 - frame_timing->delta_time;
    MissionLabelDescriptor *mode_label;

    gMissionFloat_0752 = remaining;
    if ((f64)remaining <= 0.0) {
        gMissionFloat_0752 = 0.0f;
    }

    if ((u32)AnimPose_Get_0094() != MISSION_BASE_MEM_SIZE_4M) {
        menu_item->flags_08 |= MISSION_MENU_ITEM_ENABLED_FLAG;
    } else {
        menu_item->flags_08 &= ~MISSION_MENU_ITEM_ENABLED_FLAG;
    }

    mode_label = (MissionLabelDescriptor *)(uintptr_t)(u32)MissionText_Get_0026();
    menu_item->label_ptr_14 = mode_label;
    return 0;
}

s32 MissionScript_Update_0222(void) {
    if ((f64)gMissionFloat_0752 == 0.0) {
        MissionText_Get_0024();
        gMissionFloat_0752 = MISSION_DISPLAY_SWITCH_COOLDOWN;
        gMissionState_0708 = kMissionTable_0663[0];
    }
    return 0;
}

s32 MissionScript_Update_0223(s32 menu_item_addr, s32 menu_ctx_addr, s32 menu_stack_addr) {
    const void *world_gate_raw = gWorldState_0097;
    const MissionWordSlot *world_gate = world_gate_raw;

    if (world_gate->value == MISSION_WORLD_STATE_GATE_7) {
        void *session_raw = gWorldState_0093;
        MissionSessionState *session = session_raw;
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < MISSION_MAX_PLAYERS; slot_idx++) {
            MissionScript_Get_0196(&session->mp_slots_82[slot_idx], &session->primary_slot_40);
        }
    }

    /*
     * Note: in MIPS asm, all three arguments ($a0, $a1, $a2) are forwarded to
     * MissionScript_Update_0019, which consumes $a2 (menu_stack_addr);
     * game_api.h declares MissionScript_Update_0019 as a 1-arg function.
     */
    (void)menu_item_addr;
    (void)menu_ctx_addr;
    return MissionScript_Update_0019(menu_stack_addr);
}

void MissionScript_Update_0224(void) {
    const MissionPlayerActor *players =
        (const MissionPlayerActor *)(uintptr_t)(u32)gRenderState_0109;
    const void *kill_matrix_raw = gMissionState_0706;
    const MissionKillMatrix *kill_matrix = kill_matrix_raw;
    const void *match_scores_raw = gWorldState_0099;
    const MissionTeamMatchScores *match_scores = match_scores_raw;
    s32 team0_count = 0;
    s32 team1_count = 0;
    s32 team0_mask = 0;
    s32 team0_kills = 0;
    s32 team1_kills = 0;
    s32 team0_obj;
    s32 team1_obj;
    s32 team0_obj_score = 0;
    s32 team0_kill_score = 0;
    s32 team0_total = 0;
    s32 team1_obj_score = 0;
    s32 team1_kill_score = 0;
    s32 team1_total = 0;
    s32 player_idx;
    s32 attacker_idx;

    for (player_idx = 0; player_idx < MISSION_MAX_PLAYERS; player_idx++) {
        s32 team_id = players[player_idx].team_7f0;

        if (team_id == 0) {
            team0_mask |= 1 << player_idx;
        }
        if (players[player_idx].active_568 != 0) {
            if (team_id == 0) {
                team0_count++;
            } else {
                team1_count++;
            }
        }
    }

    for (attacker_idx = 0; attacker_idx < MISSION_MAX_PLAYERS; attacker_idx++) {
        s32 attacker_is_team0 = (team0_mask >> attacker_idx) & 1;
        s32 victim_idx;

        for (victim_idx = 0; victim_idx < MISSION_MAX_PLAYERS; victim_idx++) {
            u16 kills = kill_matrix->rows[attacker_idx].kills[victim_idx];

            if (kills != 0U) {
                s32 victim_is_team0 = (team0_mask >> victim_idx) & 1;

                if (attacker_is_team0 != 0) {
                    if (victim_is_team0 == 0) {
                        team0_kills += (s32)kills;
                    } else {
                        team0_kills -= (s32)kills;
                    }
                } else {
                    if (victim_is_team0 == 0) {
                        team1_kills -= (s32)kills;
                    } else {
                        team1_kills += (s32)kills;
                    }
                }
            }
        }
    }

    team0_obj = MissionScript_ClampTeamScore(match_scores->team0_obj_2c);
    team1_obj = MissionScript_ClampTeamScore(match_scores->team1_obj_30);
    team0_kills = MissionScript_ClampTeamScore(team0_kills);
    team1_kills = MissionScript_ClampTeamScore(team1_kills);

    if (team0_count != 0) {
        team0_obj_score = (team0_obj * MISSION_TEAM_OBJ_WEIGHT) / team0_count;
        team0_kill_score = (team0_kills / team0_count) + (team0_kills % team0_count);
        team0_total = team0_obj_score + team0_kill_score;
        team0_obj_score = MissionScript_ClampTeamScore(team0_obj_score);
        team0_kill_score = MissionScript_ClampTeamScore(team0_kill_score);
        team0_total = MissionScript_ClampTeamScore(team0_total);
    }

    if (team1_count != 0) {
        team1_obj_score = (team1_obj * MISSION_TEAM_OBJ_WEIGHT) / team1_count;
        team1_kill_score = (team1_kills / team1_count) + (team1_kills % team1_count);
        team1_total = team1_obj_score + team1_kill_score;
        team1_obj_score = MissionScript_ClampTeamScore(team1_obj_score);
        team1_kill_score = MissionScript_ClampTeamScore(team1_kill_score);
        team1_total = MissionScript_ClampTeamScore(team1_total);
    }

    MissionScript_FormatScoreSlot(kMissionTable_0642, team0_count);
    MissionScript_FormatScoreSlot(kMissionTable_0644, team0_obj);
    MissionScript_FormatScoreSlot(kMissionTable_0646, team0_kills);
    MissionScript_FormatScoreSlot(kMissionTable_0648, team0_obj_score);
    MissionScript_FormatScoreSlot(kMissionTable_0650, team0_kill_score);
    MissionScript_FormatScoreSlot(kMissionTable_0652, team0_total);
    MissionScript_FormatScoreSlot(kMissionTable_0641, team1_count);
    MissionScript_FormatScoreSlot(kMissionTable_0643, team1_obj);
    MissionScript_FormatScoreSlot(kMissionTable_0645, team1_kills);
    MissionScript_FormatScoreSlot(kMissionTable_0647, team1_obj_score);
    MissionScript_FormatScoreSlot(kMissionTable_0649, team1_kill_score);
    MissionScript_FormatScoreSlot(kMissionTable_0651, team1_total);
}
