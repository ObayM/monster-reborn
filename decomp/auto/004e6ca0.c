#include "../decomp.h"

typedef struct BitmapSurface_4e6ca0 {
    uint32_t unknown; /* 0x00 */
    uint32_t pixels;  /* 0x04 */
    int32_t stride;   /* 0x08 */
} BitmapSurface_4e6ca0;
_Static_assert(offsetof(BitmapSurface_4e6ca0, pixels) == 4 &&
               offsetof(BitmapSurface_4e6ca0, stride) == 8,
               "BitmapSurface_4e6ca0");

/* Inverts the low 24 bits of each pixel in a clipped rectangle of a bitmap surface. */
GAME_FN(0x4e6ca0, CDECLCALL, int32_t, Surface_InvertRect32,
        (uint32_t unused0, BitmapSurface_4e6ca0 *surface, uint32_t unused2, int32_t *clip))
{
    int32_t rect_buf[4];
    int32_t *rect = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, (uint8_t *)surface, rect_buf, clip);

    int32_t left = rect[0];
    uint32_t stride = (uint32_t)surface->stride;
    uint32_t base = surface->pixels;
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];

    if (top >= bottom) {
        return 0;
    }

    uint32_t width = (uint32_t)right - (uint32_t)left;
    int32_t blocks = (int32_t)((width >> 3) |
                               ((width & 0x80000000u) ? 0xE0000000u : 0u));
    uint32_t tail = width & 7u;
    uint32_t rows = (uint32_t)bottom - (uint32_t)top;

    uint32_t row_addr = base + (uint32_t)top * stride + (uint32_t)left * 4u;

    do {
        uint32_t *pixel = (uint32_t *)(uintptr_t)row_addr;

        if (blocks > 0) {
            int32_t n = blocks;
            do {
                pixel[0] = ~pixel[0] & 0xffffffu;
                pixel[1] = ~pixel[1] & 0xffffffu;
                pixel[2] = ~pixel[2] & 0xffffffu;
                pixel[3] = ~pixel[3] & 0xffffffu;
                pixel[4] = ~pixel[4] & 0xffffffu;
                pixel[5] = ~pixel[5] & 0xffffffu;
                pixel[6] = ~pixel[6] & 0xffffffu;
                pixel[7] = ~pixel[7] & 0xffffffu;
                pixel += 8;
            } while (--n != 0);
        }

        if (tail != 0) {
            uint32_t n = tail;
            do {
                *pixel = ~*pixel & 0xffffffu;
                ++pixel;
            } while (--n != 0);
        }

        row_addr += stride;
        --rows;
    } while (rows != 0);

    return 0;
}
