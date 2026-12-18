/* Camera-script scene transition helpers for staging default and parameterized scenes. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "camera/script_scene_transitions.h"

#define CAMERA_DEFAULT_SCENE_ID   0x44C
#define CAMERA_FADE_OUT           2U
#define CAMERA_WORLD_MODE_0C      0x0C

static void CameraScript_StageScene(CameraWorldStageState *world,
                                    s32 scene_id,
                                    s32 clear_mission_text) {
    void *clock_raw = gWorldState_0099;
    CameraClockState *clock = clock_raw;
    CameraSceneLoadEntry load_entry;

    if (LevelLoad_Update_0031(gSceneRegistry, -1, scene_id, &load_entry, 1) == 0) {
        scene_id = 0;
    }

    CoreCmd_Update_0104(gWorldState_0099);
    if (clear_mission_text != 0) {
        MissionText_Get_0112();
    }

    clock->pause_latch = 0;
    gCoreState_0117 = 0;
    world->fade_state = CAMERA_FADE_OUT;
    world->scene_stage_flag = 0;
    world->scene_id = scene_id;
    world->next_world_mode = CAMERA_WORLD_MODE_0C;
}

void CameraScript_Update_0033(void *world_ptr) {
    CameraWorldStageState *world = world_ptr;

    CameraScript_StageScene(world, CAMERA_DEFAULT_SCENE_ID, 1);
}

void CameraScript_Update_0034(void *world_ptr, s32 scene_id) {
    CameraWorldStageState *world = world_ptr;

    CameraScript_StageScene(world, scene_id, 0);
}
