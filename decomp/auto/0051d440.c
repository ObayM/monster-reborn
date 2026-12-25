#include "../decomp.h"

typedef struct PixelBuffer_51d440 {
    uint32_t field_00;  /* 0x00 */
    uint8_t *pixels;    /* 0x04 */
    int32_t stride;     /* 0x08 */
} PixelBuffer_51d440;

_Static_assert(offsetof(PixelBuffer_51d440, pixels) == 4 &&
               offsetof(PixelBuffer_51d440, stride) == 8, "PixelBuffer_51d440");

static void TransformPixel_51d440(uint32_t addr, const uint8_t *lut)
{
    uint8_t *px = (uint8_t *)(uintptr_t)addr;
    uint8_t v;

    v = lut[px[2]];
    px[2] = v;
    v = lut[px[1]];
    px[1] = v;
    v = lut[px[0]];
    px[3] = 0xff;
    px[0] = v;
}

/* clamps a rectangle, applies a 256-entry palette table to RGB bytes, and forces alpha to 0xff */
GAME_FN(0x51d440, CDECLCALL, uint32_t, Surface_FadeRectRgba32,
        (uint32_t unused_param, PixelBuffer_51d440 *surface, uint32_t table_set, int32_t *clip_in))
{
    int32_t rect[4];
    uint32_t call_result = CALL(Canvas_ClipRect, surface, rect, clip_in);
    int32_t *r = (int32_t *)(uintptr_t)call_result;

    int32_t left = r[0];
    int32_t top = r[1];
    int32_t right = r[2];
    int32_t bottom = r[3];
    int32_t width = (int32_t)((uint32_t)right - (uint32_t)left);
    int32_t groups = width >> 3;
    uint32_t remainder = (uint32_t)width & 7u;

    uint8_t *pixels = surface->pixels;
    int32_t stride = surface->stride;

    if (top < bottom) {
        uint32_t rows = (uint32_t)bottom - (uint32_t)top;
        uint32_t row_addr = (uint32_t)(uintptr_t)pixels
                          + (uint32_t)top * (uint32_t)stride
                          + (uint32_t)left * 4u;
        const uint8_t *lut =
            (const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + (table_set << 8));

        do {
            uint32_t p = row_addr;

            if (groups > 0) {
                uint32_t g = (uint32_t)groups;
                do {
                    uint32_t i;
                    for (i = 0; i < 8u; i++) {
                        TransformPixel_51d440(p + i * 4u, lut);
                    }
                    p += 0x20u;
                } while (--g != 0);
            }

            if (remainder != 0) {
                uint32_t n = remainder;
                do {
                    TransformPixel_51d440(p, lut);
                    p += 4u;
                } while (--n != 0);
            }

            row_addr += (uint32_t)stride;
        } while (--rows != 0);
    }

    (void)unused_param;
    return 0;
}
