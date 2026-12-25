#include "../decomp.h"

typedef struct Rect4 {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
} Rect4;
_Static_assert(offsetof(Rect4, left) == 0 && offsetof(Rect4, top) == 4 &&
               offsetof(Rect4, right) == 8 && offsetof(Rect4, bottom) == 0xc, "Rect4");

typedef struct Surf51 {
    uint32_t f0;     /* 0x00 */
    uint8_t *pixels; /* 0x04 */
    int32_t stride;  /* 0x08 */
} Surf51;
_Static_assert(offsetof(Surf51, pixels) == 4 && offsetof(Surf51, stride) == 8, "Surf51");

/* recolors a clamped rectangle of a 32bpp surface through a 256-entry palette table, zeroing alpha */
GAME_FN(0x51c870, CDECLCALL, int32_t, Surface_FadeRectRgb32,
        (uint32_t unused, Surf51 *surf, uint32_t palette, uint32_t inRect))
{
    Rect4 out;
    Rect4 *rect = (Rect4 *)CALL(Canvas_ClipRect, surf, &out, (int32_t *)inRect);

    int32_t left = rect->left;
    int32_t top = rect->top;
    int32_t right = rect->right;
    int32_t bottom = rect->bottom;
    uint8_t *pixels = surf->pixels;
    int32_t stride = surf->stride;

    int32_t width = (int32_t)((uint32_t)right - (uint32_t)left);
    int32_t blocks = width >> 3;
    uint32_t rest = (uint32_t)width & 7;

    if (top >= bottom) {
        return 0;
    }

    int32_t rows = (int32_t)((uint32_t)bottom - (uint32_t)top);
    uint8_t *row = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)pixels
                                          + (uint32_t)top * (uint32_t)stride
                                          + (uint32_t)left * 4u);
    const uint8_t *table = (const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + ((uint32_t)palette << 8));

    do {
        uint8_t *pixel = row;

        if (blocks > 0) {
            int32_t i = blocks;
            do {
                uint8_t *q = pixel;
                int k = 8;
                do {
                    q[2] = table[q[2]];
                    q[1] = table[q[1]];
                    q[0] = table[q[0]];
                    q[3] = 0;
                    q += 4;
                } while (--k != 0);
                pixel += 32;
            } while (--i != 0);
        }

        if (rest != 0) {
            uint8_t *q = pixel;
            uint32_t k = rest;
            do {
                q[2] = table[q[2]];
                q[1] = table[q[1]];
                q[0] = table[q[0]];
                q[3] = 0;
                q += 4;
            } while (--k != 0);
        }

        row += stride;
    } while (--rows != 0);

    return 0;
}
