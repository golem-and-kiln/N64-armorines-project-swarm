#ifndef BOOT_TLB_THREADS_MIDI_STREAM_H
#define BOOT_TLB_THREADS_MIDI_STREAM_H

#include "common.h"

#define BOOT_TLB_SLOT_COUNT        32U
#define BOOT_TLB_DUMP_COUNT        30
#define BOOT_TLB_PAGE_POOL_BASE    0x128U
#define BOOT_TLB_ENTRYHI_INVALID   0x80000000U
#define BOOT_TLB_ATTR_CACHED_MASK  0x18U
#define BOOT_TLB_ATTR_FLAGS_MASK   0x07U
#define BOOT_TLB_ENTRYLO_GLOBAL    0x01U

#define BOOT_PAGE_SIZE             0x1000
#define BOOT_PAGE_SLOT_EMPTY       0xFFU
#define BOOT_VPAGE_NONE            0xFFFFU
#define BOOT_THREAD_STACK_BYTES    0x200
#define BOOT_DMA_THREAD_OFFSET     0x230
#define BOOT_DMA_THREAD_ID         0x62
#define BOOT_DMA_THREAD_PRI        0x94
#define BOOT_THREAD_STATE_READY    2

#define BOOT_MGR_MSG_FAULT         0
#define BOOT_MGR_MSG_PAGE_IN       1
#define BOOT_MGR_MSG_UNMAP_REGION  2
#define BOOT_MGR_MSG_MAP_REGION    3

#define BOOT_MIDI_TRACK_COUNT      16U
#define BOOT_MIDI_EVT_NOTE         1
#define BOOT_MIDI_EVT_TEMPO        3
#define BOOT_MIDI_EVT_SEQ_END      4
#define BOOT_MIDI_EVT_TRACK_END    0x12
#define BOOT_MIDI_EVT_LOOP_START   0x13
#define BOOT_MIDI_EVT_LOOP_END     0x14

#define BOOT_MIDI_META_PREFIX      0xFFU
#define BOOT_MIDI_META_LOOP_END    0x2DU
#define BOOT_MIDI_META_LOOP_START  0x2EU
#define BOOT_MIDI_META_END_TRACK   0x2FU
#define BOOT_MIDI_META_TEMPO       0x51U
#define BOOT_MIDI_LZ_ESCAPE        0xFEU

/* Byte-granular view for converting integer addresses to void * without plain casts. */
typedef struct BootByteSlot {
    u8 byte;
} BootByteSlot;

/* Intrusive doubly-linked page frame node (16 bytes on N64). */
typedef struct BootPageFrame {
    struct BootPageFrame *next;
    struct BootPageFrame *prev;
    u16 vpage;
    u8 frame_idx;
    u8 tlb_slot;
    u32 reserved_0c;
} BootPageFrame;

/* Doubly-linked list head/tail pair for BootPageFrame chains. */
typedef struct BootPageList {
    BootPageFrame *head;
    BootPageFrame *tail;
} BootPageList;

/* Virtual memory region descriptor linked from gBootState_0069 (24 bytes on N64). */
typedef struct BootRegionNode {
    struct BootRegionNode *next;
    u16 base_page;
    u16 page_count;
    u32 reserved_08;
    u32 reserved_0c;
    u8 *page_table;
    u32 reserved_14;
} BootRegionNode;

/* Minimal view of an OSThread header for priority/state updates during paging. */
typedef struct BootThreadState {
    u8 reserved_00[0x12];
    s16 state;
    u8 reserved_14[3];
    u8 priority_or_id;
} BootThreadState;

/* Paging manager message header dispatched by SysInit_Update_0033. */
typedef struct BootManagerMesg {
    s16 type;
} BootManagerMesg;

/* Page-in request message handled by SysInit_Update_0034 and SysInit_Update_0042. */
typedef struct BootPageRequest {
    s16 status;
    u16 reserved_02;
    s32 rom_addr;
    u32 size;
    u16 vpage;
    u16 reserved_0e;
    BootPageFrame *frame;
    BootThreadState *thread;
    u8 *page_slot_ptr;
} BootPageRequest;

/* Virtual region unmap request handled by SysInit_Update_0040. */
typedef struct BootRegionUnmapReq {
    s16 type;
    u16 reserved_02;
    u32 vaddr;
    void *reply_mq;
} BootRegionUnmapReq;

/* Virtual region allocation request handled by SysInit_Update_0041. */
typedef struct BootRegionMapReq {
    s16 type;
    u16 reserved_02;
    s32 size_bytes;
    BootRegionNode *node;
    void *reply_mq;
} BootRegionMapReq;

/* Software model of one R4300i COP0 TLB entry. */
typedef struct BootTlbSlot {
    u32 page_mask;
    u32 entry_hi;
    u32 entry_lo0;
    u32 entry_lo1;
} BootTlbSlot;

/* Compact TLB diagnostic record populated by SysInit_Get_0045 (8 bytes). */
typedef struct BootTlbDumpEntry {
    s16 page_mask_hi;
    s16 vpage;
    s16 page0;
    s16 page1;
} BootTlbDumpEntry;

STATIC_ASSERT(sizeof(BootTlbDumpEntry) == 8, "BootTlbDumpEntry size mismatch");

/* Compressed MIDI sequence header with 16 track offsets and division. */
typedef struct BootMidiSeqHeader {
    u32 track_offsets[16];
    u32 division;
} BootMidiSeqHeader;

/* Sequence wrapper containing a pointer to the compressed sequence header. */
typedef struct BootMidiSeqRef {
    BootMidiSeqHeader *seq_data;
} BootMidiSeqRef;

/* Compressed MIDI sequence playback cursor state (0xF8 bytes on N64). */
typedef struct BootMidiSeqState {
    BootMidiSeqHeader *seq_data;
    u32 active_mask;
    f32 qnpt;
    u32 cur_tick;
    u32 last_delta;
    s32 delta_valid;
    u8 *track_ptrs[16];
    u8 *loop_ptrs[16];
    u8 loop_counts[16];
    u8 running_status[16];
    u32 next_event_ticks[16];
} BootMidiSeqState;

/* Saved compressed MIDI sequence marker state (0xEC bytes on N64). */
typedef struct BootMidiStateMarker {
    u32 active_mask;
    u32 cur_tick;
    u32 last_delta;
    u8 *track_ptrs[16];
    u8 *loop_ptrs[16];
    u8 loop_counts[16];
    u8 running_status[16];
    u32 next_event_ticks[16];
} BootMidiStateMarker;

/* Decoded compressed MIDI or meta event produced by SysInit_Update_0046. */
typedef struct BootMidiEvent {
    s16 type;
    u16 reserved_02;
    u32 ticks;
    u8 status;
    u8 data1;
    u8 data2;
    u8 tempo_b0;
    u8 tempo_b1;
    u8 tempo_b2;
    u8 reserved_0e[2];
} BootMidiEvent;

/* Overlay view when writing a 32-bit duration at offset 0x0C of BootMidiEvent. */
typedef struct BootMidiNoteEvent {
    s16 type;
    u16 reserved_02;
    u32 ticks;
    u8 status;
    u8 data1;
    u8 data2;
    u8 reserved_0b;
    s32 duration;
} BootMidiNoteEvent;

STATIC_ASSERT(sizeof(BootMidiEvent) == 0x10, "BootMidiEvent size mismatch");
STATIC_ASSERT(sizeof(BootMidiNoteEvent) == 0x10, "BootMidiNoteEvent size mismatch");

#endif /* BOOT_TLB_THREADS_MIDI_STREAM_H */
