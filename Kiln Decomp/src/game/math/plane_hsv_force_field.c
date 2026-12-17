/* Vector normalization, 2D plane tests, HSV-to-RGB conversion, and spatial force/lighting field evaluation. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "math/plane_hsv_force_field.h"

#define MATH_FIELD_POS_SCALE 2.384185791015625e-05f
#define MATH_FIELD_ROT_SCALE 9.313225746154785e-09f
#define MATH_FIELD_VEL_SCALE 2.384185791015625e-05f
#define MATH_FIELD_RADIUS_SCALE 4.656612873077393e-10f
#define MATH_FIELD_FORCE_SCALE 2.3748725652694702e-06f
#define MATH_FIELD_ROT_EPSILON 0.009999999776482582f
#define MATH_FIELD_LUT_SCALE 64.0f
#define MATH_FIELD_THRESHOLD_HIGH 0.6000000238418579f
#define MATH_FIELD_THRESHOLD_MID 0.30000001192092896f
#define MATH_FIELD_THRESHOLD_LOW 0.10000000149011612f
#define MATH_LIGHT_AMBIENT_VALUE 56.000003814697266f
#define MATH_LIGHT_AMBIENT_BIAS 0.2196078598499298f
#define MATH_LIGHT_SCALE 255.0f
#define MATH_VTX_CHANNEL_MIN 0x1EU
#define MATH_VTX_CHANNEL_MAX 0xE1U
#define MATH_VTX_FLAG_SKIP 0x80U
#define MATH_VTX_FLAG_COLOR_MASK 0xFF8FU
#define MATH_VTX_FLAG_LEVEL_MASK 0xFFF3U
#define MATH_VTX_FLAG_CLEAR_MASK 0xFF83U

/* 65-entry lookup table for (i / 64)^(1/4) used by spherical field falloff. */
static const f32 s_sphere_falloff_lut[65] = {
    0.0f,         0.3535529971f, 0.4204480052f, 0.4653019905f, 0.5f,
    0.528685987f, 0.5533409715f, 0.5750820041f, 0.5946040154f, 0.6123719811f,
    0.6287170053f, 0.6438770294f, 0.6580370069f, 0.6713370085f, 0.6838909984f,
    0.6957889795f, 0.7071070075f, 0.717904985f,  0.7282379866f, 0.738147974f,
    0.7476739883f, 0.7568500042f, 0.7657039762f, 0.7742599845f, 0.7825419903f,
    0.7905690074f, 0.7983589768f, 0.8059269786f, 0.8132879734f, 0.8204550147f,
    0.8274379969f, 0.8342480063f, 0.8408960104f, 0.8473899961f, 0.8537380099f,
    0.8599479795f, 0.866024971f,  0.8719779849f, 0.8778110147f, 0.8835300207f,
    0.8891400099f, 0.8946449757f, 0.9000509977f, 0.90536201f,   0.9105799794f,
    0.9157099724f, 0.9207559824f, 0.9257199764f, 0.9306049943f, 0.9354140162f,
    0.9401509762f, 0.9448170066f, 0.9494140148f, 0.9539459944f, 0.9584149718f,
    0.9628210068f, 0.9671679735f, 0.9714570045f, 0.9756900072f, 0.9798690081f,
    0.9839950204f, 0.9880689979f, 0.9920939803f, 0.996070981f,  1.0f,
};

/* 65-entry lookup table for sqrt(i / 64) used by conical field falloff. */
static const f32 s_cone_falloff_lut[65] = {
    0.0f,          0.125f,        0.1767770052f, 0.2165060043f, 0.25f,
    0.2795090079f, 0.3061859906f, 0.3307189941f, 0.3535529971f, 0.375f,
    0.3952850103f, 0.4145779908f, 0.4330129921f, 0.4506939948f, 0.4677070081f,
    0.4841229916f, 0.5f,          0.5153880119f, 0.5303300023f, 0.5448619723f,
    0.5590170026f, 0.5728219748f, 0.5863019824f, 0.5994790196f, 0.6123719811f,
    0.625f,        0.6373770237f, 0.6495190263f, 0.6614379883f, 0.6731460094f,
    0.6846529841f, 0.6959710121f, 0.7071070075f, 0.7180699706f, 0.7288690209f,
    0.7395099998f, 0.75f,         0.7603449821f, 0.7705519795f, 0.7806249857f,
    0.7905690074f, 0.8003910184f, 0.8100929856f, 0.8196799755f, 0.8291559815f,
    0.8385249972f, 0.8477910161f, 0.8569570184f, 0.866024971f,  0.875f,
    0.8838829994f, 0.8926789761f, 0.9013879895f, 0.9100139737f, 0.9185590148f,
    0.9270250201f, 0.9354140162f, 0.9437289834f, 0.9519720078f, 0.9601430297f,
    0.9682459831f, 0.9762809873f, 0.9842510223f, 0.9921569824f, 1.0f,
};

static s32 Math_F32ToBits(f32 val) {
    s32 bits = 0;

    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static void Math_NormalizeEntityByLenSq(MathDirEntity *entity, f32 len_sq) {
    if (len_sq == 0.0f) {
        entity->norm_dir.x = 0.0f;
        entity->norm_dir.y = 0.0f;
        entity->norm_dir.z = 0.0f;
    } else {
        f32 inv_len = 1.0f / sqrtf(len_sq);

        entity->norm_dir.x = entity->dir.x * inv_len;
        entity->norm_dir.y = entity->dir.y * inv_len;
        entity->norm_dir.z = entity->dir.z * inv_len;
    }
}

static s32 Math_IsSmallAngle(f32 angle) {
    if (angle < 0.0f) {
        return (-angle <= MATH_FIELD_ROT_EPSILON);
    }
    return (angle <= MATH_FIELD_ROT_EPSILON);
}

static s32 Math_FloorF32(f32 val) {
    s32 trunc_val = (s32)val;

    if ((val < 0.0f) && ((f32)trunc_val != val)) {
        return trunc_val - 1;
    }
    return trunc_val;
}

static u8 Math_ClampVertexChannel(u8 val) {
    if (val >= MATH_VTX_CHANNEL_MAX) {
        return MATH_VTX_CHANNEL_MAX;
    }
    if (val < MATH_VTX_CHANNEL_MIN) {
        return MATH_VTX_CHANNEL_MIN;
    }
    return val;
}

void Math_Update_0065(void *p1) {
    MathDirEntity *entity = p1;
    f32 len_sq = (entity->dir.x * entity->dir.x) + (entity->dir.z * entity->dir.z);

    Math_NormalizeEntityByLenSq(entity, len_sq);
}

void Math_Update_0066(void *p1) {
    MathDirEntity *entity = p1;
    f32 len_sq = (entity->dir.x * entity->dir.x) +
                 (entity->dir.y * entity->dir.y) +
                 (entity->dir.z * entity->dir.z);

    Math_NormalizeEntityByLenSq(entity, len_sq);
}

s32 Math_Calc_0067(void *p1, void *p2, void *p3) {
    const MathPlaneEntity *plane = p1;
    const MathDirEntity *ray = p2;
    f32 *out_t = p3;
    f32 dx = ray->pos.x - plane->pos.x;
    f32 dz = ray->pos.z - plane->pos.z;
    f32 denom = (ray->dir.x * plane->normal.x) + (ray->dir.z * plane->normal.z);

    if (denom == 0.0f) {
        return 0;
    }

    *out_t = ((dx * plane->normal.x) + (dz * plane->normal.z)) / -denom;
    return 1;
}

s32 Math_Calc_0068(s32 p1, s32 p2) {
    const MathPlaneEntity *plane = (const MathPlaneEntity *)(uintptr_t)(u32)p1;
    const Vec3f *point = (const Vec3f *)(uintptr_t)(u32)p2;
    f32 dx = point->x - plane->pos.x;
    f32 dz = point->z - plane->pos.z;
    f32 dot = (plane->normal.x * dx) + (plane->normal.z * dz);

    return (dot <= 0.0f) ? 0 : 1;
}

void *Math_Calc_0069(void *out_rgb_raw, f32 hue, f32 sat, f32 val) {
    Vec3f *out_rgb = out_rgb_raw;
    f32 wrapped_hue = hue - (f32)Math_FloorF32(hue);
    f32 scaled_hue = wrapped_hue * 6.0f;
    s32 sector = Math_FloorF32(scaled_hue);
    f32 frac = scaled_hue - (f32)sector;
    f32 p = val * (1.0f - sat);
    f32 q = val * (1.0f - (sat * frac));
    f32 t = val * (1.0f - (sat * (1.0f - frac)));
    f32 r = 0.0f;
    f32 g = 0.0f;
    f32 b = 0.0f;

    switch ((u32)sector) {
    case 0U:
        r = val;
        g = t;
        b = p;
        break;
    case 1U:
        r = q;
        g = val;
        b = p;
        break;
    case 2U:
        r = p;
        g = val;
        b = t;
        break;
    case 3U:
        r = p;
        g = q;
        b = val;
        break;
    case 4U:
        r = t;
        g = p;
        b = val;
        break;
    case 5U:
        r = val;
        g = p;
        b = q;
        break;
    default:
        break;
    }

    out_rgb->x = r;
    out_rgb->y = g;
    out_rgb->z = b;
    return out_rgb;
}

void Math_Update_0070(void *p1, void *p2) {
    MathSpatialField *field = p1;
    const MathSpatialFieldDef *def = p2;
    f32 pos_x = (f32)def->pos_x * MATH_FIELD_POS_SCALE;
    f32 pos_y = (f32)def->pos_y * MATH_FIELD_POS_SCALE;
    f32 pos_z = (f32)def->pos_z * MATH_FIELD_POS_SCALE;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    Vec3f world_corners[8];
    s32 corner_idx;

    field->shape_type = def->shape_type;
    if (field->shape_type == 1U) {
        Vec3f down_axis;
        f32 box_yaw = (f32)def->rot_x * MATH_FIELD_ROT_SCALE;
        f32 box_pitch = (f32)def->rot_y * MATH_FIELD_ROT_SCALE;

        down_axis.x = 0.0f;
        down_axis.y = -1.0f;
        down_axis.z = 0.0f;
        Math_Calc_0020(&field->world_mtx);
        Math_Update_0047(&field->world_mtx, Math_F32ToBits(box_yaw));
        Math_Update_0045(&field->world_mtx, Math_F32ToBits(box_pitch));
        Math_Calc_0024(&field->world_mtx, &down_axis, &field->box_dir);
        rot_x = 0.0f;
        rot_y = 0.0f;
        rot_z = 0.0f;
    } else {
        rot_x = (f32)def->rot_x * MATH_FIELD_ROT_SCALE;
        rot_y = (f32)def->rot_y * MATH_FIELD_ROT_SCALE;
        rot_z = (f32)def->rot_z * MATH_FIELD_ROT_SCALE;
    }

    field->axis_aligned = (Math_IsSmallAngle(rot_x) &&
                           Math_IsSmallAngle(rot_y) &&
                           Math_IsSmallAngle(rot_z)) ? 1U : 0U;

    scale_x = (f32)def->scale_x * MATH_FIELD_VEL_SCALE;
    scale_y = (f32)def->scale_y * MATH_FIELD_VEL_SCALE;
    scale_z = (f32)def->scale_z * MATH_FIELD_VEL_SCALE;
    field->inner_radius = 2.0f * (f32)def->inner_radius * MATH_FIELD_RADIUS_SCALE;
    field->falloff_scale = 2.0f * (f32)def->falloff * MATH_FIELD_RADIUS_SCALE;
    field->force.x = (f32)(f64)def->force_x * MATH_FIELD_FORCE_SCALE;
    field->force.y = (f32)(f64)def->force_y * MATH_FIELD_FORCE_SCALE;
    field->force.z = (f32)(f64)def->force_z * MATH_FIELD_FORCE_SCALE;
    field->invert_flag = def->invert_flag;
    field->mode_flag = def->mode_flag;

    Math_Calc_0020(&field->world_mtx);
    Math_Calc_0038(&field->world_mtx, scale_x, scale_y, scale_z);
    Math_Update_0047(&field->world_mtx, Math_F32ToBits(rot_z));
    Math_Update_0045(&field->world_mtx, Math_F32ToBits(rot_y));
    Math_Update_0043(&field->world_mtx, Math_F32ToBits(rot_x));
    Math_Calc_0036(&field->world_mtx, pos_x, pos_y, pos_z);
    CoreCtx_Calc_0022(&field->inv_mtx, &field->world_mtx);

    for (corner_idx = 0; corner_idx < 8; corner_idx++) {
        Vec3f local_corner;

        local_corner.x = (corner_idx & 1) ? -1.0f : 1.0f;
        local_corner.y = (corner_idx & 2) ? -1.0f : 1.0f;
        local_corner.z = (corner_idx & 4) ? -1.0f : 1.0f;
        Math_Calc_0024(&field->world_mtx, &local_corner, &world_corners[corner_idx]);
    }

    ActorFx_Calc_0021(&field->bounds, 8, world_corners);
}

s32 Math_Update_0071(void *p1, f32 p2, f32 p3, f32 p4, void *p5, void *p6) {
    const MathSpatialField *field = p1;
    Vec3f *out_dir = p5;
    f32 *out_strength = p6;
    f32 dist = 0.0f;
    f32 remaining;
    f32 strength;

    if ((p2 <= -1.0f) || (p2 >= 1.0f) ||
        (p3 <= -1.0f) || (p3 >= 1.0f) ||
        (p4 <= -1.0f) || (p4 >= 1.0f)) {
        out_dir->x = 1.0f;
        out_dir->y = 0.0f;
        out_dir->z = 0.0f;
        *out_strength = 0.0f;
        return 0;
    }

    switch (field->shape_type) {
    case 0U: {
        f32 dist_sq = (p2 * p2) + (p3 * p3) + (p4 * p4);

        if (dist_sq > 1.0f) {
            out_dir->x = 1.0f;
            out_dir->y = 0.0f;
            out_dir->z = 0.0f;
            *out_strength = 0.0f;
            return 0;
        }
        dist = s_sphere_falloff_lut[(s32)(dist_sq * MATH_FIELD_LUT_SCALE)];
        break;
    }
    case 2U: {
        f32 yz_sq;

        if (p2 <= 0.0f) {
            out_dir->x = 1.0f;
            out_dir->y = 0.0f;
            out_dir->z = 0.0f;
            *out_strength = 0.0f;
            return 0;
        }
        yz_sq = (p3 * p3) + (p4 * p4);
        if (yz_sq > (p2 * p2)) {
            out_dir->x = 1.0f;
            out_dir->y = 0.0f;
            out_dir->z = 0.0f;
            *out_strength = 0.0f;
            return 0;
        }
        dist = s_cone_falloff_lut[(s32)(yz_sq * MATH_FIELD_LUT_SCALE)] / p2;
        break;
    }
    case 1U: {
        f32 ax = (p2 < 0.0f) ? -p2 : p2;
        f32 ay = (p3 < 0.0f) ? -p3 : p3;
        f32 az = (p4 < 0.0f) ? -p4 : p4;

        dist = az;
        if (ay > dist) {
            dist = ay;
        }
        if (ax > dist) {
            dist = ax;
        }
        break;
    }
    default:
        break;
    }

    remaining = 1.0f - dist;
    if (remaining < field->inner_radius) {
        strength = remaining / field->inner_radius;
    } else {
        strength = 1.0f;
    }

    if (field->shape_type == 1U) {
        *out_dir = field->box_dir;
    } else {
        out_dir->x = p2;
        out_dir->y = p3;
        out_dir->z = p4;
    }

    Math_Update_0011(out_dir);
    *out_strength = strength;
    return 1;
}

s32 Math_Update_0072(void *p1, f32 p2, f32 p3, f32 p4, f32 p5, f32 p6, f32 p7, void *p8, s32 p9, void *p10) {
    MathSpatialField *field = p1;
    const Matrix4f *inv_mtx = p8;
    Vec3f *out_force = (Vec3f *)(uintptr_t)(u32)p9;
    f32 *out_strength = p10;
    Vec3f local_pos;
    Vec3f local_dir;
    Vec3f field_dir;
    f32 strength;

    if (field->axis_aligned != 0U) {
        local_pos.x = (p2 * inv_mtx->m[0][0]) + inv_mtx->m[3][0];
        local_pos.y = (p3 * inv_mtx->m[1][1]) + inv_mtx->m[3][1];
        local_pos.z = (p4 * inv_mtx->m[2][2]) + inv_mtx->m[3][2];
        local_dir.x = p5 * inv_mtx->m[0][0];
        local_dir.y = p6 * inv_mtx->m[1][1];
        local_dir.z = p7 * inv_mtx->m[2][2];
    } else {
        Vec3f world_pos;
        Vec3f world_dir;

        world_pos.x = p2;
        world_pos.y = p3;
        world_pos.z = p4;
        world_dir.x = p5;
        world_dir.y = p6;
        world_dir.z = p7;
        Math_Calc_0022(p8, &world_pos, &local_pos);
        Math_Calc_0025(p8, &world_dir, &local_dir);
    }

    Math_Update_0011(&local_dir);

    if (Math_Update_0071(field, local_pos.x, local_pos.y, local_pos.z, &field_dir, &strength) == 0) {
        return 0;
    }

    {
        f32 facing = -((field_dir.x * local_dir.x) +
                       (field_dir.y * local_dir.y) +
                       (field_dir.z * local_dir.z));
        f32 attenuation;

        if (facing < 0.0f) {
            facing = 0.0f;
        }

        attenuation = field->falloff_scale + (facing * (1.0f - field->falloff_scale));
        strength *= attenuation;
        if (strength <= 0.0f) {
            strength = 0.0f;
        }
        if (field->invert_flag != 0U) {
            strength = -strength;
        }
        if (out_strength != NULL) {
            *out_strength = strength;
        }

        Math_Calc_0008(out_force, &field->force, strength);
    }

    return 1;
}

static void Math_SelectVertexMatrix(Matrix4f *cur_mtx, MathFixedMtx *base_mtx, u16 flags, s32 use_vertex_mtx) {
    if (use_vertex_mtx != 0) {
        CoreCtx_Calc_0028(cur_mtx, &base_mtx[(u32)flags >> 8]);
    }
}

void Math_Update_0073(void *p1, s32 p2, void *p3, s32 p4, s32 p5, s32 p6) {
    MathSpatialField * const *fields = p1;
    s32 field_count = p2;
    SwarmOffsetTable *mesh_table = p3;
    MathFixedMtx *base_mtx = (MathFixedMtx *)(uintptr_t)(u32)p4;
    Vec3f *out_forces = (Vec3f *)(uintptr_t)(u32)p5;
    s32 use_vertex_mtx = p6;
    Matrix4f cur_mtx;
    s32 active_idx = 0;
    s32 chunk_idx;
    s32 chunk_count = (s32)mesh_table->count;

    CoreCtx_Calc_0028(&cur_mtx, base_mtx);

    for (chunk_idx = 0; chunk_idx < chunk_count; chunk_idx++) {
        MathMeshChunk *chunk = SwarmOffsetTable_GetEntry(mesh_table, chunk_idx);
        s32 vtx_idx;

        for (vtx_idx = 0; vtx_idx < chunk->vertex_count; vtx_idx++) {
            MathMeshVertex *vtx = &chunk->vertices[vtx_idx];
            u16 flags = vtx->flags;
            Vec3f local_pos;
            Vec3f world_pos;
            Vec3f local_dir;
            Vec3f world_dir;
            Vec3f accum_force;
            f32 best_strength = 0.0f;
            u8 best_mode = 0U;
            u8 best_color_index = 0U;
            s32 field_idx;

            if ((flags & MATH_VTX_FLAG_SKIP) != 0U) {
                continue;
            }

            Math_SelectVertexMatrix(&cur_mtx, base_mtx, flags, use_vertex_mtx);

            local_pos.x = (f32)vtx->x;
            local_pos.y = (f32)vtx->y;
            local_pos.z = (f32)vtx->z;
            Math_Calc_0022(&cur_mtx, &local_pos, &world_pos);

            local_dir.x = (f32)vtx->attr.normal.nx;
            local_dir.y = (f32)vtx->attr.normal.ny;
            local_dir.z = (f32)vtx->attr.normal.nz;
            Math_Calc_0025(&cur_mtx, &local_dir, &world_dir);

            accum_force.x = 0.0f;
            accum_force.y = 0.0f;
            accum_force.z = 0.0f;

            for (field_idx = 0; field_idx < field_count; field_idx++) {
                MathSpatialField *field = fields[field_idx];
                Vec3f field_force;
                f32 strength;

                field_force.x = 0.0f;
                field_force.y = 0.0f;
                field_force.z = 0.0f;

                if ((world_pos.x < field->bounds.max.x) &&
                    (world_pos.y < field->bounds.max.y) &&
                    (world_pos.z < field->bounds.max.z) &&
                    (field->bounds.min.x <= world_pos.x) &&
                    (field->bounds.min.y <= world_pos.y) &&
                    (field->bounds.min.z <= world_pos.z) &&
                    (Math_Update_0072(field,
                                      world_pos.x, world_pos.y, world_pos.z,
                                      world_dir.x, world_dir.y, world_dir.z,
                                      &field->inv_mtx,
                                      (s32)(uintptr_t)&field_force,
                                      &strength) != 0)) {
                    if (field->mode_flag != 0U) {
                        best_mode = field->mode_flag;
                        best_color_index = field->color_index;
                        best_strength = strength;
                    }
                    Math_Calc_0006(&accum_force, &accum_force, &field_force);
                }
            }

            if (best_mode != 0U) {
                s32 level = 0;
                u16 updated_flags;

                if (best_strength < MATH_FIELD_THRESHOLD_HIGH) {
                    level = 1;
                }
                if (best_strength < MATH_FIELD_THRESHOLD_MID) {
                    level = 2;
                }

                if (best_mode == 1U) {
                    u32 color_bits = (u32)((((best_color_index % 7) + 1) << 4) & 0x70);
                    vtx->flags = (u16)((vtx->flags & MATH_VTX_FLAG_COLOR_MASK) | color_bits);
                } else if (best_mode == 2U) {
                    u32 cell_sum = ((u32)world_pos.x / 10U) +
                                   ((u32)world_pos.y / 10U) +
                                   ((u32)world_pos.z / 10U);
                    u32 color_bits = (((cell_sum % 7U) + 1U) << 4) & 0x70U;

                    vtx->flags = (u16)((vtx->flags & MATH_VTX_FLAG_COLOR_MASK) | color_bits);
                }

                updated_flags = (u16)((vtx->flags & MATH_VTX_FLAG_LEVEL_MASK) | (u16)(level << 2));
                vtx->flags = updated_flags;
                if (best_strength < MATH_FIELD_THRESHOLD_LOW) {
                    vtx->flags = (u16)(updated_flags & MATH_VTX_FLAG_CLEAR_MASK);
                }
            }

            out_forces[active_idx].x += accum_force.x;
            out_forces[active_idx].y += accum_force.y;
            out_forces[active_idx].z += accum_force.z;
            active_idx++;
        }
    }
}

void Math_Update_0074(void *p1, void *p2) {
    SwarmOffsetTable *mesh_table = p1;
    MathVertexColor4 *out_colors = p2;
    s32 chunk_count = (s32)mesh_table->count;
    s32 chunk_idx;
    s32 flat_idx = 0;

    for (chunk_idx = 0; chunk_idx < chunk_count; chunk_idx++) {
        const MathMeshChunk *chunk = SwarmOffsetTable_GetEntry(mesh_table, chunk_idx);
        s32 vtx_idx;

        for (vtx_idx = 0; vtx_idx < chunk->vertex_count; vtx_idx++) {
            const MathMeshVertex *vtx = &chunk->vertices[vtx_idx];

            out_colors[flat_idx].r = Math_ClampVertexChannel(vtx->attr.color.r);
            out_colors[flat_idx].g = Math_ClampVertexChannel(vtx->attr.color.g);
            out_colors[flat_idx].b = Math_ClampVertexChannel(vtx->attr.color.b);
            flat_idx++;
        }
    }
}

void Math_Update_0075(void *p1, s32 p2, s32 p3, s32 p4) {
    SwarmOffsetTable *mesh_table = p1;
    MathFixedMtx *base_mtx = (MathFixedMtx *)(uintptr_t)(u32)p2;
    Vec3f *out_colors = (Vec3f *)(uintptr_t)(u32)p3;
    s32 use_vertex_mtx = p4;
    const MathLightState *light_state = (const MathLightState *)(uintptr_t)gMathState_0004;
    Matrix4f cur_mtx;
    Vec3f light_dir;
    s32 active_idx = 0;
    s32 chunk_count;
    s32 chunk_idx;

    CoreCtx_Calc_0028(&cur_mtx, base_mtx);

    light_dir.x = (f32)light_state->dir_x;
    light_dir.y = (f32)light_state->dir_y;
    light_dir.z = (f32)light_state->dir_z;
    Math_Update_0011(&light_dir);

    chunk_count = (s32)mesh_table->count;
    for (chunk_idx = 0; chunk_idx < chunk_count; chunk_idx++) {
        const MathMeshChunk *chunk = SwarmOffsetTable_GetEntry(mesh_table, chunk_idx);
        s32 vtx_idx;

        for (vtx_idx = 0; vtx_idx < chunk->vertex_count; vtx_idx++) {
            const MathMeshVertex *vtx = &chunk->vertices[vtx_idx];
            u16 flags = vtx->flags;
            Vec3f local_dir;
            Vec3f world_dir;
            f32 dot;
            f32 light_val;

            if ((flags & MATH_VTX_FLAG_SKIP) != 0U) {
                continue;
            }

            Math_SelectVertexMatrix(&cur_mtx, base_mtx, flags, use_vertex_mtx);

            local_dir.x = (f32)vtx->attr.normal.nx;
            local_dir.y = (f32)vtx->attr.normal.ny;
            local_dir.z = (f32)vtx->attr.normal.nz;
            Math_Calc_0025(&cur_mtx, &local_dir, &world_dir);

            dot = (world_dir.x * light_dir.x) +
                  (world_dir.y * light_dir.y) +
                  (world_dir.z * light_dir.z);
            if (dot < 0.0f) {
                light_val = MATH_LIGHT_AMBIENT_VALUE;
            } else {
                light_val = (dot + MATH_LIGHT_AMBIENT_BIAS) * MATH_LIGHT_SCALE;
            }

            out_colors[active_idx].x += light_val;
            out_colors[active_idx].y += light_val;
            out_colors[active_idx].z += light_val;
            active_idx++;
        }
    }
}
