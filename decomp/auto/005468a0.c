#include "../pictures.h"

/* copies a 24-bit bitmap into 32-bit pixels, bottom row first; 0 when it worked */
GAME_FN(0x5468a0, THISCALL, uint32_t, Convert24To32_5468a0, (uint8_t *self, uint8_t *dst, int pitch))
{
    uint8_t *info = FIELD(uint8_t *, self, 8);
    int w, h;
    if (!info) return 1;
    if (FIELD(uint32_t, info, 0x10)) return 2;
    int bits = FIELD(uint16_t, info, 0xe);
    CALL_THIS(VIRTUAL(self, 4), self, &w, &h);
    int stride = (w * bits / 8 + 3) & ~3;
    if (bits != 24) return 3;
    for (int y = h - 1; y >= 0; y--, dst += pitch) {
        uint8_t *from = FIELD(uint8_t *, self, 0xc) + y * stride;
        for (int x = 0; x < w; x++) ((uint32_t *)dst)[x] = *(uint32_t *)(from + x * 3) & 0xffffff;
    }
    return 0;
}
