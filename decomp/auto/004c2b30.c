#include "../decomp.h"

/* fill a rectangle on a 32-bit-stride surface, writing the low 3 bytes of each pixel from a color */
GAME_FN(0x4c2b30, CDECLCALL, uint32_t, Surface_FillRect24In32,
        (uint32_t unused, uint8_t *surface, uint32_t color, int32_t *clipRect))
{
    int32_t rect[4];
    int32_t *clip = (int32_t *)CALL(Canvas_ClipRect, surface, rect, clipRect);
    int32_t left = clip[0];
    int32_t top = clip[1];
    int32_t width = clip[2] - left;
    int32_t bottom = clip[3];
    int32_t pitch = FIELD(int32_t, surface, 8);
    int32_t groups = width >> 3;
    int32_t rest = width & 7;
    uint16_t low = (uint16_t)color;
    uint8_t high = (uint8_t)(color >> 16);

    if (top >= bottom)
        return 0;

    uint8_t *row = FIELD(uint8_t *, surface, 4) + top * pitch + left * 4;

    for (int32_t y = top; y < bottom; ++y) {
        uint8_t *p = row;
        for (int32_t i = 0; i < groups; ++i) {
            for (int k = 0; k < 8; ++k) {
                *(uint16_t *)(p + k * 4) = low;
                p[k * 4 + 2] = high;
            }
            p += 0x20;
        }
        for (int32_t i = 0; i < rest; ++i) {
            *(uint16_t *)p = low;
            p[2] = high;
            p += 4;
        }
        row += pitch;
    }
    return 0;
}
