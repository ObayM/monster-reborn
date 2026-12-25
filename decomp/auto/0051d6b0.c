#include "../decomp.h"

/* Remaps the RGB bytes of a surface rectangle through a palette row and forces alpha to 0xff. */
typedef struct SurfaceView SurfaceView;
struct SurfaceView {
    uint32_t unknown0; /* 0x00 */
    uint8_t *data;     /* 0x04 */
    int32_t stride;    /* 0x08 */
};
_Static_assert(offsetof(SurfaceView, data) == 4 && offsetof(SurfaceView, stride) == 8, "SurfaceView");

static void RemapOnePixel(uint8_t *p, const uint8_t *pal) {
    p[0] = pal[p[0]];
    p[1] = pal[p[1]];
    uint8_t b = pal[p[2]];
    p[3] = 0xff;
    p[2] = b;
}

GAME_FN(0x51d6b0, CDECLCALL, uint32_t, Surface_FadeRectBgra32,
        (uint32_t unused, SurfaceView *surface, uint32_t paletteIndex, int32_t *inRect)) {
    int32_t rectbuf[4];
    uint32_t ret = CALL(Canvas_ClipRect, surface, rectbuf, inRect);
    int32_t *rect = (int32_t *)(uintptr_t)ret;

    int32_t left = rect[0];
    int32_t stride = surface->stride;
    uint8_t *data = surface->data;
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t width = (int32_t)((uint32_t)right - (uint32_t)left);
    int32_t bottom = rect[3];
    int32_t full = width >> 3;
    int32_t rem = (int32_t)((uint32_t)width & 7u);

    if (top >= bottom) {
        return 0;
    }

    uint32_t rows = (uint32_t)bottom - (uint32_t)top;
    uint32_t row_addr = (uint32_t)(uintptr_t)data
                      + (uint32_t)top * (uint32_t)stride
                      + (uint32_t)left * 4u;
    const uint8_t *pal = (const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + (paletteIndex << 8));

    for (uint32_t r = rows; r != 0; r--) {
        uint8_t *p = (uint8_t *)(uintptr_t)row_addr;
        if (full > 0) {
            for (int32_t n = full; n != 0; n--) {
                RemapOnePixel(p + 0, pal);
                RemapOnePixel(p + 4, pal);
                RemapOnePixel(p + 8, pal);
                RemapOnePixel(p + 12, pal);
                RemapOnePixel(p + 16, pal);
                RemapOnePixel(p + 20, pal);
                RemapOnePixel(p + 24, pal);
                RemapOnePixel(p + 28, pal);
                p += 32;
            }
        }
        if (rem > 0) {
            for (int32_t n = rem; n != 0; n--) {
                RemapOnePixel(p, pal);
                p += 4;
            }
        }
        row_addr += (uint32_t)stride;
    }
    return 0;
}
