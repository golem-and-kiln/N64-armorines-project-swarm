/* Actor pose ground-height, sector resource, and surface normal/bounds queries. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/pose_ground_sector_bounds.h"

#define ANIM_POSE_ACTIVE_TYPE 1U
#define ANIM_POSE_FLAG_GROUND_SKIP 0x00001000U
#define ANIM_POSE_FLAG_LINKED_POSE 0x00300000U
#define ANIM_POSE_SEC_FLAG_MASK_C0000 0x000C0000U
#define ANIM_POSE_SEC_FLAG_BIT_40000 0x00040000U
#define ANIM_POSE_SECTOR_FLAG_ACTIVE 0x0001U
#define ANIM_POSE_GROUND_TOLERANCE_A 0.5119999885559082
#define ANIM_POSE_GROUND_TOLERANCE_B 0.4
#define ANIM_POSE_SCRATCH_BUF_SIZE 0xF0

f32 AnimPose_Calc_0161(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc;

    if (actor->active_type == ANIM_POSE_ACTIVE_TYPE) {
        return actor->aim_height_offset_60;
    }

    desc = actor->desc;
    if (desc->kind != 0) {
        return 0.0f;
    }
    return desc->param_30;
}

f32 AnimPose_Update_0162(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = actor->desc;

    switch (desc->kind) {
        case 11:
            if (actor->active_type == ANIM_POSE_ACTIVE_TYPE &&
                (actor->status_flags & ANIM_POSE_FLAG_LINKED_POSE) != 0U &&
                actor->detail->linked_pose != NULL) {
                return AnimPose_Update_0162(actor->detail->linked_pose);
            }
            return desc->param_2c;
        case 1:
        case 4:
            return desc->param_2c;
        case 5:
            return desc->payload_18.float_18;
        default:
            return 0.0f;
    }
}

f32 AnimPose_Calc_0163(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = actor->desc;

    if (desc->kind != 1) {
        return 0.0f;
    }
    return desc->param_3c;
}

void AnimPose_Update_0164(void *actor_raw, void *in_pos_raw, void *out_pos_raw) {
    const Vec3f *in_pos = in_pos_raw;
    Vec3f *out_pos = out_pos_raw;
    void *hit_sector = NULL;

    AnimPose_Update_0171(actor_raw, in_pos->x, 0.0f, in_pos->z, out_pos_raw, &hit_sector, 0, 0);
    out_pos->y = ActorFx_Update_0027(hit_sector, out_pos->x, out_pos->z);
}

s32 AnimPose_Update_0165(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    f32 ground_y;

    if (actor->active_type == ANIM_POSE_ACTIVE_TYPE) {
        if ((actor->status_flags & ANIM_POSE_FLAG_GROUND_SKIP) != 0U) {
            return 1;
        }
        if ((actor->flags_150 & ANIM_POSE_SEC_FLAG_MASK_C0000) != 0U &&
            (actor->flags_150 & ANIM_POSE_SEC_FLAG_BIT_40000) == 0U) {
            return 1;
        }
    }

    ground_y = AnimPose_Update_0123(actor_raw);
    if ((f64)(actor->pos_y - ground_y) <= ANIM_POSE_GROUND_TOLERANCE_A) {
        return 1;
    }
    return 0;
}

f32 AnimPose_Update_0166(void *actor_raw, f32 pos_x, f32 pos_z) {
    const AnimPoseActor *actor = actor_raw;

    if (actor->active_type == ANIM_POSE_ACTIVE_TYPE) {
        const AnimPoseDesc *desc = actor->desc;
        if (desc->kind == 2) {
            u16 mode = desc->payload_18.mode.mode_18;
            if (mode != 0U) {
                if (mode < 3U) {
                    return WorldEvt_Update_0009(actor_raw, pos_x, pos_z);
                }
            } else if (actor->sector != NULL) {
                return ActorFx_Update_0027(actor->sector, pos_x, pos_z);
            }
        }
    }
    return actor->pos_y;
}

f32 AnimPose_Update_0167(void *actor_raw, void *offset_raw) {
    const AnimPoseActor *actor = actor_raw;
    const Vec3f *offset = offset_raw;
    f32 query_x;
    f32 query_z;

    if (actor->sector == NULL) {
        return actor->pos_y;
    }

    if (offset == NULL) {
        query_x = actor->pos_x;
        query_z = actor->pos_z;
    } else {
        query_x = actor->pos_x + offset->x;
        query_z = actor->pos_z + offset->z;
    }
    return ActorFx_Update_0027(actor->sector, query_x, query_z);
}

void AnimPose_Update_0168(void *actor_raw, void *out_pos_raw) {
    AnimPoseActor *actor = actor_raw;
    Vec3f *out_pos = out_pos_raw;

    if (actor->active_type == ANIM_POSE_ACTIVE_TYPE) {
        AnimPoseWorldEvtResult evt_result;
        WorldEvt_Update_0029(actor_raw, &actor->flags_150, &evt_result);
        *out_pos = evt_result.pos;
        return;
    }

    out_pos->x = 0.0f;
    out_pos->y = 0.0f;
    out_pos->z = 0.0f;
}

f32 AnimPose_Update_0169(void *actor_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseWorldEvtResult evt_result;

    if (actor->active_type != ANIM_POSE_ACTIVE_TYPE) {
        return 0.0f;
    }
    WorldEvt_Update_0029(actor_raw, &actor->flags_150, &evt_result);
    return evt_result.result_38;
}

s32 AnimPose_Update_0170(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    f32 ground_y;

    if (actor->active_type == ANIM_POSE_ACTIVE_TYPE &&
        (actor->status_flags & ANIM_POSE_FLAG_GROUND_SKIP) != 0U) {
        return 1;
    }

    if (actor->sector == NULL) {
        ground_y = actor->pos_y;
    } else {
        ground_y = ActorFx_Update_0027(actor->sector, actor->pos_x, actor->pos_z);
    }

    if ((f64)(actor->pos_y - ground_y) <= ANIM_POSE_GROUND_TOLERANCE_B) {
        return 1;
    }
    return 0;
}

void AnimPose_Update_0171(void *actor_raw, f32 target_x, f32 target_y, f32 target_z,
                          void *out_pos_raw, void *out_sector_raw, s32 flag_a, s32 flag_b) {
    AnimPoseActor *actor = actor_raw;
    Vec3f *out_pos = out_pos_raw;
    void **out_sector = out_sector_raw;
    u8 scratch_buf[ANIM_POSE_SCRATCH_BUF_SIZE];
    u8 saved_active_type = actor->active_type;
    u8 saved_b1 = actor->header_sub_bytes_01[0];
    u8 saved_b2 = actor->header_sub_bytes_01[1];
    u8 saved_b3 = actor->header_sub_bytes_01[2];
    f32 saved_x = actor->pos_x;
    f32 saved_y = actor->pos_y;
    f32 saved_z = actor->pos_z;
    AnimPoseSector *saved_sector = actor->sector;
    AnimPoseDesc *saved_desc = actor->desc;
    s32 saved_anim_state = gAnimState_0031;
    s8 saved_state_33 = (s8)gAnimState_0033[0];
    s8 saved_state_32 = gAnimState_0032;
    Vec3f result_pos;
    void *result_sector;

    gAnimState_0031 = (s32)(uintptr_t)scratch_buf;
    gAnimState_0033[0] = (u8)(s8)flag_a;
    gAnimState_0032 = (s8)flag_b;

    RenderFx_Update_0078(actor_raw, target_x, target_y, target_z, &gRenderState_0084);

    gAnimState_0031 = saved_anim_state;
    actor->pos_y = target_y;
    result_pos.x = actor->pos_x;
    result_pos.y = target_y;
    result_pos.z = actor->pos_z;
    result_sector = actor->sector;

    actor->active_type = saved_active_type;
    actor->header_sub_bytes_01[0] = saved_b1;
    actor->header_sub_bytes_01[1] = saved_b2;
    actor->header_sub_bytes_01[2] = saved_b3;
    actor->pos_x = saved_x;
    actor->pos_y = saved_y;
    actor->pos_z = saved_z;
    actor->sector = saved_sector;
    actor->desc = saved_desc;

    *out_pos = result_pos;
    *out_sector = result_sector;

    gAnimState_0033[0] = (u8)saved_state_33;
    gAnimState_0032 = saved_state_32;
}

void *SwarmAnimHandle_QueryResource(const SwarmAnimHandle *handle) {
    if (handle->resource_ptr == NULL) {
        return NULL;
    }
    return RenderSet_Update_0012(gSceneRegistry, handle->resource_ptr);
}

f32 AnimPose_Update_0172(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    AnimPoseSector *sector = actor->sector;
    void *res_raw;
    const AnimPoseSceneResource *res;

    if (sector != NULL && (sector->flags_02 & ANIM_POSE_SECTOR_FLAG_ACTIVE) != 0U) {
        res_raw = RenderSet_Update_0012(gSceneRegistry, sector);
        if (res_raw != NULL) {
            res = res_raw;
            return res->surface_height;
        }
    }
    return 0.0f;
}

f32 AnimPose_Update_0173(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    AnimPoseSector *sector = actor->sector;
    void *res_raw;
    const AnimPoseSceneResource *res;
    f32 height;

    if (sector == NULL || (sector->flags_02 & ANIM_POSE_SECTOR_FLAG_ACTIVE) == 0U) {
        return 0.0f;
    }

    res_raw = RenderSet_Update_0012(gSceneRegistry, sector);
    if (res_raw == NULL) {
        return 0.0f;
    }

    res = res_raw;
    height = res->surface_height;
    if (actor->active_type == ANIM_POSE_ACTIVE_TYPE &&
        (actor->status_flags & ANIM_POSE_FLAG_LINKED_POSE) != 0U) {
        height -= actor->detail->sub_574->height_offset;
    }
    return height;
}

f32 AnimPose_Calc_0174(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseSector *sector = actor->sector;
    f32 y_a = sector->vert_a->y;
    f32 y_b = sector->vert_b->y;
    f32 y_c = sector->vert_c->y;
    f32 max_y = y_b;

    if (!(y_a <= max_y)) {
        max_y = y_a;
    }
    if (!(max_y <= y_c)) {
        return max_y - actor->pos_y;
    }
    return y_c - actor->pos_y;
}

f32 AnimPose_Calc_0175(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseSector *sector = actor->sector;
    f32 y_a = sector->vert_a->y;
    f32 y_b = sector->vert_b->y;
    f32 y_c = sector->vert_c->y;
    f32 min_y = y_b;

    if (!(min_y <= y_a)) {
        min_y = y_a;
    }
    if (!(y_c <= min_y)) {
        return actor->pos_y - min_y;
    }
    return actor->pos_y - y_c;
}
