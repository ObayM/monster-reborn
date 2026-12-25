#include "../decomp.h"

/* applies an indexed delta-table lookup to the four color bytes of an object */
static uint8_t ReadU8_4ed810(uint32_t addr) {
    return *(uint8_t *)(uintptr_t)addr;
}

GAME_FN(0x4ed810, THISCALL, uint32_t, Pixel32_MixOwnAlpha, (uint8_t *self, uint8_t *other, uint32_t index)) {
    uint32_t tableVal = ReadU8_4ed810(ADDR(Pixel_MulTable) + ((uint32_t)other[3] << 8) + index);
    uint32_t offset = tableVal << 9;

    uint8_t cur2 = self[2];
    uint8_t d2 = ReadU8_4ed810(0x60ef03u + offset + ((uint32_t)other[2] - (uint32_t)cur2));
    uint8_t cur1 = self[1];
    self[2] = (uint8_t)(cur2 + d2);

    uint8_t d1 = ReadU8_4ed810(0x60ef03u + offset + ((uint32_t)other[1] - (uint32_t)cur1));
    uint8_t cur0 = self[0];
    self[1] = (uint8_t)(cur1 + d1);

    uint8_t d0 = ReadU8_4ed810(0x60ef03u + offset + ((uint32_t)other[0] - (uint32_t)cur0));
    self[3] = 0;
    self[0] = (uint8_t)(cur0 + d0);

    return (uint32_t)(uintptr_t)self;
}
