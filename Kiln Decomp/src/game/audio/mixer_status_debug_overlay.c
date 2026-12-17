/* Descriptor field accessors, HUD status meter update, script cost evaluator, and debug text overlay. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "audio/mixer_status_debug_overlay.h"

s16 AudioMix_Stub_0016(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return desc->delay_frames;
}

s8 AudioMix_Stub_0017(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return desc->priority;
}

s8 AudioMix_Stub_0018(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return desc->play_chance;
}

s16 AudioMix_Stub_0019(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return desc->vol_env_id;
}

s16 AudioMix_Stub_0020(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return desc->pitch_env_id;
}

u32 AudioMix_Stub_0021(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return (u32)desc->packed_flags >> AUDIO_ITEM_FLAG_UPPER_SHIFT;
}

s8 AudioMix_Stub_0022(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return desc->reverb_mix;
}

s8 AudioMix_Stub_0023(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return desc->volume;
}

s16 AudioMix_Stub_0024(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return desc->pitch_cents;
}

s32 AudioMix_Stub_0025(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return (s32)(desc->packed_flags & AUDIO_ITEM_FLAG_LOWER_MASK);
}

s16 AudioMix_Stub_0026(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return desc->pitch_var_a;
}

s16 AudioMix_Stub_0027(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return desc->pitch_var_b;
}

s16 AudioMix_Get_0028(void *desc_ptr) {
    const AudioMixItemDesc *desc = desc_ptr;

    return desc->pan_env_id;
}

void AudioMix_Update_0029(void *panel_ptr, s32 mode) {
    AudioHudPanel *panel = panel_ptr;
    void *world_raw = gWorldState_0097;
    const s32 *world_mode = world_raw;
    void *width_raw = kAnimTable_0016;
    const s32 *screen_width = width_raw;
    void *height_raw = kAnimTable_0017;
    const s32 *screen_height = height_raw;
    s32 bar_width = 0;
    s32 bar_height = 0;
    AudioHudChannel *channel;
    f32 target_value;
    s32 color_r;
    s32 color_g;
    s32 y_offset;
    s32 draw_x;
    s32 draw_y;
    s32 bar_x;
    s32 bar_end_x;
    u8 alpha_byte;
    u8 bar_alpha;

    if ((CoreCmd_Calc_0019() != 0) || (gRenderState_0106 != 0) || (*world_mode != AUDIO_WORLD_MODE_ACTIVE)) {
        return;
    }

    Ai_Update_0025(AUDIO_HUD_ICON_ID, 0, &bar_width, &bar_height);
    if ((bar_width == 0) || (bar_height == 0)) {
        return;
    }

    if (mode == AUDIO_HUD_MODE_PRIMARY) {
        channel = &panel->primary;
        color_r = 0x32;
        color_g = 0xFF;
        y_offset = 8;
    } else if (mode == AUDIO_HUD_MODE_SECONDARY) {
        channel = &panel->secondary;
        color_r = 0xFF;
        color_g = 0x32;
        y_offset = 0x15;
    } else {
        return;
    }

    target_value = (f32)channel->target_value;
    draw_x = (s32)(channel->pos_x + (f32)((*screen_width - bar_width) / 2));
    draw_y = (s32)(((f32)(*screen_height) - channel->pos_y) + (f32)y_offset);

    Ai_Update_0027();
    AudioMix_Calc_0035((s32)(uintptr_t)channel);

    if (channel->active_state == 1) {
        f32 current_f = (f32)channel->current_value;

        if (current_f < target_value) {
            channel->current_value += AUDIO_HUD_BAR_STEP_UP;
            if (target_value < (f32)channel->current_value) {
                channel->current_value = (s32)target_value;
            }
        } else if (target_value < current_f) {
            channel->current_value -= AUDIO_HUD_BAR_STEP_DOWN;
            if ((f32)channel->current_value < target_value) {
                channel->current_value = (s32)target_value;
            }
        }
    }

    alpha_byte = gActorState_0084[0];
    bar_alpha = (u8)((((s32)alpha_byte * AUDIO_HUD_ALPHA_SCALE) / AUDIO_HUD_ALPHA_MAX) & 0xFF);
    bar_x = draw_x + AUDIO_HUD_BAR_X_OFFSET;
    bar_end_x = bar_x + (((bar_width - AUDIO_HUD_BAR_MARGIN) * channel->current_value) / 100);

    Ai_Get_0028(bar_x, draw_y + 1, bar_end_x, draw_y + 6, (u8)color_r, (u8)color_g, 0x32U, bar_alpha);
    Ai_Update_0006((s32)alpha_byte);
    Ai_Update_0034(AUDIO_HUD_ICON_ID, 0, (s16)draw_x, (s16)draw_y, 1.0f, 1.0f, 0);
}

s32 AudioMix_Update_0030(void *script_ptr) {
    const AudioScriptOp *op = script_ptr;
    void *state_raw = gAudioState_0015;
    u32 *state_regs = state_raw;
    s32 total_cost = 0;

    for (;;) {
        u8 opcode = op->opcode;

        if (opcode == kAudioTable_0001[0]) {
            total_cost += 2;
        } else if (opcode == kAudioTable_0002[0]) {
            total_cost += 1;
        } else if (opcode == kAudioTable_0003[0]) {
            if (op->sub_opcode == kAudioTable_0003[1]) {
                state_regs[(op->target_offset & AUDIO_SCRIPT_REG_MASK) >> 2] = op->value;
            }
        } else if (opcode == kAudioTable_0004[0]) {
            u32 word = op->value;
            u32 seg_base = state_regs[(word >> AUDIO_SCRIPT_SEG_SHIFT) & AUDIO_SCRIPT_SEG_MASK];
            u32 target_addr = (word & AUDIO_SCRIPT_ADDR_MASK) + seg_base + AUDIO_KSEG0_BASE;
            AudioScriptOp *sub_op = (AudioScriptOp *)(uintptr_t)target_addr;
            s32 sub_cost;

            if ((target_addr & 7U) != 0U) {
                return -1;
            }
            sub_cost = AudioMix_Update_0030(sub_op);
            total_cost += sub_cost;
            if (sub_cost < 0) {
                return -1;
            }
        } else if (opcode == kAudioTable_0005[0]) {
            return total_cost;
        }

        if (opcode == kAudioTable_0006[0]) {
            return total_cost;
        }
        op++;
    }
}

s32 AudioMix_Update_0031(s32 pos_x, s32 pos_y, f32 scale) {
    char text_buf[AUDIO_DEBUG_TEXT_BUF_SIZE];
    void *build_raw = &gAudioState_0022;
    const char *build_str = build_raw;
    void *info_raw = &gAudioState_0019;
    const char *info_str = info_raw;
    void *player_slot_raw = gAnimState_0048;
    const u32 *player_slot = player_slot_raw;
    const AudioPlayerTransform *player = (const AudioPlayerTransform *)(uintptr_t)(*player_slot);
    s32 cur_y = pos_y;

    sprintf(text_buf, "TUROK2 BUILD %s", build_str);
    Ai_Update_0004((s32)(uintptr_t)text_buf, pos_x, cur_y, 0xFF, 0, 0, scale, scale);

    cur_y += gAudioState_0017;
    sprintf(text_buf, "%s", info_str);
    Ai_Update_0004((s32)(uintptr_t)text_buf, pos_x, cur_y, 0xFF, 0, 0, scale, scale);

    cur_y += gAudioState_0017;
    if (gAudioState_0020 != 0) {
        sprintf(text_buf, "WARP ID      %d", gActorState_0077);
    } else {
        sprintf(text_buf, "NO WARP ID");
    }
    Ai_Update_0004((s32)(uintptr_t)text_buf, pos_x, cur_y, 0xFF, 0, 0, scale, scale);

    cur_y += gAudioState_0017 + gAudioState_0017;
    if (player != NULL) {
        f32 scale_x = scale * 1.25f;
        f32 scale_y = scale * 1.5f;

        sprintf(text_buf, "PLAYER0 XYZ  %d %d %d",
                (s32)player->pos.x, (s32)player->pos.y, (s32)player->pos.z);
        Ai_Update_0004((s32)(uintptr_t)text_buf, pos_x, cur_y, 0xFF, 0, 0, scale_x, scale_y);
        cur_y += gAudioState_0017 * 2;
    }

    return cur_y;
}
