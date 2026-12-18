/*
 * Mission summary menu callbacks (group completion flag, password generation,
 * player/rank/cheat-code labels, mission dispatch) and 6-line objective lookups.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mission_summary_password_ui.h"

static const MissionTextLabel sMissionCheatCodeColdstar = { "coldstar" };
static const MissionTextLabel sMissionCheatCodeTuttut = { "tuttut" };
static const MissionTextLabel sMissionCheatCodeQuicksand = { "quicksand" };
static const MissionTextLabel sMissionCheatCodeWarmfront = { "warmfront" };
static const MissionTextLabel sMissionCheatCodeAztecs = { "aztecs" };

static const MissionObjectiveLineRow sMissionObjectiveLines[MISSION_OBJECTIVE_TABLE_LIMIT] = {
    [0x01U] = { { kMissionTable_0167, kMissionTable_0168, kMissionTable_0169, kMissionTable_0170, kMissionTable_0171, kMissionTable_0172 } },
    [0x02U] = { { kMissionTable_0174, kMissionTable_0175, kMissionTable_0176, kMissionTable_0177, kMissionTable_0178, kMissionTable_0179 } },
    [0x04U] = { { kMissionTable_0181, kMissionTable_0182, kMissionTable_0183, kMissionTable_0184, kMissionTable_0185, kMissionTable_0186 } },
    [0x05U] = { { kMissionTable_0188, kMissionTable_0189, kMissionTable_0190, kMissionTable_0191, kMissionTable_0192, kMissionTable_0193 } },
    [0x07U] = { { kMissionTable_0195, kMissionTable_0196, kMissionTable_0197, kMissionTable_0198, kMissionTable_0199, kMissionTable_0200 } },
    [0x08U] = { { kMissionTable_0202, kMissionTable_0203, kMissionTable_0204, kMissionTable_0205, kMissionTable_0206, kMissionTable_0207 } },
    [0x09U] = { { kMissionTable_0209, kMissionTable_0210, kMissionTable_0211, kMissionTable_0212, kMissionTable_0213, kMissionTable_0214 } },
    [0x0CU] = { { kMissionTable_0216, kMissionTable_0217, kMissionTable_0218, kMissionTable_0219, kMissionTable_0220, kMissionTable_0221 } },
    [0x0DU] = { { kMissionTable_0223, kMissionTable_0224, kMissionTable_0225, kMissionTable_0226, kMissionTable_0227, kMissionTable_0228 } },
    [0x0EU] = { { kMissionTable_0230, kMissionTable_0231, kMissionTable_0232, kMissionTable_0233, kMissionTable_0234, kMissionTable_0235 } },
    [0x10U] = { { kMissionTable_0237, kMissionTable_0238, kMissionTable_0239, kMissionTable_0240, kMissionTable_0241, kMissionTable_0242 } },
    [0x11U] = { { kMissionTable_0244, kMissionTable_0245, kMissionTable_0246, kMissionTable_0247, kMissionTable_0248, kMissionTable_0249 } },
    [0x14U] = { { kMissionTable_0251, kMissionTable_0252, kMissionTable_0253, kMissionTable_0254, kMissionTable_0255, kMissionTable_0256 } },
    [0x15U] = { { kMissionTable_0258, kMissionTable_0259, kMissionTable_0260, kMissionTable_0261, kMissionTable_0262, kMissionTable_0263 } },
    [0x18U] = { { kMissionTable_0265, kMissionTable_0266, kMissionTable_0267, kMissionTable_0268, kMissionTable_0269, kMissionTable_0270 } },
    [0x19U] = { { kMissionTable_0272, kMissionTable_0273, kMissionTable_0274, kMissionTable_0275, kMissionTable_0276, kMissionTable_0277 } },
    [0x1CU] = { { kMissionTable_0279, kMissionTable_0280, kMissionTable_0281, kMissionTable_0282, kMissionTable_0283, kMissionTable_0284 } },
    [0x1DU] = { { kMissionTable_0286, kMissionTable_0287, kMissionTable_0288, kMissionTable_0289, kMissionTable_0290, kMissionTable_0291 } },
    [0x1EU] = { { kMissionTable_0293, kMissionTable_0294, kMissionTable_0295, kMissionTable_0296, kMissionTable_0297, kMissionTable_0298 } },
    [0x1FU] = { { kMissionTable_0300, kMissionTable_0301, kMissionTable_0302, kMissionTable_0303, kMissionTable_0304, kMissionTable_0305 } },
    [0x20U] = { { kMissionTable_0307, kMissionTable_0308, kMissionTable_0309, kMissionTable_0310, kMissionTable_0311, kMissionTable_0312 } },
    [0x21U] = { { kMissionTable_0314, kMissionTable_0315, kMissionTable_0316, kMissionTable_0317, kMissionTable_0318, kMissionTable_0319 } },
    [0x22U] = { { kMissionTable_0321, kMissionTable_0322, kMissionTable_0323, kMissionTable_0324, kMissionTable_0325, kMissionTable_0326 } },
    [0x24U] = { { kMissionTable_0328, kMissionTable_0329, kMissionTable_0330, kMissionTable_0331, kMissionTable_0332, kMissionTable_0333 } },
    [0x26U] = { { kMissionTable_0335, kMissionTable_0336, kMissionTable_0337, kMissionTable_0338, kMissionTable_0339, kMissionTable_0340 } },
    [0x27U] = { { kMissionTable_0342, kMissionTable_0343, kMissionTable_0344, kMissionTable_0345, kMissionTable_0346, kMissionTable_0347 } },
    [0x28U] = { { kMissionTable_0349, kMissionTable_0350, kMissionTable_0351, kMissionTable_0352, kMissionTable_0353, kMissionTable_0354 } },
    [0x29U] = { { kMissionTable_0356, kMissionTable_0357, kMissionTable_0358, kMissionTable_0359, kMissionTable_0360, kMissionTable_0361 } },
    [0x2BU] = { { kMissionTable_0363, kMissionTable_0364, kMissionTable_0365, kMissionTable_0366, kMissionTable_0367, kMissionTable_0368 } },
    [0x2CU] = { { kMissionTable_0370, kMissionTable_0371, kMissionTable_0372, kMissionTable_0373, kMissionTable_0374, kMissionTable_0375 } },
    [0x2DU] = { { kMissionTable_0377, kMissionTable_0378, kMissionTable_0379, kMissionTable_0380, kMissionTable_0381, kMissionTable_0382 } },
    [0x2EU] = { { kMissionTable_0384, kMissionTable_0385, kMissionTable_0386, kMissionTable_0387, kMissionTable_0388, kMissionTable_0389 } },
    [0x2FU] = { { kMissionTable_0391, kMissionTable_0392, kMissionTable_0393, kMissionTable_0394, kMissionTable_0395, kMissionTable_0396 } },
    [0x30U] = { { kMissionTable_0398, kMissionTable_0399, kMissionTable_0400, kMissionTable_0401, kMissionTable_0402, kMissionTable_0403 } },
    [0x31U] = { { kMissionTable_0405, kMissionTable_0406, kMissionTable_0407, kMissionTable_0408, kMissionTable_0409, kMissionTable_0410 } },
    [0x32U] = { { kMissionTable_0412, kMissionTable_0413, kMissionTable_0414, kMissionTable_0415, kMissionTable_0416, kMissionTable_0417 } },
    [0x34U] = { { kMissionTable_0419, kMissionTable_0420, kMissionTable_0421, kMissionTable_0422, kMissionTable_0423, kMissionTable_0424 } },
    [0x35U] = { { kMissionTable_0426, kMissionTable_0427, kMissionTable_0428, kMissionTable_0429, kMissionTable_0430, kMissionTable_0431 } },
    [0x38U] = { { kMissionTable_0433, kMissionTable_0434, kMissionTable_0435, kMissionTable_0436, kMissionTable_0437, kMissionTable_0438 } },
    [0x39U] = { { kMissionTable_0440, kMissionTable_0441, kMissionTable_0442, kMissionTable_0443, kMissionTable_0444, kMissionTable_0445 } },
    [0x3AU] = { { kMissionTable_0447, kMissionTable_0448, kMissionTable_0449, kMissionTable_0450, kMissionTable_0451, kMissionTable_0452 } },
    [0x3CU] = { { kMissionTable_0454, kMissionTable_0455, kMissionTable_0456, kMissionTable_0457, kMissionTable_0458, kMissionTable_0459 } },
    [0x3DU] = { { kMissionTable_0461, kMissionTable_0462, kMissionTable_0463, kMissionTable_0464, kMissionTable_0465, kMissionTable_0466 } },
    [0x40U] = { { kMissionTable_0468, kMissionTable_0469, kMissionTable_0470, kMissionTable_0471, kMissionTable_0472, kMissionTable_0473 } },
    [0x41U] = { { kMissionTable_0475, kMissionTable_0476, kMissionTable_0477, kMissionTable_0478, kMissionTable_0479, kMissionTable_0480 } },
    [0x44U] = { { kMissionTable_0482, kMissionTable_0483, kMissionTable_0484, kMissionTable_0485, kMissionTable_0486, kMissionTable_0487 } },
};

static s32 MissionText_GetObjectiveLine(u8 mission_id, u32 line_index) {
    const void *label = kActorTable_0003;

    if ((u32)mission_id < MISSION_OBJECTIVE_TABLE_LIMIT) {
        const void *entry = sMissionObjectiveLines[mission_id].lines[line_index];

        if (entry != NULL) {
            label = entry;
        }
    }
    return (s32)(uintptr_t)label;
}

s32 MissionText_Update_0097(void *item_raw, void *screen_raw) {
    MissionTextMenuItem *item = item_raw;
    const MissionDialogueScreenView *screen = screen_raw;
    s32 group_id = ActorFx_Dispatch_0109(screen->state_24->primary_id_18);

    if (MissionText_Get_0036(group_id) != 0) {
        item->flags_08 |= MISSION_MENU_ITEM_ENABLED_FLAG;
    } else {
        item->flags_08 &= ~MISSION_MENU_ITEM_ENABLED_FLAG;
    }
    return 0;
}

s32 MissionText_Update_0098(void) {
    const void *render_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = render_raw;
    const void *entity_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
    const MissionPlayerEntityView *player_entity = entity_raw;
    MissionPasswordDataView password_data;

    MissionScript_Update_0181(&password_data, (s32)player_entity->level_id_587);
    MissionScript_Get_0180(&password_data, &gMissionState_0785);
    return 0;
}

s32 MissionText_Update_0099(void *item_raw) {
    MissionTextMenuItem *item = item_raw;
    const void *session_raw = gWorldState_0093;
    const MissionSessionStateView *session = session_raw;

    if (session->player_mode_19 == MISSION_PLAYER_MODE_COOP) {
        item->label_ptr_14 = kMissionTable_0546;
    } else {
        const void *render_raw = gRenderState_0108;
        const SwarmEntitySlot *entity_slot = render_raw;
        const void *entity_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
        const MissionPlayerEntityView *player_entity = entity_raw;

        if (player_entity->profile_570->character_id_32 == 0) {
            item->label_ptr_14 = kMissionTable_0544;
        } else {
            item->label_ptr_14 = kMissionTable_0545;
        }
    }
    return 0;
}

s32 MissionText_Update_0100(void *item_raw, void *screen_raw) {
    MissionTextMenuItem *item = item_raw;
    const MissionDialogueScreenView *screen = screen_raw;
    const void *rank_table_raw = kMissionTable_0678;
    const MissionRankLabelTable *rank_table = rank_table_raw;
    s32 rank_index = ActorSlot_Get_0056(screen->player_ctx_1c);

    item->label_ptr_14 = rank_table->labels[rank_index];
    return 0;
}

s32 MissionText_Update_0101(void *screen_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, screen) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying screen.
     */
    const MissionDialogueScreenView *screen = screen_raw;
    const MissionDialogueStateView *state = screen->state_24;

    MissionText_Dispatch_0034(
        state->primary_id_18,
        state->secondary_id_14,
        state->check_briefing_24);
    return 1;
}

s32 MissionText_Update_0102(void *item_raw, void *screen_raw) {
    MissionTextMenuItem *item = item_raw;
    const MissionDialogueScreenView *screen = screen_raw;

    if (ActorSlot_Get_0056(screen->player_ctx_1c) > 0) {
        item->label_ptr_14 = kMissionTable_0144;
    } else {
        item->label_ptr_14 = kActorTable_0003;
    }
    return 0;
}

s32 MissionText_Dispatch_0103(s32 item_addr, s32 screen_addr) {
    MissionTextMenuItem *item = (MissionTextMenuItem *)(uintptr_t)(u32)item_addr;
    const MissionDialogueScreenView *screen =
        (const MissionDialogueScreenView *)(uintptr_t)(u32)screen_addr;
    s32 rank_index = ActorSlot_Get_0056(screen->player_ctx_1c);

    switch (rank_index) {
        case 1:
            item->label_ptr_14 = &sMissionCheatCodeColdstar;
            break;
        case 2:
            item->label_ptr_14 = &sMissionCheatCodeTuttut;
            break;
        case 3:
            item->label_ptr_14 = &sMissionCheatCodeQuicksand;
            break;
        case 4:
            item->label_ptr_14 = &sMissionCheatCodeWarmfront;
            break;
        case 5:
            item->label_ptr_14 = &sMissionCheatCodeAztecs;
            break;
        default:
            item->label_ptr_14 = kActorTable_0003;
            break;
    }
    return 0;
}

s32 MissionText_Get_0104(u8 mission_id) {
    return MissionText_GetObjectiveLine(mission_id, 0U);
}

s32 MissionText_Get_0105(u8 mission_id) {
    return MissionText_GetObjectiveLine(mission_id, 1U);
}

s32 MissionText_Get_0106(u8 mission_id) {
    return MissionText_GetObjectiveLine(mission_id, 2U);
}

s32 MissionText_Get_0107(u8 mission_id) {
    return MissionText_GetObjectiveLine(mission_id, 3U);
}

s32 MissionText_Get_0108(u8 mission_id) {
    return MissionText_GetObjectiveLine(mission_id, 4U);
}

s32 MissionText_Get_0109(u8 mission_id) {
    return MissionText_GetObjectiveLine(mission_id, 5U);
}
