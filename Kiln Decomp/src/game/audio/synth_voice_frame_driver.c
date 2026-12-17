/* Synthesizer driver voice allocation, parameter queuing, audio frame synthesis, and free-node allocator. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "audio/synth_voice_frame_driver.h"

/* Allocates and initializes a parameter node for an active physical voice. */
static SwarmSynthParam *AudioSynth_AllocVoiceParam(SwarmSynthDriver *synth, SwarmSynthVoice *voice,
                                                   s16 param_type) {
    void *param_raw;
    SwarmSynthParam *param;

    if (voice->pvoice == NULL) {
        return NULL;
    }

    param_raw = SwarmAllocator_PopFreeNode();
    param = param_raw;
    if (param == NULL) {
        return NULL;
    }

    param->next = NULL;
    param->type = param_type;
    param->delta = synth->cur_samples + voice->pvoice->offset;
    return param;
}

/* Submits a populated parameter node to the voice's channel filter chain. */
static void AudioSynth_SubmitVoiceParam(SwarmSynthVoice *voice, SwarmSynthParam *param) {
    SwarmSynthFilter *filter = voice->pvoice->channel_knob;

    filter->set_param(filter, SYNTH_FILTER_ADD_UPDATE, param);
}

s32 AudioSynth_Update_0073(void *synth_raw, void *voice_raw, void *config_raw) {
    SwarmSynthDriver *synth = synth_raw;
    SwarmSynthVoice *voice = voice_raw;
    SwarmSynthVoiceConfig *config = config_raw;
    SwarmSynthPVoice *pvoice = NULL;
    s32 stolen;

    voice->priority = config->priority;
    voice->unity_pitch = 0.0f;
    voice->unity_pitch_bus = (s16)config->unity_pitch;
    voice->samples = 0;
    voice->pvoice = NULL;
    voice->fx_bus = config->fx_bus;

    stolen = AudioSynth_Update_0074(synth, &pvoice, config->priority);
    if (pvoice != NULL) {
        SwarmSynthFilter *filter = pvoice->channel_knob;

        if (stolen != 0) {
            void *param_raw;
            SwarmSynthParam *param;

            pvoice->offset = SYNTH_STEAL_OFFSET;
            pvoice->vvoice->pvoice = NULL;

            param_raw = SwarmAllocator_PopFreeNode();
            param = param_raw;
            param->type = SYNTH_FILTER_SET_VOLUME;
            param->data.value = 0;
            param->delta = synth->cur_samples;
            param->more.samples = pvoice->offset - SYNTH_STEAL_RAMP_MARGIN;
            filter->set_param(filter, SYNTH_FILTER_ADD_UPDATE, param);

            param_raw = SwarmAllocator_PopFreeNode();
            param = param_raw;
            if (param != NULL) {
                param->type = SYNTH_FILTER_RESET;
                param->next = NULL;
                param->delta = synth->cur_samples + pvoice->offset;
                filter->set_param(filter, SYNTH_FILTER_ADD_UPDATE, param);
            }
        } else {
            pvoice->offset = 0;
        }

        pvoice->vvoice = voice;
        voice->pvoice = pvoice;
    }

    return pvoice != NULL;
}

s32 AudioSynth_Update_0074(void *synth_raw, void *pvoice_out_raw, s16 priority) {
    SwarmSynthDriver *synth = synth_raw;
    SwarmSynthPVoice **pvoice_out = pvoice_out_raw;
    void *node_raw = synth->p_pending_list.next;
    SwarmSynthPVoice *pvoice;
    s32 stolen = 0;

    if (node_raw == NULL) {
        node_raw = synth->p_free_list.next;
    }

    if (node_raw != NULL) {
        pvoice = node_raw;
        *pvoice_out = pvoice;
        SwarmListNode_Unlink(&pvoice->node);
        SwarmListNode_InsertAfter(&pvoice->node, &synth->p_alloc_list);
        return stolen;
    }

    node_raw = synth->p_alloc_list.next;
    while (node_raw != NULL) {
        pvoice = node_raw;
        if ((priority >= pvoice->vvoice->priority) && (pvoice->offset == 0)) {
            *pvoice_out = pvoice;
            stolen = 1;
            priority = pvoice->vvoice->priority;
        }
        node_raw = pvoice->node.next;
    }

    return stolen;
}

void AudioSynth_Step_0075(void *synth_raw) {
    SwarmSynthDriver *synth = synth_raw;

    synth->head = NULL;
}

void AudioSynth_Update_0076(void *synth_raw, void *voice_raw) {
    SwarmSynthDriver *synth = synth_raw;
    SwarmSynthVoice *voice = voice_raw;
    SwarmSynthPVoice *pvoice = voice->pvoice;

    if (pvoice == NULL) {
        return;
    }

    if (pvoice->offset != 0) {
        void *param_raw = SwarmAllocator_PopFreeNode();
        SwarmSynthParam *param = param_raw;

        if (param != NULL) {
            param->type = SYNTH_FILTER_STOP_VOICE;
            param->delta = synth->cur_samples + pvoice->offset;
            param->data.ptr = pvoice;
            AudioSynth_SubmitVoiceParam(voice, param);
            voice->pvoice = NULL;
        }
        return;
    }

    AudioSynth_Update_0088(synth, pvoice);
    voice->pvoice = NULL;
}

void AudioSynth_Update_0077(void *synth_raw, void *voice_raw, s8 fx_mix) {
    SwarmSynthDriver *synth = synth_raw;
    SwarmSynthVoice *voice = voice_raw;
    SwarmSynthParam *param = AudioSynth_AllocVoiceParam(synth, voice, SYNTH_FILTER_SET_FXAMT);

    if (param != NULL) {
        param->data.value = (fx_mix < 0) ? -(s32)fx_mix : ((s32)fx_mix & 0xFF);
        AudioSynth_SubmitVoiceParam(voice, param);
    }
}

void AudioSynth_Update_0078(void *synth_raw, void *voice_raw, s32 pan) {
    SwarmSynthDriver *synth = synth_raw;
    SwarmSynthVoice *voice = voice_raw;
    SwarmSynthParam *param = AudioSynth_AllocVoiceParam(synth, voice, SYNTH_FILTER_SET_PAN);

    if (param != NULL) {
        param->data.value = pan & 0xFF;
        AudioSynth_SubmitVoiceParam(voice, param);
    }
}

void AudioSynth_Update_0079(void *synth_raw, void *voice_raw, f32 pitch) {
    SwarmSynthDriver *synth = synth_raw;
    SwarmSynthVoice *voice = voice_raw;
    SwarmSynthParam *param = AudioSynth_AllocVoiceParam(synth, voice, SYNTH_FILTER_SET_PITCH);

    if (param != NULL) {
        param->data.pitch = pitch;
        AudioSynth_SubmitVoiceParam(voice, param);
    }
}

void AudioSynth_Step_0080(void *synth_raw, void *voice_raw, s16 priority) {
    SwarmSynthVoice *voice = voice_raw;

    (void)synth_raw;
    voice->priority = priority;
}

void AudioSynth_Update_0081(void *synth_raw, void *voice_raw, s16 volume, s32 microsecs) {
    SwarmSynthDriver *synth = synth_raw;
    SwarmSynthVoice *voice = voice_raw;
    SwarmSynthParam *param = AudioSynth_AllocVoiceParam(synth, voice, SYNTH_FILTER_SET_VOLUME);

    if (param != NULL) {
        param->data.value = volume;
        param->more.samples = AudioSynth_Calc_0090(synth, microsecs);
        AudioSynth_SubmitVoiceParam(voice, param);
    }
}

void AudioSynth_Update_0082(void *synth_raw, void *voice_raw, s32 wavetable) {
    SwarmSynthDriver *synth = synth_raw;
    SwarmSynthVoice *voice = voice_raw;
    SwarmSynthParam *param = AudioSynth_AllocVoiceParam(synth, voice, SYNTH_FILTER_START_VOICE);

    if (param != NULL) {
        param->data.value = wavetable;
        param->samples = voice->unity_pitch_bus;
        AudioSynth_SubmitVoiceParam(voice, param);
    }
}

void AudioSynth_Update_0083(void *synth_raw, void *voice_raw, s32 wavetable, f32 pitch,
                            s32 volume, s32 pan, s32 fx_mix, s32 microsecs) {
    SwarmSynthDriver *synth = synth_raw;
    SwarmSynthVoice *voice = voice_raw;
    SwarmSynthParam *param = AudioSynth_AllocVoiceParam(synth, voice, SYNTH_FILTER_START_VOICE_ALT);

    if (param != NULL) {
        s8 fx_mix_signed = (s8)fx_mix;
        s32 clamped_fx_mix = (fx_mix_signed < 0) ? -(s32)fx_mix_signed : fx_mix;

        param->more.start.pan = (u8)pan;
        param->more.start.volume = (s16)volume;
        param->more.start.fx_mix = (u8)clamped_fx_mix;
        param->data.pitch = pitch;
        param->samples = voice->unity_pitch_bus;
        param->duration_samples = AudioSynth_Calc_0090(synth, microsecs);
        param->wavetable = wavetable;
        AudioSynth_SubmitVoiceParam(voice, param);
    }
}

void AudioSynth_Update_0084(void *synth_raw, void *voice_raw) {
    SwarmSynthDriver *synth = synth_raw;
    SwarmSynthVoice *voice = voice_raw;
    SwarmSynthParam *param = AudioSynth_AllocVoiceParam(synth, voice, SYNTH_FILTER_RESET);

    if (param != NULL) {
        AudioSynth_SubmitVoiceParam(voice, param);
    }
}

void AudioSynth_Update_0085(void *synth_raw, void *config_raw) {
    SwarmSynthDriver *synth = synth_raw;
    SwarmSynthConfig *config = config_raw;
    s32 heap = config->heap;
    void *save;
    void *main_sources;
    void *aux_sources;
    SwarmSynthPVoice *pvoice;
    SwarmSynthParam *param;
    s32 i;

    synth->head = NULL;
    synth->param_samples = 0;
    synth->cur_samples = 0;
    synth->num_pvoices = config->max_pvoices;
    synth->max_out_samples = SYNTH_MAX_OUT_SAMPLES;
    synth->output_rate = config->output_rate;
    synth->dma = config->dmaproc;

    save = AudioSynth_Get_0019(0, 0, heap, 1, SYNTH_SAVE_SIZE);
    __osSdkHelper_009(save);
    synth->save = save;

    synth->main_bus = AudioSynth_Get_0019(0, 0, heap, 1, SYNTH_MAIN_BUS_SIZE);
    synth->max_bus = 1;
    main_sources = AudioSynth_Get_0019(0, 0, heap, config->max_pvoices, SYNTH_PTR_SIZE);
    __osSdkHelper_007(synth->main_bus, main_sources, config->max_pvoices);

    synth->aux_bus = AudioSynth_Get_0019(0, 0, heap, 1, SYNTH_AUX_BUS_SIZE);
    aux_sources = AudioSynth_Get_0019(0, 0, heap, config->max_pvoices, SYNTH_PTR_SIZE);
    __osSdkHelper_006(synth->aux_bus, aux_sources, config->max_pvoices);

    if (config->fx_type != 0U) {
        __osSdkHelper_030(synth, 0, config, heap);
    } else {
        __osSdkHelper_019(synth->aux_bus, 2, synth->main_bus);
    }

    synth->p_free_list.next = NULL;
    synth->p_free_list.prev = NULL;
    synth->p_pending_list.next = NULL;
    synth->p_pending_list.prev = NULL;
    synth->p_alloc_list.next = NULL;
    synth->p_alloc_list.prev = NULL;

    pvoice = AudioSynth_Get_0019(0, 0, heap, config->max_pvoices, SYNTH_PVOICE_SIZE);
    for (i = 0; i < config->max_pvoices; i++) {
        void *decoder = pvoice->decoder;
        void *resampler = pvoice->resampler;
        void *env_mixer = pvoice->env_mixer;

        SwarmListNode_InsertAfter(&pvoice->node, &synth->p_free_list);
        pvoice->vvoice = NULL;
        __osSdkHelper_005(decoder, synth->dma, heap);
        __osSdkHelper_111(decoder, 1, 0);
        __osSdkHelper_008(resampler, heap);
        __osSdkHelper_021(resampler, 1, decoder);
        __osSdkHelper_010(env_mixer, heap);
        __osSdkHelper_015(env_mixer, 1, resampler);
        __osSdkHelper_003(synth->main_bus, 2, env_mixer);
        pvoice->channel_knob = env_mixer;
        pvoice++;
    }

    __osSdkHelper_029(save, 1, synth->aux_bus);

    param = AudioSynth_Get_0019(0, 0, heap, config->max_updates, SYNTH_PARAM_SIZE);
    synth->param_list = NULL;
    for (i = 0; i < config->max_updates; i++) {
        param->next = synth->param_list;
        synth->param_list = param;
        param++;
    }

    synth->heap = heap;
}

void *AudioSynth_Update_0086(void *cmd_list_raw, void *cmd_len_raw, s32 samples_addr, s32 sample_count) {
    void *synth_raw = gHeapAllocator;
    SwarmSynthDriver *synth = synth_raw;
    SwarmAudioCmd *cmd_list_start = cmd_list_raw;
    SwarmAudioCmd *cmd_list = cmd_list_start;
    s32 *cmd_len = cmd_len_raw;
    s32 remaining = sample_count;
    s32 out_buf = samples_addr;
    SwarmSynthPlayer *player = NULL;
    void *player_raw = NULL;
    s16 out_count = 0;

    if (synth->head == NULL) {
        *cmd_len = 0;
        return cmd_list;
    }

    synth->cur_samples = __alSynError(synth, &player_raw, NULL);
    player = player_raw;
    while ((synth->cur_samples - synth->param_samples) < remaining) {
        s32 delta_samples;

        synth->cur_samples &= ~0xF;
        delta_samples = __osSdkHelper_001(synth, player->handler(player));
        player->samples_left += delta_samples;
        synth->cur_samples = __alSynError(synth, &player_raw, player);
        player = player_raw;
    }

    synth->cur_samples &= ~0xF;
    while (remaining > 0) {
        s32 chunk = (synth->max_out_samples < remaining) ? synth->max_out_samples : remaining;
        SwarmSaveFilter *save = synth->save;

        cmd_list->w0 = SYNTH_ACMD_SEGMENT_OP;
        cmd_list->w1 = 0U;
        save->set_param(save, SYNTH_FILTER_SET_DRAM, out_buf);
        cmd_list = save->handler(save, &out_count, chunk, synth->param_samples, cmd_list + 1);
        remaining -= chunk;
        out_buf += chunk * 4;
        synth->param_samples += chunk;
    }

    *cmd_len = (s32)(cmd_list - cmd_list_start);
    AudioSynth_Update_0089(synth);
    return cmd_list;
}

SwarmFreeNode *SwarmAllocator_PopFreeNode(void) {
    SwarmFreeNode *node = gHeapAllocator->free_list;

    if (node != NULL) {
        gHeapAllocator->free_list = node->next;
        node->next = NULL;
    }
    return node;
}

void AudioSynth_Get_0087(void *node_raw) {
    SwarmFreeNode *node = node_raw;

    node->next = gHeapAllocator->free_list;
    gHeapAllocator->free_list = node;
}
