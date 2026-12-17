#ifndef WORLD_STATIC_QUANTIZED_BIT_WIDTH_H
#define WORLD_STATIC_QUANTIZED_BIT_WIDTH_H

#include "common.h"

/* Consecutive 32-bit words read across an unaligned bit boundary. */
typedef struct WorldObjBitWordPair {
    u32 low;  /* 0x00: lower-addressed 32-bit word containing start bits */
    u32 high; /* 0x04: upper-addressed 32-bit word for bit-boundary spill */
} WorldObjBitWordPair;

STATIC_ASSERT(sizeof(WorldObjBitWordPair) == 0x08U, "WorldObjBitWordPair size mismatch");

/* Quantization bit-width and value-range descriptor initialized by WorldObj_Calc_0044. */
typedef struct WorldObjQuantSpec {
    u32 bit_width;   /* 0x00: bits per quantized sample */
    f32 min_value;   /* 0x04: quantized range minimum */
    f32 range_value; /* 0x08: quantized value span (max - min) */
} WorldObjQuantSpec;

STATIC_ASSERT(sizeof(WorldObjQuantSpec) == 0x0CU, "WorldObjQuantSpec size mismatch");
STATIC_ASSERT(offsetof(WorldObjQuantSpec, min_value) == 0x04U, "WorldObjQuantSpec min_value mismatch");
STATIC_ASSERT(offsetof(WorldObjQuantSpec, range_value) == 0x08U, "WorldObjQuantSpec range_value mismatch");

/* Indexed quantized bit-stream descriptor read by WorldObj_Calc_0046. */
typedef struct WorldObjQuantBitStream {
    u32 bit_cursor;  /* 0x00: base packed bit address */
    u32 bit_width;   /* 0x04: bits per quantized sample */
    f32 min_value;   /* 0x08: quantized minimum offset */
    f32 range_value; /* 0x0C: quantized value span */
} WorldObjQuantBitStream;

STATIC_ASSERT(sizeof(WorldObjQuantBitStream) == 0x10U, "WorldObjQuantBitStream size mismatch");
STATIC_ASSERT(offsetof(WorldObjQuantBitStream, bit_width) == 0x04U, "WorldObjQuantBitStream bit_width mismatch");
STATIC_ASSERT(offsetof(WorldObjQuantBitStream, min_value) == 0x08U, "WorldObjQuantBitStream min_value mismatch");
STATIC_ASSERT(offsetof(WorldObjQuantBitStream, range_value) == 0x0CU, "WorldObjQuantBitStream range_value mismatch");

#endif /* WORLD_STATIC_QUANTIZED_BIT_WIDTH_H */
