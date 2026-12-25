#include "../decomp.h"

/* Remaps the three low bytes of every 32-bit pixel inside a clamped rect through a 256-byte
   palette table at Pixel_MulTable + index*256, and zeroes the high byte of each pixel. */
typedef struct PixelBuf PixelBuf;
struct PixelBuf {
    uint32_t unknown; /* 0x00 */
    uint8_t *base;    /* 0x04 */
    int32_t stride;   /* 0x08 */
};
_Static_assert(offsetof(PixelBuf, base) == 4 && offsetof(PixelBuf, stride) == 8, "PixelBuf");

static uint8_t remap_lookup_51cae0(uint32_t off, uint8_t v)
{
    return *(const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + off + (uint32_t)v);
}

static void remap_pixel_51cae0(uint8_t *p, uint32_t off)
{
    uint8_t v;
    v = remap_lookup_51cae0(off, p[0]);
    p[0] = v;
    v = remap_lookup_51cae0(off, p[1]);
    p[1] = v;
    v = remap_lookup_51cae0(off, p[2]);
    p[3] = 0;
    p[2] = v;
}

GAME_FN(0x51cae0, CDECLCALL, uint32_t, Surface_FadeRectBgr32,
        (uint32_t unused, PixelBuf *buf, int32_t tableIndex, int32_t *rectIn))
{
    int32_t rectLocal[4];
    uint32_t ret = CALL(Canvas_ClipRect, (uint8_t *)buf, (int32_t *)rectLocal, rectIn);
    int32_t *r = (int32_t *)(uintptr_t)ret;
    int32_t left = r[0];
    int32_t stride = buf->stride;
    uint8_t *base = buf->base;
    int32_t top = r[1];
    int32_t width = r[2] - left;
    int32_t bottom = r[3];
    int32_t groups = width >> 3;
    int32_t rem = width & 7;
    uint32_t off;
    int32_t rows;
    uint8_t *row;

    if (top >= bottom)
        return 0;

    off = (uint32_t)tableIndex << 8;
    rows = bottom - top;
    row = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)base
                                 + (uint32_t)top * (uint32_t)stride
                                 + (uint32_t)left * 4u);
    do {
        uint8_t *p = row;
        int32_t g, i;
        for (g = groups; g > 0; --g) {
            for (i = 0; i < 8; ++i) {
                remap_pixel_51cae0(p + i * 4, off);
            }
            p += 32;
        }
        for (i = rem; i > 0; --i) {
            remap_pixel_51cae0(p, off);
            p += 4;
        }
        row = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)row + (uint32_t)stride);
        --rows;
    } while (rows != 0);
    return 0;
}
