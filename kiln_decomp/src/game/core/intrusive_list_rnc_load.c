/* Intrusive doubly-linked list operations and RNC asset load/unpack dispatcher. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/intrusive_list_rnc_load.h"

static u32 *ListNode_LinkAt(u32 node_addr, u32 link_offset) {
    void *node_raw = (SwarmListNode *)(uintptr_t)node_addr;
    u8 *node_bytes = node_raw;
    void *slot_raw = &node_bytes[link_offset];
    u32 *slot = slot_raw;

    return slot;
}

void ListHead_Init(SwarmListHeader *list, u32 next_offset, u32 prev_offset) {
    list->next_offset = next_offset;
    list->prev_offset = prev_offset;
    list->tail = 0U;
    list->head = 0U;
    list->count = 0U;
}

void CoreList_Get_0001(void *list_ptr, s32 node_addr) {
    SwarmListHeader *list = list_ptr;
    u32 node = (u32)node_addr;

    if (list->head != 0U) {
        *ListNode_LinkAt(node, list->prev_offset) = list->head;
        *ListNode_LinkAt(list->head, list->next_offset) = node;
    } else {
        *ListNode_LinkAt(node, list->prev_offset) = 0U;
        list->tail = node;
    }
    *ListNode_LinkAt(node, list->next_offset) = 0U;
    list->head = node;
    list->count++;
}

void CoreList_Get_0002(void *list_ptr, s32 node_addr) {
    SwarmListHeader *list = list_ptr;
    u32 node = (u32)node_addr;

    if (list->tail != 0U) {
        *ListNode_LinkAt(node, list->next_offset) = list->tail;
        *ListNode_LinkAt(list->tail, list->prev_offset) = node;
    } else {
        *ListNode_LinkAt(node, list->next_offset) = 0U;
        list->head = node;
    }
    *ListNode_LinkAt(node, list->prev_offset) = 0U;
    list->tail = node;
    list->count++;
}

void CoreList_Get_0003(void *list_ptr, s32 anchor_addr, s32 new_node_addr) {
    SwarmListHeader *list = list_ptr;
    u32 anchor = (u32)anchor_addr;
    u32 new_node = (u32)new_node_addr;
    u32 anchor_next = *ListNode_LinkAt(anchor, list->next_offset);

    if (anchor_next != 0U) {
        *ListNode_LinkAt(anchor_next, list->prev_offset) = new_node;
        *ListNode_LinkAt(new_node, list->next_offset) = anchor_next;
        *ListNode_LinkAt(anchor, list->next_offset) = new_node;
        *ListNode_LinkAt(new_node, list->prev_offset) = anchor;
        list->count++;
        return;
    }

    CoreList_Get_0001(list, new_node_addr);
}

void CoreList_Get_0004(void *list_ptr, s32 anchor_addr, s32 new_node_addr) {
    SwarmListHeader *list = list_ptr;
    u32 anchor = (u32)anchor_addr;
    u32 new_node = (u32)new_node_addr;
    u32 anchor_prev = *ListNode_LinkAt(anchor, list->prev_offset);

    if (anchor_prev != 0U) {
        *ListNode_LinkAt(anchor_prev, list->next_offset) = new_node;
        *ListNode_LinkAt(new_node, list->prev_offset) = anchor_prev;
        *ListNode_LinkAt(anchor, list->prev_offset) = new_node;
        *ListNode_LinkAt(new_node, list->next_offset) = anchor;
        list->count++;
        return;
    }

    CoreList_Get_0002(list, new_node_addr);
}

void ListHead_Remove(SwarmListHeader *list, void *node) {
    u8 *node_bytes = node;
    void *next_slot_raw = &node_bytes[list->next_offset];
    void *prev_slot_raw = &node_bytes[list->prev_offset];
    u32 *next_slot = next_slot_raw;
    u32 *prev_slot = prev_slot_raw;
    u32 next_addr = *next_slot;
    u32 prev_addr;

    if (next_addr != 0U) {
        void *next_raw = (SwarmListNode *)(uintptr_t)next_addr;
        u8 *next_bytes = next_raw;
        void *target_prev_raw = &next_bytes[list->prev_offset];
        u32 *target_prev = target_prev_raw;
        *target_prev = *prev_slot;
    }

    prev_addr = *prev_slot;
    if (prev_addr != 0U) {
        void *prev_raw = (SwarmListNode *)(uintptr_t)prev_addr;
        u8 *prev_bytes = prev_raw;
        void *target_next_raw = &prev_bytes[list->next_offset];
        u32 *target_next = target_next_raw;
        *target_next = *next_slot;
    }

    if (list->head == (u32)(uintptr_t)node) {
        list->head = *prev_slot;
    }
    if (list->tail == (u32)(uintptr_t)node) {
        list->tail = *next_slot;
    }
    list->count--;
}

void CoreList_Get_0005(void *list_ptr) {
    SwarmListHeader *list = list_ptr;

    list->count--;
    list->head = *ListNode_LinkAt(list->head, list->prev_offset);
}

void CoreList_Get_0006(void *list_ptr) {
    /* Splat split a single tail-pop routine across two labels; perform full tail pop here. */
    SwarmListHeader *list = list_ptr;

    list->count--;
    list->tail = *ListNode_LinkAt(list->tail, list->next_offset);
}

void CoreList_Get_0007(void *list_ptr) {
    /* Mid-function tail of the split tail-pop routine; has no direct callers. */
    (void)list_ptr;
}

void CoreList_Get_0008(void *list_ptr, s32 node_addr) {
    SwarmListHeader *list = list_ptr;
    void *node = (SwarmListNode *)(uintptr_t)(u32)node_addr;

    ListHead_Remove(list, node);
    CoreList_Get_0001(list, node_addr);
}

void CoreList_Get_0009(void *list_ptr, s32 node_addr) {
    SwarmListHeader *list = list_ptr;
    void *node = (SwarmListNode *)(uintptr_t)(u32)node_addr;

    ListHead_Remove(list, node);
    CoreList_Get_0002(list, node_addr);
}

s32 CoreList_Update_0010(void *list_ptr) {
    SwarmListHeader *list = list_ptr;
    u32 cur = list->head;
    u32 steps;
    u32 step_idx;

    if (cur == 0U) {
        return 0;
    }

    steps = (u32)Math_Update_0056() % list->count;
    for (step_idx = 0U; step_idx < steps; step_idx++) {
        cur = *ListNode_LinkAt(cur, list->prev_offset);
    }

    return (s32)cur;
}

void CoreList_Get_0011(void *list_ptr) {
    SwarmListHeader *list = list_ptr;
    u32 cur = list->head;

    while (cur != 0U) {
        cur = *ListNode_LinkAt(cur, list->prev_offset);
    }
}

s32 CoreList_Get_0012(void *list_ptr, s32 target_addr) {
    SwarmListHeader *list = list_ptr;
    u32 target = (u32)target_addr;
    u32 cur = list->head;

    while (cur != 0U) {
        if (cur == target) {
            return 1;
        }
        cur = *ListNode_LinkAt(cur, list->prev_offset);
    }

    return 0;
}

s32 CoreList_Get_0013(void) {
    /* Alignment/padding artifact preceding CoreList_Update_0014; sets return register to 0. */
    return 0;
}

void CoreList_Update_0014(void *unused_ctx, void *req_handle) {
    (void)unused_ctx;
    CoreList_Update_0015(req_handle, 0);
}

s32 CoreList_Update_0015(void *req_handle, s32 rnc_only) {
    CoreAllocSlot **slot_ref = req_handle;
    CoreAllocSlot *src_slot = *slot_ref;
    void *src_data_raw = src_slot->data;
    RncArchiveHeader *hdr = src_data_raw;
    CoreAllocSlot *dst_slot;
    s32 result = 0;

    if ((hdr->magic.word & RNC_MAGIC_MASK) == RNC_MAGIC_VALUE) {
        if (rnc_only != 0) {
            dst_slot = Boot_Update_0028(NULL, req_handle, hdr->unpacked_size);
        } else {
            dst_slot = Boot_Update_0027(NULL, req_handle, hdr->unpacked_size);
        }

        if (dst_slot != NULL) {
            u8 method = hdr->magic.bytes[3];
            void *dst_raw = dst_slot->data;

            if (method == RNC_METHOD_1) {
                void *payload_raw = hdr->payload;
                CoreList_Update_0016(
                    (s32)(uintptr_t)payload_raw,
                    (s32)(uintptr_t)dst_raw,
                    (s32)hdr->packed_size,
                    (s32)hdr->unpacked_size
                );
            } else if (method == RNC_METHOD_2) {
                void *hdr_raw = hdr;
                CoreList_Step_0023(
                    (s32)(uintptr_t)hdr_raw,
                    (s32)(uintptr_t)dst_raw,
                    (s32)hdr->packed_size,
                    (s32)hdr->unpacked_size,
                    0, 0, 0, 0, 0, 0, 0, 0
                );
            }
            result = 1;
        }

        Boot_Update_0022(NULL, req_handle, dst_slot);
        return result;
    }

    if (rnc_only != 0) {
        return 1;
    }

    dst_slot = Boot_Update_0027(NULL, req_handle, src_slot->size);
    if (dst_slot != NULL) {
        src_slot = *slot_ref;
        memcpy(dst_slot->data, src_slot->data, src_slot->size);
        result = 1;
    }

    Boot_Update_0022(NULL, req_handle, dst_slot);
    return result;
}
