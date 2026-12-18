#ifndef CORE_DRAW_BUCKET_MODEL_FLUSH_H
#define CORE_DRAW_BUCKET_MODEL_FLUSH_H

#include "common.h"

/* 32-bit word view for byte-array global variables. */
typedef struct CoreCtxWordSlot {
    u32 value;
} CoreCtxWordSlot;

STATIC_ASSERT(sizeof(CoreCtxWordSlot) == 0x04U, "CoreCtxWordSlot size mismatch");

/* Single-byte typed view for converting integer ROM base addresses to void *. */
typedef struct CoreCtxByteSlot {
    u8 byte_val;
} CoreCtxByteSlot;

STATIC_ASSERT(sizeof(CoreCtxByteSlot) == 0x01U, "CoreCtxByteSlot size mismatch");

/* N64 RDP/RSP 64-bit display list command packet. */
typedef struct CoreCtxRdpCommand {
    u32 w0;
    u32 w1;
} CoreCtxRdpCommand;

STATIC_ASSERT(sizeof(CoreCtxRdpCommand) == 0x08U, "CoreCtxRdpCommand size mismatch");

/* Per-model morph animation state stored in offset-table entry 6. */
typedef struct CoreCtxMorphAnimState {
    u32 frame_tag;
    f32 phase;
} CoreCtxMorphAnimState;

STATIC_ASSERT(sizeof(CoreCtxMorphAnimState) == 0x08U, "CoreCtxMorphAnimState size mismatch");

/* Active display-list render target state holding the frame DL base address. */
typedef struct CoreCtxRenderTarget {
    u32 pad_00[0x45]; /* 0x00: unreferenced padding */
    u32 dl_base_addr;
} CoreCtxRenderTarget;

STATIC_ASSERT(offsetof(CoreCtxRenderTarget, dl_base_addr) == 0x114U,
              "CoreCtxRenderTarget dl_base_addr offset mismatch");

/* Queued model instance parameters staged for sorted material batching. */
typedef struct CoreCtxQueuedDrawInstance {
    u32 mtx_addr;
    u32 lights_addr;
    u32 vtx_base;
    u32 push_mtx;
} CoreCtxQueuedDrawInstance;

STATIC_ASSERT(sizeof(CoreCtxQueuedDrawInstance) == 0x10U,
              "CoreCtxQueuedDrawInstance size mismatch");

/* Runtime submesh material descriptor. */
typedef struct CoreCtxBucketMatDesc {
    u32 flags;
    u32 sort_id;
    u32 tex_id_hi;
    u32 tex_id_lo;
    u8 prim_r;
    u8 prim_g;
    u8 prim_b;
    u8 prim_a;
    u8 env_r;
    u8 env_g;
    u8 env_b;
    u8 env_a;
    u16 tex_s;
    u16 tex_t;
} CoreCtxBucketMatDesc;

STATIC_ASSERT(offsetof(CoreCtxBucketMatDesc, tex_id_hi) == 0x08U,
              "CoreCtxBucketMatDesc tex_id_hi offset mismatch");
STATIC_ASSERT(offsetof(CoreCtxBucketMatDesc, env_a) == 0x17U,
              "CoreCtxBucketMatDesc env_a offset mismatch");
STATIC_ASSERT(offsetof(CoreCtxBucketMatDesc, tex_s) == 0x18U,
              "CoreCtxBucketMatDesc tex_s offset mismatch");
STATIC_ASSERT(offsetof(CoreCtxBucketMatDesc, tex_t) == 0x1AU,
              "CoreCtxBucketMatDesc tex_t offset mismatch");

/* Per-instance draw node linked onto a sorted material bucket. */
typedef struct CoreCtxDrawNode {
    u32 dl_addr;
    u32 mtx_addr;
    u32 lights_addr;
    u32 vtx_base;
    u16 tex_s;
    u16 tex_t;
    u32 push_mtx;
    struct CoreCtxDrawNode *next;
} CoreCtxDrawNode;

STATIC_ASSERT(offsetof(CoreCtxDrawNode, vtx_base) == 0x0CU,
              "CoreCtxDrawNode vtx_base offset mismatch");
STATIC_ASSERT(offsetof(CoreCtxDrawNode, tex_s) == 0x10U,
              "CoreCtxDrawNode tex_s offset mismatch");
STATIC_ASSERT(offsetof(CoreCtxDrawNode, tex_t) == 0x12U,
              "CoreCtxDrawNode tex_t offset mismatch");
STATIC_ASSERT(offsetof(CoreCtxDrawNode, push_mtx) == 0x14U,
              "CoreCtxDrawNode push_mtx offset mismatch");
STATIC_ASSERT(offsetof(CoreCtxDrawNode, next) == 0x18U,
              "CoreCtxDrawNode next offset mismatch");

/* Material sort-tree node threaded into a doubly-linked render order list (0x20 bytes on 32-bit targets). */
typedef struct CoreCtxMaterialBucket {
    u32 sort_key;
    CoreCtxBucketMatDesc *mat_desc;
    CoreCtxDrawNode *draw_head;
    CoreCtxDrawNode *draw_tail;
    struct CoreCtxMaterialBucket *prev;
    struct CoreCtxMaterialBucket *next;
    struct CoreCtxMaterialBucket *left;
    struct CoreCtxMaterialBucket *right;
} CoreCtxMaterialBucket;

#endif /* CORE_DRAW_BUCKET_MODEL_FLUSH_H */
