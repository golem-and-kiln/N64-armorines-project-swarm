/*
 * Multiplayer post-match ranking sort, kill-matrix text formatting, summary
 * timeout trigger, and per-player/pair visibility and rank-label callbacks.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mp_post_match_ranking.h"

static s32 MissionScript_ClampKillDisplay(s32 value) {
    if (value > MISSION_KILL_COUNT_MAX) {
        return MISSION_KILL_COUNT_MAX;
    }
    if (value < MISSION_KILL_COUNT_MIN) {
        return MISSION_KILL_COUNT_MIN;
    }
    return value;
}

static const MissionPlayerActor *MissionScript_GetPlayerArray(void) {
    return (const MissionPlayerActor *)(uintptr_t)(u32)gRenderState_0109;
}

static void MissionScript_SetMenuItemVisible(void *menu_item_raw, s32 visible) {
    MissionMenuItem *menu_item = menu_item_raw;

    if (visible != 0) {
        menu_item->flags_08 |= MISSION_MENU_ITEM_VISIBLE_FLAG;
    } else {
        menu_item->flags_08 &= ~MISSION_MENU_ITEM_VISIBLE_FLAG;
    }
}

static void MissionScript_AssignRankLabel(void *menu_item_raw, s32 player_idx) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *rank_table_raw = kMissionTable_0653;
    const MissionScoreRankTable *rank_table = rank_table_raw;

    menu_item->label_id_14 = rank_table->label_ids[player_idx];
}

s32 MissionScript_Update_0225(void) {
    /*
     * Note: MIPS asm does not set an explicit return value (leaving $v0 == 0
     * from the final loop condition); game_api.h declares an s32 return type.
     */
    void *rank_order_raw = gMissionState_0753;
    MissionPlayerRankOrder *rank_order = rank_order_raw;
    const void *player_mgr_raw = gRenderState_0108;
    const MissionPlayerManager *player_mgr = player_mgr_raw;
    void *rank_table_raw = kMissionTable_0653;
    MissionScoreRankTable *rank_table = rank_table_raw;
    s32 player_idx;
    s32 pass;

    for (player_idx = MISSION_MAX_PLAYERS - 1; player_idx >= 0; player_idx--) {
        rank_order->player_indices[player_idx] = player_idx;
    }

    for (pass = 0; pass < MISSION_MAX_PLAYERS - 1; pass++) {
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < MISSION_MAX_PLAYERS - 1; slot_idx++) {
            s32 left_player = rank_order->player_indices[slot_idx];
            s32 right_player = rank_order->player_indices[slot_idx + 1];
            const MissionPlayerActor *players = player_mgr->players;
            u16 left_score = players[left_player].profile_570->score_08;
            u16 right_score = players[right_player].profile_570->score_08;

            if (left_score < right_score) {
                rank_order->player_indices[slot_idx] = right_player;
                rank_order->player_indices[slot_idx + 1] = left_player;
            }
        }
    }

    for (player_idx = 0; player_idx < MISSION_MAX_PLAYERS; player_idx++) {
        const MissionPlayerActor *players = player_mgr->players;
        u16 score = players[player_idx].profile_570->score_08;

        sprintf(rank_table->score_text[player_idx], "%d", (s32)score);
    }

    return 0;
}

void MissionScript_Update_0226(void) {
    const void *kill_matrix_raw = gMissionState_0706;
    const MissionKillMatrix *kill_matrix = kill_matrix_raw;
    void *text_table_raw = kMissionTable_0640;
    MissionKillTextTable *text_table = text_table_raw;
    s32 attacker_idx;

    for (attacker_idx = 0; attacker_idx < MISSION_MAX_PLAYERS; attacker_idx++) {
        s32 net_total = 0;
        s32 victim_idx;

        for (victim_idx = 0; victim_idx < MISSION_MAX_PLAYERS; victim_idx++) {
            s32 kill_count = (s32)kill_matrix->rows[attacker_idx].kills[victim_idx];

            kill_count = MissionScript_ClampKillDisplay(kill_count);
            sprintf(text_table->rows[attacker_idx].cell_text[victim_idx], "%d", kill_count);
            if (attacker_idx == victim_idx) {
                net_total -= kill_count;
            } else {
                net_total += kill_count;
            }
        }

        net_total = MissionScript_ClampKillDisplay(net_total);
        sprintf(text_table->rows[attacker_idx].total_text, "%d", net_total);
    }
}

s32 MissionScript_Get_0227(void *menu_item_raw) {
    const MissionPlayerActor *players = MissionScript_GetPlayerArray();

    MissionScript_SetMenuItemVisible(menu_item_raw, players[0].active_568 != 0);
    return 0;
}

s32 MissionScript_Get_0228(void *menu_item_raw) {
    const MissionPlayerActor *players = MissionScript_GetPlayerArray();

    MissionScript_SetMenuItemVisible(menu_item_raw,
                                     (players[0].active_568 != 0) &&
                                     (players[1].active_568 != 0));
    return 0;
}

s32 MissionScript_Get_0229(void *menu_item_raw) {
    const MissionPlayerActor *players = MissionScript_GetPlayerArray();

    MissionScript_SetMenuItemVisible(menu_item_raw,
                                     (players[0].active_568 != 0) &&
                                     (players[2].active_568 != 0));
    return 0;
}

s32 MissionScript_Get_0230(void *menu_item_raw) {
    const MissionPlayerActor *players = MissionScript_GetPlayerArray();

    MissionScript_SetMenuItemVisible(menu_item_raw,
                                     (players[0].active_568 != 0) &&
                                     (players[3].active_568 != 0));
    return 0;
}

s32 MissionScript_Get_0231(void *menu_item_raw) {
    const MissionPlayerActor *players = MissionScript_GetPlayerArray();

    MissionScript_SetMenuItemVisible(menu_item_raw, players[1].active_568 != 0);
    return 0;
}

s32 MissionScript_Get_0232(void *menu_item_raw) {
    const MissionPlayerActor *players = MissionScript_GetPlayerArray();

    MissionScript_SetMenuItemVisible(menu_item_raw,
                                     (players[1].active_568 != 0) &&
                                     (players[2].active_568 != 0));
    return 0;
}

s32 MissionScript_Get_0233(void *menu_item_raw) {
    const MissionPlayerActor *players = MissionScript_GetPlayerArray();

    MissionScript_SetMenuItemVisible(menu_item_raw,
                                     (players[1].active_568 != 0) &&
                                     (players[3].active_568 != 0));
    return 0;
}

s32 MissionScript_Get_0234(void *menu_item_raw) {
    const MissionPlayerActor *players = MissionScript_GetPlayerArray();

    MissionScript_SetMenuItemVisible(menu_item_raw, players[2].active_568 != 0);
    return 0;
}

s32 MissionScript_Get_0235(void *menu_item_raw) {
    const MissionPlayerActor *players = MissionScript_GetPlayerArray();

    MissionScript_SetMenuItemVisible(menu_item_raw,
                                     (players[2].active_568 != 0) &&
                                     (players[3].active_568 != 0));
    return 0;
}

s32 MissionScript_Get_0236(void *menu_item_raw) {
    const MissionPlayerActor *players = MissionScript_GetPlayerArray();

    MissionScript_SetMenuItemVisible(menu_item_raw, players[3].active_568 != 0);
    return 0;
}

s32 MissionScript_Update_0237(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx.
     */
    const MissionSummaryContext *summary_ctx = menu_ctx_raw;

    if (MISSION_SUMMARY_TIMEOUT_SEC < summary_ctx->elapsed_time_2c) {
        CameraScript_Update_0032(gWorldState_0081);
        return 1;
    }
    return 0;
}

s32 MissionScript_Get_0238(void *menu_item_raw) {
    const void *rank_order_raw = gMissionState_0753;
    const MissionPlayerRankOrder *rank_order = rank_order_raw;

    MissionScript_AssignRankLabel(menu_item_raw, rank_order->player_indices[0]);
    return 0;
}

s32 MissionScript_Get_0239(void *menu_item_raw) {
    MissionScript_AssignRankLabel(menu_item_raw, gMissionState_0754);
    return 0;
}

s32 MissionScript_Get_0240(void *menu_item_raw) {
    MissionScript_AssignRankLabel(menu_item_raw, gMissionState_0755);
    return 0;
}
