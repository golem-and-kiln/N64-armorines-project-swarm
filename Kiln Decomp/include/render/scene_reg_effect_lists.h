#ifndef RENDER_SCENE_REG_EFFECT_LISTS_H
#define RENDER_SCENE_REG_EFFECT_LISTS_H

#include "common.h"
#include "types/swarm_structs.h"

/* Frame timing block stored at the start of kCameraTable_0008. */
typedef struct RenderSetFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;
} RenderSetFrameTiming;

STATIC_ASSERT(offsetof(RenderSetFrameTiming, frame_step) == 0x04U, "RenderSetFrameTiming frame_step mismatch");

/* Effect descriptor attached to RenderSetFxNode. */
typedef struct RenderSetFxDesc {
    u8 pad_00[0x0C]; /* 0x00: unreferenced padding */
    u16 duration_q8;
    u16 flags;
} RenderSetFxDesc;

STATIC_ASSERT(offsetof(RenderSetFxDesc, duration_q8) == 0x0CU, "RenderSetFxDesc duration_q8 mismatch");
STATIC_ASSERT(offsetof(RenderSetFxDesc, flags) == 0x0EU, "RenderSetFxDesc flags mismatch");

/* Intrusive active/free node for scene effect lifetimes. */
typedef struct RenderSetFxNode {
    struct RenderSetFxNode *next;
    struct RenderSetFxNode *prev;
    RenderSetFxDesc *fx;
    f32 timer;
} RenderSetFxNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderSetFxNode) == 0x10U, "RenderSetFxNode size mismatch");
STATIC_ASSERT(offsetof(RenderSetFxNode, prev) == 0x04U, "RenderSetFxNode prev mismatch");
STATIC_ASSERT(offsetof(RenderSetFxNode, fx) == 0x08U, "RenderSetFxNode fx mismatch");
STATIC_ASSERT(offsetof(RenderSetFxNode, timer) == 0x0CU, "RenderSetFxNode timer mismatch");
#endif

/* 24-byte default/evaluated lighting output buffer filled by RenderSet_Update_0043. */
typedef struct RenderSetLightResult {
    u32 words[6];
} RenderSetLightResult;

STATIC_ASSERT(sizeof(RenderSetLightResult) == 0x18U, "RenderSetLightResult size mismatch");

/* 20-byte world event packet initialized via WorldEvt_Get_0026. */
typedef struct RenderSetWorldEvent {
    u32 words[5];
} RenderSetWorldEvent;

STATIC_ASSERT(sizeof(RenderSetWorldEvent) == 0x14U, "RenderSetWorldEvent size mismatch");

/* Section header returned by SwarmOffsetTable_GetEntry(table, 2) for lighting zones. */
typedef struct RenderSetZoneSection {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 count;
} RenderSetZoneSection;

STATIC_ASSERT(offsetof(RenderSetZoneSection, count) == 0x04U, "RenderSetZoneSection count mismatch");

/* Indirect holder pointing to a zone's SwarmOffsetTable. */
typedef struct RenderSetZoneTableRef {
    SwarmOffsetTable *table;
} RenderSetZoneTableRef;

/* 8-byte zone entry in the scene registry array at 0x15E4. */
typedef struct RenderSetZoneSlot {
    RenderSetZoneTableRef *table_ref;
    void *bounds;
} RenderSetZoneSlot;

/* World entry descriptor referenced at RenderSetWorldEntry + 0x14. */
typedef struct RenderSetWorldEntryDesc {
    s32 entry_type;
    u8 pad_04[0x38]; /* 0x04: unreferenced padding */
    u32 flags_3c; /* 0x3C: descriptor behavior bitflags */
} RenderSetWorldEntryDesc;

STATIC_ASSERT(offsetof(RenderSetWorldEntryDesc, entry_type) == 0x00U, "RenderSetWorldEntryDesc entry_type mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntryDesc, flags_3c) == 0x3CU, "RenderSetWorldEntryDesc flags_3c mismatch");

/* World entry element (0x2B0 bytes) stored in the scene registry array at 0xE0. */
typedef struct RenderSetWorldEntry {
    u32 pad_00; /* 0x00: unreferenced padding */
    Vec3f pos;
    u32 pad_10; /* 0x10: unreferenced padding */
    const RenderSetWorldEntryDesc *desc;
    u8 pad_18[0xAC]; /* 0x18: unreferenced padding */
    u16 type_id;
    u8 pad_c6[0x1A]; /* 0xC6: unreferenced padding */
    u32 flags_e0; /* 0xE0: entry registration bitflags */
    u8 pad_e4[0x6C]; /* 0xE4: unreferenced padding */
    u32 pose_150; /* 0x150: inline pose/event state sub-struct */
    s32 active_154; /* 0x154: active state flag checked when require_active is non-zero */
    u8 pad_158[0x64]; /* 0x158: unreferenced padding */
    s32 link_1bc; /* 0x1BC: match key / linked-entry pointer */
    u8 pad_1c0[0x62]; /* 0x1C0: unreferenced padding */
    u8 dfc_list_idx_222; /* 0x222: index assigned in registry->list_dfc */
    u8 pad_223[0x8D]; /* 0x223: unreferenced padding */
} RenderSetWorldEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderSetWorldEntry) == 0x2B0U, "RenderSetWorldEntry size mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, pos) == 0x04U, "RenderSetWorldEntry pos mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, desc) == 0x14U, "RenderSetWorldEntry desc mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, type_id) == 0xC4U, "RenderSetWorldEntry type_id mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, flags_e0) == 0xE0U, "RenderSetWorldEntry flags_e0 mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, pose_150) == 0x150U, "RenderSetWorldEntry pose_150 mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, active_154) == 0x154U, "RenderSetWorldEntry active_154 mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, link_1bc) == 0x1BCU, "RenderSetWorldEntry link_1bc mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, dfc_list_idx_222) == 0x222U, "RenderSetWorldEntry dfc_list_idx_222 mismatch");
#endif

/* Subset of gSceneRegistry fields accessed by scene_reg_effect_lists.c. */
typedef struct RenderSetRegistry {
    u8 pad_00[0xE0]; /* 0x00: unreferenced padding */
    RenderSetWorldEntry *world_entries;
    u32 pad_e4; /* 0xE4: unreferenced padding */
    s32 world_entry_count;
    RenderSetWorldEntry *list_0ec[0x200];
    s32 count_8ec;
    RenderSetWorldEntry *list_8f0[0x80];
    s32 count_af0;
    u8 pad_af4[0x104]; /* 0xAF4: unreferenced padding */
    RenderSetWorldEntry *list_bf8[0x80];
    s32 count_df8;
    RenderSetWorldEntry *list_dfc[0x40];
    s32 count_efc;
    u32 pad_f00; /* 0xF00: unreferenced padding */
    RenderSetWorldEntry *list_f04[0x20];
    s32 count_f84;
    u8 pad_f88[0xC8]; /* 0xF88: unreferenced padding */
    RenderSetWorldEntry *list_1050[0x10];
    s32 count_1090;
    RenderSetWorldEntry *list_1094[0x20];
    s32 count_1114;
    RenderSetWorldEntry *list_1118[0x20];
    s32 count_1198;
    u8 pad_119c[0x104]; /* 0x119C: unreferenced padding */
    s32 spin_count_12a0; /* 0x12A0: spin-wait loop iteration count A */
    s32 spin_count_12a4; /* 0x12A4: spin-wait loop iteration count B */
    u8 pad_12a8[0x10]; /* 0x12A8: unreferenced padding */
    SwarmListHeader active_fx_list;
    SwarmListHeader free_fx_list;
    u8 pad_12e0[0x300]; /* 0x12E0: unreferenced padding */
    s32 zone_count;
    RenderSetZoneSlot zone_slots[1];
    u8 pad_15ec[0x10DF8]; /* 0x15EC: unreferenced padding */
    s32 request_mode_123e4; /* 0x123E4: request mode (set to 3) */
    s32 request_active_123e8; /* 0x123E8: request active flag (set to 1) */
    u8 pad_123ec[0x20]; /* 0x123EC: unreferenced padding */
    s32 request_code_1240c; /* 0x1240C: request code (0x2AF8 or 0x2B5D) */
    u8 pad_12410[0x08]; /* 0x12410: unreferenced padding */
    s32 request_state_12418; /* 0x12418: request state word (cleared to 0) */
    s32 request_target_1241c; /* 0x1241C: target actor pointer/address for request */
} RenderSetRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderSetRegistry, world_entries) == 0xE0U, "RenderSetRegistry world_entries mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, world_entry_count) == 0xE8U, "RenderSetRegistry world_entry_count mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, list_0ec) == 0xECU, "RenderSetRegistry list_0ec mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, count_8ec) == 0x8ECU, "RenderSetRegistry count_8ec mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, list_8f0) == 0x8F0U, "RenderSetRegistry list_8f0 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, count_af0) == 0xAF0U, "RenderSetRegistry count_af0 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, list_bf8) == 0xBF8U, "RenderSetRegistry list_bf8 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, count_df8) == 0xDF8U, "RenderSetRegistry count_df8 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, list_dfc) == 0xDFCU, "RenderSetRegistry list_dfc mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, count_efc) == 0xEFCU, "RenderSetRegistry count_efc mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, list_f04) == 0xF04U, "RenderSetRegistry list_f04 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, count_f84) == 0xF84U, "RenderSetRegistry count_f84 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, list_1050) == 0x1050U, "RenderSetRegistry list_1050 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, count_1090) == 0x1090U, "RenderSetRegistry count_1090 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, list_1094) == 0x1094U, "RenderSetRegistry list_1094 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, count_1114) == 0x1114U, "RenderSetRegistry count_1114 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, list_1118) == 0x1118U, "RenderSetRegistry list_1118 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, count_1198) == 0x1198U, "RenderSetRegistry count_1198 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, spin_count_12a0) == 0x12A0U, "RenderSetRegistry spin_count_12a0 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, spin_count_12a4) == 0x12A4U, "RenderSetRegistry spin_count_12a4 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, active_fx_list) == 0x12B8U, "RenderSetRegistry active_fx_list mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, free_fx_list) == 0x12CCU, "RenderSetRegistry free_fx_list mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, zone_count) == 0x15E0U, "RenderSetRegistry zone_count mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, zone_slots) == 0x15E4U, "RenderSetRegistry zone_slots mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, request_mode_123e4) == 0x123E4U, "RenderSetRegistry request_mode_123e4 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, request_active_123e8) == 0x123E8U, "RenderSetRegistry request_active_123e8 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, request_code_1240c) == 0x1240CU, "RenderSetRegistry request_code_1240c mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, request_state_12418) == 0x12418U, "RenderSetRegistry request_state_12418 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, request_target_1241c) == 0x1241CU, "RenderSetRegistry request_target_1241c mismatch");
#endif

#endif /* RENDER_SCENE_REG_EFFECT_LISTS_H */
