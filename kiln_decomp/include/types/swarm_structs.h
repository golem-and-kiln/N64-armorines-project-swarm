#ifndef SWARM_STRUCTS_H
#define SWARM_STRUCTS_H

#include "common.h"

/* Standard vector, matrix, and bounds math types */
typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Vec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4f;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Matrix4f {
    f32 m[4][4];
} Matrix4f;

typedef struct Quat4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat4f;

typedef struct BBox3f {
    Vec3f min;
    Vec3f max;
} BBox3f;

/* Verified intrusive list & core engine structures */
typedef struct SwarmListHeader {
    u32 head;
    u32 tail;
    u32 next_offset;
    u32 prev_offset;
    u32 count;
} SwarmListHeader;

STATIC_ASSERT(sizeof(SwarmListHeader) == 0x14, "SwarmListHeader size mismatch");
STATIC_ASSERT(offsetof(SwarmListHeader, next_offset) == 0x08, "SwarmListHeader next_offset mismatch");
STATIC_ASSERT(offsetof(SwarmListHeader, prev_offset) == 0x0C, "SwarmListHeader prev_offset mismatch");
STATIC_ASSERT(offsetof(SwarmListHeader, count) == 0x10, "SwarmListHeader count mismatch");

typedef struct SwarmOffsetTable {
    u32 count;
    u32 offsets[1];
} SwarmOffsetTable;

STATIC_ASSERT(sizeof(SwarmOffsetTable) == 0x08, "SwarmOffsetTable size mismatch");
STATIC_ASSERT(offsetof(SwarmOffsetTable, offsets) == 0x04, "SwarmOffsetTable offsets mismatch");

typedef struct SwarmListNode {
    struct SwarmListNode *next;
    struct SwarmListNode *prev;
} SwarmListNode;

typedef struct SwarmTaskControl {
    u32 reserved_words[15];
    s32 state_code;
} SwarmTaskControl;

STATIC_ASSERT(sizeof(SwarmTaskControl) == 0x40, "SwarmTaskControl size mismatch");
STATIC_ASSERT(offsetof(SwarmTaskControl, state_code) == 0x3C, "SwarmTaskControl state_code mismatch");

typedef struct SwarmIndexSpan {
    u32 reserved_words[2];
    u16 values[1];
} SwarmIndexSpan;

STATIC_ASSERT(offsetof(SwarmIndexSpan, values) == 0x08, "SwarmIndexSpan values mismatch");

typedef struct SwarmMeshContainer {
    u32 reserved_words[29];
    SwarmIndexSpan *index_span;
} SwarmMeshContainer;

typedef struct SwarmEntitySlot {
    u32 reserved_words[8];
    void *first_entity;
} SwarmEntitySlot;

typedef struct SwarmEngineConfig {
    u32 reserved_words[14];
    u32 active_mode;
} SwarmEngineConfig;

STATIC_ASSERT(offsetof(SwarmEngineConfig, active_mode) == 0x38, "SwarmEngineConfig active_mode mismatch");

typedef struct SwarmTaskEntry {
    u8 payload[0x30];
} SwarmTaskEntry;

STATIC_ASSERT(sizeof(SwarmTaskEntry) == 0x30, "SwarmTaskEntry size mismatch");

typedef struct SwarmTaskEvent {
    u16 event_type;
    u16 align_word;
    SwarmTaskEntry *entry;
} SwarmTaskEvent;

typedef struct SwarmTaskRunner {
    u32 reserved_words[5];
    u32 target_data[10];
    s32 state_index;
    SwarmTaskEntry *entries;
} SwarmTaskRunner;

typedef struct SwarmFreeNode {
    struct SwarmFreeNode *next;
} SwarmFreeNode;

typedef struct SwarmAllocator {
    u32 reserved_words[11];
    SwarmFreeNode *free_list;
} SwarmAllocator;

typedef struct SwarmSubsystemStatus {
    u32 header_word;
    u32 primary_active;
    u32 secondary_active;
    u32 reserved_words[106];
    u32 active_value;
} SwarmSubsystemStatus;

STATIC_ASSERT(offsetof(SwarmSubsystemStatus, primary_active) == 0x04, "SwarmSubsystemStatus primary_active mismatch");
STATIC_ASSERT(offsetof(SwarmSubsystemStatus, secondary_active) == 0x08, "SwarmSubsystemStatus secondary_active mismatch");
STATIC_ASSERT(offsetof(SwarmSubsystemStatus, active_value) == 0x1B4, "SwarmSubsystemStatus active_value mismatch");

typedef struct SwarmActorInstance {
    u32 reserved_head[56];
    u32 status_flags;
    u32 reserved_body[331];
    s16 state_id;
    s16 prev_state_id;
    u32 reserved_mid;
    s32 state_timer;
    u32 reserved_post;
    void *prev_update_fn;
    void *update_fn;
    u32 reserved_tail[117];
    void *alt_update_fn;
} SwarmActorInstance;

typedef void (*SwarmStateEnterFn)(SwarmActorInstance *actor, s32 transition_param);

typedef struct SwarmStateDesc {
    SwarmStateEnterFn on_enter;
    u32 enter_flags;
    u32 exit_flags;
    void *on_update;
    void *alt_fn;
    u32 extra_word;
} SwarmStateDesc;

typedef struct SwarmAnimHandle {
    u32 reserved_words[4];
    void *resource_ptr;
} SwarmAnimHandle;

STATIC_ASSERT(offsetof(SwarmAnimHandle, resource_ptr) == 0x10, "SwarmAnimHandle resource_ptr mismatch");

typedef struct SwarmEventMesgSlot {
    void *msg_queue;
    void *message;
} SwarmEventMesgSlot;

typedef struct SwarmCommandPacket {
    u8 opcode;
    u8 sub_id;
    s16 param;
} SwarmCommandPacket;

STATIC_ASSERT(sizeof(SwarmCommandPacket) == 0x04, "SwarmCommandPacket size mismatch");
STATIC_ASSERT(offsetof(SwarmCommandPacket, sub_id) == 0x01, "SwarmCommandPacket sub_id mismatch");
STATIC_ASSERT(offsetof(SwarmCommandPacket, param) == 0x02, "SwarmCommandPacket param mismatch");

/* Unified generic helper types shared across decompiled modules */
typedef struct SwarmS32Slot {
    s32 value;
} SwarmS32Slot;

STATIC_ASSERT(sizeof(SwarmS32Slot) == 0x04U, "SwarmS32Slot size mismatch");

typedef struct SwarmU32Slot {
    u32 value;
} SwarmU32Slot;

STATIC_ASSERT(sizeof(SwarmU32Slot) == 0x04U, "SwarmU32Slot size mismatch");

typedef struct SwarmU16Slot {
    u16 value;
} SwarmU16Slot;

STATIC_ASSERT(sizeof(SwarmU16Slot) == 0x02U, "SwarmU16Slot size mismatch");

typedef struct SwarmRdpCommand {
    u32 w0;
    u32 w1;
} SwarmRdpCommand;

STATIC_ASSERT(sizeof(SwarmRdpCommand) == 0x08U, "SwarmRdpCommand size mismatch");

typedef struct SwarmByteView {
    u8 bytes[1];
} SwarmByteView;

typedef struct SwarmOverlayPtrSlot {
    u32 addr;
} SwarmOverlayPtrSlot;

STATIC_ASSERT(sizeof(SwarmOverlayPtrSlot) == 0x04U, "SwarmOverlayPtrSlot size mismatch");

typedef struct SwarmPixelBuf {
    u16 pixels[1];
} SwarmPixelBuf;

typedef struct SwarmRect {
    s32 min_x;
    s32 max_x;
    s32 min_y;
    s32 max_y;
} SwarmRect;

STATIC_ASSERT(sizeof(SwarmRect) == 0x10U, "SwarmRect size mismatch");

typedef struct SwarmFxParam {
    s32 param0;
    s32 param1;
} SwarmFxParam;

STATIC_ASSERT(sizeof(SwarmFxParam) == 0x08U, "SwarmFxParam size mismatch");

typedef struct SwarmActorKindDesc {
    s32 kind;
} SwarmActorKindDesc;

STATIC_ASSERT(offsetof(SwarmActorKindDesc, kind) == 0x00U, "SwarmActorKindDesc kind mismatch");

typedef struct SwarmCameraTick {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 delta_time;
} SwarmCameraTick;

STATIC_ASSERT(offsetof(SwarmCameraTick, delta_time) == 0x04U, "SwarmCameraTick delta_time mismatch");

typedef struct SwarmMesgQueueWords {
    u32 words[6];
} SwarmMesgQueueWords;

STATIC_ASSERT(sizeof(SwarmMesgQueueWords) == 0x18U, "SwarmMesgQueueWords size mismatch");

typedef struct SwarmFixedMtxWords {
    u32 words[16];
} SwarmFixedMtxWords;

STATIC_ASSERT(sizeof(SwarmFixedMtxWords) == 0x40U, "SwarmFixedMtxWords size mismatch");

typedef struct SwarmFixedMtxParts {
    u32 int_part[8];
    u32 frac_part[8];
} SwarmFixedMtxParts;

STATIC_ASSERT(sizeof(SwarmFixedMtxParts) == 0x40U, "SwarmFixedMtxParts size mismatch");

#endif /* SWARM_STRUCTS_H */
