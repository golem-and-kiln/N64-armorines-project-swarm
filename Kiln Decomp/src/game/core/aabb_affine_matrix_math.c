/* Resource offset-table cache touch, AABB matrix transform, 4x4 affine/full matrix math, and fixed-point conversion. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/aabb_affine_matrix_math.h"

#define CORE_FIXED16_SCALE    65536.0f
#define CORE_FIXED16_SIGN_MAX 2147483648.0f

static u32 CoreCtx_FloatToFixed16(f32 value) {
    f32 scaled = value * CORE_FIXED16_SCALE;

    if (scaled >= CORE_FIXED16_SIGN_MAX) {
        return (u32)(s32)(scaled - CORE_FIXED16_SIGN_MAX) | 0x80000000U;
    }
    return (u32)(s32)scaled;
}

s32 CoreCtx_Update_0020(void *table_handle) {
    const CoreOffsetTableHandle *handle = table_handle;
    SwarmOffsetTable *group_list = SwarmOffsetTable_GetEntry(handle->root_table, 2);
    s32 group_count = (s32)group_list->count;
    s32 group_idx;

    for (group_idx = 0; group_idx < group_count; group_idx++) {
        SwarmOffsetTable *sub_list = SwarmOffsetTable_GetEntry(group_list, group_idx);
        s32 item_count = (s32)sub_list->count;
        s32 item_idx;

        for (item_idx = 0; item_idx < item_count; item_idx++) {
            SwarmOffsetTable *item_table = SwarmOffsetTable_GetEntry(sub_list, item_idx);
            const CoreCacheEntryHeader *header = SwarmOffsetTable_GetEntry(item_table, 0);

            if (header->cache_key != 0U) {
                Boot_Update_0024(header->cache_key);
            }
        }
    }

    return 0;
}

void CoreCtx_Calc_0021(void *transform_mtx, void *src_bounds, void *dst_bounds) {
    const Matrix4f *mtx = transform_mtx;
    const BBox3f *src = src_bounds;
    BBox3f *dst = dst_bounds;
    f32 src_min[3];
    f32 src_max[3];
    f32 out_min[3];
    f32 out_max[3];
    s32 col;

    src_min[0] = src->min.x;
    src_min[1] = src->min.y;
    src_min[2] = src->min.z;
    src_max[0] = src->max.x;
    src_max[1] = src->max.y;
    src_max[2] = src->max.z;

    out_min[0] = mtx->m[3][0];
    out_min[1] = mtx->m[3][1];
    out_min[2] = mtx->m[3][2];
    out_max[0] = mtx->m[3][0];
    out_max[1] = mtx->m[3][1];
    out_max[2] = mtx->m[3][2];

    for (col = 0; col < 3; col++) {
        s32 row;

        for (row = 0; row < 3; row++) {
            f32 coeff = mtx->m[row][col];
            f32 min_term = coeff * src_min[row];
            f32 max_term = coeff * src_max[row];

            if (min_term < max_term) {
                out_min[col] += min_term;
                out_max[col] += max_term;
            } else {
                out_min[col] += max_term;
                out_max[col] += min_term;
            }
        }
    }

    dst->min.x = out_min[0];
    dst->min.y = out_min[1];
    dst->min.z = out_min[2];
    dst->max.x = out_max[0];
    dst->max.y = out_max[1];
    dst->max.z = out_max[2];
}

void CoreCtx_Calc_0022(void *dst_mtx, void *src_mtx) {
    Matrix4f *dst = dst_mtx;
    const Matrix4f *src = src_mtx;
    Matrix4f inv;
    f32 m00 = src->m[0][0];
    f32 m01 = src->m[0][1];
    f32 m02 = src->m[0][2];
    f32 m10 = src->m[1][0];
    f32 m11 = src->m[1][1];
    f32 m12 = src->m[1][2];
    f32 m20 = src->m[2][0];
    f32 m21 = src->m[2][1];
    f32 m22 = src->m[2][2];
    f32 m30 = src->m[3][0];
    f32 m31 = src->m[3][1];
    f32 m32 = src->m[3][2];
    f32 det;
    f32 inv_det;

    det = ((((m00 * m11 * m22) - (m00 * m21 * m12)) - (m10 * m01 * m22))
        + (m10 * m21 * m02) + (m20 * m01 * m12)) - (m20 * m11 * m02);
    if (det == 0.0f) {
        *dst = *src;
        return;
    }

    inv_det = 1.0f / det;

    inv.m[0][0] = ((m11 * m22) - (m21 * m12)) * inv_det;
    inv.m[0][1] = ((m21 * m02) - (m01 * m22)) * inv_det;
    inv.m[0][2] = ((m01 * m12) - (m11 * m02)) * inv_det;
    inv.m[0][3] = 0.0f;

    inv.m[1][0] = ((-m10 * m22) + (m20 * m12)) * inv_det;
    inv.m[1][1] = ((m00 * m22) - (m20 * m02)) * inv_det;
    inv.m[1][2] = ((m10 * m02) - (m00 * m12)) * inv_det;
    inv.m[1][3] = 0.0f;

    inv.m[2][0] = -((-m10 * m21) + (m20 * m11)) * inv_det;
    inv.m[2][1] = ((-m00 * m21) + (m20 * m01)) * inv_det;
    inv.m[2][2] = -((-m00 * m11) + (m10 * m01)) * inv_det;
    inv.m[2][3] = 0.0f;

    inv.m[3][0] = (((((-m10 * m21 * m32) + (m10 * m22 * m31)) + (m20 * m11 * m32))
        - (m20 * m12 * m31) - (m30 * m11 * m22)) + (m30 * m21 * m12)) * inv_det;
    inv.m[3][1] = (((((m00 * m21 * m32) - (m00 * m22 * m31)) - (m20 * m01 * m32))
        + (m20 * m02 * m31) + (m30 * m01 * m22)) - (m30 * m21 * m02)) * inv_det;
    inv.m[3][2] = ((m30 * m11 * m02)
        - ((((m00 * m11 * m32) - (m00 * m12 * m31)) - (m10 * m01 * m32))
            + (m10 * m02 * m31) + (m30 * m01 * m12))) * inv_det;
    inv.m[3][3] = 1.0f;

    *dst = inv;
}

void CoreCtx_Calc_0023(void *dst_mtx, void *lhs_mtx, void *rhs_mtx) {
    Matrix4f *dst = dst_mtx;
    const Matrix4f *lhs = lhs_mtx;
    const Matrix4f *rhs = rhs_mtx;
    Matrix4f product;
    s32 row;
    s32 col;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            product.m[row][col] = (lhs->m[row][0] * rhs->m[0][col])
                + (lhs->m[row][1] * rhs->m[1][col])
                + (lhs->m[row][2] * rhs->m[2][col]);
        }
        product.m[row][3] = 0.0f;
    }

    for (col = 0; col < 3; col++) {
        product.m[3][col] = (lhs->m[3][0] * rhs->m[0][col])
            + (lhs->m[3][1] * rhs->m[1][col])
            + (lhs->m[3][2] * rhs->m[2][col])
            + rhs->m[3][col];
    }
    product.m[3][3] = 1.0f;

    *dst = product;
}

void CoreCtx_Calc_0024(void *dst_mtx, void *lhs_mtx, void *rhs_mtx) {
    Matrix4f *dst = dst_mtx;
    const Matrix4f *lhs = lhs_mtx;
    const Matrix4f *rhs = rhs_mtx;
    Matrix4f product;
    s32 row;
    s32 col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            product.m[row][col] = (lhs->m[row][0] * rhs->m[0][col])
                + (lhs->m[row][1] * rhs->m[1][col])
                + (lhs->m[row][2] * rhs->m[2][col])
                + (lhs->m[row][3] * rhs->m[3][col]);
        }
    }

    *dst = product;
}

void CoreCtx_Calc_0025(void *src_mtx, void *dst_fixed_mtx) {
    const Matrix4f *src = src_mtx;
    CoreRspFixedMtx *dst = dst_fixed_mtx;
    s32 row;

    for (row = 0; row < 4; row++) {
        u32 fixed_c0 = CoreCtx_FloatToFixed16(src->m[row][0]);
        u32 fixed_c1 = CoreCtx_FloatToFixed16(src->m[row][1]);
        u32 fixed_c2 = CoreCtx_FloatToFixed16(src->m[row][2]);
        u32 fixed_c3 = CoreCtx_FloatToFixed16(src->m[row][3]);

        dst->int_part[row * 2] = (fixed_c0 & 0xFFFF0000U) | (fixed_c1 >> 16);
        dst->frac_part[row * 2] = (fixed_c0 << 16) | (fixed_c1 & 0xFFFFU);
        dst->int_part[row * 2 + 1] = (fixed_c2 & 0xFFFF0000U) | (fixed_c3 >> 16);
        dst->frac_part[row * 2 + 1] = (fixed_c2 << 16) | (fixed_c3 & 0xFFFFU);
    }
}
