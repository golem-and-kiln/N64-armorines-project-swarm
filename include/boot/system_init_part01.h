#ifndef BOOT_SYSTEM_INIT_PART01_H
#define BOOT_SYSTEM_INIT_PART01_H

#include "common.h"

/* 16-bit RGBA5551 framebuffer view for full-screen clear operations. */
typedef struct SysInitPixelBuffer {
    u16 pixels[1];
} SysInitPixelBuffer;

/* Saved 84-byte (21-word) render slot block captured across state transitions. */
typedef struct SysInitSavedBlock {
    u32 words[21];
} SysInitSavedBlock;

STATIC_ASSERT(sizeof(SysInitSavedBlock) == 0x54, "SysInitSavedBlock size mismatch");

/* Saved 3-word integer/fixed vector captured per render slot. */
typedef struct SysInitSavedVec3 {
    s32 x;
    s32 y;
    s32 z;
} SysInitSavedVec3;

STATIC_ASSERT(sizeof(SysInitSavedVec3) == 0x0C, "SysInitSavedVec3 size mismatch");

/* Per-viewport render slot state (0xD18 bytes per slot). */
typedef struct SysInitRenderSlot {
    u32 reserved_00;       /* TODO: verify slot header word at 0x00 */
    SysInitSavedVec3 vec;  /* 0x04: saved/active 3-word vector */
    u32 resource_ptr;      /* 0x10: active render-set resource pointer/address */
    u32 reserved_14[18];   /* TODO: verify slot fields 0x14..0x58 */
    f32 float_5c;          /* 0x5C: TODO: verify scalar parameter */
    u32 reserved_60[326];  /* TODO: verify slot fields 0x60..0x574 */
    SysInitSavedBlock block; /* 0x578: saved 21-word render state block */
    u32 reserved_5cc[467]; /* TODO: verify trailing slot fields 0x5CC..0xD14 */
} SysInitRenderSlot;

STATIC_ASSERT(sizeof(SysInitRenderSlot) == 0xD18, "SysInitRenderSlot size mismatch");
STATIC_ASSERT(offsetof(SysInitRenderSlot, vec) == 0x04, "SysInitRenderSlot vec mismatch");
STATIC_ASSERT(offsetof(SysInitRenderSlot, resource_ptr) == 0x10, "SysInitRenderSlot resource_ptr mismatch");
STATIC_ASSERT(offsetof(SysInitRenderSlot, float_5c) == 0x5C, "SysInitRenderSlot float_5c mismatch");
STATIC_ASSERT(offsetof(SysInitRenderSlot, block) == 0x578, "SysInitRenderSlot block mismatch");

/* Render slot controller header at gRenderState_0108. */
typedef struct SysInitRenderState {
    u32 reserved_00; /* TODO: verify header word at 0x00 */
    u32 slots_addr;  /* 0x04: base address of SysInitRenderSlot array */
    s32 slot_count;  /* 0x08: number of active render slots */
} SysInitRenderState;

STATIC_ASSERT(offsetof(SysInitRenderState, slots_addr) == 0x04, "SysInitRenderState slots_addr mismatch");
STATIC_ASSERT(offsetof(SysInitRenderState, slot_count) == 0x08, "SysInitRenderState slot_count mismatch");

/* Camera/render snapshot override state at gBootState_0048 (0x1B0 bytes). */
typedef struct SysInitBootState {
    s32 active;                         /* 0x000: non-zero when override mode is active */
    s32 mode;                           /* 0x004: 0=off, 1=full restore, 2=block-only */
    s32 countdown;                      /* 0x008: frame timer (initialized to 0xF0) */
    s32 target_actor_id;                /* 0x00C: tracked actor identifier */
    SysInitSavedBlock saved_blocks[4];  /* 0x010: per-slot saved 0x54-byte blocks */
    SysInitSavedVec3 saved_vecs[4];     /* 0x160: per-slot saved 3-word vectors */
    f32 saved_floats[4];                /* 0x190: per-slot saved f32 parameters */
    s32 saved_ids[4];                   /* 0x1A0: per-slot saved resource indices */
} SysInitBootState;

STATIC_ASSERT(sizeof(SysInitBootState) == 0x1B0, "SysInitBootState size mismatch");
STATIC_ASSERT(offsetof(SysInitBootState, mode) == 0x04, "SysInitBootState mode mismatch");
STATIC_ASSERT(offsetof(SysInitBootState, countdown) == 0x08, "SysInitBootState countdown mismatch");
STATIC_ASSERT(offsetof(SysInitBootState, target_actor_id) == 0x0C, "SysInitBootState target_actor_id mismatch");
STATIC_ASSERT(offsetof(SysInitBootState, saved_blocks) == 0x10, "SysInitBootState saved_blocks mismatch");
STATIC_ASSERT(offsetof(SysInitBootState, saved_vecs) == 0x160, "SysInitBootState saved_vecs mismatch");
STATIC_ASSERT(offsetof(SysInitBootState, saved_floats) == 0x190, "SysInitBootState saved_floats mismatch");
STATIC_ASSERT(offsetof(SysInitBootState, saved_ids) == 0x1A0, "SysInitBootState saved_ids mismatch");

/* Minimal actor view exposing the tracked actor ID and state ID fields. */
typedef struct SysInitActorView {
    u32 reserved_00[354]; /* TODO: reuse SwarmActorInstance once actor_id at 0x588 is added */
    s32 actor_id;         /* 0x588: actor identifier compared against gActorState_0077 */
    u32 reserved_58c[33]; /* TODO: verify fields 0x58C..0x60C */
    u16 state_id;         /* 0x610: current actor state ID */
} SysInitActorView;

STATIC_ASSERT(offsetof(SysInitActorView, actor_id) == 0x588, "SysInitActorView actor_id mismatch");
STATIC_ASSERT(offsetof(SysInitActorView, state_id) == 0x610, "SysInitActorView state_id mismatch");

#endif /* BOOT_SYSTEM_INIT_PART01_H */
