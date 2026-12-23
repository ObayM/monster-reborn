#include "../decomp.h"

static int32_t Abs32_424ca0(uint32_t v) {
    uint32_t sign = 0u - (v >> 31);
    return (int32_t)((v ^ sign) - sign);
}

/* draws a thick line by stepping a Bresenham line and painting horizontal one-pixel-high rects */
GAME_FN(0x424ca0, CDECLCALL, uint32_t, DrawThickLine_424ca0,
    (uint32_t *pObj, uint32_t param2, const int32_t *pStart, const int32_t *pEnd, int32_t thickness))
{
    uint32_t x0, y0, x1, y1;
    uint32_t dx, dy;
    int32_t absdx, absdy;
    uint32_t dir;
    uint32_t endX, endY;
    uint32_t err;
    int32_t half;
    uint32_t rect[4];
    uint32_t x2, xHigh, yHigh, yBottom;
    uint32_t oldX0, oldY0;
    uint32_t vtbl, fn;

    x0 = (uint32_t)pStart[0];
    y0 = (uint32_t)pStart[1];
    x1 = (uint32_t)pEnd[0];
    y1 = (uint32_t)pEnd[1];

    dx = x1 - x0;
    dy = y1 - y0;
    absdx = Abs32_424ca0(dx);
    absdy = Abs32_424ca0(dy);

    if ((int32_t)x0 < (int32_t)x1 && (int32_t)y0 < (int32_t)y1)
        dir = 1u;
    else
        dir = 0xffffffffu;

    if (absdx > absdy) {
        endX = x1;
        if ((int32_t)x0 > (int32_t)x1) {
            oldX0 = x0;
            if ((int32_t)y0 > (int32_t)y1)
                dir = 1u;
            x0 = x1;
            endX = oldX0;
            y0 = y1;
        }

        err = (uint32_t)(absdx / 2);
        if ((int32_t)x0 > (int32_t)endX)
            return 0;

        half = thickness / 2;
        x2 = x0 + (uint32_t)half;
        yHigh = y0 + 1u;
        do {
            CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                (uint32_t)rect, x0 - (uint32_t)half, y0, x2, yHigh);

            vtbl = pObj[0];
            fn = *(uint32_t *)(vtbl + 0x0c);
            CALL_THIS(fn, pObj, param2, 0u, 0u, 0u, 0u, (uint32_t)rect);

            err -= (uint32_t)absdy;
            if (err & 0x80000000u) {
                err += (uint32_t)absdx;
                y0 += dir;
                yHigh += dir;
            }
            x0++;
            x2++;
        } while ((int32_t)x0 <= (int32_t)endX);
        return 0;
    } else {
        endY = y1;
        if ((int32_t)y0 > (int32_t)y1) {
            oldY0 = y0;
            if ((int32_t)x0 > (int32_t)x1)
                dir = 1u;
            y0 = y1;
            endY = oldY0;
            x0 = x1;
        }

        err = (uint32_t)(absdy / 2);
        if ((int32_t)y0 > (int32_t)endY)
            return 0;

        half = thickness / 2;
        xHigh = x0 + (uint32_t)half;
        yBottom = y0 + 1u;
        do {
            CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                (uint32_t)rect, x0 - (uint32_t)half, y0, xHigh, yBottom);

            vtbl = pObj[0];
            fn = *(uint32_t *)(vtbl + 0x0c);
            CALL_THIS(fn, pObj, param2, 0u, 0u, 0u, 0u, (uint32_t)rect);

            err -= (uint32_t)absdx;
            if (err & 0x80000000u) {
                err += (uint32_t)absdy;
                x0 += dir;
                xHigh += dir;
            }
            y0++;
            yBottom++;
        } while ((int32_t)y0 <= (int32_t)endY);
        return 0;
    }
}
