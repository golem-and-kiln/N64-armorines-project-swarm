#ifndef ANIM_POSE_KIND_TAG_QUERIES_H
#define ANIM_POSE_KIND_TAG_QUERIES_H

#include "common.h"

/* Opaque single-byte view for returning integer flag masks through void * API signatures. */
typedef struct AnimPoseFlagResult {
    u8 byte;
} AnimPoseFlagResult;

/* Descriptor block referenced at offset 0x14 of an actor instance. */
typedef struct AnimPoseDesc {
    s32 kind_id;       /* 0x00: descriptor kind tag (1, 4, or 0xB) */
    u32 pad_04[4]; /* 0x04: unreferenced padding */
    u32 flags_14;      /* 0x14: primary capability/state flag mask */
    u32 pad_18[15]; /* 0x18: unreferenced padding */
    u32 flags_54;      /* 0x54: secondary capability/state flag mask */
} AnimPoseDesc;

STATIC_ASSERT(offsetof(AnimPoseDesc, kind_id) == 0x00, "AnimPoseDesc kind_id offset mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, flags_14) == 0x14, "AnimPoseDesc flags_14 offset mismatch");
STATIC_ASSERT(offsetof(AnimPoseDesc, flags_54) == 0x54, "AnimPoseDesc flags_54 offset mismatch");

/* Actor view exposing the descriptor address (0x14) and signed counter/state slot (0x154). */
typedef struct AnimPoseActor {
    u32 pad_00[5];  /* 0x00: unreferenced padding */
    u32 desc_addr;       /* 0x14: 32-bit address of AnimPoseDesc */
    u32 pad_18[79]; /* 0x18: unreferenced padding */
    s32 counter_154;     /* 0x154: signed threshold/counter tested <= 0 */
} AnimPoseActor;

STATIC_ASSERT(offsetof(AnimPoseActor, desc_addr) == 0x14, "AnimPoseActor desc_addr offset mismatch");
STATIC_ASSERT(offsetof(AnimPoseActor, counter_154) == 0x154, "AnimPoseActor counter_154 offset mismatch");

#endif /* ANIM_POSE_KIND_TAG_QUERIES_H */
