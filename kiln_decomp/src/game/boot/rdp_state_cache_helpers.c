/* RDP display-list state-cache helpers for combine mode, othermode-L, and font tile setup. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "boot/rdp_state_cache_helpers.h"

#define BOOT_COMBINE_DUAL_PASS_MODE  0x1E
#define BOOT_RDP_COMBINE_PASS1_HI    0xFCFFFFFFU
#define BOOT_RDP_COMBINE_PASS1_LO    0xFFFDFCFEU

#define BOOT_RDP_CMD_SETOTHERMODE_L  0xE200001CU
#define BOOT_RDP_CMD_SETTIMG_I16     0xFD900000U
#define BOOT_RDP_CMD_SETTILE_LOAD    0xF5900000U
#define BOOT_RDP_TILE_LOAD_PARAMS    0x07080200U
#define BOOT_RDP_CMD_LOADSYNC        0xE6000000U
#define BOOT_RDP_CMD_LOADBLOCK       0xF3000000U
#define BOOT_RDP_LOADBLOCK_16X16     0x0707F400U
#define BOOT_RDP_CMD_PIPESYNC        0xE7000000U
#define BOOT_RDP_CMD_SETTILE_I4      0xF5880400U
#define BOOT_RDP_TILE_RENDER_PARAMS  0x00080200U
#define BOOT_RDP_CMD_SETTILESIZE     0xF2000000U
#define BOOT_RDP_TILESIZE_16X16      0x0003C03CU
#define BOOT_RDP_CMD_SETPRIMCOLOR    0xFA000000U
#define BOOT_RDP_CMD_MTX_LOAD        0xDA380003U
#define BOOT_RDP_CMD_DL_PUSH         0xDE000000U

static const BootRdpCommand kBootCombineCommands[43] = {
    { 0xFC30C3FFU, 0x5FFEFE38U },
    { 0xFC30C3FFU, 0x5F16FE3FU },
    { 0xFC3097FFU, 0x5FFEFE38U },
    { 0xFC30C204U, 0x5FFEFFF8U },
    { 0xFC309604U, 0x5FFEFFF8U },
    { 0xFC26A1FFU, 0x1FFC923CU },
    { 0xFCFF97FFU, 0xFFFCFE38U },
    { 0xFCFF97FFU, 0xFF14FE3FU },
    { 0xFCFF96ACU, 0xF0FCFE38U },
    { 0xFCFF96A4U, 0xF0FCFE38U },
    { 0xFCFF97FFU, 0xFF14FF7FU },
    { 0xFCFF96ACU, 0xF00CFE3FU },
    { 0xFC26A004U, 0x1FFC93FCU },
    { 0xFC1217FFU, 0xFFFFFE38U },
    { 0xFC1217FFU, 0xFF17FE3FU },
    { 0xFC1216ACU, 0xF0FFFE38U },
    { 0xFC1217FFU, 0xFF17FF7FU },
    { 0xFC1216ACU, 0xF00FFE3FU },
    { 0xFCFFFFFFU, 0xFFFDF638U },
    { 0xFC327FFFU, 0xFFFFF638U },
    { 0xFC327FFFU, 0xFF17F63FU },
    { 0xFC327EACU, 0xF0FFF638U },
    { 0xFCFFFEA4U, 0xF0FDF638U },
    { 0xFC327FFFU, 0xFF17F77FU },
    { 0xFCFF97FFU, 0xFF2CFE7FU },
    { 0xFCFFFFFFU, 0xFFFDF6FBU },
    { 0xFC511BFFU, 0x3FFDFE38U },
    { 0xFC12ABFFU, 0xFFFFFE38U },
    { 0xFCFFFFFFU, 0xFFFE793CU },
    { 0xFC309661U, 0x552EFF7FU },
    { 0xFCFFFFFFU, 0xFFFEFD7EU },
    { 0xFCFFFFFFU, 0xFFFEFD7EU },
    { 0xFC50C2A1U, 0x44867F3FU },
    { 0xFC127E24U, 0xFFFFF9FCU },
    { 0xFCFF97FFU, 0xFFFFFE38U },
    { 0xFC26FE60U, 0x15FCF778U },
    { 0xFC322007U, 0xF5FF937BU },
    { 0xFC522067U, 0xF0FF923BU },
    { 0xFCFF97FFU, 0xFFFF7E38U },
    { 0xFCFF99FFU, 0xFFFF7E38U },
    { 0xFC121824U, 0xFF33FFFFU },
    { 0xFC30C261U, 0x5586FF7FU },
    { 0xFC12AAE6U, 0xFFFFFE38U },
};

static const BootOtherModeDesc kBootOtherModeDescs[31] = {
    { 0x0C184A50U, 0x0C1849D8U, BOOT_FLAG_NONE },
    { 0x00104A50U, 0x001049D8U, BOOT_FLAG_TABLE_17 },
    { 0x0C184A50U, 0x0C184A50U, BOOT_FLAG_NONE },
    { 0x0C184B50U, 0x0C184B50U, BOOT_FLAG_NONE },
    { 0x00104E50U, 0x00104DD8U, BOOT_FLAG_TABLE_17 },
    { 0x001041F0U, 0x001041F8U, BOOT_FLAG_TABLE_17 },
    { 0x00113078U, 0x00113078U, BOOT_FLAG_TABLE_17 },
    { 0x00112E10U, 0x00112E10U, BOOT_FLAG_TABLE_17 },
    { 0x00112478U, 0x00112478U, BOOT_FLAG_TABLE_17 },
    { 0x00112438U, 0x00112438U, BOOT_FLAG_TABLE_17 },
    { 0x00112230U, 0x00112078U, BOOT_FLAG_TABLE_17 },
    { 0x00112038U, 0x00112038U, BOOT_FLAG_TABLE_17 },
    { 0x004045D0U, 0x005045D8U, BOOT_FLAG_NONE },
    { 0x00504B50U, 0x00504B50U, BOOT_FLAG_NONE },
    { 0x00504A50U, 0x005049D8U, BOOT_FLAG_NONE },
    { 0x00504E50U, 0x00504E50U, BOOT_FLAG_NONE },
    { 0x00504B53U, 0x00504B53U, BOOT_FLAG_NONE },
    { 0x00553078U, 0x00553078U, BOOT_FLAG_NONE },
    { 0x0F0A7008U, 0x00553048U, BOOT_FLAG_NONE },
    { 0x00504340U, 0x00504340U, BOOT_FLAG_NONE },
    { 0x00000000U, 0x00000000U, BOOT_FLAG_NONE },
    { 0x00504240U, 0x00504240U, BOOT_FLAG_NONE },
    { 0x0FA54040U, 0x0FA54040U, BOOT_FLAG_NONE },
    { 0x00104B50U, 0x00104B50U, BOOT_FLAG_TABLE_17 },
    { 0x00104E50U, 0x00104E50U, BOOT_FLAG_TABLE_17 },
    { 0x0C184240U, 0x0C184240U, BOOT_FLAG_NONE },
    { 0x0C184340U, 0x0C184340U, BOOT_FLAG_NONE },
    { 0x0F0A4000U, 0x0F0A4000U, BOOT_FLAG_NONE },
    { 0x00507040U, 0x00507048U, BOOT_FLAG_NONE },
    { 0x00104F50U, 0x00104F50U, BOOT_FLAG_TABLE_17 },
    { 0x00104F50U, 0x00104F50U, BOOT_FLAG_TABLE_16 },
};

static void Boot_EmitRdpCommand(u32 w0, u32 w1) {
    BootRdpCommand *cmd = (BootRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static u32 Boot_ReadFlagWord(void *table_ptr) {
    const BootFlagWord *word = table_ptr;

    return word->value;
}

void Boot_Get_0062(s32 combine_mode) {
    if (gStageClearIndexB == combine_mode) {
        return;
    }
    gStageClearIndexB = combine_mode;
    if ((u32)combine_mode >= ARRAY_COUNT(kBootCombineCommands)) {
        return;
    }

    if (combine_mode == BOOT_COMBINE_DUAL_PASS_MODE) {
        Boot_EmitRdpCommand(BOOT_RDP_COMBINE_PASS1_HI, BOOT_RDP_COMBINE_PASS1_LO);
    }
    Boot_EmitRdpCommand(kBootCombineCommands[combine_mode].w0,
                        kBootCombineCommands[combine_mode].w1);
}

s32 Boot_Get_0063(s32 other_mode) {
    const BootOtherModeDesc *desc;
    u32 mode_lo;
    u32 extra_flags = 0U;

    if (gStageClearIndexA == other_mode) {
        return 0;
    }
    gStageClearIndexA = other_mode;
    if ((u32)other_mode >= ARRAY_COUNT(kBootOtherModeDescs)) {
        return 1;
    }

    desc = &kBootOtherModeDescs[other_mode];
    mode_lo = (Boot_ReadFlagWord(kBootTable_0012) != 0U) ? desc->alt_bits : desc->base_bits;
    if (desc->flag_source == BOOT_FLAG_TABLE_17) {
        extra_flags = Boot_ReadFlagWord(kBootTable_0017);
    } else if (desc->flag_source == BOOT_FLAG_TABLE_16) {
        extra_flags = Boot_ReadFlagWord(kBootTable_0016);
    }

    Boot_EmitRdpCommand(BOOT_RDP_CMD_SETOTHERMODE_L, extra_flags | mode_lo);
    return 1;
}

void Boot_Update_0064(s32 matrix_addr, s32 use_alt_dl, s32 alpha) {
    u32 dl_target;

    Boot_EmitRdpCommand(BOOT_RDP_CMD_SETTIMG_I16, (u32)(uintptr_t)kBootTable_0009);
    Boot_EmitRdpCommand(BOOT_RDP_CMD_SETTILE_LOAD, BOOT_RDP_TILE_LOAD_PARAMS);
    Boot_EmitRdpCommand(BOOT_RDP_CMD_LOADSYNC, 0U);
    Boot_EmitRdpCommand(BOOT_RDP_CMD_LOADBLOCK, BOOT_RDP_LOADBLOCK_16X16);
    Boot_EmitRdpCommand(BOOT_RDP_CMD_PIPESYNC, 0U);
    Boot_EmitRdpCommand(BOOT_RDP_CMD_SETTILE_I4, BOOT_RDP_TILE_RENDER_PARAMS);
    Boot_EmitRdpCommand(BOOT_RDP_CMD_SETTILESIZE, BOOT_RDP_TILESIZE_16X16);
    Boot_EmitRdpCommand(BOOT_RDP_CMD_SETPRIMCOLOR, (u32)alpha | ~0xFFU);
    Boot_EmitRdpCommand(BOOT_RDP_CMD_MTX_LOAD, (u32)matrix_addr);

    dl_target = (use_alt_dl != 0) ? (u32)(uintptr_t)kBootTable_0007
                                  : (u32)(uintptr_t)kBootTable_0006;
    Boot_EmitRdpCommand(BOOT_RDP_CMD_DL_PUSH, dl_target);

    gStageClearIndexA = -1;
    gStageClearIndexB = -1;
    Boot_Step_0061();
}
