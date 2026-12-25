#include "../decomp.h"

/* adds a color to one pixel with saturation, byte by byte */
static uint32_t BlendPixel(uint32_t pixel, uint32_t color)
{
    uint32_t carry = ((pixel ^ color) & 0xfefefeu) + (pixel & color) * 2u;
    carry = (carry >> 8) & 0x10101u;
    carry = (carry + 0x7f7f7fu) ^ 0x7f7f7fu;
    return ((pixel - carry) + color) | carry;
}

/* blends a color into the clamped region of a surface's pixel buffer */
GAME_FN(0x4f6ed0, CDECLCALL, int32_t, Surface_LightenRect32, (uint32_t unused, uint8_t *surf, uint32_t color, int32_t *inRect))
{
    int32_t rect[4];
    uint32_t ret = CALL(Canvas_ClipRect, surf, rect, inRect);
    int32_t *clipped = (int32_t *)ret;

    int32_t left = clipped[0];
    int32_t top = clipped[1];
    int32_t right = clipped[2];
    int32_t bottom = clipped[3];

    uint32_t width = (uint32_t)right - (uint32_t)left;
    int32_t tail = (int32_t)(width & 7u);
    int32_t groups = ((int32_t)width < 0) ? -1 : ((int32_t)width >> 3);

    if (top >= bottom)
        return 0;

    uint32_t height = (uint32_t)bottom - (uint32_t)top;
    uint32_t base = FIELD(uint32_t, surf, 4);
    uint32_t stride = FIELD(uint32_t, surf, 8);

    uint32_t rowStart = base + (uint32_t)top * stride + (uint32_t)left * 4u;

    for (uint32_t y = 0; y < height; y++) {
        uint32_t at = rowStart;
        if (groups > 0) {
            for (int32_t g = 0; g < groups; g++) {
                uint32_t *px = (uint32_t *)at;
                px[0] = BlendPixel(px[0], color);
                px[1] = BlendPixel(px[1], color);
                px[2] = BlendPixel(px[2], color);
                px[3] = BlendPixel(px[3], color);
                px[4] = BlendPixel(px[4], color);
                px[5] = BlendPixel(px[5], color);
                px[6] = BlendPixel(px[6], color);
                px[7] = BlendPixel(px[7], color);
                at += 32u;
            }
        }
        if (tail > 0) {
            uint32_t *px = (uint32_t *)at;
            for (int32_t i = 0; i < tail; i++)
                px[i] = BlendPixel(px[i], color);
        }
        rowStart += stride;
    }
    return 0;
}
