#include "../decomp.h"

/* adjusts three bytes of a 4-byte pixel through lookup tables and sets byte 3 to 0xff */
GAME_FN(0x4edad0, THISCALL, void, Pixel32_MixOwnAlphaOpaque, (uint8_t *self, uint8_t *src, uint32_t index)) {
    uint32_t src3 = src[3];
    uint32_t selector = *(const uint8_t *)(uint32_t)(ADDR(Pixel_MulTable) + (src3 << 8) + index);
    uint32_t tableBase = selector << 9;

    uint8_t self2 = self[2];
    uint8_t src2 = src[2];
    uint8_t delta2 = *(const uint8_t *)(uint32_t)(0x60ef03u + tableBase + (uint32_t)src2 - (uint32_t)self2);
    uint8_t new2 = (uint8_t)(delta2 + self2);

    uint8_t self1 = self[1];
    self[2] = new2;

    uint8_t src1 = src[1];
    uint8_t delta1 = *(const uint8_t *)(uint32_t)(0x60ef03u + tableBase + (uint32_t)src1 - (uint32_t)self1);
    uint8_t new1 = (uint8_t)(delta1 + self1);

    uint8_t self0 = self[0];
    self[1] = new1;

    uint8_t src0 = src[0];
    uint8_t delta0 = *(const uint8_t *)(uint32_t)(0x60ef03u + tableBase + (uint32_t)src0 - (uint32_t)self0);
    uint8_t new0 = (uint8_t)(delta0 + self0);

    self[3] = 0xff;
    self[0] = new0;
}
