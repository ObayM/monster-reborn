#include "../decomp.h"

/* Applies a table-driven 16-bit mix to *self using a source word, source byte, and index. */
GAME_FN(0x4c84a0, THISCALL, uint32_t, Pixel555_MixOwnAlpha, (uint16_t *self, uint16_t *src, uint32_t index)) {
    uint32_t byteIndex = (((uint32_t)((const uint8_t *)src)[2] + (index << 4)) << 4);
    uint8_t selector = *(const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + byteIndex);
    uint32_t v = ((uint32_t)selector & 0xf0u) << 12;

    uint32_t oldValue = *self;
    uint32_t idx1 = (v ^ 0xf0000u) + oldValue;
    uint16_t acc = *(const uint16_t *)(uintptr_t)(ADDR(Pixel_Scale555) + idx1 * 2u);

    uint32_t srcValue = *src;
    uint32_t idx2 = srcValue + v;
    acc = (uint16_t)(acc + *(const uint16_t *)(uintptr_t)(ADDR(Pixel_Scale555) + idx2 * 2u));

    *self = acc;
    return (uint32_t)(uintptr_t)self;
}
