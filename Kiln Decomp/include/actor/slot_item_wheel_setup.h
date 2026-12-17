#ifndef ACTOR_SLOT_ITEM_WHEEL_SETUP_H
#define ACTOR_SLOT_ITEM_WHEEL_SETUP_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_SLOT_WHEEL_ITEM_COUNT      17
#define ACTOR_SLOT_WHEEL_VISIBLE_MAX     8
#define ACTOR_SLOT_TEAM_COUNT            4
#define ACTOR_SLOT_TARGET_INDEX_LIMIT    4U

#define ACTOR_SLOT_STATE_10              0x10
#define ACTOR_SLOT_STATE_11              0x11
#define ACTOR_SLOT_STATE_12              0x12

#define ACTOR_SLOT_FREEZE_ACTIVE         1U
#define ACTOR_SLOT_DESC_FILTER_PLAYER    0x0B
#define ACTOR_SLOT_DESC_FILTER_ANY       (-1)

#define ACTOR_SLOT_INV_15                0.06666667014360428f
#define ACTOR_SLOT_WHEEL_ANGLE_STEP      0.369599172297646
#define ACTOR_SLOT_WHEEL_BASE_SCALE      0.25f
#define ACTOR_SLOT_WHEEL_SELECTED_MULT   1.3
#define ACTOR_SLOT_WHEEL_BLEND_RATE      0.1
#define ACTOR_SLOT_WHEEL_OFFSET_Y_BASE   (-0.6000000238418579f)
#define ACTOR_SLOT_WHEEL_OFFSET_Y_SCALE  0.4000000059604645f
#define ACTOR_SLOT_DRAW_SCALE_ONE        1.0f

#define ACTOR_SLOT_AI_CLEAR_PARAM        0xFFU
#define ACTOR_SLOT_RDP_OTHERMODE_H_CMD   0xE3001201U
#define ACTOR_SLOT_RDP_OTHERMODE_H_ARG   0x00002000U

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct ActorSlotFrameTiming {
    u32 pad_00;    /* 0x00: unreferenced padding */
    f32 frame_step; /* 0x04: per-frame delta time */
} ActorSlotFrameTiming;

STATIC_ASSERT(offsetof(ActorSlotFrameTiming, frame_step) == 0x04U,
              "ActorSlotFrameTiming frame_step mismatch");

/* World gate word overlaid at gWorldState_0098. */
typedef struct ActorSlotWorldGate {
    s32 disabled; /* 0x00: non-zero blocks world timer/completion updates */
} ActorSlotWorldGate;

/* World session/completion state overlaid at gWorldState_0099. */
typedef struct ActorSlotWorldState {
    u8 pad_00[0x14U]; /* 0x00: unreferenced padding */
    f32 timer_14;          /* 0x14: countdown timer decremented while entities remain */
    s32 score_limit_18;        /* 0x18: target team score threshold (> 0) */
    s32 completion_gate_1c;    /* 0x1C: active tracking gate flag (0 = active) */
    s32 completion_latched_20; /* 0x20: completion latched flag */
    u32 pad_24;       /* 0x24: unreferenced padding */
    s32 activated_28;          /* 0x28: activated flag */
    u32 pad_2c[6];    /* 0x2C: unreferenced padding */
    s32 completion_blocked_44; /* 0x44: non-zero blocks completion check in ActorSlot_Update_0093 */
} ActorSlotWorldState;

STATIC_ASSERT(offsetof(ActorSlotWorldState, timer_14) == 0x14U,
              "ActorSlotWorldState timer_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, score_limit_18) == 0x18U,
              "ActorSlotWorldState score_limit_18 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, completion_gate_1c) == 0x1CU,
              "ActorSlotWorldState completion_gate_1c mismatch");
STATIC_ASSERT(offsetof(ActorSlotWorldState, completion_blocked_44) == 0x44U,
              "ActorSlotWorldState completion_blocked_44 mismatch");

/* Opaque view target passed to ActorSlot_Update_0019. */
typedef struct ActorSlotView {
    u32 pad_00; /* 0x00: unreferenced padding */
} ActorSlotView;

/* 8-byte RDP command emitted onto the gBootState_0044 display list stream. */
typedef struct ActorSlotRdpCommand {
    u32 word0;
    u32 word1;
} ActorSlotRdpCommand;

STATIC_ASSERT(sizeof(ActorSlotRdpCommand) == 0x08U, "ActorSlotRdpCommand size mismatch");

/* Actor model/health descriptor resolved from gSceneRegistry offset table 0x64. */
typedef struct ActorSlotDesc {
    u8 pad_00[0x18U]; /* 0x00: unreferenced padding */
    s32 base_health_18;    /* 0x18: base health value shifted left by 8 */
    u32 pad_1c[7];    /* 0x1C: unreferenced padding */
    Vec3f scale_38;        /* 0x38: default actor scale vector */
} ActorSlotDesc;

STATIC_ASSERT(offsetof(ActorSlotDesc, base_health_18) == 0x18U,
              "ActorSlotDesc base_health_18 mismatch");
STATIC_ASSERT(offsetof(ActorSlotDesc, scale_38) == 0x38U,
              "ActorSlotDesc scale_38 mismatch");

/* Item/weapon table entry stored in kRenderTable_0017. */
typedef struct ActorSlotItemDesc {
    u32 pad_00; /* 0x00: unreferenced padding */
    u16 model_id_04; /* 0x04: secondary render-set model ID */
    u16 icon_id_06;  /* 0x06: HUD/wheel icon ID passed to ActorState_Update_0020 */
} ActorSlotItemDesc;

STATIC_ASSERT(offsetof(ActorSlotItemDesc, icon_id_06) == 0x06U,
              "ActorSlotItemDesc icon_id_06 mismatch");

/* Static descriptor attached at ActorSlotEntity::desc_570. */
typedef struct ActorSlotEntityDesc {
    u8 pad_00[0x12U];                  /* 0x00: unreferenced padding */
    u16 team_scores_12[ACTOR_SLOT_TEAM_COUNT]; /* 0x12: per-slot team score counters */
    u8 pad_1a[0x26U];                  /* 0x1A: unreferenced padding */
    u8 roulette_selected_40;                /* 0x40: roulette selection flag cleared in ActorSlot_Update_0097 */
    u8 selection_blocked_41;                /* 0x41: non-zero excludes entity from roulette selection */
} ActorSlotEntityDesc;

STATIC_ASSERT(offsetof(ActorSlotEntityDesc, team_scores_12) == 0x12U,
              "ActorSlotEntityDesc team_scores_12 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntityDesc, roulette_selected_40) == 0x40U,
              "ActorSlotEntityDesc roulette_selected_40 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntityDesc, selection_blocked_41) == 0x41U,
              "ActorSlotEntityDesc selection_blocked_41 mismatch");

/* Camera/controller context referenced by ActorSlotEntity::camera. */
typedef struct ActorSlotCamera {
    u8 pad_00[0x554U]; /* 0x00: unreferenced padding */
    u32 target_554;         /* 0x554: embedded target state passed to MissionScript_Get_0031 */
    u32 pad_558[3];    /* 0x558: unreferenced padding */
    u32 active_block_564;   /* 0x564: non-zero blocks entity selection */
} ActorSlotCamera;

STATIC_ASSERT(offsetof(ActorSlotCamera, target_554) == 0x554U,
              "ActorSlotCamera target_554 mismatch");
STATIC_ASSERT(offsetof(ActorSlotCamera, active_block_564) == 0x564U,
              "ActorSlotCamera active_block_564 mismatch");

/* Intrusive actor entity node (stride 0xD18 bytes) stored in ActorSlotContainer. */
typedef struct ActorSlotEntity {
    u32 pad_00[5];               /* 0x00: unreferenced padding */
    const ActorSlotDesc *desc_14;     /* 0x014: resolved actor descriptor */
    u8 pad_18[0x28U];            /* 0x18: unreferenced padding */
    Vec3f scale_40;                   /* 0x040: actor scale copied from desc_14->scale_38 */
    u8 pad_4c[0x108U];           /* 0x4C: unreferenced padding */
    s32 health_154;                   /* 0x154: mirrored fixed-point health */
    u8 pad_158[0x09U];           /* 0x158: unreferenced padding */
    s8 hit_state_161;                 /* 0x161: reset byte initialized to -1 in ActorSlot_Update_0097 */
    u8 pad_162[0x406U];          /* 0x162: unreferenced padding */
    s32 state_mode_568;               /* 0x568: non-zero active state mode checked in ActorSlot_Update_0099 */
    u32 pad_56c;                 /* 0x56C: unreferenced padding */
    ActorSlotEntityDesc *desc_570;    /* 0x570: static entity descriptor */
    ActorSlotCamera *camera;          /* 0x574: associated camera controller */
    s32 variant_id_578;               /* 0x578: descriptor lookup variant ID */
    s32 health_57c;                   /* 0x57C: primary fixed-point health */
    u8 pad_580[0x90U];           /* 0x580: unreferenced padding */
    s16 state_id_610;                 /* 0x610: current actor state ID */
    u8 pad_612[0x26U];           /* 0x612: unreferenced padding */
    f32 action_timer_638;             /* 0x638: countdown timer decremented by frame_step */
    u8 pad_63c[0x6D4U];          /* 0x63C: unreferenced padding */
    struct ActorSlotEntity *next;     /* 0xD10: intrusive singly-linked next entity */
} ActorSlotEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotEntity, desc_14) == 0x014U, "ActorSlotEntity desc_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, scale_40) == 0x040U, "ActorSlotEntity scale_40 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, health_154) == 0x154U,
              "ActorSlotEntity health_154 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, hit_state_161) == 0x161U, "ActorSlotEntity hit_state_161 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, state_mode_568) == 0x568U, "ActorSlotEntity state_mode_568 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, desc_570) == 0x570U, "ActorSlotEntity desc_570 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, camera) == 0x574U, "ActorSlotEntity camera mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, variant_id_578) == 0x578U,
              "ActorSlotEntity variant_id_578 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, health_57c) == 0x57CU,
              "ActorSlotEntity health_57c mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, state_id_610) == 0x610U,
              "ActorSlotEntity state_id_610 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, action_timer_638) == 0x638U, "ActorSlotEntity action_timer_638 mismatch");
STATIC_ASSERT(offsetof(ActorSlotEntity, next) == 0xD10U, "ActorSlotEntity next mismatch");
#endif

/* Entity slot container header overlaid on SwarmEntitySlot. */
typedef struct ActorSlotContainer {
    u32 pad_00[8];            /* 0x00: unreferenced padding */
    ActorSlotEntity *first_entity; /* 0x20: head of active entity linked list */
} ActorSlotContainer;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotContainer, first_entity) == 0x20U,
              "ActorSlotContainer first_entity mismatch");
#endif

/* Single slot entry inside ActorSlotWheel (0x18 bytes). */
typedef struct ActorSlotWheelEntry {
    s32 slot_index;              /* 0x00: item/weapon slot ID (-1 when empty) */
    ActorSlotItemDesc *item_desc;/* 0x04: descriptor pointer from kRenderTable_0017 */
    s32 available;               /* 0x08: non-zero if slot is selectable */
    f32 angle_0c;                /* 0x0C: radial slot angle passed as float bits to Math_Update_0047 */
    s32 highlight_decay_10;      /* 0x10: entry highlight state cleared in ActorSlot_Calc_0100 */
    f32 scale_14;                /* 0x14: smoothed icon scale */
} ActorSlotWheelEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorSlotWheelEntry) == 0x18U, "ActorSlotWheelEntry size mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheelEntry, angle_0c) == 0x0CU,
              "ActorSlotWheelEntry angle_0c mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheelEntry, highlight_decay_10) == 0x10U,
              "ActorSlotWheelEntry highlight_decay_10 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheelEntry, scale_14) == 0x14U,
              "ActorSlotWheelEntry scale_14 mismatch");
#endif

/* Slot selector wheel state initialized by ActorSlot_Calc_0100 and drawn by ActorSlot_Update_0102. */
typedef struct ActorSlotWheel {
    u32 active;                                            /* 0x00: non-zero while wheel is active */
    f32 timer;                                             /* 0x04: countdown timer */
    f32 open_fade_08;                                      /* 0x08: open/fade progress [0..1] for vertical offset */
    f32 selected_value_0c;                                 /* 0x0C: selected wheel value cleared in ActorSlot_Calc_0100 */
    u32 pad_10;                                       /* 0x10: unreferenced padding */
    s32 pulse_phase_14;                                    /* 0x14: pulse phase cleared in ActorSlot_Calc_0100 */
    s32 entry_count;                                       /* 0x18: populated entry count */
    ActorSlotWheelEntry entries[ACTOR_SLOT_WHEEL_ITEM_COUNT]; /* 0x1C: 17 wheel entries */
    s32 selected_entry;                                    /* 0x1B4: selected entry index (-1 if unset) */
    s32 state_ext_1b8;                                     /* 0x1B8: wheel state word cleared in ActorSlot_Calc_0100 */
    u32 pad_1bc;                                      /* 0x1BC: unreferenced padding */
    s32 state_ext_1c0;                                     /* 0x1C0: wheel state word cleared in ActorSlot_Calc_0100 */
    s32 state_ext_1c4;                                     /* 0x1C4: wheel state word cleared in ActorSlot_Calc_0100 */
    s32 reset_index_1c8;                                   /* 0x1C8: wheel index reset to -1 in ActorSlot_Calc_0100 */
} ActorSlotWheel;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorSlotWheel, pulse_phase_14) == 0x14U, "ActorSlotWheel pulse_phase_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheel, entry_count) == 0x18U,
              "ActorSlotWheel entry_count mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheel, entries) == 0x1CU, "ActorSlotWheel entries mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheel, selected_entry) == 0x1B4U,
              "ActorSlotWheel selected_entry mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheel, state_ext_1b8) == 0x1B8U, "ActorSlotWheel state_ext_1b8 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheel, state_ext_1c0) == 0x1C0U, "ActorSlotWheel state_ext_1c0 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheel, state_ext_1c4) == 0x1C4U, "ActorSlotWheel state_ext_1c4 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheel, reset_index_1c8) == 0x1C8U, "ActorSlotWheel reset_index_1c8 mismatch");
#endif

/* Stack-allocated draw element (0x1C bytes) passed to ActorState_Update_0020. */
typedef struct ActorSlotWheelDrawEntry {
    s32 slot_index; /* 0x00: wheel entry slot index (0..7) */
    Vec3f pos;      /* 0x04: transformed screen/world position */
    s32 icon_id;    /* 0x10: icon ID from kRenderTable_0017[slot_index]->icon_id_06 */
    f32 scale_14;   /* 0x14: primary sprite scale (1.0f) */
    f32 scale_18;   /* 0x18: secondary sprite scale (1.0f) */
} ActorSlotWheelDrawEntry;

STATIC_ASSERT(sizeof(ActorSlotWheelDrawEntry) == 0x1CU, "ActorSlotWheelDrawEntry size mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheelDrawEntry, pos) == 0x04U,
              "ActorSlotWheelDrawEntry pos mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheelDrawEntry, icon_id) == 0x10U,
              "ActorSlotWheelDrawEntry icon_id mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheelDrawEntry, scale_14) == 0x14U,
              "ActorSlotWheelDrawEntry scale_14 mismatch");
STATIC_ASSERT(offsetof(ActorSlotWheelDrawEntry, scale_18) == 0x18U,
              "ActorSlotWheelDrawEntry scale_18 mismatch");

#endif /* ACTOR_SLOT_ITEM_WHEEL_SETUP_H */
