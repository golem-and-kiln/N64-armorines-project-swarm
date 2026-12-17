#ifndef AUDIO_DEBUG_LABEL_BEVEL_UI_H
#define AUDIO_DEBUG_LABEL_BEVEL_UI_H

#include "common.h"

/* N64 RDP 64-bit display list command packet. */
typedef struct AudioRdpCommand {
    u32 w0;
    u32 w1;
} AudioRdpCommand;

STATIC_ASSERT(sizeof(AudioRdpCommand) == 0x08U, "AudioRdpCommand size mismatch");

/* Text overlay display mode pair stored at gAudioState_0021. */
typedef struct AudioTextDisplayState {
    s32 mode_x;
    s32 mode_y;
} AudioTextDisplayState;

STATIC_ASSERT(sizeof(AudioTextDisplayState) == 0x08U, "AudioTextDisplayState size mismatch");

/* Execution states for AudioMix_Calc_0035 UI script elements. */
typedef enum AudioUiScriptState {
    AUDIO_UI_STATE_DONE = 0,
    AUDIO_UI_STATE_STOPPED = 1,
    AUDIO_UI_STATE_FETCH = 2,
    AUDIO_UI_STATE_DELAY = 3,
    AUDIO_UI_STATE_LERP = 4,
    AUDIO_UI_STATE_MOVE_Y = 5,
    AUDIO_UI_STATE_MOVE_X = 6
} AudioUiScriptState;

/* Bytecode opcodes consumed by AudioMix_Calc_0035. */
typedef enum AudioUiScriptOpcode {
    AUDIO_UI_OP_SET_POS = 1,
    AUDIO_UI_OP_DELAY = 2,
    AUDIO_UI_OP_LERP_TO = 3,
    AUDIO_UI_OP_ACCEL_Y = 4,
    AUDIO_UI_OP_ACCEL_X = 5,
    AUDIO_UI_OP_END = 6
} AudioUiScriptOpcode;

/* Script-driven HUD/UI element state block updated by AudioMix_Calc_0035. */
typedef struct AudioUiScriptElem {
    s32 active;             /* 0x00: non-zero while element is active/visible */
    const s32 *script_pc;   /* 0x04: script bytecode word stream cursor */
    s32 state;              /* 0x08: current AudioUiScriptState */
    s32 delay_counter;      /* 0x0C: remaining delay frames in AUDIO_UI_STATE_DELAY */
    f32 pos_x;              /* 0x10: current X position */
    f32 pos_y;              /* 0x14: current Y position */
    f32 target_x;           /* 0x18: target X position for interpolation */
    f32 target_y;           /* 0x1C: target Y position for interpolation */
    f32 vel_x;              /* 0x20: horizontal velocity */
    f32 vel_y;              /* 0x24: vertical velocity */
    f32 accel_x;            /* 0x28: horizontal acceleration */
    f32 accel_y;            /* 0x2C: vertical acceleration */
    f32 lerp_rate;          /* 0x30: reciprocal step rate for interpolation */
} AudioUiScriptElem;

/* UI script bounds and numerical constants. */
#define AUDIO_UI_OFFSCREEN_MARGIN    0x60
#define AUDIO_UI_OFFSCREEN_MIN       (-90.0f)
#define AUDIO_UI_Q16_SCALE           1.52587890625e-05
#define AUDIO_UI_LERP_EPSILON        0.25

/* Digit formatting and font spacing constants for AudioMix_Update_0038. */
#define AUDIO_DIGIT_FONT_BANK        4
#define AUDIO_DIGIT_FONT_FLAGS       0x10
#define AUDIO_DIGIT_MAX_PLACES       4
#define AUDIO_DIGIT_RADIX            10U
#define AUDIO_DIGIT_ADVANCE_BASE     13.0f
#define AUDIO_DIGIT_ADVANCE_ONE      0.7f
#define AUDIO_DIGIT_ADVANCE_DEFAULT  1.0f

/* RDP/SP command encodings used by AudioMix_Get_0036, AudioMix_Get_0037, and AudioMix_Update_0039. */
#define AUDIO_SP_CMD_TEXTURE             0xD7000002U
#define AUDIO_SP_TEXTURE_HALF_SCALE      0x80008000U
#define AUDIO_RDP_CMD_SETOTHERMODE_H_TEX 0xE3000A01U
#define AUDIO_RDP_OTHERMODE_TEX_VAL      0x00100000U
#define AUDIO_RDP_CMD_SETOTHERMODE_H_CYC 0xE3001001U
#define AUDIO_RDP_CMD_SETOTHERMODE_H_LUT 0xE3000C00U
#define AUDIO_RDP_CMD_SETOTHERMODE_H_TF  0xE3001201U
#define AUDIO_RDP_OTHERMODE_TF_VAL       0x00002000U
#define AUDIO_RDP_CMD_LOADSYNC           0xE6000000U
#define AUDIO_RDP_CMD_PIPESYNC           0xE7000000U
#define AUDIO_RDP_CMD_SETTILESIZE        0xF2000000U
#define AUDIO_RDP_CMD_LOADBLOCK          0xF3000000U
#define AUDIO_RDP_CMD_SETTILE_I4_TMEM0   0xF5800000U
#define AUDIO_RDP_CMD_SETTILE_I4_TMEM100 0xF5800400U
#define AUDIO_RDP_CMD_SETTILE_I16        0xF5900000U
#define AUDIO_RDP_CMD_FILLRECT           0xF6000000U
#define AUDIO_RDP_CMD_SETPRIMCOLOR_FULL  0xFA00FFFFU
#define AUDIO_RDP_CMD_SETTIMG_I16        0xFD900000U

#define AUDIO_RDP_COORD_MASK             0x3FFU
#define AUDIO_RDP_COORD_X_SHIFT          14U
#define AUDIO_RDP_COORD_Y_SHIFT          2U

#define AUDIO_FONT_TILE_LOAD_FLAG        0x07000000U
#define AUDIO_FONT_LOADBLOCK_VAL         0x0708F800U
#define AUDIO_FONT_TILESIZE_TILE0        0x0005C05CU
#define AUDIO_FONT_TILE1_MASK            0x01000000U
#define AUDIO_FONT_TILESIZE_TILE1        0x0103C03CU

#endif /* AUDIO_DEBUG_LABEL_BEVEL_UI_H */
