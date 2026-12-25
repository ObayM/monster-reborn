#include "../decomp.h"

/* Clamps a rectangle on a surface and converts each 16-bit packed color within it
   to a 32-bit pixel using a palette lookup table. */
static void ConvertPixel_4d3420(uint32_t addr, uint32_t base) {
    uint16_t v = *(uint16_t *)addr;
    uint8_t *tbl = (uint8_t *)ADDR(Pixel_MulTable);
    uint32_t blue  = tbl[base + (((uint32_t)v << 3) & 0xffu)];
    uint32_t green = tbl[base + (((uint32_t)v >> 3) & 0xfcu)];
    uint32_t red   = tbl[base + (((uint32_t)v >> 8) & 0xf8u)];
    CALL(Pixel565_Set, (void *)addr, red, green, blue);
}

GAME_FN(0x51cd50, CDECLCALL, uint32_t, Surface_FadeRectAlpha565,
        (uint32_t unused, uint8_t *self, uint32_t palette, int32_t *in))
{
    uint32_t out[4];
    uint32_t *res = (uint32_t *)CALL(Canvas_ClipRect, self, out, in);
    uint32_t x0 = res[0];
    int32_t stride = *(int32_t *)(self + 8);
    uint32_t base_addr = *(uint32_t *)(self + 4);
    int32_t y0 = (int32_t)res[1];
    int32_t x1 = (int32_t)res[2];
    int32_t y1 = (int32_t)res[3];
    int32_t width = (int32_t)((uint32_t)x1 - x0);
    int32_t rem = (int32_t)((uint32_t)width & 7u);
    int32_t groups = (int32_t)(((uint32_t)width >> 3) | ((width < 0) ? 0xe0000000u : 0u));

    if (y0 >= y1) return 0;

    uint32_t rowp = base_addr + (uint32_t)y0 * (uint32_t)stride + x0 * 4u;
    int32_t rows = (int32_t)((uint32_t)y1 - (uint32_t)y0);
    uint32_t base = (palette & 0xffu) << 8;

    do {
        uint32_t p = rowp;
        if (groups > 0) {
            int32_t n = groups;
            do {
                ConvertPixel_4d3420(p + 0, base);
                ConvertPixel_4d3420(p + 4, base);
                ConvertPixel_4d3420(p + 8, base);
                ConvertPixel_4d3420(p + 12, base);
                ConvertPixel_4d3420(p + 16, base);
                ConvertPixel_4d3420(p + 20, base);
                ConvertPixel_4d3420(p + 24, base);
                ConvertPixel_4d3420(p + 28, base);
                p += 32;
            } while (--n);
        }
        if (rem > 0) {
            int32_t n = rem;
            do {
                ConvertPixel_4d3420(p, base);
                p += 4;
            } while (--n);
        }
        rowp += (uint32_t)stride;
    } while (--rows);

    return 0;
}
