#ifndef ACTOR_ACTOR_STATE_PART04_H
#define ACTOR_ACTOR_STATE_PART04_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_STATE_WHEEL_ITEM_COUNT        17
#define ACTOR_STATE_WHEEL_PRIMARY_LIMIT     14U

#define ACTOR_STATE_LIGHT_NEAR_Z            204.79998779296875f
#define ACTOR_STATE_LIGHT_FAR_Z             614.3999633789062f
#define ACTOR_STATE_LIGHT_HEIGHT_HALF       0.5
#define ACTOR_STATE_LIGHT_INTENSITY_ONE     1.0f
#define ACTOR_STATE_LIGHT_FLICKER_WARN      70.0f
#define ACTOR_STATE_LIGHT_FLICKER_CRIT      20.0f
#define ACTOR_STATE_LIGHT_FLICKER_MOD       100
#define ACTOR_STATE_LIGHT_CRIT_CHANCE       50
#define ACTOR_STATE_LIGHT_WARN_CHANCE       15

#define ACTOR_STATE_ALPHA_BIAS              0x40
#define ACTOR_STATE_ALPHA_LIMIT             0x100
#define ACTOR_STATE_ALPHA_MAX_F             255.0f
#define ACTOR_STATE_HALF_F                  0.5f
#define ACTOR_STATE_ONE_F                   1.0f
#define ACTOR_STATE_WHEEL_Y_SPAN_MULT       1.2
#define ACTOR_STATE_WHEEL_X_SLIDE_MULT      0.20000000298023224f
#define ACTOR_STATE_WHEEL_SIZE_SCALE        0.4
#define ACTOR_STATE_WHEEL_SIZE_BASE         0.6
#define ACTOR_STATE_WHEEL_PULSE_AMP         63.0f
#define ACTOR_STATE_WHEEL_PULSE_BASE        192.0f
#define ACTOR_STATE_WHEEL_UNOWNED_RGB       0x08
#define ACTOR_STATE_WHEEL_UNOWNED_ALPHA     0.25f
#define ACTOR_STATE_WHEEL_AVAIL_RGB         0xC8
#define ACTOR_STATE_WHEEL_UNAVAIL_RGB       0x40
#define ACTOR_STATE_WHEEL_UNAVAIL_ALPHA     0.8999999761581421f
#define ACTOR_STATE_RDP_SETENVCOLOR_CMD     0xFB000000U

#define ACTOR_STATE_WHEEL_BASE_SCALE        0.25f
#define ACTOR_STATE_WHEEL_SELECTED_MULT     1.3
#define ACTOR_STATE_WHEEL_BLEND_RATE        0.1
#define ACTOR_STATE_WHEEL_DECAY_RATE        0.35f
#define ACTOR_STATE_WHEEL_RADIUS_Z          0.75f

#define ACTOR_STATE_ENTITY_FLAG_WHEEL_LOCK  0x00008000U
#define ACTOR_STATE_ENTITY_ALT_MODE_FLAG    0x00000080U
#define ACTOR_STATE_DESC_FLAG_NORMAL        0x00000001U
#define ACTOR_STATE_DESC_FLAG_ALT           0x00000002U

#define ACTOR_STATE_INPUT_LATCH_FLAG        0x0010U
#define ACTOR_STATE_STICK_HI_THRESH         0x1F
#define ACTOR_STATE_STICK_LO_THRESH         (-0x1E)
#define ACTOR_STATE_STICK_DEADZONE_F        15.0f
#define ACTOR_STATE_DIR_MASK_UP             0x0100U
#define ACTOR_STATE_DIR_MASK_DOWN           0x0080U
#define ACTOR_STATE_DIR_MASK_RIGHT          0x0020U
#define ACTOR_STATE_DIR_MASK_LEFT           0x0040U
#define ACTOR_STATE_INPUT_HOLD_TIMER        0x2D

#define ACTOR_STATE_WHEEL_STATE_CLOSED      0U
#define ACTOR_STATE_WHEEL_STATE_OPENING     1U
#define ACTOR_STATE_WHEEL_STATE_OPEN        2U
#define ACTOR_STATE_WHEEL_STATE_CLOSING     3U

#define ACTOR_STATE_WHEEL_OPEN_TIMER_F      45.0f
#define ACTOR_STATE_TWO_PI_F                6.283185958862305f
#define ACTOR_STATE_WHEEL_SPIN_RATE         0.25f
#define ACTOR_STATE_WHEEL_FADE_RATE         0.25
#define ACTOR_STATE_WHEEL_FADE_MAX          1.0
#define ACTOR_STATE_WHEEL_FADE_MIN          0.0
#define ACTOR_STATE_WHEEL_PULSE_SPEED       0.523598849773407f
#define ACTOR_STATE_FULL_CIRCLE_DEG         360.0
#define ACTOR_STATE_DEG_TO_RAD              0.01745329424738884
#define ACTOR_STATE_REPEAT_RATIO            0.75

/* Global frame timing header overlaid at kCameraTable_0008. */
typedef struct ActorStateFrameTiming {
    u32 word_00;    /* TODO: identify header word at 0x00 */
    f32 frame_step; /* 0x04: per-frame delta time */
} ActorStateFrameTiming;

STATIC_ASSERT(offsetof(ActorStateFrameTiming, frame_step) == 0x04U,
              "ActorStateFrameTiming frame_step mismatch");

/* Scalar s32 global overlaid on byte-array globals (gActorState_0083, kAnimTable_0016/0017). */
typedef struct ActorStateIntGlobal {
    s32 value;
} ActorStateIntGlobal;

STATIC_ASSERT(sizeof(ActorStateIntGlobal) == 0x04U, "ActorStateIntGlobal size mismatch");

/* 8-byte RDP command emitted onto the gBootState_0044 display list stream. */
typedef struct ActorStateRdpCommand {
    u32 word0;
    u32 word1;
} ActorStateRdpCommand;

STATIC_ASSERT(sizeof(ActorStateRdpCommand) == 0x08U, "ActorStateRdpCommand size mismatch");

/* Dynamic light node allocated by Anim_Update_0053 and released by Anim_Update_0054. */
typedef struct ActorStateLightNode {
    u32 reserved_00[3]; /* TODO: identify light node fields 0x00-0x0B */
    f32 intensity_0c;   /* 0x0C: light intensity scalar */
    s16 pos_x_10;       /* 0x10: integer world X position */
    s16 pos_y_12;       /* 0x12: integer world Y position */
    s16 pos_z_14;       /* 0x14: integer world Z position */
    s16 active_16;      /* 0x16: non-zero while light is active */
} ActorStateLightNode;

STATIC_ASSERT(offsetof(ActorStateLightNode, intensity_0c) == 0x0CU,
              "ActorStateLightNode intensity_0c mismatch");
STATIC_ASSERT(offsetof(ActorStateLightNode, pos_x_10) == 0x10U,
              "ActorStateLightNode pos_x_10 mismatch");
STATIC_ASSERT(offsetof(ActorStateLightNode, pos_y_12) == 0x12U,
              "ActorStateLightNode pos_y_12 mismatch");
STATIC_ASSERT(offsetof(ActorStateLightNode, pos_z_14) == 0x14U,
              "ActorStateLightNode pos_z_14 mismatch");
STATIC_ASSERT(offsetof(ActorStateLightNode, active_16) == 0x16U,
              "ActorStateLightNode active_16 mismatch");

/* Camera viewport bounds stored at ActorStateCamera::viewport_28c. */
typedef struct ActorStateViewport {
    f32 width;    /* 0x00: viewport width in pixels */
    f32 height;   /* 0x04: viewport height in pixels */
    f32 origin_x; /* 0x08: viewport left X origin */
    f32 origin_y; /* 0x0C: viewport top Y origin */
} ActorStateViewport;

STATIC_ASSERT(sizeof(ActorStateViewport) == 0x10U, "ActorStateViewport size mismatch");

/* Camera context referenced by ActorStateEntity::camera_574. */
typedef struct ActorStateCamera {
    u8 reserved_00[0x28CU];          /* TODO: identify camera fields 0x000-0x28B */
    ActorStateViewport viewport_28c; /* 0x28C: active HUD viewport rectangle */
} ActorStateCamera;

STATIC_ASSERT(offsetof(ActorStateCamera, viewport_28c) == 0x28CU,
              "ActorStateCamera viewport_28c mismatch");

/* Static descriptor attached at ActorStateEntity::desc_570. */
typedef struct ActorStateEntityDesc {
    u8 reserved_00[0x40U]; /* TODO: identify descriptor fields 0x00-0x3F */
    u8 flag_40;            /* 0x40: non-zero blocks weapon wheel updates */
} ActorStateEntityDesc;

STATIC_ASSERT(offsetof(ActorStateEntityDesc, flag_40) == 0x40U,
              "ActorStateEntityDesc flag_40 mismatch");

/* Controller input state attached at ActorStateEntity::input_658. */
typedef struct ActorStateInput {
    u8 reserved_00[0xC2U]; /* TODO: identify input fields 0x00-0xC1 */
    s8 stick_x_c2;         /* 0xC2: analog stick X deflection */
    s8 stick_y_c3;         /* 0xC3: analog stick Y deflection */
    u16 flags_c4;          /* 0xC4: stick debounce latch flags (bit 0x10) */
} ActorStateInput;

STATIC_ASSERT(offsetof(ActorStateInput, stick_x_c2) == 0xC2U,
              "ActorStateInput stick_x_c2 mismatch");
STATIC_ASSERT(offsetof(ActorStateInput, stick_y_c3) == 0xC3U,
              "ActorStateInput stick_y_c3 mismatch");
STATIC_ASSERT(offsetof(ActorStateInput, flags_c4) == 0xC4U,
              "ActorStateInput flags_c4 mismatch");

/* Weapon/item metadata entry referenced by kRenderTable_0017. */
typedef struct ActorStateItemDesc {
    u8 reserved_00[6]; /* TODO: identify fields 0x00-0x05 */
    u16 icon_id_06;    /* 0x06: HUD wheel sprite icon ID */
    u32 reserved_08;   /* TODO: identify field 0x08 */
    s16 linked_slot_0c;/* 0x0C: prerequisite/linked weapon slot ID */
    u16 reserved_0e;   /* TODO: identify field 0x0E */
    u32 reserved_10;   /* TODO: identify field 0x10 */
    u32 flags_14;      /* 0x14: availability mode and directional filter mask */
} ActorStateItemDesc;

STATIC_ASSERT(offsetof(ActorStateItemDesc, icon_id_06) == 0x06U,
              "ActorStateItemDesc icon_id_06 mismatch");
STATIC_ASSERT(offsetof(ActorStateItemDesc, linked_slot_0c) == 0x0CU,
              "ActorStateItemDesc linked_slot_0c mismatch");
STATIC_ASSERT(offsetof(ActorStateItemDesc, flags_14) == 0x14U,
              "ActorStateItemDesc flags_14 mismatch");

/* Single slot entry inside ActorStateWheel (0x18 bytes on N64). */
typedef struct ActorStateWheelEntry {
    s32 slot_index;               /* 0x00: item/weapon slot ID */
    ActorStateItemDesc *item_desc;/* 0x04: descriptor pointer from kRenderTable_0017 */
    s32 available;                /* 0x08: non-zero when slot can be selected */
    f32 angle_0c;                 /* 0x0C: target wheel rotation angle in radians */
    f32 slot_10;                  /* TODO: confirm smoothed scalar decayed toward 0 at 0x10 */
    f32 scale_14;                 /* 0x14: smoothed icon scale factor */
} ActorStateWheelEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorStateWheelEntry) == 0x18U, "ActorStateWheelEntry size mismatch");
STATIC_ASSERT(offsetof(ActorStateWheelEntry, item_desc) == 0x04U,
              "ActorStateWheelEntry item_desc mismatch");
STATIC_ASSERT(offsetof(ActorStateWheelEntry, available) == 0x08U,
              "ActorStateWheelEntry available mismatch");
STATIC_ASSERT(offsetof(ActorStateWheelEntry, angle_0c) == 0x0CU,
              "ActorStateWheelEntry angle_0c mismatch");
STATIC_ASSERT(offsetof(ActorStateWheelEntry, slot_10) == 0x10U,
              "ActorStateWheelEntry slot_10 mismatch");
STATIC_ASSERT(offsetof(ActorStateWheelEntry, scale_14) == 0x14U,
              "ActorStateWheelEntry scale_14 mismatch");
#endif

/* Weapon selector wheel state embedded in player actor state. */
typedef struct ActorStateWheel {
    u32 active;                                            /* 0x00: wheel state (0..3) */
    f32 timer_04;                                          /* 0x04: open hold countdown timer */
    f32 fade_08;                                           /* 0x08: open/fade progress (0..1) */
    f32 angle_0c;                                          /* 0x0C: current wheel angle in radians */
    s32 spin_dir_10;                                       /* 0x10: rotation direction sign */
    f32 pulse_phase_14;                                    /* 0x14: selected icon pulse phase */
    s32 entry_count;                                       /* 0x18: populated wheel entry count */
    ActorStateWheelEntry entries[ACTOR_STATE_WHEEL_ITEM_COUNT]; /* 0x1C: 17 wheel entries */
    s32 selected_entry;                                    /* 0x1B4: selected entry index (-1 unset) */
} ActorStateWheel;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateWheel, timer_04) == 0x04U, "ActorStateWheel timer_04 mismatch");
STATIC_ASSERT(offsetof(ActorStateWheel, fade_08) == 0x08U, "ActorStateWheel fade_08 mismatch");
STATIC_ASSERT(offsetof(ActorStateWheel, angle_0c) == 0x0CU, "ActorStateWheel angle_0c mismatch");
STATIC_ASSERT(offsetof(ActorStateWheel, spin_dir_10) == 0x10U,
              "ActorStateWheel spin_dir_10 mismatch");
STATIC_ASSERT(offsetof(ActorStateWheel, pulse_phase_14) == 0x14U,
              "ActorStateWheel pulse_phase_14 mismatch");
STATIC_ASSERT(offsetof(ActorStateWheel, entry_count) == 0x18U,
              "ActorStateWheel entry_count mismatch");
STATIC_ASSERT(offsetof(ActorStateWheel, entries) == 0x1CU, "ActorStateWheel entries mismatch");
STATIC_ASSERT(offsetof(ActorStateWheel, selected_entry) == 0x1B4U,
              "ActorStateWheel selected_entry mismatch");
#endif

/* Stack-allocated draw element (0x1C bytes) passed to ActorState_Update_0020. */
typedef struct ActorStateWheelDrawEntry {
    s32 slot_index; /* 0x00: wheel entry index */
    Vec3f pos;      /* 0x04: rotated wheel offset vector */
    s32 icon_id;    /* 0x10: HUD sprite icon ID */
    f32 scale_14;   /* 0x14: auxiliary entry scale */
    f32 scale_18;   /* 0x18: rendered sprite scale multiplier */
} ActorStateWheelDrawEntry;

STATIC_ASSERT(sizeof(ActorStateWheelDrawEntry) == 0x1CU, "ActorStateWheelDrawEntry size mismatch");
STATIC_ASSERT(offsetof(ActorStateWheelDrawEntry, pos) == 0x04U,
              "ActorStateWheelDrawEntry pos mismatch");
STATIC_ASSERT(offsetof(ActorStateWheelDrawEntry, icon_id) == 0x10U,
              "ActorStateWheelDrawEntry icon_id mismatch");
STATIC_ASSERT(offsetof(ActorStateWheelDrawEntry, scale_14) == 0x14U,
              "ActorStateWheelDrawEntry scale_14 mismatch");
STATIC_ASSERT(offsetof(ActorStateWheelDrawEntry, scale_18) == 0x18U,
              "ActorStateWheelDrawEntry scale_18 mismatch");

/* Player/actor instance fields accessed by flashlight and weapon wheel updates. */
typedef struct ActorStateEntity {
    u32 reserved_00;                                  /* TODO: identify word at 0x000 */
    Vec3f pos;                                        /* 0x004: world position vector */
    u8 reserved_10[0x3F0U];                           /* TODO: identify fields 0x010-0x3FF */
    u32 flags_400;                                    /* 0x400: mode flags (bit 0x80 = alt mode) */
    u8 reserved_404[0x16CU];                          /* TODO: identify fields 0x404-0x56F */
    ActorStateEntityDesc *desc_570;                   /* 0x570: static entity descriptor */
    ActorStateCamera *camera_574;                     /* 0x574: active camera/viewport state */
    u8 reserved_578[0x36U];                           /* TODO: identify fields 0x578-0x5AD */
    s8 owned_slots[ACTOR_STATE_WHEEL_ITEM_COUNT];     /* 0x5AE: non-zero when weapon slot owned */
    u8 reserved_5bf;                                  /* TODO: identify byte at 0x5BF */
    s16 weapon_id_5c0;                                /* 0x5C0: active weapon slot ID */
    u8 reserved_5c2[0x62U];                           /* TODO: identify fields 0x5C2-0x623 */
    u32 flags_624;                                    /* 0x624: actor flags (bit 0x8000 blocks wheel) */
    u8 reserved_628[0x10U];                           /* TODO: identify fields 0x628-0x637 */
    f32 light_timer_638;                              /* 0x638: flashlight remaining charge timer */
    ActorStateLightNode *light_node_63c;              /* 0x63C: near dynamic light node */
    ActorStateLightNode *light_node_640;              /* 0x640: far dynamic light node */
    ActorStateLightNode *light_node_644;              /* 0x644: transient light node cleared on update */
    u8 reserved_648[0x10U];                           /* TODO: identify fields 0x648-0x657 */
    ActorStateInput *input_658;                       /* 0x658: controller input state */
    u8 reserved_65c[0x10U];                           /* TODO: identify fields 0x65C-0x66B */
    u32 flags_66c;                                    /* 0x66C: input flags (bit 0x8000 enables stick) */
    u8 reserved_670[0xACU];                           /* TODO: identify fields 0x670-0x71B */
    s16 equipped_slot_71c;                            /* 0x71C: selected/equipped weapon slot ID */
    u8 reserved_71e[0x556U];                          /* TODO: identify fields 0x71E-0xC73 */
    s32 slot_c74;                                     /* TODO: confirm hold timer set to 0x2D at 0xC74 */
    u32 reserved_c78;                                 /* TODO: identify word at 0xC78 */
    void *fx_node_c7c;                                /* 0xC7C: active weapon FX node cleared on switch */
    s32 slot_c80;                                     /* TODO: confirm flag cleared on wheel close at 0xC80 */
} ActorStateEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorStateEntity, pos) == 0x004U, "ActorStateEntity pos mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flags_400) == 0x400U,
              "ActorStateEntity flags_400 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, desc_570) == 0x570U,
              "ActorStateEntity desc_570 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, camera_574) == 0x574U,
              "ActorStateEntity camera_574 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, owned_slots) == 0x5AEU,
              "ActorStateEntity owned_slots mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, weapon_id_5c0) == 0x5C0U,
              "ActorStateEntity weapon_id_5c0 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flags_624) == 0x624U,
              "ActorStateEntity flags_624 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, light_timer_638) == 0x638U,
              "ActorStateEntity light_timer_638 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, light_node_63c) == 0x63CU,
              "ActorStateEntity light_node_63c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, light_node_640) == 0x640U,
              "ActorStateEntity light_node_640 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, light_node_644) == 0x644U,
              "ActorStateEntity light_node_644 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, input_658) == 0x658U,
              "ActorStateEntity input_658 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, flags_66c) == 0x66CU,
              "ActorStateEntity flags_66c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, equipped_slot_71c) == 0x71CU,
              "ActorStateEntity equipped_slot_71c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_c74) == 0xC74U,
              "ActorStateEntity slot_c74 mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, fx_node_c7c) == 0xC7CU,
              "ActorStateEntity fx_node_c7c mismatch");
STATIC_ASSERT(offsetof(ActorStateEntity, slot_c80) == 0xC80U,
              "ActorStateEntity slot_c80 mismatch");
#endif

#endif /* ACTOR_ACTOR_STATE_PART04_H */
