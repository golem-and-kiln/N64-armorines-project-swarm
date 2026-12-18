/*
 * Sound options menu callbacks (music volume, SFX volume, stereo toggle),
 * option label selectors, deferred menu confirmation, and submenu transitions.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/sound_options_menu_ui.h"

s32 MissionScript_Get_0129(void *target_raw) {
    MissionActorStateLink *target = target_raw;

    target->actor_state_20 = gActorState_0073;
    return (s32)(uintptr_t)gActorState_0073;
}

s32 MissionScript_Update_0130(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    s32 music_level = (s32)(gMissionState_0698 / MISSION_VOLUME_STEP);
    s32 next_level;

    (void)menu_item_raw;
    next_level = MissionScript_Update_0022(
        menu_ctx,
        music_level,
        1,
        MISSION_VOLUME_LEVEL_MIN,
        MISSION_VOLUME_LEVEL_MAX,
        0);

    gMissionState_0698 = (u8)(next_level * (s32)MISSION_VOLUME_STEP);
    return 0;
}

s32 MissionScript_Update_0131(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    void *text_buf_raw = &gMissionState_0740;
    MissionOptionTextBuffer *text_buf = text_buf_raw;
    const void *label_table_raw = kMissionTable_0158;
    const MissionSoundLabelTable *label_table = label_table_raw;
    s32 music_level = (s32)(gMissionState_0698 / MISSION_VOLUME_STEP);

    sprintf(text_buf->text, "%-18.18s : %2d", label_table->music_volume_08, music_level);
    menu_item->label_ptr_14 = &gMissionState_0579;
    return 0;
}

s32 MissionScript_Update_0132(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    s32 sfx_level = (s32)(gMenuState_0075[0] / MISSION_VOLUME_STEP);
    s32 next_level;

    (void)menu_item_raw;
    next_level = MissionScript_Update_0022(
        menu_ctx,
        sfx_level,
        1,
        MISSION_VOLUME_LEVEL_MIN,
        MISSION_VOLUME_LEVEL_MAX,
        0);

    gMenuState_0075[0] = (u8)(next_level * (s32)MISSION_VOLUME_STEP);
    return 0;
}

s32 MissionScript_Update_0133(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    void *text_buf_raw = &gMissionState_0741;
    MissionOptionTextBuffer *text_buf = text_buf_raw;
    const void *label_table_raw = kMissionTable_0158;
    const MissionSoundLabelTable *label_table = label_table_raw;
    s32 sfx_level = (s32)(gMenuState_0075[0] / MISSION_VOLUME_STEP);

    sprintf(text_buf->text, "%-18.18s : %2d", label_table->sfx_volume_0c, sfx_level);
    menu_item->label_ptr_14 = &gMissionState_0580;
    return 0;
}

s32 MissionScript_Update_0134(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    void *options_raw = gWorldState_0093;
    MissionAudioOptions *options = options_raw;

    (void)menu_item_raw;
    options->stereo_enabled_13 = (u8)MissionScript_Update_0022(
        menu_ctx,
        (s32)options->stereo_enabled_13,
        1,
        MISSION_OPTION_TOGGLE_MIN,
        MISSION_OPTION_TOGGLE_MAX,
        1);
    return 0;
}

s32 MissionScript_Update_0135(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    void *text_buf_raw = &gMissionState_0742;
    MissionOptionTextBuffer *text_buf = text_buf_raw;
    const void *label_table_raw = kMissionTable_0158;
    const MissionSoundLabelTable *label_table = label_table_raw;
    const void *toggle_slot_raw = (gMissionState_0697 != 0U)
        ? kMissionTable_0141
        : kMissionTable_0142;
    const MissionStringSlot *toggle_slot = toggle_slot_raw;

    sprintf(text_buf->text, "%-14.14s : %6.6s", label_table->stereo_10, toggle_slot->text_00);
    menu_item->label_ptr_14 = &gMissionState_0581;
    return 0;
}

s32 MissionScript_Update_0136(s32 action_id, void *menu_ctx_raw, s32 action_arg) {
    /*
     * The two instructions immediately preceding the split label load the
     * pending action word from kMissionTable_0677 before branching here.
     */
    const void *flag_raw = kMissionTable_0677;
    const MissionPendingFlag *pending_flag = flag_raw;

    if (pending_flag->pending_00 != 0) {
        MissionText_Update_0032(action_id, menu_ctx_raw, action_arg);
    } else {
        MissionScript_Update_0019(action_id);
    }
    return 1;
}

s32 MissionScript_Update_0137(void) {
    void *flag_raw = kMissionTable_0677;
    MissionPendingFlag *pending_flag = flag_raw;

    pending_flag->pending_00 = 0;
    CameraScript_Update_0032(gWorldState_0081);
    return 1;
}

s32 MissionScript_Update_0138(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    void *selector_raw = &gPlayerState_0107;
    MissionSelectorByte *selector = selector_raw;

    (void)menu_item_raw;
    selector->index_00 = (u8)MissionScript_Update_0022(
        menu_ctx,
        (s32)selector->index_00,
        1,
        MISSION_SELECTOR_MIN,
        MISSION_SELECTOR_MAX,
        1);
    return 0;
}

s32 MissionScript_Get_0139(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *selector_raw = &gPlayerState_0107;
    const MissionSelectorByte *selector = selector_raw;

    switch (selector->index_00) {
        case 0U:
            menu_item->label_ptr_14 = &gMissionState_0568;
            break;
        case 1U:
            menu_item->label_ptr_14 = &gMissionState_0569;
            break;
        case 2U:
            menu_item->label_ptr_14 = &gMissionState_0570;
            break;
        case 3U:
            menu_item->label_ptr_14 = &gMissionState_0571;
            break;
        case 4U:
            menu_item->label_ptr_14 = &gMissionState_0572;
            break;
        case 5U:
            menu_item->label_ptr_14 = &gMissionState_0573;
            break;
        case 6U:
            menu_item->label_ptr_14 = &gMissionState_0574;
            break;
        case 7U:
            menu_item->label_ptr_14 = &gMissionState_0575;
            break;
        case 8U:
            menu_item->label_ptr_14 = &gMissionState_0576;
            break;
        case 9U:
            menu_item->label_ptr_14 = &gMissionState_0577;
            break;
        default:
            break;
    }
    return 0;
}

s32 MissionScript_Update_0140(void *menu_item_raw, void *menu_ctx_raw, void *menu_stack_raw) {
    MissionMenuStack *menu_stack = menu_stack_raw;
    MissionMenuContext *menu_ctx = menu_ctx_raw;

    (void)menu_item_raw;
    MissionScript_Update_0002(menu_stack, menu_ctx, &gMissionState_0584);
    return 1;
}

s32 MissionScript_Update_0141(void) {
    Hud_Update_0147(SwarmAudio_GetStateBuffer());
    Hud_Update_0131();
    Hud_Update_0133();
    return 1;
}

s32 MissionScript_Update_0142(void *menu_item_raw, void *menu_ctx_raw, void *menu_stack_raw) {
    /*
     * In MIPS asm, this menu callback forwards (menu_stack_raw, menu_ctx_raw)
     * in ($a0, $a1) to MissionText_Update_0035, which currently uses a 0-arg
     * declaration in game_api.h.
     */
    (void)menu_item_raw;
    (void)menu_ctx_raw;
    (void)menu_stack_raw;
    MissionText_Update_0035();
    return 1;
}

s32 MissionScript_Update_0143(void *menu_item_raw, void *menu_ctx_raw, void *menu_stack_raw) {
    MissionMenuStack *menu_stack = menu_stack_raw;
    MissionMenuContext *menu_ctx = menu_ctx_raw;

    (void)menu_item_raw;
    MissionScript_Update_0002(menu_stack, menu_ctx, &gMissionState_0590);
    return 1;
}

s32 MissionScript_Stub_0144(void) {
    return 1;
}
