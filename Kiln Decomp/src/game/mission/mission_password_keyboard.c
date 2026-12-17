/*
 * Pen-and-Ink cheat menu label update, 6-character base-20 mission password
 * codec, on-screen keyboard layout, and text-entry input/submit callbacks.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mission_password_keyboard.h"

static const char kMissionPasswordAlphabet[] = "PWXJVZCRDGMKNBFHSLQT";

s32 MissionScript_Update_0177(s32 menu_item_addr) {
    MissionMenuItem *menu_item = (MissionMenuItem *)(uintptr_t)(u32)menu_item_addr;
    const void *session_raw = gWorldState_0093;
    const MissionSessionState *session = session_raw;
    void *labels_raw = kMissionTable_0150;
    MissionPenAndInkLabelTable *labels = labels_raw;

    if (((u32)gMissionState_0695 & MISSION_CHEAT_PEN_AND_INK) != 0U) {
        menu_item->flags_08 |= MISSION_MENU_ITEM_ENABLED_FLAG;
    } else {
        menu_item->flags_08 &= ~MISSION_MENU_ITEM_ENABLED_FLAG;
    }

    if ((session->active_cheats_00 & MISSION_CHEAT_PEN_AND_INK) != 0U) {
        menu_item->label_ptr_14 = &labels->pen_ink_on_04;
    } else {
        menu_item->label_ptr_14 = &labels->pen_ink_off_08;
    }
    return 0;
}

s32 MissionScript_Get_0178(void *out_data_raw, s32 password_addr) {
    MissionPasswordData *out_data = out_data_raw;
    const MissionPasswordBuffer *password =
        (const MissionPasswordBuffer *)(uintptr_t)(u32)password_addr;
    s32 encoded = 0;
    s32 char_idx;
    s32 packed;
    s32 level_id;
    s32 mode_flag;
    s32 player_mode;
    s32 slot_0c;
    s32 slot_10;

    for (char_idx = MISSION_PASSWORD_LEN - 1; char_idx >= 0; char_idx--) {
        u32 digit;
        s32 found = 0;
        u32 matched_digit = 0U;

        for (digit = 0U; digit < MISSION_PASSWORD_RADIX; digit++) {
            if (password->chars[char_idx] == (u8)kMissionPasswordAlphabet[digit]) {
                matched_digit = digit;
                found = 1;
                break;
            }
        }
        if (found == 0) {
            return 0;
        }
        encoded = (encoded * (s32)MISSION_PASSWORD_RADIX) + (s32)matched_digit;
    }

    packed = encoded / MISSION_PASSWORD_MULTIPLIER;
    if (encoded != (packed * MISSION_PASSWORD_MULTIPLIER)) {
        return 0;
    }

    slot_10 = packed & 0x1F;
    packed >>= 5;
    slot_0c = packed & 0x03;
    packed >>= 2;
    player_mode = packed & 0x03;
    packed >>= 2;
    mode_flag = packed & 0x01;
    packed >>= 1;
    level_id = packed & 0x1F;

    if ((u32)(level_id - 1) >= MISSION_PASSWORD_LEVEL_MAX) {
        return 0;
    }
    if (slot_0c < 0 || slot_0c >= MISSION_PASSWORD_SLOT0C_MAX) {
        return 0;
    }
    if (player_mode < 0 || player_mode >= MISSION_PASSWORD_PLAYER_MODE_MAX) {
        return 0;
    }
    if (mode_flag < 0 || mode_flag >= MISSION_PASSWORD_MODE_FLAG_MAX) {
        return 0;
    }
    if (slot_10 < 0 || slot_10 >= MISSION_PASSWORD_SLOT10_MAX) {
        return 0;
    }

    out_data->slot_0c = slot_0c;
    out_data->player_mode = player_mode;
    out_data->mode_flag = mode_flag;
    out_data->level_id = level_id;
    out_data->slot_10 = slot_10;
    return 1;
}

void MissionScript_Update_0179(s32 menu_ctx_addr) {
    MissionMenuContext *menu_ctx = (MissionMenuContext *)(uintptr_t)(u32)menu_ctx_addr;
    void *input_raw = &gMissionState_0744;
    MissionPasswordBuffer *input_buf = input_raw;
    void *status_raw = &gMissionState_0745;
    MissionPasswordBuffer *status_buf = status_raw;
    MissionTextEntryConfig entry_cfg;

    entry_cfg.input_buf = input_buf->chars;
    entry_cfg.max_buf_size = MISSION_PASSWORD_BUF_SIZE;
    entry_cfg.status_buf = status_buf->chars;
    entry_cfg.submit_cb = MissionScript_Update_0183;
    MissionScript_Update_0184(&entry_cfg);
    MissionScript_Get_0185(
        menu_ctx,
        MISSION_KEYBOARD_EXTRA_FLAGS,
        MISSION_KEYBOARD_START_X,
        MISSION_KEYBOARD_START_Y,
        MISSION_KEYBOARD_COL_STEP,
        MISSION_KEYBOARD_ROW_STEP);
}

void MissionScript_Get_0180(void *data_raw, void *out_buf_raw) {
    const MissionPasswordData *data = data_raw;
    MissionPasswordBuffer *out_buf = out_buf_raw;
    u32 packed;
    u32 encoded;
    s32 idx;

    packed = (u32)((((((((data->level_id * 2) + data->mode_flag) * 4) +
                         data->player_mode) * 4) + data->slot_0c) << 5) +
                   data->slot_10);
    encoded = packed * (u32)MISSION_PASSWORD_MULTIPLIER;

    for (idx = 0; idx < MISSION_PASSWORD_LEN; idx++) {
        out_buf->chars[idx] =
            (u8)kMissionPasswordAlphabet[encoded % MISSION_PASSWORD_RADIX];
        encoded /= MISSION_PASSWORD_RADIX;
    }
    out_buf->chars[MISSION_PASSWORD_LEN] = 0U;
}

void MissionScript_Update_0181(void *out_data_raw, s32 level_id) {
    MissionPasswordData *out_data = out_data_raw;
    const void *session_raw = gWorldState_0093;
    const MissionSessionState *session = session_raw;
    const void *render_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = render_raw;
    MissionPasswordEntity *entity;
    s32 max_carryover = 0;
    u8 first_flags = 0U;

    out_data->level_id = level_id;
    out_data->mode_flag = (session->mode_word_08 == MISSION_SESSION_MODE_HARD) ? 1 : 0;
    if (session->multiplayer_mode_19 == (u8)MISSION_PASSWORD_MODE_COOP) {
        out_data->player_mode = (s32)session->multiplayer_mode_19;
    } else {
        out_data->player_mode = (session->character_flag_72 != 0) ? 1 : 0;
    }

    entity = SwarmEntitySlot_GetFirstEntity(entity_slot);
    if (entity != NULL) {
        first_flags = entity->bit_flags_586;
        while (entity != NULL) {
            max_carryover = AnimPose_Get_0109((s32)entity->slot_565, max_carryover);
            entity = entity->next;
        }
    }
    out_data->slot_0c = max_carryover;
    out_data->slot_10 = (s32)first_flags;
}

void MissionScript_Get_0182(void *items_raw) {
    MissionMenuItem *items = items_raw;

    items[2].label_ptr_14 = kMissionTable_0040;
    items[3].label_ptr_14 = kMissionTable_0109;
    items[4].label_ptr_14 = kMissionTable_0110;
    items[5].label_ptr_14 = kMissionTable_0111;
    items[6].label_ptr_14 = kMissionTable_0112;
    items[7].label_ptr_14 = kMissionTable_0113;
    items[8].label_ptr_14 = kMissionTable_0043;
}

s32 MissionScript_Update_0183(void *menu_ctx_raw, s32 menu_stack_addr) {
    /*
     * Note: in MIPS asm, this submit callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2) and ignores $a0; game_api.h declares the
     * 2-arg signature carrying (menu_ctx, menu_stack_addr).
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    MissionPasswordData decoded;
    s32 valid = 0;

    if (AnimPose_Get_0113(&gMissionState_0744) == MISSION_PASSWORD_LEN) {
        valid = MissionScript_Get_0178(&decoded, (s32)(uintptr_t)&gMissionState_0744);
    }

    if (valid != 0) {
        if (decoded.player_mode == MISSION_PASSWORD_MODE_COOP &&
            CoreCmd_Get_0071() < MISSION_MP_MIN_CONTROLLERS) {
            s32 dialog_handle =
                MissionScript_Update_0002(menu_stack, menu_ctx, &gActorState_0004);
            void *setup_cb = MissionScript_Get_0182;

            MissionScript_Get_0057(dialog_handle, setup_cb, NULL);
            return 1;
        }
        {
            void *port_slot_raw = kMissionTable_0629;
            MissionS32Slot *port_slot = port_slot_raw;

            port_slot->value = (s32)menu_ctx->ctrl_20->port_index_00;
            CoreCmd_Update_0112(gWorldState_0081, &decoded);
            return 1;
        }
    }

    {
        void *status_raw = &gMissionState_0745;
        MissionStatusTextBuffer *status_buf = status_raw;
        const void *error_table_raw = kMissionTable_0113;
        const MissionPasswordErrorTable *error_table = error_table_raw;

        sprintf(status_buf->text, "%s", error_table->invalid_msg_04);
    }
    return 0;
}

void MissionScript_Update_0184(void *config_raw) {
    /*
     * Note: in MIPS asm, this setup helper receives (unused_ctx, config) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying config.
     */
    const MissionTextEntryConfig *config = config_raw;
    void *max_slot_raw = kMissionTable_0636;
    MissionS32Slot *max_slot = max_slot_raw;
    void *input_slot_raw = kMissionTable_0637;
    MissionCharBufPtrSlot *input_slot = input_slot_raw;
    void *status_slot_raw = kMissionTable_0638;
    MissionCharBufPtrSlot *status_slot = status_slot_raw;
    void *submit_slot_raw = kMissionTable_0639;
    MissionSubmitCallbackSlot *submit_slot = submit_slot_raw;

    input_slot->buffer = config->input_buf;
    max_slot->value = config->max_buf_size;
    input_slot->buffer[0] = 0U;
    Ai_Get_0044(&gMissionState_0747, (s32)(uintptr_t)input_slot->buffer);

    status_slot->buffer = config->status_buf;
    status_slot->buffer[0] = 0U;
    Ai_Get_0044(&gMissionState_0746, (s32)(uintptr_t)status_slot->buffer);

    submit_slot->callback = config->submit_cb;
}

void MissionScript_Get_0185(
    void *menu_ctx_raw,
    s32 extra_flags,
    s16 start_x,
    s16 start_y,
    s32 col_step,
    s32 row_step) {
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    u32 base_flags = (u32)extra_flags | MISSION_MENU_ITEM_BASE_FLAGS;
    u32 row_flags = base_flags | MISSION_MENU_ITEM_ROW_FLAGS;
    u32 col_flags = base_flags | MISSION_MENU_ITEM_COL_FLAGS;
    s32 idx;

    for (idx = 0; idx < MISSION_KEYBOARD_ITEM_COUNT; idx++) {
        MissionMenuItem *item = &menu_ctx->items_0c[MISSION_KEYBOARD_FIRST_ITEM + idx];

        if (idx == 0) {
            item->flags_08 = base_flags;
            item->pos_x_0c = start_x;
            item->pos_y_0e = start_y;
        } else if ((idx % MISSION_KEYBOARD_COLUMNS) != 0) {
            item->flags_08 = col_flags;
            item->pos_x_0c = (s16)col_step;
            item->pos_y_0e = 0;
        } else {
            item->flags_08 = row_flags;
            item->pos_x_0c = start_x;
            item->pos_y_0e = (s16)row_step;
        }
    }
}

s32 MissionScript_Stub_0186(void) {
    return 0;
}

s32 MissionScript_Stub_0187(void) {
    return 0;
}

s32 MissionScript_Update_0188(void *menu_item_raw) {
    const MissionMenuItem *menu_item = menu_item_raw;
    const void *max_slot_raw = kMissionTable_0636;
    const MissionS32Slot *max_slot = max_slot_raw;
    const void *input_slot_raw = kMissionTable_0637;
    const MissionCharBufPtrSlot *input_slot = input_slot_raw;
    s32 current_len = AnimPose_Get_0113(input_slot->buffer);

    if (current_len < (max_slot->value - 1)) {
        const MissionTextLabelSlot *label_slot = menu_item->label_ptr_14;

        input_slot->buffer[current_len] = label_slot->text_ptr[0];
        input_slot->buffer[current_len + 1] = 0U;
    }
    return 0;
}

s32 MissionScript_Update_0189(void) {
    const void *input_slot_raw = kMissionTable_0637;
    const MissionCharBufPtrSlot *input_slot = input_slot_raw;
    s32 current_len = AnimPose_Get_0113(input_slot->buffer);

    if (current_len > 0) {
        input_slot->buffer[current_len - 1] = 0U;
    }
    return 0;
}

s32 MissionScript_Get_0190(void) {
    /*
     * Note: in MIPS asm, this callback preserves ($a0, $a1, $a2) across jalr
     * to forward menu arguments to the registered submit handler; game_api.h
     * declares a (void) signature.
     */
    const void *submit_slot_raw = kMissionTable_0639;
    const MissionSubmitCallbackSlot *submit_slot = submit_slot_raw;

    if (submit_slot->callback == NULL) {
        return 0;
    }
    return submit_slot->callback(NULL, 0);
}

s32 MissionScript_Stub_0191(void) {
    return 0;
}

void MissionScript_Update_0192(void) {
    /*
     * Note: in MIPS asm, this thin wrapper forwards its incoming $a0 menu
     * context directly to MissionScript_Update_0179; game_api.h declares a
     * (void) signature.
     */
    MissionScript_Update_0179(0);
}
