/* Audio sequence player event queue management, tempo updates, and cent-to-ratio conversion. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "audio/seq_event_tempo_queue.h"

void AudioSynth_Update_0001(void *seqp_raw, void *evt_raw) {
    SwarmSeqPlayer *seqp = seqp_raw;
    SwarmAudioEvent *evt = evt_raw;
    s32 elapsed_ticks = 0;
    SwarmAudioEventNode *tempo_list_head = NULL;
    s32 prev_uspt;
    void *cur_raw;

    if ((evt->msg.tempo.status == AUDIO_MIDI_META_STATUS) &&
        (evt->msg.tempo.meta_type == AUDIO_MIDI_META_TEMPO)) {
        prev_uspt = seqp->uspt;
        AudioSynth_Calc_0004(seqp, (f32)(((u32)evt->msg.tempo.byte1 << 16) |
                                         ((u32)evt->msg.tempo.byte2 << 8) |
                                         (u32)evt->msg.tempo.byte3));

        cur_raw = seqp->evtq.alloc_list.next;
        while (cur_raw != NULL) {
            SwarmAudioEventNode *cur = cur_raw;
            void *next_raw = cur->node.next;
            SwarmAudioEventNode *next = next_raw;

            elapsed_ticks += cur->delta;
            if (cur->evt.type == AUDIO_EVT_TYPE_TEMPO_EVT) {
                s32 saved_delta;

                SwarmListNode_Unlink(&cur->node);
                if (tempo_list_head != NULL) {
                    SwarmListNode_InsertAfter(&cur->node, &tempo_list_head->node);
                } else {
                    tempo_list_head = cur;
                    cur->node.next = NULL;
                    cur->node.prev = NULL;
                }

                saved_delta = elapsed_ticks;
                if (next != NULL) {
                    s32 cur_delta = cur->delta;

                    elapsed_ticks = saved_delta - cur_delta;
                    next->delta += cur_delta;
                }
                cur->delta = saved_delta;
            }
            cur_raw = next_raw;
        }

        cur_raw = tempo_list_head;
        while (cur_raw != NULL) {
            SwarmAudioEventNode *cur = cur_raw;
            void *next_raw = cur->node.next;

            cur->delta = (cur->delta / prev_uspt) * seqp->uspt;
            AudioSynth_Update_0003((s32)(uintptr_t)&seqp->evtq, cur);
            cur_raw = next_raw;
        }
    }
}

void AudioSynth_Update_0002(void *seqp_raw) {
    SwarmSeqPlayer *seqp = seqp_raw;
    s32 delta_ticks;

    if (seqp->state == AUDIO_SEQ_STATE_PLAYING) {
        if ((seqp->target != NULL) && (SysInit_Get_0056(seqp->target, &delta_ticks) & 0xFF)) {
            SwarmAudioEvent evt = {0};

            evt.type = AUDIO_EVT_TYPE_CLOCK;
            AudioSynth_Update_0015(&seqp->evtq, &evt, delta_ticks * seqp->uspt);
        }
    }
}

/* Inserts an unlinked event node into the delta-ordered queue, adjusting relative deltas. */
static void AudioSynth_InsertEventNode(SwarmAudioEventQueue *evtq, SwarmAudioEventNode *item,
                                       s32 clear_tail_delta) {
    SwarmListNode *prev = &evtq->alloc_list;

    for (;;) {
        void *next_raw = prev->next;
        SwarmAudioEventNode *next = next_raw;

        if (next == NULL) {
            if (clear_tail_delta) {
                item->delta = 0;
            }
            SwarmListNode_InsertAfter(&item->node, prev);
            break;
        }
        if (item->delta < next->delta) {
            next->delta -= item->delta;
            SwarmListNode_InsertAfter(&item->node, prev);
            break;
        }
        item->delta -= next->delta;
        prev = &next->node;
    }
}

void AudioSynth_Update_0003(s32 evtq_addr, void *node_raw) {
    SwarmAudioEventQueue *evtq = (SwarmAudioEventQueue *)(uintptr_t)evtq_addr;
    SwarmAudioEventNode *item = node_raw;
    s32 saved_mask = __osSdkHelper_103(1);

    AudioSynth_InsertEventNode(evtq, item, 0);
    __osSdkHelper_103(saved_mask);
}

void AudioSynth_Calc_0004(void *seqp_raw, f32 tempo) {
    SwarmSeqPlayer *seqp = seqp_raw;
    SwarmSeqTarget *target = seqp->target;

    if (target == NULL) {
        seqp->uspt = AUDIO_DEFAULT_USPT;
        return;
    }
    seqp->uspt = (s32)(tempo * target->qnpt_recip);
}

f32 AudioSynth_Calc_0005(s32 cents) {
    f32 ratio = 1.0f;
    f32 factor = 1.0005778074264526f;

    if (cents < 0) {
        factor = 0.999422550201416f;
        cents = -cents;
    }

    while (cents != 0) {
        if (cents & 1) {
            ratio *= factor;
        }
        cents >>= 1;
        factor *= factor;
    }

    return ratio;
}

/* Enqueues a player event with an optional 32-bit payload on the sequence player's event queue. */
static void AudioSynth_PostPlayerEvent(s32 seqp_addr, s16 event_type, s32 payload) {
    SwarmSeqPlayer *seqp = (SwarmSeqPlayer *)(uintptr_t)seqp_addr;
    SwarmAudioEvent evt = {0};

    evt.type = event_type;
    evt.msg.value_s32 = payload;
    AudioSynth_Update_0015(&seqp->evtq, &evt, 0);
}

void AudioSynth_Update_0006(s32 seqp_addr) {
    AudioSynth_PostPlayerEvent(seqp_addr, AUDIO_EVT_TYPE_STOP, 0);
}

void AudioSynth_Update_0007(s32 seqp_addr, s32 vol) {
    AudioSynth_PostPlayerEvent(seqp_addr, AUDIO_EVT_TYPE_VOL, vol);
}

void AudioSynth_Update_0008(s32 seqp_addr, s32 channel, s8 reverb) {
    SwarmSeqPlayer *seqp = (SwarmSeqPlayer *)(uintptr_t)seqp_addr;
    SwarmAudioEvent evt = {0};

    evt.type = AUDIO_EVT_TYPE_MIDI;
    evt.msg.midi.ticks = 0;
    evt.msg.midi.status = (u8)((u32)channel | AUDIO_MIDI_CC_STATUS_BASE);
    evt.msg.midi.byte1 = AUDIO_MIDI_CC_REVERB;
    evt.msg.midi.byte2 = (u8)reverb;
    AudioSynth_Update_0015(&seqp->evtq, &evt, 0);
}

/* Original binary bytes at this slot decode as non-executable ASCII debug string padding ("ooshVertex_t"). */
void AudioSynth_Step_0009(s32 unused) {
    (void)unused;
}

void AudioSynth_Update_0010(s32 seqp_addr, s32 seq_handle) {
    AudioSynth_PostPlayerEvent(seqp_addr, AUDIO_EVT_TYPE_SEQ_SET, seq_handle);
}

void AudioSynth_Update_0011(s32 seqp_addr, s16 tempo_val) {
    SwarmSeqPlayer *seqp = (SwarmSeqPlayer *)(uintptr_t)seqp_addr;
    SwarmAudioEvent evt = {0};

    evt.type = AUDIO_EVT_TYPE_TEMPO_VAL;
    evt.msg.value_s16 = tempo_val;
    AudioSynth_Update_0015(&seqp->evtq, &evt, 0);
}

void AudioSynth_Update_0012(s32 seqp_addr) {
    AudioSynth_PostPlayerEvent(seqp_addr, AUDIO_EVT_TYPE_FLUSH, 0);
}

void AudioSynth_Update_0013(void *evtq_raw, s32 items_addr, s32 count) {
    SwarmAudioEventQueue *evtq = evtq_raw;
    SwarmAudioEventNode *items = (SwarmAudioEventNode *)(uintptr_t)items_addr;
    s32 i;

    evtq->event_count = 0;
    evtq->alloc_list.next = NULL;
    evtq->alloc_list.prev = NULL;
    evtq->free_list.next = NULL;
    evtq->free_list.prev = NULL;

    for (i = 0; i < count; i++) {
        SwarmListNode_InsertAfter(&items[i].node, &evtq->free_list);
    }
}

s32 AudioSynth_Update_0014(void *evtq_raw, void *out_evt_raw) {
    SwarmAudioEventQueue *evtq = evtq_raw;
    SwarmAudioEvent *out_evt = out_evt_raw;
    s32 saved_mask = __osSdkHelper_103(1);
    void *head_raw = evtq->alloc_list.next;
    SwarmAudioEventNode *head = head_raw;
    s32 delta;

    if (head != NULL) {
        SwarmListNode_Unlink(&head->node);
        AudioSynth_Get_0018(&head->evt, out_evt, (s32)sizeof(SwarmAudioEvent));
        SwarmListNode_InsertAfter(&head->node, &evtq->free_list);
        delta = head->delta;
    } else {
        out_evt->type = AUDIO_EVT_TYPE_NONE;
        delta = 0;
    }

    __osSdkHelper_103(saved_mask);
    return delta;
}

s32 AudioSynth_Update_0015(void *evtq_raw, void *evt_raw, s32 delta) {
    SwarmAudioEventQueue *evtq = evtq_raw;
    s32 clear_tail_delta = 0;
    s32 saved_mask = __osSdkHelper_103(1);
    void *item_raw = evtq->free_list.next;
    SwarmAudioEventNode *item = item_raw;

    if (item != NULL) {
        SwarmListNode_Unlink(&item->node);
        AudioSynth_Get_0018(evt_raw, &item->evt, (s32)sizeof(SwarmAudioEvent));
        if (delta == AUDIO_DELTA_APPEND_END) {
            clear_tail_delta = 1;
        }
        item->delta = delta;
        AudioSynth_InsertEventNode(evtq, item, clear_tail_delta);
    }

    return __osSdkHelper_103(saved_mask);
}

void AudioSynth_Update_0016(void *evtq_raw) {
    SwarmAudioEventQueue *evtq = evtq_raw;
    s32 saved_mask = __osSdkHelper_103(1);
    void *cur_raw = evtq->alloc_list.next;

    while (cur_raw != NULL) {
        SwarmListNode *cur = cur_raw;
        void *next_raw = cur->next;

        SwarmListNode_Unlink(cur);
        SwarmListNode_InsertAfter(cur, &evtq->free_list);
        cur_raw = next_raw;
    }

    __osSdkHelper_103(saved_mask);
}
