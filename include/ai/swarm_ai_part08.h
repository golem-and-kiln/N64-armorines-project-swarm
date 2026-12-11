#ifndef AI_SWARM_AI_PART08_H
#define AI_SWARM_AI_PART08_H

#include "common.h"
#include "types/swarm_structs.h"

/* Allocation flags passed to Boot_Update_0003 and Boot_Update_0012 for cinema buffers. */
#define SWARM_CINEMA_ALLOC_FLAGS         0x13
/* Byte size of the 8-byte chunk header skipped by SwarmAi_Stub_0093. */
#define SWARM_CINEMA_CHUNK_HEADER_SIZE   0x08
/* Byte size of the 16-byte allocation header prepended by SwarmAi_Update_0096. */
#define SWARM_CINEMA_TEMP_HEADER_SIZE    0x10

/* Track table top-level entry indices inside gEngineConfig->track_table. */
#define SWARM_CINEMA_TABLE_SHOTS         0
#define SWARM_CINEMA_TABLE_TIMELINE      1
#define SWARM_CINEMA_TABLE_EVENTS        2

/* Camera spline channel indices inside each shot sub-table. */
#define SWARM_CINEMA_CHANNEL_EYE         0
#define SWARM_CINEMA_CHANNEL_TARGET      1

/* Sentinel timestamps for cinema event dispatch in SwarmAi_Update_0083. */
#define SWARM_CINEMA_FIRED_THRESHOLD_F   (-10000.0f)
#define SWARM_CINEMA_FIRED_SENTINEL_F    (-20000.0f)
/* Default look-at X coordinate returned when no cinema is active. */
#define SWARM_CINEMA_DEFAULT_TARGET_X_F  10.0f

/* FX entry type/subtype pairs that trigger a chained cinema via SwarmAi_Update_0079. */
#define SWARM_CINEMA_FX_TYPE_01          0x01U
#define SWARM_CINEMA_FX_SUBTYPE_01_CHAIN 0x05U
#define SWARM_CINEMA_FX_TYPE_09          0x09U
#define SWARM_CINEMA_FX_SUBTYPE_09_CHAIN 0x04U
#define SWARM_CINEMA_FX_TYPE_0A          0x0AU
#define SWARM_CINEMA_FX_SUBTYPE_0A_CHAIN 0x03U

/* FX status flag masks applied when a cinema event fires. */
#define SWARM_CINEMA_FX_FLAG_TRIGGERED   0x0001U
#define SWARM_CINEMA_FX_FLAG_CLEAR_MASK  0xFFEFU

/* Single signed integer slot overlaid on kCoreTable_0030. */
typedef struct SwarmCinemaFlagSlot {
    s32 enabled;
} SwarmCinemaFlagSlot;

/* Opaque byte handle wrapper for typed integer-to-pointer conversions. */
typedef struct SwarmCinemaOpaqueHandle {
    u8 byte;
} SwarmCinemaOpaqueHandle;

/* Cinema directory entry (0x4C-byte stride) scanned by SwarmAi_Update_0081. */
typedef struct SwarmCinemaDirEntry {
    s32 level_id;         /* 0x00: destination level ID stored to config->pending_level */
    u32 slot_04;          /* TODO: verify cinema directory word at 0x04 */
    s32 cinema_id;        /* 0x08: cinema ID stored to config->pending_cinema_id */
    u32 flags_0c;         /* 0x0C: mode flags (low 2 bits checked by SwarmAi_Update_0080) */
    u32 reserved_10[2];   /* TODO: verify cinema directory words 0x10-0x17 */
    char name[0x34];      /* 0x18: null-terminated cinema name matched by AnimPose_Get_0115 */
} SwarmCinemaDirEntry;

STATIC_ASSERT(sizeof(SwarmCinemaDirEntry) == 0x4CU, "SwarmCinemaDirEntry size mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaDirEntry, cinema_id) == 0x08U, "SwarmCinemaDirEntry cinema_id mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaDirEntry, name) == 0x18U, "SwarmCinemaDirEntry name mismatch");

/* Loaded cinema directory buffer containing an 8-byte header followed by entries. */
typedef struct SwarmCinemaDirectory {
    u32 header_words[2];          /* TODO: verify cinema directory header words */
    SwarmCinemaDirEntry entries[1];
} SwarmCinemaDirectory;

STATIC_ASSERT(offsetof(SwarmCinemaDirectory, entries) == 0x08U, "SwarmCinemaDirectory entries mismatch");

/* Cache handle returned by Boot_Update_0003 for the cinema directory block. */
typedef struct SwarmCinemaDirHandle {
    SwarmCinemaDirectory *directory;
} SwarmCinemaDirHandle;

/* Scheduled cinema event descriptor (0x0C-byte stride) in track_table entry 2. */
typedef struct SwarmCinemaEventEntry {
    f32 trigger_time; /* 0x00: event fire time (-20000.0f once already triggered) */
    s32 bank_select;  /* 0x04: 0 selects primary FX array, non-zero selects secondary FX array */
    s32 fx_index;     /* 0x08: index into the selected 0x18-byte FX entry array */
} SwarmCinemaEventEntry;

STATIC_ASSERT(sizeof(SwarmCinemaEventEntry) == 0x0CU, "SwarmCinemaEventEntry size mismatch");

/* Table of scheduled cinema events returned by SwarmOffsetTable_GetEntry(track_table, 2). */
typedef struct SwarmCinemaEventTable {
    u32 header_word_00; /* TODO: verify event table header word */
    s32 count;          /* 0x04: number of scheduled event entries */
    SwarmCinemaEventEntry entries[1];
} SwarmCinemaEventTable;

STATIC_ASSERT(offsetof(SwarmCinemaEventTable, count) == 0x04U, "SwarmCinemaEventTable count mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaEventTable, entries) == 0x08U, "SwarmCinemaEventTable entries mismatch");

/* Scene FX entry (0x18-byte stride) dispatched by cinema events. */
typedef struct SwarmCinemaFxEntry {
    u8 reserved_00[0x0E]; /* TODO: verify FX entry fields 0x00-0x0D */
    u16 flags_0e;         /* 0x0E: status flags updated on dispatch */
    u8 reserved_10[5];    /* TODO: verify FX entry fields 0x10-0x14 */
    u8 event_type_15;     /* 0x15: FX event type (1, 9, or 10 may chain a cinema) */
    u8 event_subtype_16;  /* 0x16: FX event subtype paired with event_type_15 */
    u8 bit_index_17;      /* 0x17: scene bitset index */
} SwarmCinemaFxEntry;

STATIC_ASSERT(sizeof(SwarmCinemaFxEntry) == 0x18U, "SwarmCinemaFxEntry size mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaFxEntry, flags_0e) == 0x0EU, "SwarmCinemaFxEntry flags_0e mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaFxEntry, event_type_15) == 0x15U, "SwarmCinemaFxEntry event_type_15 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaFxEntry, event_subtype_16) == 0x16U, "SwarmCinemaFxEntry event_subtype_16 mismatch");

/* Scene registry view exposing the primary and secondary FX entry arrays. */
typedef struct SwarmCinemaSceneRegistry {
    u8 reserved_00[0x12B0];                  /* TODO: verify scene registry fields 0x0000-0x12AF */
    SwarmCinemaFxEntry *primary_fx_entries;   /* 0x12B0: primary stride-0x18 FX array */
    SwarmCinemaFxEntry *secondary_fx_entries; /* 0x12B4: secondary stride-0x18 FX array */
} SwarmCinemaSceneRegistry;

/* Camera spline keyframe (0x24-byte stride) sampled by SwarmAi_Calc_0069. */
typedef struct SwarmCinemaKeyframe {
    Vec3f pos;               /* 0x00: keyframe world position */
    f32 spline_params_0c[4]; /* TODO: verify spline tangent/control floats 0x0C-0x1B */
    f32 time;                /* 0x1C: keyframe timestamp within the shot */
    u32 slot_20;             /* TODO: verify keyframe trailing word at 0x20 */
} SwarmCinemaKeyframe;

STATIC_ASSERT(sizeof(SwarmCinemaKeyframe) == 0x24U, "SwarmCinemaKeyframe size mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaKeyframe, time) == 0x1CU, "SwarmCinemaKeyframe time mismatch");

/* Camera spline track containing a keyframe count and inline keyframe array. */
typedef struct SwarmCinemaTrack {
    u32 header_word_00; /* TODO: verify track header word */
    s32 keyframe_count; /* 0x04: number of keyframes in keyframes[] */
    SwarmCinemaKeyframe keyframes[1];
} SwarmCinemaTrack;

STATIC_ASSERT(offsetof(SwarmCinemaTrack, keyframe_count) == 0x04U, "SwarmCinemaTrack keyframe_count mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaTrack, keyframes) == 0x08U, "SwarmCinemaTrack keyframes mismatch");

/* Cinema controller configuration block overlaid on gEngineConfig. */
typedef struct SwarmCinemaConfig {
    void *alloc_block;           /* 0x00: active cinema buffer handle */
    SwarmOffsetTable *track_table; /* 0x04: top-level cinema offset table */
    u32 reserved_08[5];          /* TODO: verify config fields 0x08-0x1B */
    f32 current_time;            /* 0x1C: current cinema playback timestamp */
    u32 reserved_20[5];          /* TODO: verify config fields 0x20-0x33 */
    f32 range_max;               /* 0x34: end timestamp forcing remaining events to flush */
    u32 active_mode;             /* 0x38: non-zero while a cinema sequence is active */
    u32 reserved_3c[5];          /* TODO: verify config fields 0x3C-0x4F */
    s32 events_enabled;          /* 0x50: non-zero when timed event dispatch is active */
    u32 reserved_54;             /* TODO: verify config field at 0x54 */
    s32 cinema_pending;          /* 0x58: flag set when a queued cinema transition is armed */
    u32 reserved_5c[22];         /* TODO: verify config fields 0x5C-0xB3 */
    s32 end_trigger_armed;       /* 0xB4: flag set by SwarmAi_Get_0085 to arm cinema end */
    u32 reserved_b8[14];         /* TODO: verify config fields 0xB8-0xEF */
    s32 pending_level;           /* 0xF0: queued level ID from selected cinema directory entry */
    s32 pending_cinema_index;    /* 0xF4: directory index of selected cinema entry */
    s32 pending_cinema_id;       /* 0xF8: cinema ID of selected cinema entry */
} SwarmCinemaConfig;

/* Byte-packed bitset accessed by SwarmAi_Get_0094 and SwarmAi_Get_0095. */
typedef struct SwarmCinemaBitset {
    u8 bytes[1];
} SwarmCinemaBitset;

/* 16-byte aligned temporary allocation block created by SwarmAi_Update_0096. */
typedef struct SwarmCinemaTempBlock {
    void *alloc_handle; /* 0x00: allocator handle stored for release at payload - 0x10 */
    u32 reserved_04[3]; /* 0x04-0x0F: alignment words before 16-byte aligned payload */
    u8 payload[1];      /* 0x10: user payload returned to caller */
} SwarmCinemaTempBlock;

/* Allocator handle returned by Boot_Update_0012 for SwarmAi_Update_0096. */
typedef struct SwarmCinemaTempHandle {
    SwarmCinemaTempBlock *block;
} SwarmCinemaTempHandle;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmCinemaSceneRegistry, primary_fx_entries) == 0x12B0U, "primary_fx_entries offset mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaSceneRegistry, secondary_fx_entries) == 0x12B4U, "secondary_fx_entries offset mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, track_table) == 0x04U, "SwarmCinemaConfig track_table mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, current_time) == 0x1CU, "SwarmCinemaConfig current_time mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, range_max) == 0x34U, "SwarmCinemaConfig range_max mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, active_mode) == 0x38U, "SwarmCinemaConfig active_mode mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, events_enabled) == 0x50U, "SwarmCinemaConfig events_enabled mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, cinema_pending) == 0x58U, "SwarmCinemaConfig cinema_pending mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, end_trigger_armed) == 0xB4U, "SwarmCinemaConfig end_trigger_armed mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, pending_level) == 0xF0U, "SwarmCinemaConfig pending_level mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, pending_cinema_index) == 0xF4U, "SwarmCinemaConfig pending_cinema_index mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, pending_cinema_id) == 0xF8U, "SwarmCinemaConfig pending_cinema_id mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaTempBlock, payload) == 0x10U, "SwarmCinemaTempBlock payload mismatch");
#endif

#endif /* AI_SWARM_AI_PART08_H */
