#include "../decomp.h"

/* blends the RGBA bytes of self toward other using the game's 256x256 weighting table */
GAME_FN(0x4e6470, THISCALL, uint8_t *, Pixel32_CompositeBgr, (uint8_t *self, uint8_t *other)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t selfAlpha = self[3];
    uint32_t otherAlpha = other[3];
    uint32_t keptAlpha = table[(selfAlpha << 8) + 255u - otherAlpha];
    uint32_t alpha = keptAlpha + otherAlpha;

    self[3] = (uint8_t)alpha;
    if (alpha != 0) {
        uint32_t rowOther = ((otherAlpha * 255u) / alpha) << 8;
        uint32_t rowSelf = ((keptAlpha * 255u) / alpha) << 8;

        uint32_t self0 = self[0];
        uint32_t other0 = other[0];
        uint8_t out0 = (uint8_t)(table[rowOther + other0] + table[rowSelf + self0]);

        uint32_t self1 = self[1];
        self[0] = out0;
        uint32_t other1 = other[1];
        uint8_t out1 = (uint8_t)(table[rowOther + other1] + table[rowSelf + self1]);

        uint32_t self2 = self[2];
        self[1] = out1;
        uint32_t other2 = other[2];
        uint8_t out2 = (uint8_t)(table[rowOther + other2] + table[rowSelf + self2]);

        self[3] = 0xff;
        self[2] = out2;
    }
    return self;
}
