#ifndef CAMERA_SCRIPT_SCENE_TRANSITIONS_H
#define CAMERA_SCRIPT_SCENE_TRANSITIONS_H

#include "common.h"

/* Single 20-byte scene lookup entry populated by LevelLoad_Update_0031. */
typedef struct CameraSceneLoadEntry {
    u32 words[5];
} CameraSceneLoadEntry;

STATIC_ASSERT(sizeof(CameraSceneLoadEntry) == 0x14U, "CameraSceneLoadEntry size mismatch");

/* Mission clock state whose slot at 0x54 is cleared during scene staging. */
typedef struct CameraClockState {
    u8 pad_00[0x54]; /* 0x00: unreferenced padding */
    s32 pause_latch; /* 0x54: gCoreState_0119; pause/menu entry latch cleared on scene transition */
} CameraClockState;

STATIC_ASSERT(offsetof(CameraClockState, pause_latch) == 0x54U,
              "CameraClockState pause_latch offset mismatch");

/* World context fields updated when staging a camera-script scene transition. */
typedef struct CameraWorldStageState {
    u8 pad_00[0x1D580]; /* 0x00: unreferenced padding */
    s32 next_world_mode; /* 0x1D580: gAiState_0052; requested world mode (set to 0x0C on scene transition) */
    u8 pad_1d584; /* 0x1D584: unreferenced padding */
    u8 fade_state;
    u8 pad_1d586[0x1A]; /* 0x1D586: unreferenced padding */
    s32 scene_id;
    s32 scene_stage_flag; /* 0x1D5A4: cleared to 0 on scene transition (set to 1 on mission launch) */
} CameraWorldStageState;

STATIC_ASSERT(offsetof(CameraWorldStageState, next_world_mode) == 0x1D580U,
              "CameraWorldStageState next_world_mode offset mismatch");
STATIC_ASSERT(offsetof(CameraWorldStageState, fade_state) == 0x1D585U,
              "CameraWorldStageState fade_state offset mismatch");
STATIC_ASSERT(offsetof(CameraWorldStageState, scene_id) == 0x1D5A0U,
              "CameraWorldStageState scene_id offset mismatch");
STATIC_ASSERT(offsetof(CameraWorldStageState, scene_stage_flag) == 0x1D5A4U,
              "CameraWorldStageState scene_stage_flag offset mismatch");

#endif /* CAMERA_SCRIPT_SCENE_TRANSITIONS_H */
