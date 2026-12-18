#ifndef MISSION_MISSION_MAP_CURSOR_LAUNCH_H
#define MISSION_MISSION_MAP_CURSOR_LAUNCH_H

#include "common.h"

#define MISSION_MAP_COORD_COUNT       21U
#define MISSION_MAP_CURSOR_SCALE      0.125f
#define MISSION_MAP_CURSOR_MIN_STEP   1.0f
#define MISSION_MAP_FLAG_SLOT_COUNT   4
#define MISSION_GROUP_SLOT_STRIDE     5
#define MISSION_CONTROLLER_PORT_COUNT 4
#define MISSION_JOIN_INPUT_MASK       0x1000U

#define MISSION_STAGE_FLAG_BIT_0      1
#define MISSION_INDEX_LOAD_A          2
#define MISSION_INDEX_LOAD_B          0x0E
#define MISSION_INDEX_ENTITY_MODE     0x0D
#define MISSION_ENTITY_MODE_VALUE     2
#define MISSION_COOP_SPAWN_STATE      3

/* Single 32-bit signed word slot overlaid on global byte buffers. */
typedef struct MissionMapWordSlot {
    s32 value; /* 0x00: 32-bit signed integer value */
} MissionMapWordSlot;

STATIC_ASSERT(sizeof(MissionMapWordSlot) == 0x04U,
              "MissionMapWordSlot size mismatch");

/* Screen-space map cursor target coordinate pair (x, y). */
typedef struct MissionMapCoord {
    u16 x; /* 0x00: target horizontal coordinate */
    u16 y; /* 0x02: target vertical coordinate */
} MissionMapCoord;

STATIC_ASSERT(sizeof(MissionMapCoord) == 0x04U,
              "MissionMapCoord size mismatch");

/* Localized text entry referenced by menu label fields. */
typedef struct MissionTextLabel {
    const u8 *text; /* 0x00: NUL-terminated text bytes */
} MissionTextLabel;

/* Dynamic 0x30-byte mission map/objectives screen state. */
typedef struct MissionMapState {
    void *alloc_handle_00; /* 0x00: cache allocation handle released on teardown */
    s32 slot_index_04;     /* 0x04: active objective/mission slot index (0..4) */
    s32 top_line_08;       /* 0x08: current top visible line index */
    s32 text_percent_0c;   /* 0x0C: text render percentage */
    f32 scroll_y_10;       /* 0x10: fractional vertical scroll offset */
    s32 secondary_id_14;   /* 0x14: secondary mission/level identifier */
    s32 primary_id_18;     /* 0x18: primary mission/level identifier */
    s32 mission_index_1c;  /* 0x1C: index returned by ActorFx_Dispatch_0109 */
    u32 pad_20;           /* 0x20: unreferenced padding */
    u32 pad_24;           /* 0x24: unreferenced padding */
    u32 pad_28;           /* 0x28: unreferenced padding */
    void *desc_2c;         /* 0x2C: static mission screen descriptor */
} MissionMapState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMapState) == 0x30U,
              "MissionMapState size mismatch");
STATIC_ASSERT(offsetof(MissionMapState, slot_index_04) == 0x04U,
              "MissionMapState slot_index_04 mismatch");
STATIC_ASSERT(offsetof(MissionMapState, secondary_id_14) == 0x14U,
              "MissionMapState secondary_id_14 mismatch");
STATIC_ASSERT(offsetof(MissionMapState, primary_id_18) == 0x18U,
              "MissionMapState primary_id_18 mismatch");
STATIC_ASSERT(offsetof(MissionMapState, mission_index_1c) == 0x1CU,
              "MissionMapState mission_index_1c mismatch");
#endif

/* 0x28-byte menu widget/item entry used by map cursor and label callbacks. */
typedef struct MissionMapWidget {
    u32 pad_00;        /* 0x00: unreferenced padding */
    u32 pad_04;        /* 0x04: unreferenced padding */
    u32 flags_08;       /* 0x08: widget state flags */
    s16 pos_x_0c;       /* 0x0C: horizontal screen position in pixels */
    s16 pos_y_0e;       /* 0x0E: vertical screen position in pixels */
    u32 pad_10;        /* 0x10: unreferenced padding */
    void *label_ptr_14; /* 0x14: pointer to localized text entry */
    u32 pad_18[4]; /* 0x18: unreferenced padding */
} MissionMapWidget;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMapWidget) == 0x28U,
              "MissionMapWidget size mismatch");
STATIC_ASSERT(offsetof(MissionMapWidget, pos_x_0c) == 0x0CU,
              "MissionMapWidget pos_x_0c mismatch");
STATIC_ASSERT(offsetof(MissionMapWidget, pos_y_0e) == 0x0EU,
              "MissionMapWidget pos_y_0e mismatch");
STATIC_ASSERT(offsetof(MissionMapWidget, label_ptr_14) == 0x14U,
              "MissionMapWidget label_ptr_14 mismatch");
#endif

/* Active mission map/objectives menu screen context. */
typedef struct MissionMapScreen {
    u32 pad_00[7];        /* 0x00: unreferenced padding */
    void *player_ctx_1c;       /* 0x1C: active player context pointer */
    void *ctrl_ctx_20;         /* 0x20: active controller context pointer */
    MissionMapState *state_24; /* 0x24: attached 0x30-byte mission state */
} MissionMapScreen;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMapScreen, player_ctx_1c) == 0x1CU,
              "MissionMapScreen player_ctx_1c mismatch");
STATIC_ASSERT(offsetof(MissionMapScreen, ctrl_ctx_20) == 0x20U,
              "MissionMapScreen ctrl_ctx_20 mismatch");
STATIC_ASSERT(offsetof(MissionMapScreen, state_24) == 0x24U,
              "MissionMapScreen state_24 mismatch");
#endif

/* Extended view of gEngineConfig exposing the level identifier at offset 0xBC. */
typedef struct MissionEngineConfigView {
    u32 pad_00[47];   /* 0x00: unreferenced padding */
    s32 active_level_id_bc; /* 0xBC: active or pending level identifier */
} MissionEngineConfigView;

STATIC_ASSERT(offsetof(MissionEngineConfigView, active_level_id_bc) == 0xBCU,
              "MissionEngineConfigView active_level_id_bc mismatch");

/* Per-player configuration record pointed to by MissionMapPlayer::profile_570. */
typedef struct MissionPlayerProfile {
    u8 pad_00[0x32U]; /* 0x00: unreferenced padding */
    s8 variant_32;         /* 0x32: character/armor variant identifier */
} MissionPlayerProfile;

STATIC_ASSERT(offsetof(MissionPlayerProfile, variant_32) == 0x32U,
              "MissionPlayerProfile variant_32 mismatch");

/* Active player actor instance fields accessed by mission launch and co-op join. */
typedef struct MissionMapPlayer {
    u8 pad_000[0x568U];         /* 0x000: unreferenced padding */
    s32 spawn_state_568;             /* 0x568: active/spawn state (set to 3 on co-op join) */
    s32 port_index_56c;              /* 0x56C: assigned controller port index */
    MissionPlayerProfile *profile_570; /* 0x570: player configuration profile */
    u8 pad_574[0x10U];          /* 0x574: unreferenced padding */
    s16 stage_kills_584;             /* 0x584: per-stage kill counter cleared on level transition */
    u8 pad_586[0x14U];          /* 0x586: unreferenced padding */
    s16 mission_mode_59a;            /* 0x59A: entity mode halfword set to MISSION_ENTITY_MODE_VALUE (2) for mission index 0x0D */
    u8 pad_59c[0x258U];         /* 0x59C: unreferenced padding */
    s32 active_flag_7f4;             /* 0x7F4: set to 1 when player 2 joins co-op */
    u8 pad_7f8[0x518U];         /* 0x7F8: unreferenced padding */
    struct MissionMapPlayer *next_d10; /* 0xD10: intrusive next player pointer */
} MissionMapPlayer;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMapPlayer, spawn_state_568) == 0x568U,
              "MissionMapPlayer spawn_state_568 mismatch");
STATIC_ASSERT(offsetof(MissionMapPlayer, port_index_56c) == 0x56CU,
              "MissionMapPlayer port_index_56c mismatch");
STATIC_ASSERT(offsetof(MissionMapPlayer, profile_570) == 0x570U,
              "MissionMapPlayer profile_570 mismatch");
STATIC_ASSERT(offsetof(MissionMapPlayer, stage_kills_584) == 0x584U,
              "MissionMapPlayer stage_kills_584 mismatch");
STATIC_ASSERT(offsetof(MissionMapPlayer, mission_mode_59a) == 0x59AU,
              "MissionMapPlayer mission_mode_59a mismatch");
STATIC_ASSERT(offsetof(MissionMapPlayer, active_flag_7f4) == 0x7F4U,
              "MissionMapPlayer active_flag_7f4 mismatch");
STATIC_ASSERT(offsetof(MissionMapPlayer, next_d10) == 0xD10U,
              "MissionMapPlayer next_d10 mismatch");
#endif

/* Head pointer slot overlaid on gAnimState_0048 for active player list traversal. */
typedef struct MissionMapPlayerListHead {
    MissionMapPlayer *first_player_00; /* 0x00: first active player actor */
} MissionMapPlayerListHead;

/* Stride-0x218 controller port state block in gActorState_0074. */
typedef struct MissionControllerPort {
    u8 pad_00[0xB0U];  /* 0x00: unreferenced padding */
    u32 buttons_b0;         /* 0xB0: input button mask tested against 0x1000 */
    u8 pad_b4[0x164U]; /* 0xB4: unreferenced padding */
} MissionControllerPort;

STATIC_ASSERT(sizeof(MissionControllerPort) == 0x218U,
              "MissionControllerPort size mismatch");
STATIC_ASSERT(offsetof(MissionControllerPort, buttons_b0) == 0xB0U,
              "MissionControllerPort buttons_b0 mismatch");

#endif /* MISSION_MISSION_MAP_CURSOR_LAUNCH_H */
