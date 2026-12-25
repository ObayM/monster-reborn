#include "../types/surface.h"

static int32_t Abs32_424ca0(uint32_t v) {
    uint32_t sign = 0u - (v >> 31);
    return (int32_t)((v ^ sign) - sign);
}

/* draws a thick line by stepping a Bresenham line and painting horizontal one-pixel-high rects */
GAME_FN(0x424ca0, CDECLCALL, uint32_t, Surface_DrawThickLine,
    (Surface *surface, uint32_t dest, const int32_t *start, const int32_t *end, int32_t thickness))
{
    uint32_t rect[4];
    int32_t x0 = start[0];
    int32_t y0 = start[1];
    int32_t x1 = end[0];
    int32_t y1 = end[1];
    int32_t dx = x1 - x0;
    int32_t dy = y1 - y0;
    int32_t absdx = Abs32_424ca0(dx);
    int32_t absdy = Abs32_424ca0(dy);
    int32_t step = (x0 < x1 && y0 < y1) ? 1 : -1;

    if (absdx > absdy) {
        int32_t lastX = x1;
        if (x0 > x1) {
            if (y0 > y1)
                step = 1;
            lastX = x0;
            x0 = x1;
            y0 = y1;
        }

        int32_t err = absdx / 2;
        if (x0 > lastX)
            return 0;

        int32_t half = thickness / 2;
        int32_t right = x0 + half;
        int32_t bottom = y0 + 1;
        do {
            WIN32(SetRect, rect, x0 - half, y0, right, bottom);
            VCALL(surface, SURFACE_DRAW, dest, 0, 0, 0, 0, rect);

            err -= absdy;
            if (err < 0) {
                err += absdx;
                y0 += step;
                bottom += step;
            }
            x0++;
            right++;
        } while (x0 <= lastX);
        return 0;
    } else {
        int32_t lastY = y1;
        if (y0 > y1) {
            if (x0 > x1)
                step = 1;
            lastY = y0;
            y0 = y1;
            x0 = x1;
        }

        int32_t err = absdy / 2;
        if (y0 > lastY)
            return 0;

        int32_t half = thickness / 2;
        int32_t right = x0 + half;
        int32_t bottom = y0 + 1;
        do {
            WIN32(SetRect, rect, x0 - half, y0, right, bottom);
            VCALL(surface, SURFACE_DRAW, dest, 0, 0, 0, 0, rect);

            err -= absdx;
            if (err < 0) {
                err += absdy;
                x0 += step;
                right += step;
            }
            y0++;
            bottom++;
        } while (y0 <= lastY);
        return 0;
    }
}
