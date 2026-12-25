#include "../decomp.h"

/* mixes three bytes of *self with *src through two 256-byte tables selected by args a and b */
GAME_FN(0x4dc750, THISCALL, void, Pixel32_MixScaledBgr, (uint8_t *self, const uint8_t *src, uint32_t a, uint32_t b)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t ea = a << 8;
    uint32_t eb = b << 8;
    uint8_t s0, d0, d1, s1, d2, s2;

    s0 = src[0];
    d0 = self[0];
    d1 = self[1];
    self[0] = (uint8_t)(tbl[ea + s0] + tbl[eb + d0]);

    s1 = src[1];
    {
        uint8_t v = (uint8_t)(tbl[ea + s1] + tbl[eb + d1]);
        d2 = self[2];
        self[1] = v;
    }

    s2 = src[2];
    self[2] = (uint8_t)(tbl[ea + s2] + tbl[eb + d2]);
    self[3] = 0;
}
