#ifndef WORLD_LEVEL_EVENTS_PART06_H
#define WORLD_LEVEL_EVENTS_PART06_H

#include "common.h"

#define WORLD_EVT_DECAL_SCALE_MIN           450.0f
#define WORLD_EVT_DECAL_SCALE_MAX           600.0f

#define WORLD_EVT_SENSITIVITY_SCALE         0.0078125f
#define WORLD_EVT_SENSITIVITY_WEIGHT        0.75
#define WORLD_EVT_DAMPING_FACTOR            0.9900000095367432f
#define WORLD_EVT_STEP_GAIN                 0.1
#define WORLD_EVT_PITCH_STEP_WEIGHT         0.75
#define WORLD_EVT_PITCH_DECAY_RATE          0.1666666716337204f
#define WORLD_EVT_STICK_SCALE               0.012500000186264515f

#define WORLD_EVT_BTN_COUNT                 5U
#define WORLD_EVT_BTN_RIGHT                 0x0001U
#define WORLD_EVT_BTN_LEFT                  0x0002U
#define WORLD_EVT_BTN_DOWN                  0x0004U
#define WORLD_EVT_BTN_UP                    0x0008U
#define WORLD_EVT_BTN_HOLD_PITCH            0x0010U
#define WORLD_EVT_BTN_RESET_LOOK            0x8000U

#define WORLD_EVT_SWAP_BIT_A_LO             0x00000004U
#define WORLD_EVT_SWAP_BIT_A_HI             0x00080000U
#define WORLD_EVT_SWAP_BIT_B_LO             0x00000008U
#define WORLD_EVT_SWAP_BIT_B_HI             0x00010000U
#define WORLD_EVT_SWAP_MASK                 (WORLD_EVT_SWAP_BIT_A_LO | WORLD_EVT_SWAP_BIT_A_HI | \
                                             WORLD_EVT_SWAP_BIT_B_LO | WORLD_EVT_SWAP_BIT_B_HI)

#define WORLD_EVT_VISOR_HUD_ID              0x12F
#define WORLD_EVT_VISOR_POS_X               451.0f
#define WORLD_EVT_VISOR_POS_Y               -675.0f
#define WORLD_EVT_VISOR_SCALE_X             0.20000000298023224f
#define WORLD_EVT_VISOR_SCALE_Y             0.1889999955892563f
#define WORLD_EVT_VISOR_ALPHA               0.25f
#define WORLD_EVT_VISOR_ANGLE_PI            3.1415929794311523f
#define WORLD_EVT_VISOR_HALF_PI             1.5707964822649956
#define WORLD_EVT_VISOR_FADE_DURATION       3.75f
#define WORLD_EVT_VISOR_FADE_DURATION_D     3.75
#define WORLD_EVT_VISOR_INV_DURATION        0.26666666666666666

#define WORLD_EVT_ACTOR_FLAG_VISOR_READY    0x00000004U

/* Frame delta timing view overlaid on kCameraTable_0008. */
typedef struct WorldEvtCameraTiming {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    f32 delta_time;  /* 0x04: per-frame step delta */
} WorldEvtCameraTiming;

STATIC_ASSERT(offsetof(WorldEvtCameraTiming, delta_time) == 0x04U,
              "WorldEvtCameraTiming delta_time mismatch");

/* Minimal actor header providing raw position bit patterns for decal spawning. */
typedef struct WorldEvtActorPos {
    u32 header_00;  /* TODO: identify header word at 0x00 */
    s32 pos_x_bits; /* 0x04: IEEE-754 float bits for X position */
    s32 pos_y_bits; /* 0x08: IEEE-754 float bits for Y position */
    s32 pos_z_bits; /* 0x0C: IEEE-754 float bits for Z position */
} WorldEvtActorPos;

STATIC_ASSERT(offsetof(WorldEvtActorPos, pos_x_bits) == 0x04U,
              "WorldEvtActorPos pos_x_bits mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorPos, pos_y_bits) == 0x08U,
              "WorldEvtActorPos pos_y_bits mismatch");
STATIC_ASSERT(offsetof(WorldEvtActorPos, pos_z_bits) == 0x0CU,
              "WorldEvtActorPos pos_z_bits mismatch");

/* Bitmask-to-decal dispatch entry terminated by mask == 0. */
typedef struct WorldEvtDecalEntry {
    u32 mask;     /* 0x00: event bitmask tested against caller flags */
    s32 decal_id; /* 0x04: decal/pose effect ID passed to AnimPose_Update_0177 */
} WorldEvtDecalEntry;

STATIC_ASSERT(sizeof(WorldEvtDecalEntry) == 0x08U, "WorldEvtDecalEntry size mismatch");

/* Button remapping pair terminated by src_mask == 0. */
typedef struct WorldEvtButtonMapEntry {
    u32 src_mask; /* 0x00: raw latched controller button mask */
    u32 dst_mask; /* 0x04: remapped action button mask */
} WorldEvtButtonMapEntry;

STATIC_ASSERT(sizeof(WorldEvtButtonMapEntry) == 0x08U, "WorldEvtButtonMapEntry size mismatch");

/* Latched controller input snapshot slice used by WorldEvt_Calc_0054. */
typedef struct WorldEvtControllerState {
    u8 reserved_00[0xACU];                  /* TODO: identify live input fields 0x00-0xAB */
    u32 latched_buttons[WORLD_EVT_BTN_COUNT]; /* 0xAC-0xBF: held, pressed, released, double, repeat */
    u8 reserved_c0[0x02U];                  /* TODO: identify live stick bytes 0xC0-0xC1 */
    s8 latched_stick_x;                     /* 0xC2: signed latched analog X */
    s8 latched_stick_y;                     /* 0xC3: signed latched analog Y */
} WorldEvtControllerState;

STATIC_ASSERT(offsetof(WorldEvtControllerState, latched_buttons) == 0xACU,
              "WorldEvtControllerState latched_buttons mismatch");
STATIC_ASSERT(offsetof(WorldEvtControllerState, latched_stick_x) == 0xC2U,
              "WorldEvtControllerState latched_stick_x mismatch");
STATIC_ASSERT(offsetof(WorldEvtControllerState, latched_stick_y) == 0xC3U,
              "WorldEvtControllerState latched_stick_y mismatch");

/* 0x38-byte player input/aim state block reset by WorldEvt_Step_0055 and updated by WorldEvt_Calc_0054. */
typedef struct WorldEvtInputState {
    f32 look_yaw_00;                         /* 0x00: horizontal look/turn input */
    f32 look_pitch_04;                       /* 0x04: vertical look/pitch input */
    f32 move_x_08;                           /* 0x08: horizontal strafe/move input */
    f32 move_y_0c;                           /* 0x0C: forward/back move input */
    WorldEvtControllerState *controller_10;  /* 0x10: bound per-port controller state */
    f32 curved_yaw_14;                       /* 0x14: signed-squared look_yaw_00 */
    f32 curved_pitch_18;                     /* 0x18: output copy of look_pitch_04 */
    f32 curved_move_x_1c;                    /* 0x1C: signed-squared move_x_08 */
    f32 curved_move_y_20;                    /* 0x20: output copy of move_y_0c */
    u32 mapped_buttons_24[WORLD_EVT_BTN_COUNT]; /* 0x24-0x37: remapped button states */
} WorldEvtInputState;

STATIC_ASSERT(offsetof(WorldEvtInputState, look_pitch_04) == 0x04U,
              "WorldEvtInputState look_pitch_04 mismatch");
STATIC_ASSERT(offsetof(WorldEvtInputState, move_x_08) == 0x08U,
              "WorldEvtInputState move_x_08 mismatch");
STATIC_ASSERT(offsetof(WorldEvtInputState, move_y_0c) == 0x0CU,
              "WorldEvtInputState move_y_0c mismatch");
STATIC_ASSERT(offsetof(WorldEvtInputState, controller_10) == 0x10U,
              "WorldEvtInputState controller_10 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldEvtInputState) == 0x38U, "WorldEvtInputState size mismatch");
STATIC_ASSERT(offsetof(WorldEvtInputState, curved_yaw_14) == 0x14U,
              "WorldEvtInputState curved_yaw_14 mismatch");
STATIC_ASSERT(offsetof(WorldEvtInputState, mapped_buttons_24) == 0x24U,
              "WorldEvtInputState mapped_buttons_24 mismatch");
#endif

/* Control sensitivity and scheme descriptor pointed to by WorldEvtActor::profile_570. */
typedef struct WorldEvtControlProfile {
    u8 reserved_00[0x2CU]; /* TODO: identify fields 0x00-0x2B */
    u8 sensitivity_2c;     /* 0x2C: unsigned look sensitivity byte (centered at 128) */
    s8 scheme_2d;          /* 0x2D: control scheme index (0..4) */
    u8 reserved_2e;        /* TODO: identify byte at 0x2E */
    u8 auto_center_2f;     /* 0x2F: non-zero enables pitch auto-center / direct stick Y */
} WorldEvtControlProfile;

STATIC_ASSERT(offsetof(WorldEvtControlProfile, sensitivity_2c) == 0x2CU,
              "WorldEvtControlProfile sensitivity_2c mismatch");
STATIC_ASSERT(offsetof(WorldEvtControlProfile, scheme_2d) == 0x2DU,
              "WorldEvtControlProfile scheme_2d mismatch");
STATIC_ASSERT(offsetof(WorldEvtControlProfile, auto_center_2f) == 0x2FU,
              "WorldEvtControlProfile auto_center_2f mismatch");

/* Actor fields referenced by WorldEvt_Calc_0054 and WorldEvt_Update_0057. */
typedef struct WorldEvtActor {
    u8 reserved_00[0x570U];                      /* TODO: identify fields 0x000-0x56F */
    const WorldEvtControlProfile *profile_570;   /* 0x570: player control configuration */
    u8 reserved_574[0x22CU];                     /* TODO: identify fields 0x574-0x79F */
    u32 flags_7a0;                               /* 0x7A0: actor state/visor flags */
    f32 slot_7a4;                                /* 0x7A4: movement/blend factor in [0, 1] */
    u8 reserved_7a8[0x114U];                     /* TODO: identify fields 0x7A8-0x8BB */
    s32 mode_8bc;                                /* 0x8BC: entity mode checked against 2 */
    u8 reserved_8c0[0x3C0U];                     /* TODO: identify fields 0x8C0-0xC7F */
    s32 lock_pitch_c80;                          /* 0xC80: non-zero suppresses stick Y pitch */
    u8 reserved_c84[0x8CU];                      /* TODO: identify fields 0xC84-0xD0F */
    struct WorldEvtActor *next_d10;              /* 0xD10: intrusive next entity pointer */
} WorldEvtActor;

STATIC_ASSERT(offsetof(WorldEvtActor, profile_570) == 0x570U,
              "WorldEvtActor profile_570 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtActor, flags_7a0) == 0x7A0U, "WorldEvtActor flags_7a0 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, slot_7a4) == 0x7A4U, "WorldEvtActor slot_7a4 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, mode_8bc) == 0x8BCU, "WorldEvtActor mode_8bc mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, lock_pitch_c80) == 0xC80U,
              "WorldEvtActor lock_pitch_c80 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, next_d10) == 0xD10U, "WorldEvtActor next_d10 mismatch");
#endif

/* 0xBC-byte visor/HUD overlay state block managed by WorldEvt_Update_0057. */
typedef struct WorldEvtVisorState {
    s32 active_id_00;      /* 0x00: currently loaded scene/render-set ID */
    s32 target_id_04;      /* 0x04: requested scene/render-set ID */
    s32 res_handle_08;     /* 0x08: resource handle returned by RenderSet_Update_0035 */
    u8 reserved_0c[0x84U]; /* TODO: identify fields 0x0C-0x8F */
    f32 scale_x_90;        /* 0x90: overlay X scale */
    f32 scale_y_94;        /* 0x94: overlay Y scale */
    f32 alpha_98;          /* 0x98: overlay alpha */
    f32 rot_9c;            /* 0x9C: animated fold/rotation angle in radians */
    f32 angle_a0;          /* 0xA0: fixed angle constant (pi) */
    u32 reserved_a4;       /* TODO: identify field at 0xA4 */
    s32 slot_a8;           /* 0xA8: cleared on each update */
    f32 pos_x_ac;          /* 0xAC: overlay screen X position */
    f32 pos_y_b0;          /* 0xB0: overlay screen Y position */
    s32 state_b4;          /* 0xB4: visor transition state (0=idle, 1=opening, 2=open, 3=closing) */
    f32 timer_b8;          /* 0xB8: visor transition timer [0, 3.75] */
} WorldEvtVisorState;

STATIC_ASSERT(sizeof(WorldEvtVisorState) == 0xBCU, "WorldEvtVisorState size mismatch");
STATIC_ASSERT(offsetof(WorldEvtVisorState, res_handle_08) == 0x08U,
              "WorldEvtVisorState res_handle_08 mismatch");
STATIC_ASSERT(offsetof(WorldEvtVisorState, scale_x_90) == 0x90U,
              "WorldEvtVisorState scale_x_90 mismatch");
STATIC_ASSERT(offsetof(WorldEvtVisorState, rot_9c) == 0x9CU,
              "WorldEvtVisorState rot_9c mismatch");
STATIC_ASSERT(offsetof(WorldEvtVisorState, slot_a8) == 0xA8U,
              "WorldEvtVisorState slot_a8 mismatch");
STATIC_ASSERT(offsetof(WorldEvtVisorState, state_b4) == 0xB4U,
              "WorldEvtVisorState state_b4 mismatch");
STATIC_ASSERT(offsetof(WorldEvtVisorState, timer_b8) == 0xB8U,
              "WorldEvtVisorState timer_b8 mismatch");

#endif /* WORLD_LEVEL_EVENTS_PART06_H */
