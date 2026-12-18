/* Bitstream-encoded camera/demo input playback manager and bit-reader utilities. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "camera/demo_bitstream_playback.h"

#define CAMERA_BTN_STREAM_BIT_COUNT  9
#define CAMERA_CHECKSUM_MUL_BTN      0x12345678U
#define CAMERA_CHECKSUM_MUL_STICK_X  0x87654321U
#define CAMERA_CHECKSUM_MUL_STICK_Y  0x12348765U
#define CAMERA_CHECKSUM_MUL_TIMING   0x87651234U
#define CAMERA_MENU_END_EVENT_ID     7

static s32 CameraScript_ReadBit(CameraBitStream *stream) {
    u32 bit_index = stream->bit_pos;
    const CameraBitBuffer *buf = stream->data;

    stream->bit_pos = bit_index + 1U;
    return (buf->bytes[bit_index >> 3U] & (0x80U >> (bit_index & 7U))) != 0U;
}

static s32 CameraScript_ReadBits(CameraBitStream *stream, s32 bit_count) {
    s32 result = 0;
    s32 i;

    for (i = 0; i < bit_count; i++) {
        result = (result << 1) | CameraScript_ReadBit(stream);
    }

    return result;
}

static void CameraScript_InitStream(CameraBitStream *stream,
                                    const void *data,
                                    s32 bit_pos,
                                    s32 channel_id,
                                    CameraStreamStepFn on_step) {
    stream->data = data;
    stream->bit_pos = (u32)bit_pos;
    stream->channel_id = channel_id;
    stream->timer = 1;
    stream->on_step = on_step;
    stream->extra_18 = 0;
    stream->on_read = NULL;
}

static void CameraScript_StepStreamIfDue(CameraBitStream *stream) {
    stream->timer -= 1;
    if (stream->timer <= 0) {
        stream->on_step(stream);
    }
}

void CameraScript_Get_0001(void *stream_ptr) {
    CameraBitStream *stream = stream_ptr;
    s32 bit_width = CameraScript_ReadBits(stream, 3);

    if (bit_width != 0) {
        stream->timer = CameraScript_ReadBits(stream, bit_width) + 1;
    } else {
        stream->timer = 1;
    }
}

void CameraScript_Update_0002(void *stream_ptr) {
    static const u8 button_bit_shifts[CAMERA_BTN_STREAM_BIT_COUNT] = {
        15U, 14U, 4U, 13U, 3U, 1U, 0U, 2U, 8U
    };
    CameraBitStream *stream = stream_ptr;
    u32 buttons = 0U;
    s32 i;

    for (i = 0; i < CAMERA_BTN_STREAM_BIT_COUNT; i++) {
        buttons |= (u32)CameraScript_ReadBit(stream) << button_bit_shifts[i];
    }

    stream->value = (s32)buttons;
    CameraScript_Get_0001(stream);
}

void CameraScript_Update_0003(void *header_ptr) {
    const CameraScriptHeader *header = header_ptr;
    void *state_raw = &gSubsystemStatus;
    CameraScriptPlaybackState *state = state_raw;
    void *counter_raw = kMenuTable_0022;
    s32 *script_counter = counter_raw;
    void *world_raw = gWorldState_0093;
    CameraWorldSession *world_session = world_raw;
    const u32 *world_words = world_raw;
    s32 i;

    *script_counter += 1;
    state->primary_active = 0U;
    state->secondary_active = 1U;
    state->finished_flag = 0;
    state->first_frame_flag = 1;

    if (state->saved_world_valid == 0) {
        state->saved_world_valid = 1;
        for (i = 0; i < CAMERA_SCRIPT_WORLD_WORDS; i++) {
            state->saved_world_words[i] = world_words[i];
        }
    }

    for (i = 0; i < CAMERA_SCRIPT_MAX_PLAYERS; i++) {
        world_session->is_single_player = 0U;
        world_session->player_slots[i].is_active = 0U;
        CameraScript_InitStream(&state->button_streams[i],
                                header,
                                header->button_bit_offsets[i],
                                i,
                                CameraScript_Update_0002);
        CameraScript_InitStream(&state->stick_x_streams[i],
                                header,
                                header->stick_x_bit_offsets[i],
                                i,
                                CameraScript_Update_0017);
        CameraScript_InitStream(&state->stick_y_streams[i],
                                header,
                                header->stick_y_bit_offsets[i],
                                i,
                                CameraScript_Update_0017);
    }

    CameraScript_InitStream(&state->timing_stream,
                            header,
                            header->timing_bit_offset,
                            0,
                            CameraScript_Update_0018);

    state->aux_state_1b8 = 0;
    state->player_count = header->player_count;
    state->elapsed_time = 0.0f;
    state->checksum = 0U;
    state->frames_remaining = header->frame_count;

    gActorState_0086 = (s32)header->rng_seed;
    MissionScript_Update_0193(gWorldState_0093);

    if (state->player_count < 2) {
        world_session->is_single_player = 1U;
        world_session->splitscreen_mode = 0U;
    } else {
        for (i = 0; i < state->player_count; i++) {
            world_session->player_slots[i].is_active = 1U;
            world_session->player_slots[i].character_id_b4 = header->player_configs[i].character_id;
        }
        gActorFreezeFlag = 1U;
    }

    gPlayerState_0108 = (u8)state->player_count;
}

s32 CameraScript_Update_0004(void) {
    void *state_raw = &gSubsystemStatus;
    CameraScriptPlaybackState *state = state_raw;
    void *timing_raw = kCameraTable_0008;
    const CameraScriptFrameTiming *timing = timing_raw;
    void *boot_raw = kBootTable_0028;
    const u32 *boot_seed_ptr = boot_raw;
    u32 boot_seed;
    s32 i;

    state->first_frame_flag = 0;
    state->elapsed_time += timing->frame_step;

    if (state->finished_flag == 0) {
        state->frames_remaining -= 1;
        if (state->frames_remaining <= 0 || gAiState_0036 != 0) {
            state->finished_flag = 1;
            CameraScript_Update_0032(gWorldState_0081);
            if (gAiState_0036 != 0) {
                Menu_Get_0005(gWorldState_0081, CAMERA_MENU_END_EVENT_ID);
            }
        }
    }

    boot_seed = *boot_seed_ptr;
    for (i = 0; i < state->player_count; i++) {
        state->checksum += boot_seed * (u32)state->button_streams[i].value * CAMERA_CHECKSUM_MUL_BTN;
        state->checksum += boot_seed * (u32)state->stick_x_streams[i].value * CAMERA_CHECKSUM_MUL_STICK_X;
        state->checksum += boot_seed * (u32)state->stick_y_streams[i].value * CAMERA_CHECKSUM_MUL_STICK_Y;
    }

    state->checksum += boot_seed * (u32)state->timing_stream.value * CAMERA_CHECKSUM_MUL_TIMING;
    return (s32)state->checksum;
}

void CameraScript_Update_0005(void) {
    void *state_raw = &gSubsystemStatus;
    CameraScriptPlaybackState *state = state_raw;
    void *ports_raw = &gActorState_0074;
    CameraControllerPortState *ports = ports_raw;
    s32 i;

    if (state->first_frame_flag != 0) {
        for (i = 0; i < state->player_count; i++) {
            state->button_streams[i].on_step(&state->button_streams[i]);
            state->stick_x_streams[i].on_step(&state->stick_x_streams[i]);
            state->stick_y_streams[i].on_step(&state->stick_y_streams[i]);
        }
    } else {
        for (i = 0; i < state->player_count; i++) {
            CameraScript_StepStreamIfDue(&state->button_streams[i]);
            CameraScript_StepStreamIfDue(&state->stick_x_streams[i]);
            CameraScript_StepStreamIfDue(&state->stick_y_streams[i]);
        }
    }

    for (i = 0; i < state->player_count; i++) {
        if (state->finished_flag != 0) {
            ports[i].latched_buttons_held = 0U;
            ports[i].latched_stick_x = 0U;
            ports[i].latched_stick_y = 0U;
        } else {
            ports[i].latched_buttons_held = (u32)state->button_streams[i].value;
            ports[i].latched_stick_x = (u8)state->stick_x_streams[i].value;
            ports[i].latched_stick_y = (u8)state->stick_y_streams[i].value;
        }
    }

    CameraScript_Update_0004();
}

void CameraScript_Get_0006(void) {
    void *state_raw = &gSubsystemStatus;
    CameraScriptPlaybackState *state = state_raw;

    state->header_word = 0U;
    state->primary_active = 0U;
    state->secondary_active = 0U;
    state->first_frame_flag = 0;
    state->script_index = 0;
    state->saved_world_valid = 0;
}

s32 CameraScript_Get_0007(void) {
    void *state_raw = &gSubsystemStatus;
    CameraScriptPlaybackState *state = state_raw;
    void *world_raw = gWorldState_0093;
    u32 *world_words = world_raw;
    s32 i;

    if (state->saved_world_valid != 0) {
        state->saved_world_valid = 0;
        for (i = 0; i < CAMERA_SCRIPT_WORLD_WORDS; i++) {
            world_words[i] = state->saved_world_words[i];
        }
    }

    state->header_word = 0U;
    state->primary_active = 0U;
    state->secondary_active = 0U;
    return 0;
}

s32 CameraScript_Get_0008(void) {
    gSubsystemStatus.header_word = 1U;
    return 1;
}

s32 CameraScript_Update_0009(void) {
    void *state_raw = &gSubsystemStatus;
    CameraScriptPlaybackState *state = state_raw;
    uintptr_t table_addr = CAMERA_SCRIPT_TABLE_ADDR;
    const CameraScriptTableEntry *script_table = (const CameraScriptTableEntry *)table_addr;

    if (state->header_word != 0U) {
        CameraScriptHeader *header = (CameraScriptHeader *)(uintptr_t)script_table[state->script_index].script_addr;

        CameraScript_Update_0003(header);
        state->script_index += 1;

        /* Original binary also contains a null-store instruction here when the next entry is NULL. */
        if (script_table[state->script_index].script_addr == 0U) {
            state->script_index = 0;
        }
    }

    return 0;
}

void CameraScript_Get_0010(void *stream_ptr,
                           s32 data_addr,
                           s32 bit_pos,
                           s32 channel_id,
                           s32 on_step_addr,
                           s32 extra_18,
                           s32 on_read_addr) {
    CameraBitStream *stream = stream_ptr;
    const CameraBitBuffer *data_buf = (const CameraBitBuffer *)(uintptr_t)(u32)data_addr;

    stream->data = data_buf;
    stream->bit_pos = (u32)bit_pos;
    stream->channel_id = channel_id;
    stream->timer = 1;
    stream->on_step = (CameraStreamStepFn)(uintptr_t)(u32)on_step_addr;
    stream->extra_18 = extra_18;
    stream->on_read = (CameraStreamReadFn)(uintptr_t)(u32)on_read_addr;
}

void CameraScript_Get_0011(void *stream_ptr) {
    CameraBitStream *stream = stream_ptr;

    stream->on_step(stream);
}

void CameraScript_Get_0012(void *stream_ptr) {
    CameraBitStream *stream = stream_ptr;

    stream->on_read(stream);
}

void CameraScript_Get_0013(void *stream_ptr) {
    CameraBitStream *stream = stream_ptr;

    stream->value = stream->on_read(stream);
    stream->timer = 0;
}

s32 CameraScript_Get_0014(s32 data_addr, u32 bit_index) {
    const CameraBitBuffer *buf = (const CameraBitBuffer *)(uintptr_t)(u32)data_addr;

    return (buf->bytes[bit_index >> 3U] & (0x80U >> (bit_index & 7U))) != 0U;
}

s32 CameraScript_Get_0015(void *stream_ptr) {
    CameraBitStream *stream = stream_ptr;

    return CameraScript_ReadBit(stream);
}

s32 CameraScript_Get_0016(void *stream_ptr, s32 bit_count) {
    CameraBitStream *stream = stream_ptr;

    return CameraScript_ReadBits(stream, bit_count);
}
