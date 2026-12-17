#ifndef ACTOR_EFFECT_POOL_TEARDOWN_H
#define ACTOR_EFFECT_POOL_TEARDOWN_H

#include "common.h"
#include "types/swarm_structs.h"

/* Frame timing view over gCoreState_0129 providing frame rate divisor at 0x04. */
typedef struct ActorFxTimingConfig {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_divisor;
} ActorFxTimingConfig;

STATIC_ASSERT(offsetof(ActorFxTimingConfig, frame_divisor) == 0x04U,
              "ActorFxTimingConfig frame_divisor offset mismatch");

/* Intrusive node stored in ActorFxPool free/active lists (0x3C bytes). */
typedef struct ActorFxNode {
    struct ActorFxNode *next;
    struct ActorFxNode *prev;
    u8 pad_08[0x34]; /* 0x08: unreferenced padding */
} ActorFxNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorFxNode) == 0x3CU, "ActorFxNode size mismatch");
STATIC_ASSERT(offsetof(ActorFxNode, prev) == 0x04U, "ActorFxNode prev offset mismatch");
#endif

/* Effect node pool holding free and active intrusive list headers. */
typedef struct ActorFxPool {
    SwarmListHeader free_list;
    SwarmListHeader active_list;
    u32 active_count; /* 0x28: active entry count cleared on pool teardown */
} ActorFxPool;

STATIC_ASSERT(offsetof(ActorFxPool, active_list) == 0x14U, "ActorFxPool active_list offset mismatch");
STATIC_ASSERT(offsetof(ActorFxPool, active_count) == 0x28U, "ActorFxPool active_count offset mismatch");

/* Flicker mode parameters stored inside ActorFxChannelDesc at offset 0x04. */
typedef struct ActorFxFlickerParams {
    f32 period;
    u8 min_level;
    u8 max_level;
    u8 pad_0a[10]; /* 0x0A: unreferenced padding */
} ActorFxFlickerParams;

STATIC_ASSERT(sizeof(ActorFxFlickerParams) == 0x10U, "ActorFxFlickerParams size mismatch");
STATIC_ASSERT(offsetof(ActorFxFlickerParams, min_level) == 0x04U, "ActorFxFlickerParams min_level offset mismatch");
STATIC_ASSERT(offsetof(ActorFxFlickerParams, max_level) == 0x05U, "ActorFxFlickerParams max_level offset mismatch");

/* Mode-specific payload for ActorFxChannelDesc (16-byte ramp samples or flicker config). */
typedef union ActorFxChannelPayload {
    u8 samples[16];
    ActorFxFlickerParams flicker;
} ActorFxChannelPayload;

STATIC_ASSERT(sizeof(ActorFxChannelPayload) == 0x10U, "ActorFxChannelPayload size mismatch");

/* Descriptor driving a single actor effect channel (ramp or random flicker). */
typedef struct ActorFxChannelDesc {
    s32 mode;
    ActorFxChannelPayload data;
    f32 duration;
} ActorFxChannelDesc;

STATIC_ASSERT(sizeof(ActorFxChannelDesc) == 0x18U, "ActorFxChannelDesc size mismatch");
STATIC_ASSERT(offsetof(ActorFxChannelDesc, data) == 0x04U, "ActorFxChannelDesc data offset mismatch");
STATIC_ASSERT(offsetof(ActorFxChannelDesc, duration) == 0x14U, "ActorFxChannelDesc duration offset mismatch");

/* Runtime state for one actor effect channel (12 bytes). */
typedef struct ActorFxChannel {
    ActorFxChannelDesc *desc;
    f32 timer;
    f32 value;
} ActorFxChannel;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorFxChannel) == 0x0CU, "ActorFxChannel size mismatch");
STATIC_ASSERT(offsetof(ActorFxChannel, timer) == 0x04U, "ActorFxChannel timer offset mismatch");
STATIC_ASSERT(offsetof(ActorFxChannel, value) == 0x08U, "ActorFxChannel value offset mismatch");
#endif

#endif /* ACTOR_EFFECT_POOL_TEARDOWN_H */
