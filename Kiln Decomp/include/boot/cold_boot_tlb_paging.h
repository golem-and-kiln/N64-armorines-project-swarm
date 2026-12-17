#ifndef BOOT_COLD_BOOT_TLB_PAGING_H
#define BOOT_COLD_BOOT_TLB_PAGING_H

#include "common.h"

#define BOOT_KSEG0_BASE              0x80000000U
#define BOOT_KSEG1_BASE              0xB0000000U
#define BOOT_PHYS_ADDR_MASK          0x03FFFFFFU

#define BOOT_ROM_RELOAD_BASE         0xB0001000U
#define BOOT_RDRAM_LOAD_BASE         0x80000400U
#define BOOT_ROM_RELOAD_WORDS        0x40000U
#define BOOT_ROM_RELOAD_WORDS_PTR    ((volatile const u32 *)(uintptr_t)BOOT_ROM_RELOAD_BASE)
#define BOOT_RDRAM_LOAD_WORDS_PTR    ((volatile u32 *)(uintptr_t)BOOT_RDRAM_LOAD_BASE)

#define BOOT_COLD_ENTRY_ADDR         0x80000400U
#define BOOT_EXT_RESET_HOOK_ADDR     0x80025000U

#define BOOT_RAM_SIZE_4MB            0x400000U
#define BOOT_RAM_SIZE_8MB            0x800000U
#define BOOT_EXPANSION_PAK_MIN_SIZE  0x4FFFFFU
#define BOOT_EXT_MEM_OFFSET_BASE     0x7FF80000U
#define BOOT_EXT_MEM_LOW_LIMIT       0x803FFFFFU
#define BOOT_EXT_BANK1_OFFSET        0x80040000U

#define BOOT_PRESERVE_TAG_SIZE       0x10U
#define BOOT_PRESERVE_BOOT_SIZE      0x1B0U
#define BOOT_PRESERVE_WORLD93_SIZE   0x190U
#define BOOT_PRESERVE_BOOT46_SIZE    0x5800U
#define BOOT_PRESERVE_BOOT45_SIZE    0x5000U
#define BOOT_PRESERVE_WORLD99_SIZE   0x90U

#define BOOT_PAGE_SIZE               0x1000
#define BOOT_PAGE_FRAME_COUNT        24U
#define BOOT_DMA_REQ_COUNT           8U
#define BOOT_MGR_MESG_BUF_COUNT      0x21
#define BOOT_PAGE_SLOT_EMPTY         0xFFU
#define BOOT_VPAGE_NONE              0xFFFFU

#define BOOT_INITIAL_REGION_BASE     0x400U
#define BOOT_INITIAL_REGION_PAGES    0x80U
#define BOOT_INITIAL_REGION_ROM_OFF  0xC6000
#define BOOT_INITIAL_REGION_ROM_LEN  0x3D800U
#define BOOT_INITIAL_REGION_ROM_ADDR (BOOT_KSEG1_BASE | (u32)BOOT_INITIAL_REGION_ROM_OFF)

#define BOOT_TLB_FIXED_SLOT          0
#define BOOT_TLB_FIXED_PAGEMASK      0x7E000
#define BOOT_TLB_FIXED_VADDR         0x400000
#define BOOT_TLB_ATTR_DEFAULT        7
#define BOOT_TLB_CART_SLOT           0x1F
#define BOOT_TLB_CART_PAGEMASK       0x1FE000
#define BOOT_TLB_CART_VADDR          0x200000
#define BOOT_TLB_CART_PADDR1         0x100000

#define BOOT_MGR_THREAD_ID           0x63
#define BOOT_MGR_THREAD_PRI          0x93
#define BOOT_MGR_STACK_BYTES         0x200
#define BOOT_EVENT_FAULT             0x0CU
#define BOOT_THREAD_STATE_READY      2
#define BOOT_CAUSE_EXCCODE_MASK      0x7CU
#define BOOT_EXCCODE_TLB_MOD         4U
#define BOOT_EXCCODE_TLB_LOAD        8U

#define BOOT_MGR_MSG_FAULT           0
#define BOOT_MGR_MSG_UNMAP_REGION    2
#define BOOT_MGR_MSG_MAP_REGION      3

#define BOOT_ALLOC_FLAGS_REGION      3
#define BOOT_MIN_AGE_SENTINEL        0x80000000U
#define BOOT_CYCLES_TO_USEC_NUM      64ULL
#define BOOT_CYCLES_TO_USEC_DEN      3000ULL
#define BOOT_USEC_TO_SEC_SCALE       9.999999974752427e-07f
#define BOOT_FAULT_RESET_DELAY_SEC   2.0f

typedef void (*BootCodeEntryFn)(void);

/* 32-bit word view for BSS clearing from integer addresses without plain casts. */
typedef struct BootVmWordSlot {
    u32 word;
} BootVmWordSlot;

/* Saved 84-byte (21-word) render slot block captured across state transitions. */
typedef struct ColdBootTlbPagingSavedBlock {
    u32 words[21];
} ColdBootTlbPagingSavedBlock;

STATIC_ASSERT(sizeof(ColdBootTlbPagingSavedBlock) == 0x54, "ColdBootTlbPagingSavedBlock size mismatch");

/* Saved 3-word integer/fixed vector captured per render slot. */
typedef struct ColdBootTlbPagingSavedVec3 {
    s32 x;
    s32 y;
    s32 z;
} ColdBootTlbPagingSavedVec3;

STATIC_ASSERT(sizeof(ColdBootTlbPagingSavedVec3) == 0x0C, "ColdBootTlbPagingSavedVec3 size mismatch");

/* Per-viewport render slot state (0xD18 bytes per slot). */
typedef struct ColdBootTlbPagingRenderSlot {
    u32 pad_00;             /* 0x00: unreferenced padding */
    ColdBootTlbPagingSavedVec3 vec;     /* 0x04: active 3-word vector */
    u32 resource_ptr;            /* 0x10: active render-set resource pointer */
    u32 pad_14[18];         /* 0x14: unreferenced padding */
    f32 yaw;                     /* 0x5C: actor facing yaw angle in radians */
    u32 pad_60[326];        /* 0x60: unreferenced padding */
    ColdBootTlbPagingSavedBlock block;  /* 0x578: active 21-word render state block */
    u32 pad_5cc[467];       /* 0x5CC: unreferenced padding */
} ColdBootTlbPagingRenderSlot;

STATIC_ASSERT(sizeof(ColdBootTlbPagingRenderSlot) == 0xD18, "ColdBootTlbPagingRenderSlot size mismatch");
STATIC_ASSERT(offsetof(ColdBootTlbPagingRenderSlot, vec) == 0x04, "ColdBootTlbPagingRenderSlot vec mismatch");
STATIC_ASSERT(offsetof(ColdBootTlbPagingRenderSlot, resource_ptr) == 0x10, "ColdBootTlbPagingRenderSlot resource_ptr mismatch");
STATIC_ASSERT(offsetof(ColdBootTlbPagingRenderSlot, yaw) == 0x5C, "ColdBootTlbPagingRenderSlot yaw mismatch");
STATIC_ASSERT(offsetof(ColdBootTlbPagingRenderSlot, block) == 0x578, "ColdBootTlbPagingRenderSlot block mismatch");

/* Render slot controller header at gRenderState_0108. */
typedef struct ColdBootTlbPagingRenderState {
    u32 pad_00;             /* 0x00: unreferenced padding */
    u32 slots_addr;              /* 0x04: base address of ColdBootTlbPagingRenderSlot array */
    s32 slot_count;              /* 0x08: number of active render slots */
} ColdBootTlbPagingRenderState;

STATIC_ASSERT(offsetof(ColdBootTlbPagingRenderState, slots_addr) == 0x04, "ColdBootTlbPagingRenderState slots_addr mismatch");
STATIC_ASSERT(offsetof(ColdBootTlbPagingRenderState, slot_count) == 0x08, "ColdBootTlbPagingRenderState slot_count mismatch");

/* Camera/render snapshot override state at gBootState_0048 (0x1B0 bytes). */
typedef struct ColdBootTlbPagingBootState {
    s32 active;                         /* 0x000: non-zero when override mode is active */
    s32 mode;                           /* 0x004: 0=off, 1=full restore, 2=block-only */
    s32 countdown;                      /* 0x008: frame timer */
    s32 target_actor_id;                /* 0x00C: tracked actor identifier */
    ColdBootTlbPagingSavedBlock saved_blocks[4]; /* 0x010: per-slot saved 0x54-byte blocks */
    ColdBootTlbPagingSavedVec3 saved_vecs[4];  /* 0x160: per-slot saved 3-word vectors */
    f32 saved_floats[4];                /* 0x190: per-slot saved f32 parameters */
    s32 saved_ids[4];                   /* 0x1A0: per-slot saved resource indices */
} ColdBootTlbPagingBootState;

STATIC_ASSERT(sizeof(ColdBootTlbPagingBootState) == 0x1B0, "ColdBootTlbPagingBootState size mismatch");
STATIC_ASSERT(offsetof(ColdBootTlbPagingBootState, saved_blocks) == 0x10, "ColdBootTlbPagingBootState saved_blocks mismatch");
STATIC_ASSERT(offsetof(ColdBootTlbPagingBootState, saved_vecs) == 0x160, "ColdBootTlbPagingBootState saved_vecs mismatch");
STATIC_ASSERT(offsetof(ColdBootTlbPagingBootState, saved_floats) == 0x190, "ColdBootTlbPagingBootState saved_floats mismatch");
STATIC_ASSERT(offsetof(ColdBootTlbPagingBootState, saved_ids) == 0x1A0, "ColdBootTlbPagingBootState saved_ids mismatch");

/* Virtual memory paging diagnostics exported by SysInit_Get_0032 (0x20 bytes). */
typedef struct BootVmStats {
    u32 fault_count;
    u32 page_in_count;
    u32 last_fault_vaddr;
    u32 pad_0c;             /* 0x0C: unreferenced padding */
    u32 max_frame_age;
    u32 min_frame_age;
    u32 oldest_frame_age;
    u32 total_mapped_bytes;
} BootVmStats;

STATIC_ASSERT(sizeof(BootVmStats) == 0x20, "BootVmStats size mismatch");

/* Paging manager message header dispatched on gBootState_0053. */
typedef struct BootVmManagerMesg {
    s16 type;
    u16 reserved_02;
} BootVmManagerMesg;

STATIC_ASSERT(sizeof(BootVmManagerMesg) == 0x04, "BootVmManagerMesg size mismatch");

/* Intrusive doubly-linked page frame node (16 bytes on N64). */
typedef struct BootVmPageFrame {
    struct BootVmPageFrame *next;
    struct BootVmPageFrame *prev;
    u16 vpage;
    u8 frame_idx;
    u8 tlb_slot;
    u32 age;
} BootVmPageFrame;

/* Virtual memory region descriptor linked from gBootState_0069 (24 bytes on N64). */
typedef struct BootVmRegionNode {
    struct BootVmRegionNode *next;
    u16 base_page;
    u16 page_count;
    u32 rom_addr;
    void *alloc_entry;
    u8 *page_table;
    u32 pad_14;             /* 0x14: unreferenced padding */
} BootVmRegionNode;

/* Cache allocation handle whose first field points to the allocated payload. */
typedef struct BootVmAllocHandle {
    BootVmRegionNode *node;
} BootVmAllocHandle;

/* Faulted OSThread view exposing state, priority/id, cause, and badvaddr. */
typedef struct BootVmThreadView {
    u8 reserved_00[0x12];
    s16 state;
    u8 reserved_14[3];
    u8 priority_or_id;
    u8 reserved_18[0x108];
    u32 cause;
    u32 badvaddr;
} BootVmThreadView;

/* Page-in DMA request queued to gBootState_0062 (28 bytes on N64). */
typedef struct BootVmPageRequest {
    s16 status;
    u16 vpage;
    s32 rom_addr;
    u32 size;
    u16 req_vpage;
    u16 reserved_0e;
    BootVmPageFrame *frame;
    BootVmThreadView *thread;
    u8 *page_slot_ptr;
} BootVmPageRequest;

/* Virtual region allocation request sent by SysInit_Update_0030. */
typedef struct BootVmRegionMapReq {
    s16 type;
    u16 reserved_02;
    s32 size_bytes;
    BootVmRegionNode *node;
    void *reply_mq;
} BootVmRegionMapReq;

/* Virtual region unmap request sent by SysInit_Update_0031. */
typedef struct BootVmRegionUnmapReq {
    s16 type;
    u16 reserved_02;
    u32 vaddr;
    void *reply_mq;
} BootVmRegionUnmapReq;

/* Shadow state for one paired R4300i TLB slot (4 bytes at gBootState_0066). */
typedef struct BootVmTlbShadow {
    u16 even_vpage;
    u8 frame0;
    u8 frame1;
} BootVmTlbShadow;

STATIC_ASSERT(sizeof(BootVmTlbShadow) == 4, "BootVmTlbShadow size mismatch");

/* Round-robin TLB slot cursor state at gBootState_0070. */
typedef struct BootVmTlbCursor {
    u16 cursor;
    u16 wrap_base;
} BootVmTlbCursor;

STATIC_ASSERT(sizeof(BootVmTlbCursor) == 4, "BootVmTlbCursor size mismatch");

/* Contiguous 0xCF8-byte VM paging control block anchored at gBootState_0050. */
typedef struct BootVmControlBlock {
    BootVmStats stats;                       /* 0x000: diagnostic counters */
    BootVmManagerMesg fault_mesg;            /* 0x020: OS_EVENT_FAULT message */
    u8 mgr_mq[0x18];                         /* 0x024: gBootState_0053 OSMesgQueue */
    u32 mgr_mesg_buf[BOOT_MGR_MESG_BUF_COUNT]; /* 0x03C: manager queue buffer */
    u8 mgr_thread[0x230];                    /* 0x0C0: paging manager OSThread */
    u8 mgr_thread_stack[BOOT_MGR_STACK_BYTES]; /* 0x2F0: paging manager stack */
    u8 dma_thread[0x230];                    /* 0x4F0: DMA worker OSThread */
    u8 dma_thread_stack[BOOT_MGR_STACK_BYTES]; /* 0x720: gBootState_0054 DMA stack */
    u8 frames_storage[BOOT_PAGE_FRAME_COUNT * 0x10]; /* 0x920: gBootState_0055 frames */
    u8 dma_free_mq[0x18];                    /* 0xAA0: gBootState_0061 free request queue */
    u32 dma_free_buf[BOOT_DMA_REQ_COUNT];    /* 0xAB8: free queue buffer */
    u8 dma_req_mq[0x18];                     /* 0xAD8: gBootState_0062 pending DMA queue */
    u32 dma_req_buf[BOOT_DMA_REQ_COUNT];     /* 0xAF0: pending queue buffer */
    u8 requests_storage[BOOT_DMA_REQ_COUNT * 0x1C]; /* 0xB10: 8 BootVmPageRequest slots */
    u32 frame_list_head;                     /* 0xBF0: gBootState_0063 LRU head */
    u32 frame_list_tail;                     /* 0xBF4: gBootState_0064 LRU tail */
    u8 initial_page_table[BOOT_INITIAL_REGION_PAGES]; /* 0xBF8: gBootState_0065 */
    BootVmTlbShadow tlb_shadows[BOOT_PAGE_FRAME_COUNT]; /* 0xC78: gBootState_0066..0068 */
    u8 initial_region_storage[0x18];         /* 0xCD8: gBootState_0069 root region */
    BootVmTlbCursor tlb_cursor;              /* 0xCF0: gBootState_0070 */
    u32 pad_cf4;                        /* 0xCF4: unreferenced padding */
} BootVmControlBlock;

STATIC_ASSERT(sizeof(BootVmControlBlock) == 0xCF8, "BootVmControlBlock size mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, fault_mesg) == 0x020, "fault_mesg offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, mgr_mq) == 0x024, "mgr_mq offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, mgr_thread) == 0x0C0, "mgr_thread offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, mgr_thread_stack) == 0x2F0, "mgr_thread_stack offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, frames_storage) == 0x920, "frames_storage offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, dma_free_mq) == 0xAA0, "dma_free_mq offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, dma_req_mq) == 0xAD8, "dma_req_mq offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, requests_storage) == 0xB10, "requests_storage offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, frame_list_head) == 0xBF0, "frame_list_head offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, frame_list_tail) == 0xBF4, "frame_list_tail offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, initial_page_table) == 0xBF8, "initial_page_table offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, tlb_shadows) == 0xC78, "tlb_shadows offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, initial_region_storage) == 0xCD8, "initial_region_storage offset mismatch");
STATIC_ASSERT(offsetof(BootVmControlBlock, tlb_cursor) == 0xCF0, "tlb_cursor offset mismatch");

#endif /* BOOT_COLD_BOOT_TLB_PAGING_H */
