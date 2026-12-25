#include "../pixels.h"

/* Writes one 555 pixel back with each of its three channels scaled through the shade row of the palette table. */
static void PlotShadedPixel(uint32_t dst, uint32_t shade_row, uint32_t pixel)
{
    uint8_t blue = TAB8(MUL_TABLE, shade_row + ((pixel & 0x1f) << 3));
    uint8_t green = TAB8(MUL_TABLE, shade_row + ((pixel >> 2) & 0xf8));
    uint8_t red = TAB8(MUL_TABLE, shade_row + ((pixel >> 7) & 0xf8));
    CALL(Pixel555_Set, (uint16_t *)dst, red, green, blue);
}

/* Fades a clipped rectangle of a 555 surface by scaling every pixel through the shade row of the palette table. */
GAME_FN(0x51d0d0, CDECLCALL, uint32_t, Surface_FadeRectAlpha555,
        (uint32_t unused, struct surface *surf, uint32_t shade, int32_t *in_rect))
{
    int32_t rect[4];
    int32_t *clip;
    uint32_t left, top, right, bottom;
    int32_t pitch;
    uint32_t base, width, extra, rows, row_addr, shade_row;
    int32_t blocks;

    (void)unused;

    clip = (int32_t *)CALL(Canvas_ClipRect, surf, rect, in_rect);
    left = clip[0];
    top = clip[1];
    right = clip[2];
    bottom = clip[3];
    pitch = surf->pitch;
    base = surf->base;
    width = right - left;
    extra = width & 7;
    blocks = (int32_t)width >> 3;

    if ((int32_t)top >= (int32_t)bottom)
        return 0;

    rows = bottom - top;
    row_addr = base + top * (uint32_t)pitch + (left << 2);
    shade_row = (shade << 8) & 0xffff;

    do {
        uint32_t dst = row_addr;
        int32_t count = blocks;

        if (count > 0) {
            do {
                uint32_t i;
                for (i = 0; i < 8; i++) {
                    uint32_t pixel = *(const uint16_t *)(uintptr_t)dst;
                    PlotShadedPixel(dst, shade_row, pixel);
                    dst += 4;
                }
                count--;
            } while (count != 0);
        }

        if (extra != 0) {
            uint32_t tail = extra;
            do {
                uint32_t pixel = *(const uint16_t *)(uintptr_t)dst;
                PlotShadedPixel(dst, shade_row, pixel);
                dst += 4;
                tail--;
            } while (tail != 0);
        }

        row_addr += (uint32_t)pitch;
        rows--;
    } while (rows != 0);

    return 0;
}
