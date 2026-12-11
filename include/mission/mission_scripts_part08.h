#ifndef MISSION_MISSION_SCRIPTS_PART08_H
#define MISSION_MISSION_SCRIPTS_PART08_H

#include "common.h"

#define MISSION_PLAYER_PORT_COUNT       4U
#define MISSION_MP_MIN_CONTROLLERS      2
#define MISSION_MENU_ITEM_ENABLED_FLAG  0x01000000U
#define MISSION_MENU_FALLBACK_INDEX     2
#define MISSION_MENU_ITEM_INDEX_3       3
#define MISSION_MENU_ITEM_INDEX_6       6
#define MISSION_CTRL_POLL_RELOAD        20
#define MISSION_OS_MESG_BLOCK           1

/* Deferred zero-arg callback stored at kMissionTable_0615. */
typedef void (*MissionCallbackFn)(void);

typedef struct MissionCallbackSlot {
    MissionCallbackFn callback_00; /* 0x00: callback invoked by MissionScript_Get_0115 */
} MissionCallbackSlot;

/* Single 32-bit state word overlaid on mission/actor data slots. */
typedef struct MissionWordSlot {
    s32 value_00; /* 0x00: 32-bit state word */
} MissionWordSlot;

STATIC_ASSERT(sizeof(MissionWordSlot) == 0x04U,
              "MissionWordSlot size mismatch");

/* Per-port controller state entry (stride 0x218) overlaid at gActorState_0074. */
typedef struct MissionControllerSlot {
    s8 port_index_00;       /* 0x00: controller port index (0..3) */
    u8 reserved_01[0x217U]; /* TODO: identify controller slot fields 0x01-0x217 */
} MissionControllerSlot;

STATIC_ASSERT(sizeof(MissionControllerSlot) == 0x218U,
              "MissionControllerSlot size mismatch");

/* Player actor entity returned by SwarmEntitySlot_GetFirstEntity. */
typedef struct MissionPlayerActor {
    u8 reserved_00[0x658U];          /* TODO: identify player actor fields 0x000-0x657 */
    MissionControllerSlot *ctrl_658; /* 0x658: bound controller slot */
} MissionPlayerActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPlayerActor, ctrl_658) == 0x658U,
              "MissionPlayerActor ctrl_658 mismatch");
#endif

/* Menu layout/flags block referenced by MissionMenuContext::layout_0c. */
typedef struct MissionMenuLayout {
    u8 reserved_00[0x80U]; /* TODO: identify menu layout fields 0x00-0x7F */
    u32 item3_flags_80;    /* 0x80: item 3 flags (bit 24 enabled when >= 2 controllers) */
    u8 reserved_84[0x74U]; /* TODO: identify menu layout fields 0x84-0xF7 */
    u32 item6_flags_f8;    /* 0xF8: item 6 flags (bit 24 enabled when >= 2 controllers) */
} MissionMenuLayout;

STATIC_ASSERT(offsetof(MissionMenuLayout, item3_flags_80) == 0x80U,
              "MissionMenuLayout item3_flags_80 mismatch");
STATIC_ASSERT(offsetof(MissionMenuLayout, item6_flags_f8) == 0xF8U,
              "MissionMenuLayout item6_flags_f8 mismatch");

/* Active menu context passed to mission menu callbacks. */
typedef struct MissionMenuContext {
    s16 selected_index_00;          /* 0x00: active menu selection index */
    u8 reserved_02[0x0AU];          /* TODO: identify menu context fields 0x02-0x0B */
    MissionMenuLayout *layout_0c;   /* 0x0C: menu item layout and flags table */
    u8 reserved_10[0x0CU];          /* TODO: identify menu context fields 0x10-0x1B */
    MissionPlayerActor *player_1c;  /* 0x1C: active player actor */
    MissionControllerSlot *ctrl_20; /* 0x20: active controller slot */
} MissionMenuContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionMenuContext, layout_0c) == 0x0CU,
              "MissionMenuContext layout_0c mismatch");
STATIC_ASSERT(offsetof(MissionMenuContext, player_1c) == 0x1CU,
              "MissionMenuContext player_1c mismatch");
STATIC_ASSERT(offsetof(MissionMenuContext, ctrl_20) == 0x20U,
              "MissionMenuContext ctrl_20 mismatch");
#endif

/* Per-player session slot (stride 0x42) at gMissionState_0703 and gWorldState_0093 + 0x82. */
typedef struct MissionSessionPlayerSlot {
    u8 reserved_00[0x2AU]; /* TODO: identify session player slot fields 0x00-0x29 */
    u8 active_2a;          /* 0x2A: nonzero when player slot is active */
    u8 reserved_2b[0x17U]; /* TODO: identify session player slot fields 0x2B-0x41 */
} MissionSessionPlayerSlot;

STATIC_ASSERT(sizeof(MissionSessionPlayerSlot) == 0x42U,
              "MissionSessionPlayerSlot size mismatch");
STATIC_ASSERT(offsetof(MissionSessionPlayerSlot, active_2a) == 0x2AU,
              "MissionSessionPlayerSlot active_2a mismatch");

/* Session configuration block overlaid at gWorldState_0093. */
typedef struct MissionWorldSessionState {
    u8 reserved_00[0x19U];                                           /* TODO: identify session header fields 0x00-0x18 */
    u8 multiplayer_mode_19;                                          /* 0x19: 0=single-player, 1=multiplayer */
    u8 player_count_1a;                                              /* 0x1A: configured player count (1 or 4) */
    u8 reserved_1b[0x25U];                                           /* TODO: identify session fields 0x1B-0x3F */
    MissionSessionPlayerSlot primary_slot_40;                        /* 0x40: single-player slot (aliases gMissionState_0703) */
    MissionSessionPlayerSlot mp_slots_82[MISSION_PLAYER_PORT_COUNT]; /* 0x82: four multiplayer player slots */
} MissionWorldSessionState;

STATIC_ASSERT(offsetof(MissionWorldSessionState, multiplayer_mode_19) == 0x19U,
              "MissionWorldSessionState multiplayer_mode_19 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, player_count_1a) == 0x1AU,
              "MissionWorldSessionState player_count_1a mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, primary_slot_40) == 0x40U,
              "MissionWorldSessionState primary_slot_40 mismatch");
STATIC_ASSERT(offsetof(MissionWorldSessionState, mp_slots_82) == 0x82U,
              "MissionWorldSessionState mp_slots_82 mismatch");

/* Render/entity container overlaid at gRenderState_0108 with embedded menu stack at 0x5CC. */
typedef struct MissionRenderStateBlock {
    u8 reserved_00[0x5CCU]; /* TODO: identify render/entity slot block 0x000-0x5CB */
    u32 menu_stack_5cc;     /* 0x5CC: menu stack handle passed to MissionScript_Update_0002 / 0025 */
} MissionRenderStateBlock;

STATIC_ASSERT(offsetof(MissionRenderStateBlock, menu_stack_5cc) == 0x5CCU,
              "MissionRenderStateBlock menu_stack_5cc mismatch");

#endif /* MISSION_MISSION_SCRIPTS_PART08_H */
