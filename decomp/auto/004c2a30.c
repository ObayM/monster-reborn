#include "../decomp.h"

/* fills a clipped rectangle of a surface with a repeating 24-bit RGB color */
GAME_FN(0x4c2a30, CDECLCALL, uint32_t, Surface_FillRectRGB_4c2a30,
        (uint32_t unused, uint8_t *surface, uint32_t color, int32_t *clipRect))
{
    int32_t rect[4];
    int32_t *r = (int32_t *)CALL_THIS(0x496c10, surface, rect, clipRect);

    int32_t x0 = r[0];
    int32_t stride = FIELD(int32_t, surface, 8);
    uint32_t base = FIELD(uint32_t, surface, 4);
    int32_t y0 = r[1];
    int32_t x1 = r[2];
    uint32_t width_u = (uint32_t)x1 - (uint32_t)x0;
    int32_t y1 = r[3];
    uint32_t rem = width_u & 7u;
    int32_t count8 = (int32_t)((width_u >> 3) |
                               ((width_u & 0x80000000u) ? 0xE0000000u : 0u));

    if (y0 < y1) {
        uint8_t c0 = (uint8_t)color;
        uint8_t c1 = (uint8_t)(color >> 8);
        uint8_t c2 = (uint8_t)(color >> 16);

        uint32_t rowAddr = base
                         + (uint32_t)y0 * (uint32_t)stride
                         + 3u * (uint32_t)x0;
        uint32_t rows = (uint32_t)y1 - (uint32_t)y0;

        while (rows != 0) {
            uint8_t *p = (uint8_t *)(uintptr_t)rowAddr;

            if (count8 > 0) {
                for (int32_t i = 0; i < count8; ++i) {
                    for (int k = 0; k < 8; ++k) {
                        p[0] = c0;
                        p[1] = c1;
                        p[2] = c2;
                        p += 3;
                    }
                }
            }

            if (rem != 0) {
                for (uint32_t i = 0; i < rem; ++i) {
                    p[0] = c0;
                    p[1] = c1;
                    p[2] = c2;
                    p += 3;
                }
            }

            rowAddr += (uint32_t)stride;
            --rows;
        }
    }

    return 0;
}
