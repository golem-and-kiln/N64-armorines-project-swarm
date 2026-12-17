/* Core camera projection, ground-surface probing, frustum testing, and screen flash helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "camera/camera_projection_frustum.h"

#define CAMERA_AI_SPRITE_PASS       0x64
#define CAMERA_BOOT_SPRITE_MODE     0x1A
#define CAMERA_RDP_OTHERMODE_H_VAL  0xE3001201U
#define CAMERA_RDP_OTHERMODE_L_VAL  0x00002000U
#define CAMERA_SPRITE_VISIBLE_FLAG  0x00080000U
#define CAMERA_ALPHA_INV_255        0.00392156862745098

#define CAMERA_DEFAULT_SCALE        1.0f
#define CAMERA_DEFAULT_ANGLE_RAD    0.174532949924469f
#define CAMERA_SURFACE_HEIGHT_SCALE 0.09765625f
#define CAMERA_SURFACE_HEIGHT_MAX   11.0f
#define CAMERA_SURFACE_HEIGHT_MIN   5.0f

#define CAMERA_DEFAULT_NEAR_CLIP    0.20000000298023224f
#define CAMERA_DEFAULT_STEP         0.10000000149011612f
#define CAMERA_HALF_PI              1.5707964897155762f
#define CAMERA_DEFAULT_FOV_RAD      1.3089970350265503f

#define CAMERA_SHAKE_SCALE          0.1
#define CAMERA_COLOR_QUANT_MASK     0xF8U

static void Camera_ProjectWorldToScreen(CameraInstance *camera,
                                        void *world_pos,
                                        f32 *out_x,
                                        f32 *out_y) {
    void *width_raw = kAnimTable_0016;
    const s32 *screen_width = width_raw;
    void *height_raw = kAnimTable_0017;
    const s32 *screen_height = height_raw;
    Vec3f projected;
    f32 half_width;
    f32 neg_half_height;
    f32 pos_half_height;

    Math_Calc_0024(&camera->view_proj_mtx, world_pos, &projected);
    half_width = (f32)(*screen_width / 2);
    *out_x = (projected.x * half_width) + half_width;

    neg_half_height = (f32)(-(*screen_height) / 2);
    pos_half_height = (f32)(*screen_height / 2);
    *out_y = (projected.y * neg_half_height) + pos_half_height;
}

void Camera_Update_0011(void *camera_ptr) {
    CameraInstance *camera = camera_ptr;
    u32 player_mask = 8U << (u32)camera->player_index;
    CameraRdpCommand *dl_cursor;
    CameraSpriteNode *sprite;

    Ai_Update_0006(CAMERA_AI_SPRITE_PASS);
    Boot_Get_0063(CAMERA_BOOT_SPRITE_MODE);

    dl_cursor = (CameraRdpCommand *)(uintptr_t)gBootState_0044;
    dl_cursor->w0 = CAMERA_RDP_OTHERMODE_H_VAL;
    dl_cursor->w1 = CAMERA_RDP_OTHERMODE_L_VAL;
    gBootState_0044 = (u32)(uintptr_t)(dl_cursor + 1);

    sprite = (CameraSpriteNode *)(uintptr_t)gCameraState_0061;
    while (sprite != NULL) {
        if (((sprite->visibility_mask & player_mask) != 0U) &&
            ((*sprite->flags_ptr & CAMERA_SPRITE_VISIBLE_FLAG) != 0U)) {
            f32 screen_x;
            f32 screen_y;
            f32 alpha;

            Camera_ProjectWorldToScreen(camera, &sprite->pos, &screen_x, &screen_y);
            alpha = (f32)((f64)sprite->alpha_raw * CAMERA_ALPHA_INV_255);
            Camera_Update_0010(camera, screen_x, screen_y, alpha, 0, 0);
        }
        sprite = sprite->next;
    }
}

void Camera_Calc_0012(void *state_ptr) {
    CameraInitState *state = state_ptr;
    void *default_raw = kWorldTable_0028;
    const s32 *default_surface = default_raw;

    state->active = 1;
    state->yaw_bits = 0;
    state->player_index = 0;
    state->yaw_offset_bits = 0;
    state->roll_bits = 0;
    state->pos_x_bits = 0;
    state->pos_y_bits = 0;
    state->pos_z_bits = 0;
    state->eye_height = 0.0f;

    state->origin.x = 0.0f;
    state->origin.y = 0.0f;
    state->origin.z = 0.0f;
    state->scale = CAMERA_DEFAULT_SCALE;
    state->sector_addr = 0;
    state->zoom_blend = 0.0f;
    state->default_angle_rad = CAMERA_DEFAULT_ANGLE_RAD;
    state->default_surface_id = *default_surface;
}

void Camera_Update_0013(void *camera_ptr,
                        s32 wobble_disabled,
                        s32 yaw_bits,
                        s32 pitch_bits,
                        f32 yaw_offset,
                        f32 roll,
                        f32 pos_x,
                        f32 pos_y,
                        f32 pos_z,
                        f32 height_offset,
                        s32 extra_quat_x_bits,
                        s32 extra_quat_y_bits,
                        s32 extra_quat_z_bits,
                        s32 extra_quat_w_bits,
                        void *sector_ptr,
                        f32 underwater_timer,
                        f32 zoom_fov) {
    CameraInstance *camera = camera_ptr;
    void *default_raw = kWorldTable_0028;
    const s32 *default_surface = default_raw;
    CameraSector *sector;
    f32 cur_x;
    f32 cur_y;
    f32 cur_z;
    f32 cur_height_offset;

    camera->wobble_disabled = wobble_disabled;
    camera->yaw_bits = yaw_bits;
    camera->pitch_bits = pitch_bits;
    camera->yaw_offset = yaw_offset;
    camera->roll = roll;
    camera->pos.x = pos_x;
    camera->pos.y = pos_y;
    camera->pos.z = pos_z;
    camera->height_offset = height_offset;
    camera->extra_quat_x_bits = extra_quat_x_bits;
    camera->extra_quat_y_bits = extra_quat_y_bits;
    camera->extra_quat_z_bits = extra_quat_z_bits;
    camera->extra_quat_w_bits = extra_quat_w_bits;
    camera->sector = sector_ptr;
    camera->underwater_timer = underwater_timer;
    camera->zoom_fov = zoom_fov;

    if (CoreCmd_Calc_0019() != 0) {
        camera->sector = (CameraSector *)(uintptr_t)WorldGrid_Update_0018(gSceneRegistry, &camera->pos);
    }

    sector = camera->sector;
    cur_x = camera->pos.x;
    cur_y = camera->pos.y;
    cur_z = camera->pos.z;
    cur_height_offset = camera->height_offset;
    camera->ground_surface_id = *default_surface;

    if ((sector != NULL) && (CoreCmd_Calc_0019() == 0)) {
        f32 floor_y = ActorFx_Update_0027(sector, cur_x, cur_z);
        f32 clearance = ((cur_y + cur_height_offset) - floor_y) * CAMERA_SURFACE_HEIGHT_SCALE;

        if ((clearance < CAMERA_SURFACE_HEIGHT_MAX) && (CAMERA_SURFACE_HEIGHT_MIN < clearance)) {
            camera->ground_surface_id = sector->surface_type;
        }
    }

    if (CoreCmd_Calc_0019() != 0) {
        camera->ground_surface_id = *default_surface;
    }

    if (camera->underwater_timer > 0.0f) {
        camera->ground_surface_id = *default_surface;
    }
}

void Camera_Get_0014(void *out_pos_ptr, void *camera_ptr) {
    Vec3f *out_pos = out_pos_ptr;
    const CameraInstance *camera = camera_ptr;

    out_pos->x = camera->world_pos.x;
    out_pos->y = camera->world_pos.y;
    out_pos->z = camera->world_pos.z;
}

void Camera_Get_0015(void *camera_ptr, s16 mode_id) {
    CameraInstance *camera = camera_ptr;
    void *table_raw = kCameraTable_0006;
    const CameraModeEntry *mode_table = table_raw;
    CameraModeEnterFn on_enter;

    camera->mode_id = mode_id;
    camera->mode_state = 0;
    camera->mode_substate = 0;
    camera->mode_timer = 0;

    on_enter = mode_table[camera->mode_id].on_enter;
    if (on_enter != NULL) {
        on_enter(camera);
    }
}

void Camera_Calc_0016(void *camera_ptr) {
    CameraInstance *camera = camera_ptr;

    camera->wobble_phase_x = 0;
    camera->wobble_phase_y = 0;
    camera->near_clip = CAMERA_DEFAULT_NEAR_CLIP;
    camera->wobble_amp_y = CAMERA_DEFAULT_STEP;
    camera->pitch_limit_rad = CAMERA_HALF_PI;
    camera->fov_y_rad = CAMERA_DEFAULT_FOV_RAD;
}

void Camera_Update_0017(void *camera_ptr) {
    CameraInstance *camera = camera_ptr;

    Ai_Calc_0053(camera);
    if (camera->flash_state != 0) {
        f32 left = camera->viewport_x;
        f32 top = camera->viewport_y;

        CoreCmd_Update_0109(gWorldState_0081,
                            camera->flash_rgba,
                            (s32)left,
                            (s32)top,
                            (s32)(left + camera->viewport_w),
                            (s32)(top + camera->viewport_h));
    }
}

void Camera_Stub_0018(void *camera_ptr, s8 flash_alpha, s8 flash_decay_rate) {
    CameraInstance *camera = camera_ptr;

    camera->flash_alpha = flash_alpha;
    camera->flash_decay_rate = flash_decay_rate;
}

void Camera_Get_0019(void *camera_ptr,
                     s8 target_alpha,
                     s8 red,
                     s8 green,
                     s32 blue,
                     s32 fade_in_dur,
                     s32 hold_dur,
                     s32 fade_out_dur) {
    CameraInstance *camera = camera_ptr;

    camera->flash_target_alpha = target_alpha;
    camera->flash_rgba[0] = (u8)red;
    camera->flash_rgba[1] = (u8)green;
    camera->flash_rgba[3] = 0U;
    camera->flash_timer = 0;
    camera->flash_state = 1;
    camera->flash_rgba[2] = (u8)blue;
    camera->flash_fade_in_dur = (s8)fade_in_dur;
    camera->flash_hold_dur = (s8)hold_dur;
    camera->flash_fade_out_dur = (s8)fade_out_dur;
}

void Camera_Get_0020(void *camera_ptr, void *out_r_ptr, void *out_g_ptr, void *out_b_ptr) {
    const CameraInstance *camera = camera_ptr;
    u8 *out_r = out_r_ptr;
    u8 *out_g = out_g_ptr;
    u8 *out_b = out_b_ptr;

    *out_r = camera->tint_r & CAMERA_COLOR_QUANT_MASK;
    *out_g = camera->tint_g & CAMERA_COLOR_QUANT_MASK;
    *out_b = camera->tint_b & CAMERA_COLOR_QUANT_MASK;
}

void Camera_Update_0021(void *camera_ptr, void *world_pos, void *out_x_ptr, void *out_y_ptr) {
    CameraInstance *camera = camera_ptr;
    f32 *out_x = out_x_ptr;
    f32 *out_y = out_y_ptr;

    Camera_ProjectWorldToScreen(camera, world_pos, out_x, out_y);
}

s32 Camera_Get_0022(s32 camera_key) {
    void *actor_head_raw = gAnimState_0048;
    const u32 *actor_head_slot = actor_head_raw;
    CameraActorNode *actor = (CameraActorNode *)(uintptr_t)(*actor_head_slot);

    while (actor != NULL) {
        if (actor->camera_key == camera_key) {
            return (s32)(uintptr_t)actor;
        }
        actor = actor->next;
    }
    return 0;
}

void Camera_Calc_0023(void *camera_ptr,
                      f32 amp_x,
                      f32 amp_y,
                      f32 amp_z,
                      f32 duration,
                      s32 shake_mode,
                      s32 origin_x_bits,
                      s32 origin_y_bits,
                      s32 origin_z_bits) {
    CameraInstance *camera = camera_ptr;

    camera->shake_origin_x_bits = origin_x_bits;
    camera->shake_origin_y_bits = origin_y_bits;
    camera->shake_origin_z_bits = origin_z_bits;
    camera->shake_duration = duration;
    camera->shake_mode_x = shake_mode;
    camera->shake_mode_y = shake_mode;
    camera->shake_mode_z = shake_mode;
    camera->shake_amp_x = (f32)((f64)amp_x * CAMERA_SHAKE_SCALE);
    camera->shake_amp_y = (f32)((f64)amp_y * CAMERA_SHAKE_SCALE);
    camera->shake_amp_z = (f32)((f64)amp_z * CAMERA_SHAKE_SCALE);
}

s32 Camera_Update_0024(void *camera_ptr, f32 pos_x, f32 pos_y, f32 pos_z) {
    CameraInstance *camera = camera_ptr;
    Vec3f point;

    point.x = pos_x;
    point.y = pos_y;
    point.z = pos_z;
    return Hud_Calc_0004(camera->frustum_planes, &point);
}

void Camera_Calc_0025(void *camera_ptr) {
    CameraInstance *camera = camera_ptr;

    camera->cam_param_f4 = 0;
    camera->cam_param_f8 = 0;
    camera->cam_param_fc = 0;
    camera->cam_param_100 = 0;
    camera->cam_param_104 = 0;
    camera->cam_param_110 = 0;
    camera->scale_x = CAMERA_DEFAULT_SCALE;
    camera->scale_y = CAMERA_DEFAULT_SCALE;
}

void Camera_Stub_0026(void) {
}
