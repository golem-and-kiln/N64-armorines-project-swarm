/* Vector arithmetic, random perturbation, orientation quaternion, and yaw/projection helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"

#define MATH_PERTURB_MOD 20000
#define MATH_PERTURB_BIAS 10000
#define MATH_PERTURB_SCALE_D 0.0001
#define MATH_PERTURB_BIAS_F 10000.0f
#define MATH_PERTURB_SCALE_F 9.999999747378752e-05f
#define MATH_AXIS_ALIGN_DOT 0.9999899864196777f
#define MATH_HALF_PI_D 1.5707963267948966

static f32 Math_DotVec3f(const Vec3f *lhs, const Vec3f *rhs) {
    return (lhs->x * rhs->x) + (lhs->y * rhs->y) + (lhs->z * rhs->z);
}

static void Math_CrossVec3f(Vec3f *out_vec, const Vec3f *lhs, const Vec3f *rhs) {
    f32 x = (lhs->y * rhs->z) - (lhs->z * rhs->y);
    f32 y = (lhs->z * rhs->x) - (lhs->x * rhs->z);
    f32 z = (lhs->x * rhs->y) - (lhs->y * rhs->x);

    out_vec->x = x;
    out_vec->y = y;
    out_vec->z = z;
}

static void Math_NormalizeVec3f(Vec3f *vec) {
    f32 len = sqrtf((vec->x * vec->x) + (vec->y * vec->y) + (vec->z * vec->z));

    if (len != 0.0f) {
        f32 inv_len = 1.0f / len;

        vec->x *= inv_len;
        vec->y *= inv_len;
        vec->z *= inv_len;
    }
}

static void Math_PerturbAndLerp(Vec3f *out_vec, Vec3f *vec, const Vec3f *perturbed_in, f32 blend) {
    Vec3f perturbed = *perturbed_in;

    Math_NormalizeVec3f(&perturbed);
    Math_NormalizeVec3f(vec);
    out_vec->x = vec->x + (blend * (perturbed.x - vec->x));
    out_vec->y = vec->y + (blend * (perturbed.y - vec->y));
    out_vec->z = vec->z + (blend * (perturbed.z - vec->z));
}

static f32 Math_ClampUnitFloat(f32 value) {
    if (value > 1.0f) {
        return 1.0f;
    }
    if (value < -1.0f) {
        return -1.0f;
    }
    return value;
}

static void Math_SubtractScaledVec3f(Vec3f *out_vec, const Vec3f *vec, const Vec3f *normal, f32 scale) {
    f32 x = vec->x - (scale * normal->x);
    f32 y = vec->y - (scale * normal->y);
    f32 z = vec->z - (scale * normal->z);

    out_vec->x = x;
    out_vec->y = y;
    out_vec->z = z;
}

void Math_Update_0001(void *out_ptr, void *vec_ptr, f32 blend) {
    Vec3f *out_vec = out_ptr;
    Vec3f *vec = vec_ptr;
    s32 rand_val = Math_Update_0056();
    Vec3f perturbed;

    perturbed.x = (f32)((f64)((rand_val % MATH_PERTURB_MOD) - MATH_PERTURB_BIAS) * MATH_PERTURB_SCALE_D);
    perturbed.y = vec->y;
    perturbed.z = vec->z;
    Math_PerturbAndLerp(out_vec, vec, &perturbed, blend);
}

void Math_Update_0002(void *out_ptr, void *vec_ptr, f32 blend) {
    Vec3f *out_vec = out_ptr;
    Vec3f *vec = vec_ptr;
    s32 rand_val;
    Vec3f perturbed;

    perturbed.x = vec->x;
    rand_val = Math_Update_0056();
    perturbed.y = ((f32)(rand_val % MATH_PERTURB_MOD) - MATH_PERTURB_BIAS_F) * MATH_PERTURB_SCALE_F;
    perturbed.z = vec->z;
    Math_PerturbAndLerp(out_vec, vec, &perturbed, blend);
}

void Math_Update_0003(void *out_ptr, void *vec_ptr, f32 blend) {
    Vec3f *out_vec = out_ptr;
    Vec3f *vec = vec_ptr;
    s32 rand_val;
    Vec3f perturbed;

    perturbed.x = vec->x;
    perturbed.y = vec->y;
    rand_val = Math_Update_0056();
    perturbed.z = ((f32)(rand_val % MATH_PERTURB_MOD) - MATH_PERTURB_BIAS_F) * MATH_PERTURB_SCALE_F;
    Math_PerturbAndLerp(out_vec, vec, &perturbed, blend);
}

s32 Math_Update_0004(void *out_ptr, void *dir_ptr) {
    Quat4f *out_quat = out_ptr;
    const Vec3f *dir = dir_ptr;
    f32 len = sqrtf((dir->x * dir->x) + (dir->y * dir->y) + (dir->z * dir->z));
    Quat4f result;

    if (len == 0.0f) {
        result.x = 0.0f;
        result.y = 0.0f;
        result.z = 0.0f;
        result.w = 1.0f;
    } else {
        f32 inv_len = 1.0f / len;
        Vec3f norm;
        Vec3f ref_axis;
        f32 abs_z;

        norm.x = dir->x * inv_len;
        norm.y = dir->y * inv_len;
        norm.z = dir->z * inv_len;
        ref_axis.x = 0.0f;
        ref_axis.y = 0.0f;
        ref_axis.z = 1.0f;

        abs_z = (norm.z < 0.0f) ? -norm.z : norm.z;
        if (abs_z > MATH_AXIS_ALIGN_DOT) {
            f32 sin_zero = sinf(0.0f);

            gMathFloat_0003 = sin_zero;
            result.x = 0.0f;
            result.y = 0.0f;
            result.z = norm.z * sin_zero;
            result.w = cosf(0.0f);
        } else {
            f32 angle = Math_Calc_0059(Math_DotVec3f(&norm, &ref_axis));
            Vec3f rot_axis;
            f32 half_angle;
            f32 sin_half;

            Math_CrossVec3f(&rot_axis, &ref_axis, &norm);
            Math_NormalizeVec3f(&rot_axis);
            half_angle = angle * 0.5f;
            sin_half = sinf(half_angle);
            gMathFloat_0003 = sin_half;
            result.x = rot_axis.x * sin_half;
            result.y = rot_axis.y * sin_half;
            result.z = rot_axis.z * sin_half;
            result.w = cosf(half_angle);
        }
    }

    *out_quat = result;
    return (s32)(uintptr_t)out_ptr;
}

f32 Math_Update_0005(void *vec_ptr) {
    const Vec3f *vec = vec_ptr;
    f32 x = vec->x;
    f32 z = vec->z;
    f32 len_sq = (x * x) + (z * z);
    f32 len;
    f32 abs_x;
    f32 abs_z;

    if (len_sq == 0.0f) {
        return 0.0f;
    }

    len = sqrtf(len_sq);
    if (len == 0.0f) {
        return 0.0f;
    }

    abs_x = (x < 0.0f) ? -x : x;
    abs_z = (z < 0.0f) ? -z : z;
    if (abs_x < abs_z) {
        f32 clamped = Math_ClampUnitFloat(x / len);
        f32 acos_val = Math_Calc_0059(clamped);
        f32 signed_angle = (z < 0.0f) ? acos_val : -acos_val;

        return (f32)((f64)signed_angle - MATH_HALF_PI_D);
    } else {
        f32 clamped = Math_ClampUnitFloat(z / len);
        f32 acos_val = Math_Calc_0059(-clamped);

        return (x < 0.0f) ? acos_val : -acos_val;
    }
}

void Math_Calc_0006(void *out_ptr, void *lhs_ptr, void *rhs_ptr) {
    Vec3f *out_vec = out_ptr;
    const Vec3f *lhs = lhs_ptr;
    const Vec3f *rhs = rhs_ptr;

    out_vec->x = lhs->x + rhs->x;
    out_vec->y = lhs->y + rhs->y;
    out_vec->z = lhs->z + rhs->z;
}

void Math_Calc_0007(void *out_ptr, void *lhs_ptr, void *rhs_ptr) {
    Vec3f *out_vec = out_ptr;
    const Vec3f *lhs = lhs_ptr;
    const Vec3f *rhs = rhs_ptr;

    out_vec->x = lhs->x - rhs->x;
    out_vec->y = lhs->y - rhs->y;
    out_vec->z = lhs->z - rhs->z;
}

void Math_Calc_0008(void *out_ptr, void *src_ptr, f32 scale) {
    Vec3f *out_vec = out_ptr;
    const Vec3f *src = src_ptr;

    out_vec->x = src->x * scale;
    out_vec->y = src->y * scale;
    out_vec->z = src->z * scale;
}

void Math_Calc_0009(void *out_ptr, f32 blend, void *from_ptr, void *to_ptr) {
    Vec3f *out_vec = out_ptr;
    const Vec3f *from_vec = from_ptr;
    const Vec3f *to_vec = to_ptr;

    out_vec->x = from_vec->x + (blend * (to_vec->x - from_vec->x));
    out_vec->y = from_vec->y + (blend * (to_vec->y - from_vec->y));
    out_vec->z = from_vec->z + (blend * (to_vec->z - from_vec->z));
}

void Math_Calc_0010(void *out_ptr, void *lhs_ptr, void *rhs_ptr) {
    Vec3f *out_vec = out_ptr;
    const Vec3f *lhs = lhs_ptr;
    const Vec3f *rhs = rhs_ptr;

    Math_CrossVec3f(out_vec, lhs, rhs);
}

void Math_Update_0011(void *vec_ptr) {
    Vec3f *vec = vec_ptr;

    Math_NormalizeVec3f(vec);
}

void Math_Calc_0012(void *out_ptr, void *vec_ptr, void *normal_ptr, f32 restitution) {
    Vec3f *out_vec = out_ptr;
    const Vec3f *vec = vec_ptr;
    const Vec3f *normal = normal_ptr;
    f32 dot = Math_DotVec3f(vec, normal);
    f32 scale = (restitution * dot) + dot;

    Math_SubtractScaledVec3f(out_vec, vec, normal, scale);
}

void Math_Calc_0013(void *out_ptr, void *vec_ptr, void *normal_ptr) {
    Vec3f *out_vec = out_ptr;
    const Vec3f *vec = vec_ptr;
    const Vec3f *normal = normal_ptr;
    f32 dot = Math_DotVec3f(vec, normal);

    Math_SubtractScaledVec3f(out_vec, vec, normal, dot);
}

void *Math_Update_0014(void *out_ptr, void *vec_ptr, void *edge_a_ptr, void *edge_b_ptr) {
    Vec3f *out_vec = out_ptr;
    const Vec3f *vec = vec_ptr;
    const Vec3f *edge_a = edge_a_ptr;
    const Vec3f *edge_b = edge_b_ptr;
    Vec3f plane_normal;
    f32 proj_len;

    Math_CrossVec3f(&plane_normal, edge_a, edge_b);
    Math_NormalizeVec3f(&plane_normal);
    proj_len = Math_DotVec3f(vec, &plane_normal);
    out_vec->x = plane_normal.x * proj_len;
    out_vec->y = plane_normal.y * proj_len;
    out_vec->z = plane_normal.z * proj_len;
    return out_ptr;
}

void *Math_Update_0015(void *out_ptr, void *vec_ptr, void *normal_ptr) {
    Vec3f *out_vec = out_ptr;
    const Vec3f *vec = vec_ptr;
    const Vec3f *normal = normal_ptr;
    Vec3f rejected;
    f32 dot = Math_DotVec3f(vec, normal);
    f32 rej_len;

    Math_SubtractScaledVec3f(&rejected, vec, normal, dot);
    rej_len = sqrtf((rejected.x * rejected.x) + (rejected.y * rejected.y) + (rejected.z * rejected.z));
    if (rej_len != 0.0f) {
        f32 vec_len = sqrtf((vec->x * vec->x) + (vec->y * vec->y) + (vec->z * vec->z));
        f32 scale = vec_len / rej_len;

        rejected.x *= scale;
        rejected.y *= scale;
        rejected.z *= scale;
    }

    *out_vec = rejected;
    return out_ptr;
}

s32 Math_Update_0016(void *vec_ptr, f32 max_len) {
    Vec3f *vec = vec_ptr;
    f32 len_sq = (vec->x * vec->x) + (vec->y * vec->y) + (vec->z * vec->z);

    if ((max_len * max_len) < len_sq) {
        f32 len = sqrtf(len_sq);

        if (len != 0.0f) {
            f32 scale = max_len / len;

            vec->x *= scale;
            vec->y *= scale;
            vec->z *= scale;
            return 1;
        }
    }

    return 0;
}
