#include "../decomp.h"

/* adds a colour onto a rectangle of 24-bit pixels using the game's packed-byte carry trick */
static uint32_t BlendAdd_4f6bc0(uint32_t c, uint32_t p) {
    uint32_t a = ((c ^ p) & 0xfefefe) + (c & p) * 2;
    a = (a >> 8) & 0x10101;
    a = (a + 0x7f7f7f) ^ 0x7f7f7f;
    return (c - a + p) | a;
}

GAME_FN(0x4f6bc0, CDECLCALL, uint32_t, Surface_LightenRect24, (uint32_t unused, uint8_t *surface, uint32_t colour, int32_t *rect)) {
    int32_t buf[4];
    int32_t *r = (int32_t *)CALL(Canvas_ClipRect, surface, buf, rect);
    int32_t stride = (int32_t)FIELD(uint32_t, surface, 8);
    uint32_t base = FIELD(uint32_t, surface, 4);
    int32_t x0 = r[0];
    int32_t y0 = r[1];
    int32_t width = r[2] - x0;
    int32_t rem = (int32_t)((uint32_t)width & 7u);
    int32_t groups = width >> 3;
    if (y0 >= r[3]) return 0;
    uint32_t rowptr = base + (uint32_t)y0 * (uint32_t)stride + (uint32_t)x0 * 3u;
    int32_t rows = r[3] - y0;
    uint32_t c = colour & 0xffffffu;

    do {
        uint32_t p = rowptr;
        if (groups > 0) {
            int32_t g = groups;
            do {
                int k;
                for (k = 0; k < 5; k++) {
                    uint8_t *pp = (uint8_t *)(p + (uint32_t)k * 3u);
                    uint32_t pix = (uint32_t)pp[0] | ((uint32_t)pp[1] << 8) | ((uint32_t)pp[2] << 16);
                    uint32_t v = BlendAdd_4f6bc0(c, pix);
                    CALL(Pixel24_Store, pp, v);
                }
                for (k = 5; k < 8; k++) {
                    uint8_t *pp = (uint8_t *)(p + (uint32_t)k * 3u);
                    uint32_t pix = (uint32_t)pp[0] | ((uint32_t)pp[1] << 8) | ((uint32_t)pp[2] << 16);
                    uint32_t v = BlendAdd_4f6bc0(c, pix);
                    pp[0] = (uint8_t)v;
                    pp[1] = (uint8_t)(v >> 8);
                    pp[2] = (uint8_t)(v >> 16);
                }
                p += 24;
            } while (--g != 0);
        }
        if (rem > 0) {
            int32_t t = rem;
            do {
                uint8_t *pp = (uint8_t *)p;
                uint32_t pix = (uint32_t)pp[0] | ((uint32_t)pp[1] << 8) | ((uint32_t)pp[2] << 16);
                uint32_t v = BlendAdd_4f6bc0(c, pix);
                pp[0] = (uint8_t)v;
                pp[1] = (uint8_t)(v >> 8);
                pp[2] = (uint8_t)(v >> 16);
                p += 3;
            } while (--t != 0);
        }
        rowptr += (uint32_t)stride;
    } while (--rows != 0);

    return 0;
}
