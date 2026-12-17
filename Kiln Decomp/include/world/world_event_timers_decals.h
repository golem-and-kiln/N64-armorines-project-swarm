#ifndef WORLD_WORLD_EVENT_TIMERS_DECALS_H
#define WORLD_WORLD_EVENT_TIMERS_DECALS_H

#include "common.h"
#include "types/swarm_structs.h"

#define WORLD_EVT_SPAWN_KIND_DEFAULT        3
#define WORLD_EVT_DECAL_SCALE_MIN           450.0f
#define WORLD_EVT_DECAL_SCALE_MAX           600.0f
#define WORLD_EVT_PUSH_OFFSET               51.19999694824219f

#define WORLD_EVT_ACTOR_TYPE_NONE           0U
#define WORLD_EVT_ACTOR_TYPE_MESH           1U
#define WORLD_EVT_ACTOR_TYPE_ALT            2U
#define WORLD_EVT_ACTOR_TYPE_OBJ            3U

#define WORLD_EVT_DL_MODE_DEFAULT           1
#define WORLD_EVT_DL_MODE_ALT               3
#define WORLD_EVT_MESH_ALT_STATE            5U

typedef void (*WorldEvtCallbackFn)(void *actor, void *pose_state, void *evt_data);

/* Frame delta timing view overlaid on kCameraTable_0008. */
typedef struct WorldEvtCameraTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 delta_time;  /* 0x04: per-frame step delta */
} WorldEvtCameraTiming;

STATIC_ASSERT(offsetof(WorldEvtCameraTiming, delta_time) == 0x04U,
              "WorldEvtCameraTiming delta_time mismatch");

/* Bitmask-to-decal dispatch entry in kWorldTable_0013 terminated by mask == 0. */
typedef struct WorldEvtDecalEntry {
    u32 mask;     /* 0x00: event bitmask tested against caller flags */
    s32 decal_id; /* 0x04: decal/pose effect ID passed to AnimPose_Update_0177 */
} WorldEvtDecalEntry;

STATIC_ASSERT(sizeof(WorldEvtDecalEntry) == 0x08U, "WorldEvtDecalEntry size mismatch");

/* 0x44-byte world event spawn descriptor initialized by WorldEvt_Update_0037 / WorldEvt_Get_0052. */
typedef struct WorldEvtSpawnInfo {
    s32 kind_00;        /* 0x00: event descriptor kind (3) */
    s32 target_bits_04; /* 0x04: resolved target pointer/bits (cleared to 0) */
    s32 yaw_delta_bits_08; /* 0x08: signed yaw delta bits (cleared to 0) */
    Vec3f pos_0c;       /* 0x0C: actor world position */
    Vec3f vel_18;       /* 0x18: initial velocity (zeroed) */
    s32 dist_3d_bits_24; /* 0x24: 3D distance bits (cleared to 0) */
    Vec3f ground_pos_28;/* 0x28: actor XZ position with Y=0 */
    Vec3f ground_vel_34;/* 0x34: ground velocity (zeroed) */
    s32 dist_xz_bits_40; /* 0x40: horizontal distance bits (cleared to 0) */
} WorldEvtSpawnInfo;

STATIC_ASSERT(sizeof(WorldEvtSpawnInfo) == 0x44U, "WorldEvtSpawnInfo size mismatch");
STATIC_ASSERT(offsetof(WorldEvtSpawnInfo, ground_pos_28) == 0x28U,
              "WorldEvtSpawnInfo ground_pos_28 mismatch");

/* Paired 0x88-byte spawn descriptor block updated by WorldEvt_Update_0037. */
typedef struct WorldEvtSpawnPair {
    WorldEvtSpawnInfo primary;   /* 0x00: primary event slot */
    WorldEvtSpawnInfo secondary; /* 0x44: secondary event slot */
} WorldEvtSpawnPair;

STATIC_ASSERT(sizeof(WorldEvtSpawnPair) == 0x88U, "WorldEvtSpawnPair size mismatch");
STATIC_ASSERT(offsetof(WorldEvtSpawnPair, secondary) == 0x44U,
              "WorldEvtSpawnPair secondary mismatch");

/* Looping halfword sequence cursor managed by WorldEvt_Stub_0042 and WorldEvt_Get_0043. */
typedef struct WorldEvtScriptCursor {
    const s16 *start_00;  /* 0x00: base pointer of -1-terminated s16 sequence */
    const s16 *cursor_04; /* 0x04: current read position */
} WorldEvtScriptCursor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(WorldEvtScriptCursor) == 0x08U, "WorldEvtScriptCursor size mismatch");
STATIC_ASSERT(offsetof(WorldEvtScriptCursor, cursor_04) == 0x04U,
              "WorldEvtScriptCursor cursor_04 mismatch");
#endif

/* Active looping sound handle tracked on WorldEvtPoseState::sound_handle_fc. */
typedef struct WorldEvtSoundHandle {
    u32 pad_00[3]; /* 0x00: unreferenced padding */
    s32 sound_id_0c;    /* 0x0C: currently active sound/HUD ID */
} WorldEvtSoundHandle;

STATIC_ASSERT(offsetof(WorldEvtSoundHandle, sound_id_0c) == 0x0CU,
              "WorldEvtSoundHandle sound_id_0c mismatch");

/* Player proximity target entry returned by PlayerMove_Update_0096. */
typedef struct WorldEvtPlayerTarget {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 pos_x_04;    /* 0x04: target X position bits */
    s32 pos_y_08;    /* 0x08: target Y position bits */
    s32 pos_z_0c;    /* 0x0C: target Z position bits */
    s32 handle_10;   /* 0x10: target actor/handle slot */
} WorldEvtPlayerTarget;

STATIC_ASSERT(offsetof(WorldEvtPlayerTarget, handle_10) == 0x10U,
              "WorldEvtPlayerTarget handle_10 mismatch");

/* Actor pose/event state block referenced across world event helpers. */
typedef struct WorldEvtPoseState {
    u8 pad_00[0x7CU];               /* 0x00: unreferenced padding */
    s32 forced_target_7c;                /* 0x7C: forced override target handle cleared when timer expires */
    f32 timer_80;                        /* 0x80: countdown timer */
    s32 evt_id_84;                       /* 0x84: primary dispatch event ID */
    u32 pad_88;                     /* 0x88: unreferenced padding */
    s32 evt_id_8c;                       /* 0x8C: secondary dispatch event ID */
    u8 pad_90[0x4CU];               /* 0x90: unreferenced padding */
    s32 target_x_dc;                     /* 0xDC: locked target X bits */
    s32 target_y_e0;                     /* 0xE0: locked target Y bits */
    s32 target_z_e4;                     /* 0xE4: locked target Z bits */
    s32 target_handle_e8;                /* 0xE8: locked target handle (0 if none) */
    u8 pad_ec[0x10U];               /* 0xEC: unreferenced padding */
    WorldEvtSoundHandle *sound_handle_fc;/* 0xFC: active HUD/sound entry */
    u8 pad_100[0x08U];              /* 0x100: unreferenced padding */
    WorldEvtCallbackFn on_event_108;     /* 0x108: optional event callback */
} WorldEvtPoseState;

STATIC_ASSERT(offsetof(WorldEvtPoseState, forced_target_7c) == 0x7CU, "WorldEvtPoseState forced_target_7c mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, timer_80) == 0x80U, "WorldEvtPoseState timer_80 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, evt_id_84) == 0x84U, "WorldEvtPoseState evt_id_84 mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, evt_id_8c) == 0x8CU, "WorldEvtPoseState evt_id_8c mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, target_x_dc) == 0xDCU, "WorldEvtPoseState target_x_dc mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, target_handle_e8) == 0xE8U,
              "WorldEvtPoseState target_handle_e8 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(WorldEvtPoseState, sound_handle_fc) == 0xFCU,
              "WorldEvtPoseState sound_handle_fc mismatch");
STATIC_ASSERT(offsetof(WorldEvtPoseState, on_event_108) == 0x108U,
              "WorldEvtPoseState on_event_108 mismatch");
#endif

/* Sector output slot written by AnimPose_Update_0171. */
typedef struct WorldEvtSectorSlot {
    s32 sector_id; /* 0x00: resolved sector handle */
} WorldEvtSectorSlot;

/* Actor transform and event fields read by world_event_timers_decals functions. */
typedef struct WorldEvtActor {
    u8 active_type;        /* 0x00: actor/mesh variant tag */
    u8 pad_01[3];     /* 0x01: unreferenced padding */
    Vec3f pos;             /* 0x04..0x0F: world position */
    s32 sector_10;         /* 0x10: current sector/surface handle */
    u32 pad_14;       /* 0x14: unreferenced padding */
    s32 rot_bits_18[3];    /* 0x18..0x23: Euler rotation / offset words */
    u8 pad_24[0x38U]; /* 0x24: unreferenced padding */
    f32 yaw_5c;            /* 0x5C: heading yaw angle in radians */
    f32 offset_y_60;       /* 0x60: vertical origin offset */
    u8 pad_64[0x1CU]; /* 0x64: unreferenced padding */
    s32 owner_80;          /* 0x80: fallback sound owner handle when active_type == 0 */
    u8 pad_84[0x150U]; /* 0x84: unreferenced padding */
    s32 attach_actor_1d4;  /* 0x1D4: attached actor handle passed to RenderDl_Dispatch_0014 */
} WorldEvtActor;

STATIC_ASSERT(offsetof(WorldEvtActor, pos) == 0x04U, "WorldEvtActor pos mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, sector_10) == 0x10U, "WorldEvtActor sector_10 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, rot_bits_18) == 0x18U, "WorldEvtActor rot_bits_18 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, yaw_5c) == 0x5CU, "WorldEvtActor yaw_5c mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, offset_y_60) == 0x60U, "WorldEvtActor offset_y_60 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, owner_80) == 0x80U, "WorldEvtActor owner_80 mismatch");
STATIC_ASSERT(offsetof(WorldEvtActor, attach_actor_1d4) == 0x1D4U,
              "WorldEvtActor attach_actor_1d4 mismatch");

#endif /* WORLD_WORLD_EVENT_TIMERS_DECALS_H */
