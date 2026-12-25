#include "../decomp.h"

/* Turns one packed 565 pixel into its faded 32-bit form through the multiply table. */
static void ConvertPixel565(uint32_t addr, uint32_t base)
{
    uint16_t color = *(uint16_t *)addr;
    uint8_t *tbl = (uint8_t *)ADDR(Pixel_MulTable);
    uint32_t blue  = tbl[base + (((uint32_t)color << 3) & 0xff)];
    uint32_t green = tbl[base + (((uint32_t)color >> 3) & 0xfc)];
    uint32_t red   = tbl[base + (((uint32_t)color >> 8) & 0xf8)];
    CALL(Pixel565_Set, (void *)addr, red, green, blue);
}

/* Fades a clipped rectangle on a 565 surface by scaling each pixel's colors through the table. */
GAME_FN(0x51cd50, CDECLCALL, uint32_t, Surface_FadeRectAlpha565,
        (uint32_t unused, uint8_t *self, uint32_t palette, int32_t *rect))
{
    uint32_t out[4];
    uint32_t *clipped = (uint32_t *)CALL(Canvas_ClipRect, self, out, rect);
    uint32_t left = clipped[0];
    int32_t stride = *(int32_t *)(self + 8);
    uint32_t pixels = *(uint32_t *)(self + 4);
    int32_t top = (int32_t)clipped[1];
    int32_t right = (int32_t)clipped[2];
    int32_t bottom = (int32_t)clipped[3];
    int32_t width = (int32_t)((uint32_t)right - left);
    int32_t rem = (int32_t)((uint32_t)width & 7);
    /* signed width / 8, kept in the form the original division compiled to */
    int32_t groups = (int32_t)(((uint32_t)width >> 3) | ((width < 0) ? 0xe0000000 : 0));

    if (top >= bottom) return 0;

    uint32_t row = pixels + (uint32_t)top * (uint32_t)stride + left * 4;
    int32_t rows = (int32_t)((uint32_t)bottom - (uint32_t)top);
    uint32_t base = (palette & 0xff) << 8;

    do {
        uint32_t p = row;
        if (groups > 0) {
            int32_t n = groups;
            do {
                ConvertPixel565(p, base);
                ConvertPixel565(p + 4, base);
                ConvertPixel565(p + 8, base);
                ConvertPixel565(p + 12, base);
                ConvertPixel565(p + 16, base);
                ConvertPixel565(p + 20, base);
                ConvertPixel565(p + 24, base);
                ConvertPixel565(p + 28, base);
                p += 32;
            } while (--n);
        }
        if (rem > 0) {
            int32_t n = rem;
            do {
                ConvertPixel565(p, base);
                p += 4;
            } while (--n);
        }
        row += (uint32_t)stride;
    } while (--rows);

    return 0;
}
