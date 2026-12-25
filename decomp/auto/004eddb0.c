#include "../decomp.h"

/* blends two 16-bit pixels component by component through Pixel_MulTable and stores the result in self */
GAME_FN(0x4eddb0, THISCALL, uint16_t *, Pixel565_MixBothAlphas,
        (uint16_t *self, uint16_t *other, uint32_t rowOffset, uint32_t otherRowOffset)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t selfByte2 = ((const uint8_t *)self)[2];
    uint32_t otherByte2 = ((const uint8_t *)other)[2];
    uint16_t selfColor = self[0];
    uint16_t otherColor = other[0];

    uint32_t otherBase = tbl[(otherByte2 << 12) + rowOffset];
    uint32_t selfBase = tbl[(selfByte2 << 12) + otherRowOffset];

    uint32_t selfTop = (selfColor >> 8) & 0xf8u;
    uint32_t otherTop = (otherColor >> 8) & 0xf8u;
    uint32_t top = (tbl[selfTop + selfBase] + tbl[otherTop + otherBase]) & 0xf8u;

    uint32_t selfMid = (selfColor >> 3) & 0xfcu;
    uint32_t otherMid = (otherColor >> 3) & 0xfcu;
    uint32_t mid = (tbl[selfMid + selfBase] + tbl[otherMid + otherBase]) & 0xfcu;

    uint32_t selfLow = ((selfColor & 0xffu) << 3) & 0xffu;
    uint32_t otherLow = ((otherColor & 0xffu) << 3) & 0xffu;
    uint32_t low = (uint8_t)(tbl[selfLow + selfBase] + tbl[otherLow + otherBase]) >> 3;

    self[0] = (uint16_t)((top << 8) | (mid << 3) | low);
    return self;
}
