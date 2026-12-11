#ifndef AI_SWARM_AI_PART07_H
#define AI_SWARM_AI_PART07_H

#include "common.h"
#include "types/swarm_structs.h"

/* N64 RDP display list opcodes and mode words used by cinema letterbox passes. */
#define SWARM_CINEMA_RDP_PIPESYNC            0xE7000000U
#define SWARM_CINEMA_RDP_SETOTHERMODE_CYC    0xE3000A01U
#define SWARM_CINEMA_RDP_CYC_1CYCLE          0x00000000U
#define SWARM_CINEMA_RDP_CYC_FILL            0x00300000U
#define SWARM_CINEMA_RDP_SETCOMBINE_HI       0xFCFFFFFFU
#define SWARM_CINEMA_RDP_COMBINE_PRIM_LO     0xFFFDF6FBU
#define SWARM_CINEMA_RDP_COMBINE_FILL_LO     0xFFFE793CU
#define SWARM_CINEMA_RDP_SETOTHERMODE_RM     0xE200001CU
#define SWARM_CINEMA_RDP_RM_XLU_SURF         0x00504240U
#define SWARM_CINEMA_RDP_SETPRIMCOLOR        0xFA000000U
#define SWARM_CINEMA_RDP_SETPRIMCOLOR_OPAQUE 0xFA00FFFFU
#define SWARM_CINEMA_RDP_PRIM_BLACK_ALPHA    0x000000FFU
#define SWARM_CINEMA_RDP_SETFILLCOLOR        0xF7000000U
#define SWARM_CINEMA_RDP_FILL_BLACK_RGBA5551 0x00010001U
#define SWARM_CINEMA_RDP_FILLRECT            0xF6000000U
#define SWARM_CINEMA_RDP_COORD_MASK          0x3FFU

/* Render-state setup tokens passed to Boot_Get_0063 / Boot_Get_0062. */
#define SWARM_CINEMA_RENDER_STATE_13         0x13
#define SWARM_CINEMA_RENDER_STATE_19         0x19

/* Cinema directory allocation flags and flag bitmasks. */
#define SWARM_CINEMA_ALLOC_FLAGS             0x13
#define SWARM_CINEMA_DIR_LEVEL_OVERRIDE_MASK 0x00000003U
#define SWARM_CINEMA_INDEX_NONE              (-1)

/* Letterbox slide-in/out ramp duration (seconds) and color channel scale. */
#define SWARM_CINEMA_BAR_FADE_DURATION_F     0.30000001192092896f
#define SWARM_CINEMA_COLOR_BYTE_MAX_F        255.0f

/* Signed 32-bit scalar slot for reading word globals declared as byte arrays. */
typedef struct SwarmCinemaIntSlot {
    s32 value;
} SwarmCinemaIntSlot;

STATIC_ASSERT(sizeof(SwarmCinemaIntSlot) == 0x04U, "SwarmCinemaIntSlot size mismatch");

/* Opaque byte handle wrapper for typed integer-to-pointer conversions. */
typedef struct SwarmCinemaOpaqueHandle {
    u8 byte;
} SwarmCinemaOpaqueHandle;

/* N64 RDP 64-bit display list command entry. */
typedef struct SwarmCinemaRdpCommand {
    u32 w0;
    u32 w1;
} SwarmCinemaRdpCommand;

STATIC_ASSERT(sizeof(SwarmCinemaRdpCommand) == 0x08U, "SwarmCinemaRdpCommand size mismatch");

/* Packed RGBA8888 color passed to CoreCmd_Update_0109 for screen fade overlay. */
typedef struct SwarmCinemaRgba {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} SwarmCinemaRgba;

STATIC_ASSERT(sizeof(SwarmCinemaRgba) == 0x04U, "SwarmCinemaRgba size mismatch");

/* Camera view subset exposing screen-space viewport dimensions for fade overlay. */
typedef struct SwarmCinemaViewport {
    u8 reserved_00[0x28CU]; /* TODO: verify camera fields 0x000-0x28B */
    f32 viewport_w;         /* 0x28C: viewport width in pixels */
    f32 viewport_h;         /* 0x290: viewport height in pixels */
    f32 viewport_x;         /* 0x294: viewport left X coordinate */
    f32 viewport_y;         /* 0x298: viewport top Y coordinate */
} SwarmCinemaViewport;

STATIC_ASSERT(offsetof(SwarmCinemaViewport, viewport_w) == 0x28CU, "SwarmCinemaViewport viewport_w mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaViewport, viewport_h) == 0x290U, "SwarmCinemaViewport viewport_h mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaViewport, viewport_x) == 0x294U, "SwarmCinemaViewport viewport_x mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaViewport, viewport_y) == 0x298U, "SwarmCinemaViewport viewport_y mismatch");

/* FX/trigger descriptor passed to SwarmAi_Update_0079 to match a cinema entry. */
typedef struct SwarmCinemaTriggerDesc {
    u32 slot_00;       /* TODO: verify trigger descriptor header word at 0x00 */
    u16 trigger_id_04; /* 0x04: matched against SwarmCinemaDirEntry::trigger_id_04 */
    u16 slot_06;       /* TODO: verify trigger descriptor halfword at 0x06 */
    u16 slot_08;       /* TODO: verify trigger descriptor halfword at 0x08 */
    u16 level_id_0a;   /* 0x0A: matched against SwarmCinemaDirEntry::level_id */
} SwarmCinemaTriggerDesc;

STATIC_ASSERT(offsetof(SwarmCinemaTriggerDesc, trigger_id_04) == 0x04U, "SwarmCinemaTriggerDesc trigger_id_04 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaTriggerDesc, level_id_0a) == 0x0AU, "SwarmCinemaTriggerDesc level_id_0a mismatch");

/* Cinema directory entry (0x4C-byte stride) stored in ROM and copied into config at 0x68. */
typedef struct SwarmCinemaDirEntry {
    s32 level_id;         /* 0x00: destination level ID */
    s32 trigger_id_04;    /* 0x04: trigger key matched by SwarmAi_Update_0079 */
    s32 cinema_id;        /* 0x08: cinema ID matched by SwarmAi_Update_0080 */
    u32 flags_0c;         /* 0x0C: mode flags (bits 0..1 select gActorState_0076 level) */
    u32 reserved_10[2];   /* TODO: verify cinema directory words 0x10-0x17 */
    char name[0x24];      /* 0x18: null-terminated cinema name */
    f32 aspect_ratio;     /* 0x3C: letterbox aspect ratio (config offset 0xA4) */
    u32 reserved_40[3];   /* TODO: verify cinema directory trailing words 0x40-0x4B */
} SwarmCinemaDirEntry;

STATIC_ASSERT(sizeof(SwarmCinemaDirEntry) == 0x4CU, "SwarmCinemaDirEntry size mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaDirEntry, trigger_id_04) == 0x04U, "SwarmCinemaDirEntry trigger_id_04 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaDirEntry, cinema_id) == 0x08U, "SwarmCinemaDirEntry cinema_id mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaDirEntry, flags_0c) == 0x0CU, "SwarmCinemaDirEntry flags_0c mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaDirEntry, aspect_ratio) == 0x3CU, "SwarmCinemaDirEntry aspect_ratio mismatch");

/* Loaded cinema directory buffer containing an 8-byte header followed by entries. */
typedef struct SwarmCinemaDirectory {
    u32 header_words[2];            /* TODO: verify directory header words */
    SwarmCinemaDirEntry entries[1]; /* 0x08: directory entry array */
} SwarmCinemaDirectory;

STATIC_ASSERT(offsetof(SwarmCinemaDirectory, entries) == 0x08U, "SwarmCinemaDirectory entries mismatch");

/* Cache handle returned by Boot_Update_0003 for the cinema directory block. */
typedef struct SwarmCinemaDirHandle {
    SwarmCinemaDirectory *directory; /* 0x00: directory payload pointer */
} SwarmCinemaDirHandle;

/* Cinema playback controller state overlaid on gEngineConfig. */
typedef struct SwarmCinemaConfig {
    void *alloc_block;                        /* 0x00: active cinema buffer handle */
    SwarmOffsetTable *track_table;            /* 0x04: top-level cinema offset table */
    u32 reserved_08[4];                       /* TODO: verify config words 0x08-0x17 */
    SwarmCinemaOpaqueHandle *anchor_actor_18; /* 0x18: optional anchor actor for relative cinema */
    f32 current_time;                         /* 0x1C: current cinema playback timestamp */
    u32 reserved_20[4];                       /* TODO: verify config words 0x20-0x2F */
    f32 range_min;                            /* 0x30: minimum active camera playback time */
    f32 range_max;                            /* 0x34: maximum active camera playback time */
    u32 active_mode;                          /* 0x38: non-zero while a cinema sequence is active */
    u32 reserved_3c[7];                       /* TODO: verify config words 0x3C-0x57 */
    s32 cinema_pending;                       /* 0x58: non-zero when a cinema transition is queued */
    u32 slot_5c;                              /* TODO: verify config word at 0x5C */
    s32 fade_override_active;                 /* 0x60: non-zero scales fade RGB and boosts alpha */
    f32 fade_override_scale;                  /* 0x64: fade override multiplier (clamped >= 0.0f) */
    SwarmCinemaDirEntry active_entry;         /* 0x68: active cinema directory entry (0x4C bytes) */
    u32 reserved_b4[15];                      /* TODO: verify config words 0xB4-0xEF */
    s32 pending_level;                        /* 0xF0: queued level ID for pending cinema */
    s32 pending_cinema_index;                 /* 0xF4: directory index of pending cinema */
    s32 pending_cinema_id;                    /* 0xF8: cinema ID of pending cinema */
} SwarmCinemaConfig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(SwarmCinemaConfig, anchor_actor_18) == 0x18U, "SwarmCinemaConfig anchor_actor_18 mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, current_time) == 0x1CU, "SwarmCinemaConfig current_time mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, range_min) == 0x30U, "SwarmCinemaConfig range_min mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, range_max) == 0x34U, "SwarmCinemaConfig range_max mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, active_mode) == 0x38U, "SwarmCinemaConfig active_mode mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, cinema_pending) == 0x58U, "SwarmCinemaConfig cinema_pending mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, fade_override_active) == 0x60U, "SwarmCinemaConfig fade_override_active mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, fade_override_scale) == 0x64U, "SwarmCinemaConfig fade_override_scale mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, active_entry) == 0x68U, "SwarmCinemaConfig active_entry mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, pending_level) == 0xF0U, "SwarmCinemaConfig pending_level mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, pending_cinema_index) == 0xF4U, "SwarmCinemaConfig pending_cinema_index mismatch");
STATIC_ASSERT(offsetof(SwarmCinemaConfig, pending_cinema_id) == 0xF8U, "SwarmCinemaConfig pending_cinema_id mismatch");
#endif

#endif /* AI_SWARM_AI_PART07_H */
