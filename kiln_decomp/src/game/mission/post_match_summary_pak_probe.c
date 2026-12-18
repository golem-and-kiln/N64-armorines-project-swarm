/*
 * Post-match rank/score label binding, summary screen dispatch, Controller Pak
 * status probing, save/load/delete note prompts, and pak slot menu updates.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/post_match_summary_pak_probe.h"

static void MissionScript_AssignTableLabel(
    void *menu_item_raw,
    const void *table_raw,
    s32 player_idx) {
    MissionMenuItem *menu_item = menu_item_raw;
    const MissionLabelPtrTable *table = table_raw;

    menu_item->label_ptr_14 = table->entries[player_idx];
}

static s32 MissionScript_QueryPakNote(
    s32 pak_slot,
    s32 note_idx,
    MissionPakNoteInfo *note,
    char *company_code,
    char *game_code) {
    const void *strings_raw = kMissionTable_0034;
    const MissionPakStringTable *strings = strings_raw;
    s32 query_status = MissionText_Update_0122(
        pak_slot,
        note_idx,
        &note->is_valid_00,
        note->game_name_04,
        note->ext_name_15,
        &note->file_size_1c,
        company_code,
        game_code);

    if ((note->is_valid_00 != 0) && (query_status == 0)) {
        if (MissionText_Get_0146(note->game_name_04, MISSION_PAK_GAME_NAME_LEN) != 0) {
            AnimPose_Get_0114(note->game_name_04, strings->other_game_label_c8);
        }
    } else {
        AnimPose_Get_0114(note->game_name_04, kMissionTable_0612);
        AnimPose_Get_0114(note->ext_name_15, kMissionTable_0612);
        note->file_size_1c = 0;
    }

    return query_status;
}

static s32 MissionScript_IsArmorinesNote(
    const MissionPakNoteInfo *note,
    const char *company_code,
    const char *game_code) {
    const void *strings_raw = kMissionTable_0034;
    const MissionPakStringTable *strings = strings_raw;
    char expected_name[MISSION_PAK_FORMAT_NAME_BUF];

    if (AnimPose_Get_0097((u32)(uintptr_t)company_code,
                          (s32)(uintptr_t)strings->company_code_7c,
                          MISSION_PAK_COMPANY_CODE_LEN) != 0) {
        return 0;
    }
    if (AnimPose_Get_0097((u32)(uintptr_t)game_code,
                          (s32)(uintptr_t)strings->game_code_80,
                          MISSION_PAK_GAME_CODE_LEN) != 0) {
        return 0;
    }
    sprintf(expected_name, "%-16.16s", strings->game_title_78);
    return AnimPose_Get_0097((u32)(uintptr_t)note->game_name_04,
                             (s32)(uintptr_t)expected_name,
                             MISSION_PAK_GAME_NAME_LEN) == 0;
}

static void MissionScript_FormatSaveSummaryText(void) {
    const void *mode_names_raw = kMissionTable_0662;
    const MissionStringPtrTable *mode_names = mode_names_raw;
    const void *diff_names_raw = kMissionTable_0661;
    const MissionStringPtrTable *diff_names = diff_names_raw;
    const void *save_raw = gMissionState_0765;
    const MissionSaveData *save_data = save_raw;
    void *mode_buf_raw = &gMissionState_0770;
    MissionTextBuffer *mode_buf = mode_buf_raw;
    void *diff_buf_raw = &gMissionState_0771;
    MissionTextBuffer *diff_buf = diff_buf_raw;
    void *mission_buf_raw = &gMissionState_0772;
    MissionTextBuffer *mission_buf = mission_buf_raw;

    sprintf(mode_buf->text, "%s", mode_names->entries[gMissionState_0767]);
    sprintf(diff_buf->text, "%s", diff_names->entries[gMissionState_0766]);
    sprintf(mission_buf->text, "mission: %d", save_data->level_id_00);
}

static void MissionScript_FormatNoteFullName(const MissionPakNoteInfo *note) {
    void *name_buf_raw = &gMissionState_0768;
    MissionTextBuffer *name_buf = name_buf_raw;

    sprintf(name_buf->text, "%-16.16s.%-4.4s", note->game_name_04, note->ext_name_15);
}

static s32 MissionScript_PopOnPakRemoved(s32 menu_stack_addr) {
    void *active_raw = kMissionTable_0660;
    MissionPakWordSlot *active_slot = active_raw;

    /*
     * Note: in MIPS asm, MissionScript_Update_0019 receives
     * (menu_item, menu_ctx, menu_stack_addr) in ($a0, $a1, $a2) and forwards
     * menu_stack_addr to MissionScript_Update_0001; game_api.h declares a
     * 1-arg signature.
     */
    active_slot->value = 0;
    return MissionScript_Update_0019(menu_stack_addr);
}

s32 MissionScript_Get_0241(void *menu_item_raw) {
    MissionScript_AssignTableLabel(menu_item_raw, kMissionTable_0653, gMissionState_0756);
    return 0;
}

s32 MissionScript_Get_0242(void *menu_item_raw) {
    const void *rank_order_raw = gMissionState_0753;
    const MissionPlayerRankOrder *rank_order = rank_order_raw;

    MissionScript_AssignTableLabel(
        menu_item_raw,
        kMissionTable_0654,
        rank_order->player_indices[0]);
    return 0;
}

s32 MissionScript_Get_0243(void *menu_item_raw) {
    MissionScript_AssignTableLabel(menu_item_raw, kMissionTable_0654, gMissionState_0754);
    return 0;
}

s32 MissionScript_Get_0244(void *menu_item_raw) {
    MissionScript_AssignTableLabel(menu_item_raw, kMissionTable_0654, gMissionState_0755);
    return 0;
}

s32 MissionScript_Get_0245(void *menu_item_raw) {
    MissionScript_AssignTableLabel(menu_item_raw, kMissionTable_0654, gMissionState_0756);
    return 0;
}

s32 MissionScript_Dispatch_0246(void *unused_param) {
    void *menu_block_raw = &gMissionState_0590;
    MissionPostMatchMenuBlock *menu_block = menu_block_raw;
    void *summary_desc;

    (void)unused_param;

    switch (gWorldState_0096) {
        case MISSION_GAME_TYPE_CTF:
            summary_desc = menu_block->ctf_summary_8f8;
            break;
        case MISSION_GAME_TYPE_KING_OF_HILL:
            summary_desc = menu_block->koth_summary_adc;
            break;
        case MISSION_GAME_TYPE_DEATHMATCH:
        case MISSION_GAME_TYPE_RACE_WARS:
        case MISSION_GAME_TYPE_BUG_BALL:
        default:
            summary_desc = menu_block->deathmatch_summary_520;
            break;
    }

    return MissionScript_Update_0025(
        gActorState_0083,
        summary_desc,
        0,
        (s32)(uintptr_t)gActorState_0073,
        0);
}

s32 MissionScript_Update_0247(s32 pak_slot) {
    s32 free_notes;
    u32 free_pages;

    if (CoreCmd_Get_0068(pak_slot) == 0) {
        return (s32)MISSION_PAK_STATUS_NO_CTRL;
    }
    if (CoreCmd_Get_0069(pak_slot) == 0) {
        return (s32)MISSION_PAK_STATUS_NO_PAK;
    }
    if (MissionText_Get_0139(pak_slot) != 0) {
        return (s32)MISSION_PAK_STATUS_CORRUPT;
    }
    if (MissionText_Get_0129(pak_slot) != 0) {
        return (s32)MISSION_PAK_STATUS_OTHER_DEV;
    }
    if (MissionText_Get_0131(pak_slot, &free_notes) != 0) {
        return (s32)MISSION_PAK_STATUS_CORRUPT;
    }
    if (MissionText_Get_0132(pak_slot, &free_pages) != 0) {
        return (s32)MISSION_PAK_STATUS_CORRUPT;
    }
    if ((free_notes != 0) && (free_pages >= MissionText_Stub_0147(MISSION_PAK_SAVE_BYTES))) {
        return (s32)MISSION_PAK_STATUS_USABLE;
    }
    if (MissionScript_Update_0255(pak_slot) != 0) {
        return (s32)MISSION_PAK_STATUS_USABLE;
    }
    return (s32)MISSION_PAK_STATUS_FULL;
}

s32 MissionScript_Update_0248(s32 dialog_handle) {
    const void *render_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = render_raw;
    const MissionPlayerEntity *player = SwarmEntitySlot_GetFirstEntity(entity_slot);
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot_word = slot_raw;
    const void *strings_raw = kMissionTable_0034;
    const MissionPakStringTable *strings = strings_raw;
    char ext_name[MISSION_PAK_EXT_ALLOC_BUF];
    u32 free_pages;
    s32 free_notes;
    s32 pak_slot;
    void *setup_cb;

    MissionScript_Update_0181(gMissionState_0765, (s32)player->level_id_587);
    pak_slot = pak_slot_word->value;

    if (MissionText_Get_0132(pak_slot, &free_pages) != 0) {
        setup_cb = MissionScript_Get_0260;
    } else if (MissionText_Get_0131(pak_slot, &free_notes) != 0) {
        setup_cb = MissionScript_Get_0260;
    } else if ((free_notes > 0) &&
               (free_pages >= MissionText_Stub_0147(MISSION_PAK_SAVE_BYTES))) {
        if (MissionText_Update_0138(pak_slot, ext_name) != 0) {
            setup_cb = MissionScript_Get_0260;
        } else if (MissionText_Update_0124(
                       pak_slot,
                       MISSION_PAK_SAVE_BYTES,
                       (s32)(uintptr_t)gMissionState_0765,
                       (s32)(uintptr_t)strings->game_title_78,
                       (s32)(uintptr_t)ext_name,
                       (s32)(uintptr_t)strings->game_code_80) != 0) {
            setup_cb = MissionScript_Get_0260;
        } else {
            setup_cb = MissionScript_Get_0259;
        }
    } else {
        setup_cb = MissionScript_Get_0258;
    }

    MissionScript_Get_0057(dialog_handle, setup_cb, NULL);
    return 1;
}

s32 MissionScript_Update_0249(void *menu_item_raw, void *menu_ctx_raw, s32 menu_stack_addr) {
    const MissionMenuItem *menu_item = menu_item_raw;
    const MissionMenuInstance *menu_ctx = menu_ctx_raw;
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot_word = slot_raw;
    void *note_slot_raw = kMissionTable_0659;
    MissionPakWordSlot *note_slot_word = note_slot_raw;
    MissionPakNoteInfo note;
    char company_code[MISSION_PAK_COMPANY_CODE_BUF];
    char game_code[MISSION_PAK_GAME_CODE_BUF];
    s32 note_idx = menu_item->item_id_00 - MISSION_PAK_NOTE_ITEM_BASE;
    s32 pak_slot = pak_slot_word->value;
    s32 query_status;
    s32 read_status;

    note_slot_word->value = note_idx;
    query_status = MissionScript_QueryPakNote(
        pak_slot,
        note_idx,
        &note,
        company_code,
        game_code);

    if (query_status == MISSION_PAK_ERR_REMOVED) {
        return MissionScript_PopOnPakRemoved(menu_stack_addr);
    }
    if ((note.is_valid_00 == 0) || (query_status != 0)) {
        return 0;
    }

    read_status = MissionText_Update_0130(
        pak_slot,
        note_idx,
        (s32)(uintptr_t)gMissionState_0765,
        MISSION_PAK_SAVE_BYTES);

    if (read_status == 0) {
        const void *save_raw = gMissionState_0765;
        const MissionSaveData *save_data = save_raw;

        if ((save_data->player_mode_08 == MISSION_SAVE_MODE_COOP) &&
            (CoreCmd_Get_0071() < MISSION_COOP_MIN_CONTROLLERS)) {
            s32 dialog_handle = MissionScript_Update_0002(
                menu_stack,
                menu_ctx_raw,
                &gActorState_0004);
            void *setup_cb = MissionScript_Get_0182;

            MissionScript_Get_0057(dialog_handle, setup_cb, NULL);
            return 1;
        }

        {
            void *port_slot_raw = kMissionTable_0629;
            MissionPakWordSlot *port_slot = port_slot_raw;

            port_slot->value = (s32)menu_ctx->ctrl_20->port_id_00;
            CoreCmd_Update_0112(gWorldState_0081, gMissionState_0765);
            return 1;
        }
    }

    if (read_status == MISSION_PAK_ERR_CORRUPT) {
        s32 submenu_addr = MissionScript_Update_0002(
            menu_stack,
            menu_ctx_raw,
            &gMissionState_0592);
        MissionMenuInstance *submenu = (MissionMenuInstance *)(uintptr_t)(u32)submenu_addr;

        if (submenu == NULL) {
            return 0;
        }

        submenu->items_0c[2].label_ptr_14 = kMissionTable_0130;
        submenu->items_0c[3].label_ptr_14 = kMissionTable_0131;
        submenu->items_0c[4].label_ptr_14 = kMissionTable_0132;
        submenu->items_0c[5].label_ptr_14 = kMissionTable_0133;
        submenu->items_0c[6].label_ptr_14 = kMissionTable_0134;
        submenu->items_0c[7].label_ptr_14 = kMissionTable_0135;
        submenu->callbacks_24->callbacks->on_confirm_00 = MissionScript_Update_0267;
        submenu->callbacks_24->callbacks->on_poll_08 = MissionScript_Update_0266;
        return 1;
    }

    if (read_status == MISSION_PAK_ERR_REMOVED) {
        return MissionScript_PopOnPakRemoved(menu_stack_addr);
    }

    return 0;
}

s32 MissionScript_Update_0250(void *menu_item_raw, void *menu_ctx_raw, s32 menu_stack_addr) {
    const MissionMenuItem *menu_item = menu_item_raw;
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot_word = slot_raw;
    void *note_slot_raw = kMissionTable_0659;
    MissionPakWordSlot *note_slot_word = note_slot_raw;
    MissionPakNoteInfo note;
    char company_code[MISSION_PAK_COMPANY_CODE_BUF];
    char game_code[MISSION_PAK_GAME_CODE_BUF];
    s32 note_idx = menu_item->item_id_00 - MISSION_PAK_NOTE_ITEM_BASE;
    s32 pak_slot = pak_slot_word->value;
    s32 query_status;
    MissionMenuInstance *owner_ctx;
    s32 submenu_addr;
    MissionMenuInstance *submenu;

    note_slot_word->value = note_idx;
    query_status = MissionScript_QueryPakNote(
        pak_slot,
        note_idx,
        &note,
        company_code,
        game_code);

    if (query_status == MISSION_PAK_ERR_REMOVED) {
        return MissionScript_PopOnPakRemoved(menu_stack_addr);
    }
    if (query_status != 0) {
        return 0;
    }

    if (note.is_valid_00 == 0) {
        s32 dialog_handle = MissionScript_Update_0002(
            menu_stack,
            menu_ctx_raw,
            &gActorState_0004);

        if (dialog_handle == 0) {
            return 0;
        }
        return MissionScript_Update_0248(dialog_handle);
    }

    if (MissionScript_IsArmorinesNote(&note, company_code, game_code) != 0) {
        s32 read_status = MissionText_Update_0130(
            pak_slot,
            note_idx,
            (s32)(uintptr_t)gMissionState_0765,
            MISSION_PAK_SAVE_BYTES);

        if (read_status == 0) {
            MissionScript_FormatSaveSummaryText();
            owner_ctx = menu_item->owner_24;
            submenu_addr = MissionScript_Update_0002(
                owner_ctx->menu_stack_44,
                owner_ctx,
                &gMissionState_0592);
            submenu = (MissionMenuInstance *)(uintptr_t)(u32)submenu_addr;
            if (submenu == NULL) {
                return 0;
            }

            submenu->items_0c[2].label_ptr_14 = kMissionTable_0037;
            submenu->items_0c[3].label_ptr_14 = &gMissionState_0593;
            submenu->items_0c[4].label_ptr_14 = &gMissionState_0594;
            submenu->items_0c[5].label_ptr_14 = &gMissionState_0595;
            submenu->items_0c[6].label_ptr_14 = kActorTable_0003;
            submenu->items_0c[7].label_ptr_14 = kActorTable_0003;
            submenu->callbacks_24->callbacks->on_confirm_00 = MissionScript_Update_0268;
            submenu->callbacks_24->callbacks->on_poll_08 = MissionScript_Update_0266;
            return 1;
        }

        if (read_status == MISSION_PAK_ERR_CORRUPT) {
            MissionScript_FormatNoteFullName(&note);
            owner_ctx = menu_item->owner_24;
            submenu_addr = MissionScript_Update_0002(
                owner_ctx->menu_stack_44,
                owner_ctx,
                &gMissionState_0592);
            submenu = (MissionMenuInstance *)(uintptr_t)(u32)submenu_addr;
            if (submenu == NULL) {
                return 0;
            }

            submenu->items_0c[2].label_ptr_14 = kMissionTable_0037;
            submenu->items_0c[3].label_ptr_14 = kMissionTable_0085;
            submenu->items_0c[4].label_ptr_14 = kMissionTable_0086;
            submenu->items_0c[5].label_ptr_14 = kMissionTable_0087;
            submenu->items_0c[6].label_ptr_14 = kMissionTable_0088;
            submenu->items_0c[7].label_ptr_14 = &gMissionState_0591;
            submenu->callbacks_24->callbacks->on_confirm_00 = MissionScript_Update_0268;
            submenu->callbacks_24->callbacks->on_poll_08 = MissionScript_Update_0266;
            return 1;
        }

        if (read_status == MISSION_PAK_ERR_REMOVED) {
            return MissionScript_PopOnPakRemoved(menu_stack_addr);
        }

        return 0;
    }

    MissionScript_FormatNoteFullName(&note);
    owner_ctx = menu_item->owner_24;
    submenu_addr = MissionScript_Update_0002(
        owner_ctx->menu_stack_44,
        owner_ctx,
        &gMissionState_0592);
    submenu = (MissionMenuInstance *)(uintptr_t)(u32)submenu_addr;
    if (submenu == NULL) {
        return 0;
    }

    submenu->items_0c[2].label_ptr_14 = kMissionTable_0038;
    submenu->items_0c[3].label_ptr_14 = kMissionTable_0039;
    submenu->items_0c[4].label_ptr_14 = &gMissionState_0591;
    submenu->callbacks_24->callbacks->on_confirm_00 = MissionScript_Update_0267;
    submenu->callbacks_24->callbacks->on_poll_08 = MissionScript_Update_0266;
    return 1;
}

s32 MissionScript_Update_0251(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot_word = slot_raw;
    const void *mode_raw = kMissionTable_0655;
    const MissionPakWordSlot *list_mode_word = mode_raw;
    void *note_text_raw = &gMissionState_0758;
    MissionPakNoteTextTable *note_text_table = note_text_raw;
    void *note_labels_raw = &gMissionState_0759;
    MissionPakNoteLabelTable *note_labels = note_labels_raw;
    MissionPakNoteInfo note;
    char company_code[MISSION_PAK_COMPANY_CODE_BUF];
    char game_code[MISSION_PAK_GAME_CODE_BUF];
    s32 note_idx = menu_item->item_id_00 - MISSION_PAK_NOTE_ITEM_BASE;
    s32 is_disabled = 0;

    MissionScript_QueryPakNote(
        pak_slot_word->value,
        note_idx,
        &note,
        company_code,
        game_code);

    sprintf(
        note_text_table->lines[note_idx],
        "%2d. %-16.16s.%-4.4s %3d",
        note_idx + 1,
        note.game_name_04,
        note.ext_name_15,
        note.file_size_1c);
    Ai_Get_0044(
        &note_labels->entries[note_idx],
        (s32)(uintptr_t)note_text_table->lines[note_idx]);
    menu_item->label_ptr_14 = &note_labels->entries[note_idx];

    switch (list_mode_word->value) {
        case MISSION_PAK_LIST_MODE_DELETE:
            is_disabled = (note.is_valid_00 == 0);
            break;
        case MISSION_PAK_LIST_MODE_LOAD:
            is_disabled = (MissionScript_IsArmorinesNote(&note, company_code, game_code) == 0);
            break;
        case MISSION_PAK_LIST_MODE_SAVE:
        default:
            is_disabled = 0;
            break;
    }

    if (is_disabled != 0) {
        menu_item->flags_08 &= ~MISSION_MENU_ITEM_ENABLED_FLAG;
    } else {
        menu_item->flags_08 |= MISSION_MENU_ITEM_ENABLED_FLAG;
    }

    return 0;
}

s32 MissionScript_Update_0252(void *menu_item_raw, s32 menu_ctx_addr, s32 menu_stack_addr) {
    const MissionMenuItem *menu_item = menu_item_raw;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot_word = slot_raw;
    void *note_slot_raw = kMissionTable_0659;
    MissionPakWordSlot *note_slot_word = note_slot_raw;
    MissionPakNoteInfo note;
    char company_code[MISSION_PAK_COMPANY_CODE_BUF];
    char game_code[MISSION_PAK_GAME_CODE_BUF];
    s32 note_idx = menu_item->item_id_00 - MISSION_PAK_NOTE_ITEM_BASE;
    s32 pak_slot = pak_slot_word->value;
    s32 query_status;
    MissionMenuInstance *owner_ctx;
    s32 submenu_addr;
    MissionMenuInstance *submenu;

    (void)menu_ctx_addr;

    note_slot_word->value = note_idx;
    query_status = MissionScript_QueryPakNote(
        pak_slot,
        note_idx,
        &note,
        company_code,
        game_code);

    if (query_status == MISSION_PAK_ERR_REMOVED) {
        return MissionScript_PopOnPakRemoved(menu_stack_addr);
    }
    if ((note.is_valid_00 == 0) || (query_status != 0)) {
        return 0;
    }

    if (MissionScript_IsArmorinesNote(&note, company_code, game_code) != 0) {
        s32 read_status = MissionText_Update_0130(
            pak_slot,
            note_idx,
            (s32)(uintptr_t)gMissionState_0765,
            MISSION_PAK_SAVE_BYTES);

        if (read_status == 0) {
            MissionScript_FormatSaveSummaryText();
            owner_ctx = menu_item->owner_24;
            submenu_addr = MissionScript_Update_0002(
                owner_ctx->menu_stack_44,
                owner_ctx,
                &gMissionState_0592);
            submenu = (MissionMenuInstance *)(uintptr_t)(u32)submenu_addr;
            if (submenu == NULL) {
                return 0;
            }

            submenu->items_0c[2].label_ptr_14 = kMissionTable_0038;
            submenu->items_0c[3].label_ptr_14 = &gMissionState_0593;
            submenu->items_0c[4].label_ptr_14 = &gMissionState_0594;
            submenu->items_0c[5].label_ptr_14 = &gMissionState_0595;
            submenu->items_0c[6].label_ptr_14 = kActorTable_0003;
            submenu->items_0c[7].label_ptr_14 = kActorTable_0003;
            submenu->callbacks_24->callbacks->on_confirm_00 = MissionScript_Update_0267;
            submenu->callbacks_24->callbacks->on_poll_08 = MissionScript_Update_0266;
            return 1;
        }

        if (read_status == MISSION_PAK_ERR_CORRUPT) {
            MissionScript_FormatNoteFullName(&note);
            owner_ctx = menu_item->owner_24;
            submenu_addr = MissionScript_Update_0002(
                owner_ctx->menu_stack_44,
                owner_ctx,
                &gMissionState_0592);
            submenu = (MissionMenuInstance *)(uintptr_t)(u32)submenu_addr;
            if (submenu == NULL) {
                return 0;
            }

            submenu->items_0c[2].label_ptr_14 = kMissionTable_0038;
            submenu->items_0c[3].label_ptr_14 = kMissionTable_0081;
            submenu->items_0c[4].label_ptr_14 = kMissionTable_0082;
            submenu->items_0c[5].label_ptr_14 = kMissionTable_0083;
            submenu->items_0c[6].label_ptr_14 = kMissionTable_0084;
            submenu->items_0c[7].label_ptr_14 = &gMissionState_0591;
            submenu->callbacks_24->callbacks->on_confirm_00 = MissionScript_Update_0267;
            submenu->callbacks_24->callbacks->on_poll_08 = MissionScript_Update_0266;
            return 1;
        }

        if (read_status == MISSION_PAK_ERR_REMOVED) {
            return MissionScript_PopOnPakRemoved(menu_stack_addr);
        }

        return 0;
    }

    MissionScript_FormatNoteFullName(&note);
    owner_ctx = menu_item->owner_24;
    submenu_addr = MissionScript_Update_0002(
        owner_ctx->menu_stack_44,
        owner_ctx,
        &gMissionState_0592);
    submenu = (MissionMenuInstance *)(uintptr_t)(u32)submenu_addr;
    if (submenu == NULL) {
        return 0;
    }

    submenu->items_0c[2].label_ptr_14 = kMissionTable_0038;
    submenu->items_0c[3].label_ptr_14 = kMissionTable_0039;
    submenu->items_0c[4].label_ptr_14 = &gMissionState_0591;
    submenu->callbacks_24->callbacks->on_confirm_00 = MissionScript_Update_0267;
    submenu->callbacks_24->callbacks->on_poll_08 = MissionScript_Update_0266;
    return 1;
}

s32 MissionScript_Dispatch_0253(s32 menu_item_addr, s32 menu_ctx_addr) {
    MissionMenuItem *menu_item = (MissionMenuItem *)(uintptr_t)(u32)menu_item_addr;
    MissionMenuInstance *menu_ctx = (MissionMenuInstance *)(uintptr_t)(u32)menu_ctx_addr;
    void *status_raw = gMissionState_0769;
    MissionPakStatusTable *status_table = status_raw;
    void *dismissed_raw = kMissionTable_0656;
    MissionPakFlagTable *dismissed_table = dismissed_raw;
    void *slot_text_raw = &gMissionState_0763;
    MissionPakSlotTextTable *slot_text_table = slot_text_raw;
    void *slot_labels_raw = &gMissionState_0764;
    MissionPakSlotLabelTable *slot_labels = slot_labels_raw;
    const void *strings_raw = kMissionTable_0034;
    const MissionPakStringTable *strings = strings_raw;
    s32 pak_slot = menu_item->item_id_00 - MISSION_PAK_SLOT_ITEM_BASE;
    u32 cur_status = (u32)MissionScript_Update_0247(pak_slot);
    u32 prev_status = status_table->status[pak_slot];
    const char *status_text;

    if (((prev_status == MISSION_PAK_STATUS_NO_CTRL) &&
         (cur_status != MISSION_PAK_STATUS_NO_CTRL) &&
         (cur_status != MISSION_PAK_STATUS_NO_PAK)) ||
        ((prev_status == MISSION_PAK_STATUS_NO_PAK) &&
         (cur_status != MISSION_PAK_STATUS_NO_PAK))) {
        CoreCmd_Update_0066(pak_slot);
        MissionText_Update_0127(pak_slot);
        dismissed_table->flags[pak_slot] = 0;

        if (gMissionState_0777 == 0) {
            u32 refreshed_status = (u32)MissionScript_Update_0247(pak_slot);

            status_table->status[pak_slot] = refreshed_status;
            if ((refreshed_status >= MISSION_PAK_STATUS_CORRUPT) &&
                (refreshed_status < MISSION_PAK_STATUS_OTHER_DEV)) {
                s32 dialog_handle = MissionScript_Update_0002(
                    menu_ctx->menu_stack_44,
                    menu_ctx,
                    &gActorState_0004);
                void *setup_cb = MissionScript_Get_0257;
                void *confirm_cb = MissionScript_Update_0019;

                if (dialog_handle == 0) {
                    return 0;
                }
                MissionScript_Get_0057(dialog_handle, setup_cb, confirm_cb);
                gMissionState_0777 = 1;
                return 1;
            }
        }
    }

    cur_status = (u32)MissionScript_Update_0247(pak_slot);
    status_table->status[pak_slot] = cur_status;
    Ai_Get_0044(
        &slot_labels->entries[pak_slot],
        (s32)(uintptr_t)slot_text_table->lines[pak_slot]);
    menu_item->label_ptr_14 = &slot_labels->entries[pak_slot];

    switch (cur_status) {
        case MISSION_PAK_STATUS_NO_CTRL:
            status_text = strings->status_no_ctrl_c0;
            break;
        case MISSION_PAK_STATUS_NO_PAK:
            status_text = strings->status_no_pak_b8;
            break;
        case MISSION_PAK_STATUS_FULL:
            status_text = strings->status_full_b4;
            break;
        case MISSION_PAK_STATUS_USABLE:
            status_text = strings->status_ready_bc;
            break;
        case MISSION_PAK_STATUS_OTHER_DEV:
            status_text = strings->status_other_dev_c4;
            break;
        case MISSION_PAK_STATUS_CORRUPT:
        default:
            status_text = strings->status_corrupt_b0;
            break;
    }

    if (cur_status == MISSION_PAK_STATUS_NO_CTRL) {
        menu_item->flags_08 &= ~MISSION_MENU_ITEM_ENABLED_FLAG;
        if (menu_item->item_id_00 == (s32)menu_ctx->selected_item_00) {
            menu_ctx->selected_item_00 = (s16)(menu_ctx->selected_item_00 + 1);
        }
    } else {
        menu_item->flags_08 |= MISSION_MENU_ITEM_ENABLED_FLAG;
    }

    sprintf(
        slot_text_table->lines[pak_slot],
        "%s %1d: %s",
        strings->controller_label_98,
        pak_slot + 1,
        status_text);
    return 0;
}

s32 MissionScript_Update_0254(void *menu_ctx_raw) {
    MissionMenuInstance *menu_ctx = menu_ctx_raw;
    const void *status_raw = gMissionState_0769;
    const MissionPakStatusTable *status_table = status_raw;
    const void *dismissed_raw = kMissionTable_0656;
    const MissionPakFlagTable *dismissed_table = dismissed_raw;
    s16 selected_item = menu_ctx->selected_item_00;
    s32 item_idx;
    u32 pak_slot;
    s32 has_usable_pak;
    s32 slot_idx;

    if (gMissionState_0777 != 0) {
        return 1;
    }

    for (item_idx = MISSION_DIALOG_LINE_FIRST; item_idx < MISSION_DIALOG_LINE_LIMIT; item_idx++) {
        menu_ctx->items_0c[item_idx].label_ptr_14 = kActorTable_0003;
    }

    if ((menu_ctx->ctrl_20->buttons_pressed_b0 & MISSION_CTRL_BTN_REFRESH_PAK) != 0U) {
        MissionText_Update_0120();
    }

    pak_slot = (u32)(s32)(selected_item - MISSION_PAK_SLOT_ITEM_BASE);
    if (pak_slot < MISSION_PAK_SLOT_COUNT) {
        u32 pak_status = status_table->status[pak_slot];

        if (pak_status == MISSION_PAK_STATUS_CORRUPT) {
            if (dismissed_table->flags[pak_slot] != 0) {
                menu_ctx->items_0c[3].label_ptr_14 = kMissionTable_0114;
                menu_ctx->items_0c[4].label_ptr_14 = kMissionTable_0115;
                menu_ctx->items_0c[5].label_ptr_14 = kMissionTable_0116;
            } else {
                menu_ctx->items_0c[3].label_ptr_14 = kMissionTable_0117;
                menu_ctx->items_0c[4].label_ptr_14 = kMissionTable_0118;
                menu_ctx->items_0c[5].label_ptr_14 = kMissionTable_0119;
            }
            return 0;
        }

        if ((pak_status == MISSION_PAK_STATUS_NO_PAK) ||
            ((pak_status >= MISSION_PAK_STATUS_FULL) &&
             (pak_status <= MISSION_PAK_STATUS_OTHER_DEV))) {
            MissionPakStatusPromptFn prompt_fn =
                (MissionPakStatusPromptFn)(uintptr_t)gMissionState_0774;

            prompt_fn(pak_status, &menu_ctx->items_0c[3]);
            return 0;
        }
    }

    has_usable_pak = 0;
    for (slot_idx = 0; slot_idx < (s32)MISSION_PAK_SLOT_COUNT; slot_idx++) {
        if (status_table->status[slot_idx] == MISSION_PAK_STATUS_USABLE) {
            has_usable_pak = 1;
            break;
        }
    }

    if ((has_usable_pak == 0) && (menu_ctx->menu_desc_14 == &gCoreState_0002)) {
        menu_ctx->items_0c[3].label_ptr_14 = kMissionTable_0064;
        menu_ctx->items_0c[4].label_ptr_14 = kMissionTable_0065;
        menu_ctx->items_0c[5].label_ptr_14 = kMissionTable_0066;
        menu_ctx->items_0c[6].label_ptr_14 = kMissionTable_0067;
        menu_ctx->items_0c[7].label_ptr_14 = kMissionTable_0068;
    }

    return 0;
}
