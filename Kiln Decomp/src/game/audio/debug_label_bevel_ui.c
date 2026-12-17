/* Player/AI debug label lookups, UI script stepper, HUD box/bevel RDP emitters, and digit/font setup. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "audio/debug_label_bevel_ui.h"

static const char *const kPlayerModeNames[] = {
    "CHEAT FLY ACTIVATED",
    "CHEAT FLY",
    "IDLE",
    "RUN",
    "JUMP UP",
    "JUMP",
    "SIDE STEP_UP",
    "SIDE STEP",
    "IDLE ON WATER",
    "SWIM ON WATER",
    "IDLE UNDERWATER",
    "SWIM UNDERWATER",
    "IDLE ANTI GRAV",
    "MOVE ANTI GRAV",
    "CLIMB",
    "GAMEOVER",
    "END DEATHMATCH",
    "END TEAMPLAY WAIT DEATHMATCH",
    "END_WAIT DEATHMATCH",
    "DEATH EXPLODE",
    "DEATH LAVA",
    "DEATH CROUCH",
    "DEATH DROWN",
    "DEATH FALL",
    "DEATH CLIMB",
    "DEATH HELIJET",
    "UNKNOWN MODE",
    "REGEN",
    "JUMP PAD",
    "RIDE ENEMY_IDLE",
    "RIDE ENEMY_MOVE",
    "IN VEHICLE",
    "CBORED",
    "END"
};

static const char *const kAiStateNames[] = {
    "Trigger  ",
    "Delay    ",
    "Start    ",
    "Slow     ",
    "Move     ",
    "MOVE 180 ",
    "Flee     ",
    "FLEE 180 ",
    "Evade:L  ",
    "Evade:R  ",
    "Idle     ",
    "InterIdle",
    "Alert    ",
    "Cover    ",
    "Melee    ",
    "LeapAtt  ",
    "Dart     ",
    "Weapon   ",
    "Projectle",
    "Combo    ",
    "ComboEnd ",
    "Pickup   ",
    "Drop     ",
    "TeleOut  ",
    "TeleIn   ",
    "Cloaked  ",
    "Summoning",
    "Regen    ",
    "Puffed   ",
    "Explode  ",
    "Fall     ",
    "Getup    ",
    "Blind    ",
    "Shocked  ",
    "Bored!   ",
    "Clunked  ",
    "Gen Hurt ",
    "Left Arm ",
    "Right Arm",
    "Land-Air ",
    "Land-H2O ",
    "Air-Land ",
    "Air-H2O  ",
    "H2O-Land ",
    "Air-H2O  ",
    "RideIdle ",
    "RideMove ",
    "RideAtt  ",
    "FlyIdle  ",
    "FlyMove  ",
    "JP_Idle  ",
    "JP_Play  ",
    "Feign    ",
    "Death    ",
    "ExDeath1 ",
    "ExDeath  ",
    "PFMDeath ",
    "Headless ",
    "LArmless ",
    "RArmLess ",
    "Hole     ",
    "Melt     ",
    "Nuked    ",
    "T-Idle   ",
    "T-Fire   ",
    "T-Death  ",
    "H-Idle   ",
    "H-Follow ",
    "H-Escape ",
    "H-Rescued",
    "?????????",
    "?????????",
    "?????????"
};

/**
 * Writes one 64-bit RDP command word pair and advances the display-list cursor.
 */
static void AudioMix_EmitRdpCommand(AudioRdpCommand **cursor, u32 w0, u32 w1) {
    AudioRdpCommand *cmd = *cursor;

    cmd->w0 = w0;
    cmd->w1 = w1;
    *cursor = cmd + 1;
}

/**
 * Packs 8-bit RGBA components into a 32-bit color word.
 */
static u32 AudioMix_PackRgba(u32 r, u32 g, u32 b, u32 a) {
    return ((r & 0xFFU) << 24) | ((g & 0xFFU) << 16) | ((b & 0xFFU) << 8) | (a & 0xFFU);
}

/**
 * Clamps a screen coordinate to >= 0 and masks it to the 10-bit RDP fillrect range.
 */
static u32 AudioMix_ClampRdpCoord(s32 coord) {
    if (coord < 0) {
        return 0U;
    }
    return (u32)coord & AUDIO_RDP_COORD_MASK;
}

/**
 * Appends one RDP FILLRECT command for the rectangle (xl, yl)-(xh, yh).
 */
static void AudioMix_EmitFillRect(AudioRdpCommand **cursor, s32 xl, s32 yl, s32 xh, s32 yh) {
    u32 w0 = AUDIO_RDP_CMD_FILLRECT |
             (AudioMix_ClampRdpCoord(xh) << AUDIO_RDP_COORD_X_SHIFT) |
             (AudioMix_ClampRdpCoord(yh) << AUDIO_RDP_COORD_Y_SHIFT);
    u32 w1 = (AudioMix_ClampRdpCoord(xl) << AUDIO_RDP_COORD_X_SHIFT) |
             (AudioMix_ClampRdpCoord(yl) << AUDIO_RDP_COORD_Y_SHIFT);

    AudioMix_EmitRdpCommand(cursor, w0, w1);
}

/**
 * Emits a PIPESYNC, SETPRIMCOLOR, and FILLRECT triplet into the display list.
 */
static void AudioMix_EmitColoredRect(AudioRdpCommand **cursor, s32 xl, s32 yl, s32 xh, s32 yh, u32 rgba) {
    AudioMix_EmitRdpCommand(cursor, AUDIO_RDP_CMD_PIPESYNC, 0U);
    AudioMix_EmitRdpCommand(cursor, AUDIO_RDP_CMD_SETPRIMCOLOR_FULL, rgba);
    AudioMix_EmitFillRect(cursor, xl, yl, xh, yh);
}

/**
 * Executes one bytecode command from a UI script element, returning TRUE to continue fetching.
 */
static s32 AudioMix_StepUiScriptCommand(AudioUiScriptElem *elem) {
    const s32 *pc = elem->script_pc;
    s32 opcode;
    s32 steps;

    if (pc == NULL) {
        elem->state = AUDIO_UI_STATE_STOPPED;
        return FALSE;
    }

    opcode = *pc++;
    elem->script_pc = pc;

    switch (opcode) {
        case AUDIO_UI_OP_SET_POS:
            elem->pos_x = (f32)pc[0];
            elem->pos_y = (f32)pc[1];
            elem->script_pc = pc + 2;
            return TRUE;

        case AUDIO_UI_OP_DELAY:
            elem->state = AUDIO_UI_STATE_DELAY;
            elem->delay_counter = pc[0];
            elem->script_pc = pc + 1;
            return FALSE;

        case AUDIO_UI_OP_LERP_TO:
            elem->active = 1;
            elem->state = AUDIO_UI_STATE_LERP;
            elem->target_x = (f32)pc[0];
            elem->target_y = (f32)pc[1];
            steps = pc[2];
            elem->script_pc = pc + 3;
            elem->lerp_rate = (f32)(1.0 / (f64)(f32)steps);
            return FALSE;

        case AUDIO_UI_OP_ACCEL_Y:
            elem->active = 1;
            elem->state = AUDIO_UI_STATE_MOVE_Y;
            elem->vel_y = 0.0f;
            elem->accel_y = (f32)((f64)(f32)pc[0] * AUDIO_UI_Q16_SCALE);
            elem->script_pc = pc + 1;
            return FALSE;

        case AUDIO_UI_OP_ACCEL_X:
            elem->active = 1;
            elem->state = AUDIO_UI_STATE_MOVE_X;
            elem->vel_x = 0.0f;
            elem->accel_x = (f32)((f64)(f32)pc[0] * AUDIO_UI_Q16_SCALE);
            elem->script_pc = pc + 1;
            return FALSE;

        case AUDIO_UI_OP_END:
            elem->state = AUDIO_UI_STATE_DONE;
            elem->script_pc = NULL;
            return FALSE;

        default:
            elem->state = AUDIO_UI_STATE_STOPPED;
            elem->script_pc = NULL;
            return FALSE;
    }
}

s32 AudioMix_Get_0033(s32 mode_index) {
    if ((u32)mode_index >= ARRAY_COUNT(kPlayerModeNames)) {
        return (s32)(uintptr_t)"UNKNOWN MODE";
    }
    return (s32)(uintptr_t)kPlayerModeNames[mode_index];
}

s32 AudioMix_Get_0034(s32 state_index) {
    if ((u32)state_index >= ARRAY_COUNT(kAiStateNames)) {
        return (s32)(uintptr_t)"?????????";
    }
    return (s32)(uintptr_t)kAiStateNames[state_index];
}

s32 AudioMix_Calc_0035(s32 elem_addr) {
    AudioUiScriptElem *elem = (AudioUiScriptElem *)(uintptr_t)(u32)elem_addr;
    void *width_raw = kAnimTable_0016;
    const s32 *screen_width = width_raw;
    void *height_raw = kAnimTable_0017;
    const s32 *screen_height = height_raw;
    s32 limit_x = *screen_width + AUDIO_UI_OFFSCREEN_MARGIN;
    s32 limit_y = *screen_height + AUDIO_UI_OFFSCREEN_MARGIN;
    s32 fetch_next = TRUE;

    while (fetch_next) {
        fetch_next = FALSE;

        switch (elem->state) {
            case AUDIO_UI_STATE_FETCH:
                fetch_next = AudioMix_StepUiScriptCommand(elem);
                break;

            case AUDIO_UI_STATE_DELAY: {
                s32 prev_count = elem->delay_counter;

                elem->delay_counter = prev_count - 1;
                if (prev_count <= 0) {
                    fetch_next = TRUE;
                }
                break;
            }

            case AUDIO_UI_STATE_LERP: {
                f32 dx = (elem->target_x - elem->pos_x) * elem->lerp_rate;
                f32 dy = (elem->target_y - elem->pos_y) * elem->lerp_rate;
                f32 abs_dx = (dx < 0.0f) ? -dx : dx;
                f32 abs_dy = (dy < 0.0f) ? -dy : dy;

                elem->pos_x += dx;
                elem->pos_y += dy;
                if (((f64)abs_dx < AUDIO_UI_LERP_EPSILON) && ((f64)abs_dy < AUDIO_UI_LERP_EPSILON)) {
                    elem->pos_x = elem->target_x;
                    elem->pos_y = elem->target_y;
                    fetch_next = TRUE;
                }
                break;
            }

            case AUDIO_UI_STATE_MOVE_Y:
                elem->pos_y += elem->vel_y;
                elem->vel_y += elem->accel_y;
                if (((f32)limit_y < elem->pos_y) || (elem->pos_y < AUDIO_UI_OFFSCREEN_MIN)) {
                    elem->active = 0;
                    fetch_next = TRUE;
                }
                break;

            case AUDIO_UI_STATE_MOVE_X:
                elem->pos_x += elem->vel_x;
                elem->vel_x += elem->accel_x;
                if (((f32)limit_x < elem->pos_x) || (elem->pos_x < AUDIO_UI_OFFSCREEN_MIN)) {
                    elem->active = 0;
                    fetch_next = TRUE;
                }
                break;

            default:
                break;
        }

        if (fetch_next) {
            elem->state = AUDIO_UI_STATE_FETCH;
        }
    }

    return 0;
}

void AudioMix_Get_0036(s32 x0, s32 y0, s32 x1, s32 y1, s32 thickness, u8 r, u8 g, u8 b, u8 a) {
    AudioRdpCommand *dl_start = (AudioRdpCommand *)(uintptr_t)gBootState_0044;
    AudioRdpCommand *dl_cursor = dl_start;

    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_PIPESYNC, 0U);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_SETPRIMCOLOR_FULL, AudioMix_PackRgba(r, g, b, a));
    AudioMix_EmitFillRect(&dl_cursor, x0, y0, x1, y0 + thickness);
    AudioMix_EmitFillRect(&dl_cursor, x0, y1 - thickness, x1, y1);
    AudioMix_EmitFillRect(&dl_cursor, x0, y0 + thickness, x0 + thickness, y1 - thickness);
    AudioMix_EmitFillRect(&dl_cursor, x1 - thickness, y0 + thickness, x1, y1 - thickness);

    gBootState_0044 += (u32)((dl_cursor - dl_start) * (s32)sizeof(AudioRdpCommand));
}

void AudioMix_Get_0037(s32 x0, s32 y0, s32 x1, s32 y1, s32 thickness, s32 bevel_inverted,
                       u8 r, u8 g, u8 b, u8 a) {
    AudioRdpCommand *dl_start = (AudioRdpCommand *)(uintptr_t)gBootState_0044;
    AudioRdpCommand *dl_cursor = dl_start;
    u32 base_rgba = AudioMix_PackRgba(r, g, b, a);
    u32 dark_rgba = AudioMix_PackRgba((u32)r >> 1, (u32)g >> 1, (u32)b >> 1, a);
    u32 light_rgba = AudioMix_PackRgba((u32)r << 1, (u32)g << 1, (u32)b << 1, a);
    u32 edge1_rgba = (bevel_inverted != 0) ? dark_rgba : light_rgba;
    u32 edge2_rgba = (bevel_inverted != 0) ? light_rgba : dark_rgba;

    AudioMix_EmitColoredRect(&dl_cursor, x0, y0, x1, y1, base_rgba);
    AudioMix_EmitColoredRect(&dl_cursor, x0, y0, x1, y0 + thickness, edge1_rgba);
    AudioMix_EmitColoredRect(&dl_cursor, x1 - thickness, y0, x1, y1, edge1_rgba);
    AudioMix_EmitColoredRect(&dl_cursor, x0, y1 - thickness, x1, y1, edge2_rgba);
    AudioMix_EmitColoredRect(&dl_cursor, x0, y0, x0 + thickness, y1, edge2_rgba);

    gBootState_0044 += (u32)((dl_cursor - dl_start) * (s32)sizeof(AudioRdpCommand));
}

void AudioMix_Update_0038(s32 value, f32 pos_x, f32 pos_y, f32 scale_x, f32 scale_y,
                          s32 color_flags, s32 right_align, s32 min_digits) {
    void *font_handle = RenderSet_Update_0033(gSceneRegistry,
                                              AUDIO_DIGIT_FONT_BANK,
                                              AUDIO_DIGIT_FONT_FLAGS,
                                              1);
    s32 digits[AUDIO_DIGIT_MAX_PLACES];
    s32 rem;
    s32 top_digit;
    s32 idx;
    s16 draw_y;

    if (font_handle == NULL) {
        return;
    }

    if (value < 0) {
        if ((u32)value == 0x80000000U) {
            Boot_Update_0015(0, font_handle);
            return;
        }
        value = -value;
    }

    digits[3] = (s32)((f64)value * 0.001);
    rem = value - (digits[3] * 1000);
    digits[2] = (s32)((f64)rem * 0.01);
    rem -= digits[2] * 100;
    digits[1] = (s32)((f64)rem * 0.1);
    digits[0] = rem - (digits[1] * 10);

    top_digit = 3;
    if (digits[3] == 0) {
        top_digit = 2;
        if (digits[2] == 0) {
            top_digit = (digits[1] != 0) ? 1 : 0;
        }
    }
    if (top_digit < (min_digits - 1)) {
        top_digit = min_digits - 1;
    }

    draw_y = (s16)(s32)pos_y;
    for (idx = top_digit; idx >= 0; idx--) {
        s32 digit_slot = (right_align != 0) ? (top_digit - idx) : idx;
        s32 digit = ((u32)digit_slot < AUDIO_DIGIT_MAX_PLACES) ? digits[digit_slot] : digits[0];
        f32 advance_factor = (digit == 1) ? AUDIO_DIGIT_ADVANCE_ONE : AUDIO_DIGIT_ADVANCE_DEFAULT;
        f32 step_x = advance_factor * (scale_x * AUDIO_DIGIT_ADVANCE_BASE);

        if (right_align != 0) {
            pos_x -= step_x;
        }
        if ((u32)digit < AUDIO_DIGIT_RADIX) {
            Ai_Update_0013(font_handle, digit, (s16)(s32)pos_x, draw_y, scale_x, scale_y, color_flags);
        }
        if (right_align == 0) {
            pos_x += step_x;
        }
    }

    Boot_Update_0015(0, font_handle);
}

void AudioMix_Update_0039(void) {
    s32 texture_addr = Ai_Get_0036();
    AudioRdpCommand *dl_start;
    AudioRdpCommand *dl_cursor;
    void *state_raw = gAudioState_0021;
    AudioTextDisplayState *text_state = state_raw;

    if (texture_addr == 0) {
        return;
    }

    dl_start = (AudioRdpCommand *)(uintptr_t)gBootState_0044;
    dl_cursor = dl_start;
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_PIPESYNC, 0U);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_SETOTHERMODE_H_TEX, AUDIO_RDP_OTHERMODE_TEX_VAL);
    gBootState_0044 += (u32)((dl_cursor - dl_start) * (s32)sizeof(AudioRdpCommand));

    Boot_Get_0062(0x1A);
    Boot_Get_0063(0x15);

    gAudioState_0018 = 0;
    gAudioState_0016 = 0;

    dl_start = (AudioRdpCommand *)(uintptr_t)gBootState_0044;
    dl_cursor = dl_start;
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_SP_CMD_TEXTURE, AUDIO_SP_TEXTURE_HALF_SCALE);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_SETOTHERMODE_H_CYC, 0U);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_SETOTHERMODE_H_LUT, 0U);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_SETOTHERMODE_H_TF, AUDIO_RDP_OTHERMODE_TF_VAL);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_SETTIMG_I16, (u32)texture_addr);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_SETTILE_I16, AUDIO_FONT_TILE_LOAD_FLAG);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_LOADSYNC, 0U);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_LOADBLOCK, AUDIO_FONT_LOADBLOCK_VAL);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_PIPESYNC, 0U);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_SETTILE_I4_TMEM100, 0U);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_SETTILESIZE, AUDIO_FONT_TILESIZE_TILE0);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_SETTILE_I4_TMEM0, AUDIO_FONT_TILE1_MASK);
    AudioMix_EmitRdpCommand(&dl_cursor, AUDIO_RDP_CMD_SETTILESIZE, AUDIO_FONT_TILESIZE_TILE1);
    gBootState_0044 += (u32)((dl_cursor - dl_start) * (s32)sizeof(AudioRdpCommand));

    Ai_Get_0029(0xC8, 0xC8, 0x8A, 0x56, 0x47, 0x2F);
    Ai_Get_0030(1.0f, 1.0f);

    text_state->mode_x = 2;
    text_state->mode_y = 2;
}
