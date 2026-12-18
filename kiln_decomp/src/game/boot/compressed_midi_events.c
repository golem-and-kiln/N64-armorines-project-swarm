/* Compressed MIDI sequence player message handler for note, controller, program, and pitch-bend events. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "boot/compressed_midi_events.h"

#define CSP_STATE_PLAYING        1
#define CSP_PHASE_ATTACK         0U
#define CSP_PHASE_SUSTAIN        2U
#define CSP_PHASE_RELEASE        3U
#define CSP_PHASE_SUSTREL        4U
#define CSP_FLAG_TREMOLO         1U
#define CSP_FLAG_VIBRATO         2U
#define CSP_EVT_ENV              6
#define CSP_EVT_NOTEOFF          0x15
#define CSP_EVT_OSC_TREMOLO      0x16
#define CSP_EVT_OSC_VIBRATO      0x17
#define CSP_MIDI_NOTE_OFF        0x80
#define CSP_MIDI_NOTE_ON         0x90
#define CSP_MIDI_POLY_PRESSURE   0xA0
#define CSP_MIDI_CONTROL_CHANGE  0xB0
#define CSP_MIDI_PROGRAM_CHANGE  0xC0
#define CSP_MIDI_CHAN_PRESSURE   0xD0
#define CSP_MIDI_PITCH_BEND      0xE0
#define CSP_CC_VOLUME            0x07
#define CSP_CC_PAN               0x0A
#define CSP_CC_PRIORITY          0x10
#define CSP_CC_SUSTAIN           0x40
#define CSP_CC_FXMIX             0x5B
#define CSP_SUSTAIN_THRESHOLD    0x40U
#define CSP_PITCH_BEND_CENTER    0x2000
#define CSP_SIGN_BOUNDARY_F32    2147483648.0f

static void SysInit_HandleNoteOff(SysInitSeqPlayer *player, u8 key, u8 chan) {
    SysInitVoiceState *vstate = AudioSynth_Get_0028(player, (s32)key, (s32)chan);

    if (vstate == NULL) {
        return;
    }

    if (vstate->phase == CSP_PHASE_SUSTAIN) {
        vstate->phase = CSP_PHASE_SUSTREL;
        return;
    }

    vstate->phase = CSP_PHASE_RELEASE;
    AudioSynth_Update_0037(player, vstate->voice, vstate->sound->envelope->release_time);
}

static void SysInit_HandleControlChange(SysInitSeqPlayer *player, u8 chan, u8 controller, u8 value) {
    SysInitVoiceState *vstate;
    s32 channel = (s32)chan;

    switch (controller) {
        case CSP_CC_PRIORITY:
            player->chan_state[channel].priority = value;
            break;

        case CSP_CC_VOLUME:
            player->chan_state[channel].vol = value;
            for (vstate = player->valloc_list; vstate != NULL; vstate = vstate->next) {
                if ((vstate->channel == chan) && (vstate->env_phase != CSP_PHASE_RELEASE)) {
                    s16 vol = AudioSynth_Get_0030(vstate, player);

                    AudioSynth_Update_0081(player->drvr, vstate->voice, vol,
                                           AudioSynth_Get_0031(vstate, player->cur_time));
                }
            }
            break;

        case CSP_CC_PAN:
            player->chan_state[channel].pan = value;
            for (vstate = player->valloc_list; vstate != NULL; vstate = vstate->next) {
                if (vstate->channel == chan) {
                    s32 pan = AudioSynth_Get_0032(vstate, player) & 0xFF;

                    AudioSynth_Update_0078(player->drvr, vstate->voice, pan);
                }
            }
            break;

        case CSP_CC_SUSTAIN:
            player->chan_state[channel].sustain = value;
            for (vstate = player->valloc_list; vstate != NULL; vstate = vstate->next) {
                if ((vstate->channel == chan) && (vstate->phase != CSP_PHASE_RELEASE)) {
                    if (value >= CSP_SUSTAIN_THRESHOLD) {
                        if (vstate->phase == CSP_PHASE_ATTACK) {
                            vstate->phase = CSP_PHASE_SUSTAIN;
                        }
                    } else if (vstate->phase == CSP_PHASE_SUSTAIN) {
                        vstate->phase = CSP_PHASE_ATTACK;
                    } else if (vstate->phase == CSP_PHASE_SUSTREL) {
                        vstate->phase = CSP_PHASE_RELEASE;
                        AudioSynth_Update_0037(player, vstate->voice,
                                               vstate->sound->envelope->release_time);
                    }
                }
            }
            break;

        case CSP_CC_FXMIX:
            player->chan_state[channel].fx_mix = value;
            for (vstate = player->valloc_list; vstate != NULL; vstate = vstate->next) {
                if (vstate->channel == chan) {
                    AudioSynth_Update_0077(player->drvr, vstate->voice, (s8)value);
                }
            }
            break;

        default:
            break;
    }
}

static void SysInit_HandleNoteOn(SysInitSeqPlayer *player, const SysInitMidiEvent *event, u8 key, u8 vel, u8 chan) {
    SysInitSound *sound;
    SysInitVoiceState *vstate;
    SysInitChanState *chan_state;
    SysInitInstrument *inst;
    SysInitKeyMap *key_map;
    SysInitVoiceInit voice_init;
    SysInitOscEvent osc_evt;
    SysInitEnvEvent env_evt;
    SysInitNoteOffEvent noteoff_evt;
    void *osc_state;
    f32 osc_val;
    s32 osc_delta;
    s32 tremolo_int;
    s32 attack_time;
    s32 pan;
    s16 vol;
    f32 pitch;

    if (vel == 0U) {
        SysInit_HandleNoteOff(player, key, chan);
        return;
    }

    if (player->state != CSP_STATE_PLAYING) {
        return;
    }

    sound = AudioSynth_Update_0029(player, (s32)key, (s32)vel, (s32)chan);
    if (sound == NULL) {
        return;
    }

    chan_state = &player->chan_state[chan];
    voice_init.priority = (s16)chan_state->priority;
    voice_init.fx_bus = 0;
    voice_init.unity_pitch = 0;

    vstate = AudioSynth_Get_0025(player, (s32)key, (s32)vel, (s32)chan);
    if (vstate == NULL) {
        return;
    }

    AudioSynth_Update_0073(player->drvr, vstate->voice, &voice_init);
    vstate->sound = sound;
    vstate->env_phase = 0U;
    vstate->phase = (chan_state->sustain < CSP_SUSTAIN_THRESHOLD) ? CSP_PHASE_ATTACK : CSP_PHASE_SUSTAIN;

    key_map = sound->key_map;
    vstate->pitch = AudioSynth_Calc_0005((s16)((s32)key_map->detune + (((s32)key - (s32)key_map->key_base) * 100)));
    vstate->env_gain = sound->envelope->attack_volume;
    vstate->flags = 0U;
    vstate->env_end_time = player->cur_time + sound->envelope->attack_time;

    inst = chan_state->instrument;
    osc_val = 127.0f;
    if ((inst->trem_type != 0U) && (player->init_osc != NULL)) {
        osc_delta = player->init_osc(&osc_state, &osc_val, inst->trem_type, inst->trem_rate,
                                     inst->trem_depth, inst->trem_delay);
        if (osc_delta != 0) {
            osc_evt.type = CSP_EVT_OSC_TREMOLO;
            osc_evt.voice_state = vstate;
            osc_evt.osc_state = osc_state;
            AudioSynth_Update_0015(player->evtq, &osc_evt, osc_delta);
            vstate->flags |= CSP_FLAG_TREMOLO;
        }
    }

    if (osc_val < CSP_SIGN_BOUNDARY_F32) {
        tremolo_int = (s32)osc_val;
    } else {
        tremolo_int = (s32)((u32)(s32)(osc_val - CSP_SIGN_BOUNDARY_F32) | 0x80000000U);
    }
    vstate->tremolo = (u8)tremolo_int;

    osc_val = 1.0f;
    if ((inst->vib_type != 0U) && (player->init_osc != NULL)) {
        osc_delta = player->init_osc(&osc_state, &osc_val, inst->vib_type, inst->vib_rate,
                                     inst->vib_depth, inst->vib_delay);
        if (osc_delta != 0) {
            osc_evt.type = CSP_EVT_OSC_VIBRATO;
            osc_evt.voice_state = vstate;
            osc_evt.chan = chan;
            osc_evt.osc_state = osc_state;
            AudioSynth_Update_0015(player->evtq, &osc_evt, osc_delta);
            vstate->flags |= CSP_FLAG_VIBRATO;
        }
    }

    vstate->vibrato = osc_val;
    pitch = vstate->pitch * chan_state->pitch_bend * osc_val;
    pan = AudioSynth_Get_0032(vstate, player) & 0xFF;
    vol = AudioSynth_Get_0030(vstate, player);
    attack_time = sound->envelope->attack_time;

    AudioSynth_Update_0083(player->drvr, vstate->voice, sound->wavetable, pitch,
                           (s32)vol, pan, (s32)chan_state->fx_mix, attack_time);

    env_evt.type = CSP_EVT_ENV;
    env_evt.voice = vstate->voice;
    env_evt.decay_volume = sound->envelope->decay_volume;
    env_evt.decay_time = sound->envelope->decay_time;
    AudioSynth_Update_0015(player->evtq, &env_evt, attack_time);

    if (event->duration != 0) {
        noteoff_evt.type = CSP_EVT_NOTEOFF;
        noteoff_evt.status = (u8)(chan | (u8)CSP_MIDI_NOTE_OFF);
        noteoff_evt.key = key;
        noteoff_evt.velocity = 0U;
        AudioSynth_Update_0015(player->evtq, &noteoff_evt, player->uspt * event->duration);
    }
}

void SysInit_Update_0062(void * p1, void * p2) {
    SysInitSeqPlayer *player = p1;
    SysInitMidiEvent *event = p2;
    u8 status = event->status;
    u8 data1 = event->data1;
    u8 data2 = event->data2;
    u8 chan = (u8)(status & 0x0FU);
    s32 msg_type = (s32)(status & 0xF0U);
    SysInitVoiceState *vstate;

    switch (msg_type) {
        case CSP_MIDI_NOTE_ON:
            SysInit_HandleNoteOn(player, event, data1, data2, chan);
            break;

        case CSP_MIDI_NOTE_OFF:
            SysInit_HandleNoteOff(player, data1, chan);
            break;

        case CSP_MIDI_POLY_PRESSURE:
            vstate = AudioSynth_Get_0028(player, (s32)data1, (s32)chan);
            if (vstate != NULL) {
                s16 vol;

                vstate->velocity = data2;
                vol = AudioSynth_Get_0030(vstate, player);
                AudioSynth_Update_0081(player->drvr, vstate->voice, vol,
                                       AudioSynth_Get_0031(vstate, player->cur_time));
            }
            break;

        case CSP_MIDI_CHAN_PRESSURE:
            for (vstate = player->valloc_list; vstate != NULL; vstate = vstate->next) {
                if (vstate->channel == chan) {
                    s16 vol;

                    vstate->velocity = data1;
                    vol = AudioSynth_Get_0030(vstate, player);
                    AudioSynth_Update_0081(player->drvr, vstate->voice, vol,
                                           AudioSynth_Get_0031(vstate, player->cur_time));
                }
            }
            break;

        case CSP_MIDI_CONTROL_CHANGE:
            SysInit_HandleControlChange(player, chan, data1, data2);
            break;

        case CSP_MIDI_PROGRAM_CHANGE:
            if (player->bank == NULL) {
                __osSdkHelper_069("EX", "audio/csplayer.c", 0x2C7);
            }
            if ((s32)data1 < (s32)player->bank->inst_count) {
                AudioSynth_Get_0036(player, player->bank->inst_array[data1], (s32)chan);
            }
            break;

        case CSP_MIDI_PITCH_BEND: {
            s32 bend_raw = (s32)player->chan_state[chan].bend_range *
                           ((((s32)data2 << 7) + (s32)data1) - CSP_PITCH_BEND_CENTER);
            f32 pitch_bend;

            if (bend_raw < 0) {
                bend_raw += 0x1FFF;
            }
            pitch_bend = AudioSynth_Calc_0005((s16)(bend_raw >> 13));
            player->chan_state[chan].pitch_bend = pitch_bend;

            for (vstate = player->valloc_list; vstate != NULL; vstate = vstate->next) {
                if (vstate->channel == chan) {
                    AudioSynth_Update_0079(player->drvr, vstate->voice,
                                           vstate->pitch * pitch_bend * vstate->vibrato);
                }
            }
            break;
        }

        default:
            break;
    }
}
