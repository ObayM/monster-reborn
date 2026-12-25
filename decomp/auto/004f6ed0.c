#include "../decomp.h"

static uint32_t BlendPixel_4f6ed0(uint32_t x, uint32_t c)
{
    uint32_t m = ((x ^ c) & 0xfefefeu) + (x & c) * 2u;
    m = (m >> 8) & 0x10101u;
    m = (m + 0x7f7f7fu) ^ 0x7f7f7fu;
    return ((x - m) + c) | m;
}

/* blends a color into the clamped region of a surface's pixel buffer */
GAME_FN(0x4f6ed0, CDECLCALL, int32_t, Surface_LightenRect32, (uint32_t unused, uint8_t *surf, uint32_t color, int32_t *inRect))
{
    int32_t rect[4];
    uint32_t ret = CALL(Canvas_ClipRect, surf, rect, inRect);
    int32_t *r = (int32_t *)ret;

    int32_t x0 = r[0];
    int32_t y0 = r[1];
    int32_t x1 = r[2];
    int32_t y1 = r[3];

    uint32_t width = (uint32_t)x1 - (uint32_t)x0;
    int32_t rem = (int32_t)(width & 7u);
    int32_t groups = ((int32_t)width < 0) ? -1 : ((int32_t)width >> 3);

    if (y0 >= y1)
        return 0;

    uint32_t height = (uint32_t)y1 - (uint32_t)y0;
    uint32_t base = FIELD(uint32_t, surf, 4);
    uint32_t stride = FIELD(uint32_t, surf, 8);

    uint32_t rowPtr = base + (uint32_t)y0 * stride + (uint32_t)x0 * 4u;

    for (uint32_t row = 0; row < height; row++) {
        uint32_t p = rowPtr;
        if (groups > 0) {
            for (int32_t g = 0; g < groups; g++) {
                uint32_t *pp = (uint32_t *)p;
                pp[0] = BlendPixel_4f6ed0(pp[0], color);
                pp[1] = BlendPixel_4f6ed0(pp[1], color);
                pp[2] = BlendPixel_4f6ed0(pp[2], color);
                pp[3] = BlendPixel_4f6ed0(pp[3], color);
                pp[4] = BlendPixel_4f6ed0(pp[4], color);
                pp[5] = BlendPixel_4f6ed0(pp[5], color);
                pp[6] = BlendPixel_4f6ed0(pp[6], color);
                pp[7] = BlendPixel_4f6ed0(pp[7], color);
                p += 32u;
            }
        }
        if (rem > 0) {
            uint32_t *pp = (uint32_t *)p;
            for (int32_t i = 0; i < rem; i++) {
                pp[i] = BlendPixel_4f6ed0(pp[i], color);
            }
        }
        rowPtr += stride;
    }
    return 0;
}
