#include "../decomp.h"

/* sends one pixel's three bytes through the fade table */
static void RemapPixel3(uint8_t *pixel, uint8_t *table)
{
    uint32_t out0 = table[pixel[0]];
    uint32_t out1 = table[pixel[1]];
    uint32_t out2 = table[pixel[2]];
    CALL(Pixel24_Set, pixel, out0, out1, out2);
}

/* Remaps the pixels of the clamped rectangle through a 256-byte table selected by pal_id */
GAME_FN(0x51c600, CDECLCALL, uint32_t, Surface_FadeRectBgr24,
        (uint32_t unused, uint8_t *img, int32_t pal_id, int32_t *rect_in)) {
    int32_t clipped[4];
    int32_t *rect;
    uint32_t base;
    int32_t pitch;
    int32_t left, top, right, bottom;
    int32_t width;
    int32_t groups;
    uint32_t rest;
    uint8_t *table;
    uint32_t rows;
    uint8_t *row;

    (void)unused;
    rect = (int32_t *)CALL(Canvas_ClipRect, img, clipped, rect_in);
    base = FIELD(uint32_t, img, 4);
    pitch = FIELD(int32_t, img, 8);
    left = rect[0];
    top = rect[1];
    right = rect[2];
    bottom = rect[3];
    width = (int32_t)((uint32_t)right - (uint32_t)left);
    groups = (int32_t)(((uint32_t)width >> 3) | ((width < 0) ? 0xE0000000u : 0u));
    rest = (uint32_t)width & 7u;
    if (top >= bottom) {
        return 0;
    }
    table = (uint8_t *)(ADDR(Pixel_MulTable) + ((uint32_t)pal_id << 8));
    rows = (uint32_t)bottom - (uint32_t)top;
    row = (uint8_t *)(base + (uint32_t)top * (uint32_t)pitch + (uint32_t)left * 3u);

    for (;;) {
        uint8_t *pixel = row;
        if (groups > 0) {
            int32_t count = groups;
            uint8_t *q = pixel;
            do {
                RemapPixel3(q, table);
                RemapPixel3(q + 3, table);
                RemapPixel3(q + 6, table);
                RemapPixel3(q + 9, table);
                RemapPixel3(q + 12, table);
                RemapPixel3(q + 15, table);
                RemapPixel3(q + 18, table);
                RemapPixel3(q + 21, table);
                q += 24;
            } while (--count != 0);
            pixel = q;
        }
        if (rest != 0) {
            uint32_t i = rest;
            uint8_t *q = pixel;
            do {
                uint32_t b0 = q[0];
                uint32_t b1 = q[1];
                uint32_t b2 = q[2];
                uint32_t t0 = table[b0];
                uint32_t t1 = table[b1];
                uint32_t t2 = table[b2];
                q[1] = (uint8_t)t1;
                q[0] = (uint8_t)t0;
                q[2] = (uint8_t)t2;
                q += 3;
            } while (--i != 0);
        }
        row = (uint8_t *)((uint32_t)row + (uint32_t)pitch);
        if (--rows == 0) {
            break;
        }
    }
    return 0;
}
