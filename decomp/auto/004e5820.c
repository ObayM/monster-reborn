#include "../decomp.h"

/* linearly blends two 16-bit values from `other` and `self` by weights in the 0..15 range and renormalizes the offset-2 byte through a 65536-entry table */
GAME_FN(0x4e5820, THISCALL, uint8_t *, Pixel16A_Composite555, (uint8_t *self, uint8_t *other)) {
    uint32_t a = ((uint32_t)self[2] << 4) & 0xff;
    uint32_t d = ((uint32_t)other[2] << 4) & 0xff;
    uint32_t idx = (a << 8) - d;
    uint32_t c = *(const uint8_t *)(uintptr_t)(0xa2eef4u + idx);
    uint32_t sum;

    self[2] = (uint8_t)(((c + d) & 0xff) >> 4);
    sum = c + d;
    if (sum != 0) {
        int32_t q1 = (int32_t)(15u * d) / (int32_t)sum;
        uint32_t i1 = (((uint32_t)q1 & 0xff) << 16) + (uint32_t)(*(const uint16_t *)other);
        int32_t q2 = (int32_t)(15u * c) / (int32_t)sum;
        uint32_t i2 = (((uint32_t)q2 & 0xff) << 16) + (uint32_t)(*(const uint16_t *)self);
        uint16_t w = (uint16_t)(*(const uint16_t *)(uintptr_t)(0x82ee04u + i1 * 2)
                              + *(const uint16_t *)(uintptr_t)(0x82ee04u + i2 * 2));
        *(uint16_t *)self = w;
    }
    return self;
}
