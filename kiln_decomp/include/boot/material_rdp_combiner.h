#ifndef BOOT_MATERIAL_RDP_COMBINER_H
#define BOOT_MATERIAL_RDP_COMBINER_H

#include "common.h"

/* N64 RDP 64-bit display list command packet. */
typedef struct BootRdpCommand {
    u32 w0;
    u32 w1;
} BootRdpCommand;

STATIC_ASSERT(sizeof(BootRdpCommand) == 0x08U, "BootRdpCommand size mismatch");

/* Single 32-bit word view over byte-typed global buffers. */
typedef struct BootWordSlot {
    u32 value;
} BootWordSlot;

STATIC_ASSERT(sizeof(BootWordSlot) == 0x04U, "BootWordSlot size mismatch");

/* Fog mode and red channel intensity state. */
typedef struct BootFogState {
    u32 mode;
    f32 red;
} BootFogState;

STATIC_ASSERT(sizeof(BootFogState) == 0x08U, "BootFogState size mismatch");

/* Pair of float color channels stored in boot state tables. */
typedef struct BootFloatPair {
    f32 first;
    f32 second;
} BootFloatPair;

STATIC_ASSERT(sizeof(BootFloatPair) == 0x08U, "BootFloatPair size mismatch");

/* Texture header metadata returned via Boot_Update_0060. */
typedef struct BootTexHeader {
    u8 pad_00; /* 0x00: unreferenced padding */
    u8 frame_div;
    u8 width_log2;
    u8 height_log2;
    u8 lod_frac;
    u8 format;
} BootTexHeader;

STATIC_ASSERT(offsetof(BootTexHeader, frame_div) == 0x01U,
              "BootTexHeader frame_div offset mismatch");
STATIC_ASSERT(offsetof(BootTexHeader, width_log2) == 0x02U,
              "BootTexHeader width_log2 offset mismatch");
STATIC_ASSERT(offsetof(BootTexHeader, height_log2) == 0x03U,
              "BootTexHeader height_log2 offset mismatch");
STATIC_ASSERT(offsetof(BootTexHeader, lod_frac) == 0x04U,
              "BootTexHeader lod_frac offset mismatch");
STATIC_ASSERT(offsetof(BootTexHeader, format) == 0x05U,
              "BootTexHeader format offset mismatch");

/* Texture animation and format summary populated by Boot_Update_0060. */
typedef struct BootTexInfo {
    s32 divisor0;
    s32 divisor1;
    BootTexHeader *header;
} BootTexInfo;

STATIC_ASSERT(offsetof(BootTexInfo, divisor1) == 0x04U,
              "BootTexInfo divisor1 offset mismatch");
STATIC_ASSERT(offsetof(BootTexInfo, header) == 0x08U,
              "BootTexInfo header offset mismatch");

/* Material and texture render descriptor passed to Boot_Dispatch_0065. */
typedef struct BootMaterialDesc {
    u32 flags;
    u32 pad_04; /* 0x04: unreferenced padding */
    u32 tex_id_hi;
    u32 tex_id_lo;
    u8 prim_r;
    u8 prim_g;
    u8 prim_b;
    u8 prim_a;
    u8 env_r;
    u8 env_g;
    u8 env_b;
    u8 env_a;
    u16 tex_s_size;
    u16 tex_t_size;
} BootMaterialDesc;

STATIC_ASSERT(offsetof(BootMaterialDesc, tex_id_hi) == 0x08U,
              "BootMaterialDesc tex_id_hi offset mismatch");
STATIC_ASSERT(offsetof(BootMaterialDesc, prim_r) == 0x10U,
              "BootMaterialDesc prim_r offset mismatch");
STATIC_ASSERT(offsetof(BootMaterialDesc, prim_a) == 0x13U,
              "BootMaterialDesc prim_a offset mismatch");
STATIC_ASSERT(offsetof(BootMaterialDesc, env_r) == 0x14U,
              "BootMaterialDesc env_r offset mismatch");
STATIC_ASSERT(offsetof(BootMaterialDesc, env_a) == 0x17U,
              "BootMaterialDesc env_a offset mismatch");
STATIC_ASSERT(offsetof(BootMaterialDesc, tex_s_size) == 0x18U,
              "BootMaterialDesc tex_s_size offset mismatch");
STATIC_ASSERT(offsetof(BootMaterialDesc, tex_t_size) == 0x1AU,
              "BootMaterialDesc tex_t_size offset mismatch");

#endif /* BOOT_MATERIAL_RDP_COMBINER_H */
