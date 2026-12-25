#include "../pixels.h"

/* applies a per-channel palette delta indexed by delta[3], then clears alpha */
GAME_FN(0x4ee160, THISCALL, void, Pixel32_MixSourceAlphaBgr, (uint8_t *self, uint8_t *delta)) {
    const uint8_t *table = (const uint8_t *)DIFF_TABLE;
    uint8_t d0 = delta[0];
    uint8_t mode = delta[3];
    int32_t base = (int32_t)mode * 0x200;

    uint8_t c0 = self[0];
    uint8_t r0 = (uint8_t)(table[base + (int32_t)d0 - (int32_t)c0] + c0);
    uint8_t c1 = self[1];
    self[0] = r0;

    uint8_t d1 = delta[1];
    uint8_t r1 = (uint8_t)(table[base + (int32_t)d1 - (int32_t)c1] + c1);
    uint8_t c2 = self[2];
    self[1] = r1;

    uint8_t d2 = delta[2];
    uint8_t r2 = (uint8_t)(table[base + (int32_t)d2 - (int32_t)c2] + c2);
    self[3] = 0;
    self[2] = r2;
}
