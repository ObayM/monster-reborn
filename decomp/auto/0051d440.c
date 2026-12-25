#include "../decomp.h"

/* just what the fading loop needs about a surface: its pixels and their row stride */
typedef struct PixelBuffer {
    uint32_t field_00;  /* 0x00 */
    uint8_t *pixels;    /* 0x04 */
    int32_t stride;     /* 0x08 */
} PixelBuffer;

_Static_assert(offsetof(PixelBuffer, pixels) == 4 &&
               offsetof(PixelBuffer, stride) == 8, "PixelBuffer");

/* Maps the blue, green and red bytes of one pixel through the table and makes it opaque. */
static void FadePixelRgba32(uint32_t pixel_addr, const uint8_t *table)
{
    uint8_t *pixel = (uint8_t *)(uintptr_t)pixel_addr;
    uint8_t faded;

    faded = table[pixel[2]];
    pixel[2] = faded;
    faded = table[pixel[1]];
    pixel[1] = faded;
    faded = table[pixel[0]];
    pixel[3] = 0xff;
    pixel[0] = faded;
}

/* clamps a rectangle, applies a 256-entry palette table to RGB bytes, and forces alpha to 0xff */
GAME_FN(0x51d440, CDECLCALL, uint32_t, Surface_FadeRectRgba32,
        (uint32_t unused_param, PixelBuffer *surface, uint32_t table_set, int32_t *clip_in))
{
    int32_t rect[4];
    uint32_t result = CALL(Canvas_ClipRect, surface, rect, clip_in);
    int32_t *bounds = (int32_t *)(uintptr_t)result;

    int32_t left = bounds[0];
    int32_t top = bounds[1];
    int32_t right = bounds[2];
    int32_t bottom = bounds[3];
    int32_t width = (int32_t)((uint32_t)right - (uint32_t)left);
    int32_t groups = width >> 3;
    uint32_t leftover = (uint32_t)width & 7u;

    uint8_t *pixels = surface->pixels;
    int32_t stride = surface->stride;

    if (top < bottom) {
        uint32_t rows = (uint32_t)bottom - (uint32_t)top;
        uint32_t row_addr = (uint32_t)(uintptr_t)pixels
                          + (uint32_t)top * (uint32_t)stride
                          + (uint32_t)left * 4u;
        const uint8_t *table =
            (const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + (table_set << 8));

        do {
            uint32_t pixel_addr = row_addr;

            if (groups > 0) {
                uint32_t remaining_groups = (uint32_t)groups;
                do {
                    uint32_t i;
                    for (i = 0; i < 8u; i++) {
                        FadePixelRgba32(pixel_addr + i * 4u, table);
                    }
                    pixel_addr += 0x20u;
                } while (--remaining_groups != 0);
            }

            if (leftover != 0) {
                uint32_t remaining_pixels = leftover;
                do {
                    FadePixelRgba32(pixel_addr, table);
                    pixel_addr += 4u;
                } while (--remaining_pixels != 0);
            }

            row_addr += (uint32_t)stride;
        } while (--rows != 0);
    }

    (void)unused_param;
    return 0;
}
