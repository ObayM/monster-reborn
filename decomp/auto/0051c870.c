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
        (uint32_t unused1, Surf51 *surf, uint32_t palette, uint32_t inRect))
{
    Rect4 out;
    Rect4 *rc = (Rect4 *)CALL(Canvas_ClipRect, surf, &out, (int32_t *)inRect);

    int32_t a = rc->left;
    int32_t b = rc->top;
    int32_t c = rc->right;
    int32_t d = rc->bottom;
    uint8_t *pixels = surf->pixels;
    int32_t stride = surf->stride;

    int32_t width = (int32_t)((uint32_t)c - (uint32_t)a);
    int32_t blocks = width >> 3;
    uint32_t rem = (uint32_t)width & 7;

    if (b >= d) {
        return 0;
    }

    int32_t rows = (int32_t)((uint32_t)d - (uint32_t)b);
    uint8_t *rowptr = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)pixels
                                            + (uint32_t)b * (uint32_t)stride
                                            + (uint32_t)a * 4u);
    const uint8_t *tbl = (const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + ((uint32_t)palette << 8));

    do {
        uint8_t *ps = rowptr;

        if (blocks > 0) {
            int32_t i = blocks;
            do {
                uint8_t *q = ps;
                int k = 8;
                do {
                    q[2] = tbl[q[2]];
                    q[1] = tbl[q[1]];
                    q[0] = tbl[q[0]];
                    q[3] = 0;
                    q += 4;
                } while (--k != 0);
                ps += 32;
            } while (--i != 0);
        }

        if (rem != 0) {
            uint8_t *q = ps;
            uint32_t k = rem;
            do {
                q[2] = tbl[q[2]];
                q[1] = tbl[q[1]];
                q[0] = tbl[q[0]];
                q[3] = 0;
                q += 4;
            } while (--k != 0);
        }

        rowptr += stride;
    } while (--rows != 0);

    return 0;
}
