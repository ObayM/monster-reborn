#include "../decomp.h"

/* Combines two 16-bit colors through the lookup table at Pixel_MulTable and stores the result */
GAME_FN(0x4eddb0, THISCALL, uint16_t *, Pixel565_MixBothAlphas,
        (uint16_t *self, uint16_t *other, uint32_t rowOffset, uint32_t otherRowOffset)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);

    uint32_t self_byte2 = ((const uint8_t *)self)[2];
    uint32_t other_byte2 = ((const uint8_t *)other)[2];
    uint16_t selfColor = self[0];
    uint16_t otherColor = other[0];

    uint32_t otherBase = tbl[(other_byte2 << 12) + rowOffset];
    uint32_t selfBase = tbl[(self_byte2 << 12) + otherRowOffset];

    uint32_t selfHi = (selfColor >> 8) & 0xf8u;
    uint32_t otherHi = (otherColor >> 8) & 0xf8u;
    uint32_t hi = (tbl[selfHi + selfBase] + tbl[otherHi + otherBase]) & 0xf8u;

    uint32_t selfMid = (selfColor >> 3) & 0xfcu;
    uint32_t otherMid = (otherColor >> 3) & 0xfcu;
    uint32_t mid = (tbl[selfMid + selfBase] + tbl[otherMid + otherBase]) & 0xfcu;

    uint32_t selfLow = ((selfColor & 0xffu) << 3) & 0xffu;
    uint32_t otherLow = ((otherColor & 0xffu) << 3) & 0xffu;
    uint32_t low = (uint8_t)(tbl[selfLow + selfBase] + tbl[otherLow + otherBase]) >> 3;

    self[0] = (uint16_t)((hi << 8) | (mid << 3) | low);
    return self;
}
