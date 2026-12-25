#include "../decomp.h"

/* linearly blends two 16-bit values from `other` and `self` by weights in the 0..15 range,
 * and renormalizes the offset-2 byte through a 65536-entry table */
GAME_FN(0x4e5820, THISCALL, uint8_t *, Pixel16A_Composite555, (uint8_t *self, uint8_t *other)) {
    uint32_t selfWeight = ((uint32_t)self[2] << 4) & 0xff;
    uint32_t otherWeight = ((uint32_t)other[2] << 4) & 0xff;
    uint32_t scale = *(const uint8_t *)(uintptr_t)(0xa2eef4u + (selfWeight << 8) - otherWeight);
    uint32_t total = scale + otherWeight;

    self[2] = (uint8_t)(((scale + otherWeight) & 0xff) >> 4);
    if (total != 0) {
        int32_t otherPart = (int32_t)(15u * otherWeight) / (int32_t)total;
        uint32_t i1 = (((uint32_t)otherPart & 0xff) << 16) + (uint32_t)*(const uint16_t *)other;
        int32_t selfPart = (int32_t)(15u * scale) / (int32_t)total;
        uint32_t i2 = (((uint32_t)selfPart & 0xff) << 16) + (uint32_t)*(const uint16_t *)self;
        *(uint16_t *)self = *(const uint16_t *)(uintptr_t)(ADDR(Pixel_Scale555) + i1 * 2)
                          + *(const uint16_t *)(uintptr_t)(ADDR(Pixel_Scale555) + i2 * 2);
    }
    return self;
}
