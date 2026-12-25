#include "../decomp.h"

/* fills a clipped rectangle of a surface with a repeating 24-bit RGB color */
GAME_FN(0x4c2a30, CDECLCALL, uint32_t, Surface_FillRect24,
        (uint32_t unused, uint8_t *surface, uint32_t color, int32_t *clipRect))
{
    int32_t rect[4];
    int32_t *clip = (int32_t *)CALL(Canvas_ClipRect, surface, rect, clipRect);

    int32_t left = clip[0];
    int32_t pitch = FIELD(int32_t, surface, 8);
    uint32_t pixels = FIELD(uint32_t, surface, 4);
    int32_t top = clip[1];
    int32_t right = clip[2];
    uint32_t width = (uint32_t)right - (uint32_t)left;
    int32_t bottom = clip[3];
    uint32_t extra = width & 7u;
    int32_t groups = (int32_t)((width >> 3) |
                               ((width & 0x80000000u) ? 0xE0000000u : 0u));

    if (top < bottom) {
        uint8_t blue = (uint8_t)color;
        uint8_t green = (uint8_t)(color >> 8);
        uint8_t red = (uint8_t)(color >> 16);

        uint32_t row_addr = pixels
                          + (uint32_t)top * (uint32_t)pitch
                          + 3u * (uint32_t)left;
        uint32_t rows = (uint32_t)bottom - (uint32_t)top;

        while (rows != 0) {
            uint8_t *p = (uint8_t *)(uintptr_t)row_addr;

            if (groups > 0) {
                for (int32_t i = 0; i < groups; ++i) {
                    for (int k = 0; k < 8; ++k) {
                        p[0] = blue;
                        p[1] = green;
                        p[2] = red;
                        p += 3;
                    }
                }
            }

            if (extra != 0) {
                for (uint32_t i = 0; i < extra; ++i) {
                    p[0] = blue;
                    p[1] = green;
                    p[2] = red;
                    p += 3;
                }
            }

            row_addr += (uint32_t)pitch;
            --rows;
        }
    }

    return 0;
}
