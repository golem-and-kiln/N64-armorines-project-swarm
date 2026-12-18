/* Audio synthesizer voice list movement and microsecond-to-sample conversion helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "audio/synth_voice_sample_utils.h"

void AudioSynth_Update_0088(void *synth_raw, void *node_raw) {
    AudioSynthDriver *synth = synth_raw;
    SwarmListNode *node = node_raw;

    SwarmListNode_Unlink(node);
    SwarmListNode_InsertAfter(node, &synth->pending_list);
}

void AudioSynth_Update_0089(void *synth_raw) {
    AudioSynthDriver *synth = synth_raw;
    SwarmListNode *node = synth->pending_list.next;

    while (node != NULL) {
        SwarmListNode_Unlink(node);
        SwarmListNode_InsertAfter(node, &synth->free_list);
        node = synth->pending_list.next;
    }
}

s32 AudioSynth_Calc_0090(void *synth_raw, s32 microsecs) {
    AudioSynthDriver *synth = synth_raw;
    f32 samples = ((f32)microsecs * (f32)synth->output_rate * 9.999999974752427e-07f) + 0.5f;

    return (s32)samples & ~0xF;
}
