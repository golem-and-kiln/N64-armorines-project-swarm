/* Render state snapshot, cold-boot ROM reload/memory sizing, and virtual memory TLB paging setup and fault handling. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "boot/cold_boot_tlb_paging.h"

static s32 SysInit_IsAddrInHalfOpenRange(u32 addr, const void *base, u32 size) {
    u32 start = (u32)(uintptr_t)base;

    return (addr >= start && addr < (start + size)) ? 1 : 0;
}

static void SysInit_UnlinkFrame(BootVmPageFrame *frame) {
    void *tail_raw = gBootState_0064;
    BootVmPageFrame **tail_slot = tail_raw;

    if (frame->prev != NULL) {
        frame->prev->next = frame->next;
    } else {
        gBootState_0063 = (u32)(uintptr_t)frame->next;
        if (frame->next != NULL) {
            frame->next->prev = NULL;
        }
    }

    if (frame->next != NULL) {
        frame->next->prev = frame->prev;
    } else {
        *tail_slot = frame->prev;
        if (frame->prev != NULL) {
            frame->prev->next = NULL;
        }
    }
}

static void SysInit_AppendFrame(BootVmPageFrame *frame) {
    void *tail_raw = gBootState_0064;
    BootVmPageFrame **tail_slot = tail_raw;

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

static void SysInit_SyncTlbShadow(const BootVmTlbShadow *shadow, u8 tlb_slot) {
    u32 pool_phys = (u32)(uintptr_t)&gBootState_0071 & BOOT_PHYS_ADDR_MASK;
    s32 paddr0 = (shadow->frame0 != BOOT_PAGE_SLOT_EMPTY)
        ? (s32)(pool_phys + ((u32)shadow->frame0 << 12))
        : -1;
    s32 paddr1 = (shadow->frame1 != BOOT_PAGE_SLOT_EMPTY)
        ? (s32)(pool_phys + ((u32)shadow->frame1 << 12))
        : -1;

    SysInit_Step_0043(
        (s32)tlb_slot,
        0,
        (s32)((u32)shadow->even_vpage << 12),
        paddr0,
        paddr1,
        BOOT_TLB_ATTR_DEFAULT
    );
}

static void SysInit_WaitSeconds(f32 duration_sec) {
    u64 start_ticks = __osSdkHelper_074();
    f32 elapsed_sec;

    do {
        u64 now_ticks = __osSdkHelper_074();
        u64 elapsed_ticks = now_ticks - start_ticks;
        u64 elapsed_usec = (elapsed_ticks * BOOT_CYCLES_TO_USEC_NUM) / BOOT_CYCLES_TO_USEC_DEN;

        elapsed_sec = (f32)elapsed_usec * BOOT_USEC_TO_SEC_SCALE;
    } while (elapsed_sec < duration_sec);
}

void SysInit_Update_0017(void) {
    void *render_raw = gRenderState_0108;
    const ColdBootTlbPagingRenderState *render_state = render_raw;
    void *boot_raw = gBootState_0048;
    ColdBootTlbPagingBootState *boot_state = boot_raw;
    ColdBootTlbPagingRenderSlot *slots = (ColdBootTlbPagingRenderSlot *)(uintptr_t)render_state->slots_addr;
    s32 slot_index;

    for (slot_index = 0; slot_index < render_state->slot_count; slot_index++) {
        const ColdBootTlbPagingRenderSlot *slot = &slots[slot_index];

        boot_state->saved_blocks[slot_index] = slot->block;
        boot_state->saved_vecs[slot_index] = slot->vec;
        boot_state->saved_floats[slot_index] = slot->yaw;
        boot_state->saved_ids[slot_index] = (s32)(uintptr_t)RenderSet_Update_0013(
            gSceneRegistry,
            (s32)slot->resource_ptr
        );
    }
}

s32 SysInit_Update_0018(void) {
    char boot_tag[16];
    void *probe_raw = MissionCore_Update_0001;
    volatile u32 *exp_probe = probe_raw;
    void *ram_size_raw = kAnimTable_0014;
    u32 *ram_size_ptr = ram_size_raw;
    u32 probe_val;
    u32 bss_addr;

    memcpy(boot_tag, "systembootdone", 15);
    AnimPose_Get_0096(&boot_tag[15], 0, 1);

    if (AnimPose_Get_0115(kCoreTable_0028, boot_tag) == 0) {
        gCoreState_0146 = 0;
    } else {
        gCoreState_0146 = 1;
        AnimPose_Get_0114(kCoreTable_0028, boot_tag);
    }

    if (gCoreState_0146 == 0) {
        volatile const u32 *rom_words = BOOT_ROM_RELOAD_WORDS_PTR;
        volatile u32 *ram_words = BOOT_RDRAM_LOAD_WORDS_PTR;
        u32 word_index;

        for (word_index = 0U; word_index < BOOT_ROM_RELOAD_WORDS; word_index++) {
            u32 target_addr = (u32)(uintptr_t)&ram_words[word_index];

            while ((SWARM_PI_STATUS_REG & SWARM_PI_STATUS_BUSY) != 0U) {
            }

            if (SysInit_Get_0020((s32)target_addr) != 0) {
                ram_words[word_index] = rom_words[word_index];
            }
        }
    }

    for (bss_addr = (u32)(uintptr_t)kAnimTable_0018; bss_addr < (u32)(uintptr_t)&gCoreState_0156; bss_addr += 4U) {
        if (SysInit_Get_0020((s32)bss_addr) != 0) {
            BootVmWordSlot *bss_word = (BootVmWordSlot *)(uintptr_t)bss_addr;

            bss_word->word = 0U;
        }
    }

    __osSiRawStartDma();
    probe_val = *exp_probe + 1U;
    *exp_probe = probe_val;
    osWritebackDCacheAll();
    osInvalICache(probe_raw, 8);
    *ram_size_ptr = (*exp_probe == probe_val) ? BOOT_RAM_SIZE_8MB : BOOT_RAM_SIZE_4MB;
    CoreCmd_Update_0096();
    return 0;
}

void SysInit_Stub_0019(void) {
}

s32 SysInit_Get_0020(s32 addr) {
    u32 kseg0_addr = (u32)addr | BOOT_KSEG0_BASE;
    u32 world99_start = (u32)(uintptr_t)gWorldState_0099;

    if (SysInit_IsAddrInHalfOpenRange(kseg0_addr, kCoreTable_0028, BOOT_PRESERVE_TAG_SIZE) != 0 ||
        kseg0_addr == (u32)(uintptr_t)&gCoreState_0146) {
        return 0;
    }

    if (gCoreState_0146 == 0) {
        if (SysInit_IsAddrInHalfOpenRange(kseg0_addr, gBootState_0048, BOOT_PRESERVE_BOOT_SIZE) != 0 ||
            SysInit_IsAddrInHalfOpenRange(kseg0_addr, gWorldState_0093, BOOT_PRESERVE_WORLD93_SIZE) != 0 ||
            SysInit_IsAddrInHalfOpenRange(kseg0_addr, gBootState_0046, BOOT_PRESERVE_BOOT46_SIZE) != 0 ||
            SysInit_IsAddrInHalfOpenRange(kseg0_addr, gBootState_0045, BOOT_PRESERVE_BOOT45_SIZE) != 0 ||
            (kseg0_addr >= world99_start && kseg0_addr <= (world99_start + BOOT_PRESERVE_WORLD99_SIZE))) {
            return 0;
        }
    }

    return 1;
}

void SysInit_Stub_0021(void) {
}

void SysInit_Update_0022(void) {
    BootCodeEntryFn hook = (BootCodeEntryFn)(uintptr_t)BOOT_EXT_RESET_HOOK_ADDR;

    hook();
}

void SysInit_Update_0023(void) {
    void *vm_raw = gBootState_0050;
    BootVmControlBlock *vm = vm_raw;
    u8 *vm_bytes = vm_raw;
    void *frames_raw = gBootState_0055;
    BootVmPageFrame *frames = frames_raw;
    void *region_raw = &gBootState_0069;
    BootVmRegionNode *initial_region = region_raw;
    void *requests_raw = vm->requests_storage;
    BootVmPageRequest *requests = requests_raw;
    u32 ext_ram_offset = (u32)AnimPose_Get_0094() + BOOT_EXT_MEM_OFFSET_BASE;
    u32 i;

    if (ext_ram_offset <= BOOT_EXT_MEM_LOW_LIMIT) {
        ext_ram_offset = 0U;
    }

    for (i = 0U; i < (u32)sizeof(BootVmControlBlock); i++) {
        vm_bytes[i] = 0U;
    }

    for (i = 0U; i < BOOT_INITIAL_REGION_PAGES; i++) {
        vm->initial_page_table[i] = BOOT_PAGE_SLOT_EMPTY;
    }

    for (i = 0U; i < (u32)sizeof(vm->frames_storage); i++) {
        vm->frames_storage[i] = BOOT_PAGE_SLOT_EMPTY;
    }

    __osSdkHelper_105(NULL, (s32)BOOT_PAGE_SLOT_EMPTY);

    for (i = 0U; i < BOOT_PAGE_FRAME_COUNT; i++) {
        vm->tlb_shadows[i].even_vpage = BOOT_VPAGE_NONE;
        vm->tlb_shadows[i].frame0 = BOOT_PAGE_SLOT_EMPTY;
        vm->tlb_shadows[i].frame1 = BOOT_PAGE_SLOT_EMPTY;
    }

    gBootState_0063 = 0U;
    vm->frame_list_tail = 0U;

    for (i = 0U; i < BOOT_PAGE_FRAME_COUNT; i++) {
        frames[i].next = NULL;
        frames[i].prev = NULL;
        SysInit_Get_0036(&gBootState_0063, &frames[i]);
        frames[i].frame_idx = (u8)i;
    }

    __osSdkHelper_070(vm->mgr_mq, vm->mgr_mesg_buf, BOOT_MGR_MESG_BUF_COUNT);
    __osSdkHelper_070(vm->dma_free_mq, vm->dma_free_buf, (s32)BOOT_DMA_REQ_COUNT);
    __osSdkHelper_070(vm->dma_req_mq, vm->dma_req_buf, (s32)BOOT_DMA_REQ_COUNT);

    initial_region->base_page = BOOT_INITIAL_REGION_BASE;
    initial_region->page_count = BOOT_INITIAL_REGION_PAGES;
    initial_region->page_table = vm->initial_page_table;
    initial_region->next = NULL;
    initial_region->rom_addr = BOOT_INITIAL_REGION_ROM_ADDR;
    vm->tlb_cursor.wrap_base = 0U;

    if ((u32)AnimPose_Get_0094() > BOOT_EXPANSION_PAK_MIN_SIZE) {
        CoreTable_Update_0019(
            &gCoreState_0039,
            BOOT_INITIAL_REGION_ROM_OFF,
            BOOT_INITIAL_REGION_ROM_LEN,
            (s32)ext_ram_offset
        );
    }

    if (ext_ram_offset != 0U) {
        SysInit_Step_0043(
            BOOT_TLB_FIXED_SLOT,
            BOOT_TLB_FIXED_PAGEMASK,
            BOOT_TLB_FIXED_VADDR,
            (s32)(ext_ram_offset + BOOT_KSEG0_BASE),
            (s32)(ext_ram_offset + BOOT_EXT_BANK1_OFFSET),
            BOOT_TLB_ATTR_DEFAULT
        );
        vm->tlb_cursor.cursor = 1U;
        vm->tlb_cursor.wrap_base = 1U;
    }

    for (i = 0U; i < BOOT_DMA_REQ_COUNT; i++) {
        osSendMesg(vm->dma_free_mq, &requests[i], 1);
    }

    vm->fault_mesg.type = BOOT_MGR_MSG_FAULT;
    osSetEventMesg(BOOT_EVENT_FAULT, vm->mgr_mq, &vm->fault_mesg);
    AnimPose_Get_0096(vm->mgr_thread_stack, BOOT_MGR_THREAD_ID, BOOT_MGR_STACK_BYTES);
    __osSdkHelper_071(
        vm->mgr_thread,
        BOOT_MGR_THREAD_ID,
        SysInit_Update_0033,
        0,
        vm->mgr_thread_stack + BOOT_MGR_STACK_BYTES,
        BOOT_MGR_THREAD_PRI
    );
    osStartThread(vm->mgr_thread);
}

s32 SysInit_Get_0024(void) {
    void *cursor_raw = gBootState_0070;
    BootVmTlbCursor *cursor_state = cursor_raw;
    void *shadows_raw = gBootState_0066;
    BootVmTlbShadow *tlb_shadows = shadows_raw;
    void *frames_raw = gBootState_0055;
    BootVmPageFrame *frames = frames_raw;
    u16 slot = cursor_state->cursor;
    s16 next_slot = (s16)(slot + 1U);

    cursor_state->cursor = (u16)next_slot;
    if (next_slot >= (s16)BOOT_PAGE_FRAME_COUNT) {
        cursor_state->cursor = cursor_state->wrap_base;
    }

    if (tlb_shadows[slot].frame0 != BOOT_PAGE_SLOT_EMPTY) {
        frames[tlb_shadows[slot].frame0].tlb_slot = BOOT_PAGE_SLOT_EMPTY;
        tlb_shadows[slot].frame0 = BOOT_PAGE_SLOT_EMPTY;
    }

    if (tlb_shadows[slot].frame1 != BOOT_PAGE_SLOT_EMPTY) {
        frames[tlb_shadows[slot].frame1].tlb_slot = BOOT_PAGE_SLOT_EMPTY;
        tlb_shadows[slot].frame1 = BOOT_PAGE_SLOT_EMPTY;
    }

    return (s32)slot;
}

void SysInit_Update_0025(s16 vpage, void *frame_ptr, void *page_slot_raw) {
    BootVmPageFrame *frame = frame_ptr;
    u8 *page_slot_ptr = page_slot_raw;
    void *frames_raw = gBootState_0055;
    BootVmPageFrame *frames = frames_raw;
    void *shadows_raw = gBootState_0066;
    BootVmTlbShadow *tlb_shadows = shadows_raw;
    u8 *pair_base = (((u16)vpage & 1U) != 0U) ? (page_slot_ptr - 1) : page_slot_ptr;
    u8 tlb_slot;

    if (pair_base[0] != BOOT_PAGE_SLOT_EMPTY &&
        frames[pair_base[0]].tlb_slot != BOOT_PAGE_SLOT_EMPTY) {
        tlb_slot = frames[pair_base[0]].tlb_slot;
        tlb_shadows[tlb_slot].frame1 = frame->frame_idx;
    } else if (pair_base[1] != BOOT_PAGE_SLOT_EMPTY &&
               frames[pair_base[1]].tlb_slot != BOOT_PAGE_SLOT_EMPTY) {
        tlb_slot = frames[pair_base[1]].tlb_slot;
        tlb_shadows[tlb_slot].frame0 = frame->frame_idx;
    } else {
        u8 buddy_idx;

        tlb_slot = (u8)SysInit_Get_0024();
        if (((u16)vpage & 1U) != 0U) {
            tlb_shadows[tlb_slot].frame1 = frame->frame_idx;
            buddy_idx = pair_base[0];
            if (buddy_idx != BOOT_PAGE_SLOT_EMPTY) {
                BootVmPageFrame *buddy = &frames[buddy_idx];

                tlb_shadows[tlb_slot].frame0 = buddy->frame_idx;
                buddy->tlb_slot = tlb_slot;
                SysInit_UnlinkFrame(buddy);
                SysInit_AppendFrame(buddy);
            }
        } else {
            tlb_shadows[tlb_slot].frame0 = frame->frame_idx;
            buddy_idx = pair_base[1];
            if (buddy_idx != BOOT_PAGE_SLOT_EMPTY) {
                BootVmPageFrame *buddy = &frames[buddy_idx];

                tlb_shadows[tlb_slot].frame1 = buddy->frame_idx;
                buddy->tlb_slot = tlb_slot;
                SysInit_UnlinkFrame(buddy);
                SysInit_AppendFrame(buddy);
            }
        }
        tlb_shadows[tlb_slot].even_vpage = (u16)((u16)vpage & 0xFFFEU);
    }

    frame->vpage = (u16)vpage;
    frame->tlb_slot = tlb_slot;
    *page_slot_ptr = frame->frame_idx;
    SysInit_SyncTlbShadow(&tlb_shadows[tlb_slot], tlb_slot);
}

void SysInit_Update_0026(void *frame_ptr, s32 unused_param) {
    BootVmPageFrame *frame = frame_ptr;
    void *shadows_raw = gBootState_0066;
    BootVmTlbShadow *tlb_shadows = shadows_raw;
    u8 tlb_slot = frame->tlb_slot;

    (void)unused_param;
    if (tlb_slot == BOOT_PAGE_SLOT_EMPTY) {
        return;
    }

    if ((frame->vpage & 1U) != 0U) {
        tlb_shadows[tlb_slot].frame1 = BOOT_PAGE_SLOT_EMPTY;
    } else {
        tlb_shadows[tlb_slot].frame0 = BOOT_PAGE_SLOT_EMPTY;
    }

    if (tlb_shadows[tlb_slot].frame0 == BOOT_PAGE_SLOT_EMPTY &&
        tlb_shadows[tlb_slot].frame1 == BOOT_PAGE_SLOT_EMPTY) {
        SysInit_Step_0044();
        tlb_shadows[tlb_slot].even_vpage = BOOT_VPAGE_NONE;
    } else {
        SysInit_SyncTlbShadow(&tlb_shadows[tlb_slot], tlb_slot);
    }

    frame->tlb_slot = BOOT_PAGE_SLOT_EMPTY;
}

void SysInit_Update_0027(void) {
    void *vm_raw = gBootState_0050;
    BootVmControlBlock *vm = vm_raw;
    void *frames_raw = gBootState_0055;
    BootVmPageFrame *frames = frames_raw;
    BootVmThreadView *fault_thread = (BootVmThreadView *)(uintptr_t)(u32)__osSdkHelper_072();
    u32 exc_code = fault_thread->cause & BOOT_CAUSE_EXCCODE_MASK;
    BootCodeEntryFn cold_entry;
    void *boot_flag_raw;
    s32 *boot_flag;

    if (exc_code == BOOT_EXCCODE_TLB_MOD || exc_code == BOOT_EXCCODE_TLB_LOAD) {
        u32 fault_vpage = fault_thread->badvaddr >> 12;
        void *region_raw = &gBootState_0069;
        BootVmRegionNode *region = region_raw;

        vm->stats.fault_count++;
        while (region != NULL) {
            u32 base = (u32)region->base_page;

            if (fault_vpage >= base && fault_vpage < (base + (u32)region->page_count)) {
                break;
            }
            region = region->next;
        }

        if (region != NULL) {
            u8 *page_slot_ptr = &region->page_table[fault_vpage - (u32)region->base_page];
            u8 frame_idx = *page_slot_ptr;

            vm->stats.last_fault_vaddr = fault_thread->badvaddr;
            if (frame_idx != BOOT_PAGE_SLOT_EMPTY) {
                BootVmPageFrame *frame = &frames[frame_idx];

                if (frame->tlb_slot == BOOT_PAGE_SLOT_EMPTY) {
                    SysInit_UnlinkFrame(frame);
                    SysInit_Update_0025((s16)fault_vpage, frame, page_slot_ptr);
                    SysInit_AppendFrame(frame);
                }
                fault_thread->state = BOOT_THREAD_STATE_READY;
                osStartThread(fault_thread);
                return;
            } else {
                void *req_raw = NULL;
                BootVmPageRequest *req;
                BootVmPageFrame *victim;

                osRecvMesg(&gBootState_0061, &req_raw, 1);
                req = req_raw;
                vm->stats.page_in_count++;
                req->size = BOOT_PAGE_SIZE;
                req->rom_addr = (s32)(region->rom_addr + ((fault_vpage - (u32)region->base_page) << 12));

                victim = (BootVmPageFrame *)(uintptr_t)gBootState_0063;
                SysInit_UnlinkFrame(victim);
                SysInit_Update_0026(victim, 0);

                if (victim->vpage != BOOT_VPAGE_NONE) {
                    s32 old_reg_addr = SysInit_Get_0038((s32)victim->vpage);
                    BootVmRegionNode *old_region = (BootVmRegionNode *)(uintptr_t)(u32)old_reg_addr;

                    old_region->page_table[victim->vpage - old_region->base_page] = BOOT_PAGE_SLOT_EMPTY;
                    victim->vpage = BOOT_VPAGE_NONE;
                }

                victim->age = 0U;
                req->frame = victim;
                req->req_vpage = (u16)fault_vpage;
                req->page_slot_ptr = page_slot_ptr;
                req->thread = fault_thread;
                osSendMesg(&gBootState_0062, req, 1);
                return;
            }
        }
    }

    SysInit_WaitSeconds(BOOT_FAULT_RESET_DELAY_SEC);
    osWritebackDCacheAll();
    __osSdkHelper_103(1);
    SysInit_Update_0010();
    cold_entry = (BootCodeEntryFn)(uintptr_t)BOOT_COLD_ENTRY_ADDR;
    cold_entry();
    boot_flag_raw = kBootTable_0029;
    boot_flag = boot_flag_raw;
    *boot_flag = -1;
    fault_thread->state = BOOT_THREAD_STATE_READY;
    osStartThread(fault_thread);
}

void SysInit_Get_0028(void) {
    void *vm_raw = gBootState_0050;
    BootVmControlBlock *vm = vm_raw;
    void *frames_raw = gBootState_0055;
    BootVmPageFrame *frames = frames_raw;
    void *region_raw = &gBootState_0069;
    const BootVmRegionNode *region = region_raw;
    const BootVmPageFrame *oldest_head = (const BootVmPageFrame *)(uintptr_t)gBootState_0063;
    u32 max_age = 0U;
    u32 min_age = BOOT_MIN_AGE_SENTINEL;
    u32 total_bytes = 0U;
    u32 i;

    for (i = 0U; i < BOOT_PAGE_FRAME_COUNT; i++) {
        u32 age = frames[i].age;

        if (age > max_age) {
            max_age = age;
        }
        if (age < min_age) {
            min_age = age;
        }
        frames[i].age = age + 1U;
    }

    while (region != NULL) {
        total_bytes += (u32)region->page_count << 12;
        region = region->next;
    }

    vm->stats.total_mapped_bytes = total_bytes;
    vm->stats.max_frame_age = max_age;
    vm->stats.min_frame_age = min_age;
    vm->stats.oldest_frame_age = oldest_head->age;
}

void SysInit_Update_0029(void) {
    SysInit_Step_0043(
        BOOT_TLB_CART_SLOT,
        BOOT_TLB_CART_PAGEMASK,
        BOOT_TLB_CART_VADDR,
        0,
        BOOT_TLB_CART_PADDR1,
        BOOT_TLB_ATTR_DEFAULT
    );
}

s32 SysInit_Update_0030(s32 size_bytes, s32 rom_addr) {
    u32 reply_mq[6];
    void *reply_buf = NULL;
    void *mapped_vaddr_raw = NULL;
    u32 page_count = (u32)(size_bytes + 0xFFF) >> 12;
    u32 even_pages = (page_count + 1U) & ~1U;
    u32 alloc_bytes = (page_count * 4U) + (even_pages + 0x18U);
    BootVmAllocHandle *alloc_handle;
    BootVmRegionNode *node;
    BootVmRegionMapReq req;

    __osSdkHelper_070(reply_mq, &reply_buf, 1);
    alloc_handle = (BootVmAllocHandle *)(uintptr_t)(u32)Boot_Update_0012(
        (s32)alloc_bytes,
        BOOT_ALLOC_FLAGS_REGION,
        (s32)(uintptr_t)"Virtual Region"
    );
    node = alloc_handle->node;
    node->alloc_entry = alloc_handle;
    node->rom_addr = (u32)rom_addr;

    req.type = BOOT_MGR_MSG_MAP_REGION;
    req.reserved_02 = 0U;
    req.size_bytes = size_bytes;
    req.node = node;
    req.reply_mq = reply_mq;
    osSendMesg(&gBootState_0053, &req, 1);
    osRecvMesg(reply_mq, &mapped_vaddr_raw, 1);
    return (s32)(uintptr_t)mapped_vaddr_raw;
}

void SysInit_Update_0031(s32 vaddr) {
    u32 reply_mq[6];
    void *reply_buf = NULL;
    void *node_raw = NULL;
    const BootVmRegionNode *node;
    BootVmRegionUnmapReq req;

    __osSdkHelper_070(reply_mq, &reply_buf, 1);
    req.type = BOOT_MGR_MSG_UNMAP_REGION;
    req.reserved_02 = 0U;
    req.vaddr = (u32)vaddr;
    req.reply_mq = reply_mq;
    osSendMesg(&gBootState_0053, &req, 1);
    osRecvMesg(reply_mq, &node_raw, 1);
    node = node_raw;
    Boot_Update_0016(0, node->alloc_entry);
}

void SysInit_Get_0032(void *out_stats) {
    void *vm_raw = gBootState_0050;
    const BootVmStats *src = vm_raw;
    BootVmStats *dst = out_stats;

    *dst = *src;
}
