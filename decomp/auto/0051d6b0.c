#include "../decomp.h"

/* Remaps the RGB bytes of a surface rectangle through a palette row and forces alpha to 0xff. */
typedef struct SurfaceView SurfaceView;
struct SurfaceView {
    uint32_t unknown0; /* 0x00 */
    uint8_t *data;     /* 0x04 */
    int32_t stride;    /* 0x08 */
};
_Static_assert(offsetof(SurfaceView, data) == 4 && offsetof(SurfaceView, stride) == 8, "SurfaceView");

static void RemapOnePixel(uint8_t *pixel, const uint8_t *pal) {
    pixel[0] = pal[pixel[0]];
    pixel[1] = pal[pixel[1]];
    uint8_t blue = pal[pixel[2]];
    pixel[3] = 0xff;
    pixel[2] = blue;
}

GAME_FN(0x51d6b0, CDECLCALL, uint32_t, Surface_FadeRectBgra32,
        (uint32_t unused, SurfaceView *surface, uint32_t paletteIndex, int32_t *inRect)) {
    int32_t clip[4];
    int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, surface, clip, inRect);

    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];
    int32_t width = (int32_t)((uint32_t)right - (uint32_t)left);
    int32_t full = width >> 3;
    int32_t rem = (int32_t)((uint32_t)width & 7u);

    if (top >= bottom) {
        return 0;
    }

    int32_t stride = surface->stride;
    uint32_t rows = (uint32_t)bottom - (uint32_t)top;
    uint32_t row_addr = (uint32_t)(uintptr_t)surface->data
                      + (uint32_t)top * (uint32_t)stride
                      + (uint32_t)left * 4u;
    const uint8_t *pal = (const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + (paletteIndex << 8));

    for (uint32_t row = rows; row != 0; row--) {
        uint8_t *pixel = (uint8_t *)(uintptr_t)row_addr;
        if (full > 0) {
            for (int32_t n = full; n != 0; n--) {
                RemapOnePixel(pixel + 0, pal);
                RemapOnePixel(pixel + 4, pal);
                RemapOnePixel(pixel + 8, pal);
                RemapOnePixel(pixel + 12, pal);
                RemapOnePixel(pixel + 16, pal);
                RemapOnePixel(pixel + 20, pal);
                RemapOnePixel(pixel + 24, pal);
                RemapOnePixel(pixel + 28, pal);
                pixel += 32;
            }
        }
        if (rem > 0) {
            for (int32_t n = rem; n != 0; n--) {
                RemapOnePixel(pixel, pal);
                pixel += 4;
            }
        }
        row_addr += (uint32_t)stride;
    }
    return 0;
}
