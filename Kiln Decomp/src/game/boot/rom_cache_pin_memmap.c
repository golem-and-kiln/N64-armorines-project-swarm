/* ROM asset cache locking, entry pinning, async slot synchronization, and memory-map debug bar rendering. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "boot/rom_cache_pin_memmap.h"

#define BOOT_RDP_CMD_SETOTHERMODE_H  0xE3000A01U
#define BOOT_RDP_CMD_PIPESYNC        0xE7000000U
#define BOOT_RDP_CMD_FILLRECT        0xF6000000U
#define BOOT_RDP_CMD_SETPRIMCOLOR    0xFA000000U

#define BOOT_COLOR_BORDER_OFF        0xA0A0A000U
#define BOOT_COLOR_BG_SOLID          0xA0A0A0FFU
#define BOOT_COLOR_BASE_MEM          0x646400FFU
#define BOOT_COLOR_WHITE             0xFFFFFFFFU
#define BOOT_COORD_MASK              0x3FFU
#define BOOT_COMBINE_RECT_FILL       0x19
#define BOOT_OTHERMODE_RECT_INIT     0x15
#define BOOT_OTHERMODE_RECT_DRAW     0x1B
#define BOOT_MAINTENANCE_STEPS       10

static void Boot_LockCache(void) {
    u32 int_mask = __osDisableInt();
    s32 lock_count = gCoreState_0058 + 1;

    gCoreState_0058 = lock_count;
    if (lock_count != 1) {
        __osRestoreInt(int_mask);
        osRecvMesg(&gCoreState_0057, NULL, 1);
    } else {
        __osRestoreInt(int_mask);
    }
}

static void Boot_UnlockCache(void) {
    u32 int_mask = __osDisableInt();
    s32 lock_count = gCoreState_0058 - 1;

    gCoreState_0058 = lock_count;
    if (lock_count != 0) {
        __osRestoreInt(int_mask);
        osSendMesg(&gCoreState_0057, NULL, 1);
    } else {
        __osRestoreInt(int_mask);
    }
}

static void Boot_EmitRdpCmd(u32 w0, u32 w1) {
    BootRdpCommand *cmd = (BootRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static u32 Boot_PackFillRectHi(s32 x, s32 y) {
    u32 x_bits = ((u32)x & BOOT_COORD_MASK) << 14;
    u32 y_bits = ((u32)y & BOOT_COORD_MASK) * 4U;

    return BOOT_RDP_CMD_FILLRECT | x_bits | y_bits;
}

static u32 Boot_PackFillRectLo(s32 x, s32 y) {
    u32 x_bits = ((u32)x & BOOT_COORD_MASK) << 14;
    u32 y_bits = ((u32)y & BOOT_COORD_MASK) * 4U;

    return x_bits | y_bits;
}

static void Boot_EmitFillRect(s32 x1, s32 y1, s32 x2, s32 y2) {
    Boot_EmitRdpCmd(Boot_PackFillRectHi(x2, y2), Boot_PackFillRectLo(x1, y1));
}

static u32 Boot_PackHalfBrightnessRgba(u32 r, u32 g, u32 b) {
    u32 half_r = r >> 1;
    u32 half_g = g >> 1;
    u32 half_b = b >> 1;
    u32 out = 0xFFU;

    out |= (half_r < 0x100U) ? (half_r << 24) : 0xFF000000U;
    out |= (half_g < 0x100U) ? (half_g << 16) : 0x00FF0000U;
    out |= (half_b < 0x100U) ? (half_b << 8) : 0x0000FF00U;
    return out;
}

static void Boot_ReleaseEntryPin(BootCacheEntry *entry) {
    entry->ref_count--;
    if (entry->ref_count == 0U) {
        entry->flags &= ~BOOT_CACHE_FLAG_PINNED;
    }
}

void Boot_Update_0007(s32 x1, s32 y1, s32 x2, s32 y2) {
    BootHeapBlock *heap_block;
    u32 total_span;
    s32 height;
    s32 pass;
    s32 base_top_y;

    Boot_EmitRdpCmd(BOOT_RDP_CMD_PIPESYNC, 0U);
    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETOTHERMODE_H, 0U);
    Boot_Get_0062(BOOT_COMBINE_RECT_FILL);
    Boot_Get_0063(BOOT_OTHERMODE_RECT_INIT);

    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETPRIMCOLOR, BOOT_COLOR_BORDER_OFF);
    Boot_EmitRdpCmd(Boot_PackFillRectHi(x2 + 1, y2 + 1),
                    Boot_PackFillRectLo(x1 - 1, y1 - 1));
    Boot_Get_0063(BOOT_OTHERMODE_RECT_DRAW);

    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETPRIMCOLOR, BOOT_COLOR_BG_SOLID);
    Boot_EmitFillRect(x1, y1, x2, y2);

    Boot_LockCache();

    heap_block = (BootHeapBlock *)(uintptr_t)gBootState_0033;
    total_span = gBootState_0033 - BOOT_KSEG0_BASE;
    while (heap_block != NULL) {
        total_span += heap_block->alloc_size + heap_block->free_size;
        heap_block = (BootHeapBlock *)(uintptr_t)heap_block->next_block_addr;
    }

    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETPRIMCOLOR, BOOT_COLOR_BASE_MEM);
    height = y2 - y1;
    base_top_y = (y2 - (s32)(((u32)((gBootState_0033 - BOOT_KSEG0_BASE) * (u32)height)) / total_span)) - 1;
    Boot_EmitFillRect(x1, base_top_y, x2, y2 + 1);

    for (pass = 0; pass < 2; pass++) {
        BootCacheEntry *entry = (BootCacheEntry *)(uintptr_t)gCoreState_0049;

        while (entry != NULL) {
            s32 matches_pass = (pass != 0)
                ? ((entry->flags & (BOOT_CACHE_FLAG_PINNED | 1U)) == BOOT_CACHE_FLAG_PINNED)
                : ((entry->flags & (BOOT_CACHE_FLAG_PINNED | 1U)) != BOOT_CACHE_FLAG_PINNED);

            if (matches_pass) {
                u32 flags = entry->flags;
                u32 r;
                u32 g;
                u32 b;
                s32 block_top_y;
                s32 block_bot_y;
                u32 bot_hi;

                if ((flags & 1U) != 0U) {
                    r = 0xFFU;
                    g = 0xFFU;
                    b = 0U;
                } else if ((flags & BOOT_CACHE_FLAG_PINNED) != 0U) {
                    r = 0xFFU;
                    g = 0U;
                    b = 0U;
                } else if ((flags & BOOT_CACHE_FLAG_ASYNC_MASK) != 0U) {
                    r = 0U;
                    g = 0U;
                    b = 0xFFU;
                } else {
                    r = 0U;
                    g = 0xFFU;
                    b = 0U;
                }

                Boot_EmitRdpCmd(BOOT_RDP_CMD_SETPRIMCOLOR, (r << 24) | (g << 16) | (b << 8) | 0xFFU);

                block_top_y = (y2 - (s32)(((u32)(((entry->data_ptr + entry->size_or_id) - BOOT_KSEG0_BASE) * (u32)height)) / total_span)) - 1;
                block_bot_y = (y2 - (s32)(((u32)((entry->data_ptr - BOOT_KSEG0_BASE - BOOT_HEAP_HEADER_SIZE) * (u32)height)) / total_span)) - 1;

                if (block_top_y < block_bot_y) {
                    Boot_EmitFillRect(x1, block_top_y, x2, block_bot_y);
                }

                Boot_EmitRdpCmd(BOOT_RDP_CMD_SETPRIMCOLOR, Boot_PackHalfBrightnessRgba(r, g, b));
                bot_hi = Boot_PackFillRectHi(x2, block_bot_y);
                Boot_EmitRdpCmd(bot_hi, Boot_PackFillRectLo(x1, block_bot_y - 1));

                if ((entry->flags & BOOT_CACHE_FLAG_KEEP_MASK) == 0U &&
                    (u32)(gCoreState_0060 - entry->timestamp) >= BOOT_CACHE_RECENT_AGE_LIMIT) {
                    u32 evict_edge_g = (0xFFU * 3U) >> 1;
                    u32 evict_edge_rgba = (evict_edge_g < 0x100U)
                        ? (0xFFFF00FFU | ((evict_edge_g & 0xFFU) << 8))
                        : BOOT_COLOR_WHITE;

                    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETPRIMCOLOR, BOOT_COLOR_WHITE);
                    if (block_top_y < block_bot_y) {
                        Boot_EmitRdpCmd(bot_hi, Boot_PackFillRectLo(x1 + 8, block_top_y));
                    }
                    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETPRIMCOLOR, evict_edge_rgba);
                    Boot_EmitFillRect(x1 + 8, block_bot_y - 1, x2, block_bot_y);
                }
            }
            entry = (BootCacheEntry *)(uintptr_t)entry->next_sorted_addr;
        }
    }

    Boot_UnlockCache();
}

s32 Boot_Stub_0008(void *entry_ptr) {
    const BootCacheEntry *entry = entry_ptr;

    return (s32)(entry->flags & BOOT_CACHE_FLAG_PINNED);
}

void Boot_Get_0009(void *entry_ptr) {
    BootCacheEntry *entry = entry_ptr;

    entry->ref_count++;
    entry->flags |= BOOT_CACHE_FLAG_PINNED;
}

void Boot_Get_0010(void *entry_ptr) {
    BootCacheEntry *entry = entry_ptr;

    Boot_ReleaseEntryPin(entry);
}

void Boot_Update_0011(void) {
    void *tick_delay_raw = gBootState_0039;
    BootWordSlot *tick_delay = tick_delay_raw;
    s32 step;

    if (tick_delay->value != 0U) {
        tick_delay->value--;
    }
    gCoreState_0060++;

    Boot_LockCache();
    for (step = 0; step < BOOT_MAINTENANCE_STEPS; step++) {
        Boot_Update_0001(0);
    }
    Boot_UnlockCache();
}

s32 Boot_Update_0012(s32 rom_addr, s32 alloc_flags, s32 unused_param) {
    s32 entry_addr;

    Boot_LockCache();
    entry_addr = Boot_Update_0037(0, rom_addr, alloc_flags, unused_param);
    Boot_UnlockCache();
    return entry_addr;
}

s32 Boot_Update_0013(s32 req_addr, s32 size) {
    BootCacheEntry *entry;

    Boot_LockCache();
    entry = (BootCacheEntry *)(uintptr_t)(u32)CoreTable_Update_0040(0);
    if (entry != NULL) {
        BootByteView *req_view = (BootByteView *)(uintptr_t)(u32)req_addr;
        u32 data_addr = CoreTable_Get_0025(gCoreState_0038, req_view, size);

        entry->data_ptr = data_addr;
        if (data_addr != 0U) {
            entry->size_or_id = (u32)size;
            entry->flags |= BOOT_CACHE_FLAG_INIT_PAIR;
            Boot_Update_0043(entry);
        } else {
            Boot_Update_0040(entry);
            entry = NULL;
        }
    }
    Boot_UnlockCache();
    return (s32)(uintptr_t)entry;
}

void Boot_Update_0014(void *entry_ptr) {
    BootCacheEntry *entry = entry_ptr;

    Boot_LockCache();
    Boot_Update_0046(entry);
    entry->ref_count++;
    entry->flags |= BOOT_CACHE_FLAG_PINNED;
    Boot_UnlockCache();
}

void Boot_Update_0015(s32 unused_ctx, void *entry_ptr) {
    BootCacheEntry *entry = entry_ptr;

    (void)unused_ctx;
    Boot_LockCache();
    Boot_ReleaseEntryPin(entry);
    Boot_UnlockCache();
}

void Boot_Update_0016(s32 unused_ctx, void *entry_ptr) {
    BootCacheEntry *entry = entry_ptr;

    (void)unused_ctx;
    Boot_LockCache();
    Boot_Update_0038(entry);
    Boot_UnlockCache();
}

void Boot_Update_0017(void) {
    Boot_LockCache();
    CoreTable_Update_0038();
    do {
    } while (Boot_Update_0041(0, 0) != 0);
    Boot_Update_0001(1);
    Boot_UnlockCache();
}

void Boot_Update_0018(s32 unused_ctx, s32 slot_index) {
    void *active_slot_raw = gCoreState_0052;
    BootSignedWordSlot *active_slot = active_slot_raw;
    void *slot_pending_raw = gCoreState_0050;
    BootSlotPair *slot_pending = slot_pending_raw;

    (void)unused_ctx;
    Boot_LockCache();
    active_slot->value = slot_index;
    slot_pending->slots[slot_index] = 1U;
    Boot_UnlockCache();
}

s32 Boot_Update_0019(void) {
    void *active_slot_raw = gCoreState_0052;
    BootSignedWordSlot *active_slot = active_slot_raw;
    void *slot_pending_raw = gCoreState_0050;
    const BootSlotPair *slot_pending = slot_pending_raw;
    s32 pending_flag;

    Boot_LockCache();
    pending_flag = (s32)slot_pending->slots[active_slot->value];
    active_slot->value = -1;
    Boot_UnlockCache();
    return pending_flag;
}

void Boot_Update_0020(void *unused_ctx, void *entry_ptr) {
    BootCacheEntry *entry = entry_ptr;
    void *active_slot_raw = gCoreState_0052;
    const BootSignedWordSlot *active_slot = active_slot_raw;
    void *slot_pending_raw = gCoreState_0050;
    const BootSlotPair *slot_pending = slot_pending_raw;
    void *active_flags_raw = gCoreState_0055;
    BootSlotPair *active_flags = active_flags_raw;
    s32 slot_index = active_slot->value;

    (void)unused_ctx;
    Boot_LockCache();
    if (slot_pending->slots[slot_index] != 0U) {
        u32 slot_flag = (slot_index != 0) ? BOOT_CACHE_FLAG_SLOT1 : BOOT_CACHE_FLAG_SLOT0;

        if ((entry->flags & slot_flag) == 0U) {
            entry->flags |= slot_flag;
            active_flags->slots[slot_index]++;
        }
    }
    Boot_UnlockCache();
}

void Boot_Update_0021(void *msg) {
    osSendMesg(&gCoreState_0053, msg, 1);
}

void Boot_Update_0022(void *unused_ctx, void *entry_slot_ptr, void *new_entry_ptr) {
    BootCacheEntry **entry_slot = entry_slot_ptr;
    BootCacheEntry *replacement = new_entry_ptr;
    BootCacheEntry *old_entry;

    (void)unused_ctx;
    Boot_LockCache();
    old_entry = *entry_slot;
    old_entry->flags &= ~BOOT_CACHE_FLAG_ACTIVE;
    while (old_entry->ref_count != 0U) {
        Boot_ReleaseEntryPin(old_entry);
    }
    if ((old_entry->flags & BOOT_CACHE_FLAG_KEEP_MASK) == 0U) {
        BootByteView *data_view = (BootByteView *)(uintptr_t)old_entry->data_ptr;

        Boot_Update_0047(old_entry);
        CoreTable_Get_0030(gCoreState_0038, data_view);
        Boot_Update_0040(old_entry);
    }
    *entry_slot = replacement;
    Boot_UnlockCache();
}
