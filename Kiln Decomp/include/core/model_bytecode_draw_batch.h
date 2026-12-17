#ifndef CORE_MODEL_BYTECODE_DRAW_BATCH_H
#define CORE_MODEL_BYTECODE_DRAW_BATCH_H

#include "common.h"

/* 32-bit word view for byte-array global variables. */
typedef struct CoreWordSlot {
    u32 value;
} CoreWordSlot;

STATIC_ASSERT(sizeof(CoreWordSlot) == 0x04U, "CoreWordSlot size mismatch");

/* N64 RDP/RSP 64-bit display list command packet. */
typedef struct CoreRdpCommand {
    u32 w0;
    u32 w1;
} CoreRdpCommand;

STATIC_ASSERT(sizeof(CoreRdpCommand) == 0x08U, "CoreRdpCommand size mismatch");

/* Allocation handle slot holding the unpacked buffer pointer and byte size. */
typedef struct CoreCtxAllocSlot {
    void *data;
    u32 size;
} CoreCtxAllocSlot;

STATIC_ASSERT(offsetof(CoreCtxAllocSlot, data) == 0x00U, "CoreCtxAllocSlot data offset mismatch");

/* Per-model morph animation state stored in offset-table entry 6. */
typedef struct CoreMorphAnimState {
    u32 frame_tag;
    f32 phase;
} CoreMorphAnimState;

STATIC_ASSERT(sizeof(CoreMorphAnimState) == 0x08U, "CoreMorphAnimState size mismatch");

/* N64 16-byte vertex record used for morph target interpolation. */
typedef struct CoreMorphVertex {
    s16 x;
    s16 y;
    s16 z;
    u16 flags;
    s16 u;
    s16 v;
    s8 nx;
    s8 ny;
    s8 nz;
    u8 alpha;
} CoreMorphVertex;

STATIC_ASSERT(sizeof(CoreMorphVertex) == 0x10U, "CoreMorphVertex size mismatch");
STATIC_ASSERT(offsetof(CoreMorphVertex, nx) == 0x0CU, "CoreMorphVertex nx offset mismatch");
STATIC_ASSERT(offsetof(CoreMorphVertex, nz) == 0x0EU, "CoreMorphVertex nz offset mismatch");

/* Vertex keyframe container header stored in model entry 0. */
typedef struct CoreMorphVertexFrame {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 vertex_count;
    CoreMorphVertex vertices[1];
} CoreMorphVertexFrame;

STATIC_ASSERT(offsetof(CoreMorphVertexFrame, vertex_count) == 0x04U,
              "CoreMorphVertexFrame vertex_count offset mismatch");
STATIC_ASSERT(offsetof(CoreMorphVertexFrame, vertices) == 0x08U,
              "CoreMorphVertexFrame vertices offset mismatch");

/* Active display-list render target state holding the frame DL base address. */
typedef struct CoreCtxRenderTarget {
    u32 pad_00[0x45]; /* 0x00: unreferenced padding */
    u32 dl_base_addr;
} CoreCtxRenderTarget;

STATIC_ASSERT(offsetof(CoreCtxRenderTarget, dl_base_addr) == 0x114U,
              "CoreCtxRenderTarget dl_base_addr offset mismatch");

/* Queued model instance parameters staged for sorted material batching (0x10 bytes on 32-bit targets). */
typedef struct CoreQueuedDrawInstance {
    u32 mtx_addr;
    u32 lights_addr;
    void *vtx_base;
    u32 push_mtx;
} CoreQueuedDrawInstance;

/* Runtime submesh material descriptor populated by ActorFx_Update_0063. */
typedef struct CoreBucketMatDesc {
    u32 flags;
    u32 sort_id;
    u32 pad_08[4]; /* 0x08: unreferenced padding */
    u16 tex_s;
    u16 tex_t;
} CoreBucketMatDesc;

STATIC_ASSERT(offsetof(CoreBucketMatDesc, sort_id) == 0x04U, "CoreBucketMatDesc sort_id offset mismatch");
STATIC_ASSERT(offsetof(CoreBucketMatDesc, tex_s) == 0x18U, "CoreBucketMatDesc tex_s offset mismatch");
STATIC_ASSERT(offsetof(CoreBucketMatDesc, tex_t) == 0x1AU, "CoreBucketMatDesc tex_t offset mismatch");

/* Per-instance draw node linked onto a sorted material bucket (0x1C bytes on 32-bit targets). */
typedef struct CoreDrawNode {
    u32 dl_addr;
    u32 mtx_addr;
    u32 lights_addr;
    u32 vtx_base;
    u16 tex_s;
    u16 tex_t;
    u32 push_mtx;
    struct CoreDrawNode *next;
} CoreDrawNode;

/* Material sort-tree node threaded into a doubly-linked render order list (0x20 bytes on 32-bit targets). */
typedef struct CoreMaterialBucket {
    u32 sort_key;
    CoreBucketMatDesc *mat_desc;
    CoreDrawNode *draw_head;
    CoreDrawNode *draw_tail;
    struct CoreMaterialBucket *prev;
    struct CoreMaterialBucket *next;
    struct CoreMaterialBucket *left;
    struct CoreMaterialBucket *right;
} CoreMaterialBucket;

#endif /* CORE_MODEL_BYTECODE_DRAW_BATCH_H */
