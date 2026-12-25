#include "../decomp.h"

/* subtracts a 24-bit color from the pixels of a clamped rectangle on a 24bpp surface */
typedef struct Rect4 {
    int32_t left;    /* 0x00 */
    int32_t top;     /* 0x04 */
    int32_t right;   /* 0x08 */
    int32_t bottom;  /* 0x0c */
} Rect4;
_Static_assert(offsetof(Rect4, left) == 0 && offsetof(Rect4, top) == 4 &&
               offsetof(Rect4, right) == 8 && offsetof(Rect4, bottom) == 0xc, "Rect4");

typedef struct Surface24 {
    void *unknown_00;   /* 0x00 */
    uint8_t *data;      /* 0x04 */
    int32_t stride;     /* 0x08 */
} Surface24;
_Static_assert(offsetof(Surface24, data) == 4 && offsetof(Surface24, stride) == 8, "Surface24");

/* pixel - color, each byte clamped at 0 */
static uint32_t SubtractPixel(uint32_t pixel, uint32_t color)
{
    uint32_t inverted = ~pixel;
    uint32_t shared = inverted & color;
    uint32_t mask = ((inverted ^ color) & 0xfefefeu) + shared * 2u;
    mask = (mask >> 8) & 0x10101u;
    mask = (mask + 0x7f7f7fu) ^ 0x7f7f7fu;
    return (mask | pixel) - (mask | color);
}

GAME_FN(0x4f73a0, CDECLCALL, uint32_t, Surface_DarkenRect24, (uint32_t unused, Surface24 *surf, uint32_t color, Rect4 *in_rect)) {
    int32_t rectbuf[4];
    uint32_t rv = CALL(Canvas_ClipRect, surf, rectbuf, in_rect);
    Rect4 *rect = (Rect4 *)rv;
    int32_t stride = surf->stride;
    uint8_t *data = surf->data;
    int32_t left = rect->left;
    int32_t top = rect->top;
    int32_t width = rect->right - left;
    int32_t bottom = rect->bottom;
    int32_t groups = width >> 3;
    int32_t tail = width & 7;
    uint32_t dark = color & 0xffffffu;
    int32_t rows;
    uint8_t *row;

    if (top >= bottom)
        return 0;

    rows = bottom - top;
    row = (uint8_t *)((uint32_t)data + (uint32_t)top * (uint32_t)stride + (uint32_t)left * 3u);

    while (rows != 0) {
        uint8_t *p = row;

        if (groups > 0) {
            int32_t count = groups;
            do {
                uint8_t *q = p + 3;
                uint32_t v;

                v = SubtractPixel(*(uint32_t *)p & 0xffffffu, dark);
                CALL(Pixel24_Store, p, v);
                v = SubtractPixel(*(uint32_t *)q & 0xffffffu, dark);
                CALL(Pixel24_Store, q, v);
                v = SubtractPixel(*(uint32_t *)(q + 3) & 0xffffffu, dark);
                CALL(Pixel24_Store, q + 3, v);
                v = SubtractPixel(*(uint32_t *)(q + 6) & 0xffffffu, dark);
                CALL(Pixel24_Store, q + 6, v);
                v = SubtractPixel(*(uint32_t *)(q + 9) & 0xffffffu, dark);
                CALL(Pixel24_Store, q + 9, v);
                v = SubtractPixel(*(uint32_t *)(q + 0xc) & 0xffffffu, dark);
                CALL(Pixel24_Store, q + 0xc, v);
                v = SubtractPixel(*(uint32_t *)(q + 0xf) & 0xffffffu, dark);
                *(uint16_t *)(q + 0xf) = (uint16_t)v;
                *(uint8_t *)(q + 0x11) = (uint8_t)(v >> 16);
                v = SubtractPixel(*(uint32_t *)(q + 0x12) & 0xffffffu, dark);
                *(uint16_t *)(q + 0x12) = (uint16_t)v;
                *(uint8_t *)(q + 0x14) = (uint8_t)(v >> 16);

                p += 0x18;
                count--;
            } while (count != 0);
        }

        if (tail > 0) {
            int32_t count = tail;
            do {
                uint32_t raw = *(uint32_t *)p;
                uint32_t v;
                p += 3;
                v = SubtractPixel(raw & 0xffffffu, dark);
                *(uint16_t *)(p - 3) = (uint16_t)v;
                *(uint8_t *)(p - 1) = (uint8_t)(v >> 16);
                count--;
            } while (count != 0);
        }

        row = (uint8_t *)((uint32_t)row + (uint32_t)stride);
        rows--;
    }

    return 0;
}
