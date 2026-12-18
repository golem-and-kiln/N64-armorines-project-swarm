/* Fixed-point/float 4x4 matrix conversions, quaternion SLERP/NLERP, and random vector perturbation helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/fixed_float_mtx_slerp.h"

#define CORE_FIXED16_SCALE     65536.0f
#define CORE_FIXED16_INV_SCALE 1.52587890625e-05f
#define CORE_FIXED16_SIGN_MAX  2147483648.0f
#define CORE_NLERP_DOT_THRESH  0.7071067690849304f
#define CORE_RAND_RANGE        20000
#define CORE_RAND_BIAS         10000

static u32 CoreCtx_FloatToFixed16(f32 value) {
    f32 scaled = value * CORE_FIXED16_SCALE;

    if (scaled >= CORE_FIXED16_SIGN_MAX) {
        return (u32)(s32)(scaled - CORE_FIXED16_SIGN_MAX) | 0x80000000U;
    }
    return (u32)(s32)scaled;
}

static f32 CoreCtx_FixedHighToFloat(u32 int_word, u32 frac_word) {
    return (f32)(s32)((int_word & 0xFFFF0000U) | (frac_word >> 16)) * CORE_FIXED16_INV_SCALE;
}

static f32 CoreCtx_FixedLowToFloat(u32 int_word, u32 frac_word) {
    return (f32)(s32)((int_word << 16) | (frac_word & 0xFFFFU)) * CORE_FIXED16_INV_SCALE;
}

static f32 CoreCtx_QuatDot(const Quat4f *lhs, const Quat4f *rhs) {
    return (lhs->x * rhs->x) + (lhs->y * rhs->y) + (lhs->z * rhs->z) + (lhs->w * rhs->w);
}

static const Quat4f *CoreCtx_SelectShortestQuat(
    const Quat4f *start_quat,
    const Quat4f *end_quat,
    Quat4f *negated_buf,
    f32 *out_dot
) {
    f32 direct_dot;
    f32 negated_dot;

    negated_buf->x = -end_quat->x;
    negated_buf->y = -end_quat->y;
    negated_buf->z = -end_quat->z;
    negated_buf->w = -end_quat->w;

    direct_dot = CoreCtx_QuatDot(start_quat, end_quat);
    negated_dot = CoreCtx_QuatDot(start_quat, negated_buf);
    if (direct_dot < negated_dot) {
        *out_dot = negated_dot;
        return negated_buf;
    }

    *out_dot = direct_dot;
    return end_quat;
}

static void CoreCtx_SlerpQuatFromDot(
    Quat4f *out_quat,
    f32 alpha,
    const Quat4f *start_quat,
    const Quat4f *target_quat,
    f32 dot
) {
    f32 omega;
    f32 sin_omega;
    f32 inv_sin;
    f32 start_scale;
    f32 target_scale;

    omega = Math_Calc_0059(dot);
    sin_omega = sinf(omega);
    if (sin_omega == 0.0f) {
        out_quat->x = start_quat->x;
        out_quat->y = start_quat->y;
        out_quat->z = start_quat->z;
        out_quat->w = start_quat->w;
        return;
    }

    inv_sin = 1.0f / sin_omega;
    start_scale = sinf((1.0f - alpha) * omega) * inv_sin;
    target_scale = sinf(alpha * omega) * inv_sin;

    out_quat->x = (start_scale * start_quat->x) + (target_scale * target_quat->x);
    out_quat->y = (start_scale * start_quat->y) + (target_scale * target_quat->y);
    out_quat->z = (start_scale * start_quat->z) + (target_scale * target_quat->z);
    out_quat->w = (start_scale * start_quat->w) + (target_scale * target_quat->w);
}

static void CoreCtx_NormalizeVec3(Vec3f *vec) {
    f32 length = sqrtf((vec->x * vec->x) + (vec->y * vec->y) + (vec->z * vec->z));

    if (length != 0.0f) {
        f32 inv_length = 1.0f / length;

        vec->x *= inv_length;
        vec->y *= inv_length;
        vec->z *= inv_length;
    }
}

void CoreCtx_Calc_0026(void *src_mtx, void *dst_fixed_mtx) {
    const Matrix4f *src = src_mtx;
    CoreFixedMtx *dst = dst_fixed_mtx;
    s32 row;

    for (row = 0; row < 4; row++) {
        u32 fixed_c0 = CoreCtx_FloatToFixed16(src->m[row][0]);
        u32 fixed_c1 = CoreCtx_FloatToFixed16(src->m[row][1]);
        u32 fixed_c2 = CoreCtx_FloatToFixed16(src->m[row][2]);
        u32 col3_int = (row == 3) ? 1U : 0U;

        dst->int_part[row * 2] = (fixed_c0 & 0xFFFF0000U) | (fixed_c1 >> 16);
        dst->frac_part[row * 2] = (fixed_c0 << 16) | (fixed_c1 & 0xFFFFU);
        dst->int_part[row * 2 + 1] = (fixed_c2 & 0xFFFF0000U) | col3_int;
        dst->frac_part[row * 2 + 1] = fixed_c2 << 16;
    }
}

void CoreCtx_Calc_0027(void *dst_mtx, void *src_fixed_mtx) {
    Matrix4f *dst = dst_mtx;
    const CoreFixedMtx *src = src_fixed_mtx;
    s32 row;

    for (row = 0; row < 4; row++) {
        u32 even_int = src->int_part[row * 2];
        u32 even_frac = src->frac_part[row * 2];
        u32 odd_int = src->int_part[row * 2 + 1];
        u32 odd_frac = src->frac_part[row * 2 + 1];

        dst->m[row][0] = CoreCtx_FixedHighToFloat(even_int, even_frac);
        dst->m[row][1] = CoreCtx_FixedLowToFloat(even_int, even_frac);
        dst->m[row][2] = CoreCtx_FixedHighToFloat(odd_int, odd_frac);
        dst->m[row][3] = CoreCtx_FixedLowToFloat(odd_int, odd_frac);
    }
}

void CoreCtx_Calc_0028(void *dst_mtx, void *src_fixed_mtx) {
    Matrix4f *dst = dst_mtx;
    const CoreFixedMtx *src = src_fixed_mtx;
    s32 row;

    for (row = 0; row < 4; row++) {
        u32 even_int = src->int_part[row * 2];
        u32 even_frac = src->frac_part[row * 2];
        u32 odd_int = src->int_part[row * 2 + 1];
        u32 odd_frac = src->frac_part[row * 2 + 1];

        dst->m[row][0] = CoreCtx_FixedHighToFloat(even_int, even_frac);
        dst->m[row][1] = CoreCtx_FixedLowToFloat(even_int, even_frac);
        dst->m[row][2] = CoreCtx_FixedHighToFloat(odd_int, odd_frac);
        dst->m[row][3] = (row == 3) ? 1.0f : 0.0f;
    }
}

void CoreCtx_Update_0029(void *out_quat, f32 alpha, void *start_quat, void *end_quat) {
    Quat4f *out = out_quat;
    const Quat4f *q1 = start_quat;
    const Quat4f *q2 = end_quat;
    Quat4f negated_q2;
    f32 best_dot;
    const Quat4f *target;

    target = CoreCtx_SelectShortestQuat(q1, q2, &negated_q2, &best_dot);
    CoreCtx_SlerpQuatFromDot(out, alpha, q1, target, best_dot);
}

void CoreCtx_Update_0030(void *out_quat, f32 alpha, void *start_quat, void *end_quat) {
    Quat4f *out = out_quat;
    const Quat4f *q1 = start_quat;
    const Quat4f *q2 = end_quat;
    Quat4f negated_q2;
    f32 best_dot;
    const Quat4f *target;

    target = CoreCtx_SelectShortestQuat(q1, q2, &negated_q2, &best_dot);
    if (best_dot > CORE_NLERP_DOT_THRESH) {
        f32 length;

        out->x = q1->x + (alpha * (target->x - q1->x));
        out->y = q1->y + (alpha * (target->y - q1->y));
        out->z = q1->z + (alpha * (target->z - q1->z));
        out->w = q1->w + (alpha * (target->w - q1->w));

        length = sqrtf((out->x * out->x) + (out->y * out->y) + (out->z * out->z) + (out->w * out->w));
        if (length != 0.0f) {
            f32 inv_length = 1.0f / length;

            out->x *= inv_length;
            out->y *= inv_length;
            out->z *= inv_length;
            out->w *= inv_length;
        }
    } else {
        CoreCtx_SlerpQuatFromDot(out, alpha, q1, target, best_dot);
    }
}

void CoreCtx_Update_0031(void *out_vec, void *dir_vec, f32 alpha) {
    Vec3f *out = out_vec;
    Vec3f *dir = dir_vec;
    Vec3f rand_vec;
    Vec3f blended;

    rand_vec.x = (f32)((Math_Update_0056() % CORE_RAND_RANGE) - CORE_RAND_BIAS);
    rand_vec.y = (f32)((Math_Update_0056() % CORE_RAND_RANGE) - CORE_RAND_BIAS);
    rand_vec.z = (f32)((Math_Update_0056() % CORE_RAND_RANGE) - CORE_RAND_BIAS);

    CoreCtx_NormalizeVec3(&rand_vec);
    CoreCtx_NormalizeVec3(dir);

    blended.x = dir->x + (alpha * (rand_vec.x - dir->x));
    blended.y = dir->y + (alpha * (rand_vec.y - dir->y));
    blended.z = dir->z + (alpha * (rand_vec.z - dir->z));

    *out = blended;
}
