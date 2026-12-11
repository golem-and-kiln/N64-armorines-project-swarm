#ifndef CAMERA_SCRIPTS_PART03_H
#define CAMERA_SCRIPTS_PART03_H

#include "common.h"

/* Single 20-byte scene lookup entry populated by LevelLoad_Update_0031. */
typedef struct CameraSceneLoadEntry {
    u32 words[5];
} CameraSceneLoadEntry;

STATIC_ASSERT(sizeof(CameraSceneLoadEntry) == 0x14U, "CameraSceneLoadEntry size mismatch");

/* Mission clock state whose slot at 0x54 is cleared during scene staging. */
typedef struct CameraClockState {
    u8 reserved_00[0x54]; /* TODO */
    s32 slot_54; /* TODO */
} CameraClockState;

STATIC_ASSERT(offsetof(CameraClockState, slot_54) == 0x54U,
              "CameraClockState slot_54 offset mismatch");

/* World context fields updated when staging a camera-script scene transition. */
typedef struct CameraWorldStageState {
    u8 reserved_00[0x1D580]; /* TODO */
    s32 slot_1d580; /* TODO: set to 0x0C on scene transition */
    u8 reserved_1d584; /* TODO */
    u8 fade_state;
    u8 reserved_1d586[0x1A]; /* TODO */
    s32 scene_id;
    s32 slot_1d5a4; /* TODO */
} CameraWorldStageState;

STATIC_ASSERT(offsetof(CameraWorldStageState, slot_1d580) == 0x1D580U,
              "CameraWorldStageState slot_1d580 offset mismatch");
STATIC_ASSERT(offsetof(CameraWorldStageState, fade_state) == 0x1D585U,
              "CameraWorldStageState fade_state offset mismatch");
STATIC_ASSERT(offsetof(CameraWorldStageState, scene_id) == 0x1D5A0U,
              "CameraWorldStageState scene_id offset mismatch");
STATIC_ASSERT(offsetof(CameraWorldStageState, slot_1d5a4) == 0x1D5A4U,
              "CameraWorldStageState slot_1d5a4 offset mismatch");

#endif /* CAMERA_SCRIPTS_PART03_H */
