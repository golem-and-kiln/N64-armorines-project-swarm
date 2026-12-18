/* Per-frame camera pose, shake, underwater wobble, projection, frustum, LookAt, and surface probe update. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/camera_pose_projection.h"

static s32 AiCamera_FloatToBits(f32 value) {
    AiCameraFloatBits converter;

    converter.value = value;
    return converter.bits;
}

static s8 AiCamera_ClampLookAtAxis(f32 axis_component) {
    f32 scaled = axis_component * AI_CAM_LOOKAT_SCALE;

    if (scaled > AI_CAM_LOOKAT_MAX) {
        scaled = AI_CAM_LOOKAT_MAX;
    }
    return (s8)(s32)scaled;
}

static void AiCamera_BuildAxisQuats(f32 roll,
                                    f32 pitch,
                                    f32 total_yaw,
                                    Quat4f *out_roll_quat,
                                    Quat4f *out_pitch_quat,
                                    Quat4f *out_yaw_quat) {
    f32 half_roll = roll * 0.5f;
    f32 half_pitch = pitch * 0.5f;
    f32 half_yaw = total_yaw * 0.5f;
    f32 sin_val;

    sin_val = sinf(half_roll);
    gMathFloat_0003 = sin_val;
    out_roll_quat->x = 0.0f;
    out_roll_quat->y = 0.0f;
    out_roll_quat->z = sin_val;
    out_roll_quat->w = cosf(half_roll);

    sin_val = sinf(half_pitch);
    gMathFloat_0003 = sin_val;
    out_pitch_quat->x = sin_val;
    out_pitch_quat->y = 0.0f;
    out_pitch_quat->z = 0.0f;
    out_pitch_quat->w = cosf(half_pitch);

    sin_val = sinf(half_yaw);
    gMathFloat_0003 = sin_val;
    out_yaw_quat->x = 0.0f;
    out_yaw_quat->y = sin_val;
    out_yaw_quat->z = 0.0f;
    out_yaw_quat->w = cosf(half_yaw);
}

void Ai_Update_0056(void *camera_raw) {
    AiCameraState *camera = camera_raw;
    void *actor_head_raw = gAnimState_0048;
    AiCameraActorNode *const *actor_head_slot = actor_head_raw;
    void *timing_raw = kCameraTable_0008;
    const AiCameraTimingTable *timing = timing_raw;
    void *mode_table_raw = kAiTable_0015;
    const AiCameraModeEntry *mode_table = mode_table_raw;
    void *frame_buf_raw = kBootTable_0027;
    const AiCameraIntSlot *frame_buf_slot = frame_buf_raw;
    void *world_mode_raw = gWorldState_0097;
    const AiCameraIntSlot *world_mode_slot = world_mode_raw;
    void *screen_w_raw = kAnimTable_0016;
    const AiCameraIntSlot *screen_w_slot = screen_w_raw;
    void *screen_h_raw = kAnimTable_0017;
    const AiCameraIntSlot *screen_h_slot = screen_h_raw;
    void *default_surface_raw = kWorldTable_0028;
    const AiCameraIntSlot *default_surface_slot = default_surface_raw;
    void *primary_camera_raw = gAiState_0051;

    AiCameraActorNode *owner_actor;
    AiCameraLookAt *lookat;
    AiCameraSector *sector;

    Matrix4f base_lookat_mtx;
    Matrix4f rot_mtx;
    Matrix4f eye_trans_mtx;
    Matrix4f extra_rot_mtx;
    Matrix4f trans_mtx;
    Matrix4f flip_y_mtx;
    Matrix4f inv_flipped_mtx;
    Matrix4f view_mtx;
    Matrix4f scratch_mtx;
    Matrix4f orient_mtx;
    Matrix4f persp_mtx;
    Matrix4f mirror_x_mtx;
    Matrix4f lookat_mtx;
    Matrix4f aux_proj_mtx;
    Matrix4f *active_orient_mtx;

    Quat4f extra_quat;
    Quat4f pitch_quat;
    Quat4f yaw_quat;
    Quat4f roll_quat;
    Quat4f pitch_yaw_quat;
    Quat4f view_quat;

    Vec3f shake_delta;
    Vec3f shake_accum;
    Vec3f shake_world;
    Vec3f frustum_local[AI_CAM_FRUSTUM_VERTEX_COUNT];

    f32 yaw;
    f32 pitch;
    f32 yaw_offset;
    f32 roll;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 eye_height;
    f32 zoom_blend;
    f32 zoom_fov;

    f32 fov_input;
    f32 vp_aspect;
    f32 fov_rad;
    f32 tan_scaled;
    f32 tan_y;
    f32 tan_x;
    f32 fov_y_deg;
    f32 eff_aspect;
    f32 far_clip;
    f32 far_width;
    f32 far_height;
    f32 half_far_w;
    f32 half_far_h;
    f32 neg_far;
    f32 persp_scale;
    f32 cull_radius;
    f64 cull_radius_y;
    s32 is_wide_fov;
    s32 i;

    owner_actor = *actor_head_slot;
    while ((owner_actor != NULL) && (owner_actor->camera != camera_raw)) {
        owner_actor = owner_actor->next;
    }

    camera->elapsed_time += timing->frame_dt;
    Ai_Dispatch_0055(camera);

    if (CoreCmd_Calc_0019() == 0) {
        AiCameraModeUpdateFn mode_update = mode_table[camera->mode_id].on_update;

        if (mode_update != NULL) {
            mode_update(camera);
        }
    }

    lookat = &camera->lookat[frame_buf_slot->value];
    guPosition(&base_lookat_mtx, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    CoreCmd_Update_0023(camera);

    pitch = camera->pitch;
    roll = camera->roll;
    pos_x = camera->pos.x;
    pos_y = camera->pos.y;
    pos_z = camera->pos.z;
    yaw = camera->yaw;
    yaw_offset = camera->yaw_offset;
    eye_height = camera->eye_height;
    extra_quat = camera->extra_quat;
    zoom_blend = camera->zoom_blend;
    zoom_fov = camera->zoom_fov;

    Camera_Update_0001(camera, &shake_delta);
    roll += shake_delta.z;
    pitch += shake_delta.x;
    pos_y += shake_delta.y;

    AiCamera_BuildAxisQuats(roll, pitch, yaw + yaw_offset, &roll_quat, &pitch_quat, &yaw_quat);
    Math_Calc_0052(&pitch_yaw_quat, &pitch_quat, &yaw_quat);

    if (CoreCmd_Calc_0019() == 0) {
        Math_Calc_0052(&camera->body_quat, &pitch_yaw_quat, &extra_quat);
        Math_Calc_0052(&camera->full_quat, &roll_quat, &camera->body_quat);
        Math_Calc_0052(&view_quat, &roll_quat, &pitch_yaw_quat);

        Math_Calc_0054(&view_quat, &rot_mtx);
        Math_Calc_0027(&eye_trans_mtx,
                       AiCamera_FloatToBits(0.0f),
                       AiCamera_FloatToBits(eye_height),
                       AiCamera_FloatToBits(0.0f));
        Math_Calc_0054(&extra_quat, &extra_rot_mtx);

        shake_accum.x = 0.0f;
        shake_accum.y = 0.0f;
        shake_accum.z = 0.0f;
        Ai_Update_0051(camera->shake_state_94,
                       camera->shake_origin.x,
                       camera->shake_origin.y,
                       camera->shake_origin.z,
                       &shake_accum);
        Ai_Update_0050(camera->shake_axis_x);
        Ai_Update_0050(camera->shake_axis_y);
        Ai_Update_0050(camera->shake_axis_z);

        if (camera_raw != primary_camera_raw) {
            AiCameraShakeNode *shake_node = (AiCameraShakeNode *)(uintptr_t)gCameraState_0062;

            while (shake_node != NULL) {
                Ai_Update_0051(shake_node,
                               camera->pos.x,
                               camera->pos.y,
                               camera->pos.z,
                               &shake_accum);
                shake_node = shake_node->next;
            }
        }

        CoreCtx_Calc_0023(&scratch_mtx, &rot_mtx, &extra_rot_mtx);
        Math_Calc_0022(&scratch_mtx, &shake_accum, &shake_world);
        pos_x += shake_world.x;
        pos_y += shake_world.y;
        pos_z += shake_world.z;

        CoreCtx_Calc_0023(&scratch_mtx, &rot_mtx, &eye_trans_mtx);
        CoreCtx_Calc_0023(&orient_mtx, &scratch_mtx, &extra_rot_mtx);
        active_orient_mtx = &orient_mtx;
    } else {
        camera->body_quat = pitch_yaw_quat;
        Math_Calc_0052(&camera->full_quat, &roll_quat, &camera->body_quat);
        Math_Calc_0054(&pitch_yaw_quat, &rot_mtx);
        active_orient_mtx = &rot_mtx;
    }

    Math_Calc_0027(&trans_mtx,
                   AiCamera_FloatToBits(pos_x),
                   AiCamera_FloatToBits(pos_y),
                   AiCamera_FloatToBits(pos_z));
    CoreCtx_Calc_0023(&camera->world_mtx, active_orient_mtx, &trans_mtx);
    Math_Calc_0033(&camera->world_mtx, &camera->resolved_pos);
    camera->resolved_pitch = pitch;
    camera->resolved_yaw = yaw;
    camera->resolved_roll = roll;

    CoreCtx_Calc_0022(&camera->inv_world_mtx, &camera->world_mtx);
    Math_Update_0040(&flip_y_mtx, AiCamera_FloatToBits(AI_CAM_PI_RADIANS));
    CoreCtx_Calc_0023(&scratch_mtx, &flip_y_mtx, &camera->world_mtx);
    CoreCtx_Calc_0022(&inv_flipped_mtx, &scratch_mtx);
    CoreCtx_Calc_0023(&view_mtx, &inv_flipped_mtx, &base_lookat_mtx);
    Math_Calc_0031(&camera->view_rot_mtx, &view_mtx);

    if ((owner_actor != NULL) &&
        ((owner_actor->flags_624 & AI_CAM_ACTOR_WOBBLE_FLAG) != 0U) &&
        (camera->wobble_disabled == 0) &&
        (CoreCmd_Calc_0019() == 0)) {
        f64 wobble_x;
        f64 wobble_y;
        f32 speed_blend;
        f32 inv_blend;

        wobble_x = (((f64)camera->wobble_amp_x * 0.5) *
                    (f64)(sinf(camera->wobble_phase_x) + 1.0f)) +
                   AI_CAM_WOBBLE_BASE_X;
        if (wobble_x > 1.0) {
            camera->wobble_scale_x = 1.0f;
        } else {
            camera->wobble_scale_x = (f32)wobble_x;
        }

        wobble_y = (((f64)camera->wobble_amp_y * 0.5) *
                    (f64)(sinf(camera->wobble_phase_y) + 1.0f)) +
                   AI_CAM_WOBBLE_BASE_Y;
        if (wobble_y > 1.0) {
            camera->wobble_scale_y = 1.0f;
        } else {
            camera->wobble_scale_y = (f32)wobble_y;
        }

        camera->wobble_phase_x += timing->frame_dt * camera->wobble_rate_x;
        camera->wobble_phase_y += timing->frame_dt * camera->wobble_rate_y;

        speed_blend = (f32)((f64)owner_actor->move_speed_688 * AI_CAM_WOBBLE_SPEED_SCALE);
        if (speed_blend < 0.0f) {
            speed_blend = 0.0f;
        } else if (speed_blend > 1.0f) {
            speed_blend = 1.0f;
        }

        Math_Calc_0063(&camera->wobble_amp_x, AI_CAM_WOBBLE_AMP_TARGET_X, AI_CAM_WOBBLE_AMP_STEP);
        Math_Calc_0063(&camera->wobble_amp_y, AI_CAM_WOBBLE_AMP_TARGET_Y, AI_CAM_WOBBLE_AMP_STEP);

        inv_blend = 1.0f - speed_blend;
        Math_Calc_0063(&camera->wobble_rate_x,
                       (speed_blend * AI_CAM_WOBBLE_RATE_FAST_X) +
                           (inv_blend * AI_CAM_WOBBLE_RATE_SLOW_X),
                       AI_CAM_WOBBLE_RATE_STEP);
        Math_Calc_0063(&camera->wobble_rate_y,
                       (speed_blend * AI_CAM_WOBBLE_RATE_FAST_Y) +
                           (inv_blend * AI_CAM_WOBBLE_RATE_SLOW_Y),
                       AI_CAM_WOBBLE_RATE_STEP);
    } else {
        camera->wobble_scale_y = 1.0f;
        camera->wobble_scale_x = 1.0f;
    }

    if (CoreCmd_Calc_0019() != 0) {
        fov_input = CoreCmd_Update_0033();
    } else {
        f32 base_fov = camera->base_fov;

        fov_input = base_fov + (zoom_blend * (zoom_fov - base_fov));
    }

    vp_aspect = camera->viewport_w / camera->viewport_h;
    is_wide_fov = (fov_input > AI_CAM_FOV_WIDE_THRESHOLD) ? 1 : 0;

    fov_rad = fov_input * AI_CAM_DEG_TO_RAD;
    tan_scaled = (sinf(fov_rad) / cosf(fov_rad)) * AI_CAM_FOV_TAN_SCALE;
    tan_y = (tan_scaled / vp_aspect) / camera->wobble_scale_y;
    tan_x = tan_scaled / camera->wobble_scale_x;

    fov_y_deg = Math_Calc_0059(sqrtf(1.0f / ((tan_y * tan_y) + 1.0f))) * AI_CAM_RAD_TO_DEG;
    if ((((u32)gPlayerState_0107 & AI_CAM_PLAYER_PAL_MASK) == AI_CAM_PLAYER_PAL_VALUE) &&
        (SwarmContext_GetActiveMode() == 0U)) {
        fov_y_deg *= AI_CAM_FOV_PAL_SCALE;
    }
    if (is_wide_fov != 0) {
        fov_y_deg = AI_CAM_FOV_SUPPLEMENT_DEG - fov_y_deg;
    }

    far_clip = camera->far_clip;
    far_width = far_clip * tan_x;
    eff_aspect = tan_x / tan_y;
    camera->fov_y_deg = fov_y_deg;
    far_height = far_clip * tan_y;
    camera->aspect_ratio = eff_aspect;

    if (CoreCmd_Calc_0019() != 0) {
        s32 override_far = (s32)CoreCmd_Calc_0034();

        if (override_far > 0) {
            camera->far_clip = (f32)override_far;
        }
    }

    persp_scale = (f32)(1.0 - ((f64)zoom_blend * AI_CAM_ZOOM_SCALE_WEIGHT));
    guRotate(&persp_mtx,
             &camera->persp_norm,
             fov_y_deg,
             eff_aspect,
             AI_CAM_NEAR_CLIP,
             camera->far_clip,
             persp_scale);

    Math_Calc_0028(&mirror_x_mtx,
                   AiCamera_FloatToBits(-1.0f),
                   AiCamera_FloatToBits(1.0f),
                   AiCamera_FloatToBits(1.0f));
    CoreCtx_Calc_0024(&scratch_mtx, &view_mtx, &persp_mtx);
    CoreCtx_Calc_0024(&camera->view_proj_mtx, &scratch_mtx, &mirror_x_mtx);
    Math_Calc_0021(&camera->view_proj_mtx);
    CoreCtx_Calc_0025(&camera->view_proj_mtx, &camera->proj_mtx[frame_buf_slot->value]);

    Math_Calc_0031(&lookat_mtx, &view_mtx);
    if (world_mode_slot->value == AI_CAM_WORLD_MODE_ROTATE_LIGHT) {
        f32 rot_x = (f32)((f64)camera->elapsed_time * AI_CAM_LIGHT_ROT_RATE_X);
        f32 rot_y = (f32)((f64)camera->elapsed_time * AI_CAM_LIGHT_ROT_RATE_Y);

        Math_Update_0043(&lookat_mtx, AiCamera_FloatToBits(rot_x));
        Math_Update_0045(&lookat_mtx, AiCamera_FloatToBits(rot_y));
    }
    Math_Calc_0021(&lookat_mtx);

    lookat->light_x.dir[0] = AiCamera_ClampLookAtAxis(lookat_mtx.m[0][0]);
    lookat->light_x.dir[1] = AiCamera_ClampLookAtAxis(lookat_mtx.m[1][0]);
    lookat->light_x.dir[2] = AiCamera_ClampLookAtAxis(lookat_mtx.m[2][0]);
    lookat->light_y.dir[0] = AiCamera_ClampLookAtAxis(lookat_mtx.m[0][1]);
    lookat->light_y.dir[1] = AiCamera_ClampLookAtAxis(lookat_mtx.m[1][1]);
    lookat->light_y.dir[2] = AiCamera_ClampLookAtAxis(lookat_mtx.m[2][1]);

    for (i = 0; i < 4; i++) {
        lookat->light_x.col[i] = 0U;
        lookat->light_x.colc[i] = 0U;
        lookat->light_y.col[i] = 0U;
        lookat->light_y.colc[i] = 0U;
    }
    lookat->light_y.col[1] = AI_CAM_LOOKAT_Y_COLOR_GREEN;
    lookat->light_y.colc[1] = AI_CAM_LOOKAT_Y_COLOR_GREEN;

    half_far_w = far_width * 0.5f;
    half_far_h = far_height * 0.5f;
    neg_far = -camera->far_clip;

    frustum_local[0].x = 0.0f;
    frustum_local[0].y = 0.0f;
    frustum_local[0].z = 0.0f;

    frustum_local[1].x = half_far_w;
    frustum_local[1].y = half_far_h;
    frustum_local[1].z = neg_far;

    frustum_local[2].x = -half_far_w;
    frustum_local[2].y = half_far_h;
    frustum_local[2].z = neg_far;

    frustum_local[3].x = half_far_w;
    frustum_local[3].y = -half_far_h;
    frustum_local[3].z = neg_far;

    frustum_local[4].x = -half_far_w;
    frustum_local[4].y = -half_far_h;
    frustum_local[4].z = neg_far;

    cull_radius = camera->far_clip + (camera->far_clip * AI_CAM_CULL_RADIUS_EXTRA);
    Math_Calc_0023(&camera->world_mtx, frustum_local, camera->frustum_pts, AI_CAM_FRUSTUM_VERTEX_COUNT);
    Hud_Update_0001(camera->frustum_planes,
                    &camera->frustum_pts[0],
                    &camera->frustum_pts[1],
                    &camera->frustum_pts[2],
                    &camera->frustum_pts[3],
                    &camera->frustum_pts[4]);
    ActorFx_Calc_0021(&camera->frustum_bounds, AI_CAM_FRUSTUM_VERTEX_COUNT, camera->frustum_pts);

    cull_radius_y = (f64)cull_radius * AI_CAM_CULL_Y_SCALE;
    camera->cull_bounds.max.x = camera->frustum_pts[0].x + cull_radius;
    camera->cull_bounds.min.x = camera->frustum_pts[0].x - cull_radius;
    camera->cull_bounds.min.z = camera->frustum_pts[0].z - cull_radius;
    camera->cull_bounds.max.z = camera->frustum_pts[0].z + cull_radius;
    camera->cull_bounds.min.y = (f32)((f64)camera->frustum_pts[0].y - cull_radius_y);
    camera->cull_bounds.max.y = (f32)((f64)camera->frustum_pts[0].y + cull_radius_y);

    Math_Calc_0054(&camera->body_quat, &camera->body_rot_mtx);
    Math_Update_0040(&camera->yaw_rot_mtx, AiCamera_FloatToBits(camera->resolved_yaw));

    if (gMissionState_0694 != 0) {
        f32 screen_aspect = (f32)(screen_w_slot->value / screen_h_slot->value);

        guRotate(&persp_mtx,
                 &camera->view_persp_norm,
                 AI_CAM_AUX_FOV_DEG,
                 screen_aspect,
                 AI_CAM_NEAR_CLIP,
                 AI_CAM_AUX_FAR_CLIP,
                 1.0f);
        Math_Calc_0020(&view_mtx);
        CoreCtx_Calc_0024(&scratch_mtx, &view_mtx, &persp_mtx);
        Math_Calc_0028(&mirror_x_mtx,
                       AiCamera_FloatToBits(-1.0f),
                       AiCamera_FloatToBits(1.0f),
                       AiCamera_FloatToBits(1.0f));
        CoreCtx_Calc_0024(&aux_proj_mtx, &scratch_mtx, &mirror_x_mtx);
        Math_Calc_0021(&aux_proj_mtx);
        CoreCtx_Calc_0025(&aux_proj_mtx, &camera->aux_proj_mtx[frame_buf_slot->value]);
    }

    CoreCmd_Update_0001(camera->cmd_state_5f0, camera);
    MissionScript_Update_0029(camera->script_state_554);

    if (CoreCmd_Calc_0019() != 0) {
        camera->sector = (AiCameraSector *)(uintptr_t)WorldGrid_Update_0018(gSceneRegistry, &camera->pos);
    }

    sector = camera->sector;
    camera->ground_surface_id = default_surface_slot->value;
    if ((sector != NULL) && (CoreCmd_Calc_0019() == 0)) {
        f32 floor_y = ActorFx_Update_0027(sector, camera->pos.x, camera->pos.z);
        f32 clearance = ((camera->pos.y + camera->eye_height) - floor_y) * AI_CAM_SURFACE_CLEARANCE_SCALE;

        if ((clearance < AI_CAM_SURFACE_CLEARANCE_MAX) &&
            (clearance > AI_CAM_SURFACE_CLEARANCE_MIN)) {
            camera->ground_surface_id = sector->surface_type;
        }
    }

    if (CoreCmd_Calc_0019() != 0) {
        camera->ground_surface_id = default_surface_slot->value;
    }

    if (camera->zoom_blend > 0.0f) {
        camera->ground_surface_id = default_surface_slot->value;
    }
}
