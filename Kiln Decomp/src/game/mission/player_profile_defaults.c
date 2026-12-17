/*
 * Session defaults and player profile initialization, profile control-setting
 * copy/lookup, difficulty mode toggle, and player options menu callbacks.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/player_profile_defaults.h"

static MissionSessionPlayerSlot *MissionScript_ResolvePlayerProfile(const MissionMenuContext *menu_ctx) {
    void *fallback_raw = gMissionState_0703;
    MissionSessionPlayerSlot *profile = fallback_raw;
    MissionPlayerActor *player = menu_ctx->player_1c;

    if ((player != NULL) && (player->profile_570 != NULL)) {
        profile = player->profile_570;
    }
    return profile;
}

static void MissionScript_ToggleSessionMode(void) {
    void *mode_raw = gWorldState_0094;
    MissionWordSlot *mode_slot = mode_raw;

    if (mode_slot->value == MISSION_SESSION_MODE_NORMAL) {
        mode_slot->value = MISSION_SESSION_MODE_HARD;
    } else if (mode_slot->value == MISSION_SESSION_MODE_HARD) {
        mode_slot->value = MISSION_SESSION_MODE_NORMAL;
    }
}

void MissionScript_Update_0193(void *session_raw) {
    MissionSessionState *session = session_raw;
    s32 flag_idx;
    s32 player_idx;

    session->music_volume_14 = (u8)MISSION_DEFAULT_VOLUME;
    session->sfx_volume_15 = (u8)MISSION_DEFAULT_VOLUME;
    session->hud_opacity_10 = (u16)MISSION_DEFAULT_HUD_OPACITY;
    session->mode_word_08 = MISSION_SESSION_MODE_NORMAL;
    session->stereo_enabled_13 = 1U;
    session->slot_0c = 0U;
    session->slot_17 = 1U;
    session->slot_18 = 0U;
    session->active_cheats_00 = 0U;
    session->unlocked_cheats_04 = 0U;
    session->slot_1b = 0U;
    session->slot_18a = 0U;
    session->slot_20 = 10U;
    session->slot_21 = 0U;
    session->slot_22 = 0U;
    session->world_mode_23 = 0U;
    session->flags_24 = 0U;
    session->slots_25[0] = 0U;
    session->slots_25[1] = 0U;
    session->slots_25[2] = 0U;
    session->slots_25[3] = 0U;
    session->slot_29 = 1U;
    session->slot_2a = 10U;
    session->slots_2b[0] = 0U;
    session->slots_2b[1] = 0U;
    session->slots_2b[2] = 0U;
    session->slot_2e = 1U;
    session->hud_alpha_12 = (u8)session->hud_opacity_10;
    session->scale_1c = MISSION_DEFAULT_SCALE;

    for (flag_idx = (s32)MISSION_SESSION_FLAGS30_COUNT - 1; flag_idx >= 0; flag_idx--) {
        session->flags_30[flag_idx] = 1U;
    }

    session->slot_3c = 0U;
    session->slot_3d = 3U;
    session->slot_3e = 0U;
    session->slot_3f = 3U;

    for (player_idx = 0; player_idx < (s32)MISSION_PLAYER_PORT_COUNT; player_idx++) {
        MissionScript_Update_0194(&session->mp_slots_82[player_idx], (s8)player_idx);
    }

    MissionScript_Update_0194(&session->primary_slot_40, 0);
    session->primary_slot_40.active_2a = 1U;
    session->multiplayer_mode_19 = 0U;
    session->player_count_1a = 1U;
    session->slot_18b = 0U;
}

void MissionScript_Update_0194(void *slot_raw, s8 profile_id) {
    MissionSessionPlayerSlot *slot = slot_raw;

    slot->setting_2b = (u8)MISSION_DEFAULT_SETTING_MIDPOINT;
    slot->setting_2c = (u8)MISSION_DEFAULT_SETTING_MIDPOINT;
    slot->active_2a = 0U;
    slot->toggle_2e = 0U;
    slot->scheme_2d = 0;
    slot->toggle_2f = 0U;
    slot->toggle_30 = 1U;
    slot->profile_id_31 = profile_id;
    slot->slot_32 = 0U;
    slot->slot_33 = 1U;
    slot->handicap_34 = 0U;
    MissionScript_Get_0195(slot);
}

void MissionScript_Get_0195(void *slot_raw) {
    MissionSessionPlayerSlot *slot = slot_raw;
    const void *name_table_raw = kMissionTable_0152;
    const MissionDefaultNameTable *name_table = name_table_raw;
    const u8 *src_name;
    s32 byte_idx;

    switch (slot->profile_id_31) {
        case 1:
            src_name = name_table->default_names_04[1];
            break;
        case 2:
            src_name = name_table->default_names_04[2];
            break;
        case 3:
            src_name = name_table->default_names_04[3];
            break;
        default:
            src_name = name_table->default_names_04[0];
            break;
    }

    for (byte_idx = 0; byte_idx < MISSION_DEFAULT_NAME_LEN; byte_idx++) {
        slot->name_35[byte_idx] = src_name[byte_idx];
    }
}

void MissionScript_Get_0196(void *dst_slot_raw, void *src_slot_raw) {
    MissionSessionPlayerSlot *dst_slot = dst_slot_raw;
    const MissionSessionPlayerSlot *src_slot = src_slot_raw;

    dst_slot->scheme_2d = src_slot->scheme_2d;
    dst_slot->setting_2b = src_slot->setting_2b;
    dst_slot->setting_2c = src_slot->setting_2c;
    dst_slot->toggle_2f = src_slot->toggle_2f;
    dst_slot->toggle_30 = src_slot->toggle_30;
}

s32 MissionScript_Update_0197(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    const void *prefix_raw = kMissionTable_0027;
    const MissionOptionPrefixTable *prefix_table = prefix_raw;
    const void *state_on_raw = kMissionTable_0139;
    const MissionStringSlot *state_on = state_on_raw;
    const void *state_off_raw = kMissionTable_0140;
    const MissionStringSlot *state_off = state_off_raw;
    void *label_buf_raw = &gMissionState_0751;
    MissionOptionTextBuffer *label_buf = label_buf_raw;
    const char *state_label;

    menu_item->flags_08 |= MISSION_MENU_ITEM_ENABLED_FLAG;
    if ((menu_ctx->active_screen_14 != &gMissionState_0590) &&
        (gWorldState_0096 != (u8)MISSION_WORLD_MODE_UNLOCKED)) {
        menu_item->flags_08 &= ~MISSION_MENU_ITEM_ENABLED_FLAG;
    }

    if ((gMissionState_0702 & MISSION_OPTION_FLAG_BIT1) != 0U) {
        state_label = state_on->text_00;
    } else {
        state_label = state_off->text_00;
    }

    sprintf(label_buf->text, "%s : %s", prefix_table->option_label_28, state_label);
    menu_item->label_ptr_14 = &gMissionState_0589;
    return 0;
}

s32 MissionScript_Update_0198(s32 menu_ctx_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_addr.
     */
    MissionMenuContext *menu_ctx = (MissionMenuContext *)(uintptr_t)(u32)menu_ctx_addr;
    void *session_raw = gWorldState_0093;
    MissionSessionState *session = session_raw;
    s32 current_flag = (s32)(session->flags_24 & MISSION_OPTION_FLAG_BIT1);

    if (MissionScript_Update_0022(
            menu_ctx,
            current_flag,
            1,
            MISSION_OPTION_TOGGLE_MIN,
            MISSION_OPTION_TOGGLE_MAX,
            1) != 0) {
        session->flags_24 |= (u8)MISSION_OPTION_FLAG_BIT1;
    } else {
        session->flags_24 &= (u8)~MISSION_OPTION_FLAG_BIT1;
    }
    return 0;
}

void MissionScript_Step_0199(void) {
    gMissionFloat_0752 = 0.0f;
}

s32 MissionScript_Get_0200(s32 menu_ctx_addr) {
    const MissionMenuContext *menu_ctx =
        (const MissionMenuContext *)(uintptr_t)(u32)menu_ctx_addr;
    MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);

    return (s32)(uintptr_t)profile;
}

s32 MissionScript_Update_0201(void) {
    if (CoreCmd_Update_0056(gActorState_0073) != 0) {
        MissionScript_ToggleSessionMode();
    }
    if ((CoreCmd_Update_0057(gActorState_0073) != 0) ||
        (CoreCmd_Update_0055(gActorState_0073) != 0)) {
        MissionScript_ToggleSessionMode();
    }
    return 0;
}

s32 MissionScript_Get_0202(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *world_gate_raw = gWorldState_0097;
    const MissionWordSlot *world_gate = world_gate_raw;
    const void *mode_raw = gWorldState_0094;
    const MissionWordSlot *mode_slot = mode_raw;

    if (world_gate->value == MISSION_WORLD_STATE_GATE_7) {
        menu_item->flags_08 |= MISSION_MENU_ITEM_ENABLED_FLAG;
    } else {
        menu_item->flags_08 &= ~MISSION_MENU_ITEM_ENABLED_FLAG;
    }

    switch (mode_slot->value) {
        case MISSION_SESSION_MODE_NORMAL:
            menu_item->label_ptr_14 = kMissionTable_0001;
            break;
        case MISSION_SESSION_MODE_HARD:
            menu_item->label_ptr_14 = kMissionTable_0002;
            break;
        default:
            break;
    }
    return 0;
}

s32 MissionScript_Update_0203(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_raw.
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);

    profile->scheme_2d = (s8)MissionScript_Update_0022(
        menu_ctx_raw,
        (s32)profile->scheme_2d,
        1,
        MISSION_CONTROL_SCHEME_MIN,
        MISSION_CONTROL_SCHEME_MAX,
        1);
    return 0;
}

s32 MissionScript_Get_0204(s32 menu_item_addr, s32 menu_ctx_addr) {
    MissionMenuItem *menu_item = (MissionMenuItem *)(uintptr_t)(u32)menu_item_addr;
    const MissionMenuContext *menu_ctx =
        (const MissionMenuContext *)(uintptr_t)(u32)menu_ctx_addr;
    const MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);

    switch (profile->scheme_2d) {
        case 0:
            menu_item->label_ptr_14 = kMissionTable_0003;
            break;
        case 1:
            menu_item->label_ptr_14 = kMissionTable_0004;
            break;
        case 2:
            menu_item->label_ptr_14 = kMissionTable_0005;
            break;
        case 3:
            menu_item->label_ptr_14 = kMissionTable_0006;
            break;
        case 4:
            menu_item->label_ptr_14 = kMissionTable_0007;
            break;
        default:
            break;
    }
    return 0;
}

s32 MissionScript_Update_0205(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_raw.
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);

    profile->toggle_2e = (u8)MissionScript_Update_0022(
        menu_ctx_raw,
        (s32)profile->toggle_2e,
        1,
        MISSION_OPTION_TOGGLE_MIN,
        MISSION_OPTION_TOGGLE_MAX,
        1);
    return 0;
}

s32 MissionScript_Get_0206(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    const MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);

    if (profile->toggle_2e == 0U) {
        menu_item->label_ptr_14 = kMissionTable_0009;
    } else if (profile->toggle_2e == 1U) {
        menu_item->label_ptr_14 = kMissionTable_0008;
    }
    return 0;
}

s32 MissionScript_Update_0207(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx_raw.
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);

    profile->toggle_2f = (u8)MissionScript_Update_0022(
        menu_ctx_raw,
        (s32)profile->toggle_2f,
        1,
        MISSION_OPTION_TOGGLE_MIN,
        MISSION_OPTION_TOGGLE_MAX,
        1);
    return 0;
}

s32 MissionScript_Get_0208(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    const MissionSessionPlayerSlot *profile = MissionScript_ResolvePlayerProfile(menu_ctx);

    switch (profile->toggle_2f) {
        case 0U:
            menu_item->label_ptr_14 = kMissionTable_0011;
            break;
        case 1U:
            menu_item->label_ptr_14 = kMissionTable_0010;
            break;
        default:
            break;
    }
    return 0;
}
