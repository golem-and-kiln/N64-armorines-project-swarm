/* Row-major 4x4 matrix translation, scaling, and axis rotation utilities. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"

/* Reinterpret a 32-bit O32 register argument carrying an IEEE-754 float bit pattern. */
static f32 Math_FloatFromBits(s32 angle_bits) {
    f32 angle = 0.0f;

    memcpy(&angle, &angle_bits, sizeof(angle));
    return angle;
}

static f32 Math_RowLength(const Matrix4f *mat, s32 row) {
    f32 x = mat->m[row][0];
    f32 y = mat->m[row][1];
    f32 z = mat->m[row][2];

    return sqrtf((x * x) + (y * y) + (z * z));
}

static void Math_InitAxisRotation(Matrix4f *mat, s32 angle_bits, s32 axis_a, s32 axis_b) {
    f32 angle = Math_FloatFromBits(angle_bits);
    f32 sin_val = sinf(angle);
    f32 cos_val = cosf(angle);
    s32 row;
    s32 col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            mat->m[row][col] = (row == col) ? 1.0f : 0.0f;
        }
    }

    mat->m[axis_a][axis_a] = cos_val;
    mat->m[axis_a][axis_b] = sin_val;
    mat->m[axis_b][axis_a] = -sin_val;
    mat->m[axis_b][axis_b] = cos_val;
}

static void Math_RotateMatrixRows(Matrix4f *mat, s32 angle_bits, s32 row_a, s32 row_b) {
    f32 angle = Math_FloatFromBits(angle_bits);
    f32 sin_val = sinf(angle);
    f32 cos_val = cosf(angle);
    s32 col;

    for (col = 0; col < 3; col++) {
        f32 val_a = mat->m[row_a][col];
        f32 val_b = mat->m[row_b][col];

        mat->m[row_a][col] = (cos_val * val_a) + (sin_val * val_b);
        mat->m[row_b][col] = (-sin_val * val_a) + (cos_val * val_b);
    }
}

static void Math_RotateMatrixCols(Matrix4f *mat, s32 angle_bits, s32 col_a, s32 col_b) {
    f32 angle = Math_FloatFromBits(angle_bits);
    f32 sin_val = sinf(angle);
    f32 cos_val = cosf(angle);
    s32 row;

    for (row = 0; row < 4; row++) {
        f32 val_a = mat->m[row][col_a];
        f32 val_b = mat->m[row][col_b];

        mat->m[row][col_a] = (val_a * cos_val) + (val_b * sin_val);
        mat->m[row][col_b] = (val_a * -sin_val) + (val_b * cos_val);
    }
}

void Math_Calc_0033(void *mat_ptr, void *out_pos_ptr) {
    const Matrix4f *mat = mat_ptr;
    Vec3f *out_pos = out_pos_ptr;

    out_pos->x = mat->m[3][0];
    out_pos->y = mat->m[3][1];
    out_pos->z = mat->m[3][2];
}

void Math_Update_0034(void *mat_ptr, void *out_scales_ptr) {
    const Matrix4f *mat = mat_ptr;
    Vec3f *out_scales = out_scales_ptr;

    out_scales->x = Math_RowLength(mat, 0);
    out_scales->y = Math_RowLength(mat, 1);
    out_scales->z = Math_RowLength(mat, 2);
}

void Math_Calc_0035(void *mat_ptr, f32 local_x, f32 local_y, f32 local_z) {
    Matrix4f *mat = mat_ptr;
    s32 col;

    for (col = 0; col < 3; col++) {
        mat->m[3][col] += (local_x * mat->m[0][col]) + (local_y * mat->m[1][col]) + (local_z * mat->m[2][col]);
    }
}

void Math_Calc_0036(void *mat_ptr, f32 delta_x, f32 delta_y, f32 delta_z) {
    Matrix4f *mat = mat_ptr;

    mat->m[3][0] += delta_x;
    mat->m[3][1] += delta_y;
    mat->m[3][2] += delta_z;
}

void Math_Calc_0037(void *mat_ptr, f32 scale_x, f32 scale_y, f32 scale_z) {
    Matrix4f *mat = mat_ptr;
    s32 col;

    for (col = 0; col < 3; col++) {
        mat->m[0][col] *= scale_x;
        mat->m[1][col] *= scale_y;
        mat->m[2][col] *= scale_z;
    }
}

void Math_Calc_0038(void *mat_ptr, f32 scale_x, f32 scale_y, f32 scale_z) {
    Matrix4f *mat = mat_ptr;
    s32 row;

    for (row = 0; row < 4; row++) {
        mat->m[row][0] *= scale_x;
        mat->m[row][1] *= scale_y;
        mat->m[row][2] *= scale_z;
    }
}

void Math_Update_0039(void *mat_ptr, s32 angle_bits) {
    Math_InitAxisRotation(mat_ptr, angle_bits, 1, 2);
}

void Math_Update_0040(void *mat_ptr, s32 angle_bits) {
    Math_InitAxisRotation(mat_ptr, angle_bits, 2, 0);
}

void Math_Update_0041(void *mat_ptr, s32 angle_bits) {
    Math_InitAxisRotation(mat_ptr, angle_bits, 0, 1);
}

void Math_Update_0042(void *mat_ptr, s32 angle_bits) {
    Math_RotateMatrixRows(mat_ptr, angle_bits, 1, 2);
}

void Math_Update_0043(void *mat_ptr, s32 angle_bits) {
    Math_RotateMatrixCols(mat_ptr, angle_bits, 2, 1);
}

void Math_Update_0044(void *mat_ptr, s32 angle_bits) {
    Math_RotateMatrixRows(mat_ptr, angle_bits, 2, 0);
}

void Math_Update_0045(void *mat_ptr, s32 angle_bits) {
    Math_RotateMatrixCols(mat_ptr, angle_bits, 0, 2);
}

void Math_Update_0046(void *mat_ptr, s32 angle_bits) {
    Math_RotateMatrixRows(mat_ptr, angle_bits, 0, 1);
}

void Math_Update_0047(void *mat_ptr, s32 angle_bits) {
    Math_RotateMatrixCols(mat_ptr, angle_bits, 1, 0);
}

void Math_Calc_0048(void *mat_ptr) {
    Matrix4f *mat = mat_ptr;
    s32 col;

    for (col = 0; col < 3; col++) {
        f32 saved = mat->m[1][col];

        mat->m[1][col] = mat->m[2][col];
        mat->m[2][col] = saved;
    }
}
