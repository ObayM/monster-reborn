#include "../decomp.h"

/* Inverts 24-bit RGB pixels inside a clamped rectangle of a strided surface. */
static void InvertPixel24(uint8_t *p) {
    uint32_t color = (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16);
    color = (~color) & 0xffffffu;
    p[0] = (uint8_t)color;
    p[1] = (uint8_t)(color >> 8);
    p[2] = (uint8_t)(color >> 16);
}

GAME_FN(0x4e6980, CDECLCALL, uint32_t, Surface_InvertRect24,
        (uint32_t unused_param, uint8_t *surface, uint32_t unused_param2, int32_t *in_rect)) {
    int32_t rect[4];
    int32_t *clamped;
    int32_t pitch;
    int32_t left, top, right, bottom, width, groups, rem;
    uint32_t pixels, row, rows;

    clamped = (int32_t *)CALL(Canvas_ClipRect, surface, rect, in_rect);

    left = clamped[0];
    pitch = FIELD(int32_t, surface, 8);
    pixels = FIELD(uint32_t, surface, 4);
    top = clamped[1];
    right = clamped[2];
    width = (int32_t)((uint32_t)right - (uint32_t)left);
    bottom = clamped[3];

    groups = width >> 3;
    rem = width & 7;

    if (top >= bottom) return 0;

    row = pixels + (uint32_t)top * (uint32_t)pitch + (uint32_t)left * 3u;
    rows = (uint32_t)bottom - (uint32_t)top;
    do {
        uint8_t *p = (uint8_t *)row;
        if (groups > 0) {
            int32_t g = groups;
            do {
                InvertPixel24(p);
                InvertPixel24(p + 3);
                InvertPixel24(p + 6);
                InvertPixel24(p + 9);
                InvertPixel24(p + 12);
                InvertPixel24(p + 15);
                InvertPixel24(p + 18);
                InvertPixel24(p + 21);
                p += 24;
                g--;
            } while (g != 0);
        }
        if (rem > 0) {
            int32_t r = rem;
            do {
                InvertPixel24(p);
                p += 3;
                r--;
            } while (r != 0);
        }
        row += (uint32_t)pitch;
        rows--;
    } while (rows != 0);

    return 0;
}
