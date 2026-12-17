/* 3D vector norms, affine/perspective transforms, and rotation/basis matrix builders. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"

#define MATH_HALF_PI 1.5707963705062866f
#define MATH_MTX_CLAMP_LIMIT 32767.0
#define MATH_MTX_CLAMP_LIMIT_F 32767.0f
#define MATH_BASIS_VERTICAL_DOT 0.9900000095367432f

static f32 Math_BitsToF32(s32 bits) {
    union {
        s32 bits;
        f32 value;
    } conv;

    conv.bits = bits;
    return conv.value;
}

static void Math_TransformVec3fAffine(const Matrix4f *mtx, const Vec3f *src, Vec3f *dst) {
    f32 x = src->x;
    f32 y = src->y;
    f32 z = src->z;

    dst->x = (mtx->m[0][0] * x) + (mtx->m[1][0] * y) + (mtx->m[2][0] * z) + mtx->m[3][0];
    dst->y = (mtx->m[0][1] * x) + (mtx->m[1][1] * y) + (mtx->m[2][1] * z) + mtx->m[3][1];
    dst->z = (mtx->m[0][2] * x) + (mtx->m[1][2] * y) + (mtx->m[2][2] * z) + mtx->m[3][2];
}

f32 Math_Update_0017(void *vec_ptr) {
    const Vec3f *vec = vec_ptr;
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;
    f32 len_sq;
    f32 norm_y;

    if (y == 0.0f) {
        return 0.0f;
    }

    len_sq = (x * x) + (y * y) + (z * z);
    if (len_sq == 0.0f) {
        return 0.0f;
    }

    norm_y = y / sqrtf(len_sq);
    if ((norm_y < -1.0f) || (1.0f < norm_y)) {
        return 0.0f;
    }

    return Math_Calc_0059(norm_y) - MATH_HALF_PI;
}

f32 Math_Update_0018(void *lhs_ptr, void *rhs_ptr) {
    const Vec3f *lhs = lhs_ptr;
    const Vec3f *rhs = rhs_ptr;
    f32 dx = lhs->x - rhs->x;
    f32 dy = lhs->y - rhs->y;
    f32 dz = lhs->z - rhs->z;

    return sqrtf((dx * dx) + (dy * dy) + (dz * dz));
}

void Math_Update_0019(void *vec_ptr, f32 max_len) {
    Vec3f *vec = vec_ptr;
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;
    f32 len_sq = (x * x) + (y * y) + (z * z);

    if ((max_len * max_len) < len_sq) {
        f32 scale = max_len / sqrtf(len_sq);

        vec->x *= scale;
        vec->y *= scale;
        vec->z *= scale;
    }
}

void Math_Calc_0020(void *mtx_ptr) {
    Matrix4f *mtx = mtx_ptr;
    s32 row;
    s32 col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            mtx->m[row][col] = (row == col) ? 1.0f : 0.0f;
        }
    }
}

void Math_Calc_0021(void *mtx_ptr) {
    Matrix4f *mtx = mtx_ptr;
    s32 row;
    s32 col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            f64 elem = (f64)mtx->m[row][col];

            if (MATH_MTX_CLAMP_LIMIT < elem) {
                mtx->m[row][col] = MATH_MTX_CLAMP_LIMIT_F;
            } else if (elem < -MATH_MTX_CLAMP_LIMIT) {
                mtx->m[row][col] = -MATH_MTX_CLAMP_LIMIT_F;
            }
        }
    }
}

void Math_Calc_0022(void *mtx_ptr, void *src_ptr, void *dst_ptr) {
    const Matrix4f *mtx = mtx_ptr;
    const Vec3f *src = src_ptr;
    Vec3f *dst = dst_ptr;

    Math_TransformVec3fAffine(mtx, src, dst);
}

void Math_Calc_0023(void *mtx_ptr, void *src_ptr, void *dst_ptr, s32 count) {
    const Matrix4f *mtx = mtx_ptr;
    const Vec3f *src = src_ptr;
    Vec3f *dst = dst_ptr;
    u32 remaining = (u32)count;

    while (remaining != 0U) {
        Math_TransformVec3fAffine(mtx, src, dst);
        src++;
        dst++;
        remaining--;
    }
}

void Math_Calc_0024(void *mtx_ptr, void *src_ptr, void *dst_ptr) {
    const Matrix4f *mtx = mtx_ptr;
    const Vec3f *src = src_ptr;
    Vec3f *dst = dst_ptr;
    f32 x = src->x;
    f32 y = src->y;
    f32 z = src->z;
    f32 w;

    dst->x = (mtx->m[0][0] * x) + (mtx->m[1][0] * y) + (mtx->m[2][0] * z) + mtx->m[3][0];
    dst->y = (mtx->m[0][1] * x) + (mtx->m[1][1] * y) + (mtx->m[2][1] * z) + mtx->m[3][1];
    dst->z = (mtx->m[0][2] * x) + (mtx->m[1][2] * y) + (mtx->m[2][2] * z) + mtx->m[3][2];
    w = (mtx->m[0][3] * x) + (mtx->m[1][3] * y) + (mtx->m[2][3] * z) + mtx->m[3][3];

    if (w != 0.0f) {
        f32 inv_w = 1.0f / w;

        dst->x *= inv_w;
        dst->y *= inv_w;
        dst->z *= inv_w;
    }
}

void Math_Calc_0025(void *mtx_ptr, void *src_ptr, void *dst_ptr) {
    const Matrix4f *mtx = mtx_ptr;
    const Vec3f *src = src_ptr;
    Vec3f *dst = dst_ptr;
    f32 x = src->x;
    f32 y = src->y;
    f32 z = src->z;

    dst->x = (mtx->m[0][0] * x) + (mtx->m[1][0] * y) + (mtx->m[2][0] * z);
    dst->y = (mtx->m[0][1] * x) + (mtx->m[1][1] * y) + (mtx->m[2][1] * z);
    dst->z = (mtx->m[0][2] * x) + (mtx->m[1][2] * y) + (mtx->m[2][2] * z);
}

void Math_Calc_0026(void *mtx_ptr, void *src_ptr, void *dst_ptr) {
    const Matrix4f *mtx = mtx_ptr;
    const Vec3f *src = src_ptr;
    Vec3f *dst = dst_ptr;
    f32 x = src->x;
    f32 y = src->y;
    f32 z = src->z;

    dst->x = (mtx->m[0][0] * x) + (mtx->m[0][1] * y) + (mtx->m[0][2] * z);
    dst->y = (mtx->m[1][0] * x) + (mtx->m[1][1] * y) + (mtx->m[1][2] * z);
    dst->z = (mtx->m[2][0] * x) + (mtx->m[2][1] * y) + (mtx->m[2][2] * z);
}

/* MIPS O32 passes trailing f32 args in GP registers ($a1-$a3) when $a0 is a pointer. */
void Math_Calc_0027(void *mtx_ptr, s32 tx_bits, s32 ty_bits, s32 tz_bits) {
    Matrix4f *mtx = mtx_ptr;

    Math_Calc_0020(mtx);
    mtx->m[3][0] = Math_BitsToF32(tx_bits);
    mtx->m[3][1] = Math_BitsToF32(ty_bits);
    mtx->m[3][2] = Math_BitsToF32(tz_bits);
}

void Math_Calc_0028(void *mtx_ptr, s32 sx_bits, s32 sy_bits, s32 sz_bits) {
    Matrix4f *mtx = mtx_ptr;

    Math_Calc_0020(mtx);
    mtx->m[0][0] = Math_BitsToF32(sx_bits);
    mtx->m[1][1] = Math_BitsToF32(sy_bits);
    mtx->m[2][2] = Math_BitsToF32(sz_bits);
}

void Math_Update_0029(void *mtx_ptr, s32 angle_bits, f32 axis_x, f32 axis_y, f32 axis_z) {
    Matrix4f *mtx = mtx_ptr;
    f32 angle = Math_BitsToF32(angle_bits);
    f32 sin_a = sinf(angle);
    f32 cos_a = cosf(angle);
    f32 one_minus_c = 1.0f - cos_a;
    f32 xy_t = axis_x * axis_y * one_minus_c;
    f32 yz_t = axis_y * axis_z * one_minus_c;
    f32 zx_t = axis_z * axis_x * one_minus_c;
    f32 xs = axis_x * sin_a;
    f32 ys = axis_y * sin_a;
    f32 zs = axis_z * sin_a;
    f32 xx = axis_x * axis_x;
    f32 yy = axis_y * axis_y;
    f32 zz = axis_z * axis_z;

    mtx->m[0][0] = xx + (cos_a * (1.0f - xx));
    mtx->m[0][1] = xy_t + zs;
    mtx->m[0][2] = zx_t - ys;
    mtx->m[0][3] = 0.0f;

    mtx->m[1][0] = xy_t - zs;
    mtx->m[1][1] = yy + (cos_a * (1.0f - yy));
    mtx->m[1][2] = yz_t + xs;
    mtx->m[1][3] = 0.0f;

    mtx->m[2][0] = zx_t + ys;
    mtx->m[2][1] = yz_t - xs;
    mtx->m[2][2] = zz + (cos_a * (1.0f - zz));
    mtx->m[2][3] = 0.0f;

    mtx->m[3][0] = 0.0f;
    mtx->m[3][1] = 0.0f;
    mtx->m[3][2] = 0.0f;
    mtx->m[3][3] = 1.0f;
}

void Math_Update_0030(void *mtx_ptr, s32 rot_x_bits, s32 rot_y_bits, s32 rot_z_bits) {
    Matrix4f *mtx = mtx_ptr;
    f32 rx = Math_BitsToF32(rot_x_bits);
    f32 ry = Math_BitsToF32(rot_y_bits);
    f32 rz = Math_BitsToF32(rot_z_bits);
    f32 sx = sinf(rx);
    f32 cx = cosf(rx);
    f32 sy = sinf(ry);
    f32 cy = cosf(ry);
    f32 sz = sinf(rz);
    f32 cz = cosf(rz);
    f32 sxsy = sx * sy;
    f32 cxsy = cx * sy;

    mtx->m[0][0] = cy * cz;
    mtx->m[0][1] = cy * sz;
    mtx->m[0][2] = -sy;
    mtx->m[0][3] = 0.0f;

    mtx->m[1][0] = (sxsy * cz) - (cx * sz);
    mtx->m[1][1] = (sxsy * sz) + (cx * cz);
    mtx->m[1][2] = sx * cy;
    mtx->m[1][3] = 0.0f;

    mtx->m[2][0] = (cxsy * cz) + (sx * sz);
    mtx->m[2][1] = (cxsy * sz) - (sx * cz);
    mtx->m[2][2] = cx * cy;
    mtx->m[2][3] = 0.0f;

    mtx->m[3][0] = 0.0f;
    mtx->m[3][1] = 0.0f;
    mtx->m[3][2] = 0.0f;
    mtx->m[3][3] = 1.0f;
}

void Math_Calc_0031(void *dst_ptr, void *src_ptr) {
    Matrix4f *dst = dst_ptr;
    const Matrix4f *src = src_ptr;

    *dst = *src;
}

void Math_Update_0032(void *mtx_ptr, void *forward_ptr) {
    Matrix4f *mtx = mtx_ptr;
    const Vec3f *forward = forward_ptr;
    Vec3f world_up = { 0.0f, 1.0f, 0.0f };
    f32 forward_y = forward->y;
    s32 is_vertical;

    if (forward_y < 0.0f) {
        is_vertical = (-forward_y >= MATH_BASIS_VERTICAL_DOT);
    } else {
        is_vertical = (forward_y >= MATH_BASIS_VERTICAL_DOT);
    }

    if (is_vertical) {
        mtx->m[0][0] = 1.0f;
        mtx->m[0][1] = 0.0f;
        mtx->m[0][2] = 0.0f;
    } else {
        Math_Calc_0010(&mtx->m[0][0], &world_up, forward_ptr);
    }

    Math_Calc_0010(&mtx->m[1][0], &mtx->m[0][0], forward_ptr);

    mtx->m[2][0] = forward->x;
    mtx->m[2][1] = forward->y;
    mtx->m[2][2] = forward->z;

    mtx->m[0][3] = 0.0f;
    mtx->m[1][3] = 0.0f;
    mtx->m[2][3] = 0.0f;
    mtx->m[3][0] = 0.0f;
    mtx->m[3][1] = 0.0f;
    mtx->m[3][2] = 0.0f;
    mtx->m[3][3] = 1.0f;
}
