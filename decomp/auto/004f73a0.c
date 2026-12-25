#include "../decomp.h"

/* blends a 24-bit color across the pixels of a clamped rectangle on a 24bpp surface */
typedef struct Rect4_4f73a0 {
    int32_t left;    /* 0x00 */
    int32_t top;     /* 0x04 */
    int32_t right;   /* 0x08 */
    int32_t bottom;  /* 0x0c */
} Rect4_4f73a0;
_Static_assert(offsetof(Rect4_4f73a0, left) == 0 && offsetof(Rect4_4f73a0, top) == 4 &&
               offsetof(Rect4_4f73a0, right) == 8 && offsetof(Rect4_4f73a0, bottom) == 0xc, "Rect4");

typedef struct Surface_4f73a0 {
    void *field0;    /* 0x00 */
    uint8_t *data;   /* 0x04 */
    int32_t stride;  /* 0x08 */
} Surface_4f73a0;
_Static_assert(offsetof(Surface_4f73a0, data) == 4 && offsetof(Surface_4f73a0, stride) == 8, "Surface");

static uint32_t BlendPixel_4f73a0(uint32_t p, uint32_t c)
{
    uint32_t a = ~p;
    uint32_t t = a & c;
    uint32_t x = ((a ^ c) & 0xfefefeu) + t * 2u;
    x = (x >> 8) & 0x10101u;
    x = (x + 0x7f7f7fu) ^ 0x7f7f7fu;
    return (x | p) - (x | c);
}

GAME_FN(0x4f73a0, CDECLCALL, uint32_t, Surface_DarkenRect24, (uint32_t unused1, Surface_4f73a0 *surf, uint32_t color, Rect4_4f73a0 *in_rect)) {
    int32_t rectbuf[4];
    uint32_t rv = CALL(Canvas_ClipRect, surf, rectbuf, in_rect);
    Rect4_4f73a0 *r = (Rect4_4f73a0 *)rv;
    int32_t stride = surf->stride;
    uint8_t *data = surf->data;
    int32_t left = r->left;
    int32_t top = r->top;
    int32_t delta = r->right - left;
    int32_t bottom = r->bottom;
    int32_t full = (delta < 0) ? (int32_t)(~((~(uint32_t)delta) >> 3)) : (int32_t)((uint32_t)delta >> 3);
    int32_t rem = delta & 7;
    uint32_t c = color & 0xffffffu;
    int32_t rows;
    uint8_t *rowbase;

    if (top >= bottom)
        return 0;

    rows = bottom - top;
    rowbase = (uint8_t *)((uint32_t)data + (uint32_t)top * (uint32_t)stride + (uint32_t)left * 3u);

    while (rows != 0) {
        uint8_t *p = rowbase;

        if (full > 0) {
            int32_t cnt = full;
            do {
                uint8_t *q = p + 3;
                uint32_t v;

                v = BlendPixel_4f73a0(*(const uint32_t *)p & 0xffffffu, c);
                CALL(Pixel24_Store, p, v);
                v = BlendPixel_4f73a0(*(const uint32_t *)q & 0xffffffu, c);
                CALL(Pixel24_Store, q, v);
                v = BlendPixel_4f73a0(*(const uint32_t *)(q + 3) & 0xffffffu, c);
                CALL(Pixel24_Store, q + 3, v);
                v = BlendPixel_4f73a0(*(const uint32_t *)(q + 6) & 0xffffffu, c);
                CALL(Pixel24_Store, q + 6, v);
                v = BlendPixel_4f73a0(*(const uint32_t *)(q + 9) & 0xffffffu, c);
                CALL(Pixel24_Store, q + 9, v);
                v = BlendPixel_4f73a0(*(const uint32_t *)(q + 0xc) & 0xffffffu, c);
                CALL(Pixel24_Store, q + 0xc, v);
                v = BlendPixel_4f73a0(*(const uint32_t *)(q + 0xf) & 0xffffffu, c);
                *(uint16_t *)(q + 0xf) = (uint16_t)v;
                *(uint8_t *)(q + 0x11) = (uint8_t)(v >> 16);
                v = BlendPixel_4f73a0(*(const uint32_t *)(q + 0x12) & 0xffffffu, c);
                *(uint16_t *)(q + 0x12) = (uint16_t)v;
                *(uint8_t *)(q + 0x14) = (uint8_t)(v >> 16);

                p += 0x18;
                cnt--;
            } while (cnt != 0);
        }

        if (rem > 0) {
            int32_t k = rem;
            do {
                uint32_t raw = *(const uint32_t *)p;
                uint32_t v;
                p += 3;
                v = BlendPixel_4f73a0(raw & 0xffffffu, c);
                *(uint16_t *)(p - 3) = (uint16_t)v;
                *(uint8_t *)(p - 1) = (uint8_t)(v >> 16);
                k--;
            } while (k != 0);
        }

        rowbase = (uint8_t *)((uint32_t)rowbase + (uint32_t)stride);
        rows--;
    }

    return 0;
}
