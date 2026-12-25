#include "../decomp.h"

/* XORs the 24-bit color words in a clamped rectangle of a strided surface with 0xFFFFFF. */
GAME_FN(0x4e6ae0, CDECLCALL, uint32_t, Surface_InvertRect24In32,
        (uint32_t unused0, uint8_t *self, uint32_t unused2, int32_t *in_rect)) {
    int32_t rect[4];
    uint32_t ret = CALL(Canvas_ClipRect, self, rect, in_rect);
    int32_t *clipped = (int32_t *)ret;

    int32_t x0 = clipped[0];
    uint32_t stride = FIELD(uint32_t, self, 0x8);
    uint32_t base = FIELD(uint32_t, self, 0x4);
    int32_t y0 = clipped[1];
    int32_t x1 = clipped[2];
    int32_t width = (int32_t)((uint32_t)x1 - (uint32_t)x0);
    int32_t y1 = clipped[3];

    int32_t blocks = width >> 3;
    int32_t remainder = width & 7;

    if (y0 >= y1) {
        return 0;
    }

    uint32_t rows = (uint32_t)y1 - (uint32_t)y0;
    uint32_t addr = base + (uint32_t)y0 * stride + ((uint32_t)x0 << 2);

    do {
        uint32_t *p = (uint32_t *)addr;

        for (int32_t block = blocks; block > 0; --block) {
            p[0] ^= 0x00ffffffu;
            p[1] ^= 0x00ffffffu;
            p[2] ^= 0x00ffffffu;
            p[3] ^= 0x00ffffffu;
            p[4] ^= 0x00ffffffu;
            p[5] ^= 0x00ffffffu;
            p[6] ^= 0x00ffffffu;
            p[7] ^= 0x00ffffffu;
            p += 8;
        }

        for (int32_t left = remainder; left > 0; --left) {
            *p ^= 0x00ffffffu;
            ++p;
        }

        addr += stride;
    } while (--rows != 0);

    return 0;
}
