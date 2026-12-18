/* Virtual memory TLB paging threads, page/region list management, COP0 TLB accessors, and compressed MIDI sequence stream parsing. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "boot/tlb_threads_midi_stream.h"

static BootTlbSlot sBootTlbSlots[BOOT_TLB_SLOT_COUNT];
static u32 sLastTlbIndex = 0U;

static void SysInit_ClearTlbSlot(s32 index) {
    u32 slot = (u32)index & (BOOT_TLB_SLOT_COUNT - 1U);

    sBootTlbSlots[slot].entry_hi = BOOT_TLB_ENTRYHI_INVALID;
    sBootTlbSlots[slot].entry_lo0 = 0U;
    sBootTlbSlots[slot].entry_lo1 = 0U;
}

static void SysInit_PushFrameTail(BootPageFrame *frame) {
    void *tail_raw = gBootState_0064;
    BootPageFrame **tail_slot = tail_raw;

    frame->next = NULL;
    frame->prev = *tail_slot;
    if (*tail_slot != NULL) {
        (*tail_slot)->next = frame;
    }
    *tail_slot = frame;
    if (gBootState_0063 == 0U) {
        gBootState_0063 = (u32)(uintptr_t)frame;
    }
}

static void SysInit_PushFrameHead(BootPageFrame *frame) {
    void *tail_raw = gBootState_0064;
    BootPageFrame **tail_slot = tail_raw;
    BootPageFrame *head = (BootPageFrame *)(uintptr_t)gBootState_0063;

    frame->prev = NULL;
    frame->next = head;
    if (head != NULL) {
        head->prev = frame;
    }
    gBootState_0063 = (u32)(uintptr_t)frame;
    if (*tail_slot == NULL) {
        *tail_slot = frame;
    }
}

void SysInit_Update_0033(void) {
    u8 *stack_base = gBootState_0054;
    void *dma_thread = stack_base - BOOT_DMA_THREAD_OFFSET;

    AnimPose_Get_0096(gBootState_0054, (s8)BOOT_DMA_THREAD_ID, BOOT_THREAD_STACK_BYTES);
    __osSdkHelper_071(
        dma_thread,
        BOOT_DMA_THREAD_ID,
        SysInit_Update_0034,
        0,
        gBootState_0054 + BOOT_THREAD_STACK_BYTES,
        BOOT_DMA_THREAD_PRI
    );
    osStartThread(dma_thread);

    for (;;) {
        void *mesg_raw = NULL;
        BootManagerMesg *mesg;

        osRecvMesg(&gBootState_0053, &mesg_raw, 1);
        mesg = mesg_raw;
        switch (mesg->type) {
            case BOOT_MGR_MSG_FAULT:
                SysInit_Update_0027();
                break;

            case BOOT_MGR_MSG_PAGE_IN:
                SysInit_Update_0042(mesg);
                break;

            case BOOT_MGR_MSG_UNMAP_REGION:
                SysInit_Update_0040(mesg);
                break;

            case BOOT_MGR_MSG_MAP_REGION:
                SysInit_Update_0041(mesg);
                break;

            default:
                break;
        }
    }
}

void SysInit_Update_0034(void) {
    u32 unused_mq[6];
    void *unused_mesg = NULL;
    void *page_pool_raw = &gBootState_0071;
    u8 *page_pool = page_pool_raw;

    __osSdkHelper_070(unused_mq, &unused_mesg, 1);

    for (;;) {
        void *req_raw = NULL;
        BootPageRequest *req;

        osRecvMesg(&gBootState_0062, &req_raw, 1);
        req = req_raw;

        if (*req->page_slot_ptr == BOOT_PAGE_SLOT_EMPTY) {
            u8 *dst = page_pool + ((u32)req->frame->frame_idx << 12);

            CoreTable_Update_0019(
                &gCoreState_0039,
                req->rom_addr,
                (req->size + 1U) & ~1U,
                (s32)(uintptr_t)dst
            );
            osInvalICache(dst, BOOT_PAGE_SIZE);
            osInvalDCache(dst, BOOT_PAGE_SIZE);
        }

        req->status = 1;
        osSendMesg(&gBootState_0053, req, 1);
    }
}

void SysInit_Get_0035(void *list_ptr, void *node_ptr) {
    BootPageList *list = list_ptr;
    BootPageFrame *node = node_ptr;

    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else {
        list->head = node->next;
        node->next->prev = NULL;
    }

    if (node->next != NULL) {
        node->next->prev = node->prev;
    } else {
        list->tail = node->prev;
        node->prev->next = NULL;
    }
}

void SysInit_Get_0036(void *list_ptr, void *node_ptr) {
    BootPageList *list = list_ptr;
    BootPageFrame *node = node_ptr;

    node->next = NULL;
    node->prev = list->tail;
    if (list->tail != NULL) {
        list->tail->next = node;
    }
    list->tail = node;
    if (list->head == NULL) {
        list->head = node;
    }
}

void SysInit_Get_0037(void *list_ptr, void *node_ptr) {
    BootPageList *list = list_ptr;
    BootPageFrame *node = node_ptr;

    node->prev = NULL;
    node->next = list->head;
    if (list->head != NULL) {
        list->head->prev = node;
    }
    list->head = node;
    if (list->tail == NULL) {
        list->tail = node;
    }
}

s32 SysInit_Get_0038(s32 vpage) {
    void *head_raw = &gBootState_0069;
    BootRegionNode *node = head_raw;
    u32 target = (u32)vpage;

    while (node != NULL) {
        u32 base = (u32)node->base_page;

        if ((target >= base) && (target < (base + (u32)node->page_count))) {
            break;
        }
        node = node->next;
    }

    return (s32)(uintptr_t)node;
}

s32 SysInit_Update_0039(void) {
    BootPageFrame *frame = (BootPageFrame *)(uintptr_t)gBootState_0063;
    void *tail_raw = gBootState_0064;
    BootPageFrame **tail_slot = tail_raw;

    if (frame->prev != NULL) {
        frame->prev->next = frame->next;
    } else {
        gBootState_0063 = (u32)(uintptr_t)frame->next;
        frame->next->prev = NULL;
    }

    if (frame->next != NULL) {
        frame->next->prev = frame->prev;
    } else {
        *tail_slot = frame->prev;
        frame->prev->next = NULL;
    }

    SysInit_Update_0026(frame, 0);

    if (frame->vpage != BOOT_VPAGE_NONE) {
        s32 region_addr = SysInit_Get_0038((s32)frame->vpage);
        BootRegionNode *region = (BootRegionNode *)(uintptr_t)(u32)region_addr;

        region->page_table[frame->vpage - region->base_page] = BOOT_PAGE_SLOT_EMPTY;
        frame->vpage = BOOT_VPAGE_NONE;
    }

    frame->reserved_0c = 0U;
    return (s32)(uintptr_t)frame;
}

void SysInit_Update_0040(void *req_ptr) {
    BootRegionUnmapReq *req = req_ptr;
    void *head_raw = &gBootState_0069;
    BootRegionNode *cur = head_raw;
    BootRegionNode *prev = NULL;
    u32 target_page = req->vaddr >> 12;
    void *frames_raw = gBootState_0055;
    BootPageFrame *frames = frames_raw;
    s32 page_idx;

    while (cur != NULL) {
        if ((u32)cur->base_page == target_page) {
            break;
        }
        prev = cur;
        cur = cur->next;
    }

    if (prev != NULL) {
        prev->next = cur->next;
    }

    for (page_idx = 0; page_idx < (s32)cur->page_count; page_idx++) {
        u8 frame_idx = cur->page_table[page_idx];

        if (frame_idx != BOOT_PAGE_SLOT_EMPTY) {
            SysInit_Update_0026(&frames[frame_idx], 0);
            frames[frame_idx].vpage = BOOT_VPAGE_NONE;
        }
    }

    osSendMesg(req->reply_mq, cur, 1);
}

void SysInit_Update_0041(void *req_ptr) {
    BootRegionMapReq *req = req_ptr;
    s32 page_count = (req->size_bytes + 0xFFF) / BOOT_PAGE_SIZE;
    s32 even_pages = (page_count + 1) & ~1;
    BootRegionNode *node = req->node;
    void *trailing_bytes = node + 1;
    void *head_raw = &gBootState_0069;
    BootRegionNode *cur = head_raw;
    BootRegionNode *tail = NULL;
    u16 next_base = 0U;
    s32 i;
    BootByteSlot *mapped_vaddr;

    node->page_table = trailing_bytes;

    while (cur != NULL) {
        tail = cur;
        cur = tail->next;
        next_base = (u16)(tail->base_page + tail->page_count);
    }

    if ((next_base & 1U) != 0U) {
        next_base++;
    }

    node->base_page = next_base;
    node->page_count = (u16)page_count;
    node->next = NULL;
    tail->next = node;

    for (i = 0; i < even_pages; i++) {
        node->page_table[i] = BOOT_PAGE_SLOT_EMPTY;
    }

    mapped_vaddr = (BootByteSlot *)(uintptr_t)((u32)next_base << 12);
    osSendMesg(req->reply_mq, mapped_vaddr, 1);
}

void SysInit_Update_0042(void *req_ptr) {
    BootPageRequest *req = req_ptr;
    BootPageFrame *frame = req->frame;

    if (*req->page_slot_ptr == BOOT_PAGE_SLOT_EMPTY) {
        BootByteSlot *page_vaddr = (BootByteSlot *)(uintptr_t)((u32)req->vpage << 12);

        SysInit_PushFrameTail(frame);
        SysInit_Update_0025((s16)req->vpage, frame, req->page_slot_ptr);
        osInvalICache(page_vaddr, BOOT_PAGE_SIZE);
        osInvalDCache(page_vaddr, BOOT_PAGE_SIZE);
    } else {
        SysInit_PushFrameHead(frame);
    }

    req->thread->state = BOOT_THREAD_STATE_READY;
    osStartThread(req->thread);
    osSendMesg(&gBootState_0061, req, 1);
}

s32 SysInit_Step_0043(s32 index, s32 page_mask, s32 entry_hi, s32 paddr0, s32 paddr1, s32 flags) {
    u32 attr = ((u32)flags & BOOT_TLB_ATTR_FLAGS_MASK) | BOOT_TLB_ATTR_CACHED_MASK;
    u32 slot = (u32)index & (BOOT_TLB_SLOT_COUNT - 1U);

    sLastTlbIndex = slot;
    if ((paddr0 & paddr1) == -1) {
        SysInit_ClearTlbSlot(index);
        return 0;
    }

    sBootTlbSlots[slot].page_mask = (u32)page_mask;
    sBootTlbSlots[slot].entry_hi = (u32)entry_hi;
    sBootTlbSlots[slot].entry_lo0 = (paddr0 == -1)
        ? BOOT_TLB_ENTRYLO_GLOBAL
        : (((u32)paddr0 >> 6) | attr);
    sBootTlbSlots[slot].entry_lo1 = (paddr1 == -1)
        ? BOOT_TLB_ENTRYLO_GLOBAL
        : (((u32)paddr1 >> 6) | attr);

    return 0;
}

void SysInit_Step_0044(void) {
    SysInit_ClearTlbSlot((s32)sLastTlbIndex);
}

void SysInit_Get_0045(void) {
    void *table_raw = kBootTable_0030;
    BootTlbDumpEntry *entries = table_raw;
    s32 slot;

    for (slot = 0; slot < BOOT_TLB_DUMP_COUNT; slot++) {
        const BootTlbSlot *tlb = &sBootTlbSlots[slot];

        entries[slot].page_mask_hi = (s16)(tlb->page_mask >> 13);
        entries[slot].vpage = (s16)(tlb->entry_hi >> 12);
        entries[slot].page0 = (s16)((tlb->entry_lo0 >> 6) - BOOT_TLB_PAGE_POOL_BASE);
        entries[slot].page1 = (s16)((tlb->entry_lo1 >> 6) - BOOT_TLB_PAGE_POOL_BASE);
    }
}

s32 SysInit_Update_0046(void *seq_ptr, s32 track, void *event_ptr) {
    BootMidiSeqState *seq = seq_ptr;
    BootMidiEvent *event = event_ptr;
    s32 seq_addr = (s32)(uintptr_t)seq;
    u8 first_byte = SysInit_Get_0048(seq_addr, track);

    if (first_byte == BOOT_MIDI_META_PREFIX) {
        u8 meta_type = SysInit_Get_0048(seq_addr, track);

        switch (meta_type) {
            case BOOT_MIDI_META_TEMPO:
                event->type = BOOT_MIDI_EVT_TEMPO;
                event->status = first_byte;
                event->data1 = meta_type;
                (void)SysInit_Get_0048(seq_addr, track);
                event->tempo_b0 = SysInit_Get_0048(seq_addr, track);
                event->tempo_b1 = SysInit_Get_0048(seq_addr, track);
                event->tempo_b2 = SysInit_Get_0048(seq_addr, track);
                seq->running_status[track] = 0U;
                break;

            case BOOT_MIDI_META_END_TRACK:
                seq->active_mask ^= (1U << (u32)track);
                event->type = (seq->active_mask != 0U)
                    ? BOOT_MIDI_EVT_TRACK_END
                    : BOOT_MIDI_EVT_SEQ_END;
                break;

            case BOOT_MIDI_META_LOOP_START:
                (void)SysInit_Get_0048(seq_addr, track);
                (void)SysInit_Get_0048(seq_addr, track);
                seq->running_status[track] = 0U;
                event->type = BOOT_MIDI_EVT_LOOP_START;
                break;

            case BOOT_MIDI_META_LOOP_END: {
                u8 *cursor = seq->track_ptrs[track];
                u8 loop_total = cursor[0];
                u8 remaining = cursor[1];

                if (remaining == 0U) {
                    cursor[1] = loop_total;
                    seq->track_ptrs[track] = cursor + 6;
                } else {
                    u32 back_offset;

                    if (remaining != BOOT_MIDI_META_PREFIX) {
                        cursor[1] = (u8)(remaining - 1U);
                    }
                    back_offset = ((u32)cursor[2] << 24) + ((u32)cursor[3] << 16) +
                                  ((u32)cursor[4] << 8) + (u32)cursor[5];
                    seq->track_ptrs[track] = (cursor + 6) - back_offset;
                }
                seq->running_status[track] = 0U;
                event->type = BOOT_MIDI_EVT_LOOP_END;
                break;
            }

            default:
                break;
        }
    } else {
        u8 status_hi;

        event->type = BOOT_MIDI_EVT_NOTE;
        if ((first_byte & 0x80U) != 0U) {
            event->status = first_byte;
            event->data1 = SysInit_Get_0048(seq_addr, track);
            seq->running_status[track] = first_byte;
        } else {
            event->data1 = first_byte;
            event->status = seq->running_status[track];
        }

        status_hi = event->status & 0xF0U;
        if ((status_hi != 0xC0U) && (status_hi != 0xD0U)) {
            event->data2 = SysInit_Get_0048(seq_addr, track);
            if ((event->status & 0xF0U) == 0x90U) {
                BootMidiNoteEvent *note_event = event_ptr;

                note_event->duration = SysInit_Update_0057(seq_addr, track);
            }
        } else {
            event->data2 = 0U;
        }
    }

    return 1;
}

void SysInit_Update_0047(void *seq_ptr, void *marker_ptr, u32 target_ticks) {
    BootMidiSeqRef *seq_ref = seq_ptr;
    BootMidiStateMarker *marker = marker_ptr;
    BootMidiSeqHeader *seq_data = seq_ref->seq_data;
    void *seq_bytes_raw = seq_data;
    u8 *seq_bytes = seq_bytes_raw;
    BootMidiSeqState state;
    BootMidiEvent event;
    u32 track;

    state.seq_data = seq_data;
    state.active_mask = 0U;
    state.last_delta = 0U;
    state.cur_tick = 0U;
    state.delta_valid = 1;

    for (track = 0U; track < BOOT_MIDI_TRACK_COUNT; track++) {
        u32 offset = seq_data->track_offsets[track];

        state.running_status[track] = 0U;
        state.loop_ptrs[track] = NULL;
        state.loop_counts[track] = 0U;
        if (offset != 0U) {
            state.active_mask |= (1U << track);
            state.track_ptrs[track] = seq_bytes + offset;
            state.next_event_ticks[track] = (u32)SysInit_Update_0057((s32)(uintptr_t)&state, (s32)track);
        } else {
            state.track_ptrs[track] = NULL;
        }
    }

    state.qnpt = 1.0f / (f32)seq_data->division;

    do {
        u32 min_ticks = 0xFFFFFFFFU;
        u32 best_track = 0U;

        marker->active_mask = state.active_mask;
        marker->cur_tick = state.cur_tick;
        marker->last_delta = state.last_delta;
        for (track = 0U; track < BOOT_MIDI_TRACK_COUNT; track++) {
            marker->track_ptrs[track] = state.track_ptrs[track];
            marker->loop_ptrs[track] = state.loop_ptrs[track];
            marker->loop_counts[track] = state.loop_counts[track];
            marker->running_status[track] = state.running_status[track];
            marker->next_event_ticks[track] = state.next_event_ticks[track];
        }

        for (track = 0U; track < BOOT_MIDI_TRACK_COUNT; track++) {
            if (((state.active_mask >> track) & 1U) != 0U) {
                if (state.delta_valid != 0) {
                    state.next_event_ticks[track] -= state.last_delta;
                }
                if (state.next_event_ticks[track] < min_ticks) {
                    min_ticks = state.next_event_ticks[track];
                    best_track = track;
                }
            }
        }

        SysInit_Update_0046(&state, (s32)best_track, &event);
        event.ticks = min_ticks;
        state.last_delta = min_ticks;
        state.cur_tick += min_ticks;
        if (event.type != BOOT_MIDI_EVT_TRACK_END) {
            state.next_event_ticks[best_track] += (u32)SysInit_Update_0057((s32)(uintptr_t)&state, (s32)best_track);
        }
        state.delta_valid = 1;
    } while ((event.type != BOOT_MIDI_EVT_SEQ_END) && (state.cur_tick < target_ticks));
}

u8 SysInit_Get_0048(s32 seq_addr, s32 track) {
    BootMidiSeqState *seq = (BootMidiSeqState *)(uintptr_t)(u32)seq_addr;
    u8 result;

    if (seq->loop_counts[track] != 0U) {
        result = *seq->loop_ptrs[track];
        seq->loop_ptrs[track]++;
        seq->loop_counts[track]--;
    } else {
        u8 *cursor = seq->track_ptrs[track];

        result = cursor[0];
        seq->track_ptrs[track] = cursor + 1;
        if (result == BOOT_MIDI_LZ_ESCAPE) {
            u8 next_byte = cursor[1];

            seq->track_ptrs[track] = cursor + 2;
            if (next_byte != BOOT_MIDI_LZ_ESCAPE) {
                u32 back_dist = (((u32)next_byte << 8) + (u32)cursor[2]) + 4U;

                seq->track_ptrs[track] = cursor + 4;
                seq->loop_ptrs[track] = (cursor + 4) - back_dist;
                seq->loop_counts[track] = cursor[3];
                result = *seq->loop_ptrs[track];
                seq->loop_ptrs[track]++;
                seq->loop_counts[track]--;
            }
        }
    }

    return result;
}
