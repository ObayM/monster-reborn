#include "../decomp.h"

/* fits a source rectangle into a destination/limit rectangle and updates the internal rects */
GAME_FN(0x4978d0, THISCALL, uint32_t, Rect_AdjustSource_4978d0,
        (uint8_t *self, uint8_t *arg1, uint32_t arg2, uint32_t arg3,
         uint8_t *arg4, uint32_t *arg5, uint32_t *arg6))
{
    if (arg4 == 0) {
        uint32_t p = FIELD(uint32_t, arg1, 0x8) + 0xc;
        uint8_t *src = (uint8_t *)p;
        FIELD(uint32_t, self, 0x68) = FIELD(uint32_t, src, 0x0);
        FIELD(uint32_t, self, 0x6c) = FIELD(uint32_t, src, 0x4);
        FIELD(uint32_t, self, 0x70) = FIELD(uint32_t, src, 0x8);
        FIELD(uint32_t, self, 0x74) = FIELD(uint32_t, src, 0xc);
    } else {
        FIELD(uint32_t, self, 0x68) = FIELD(uint32_t, arg4, 0x0);
        FIELD(uint32_t, self, 0x6c) = FIELD(uint32_t, arg4, 0x4);
        FIELD(uint32_t, self, 0x70) = FIELD(uint32_t, arg4, 0x8);
        FIELD(uint32_t, self, 0x74) = FIELD(uint32_t, arg4, 0xc);
    }

    uint32_t *rect = (arg6 != 0) ? arg6 : (uint32_t *)(self + 0xc);
    uint32_t v;

    {
        uint32_t s = FIELD(uint32_t, self, 0xc);
        v = FIELD(uint32_t, rect, 0x0) - s;
        if ((int32_t)v < 0) FIELD(uint32_t, rect, 0x0) = s;
    }
    {
        uint32_t s = FIELD(uint32_t, self, 0x10);
        v = FIELD(uint32_t, rect, 0x4) - s;
        if ((int32_t)v < 0) FIELD(uint32_t, rect, 0x4) = s;
    }
    {
        uint32_t s = FIELD(uint32_t, self, 0x14);
        v = FIELD(uint32_t, rect, 0x8) - s;
        if ((int32_t)v > 0) FIELD(uint32_t, rect, 0x8) = s;
    }
    {
        uint32_t s = FIELD(uint32_t, self, 0x18);
        v = FIELD(uint32_t, rect, 0xc) - s;
        if ((int32_t)v > 0) FIELD(uint32_t, rect, 0xc) = s;
    }

    if (arg5 == 0 ||
        (FIELD(uint32_t, arg5, 0x0) == FIELD(uint32_t, self, 0x70) - FIELD(uint32_t, self, 0x68) &&
         FIELD(uint32_t, arg5, 0x4) == FIELD(uint32_t, self, 0x74) - FIELD(uint32_t, self, 0x6c))) {
        uint32_t width = FIELD(uint32_t, self, 0x70) - FIELD(uint32_t, self, 0x68);
        uint32_t height = FIELD(uint32_t, self, 0x74) - FIELD(uint32_t, self, 0x6c);

        FIELD(uint8_t, self, 0x89) = 1;
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                 (uint32_t)(self + 0x78), arg2, arg3,
                 arg2 + width, arg3 + height);

        v = FIELD(uint32_t, rect, 0x0) - arg2;
        if ((int32_t)v > 0) {
            FIELD(uint32_t, self, 0x68) = FIELD(uint32_t, self, 0x68) + v;
            FIELD(uint32_t, self, 0x78) = FIELD(uint32_t, rect, 0x0);
        }

        v = FIELD(uint32_t, rect, 0x4) - arg3;
        if ((int32_t)v > 0) {
            FIELD(uint32_t, self, 0x6c) = FIELD(uint32_t, self, 0x6c) + v;
            FIELD(uint32_t, self, 0x7c) = FIELD(uint32_t, rect, 0x4);
        }

        v = (width - FIELD(uint32_t, rect, 0x8)) + arg2;
        if ((int32_t)v > 0) {
            FIELD(uint32_t, self, 0x70) = FIELD(uint32_t, self, 0x70) - v;
            FIELD(uint32_t, self, 0x80) = FIELD(uint32_t, rect, 0x8);
        }

        v = (height - FIELD(uint32_t, rect, 0xc)) + arg3;
        if ((int32_t)v > 0) {
            FIELD(uint32_t, self, 0x74) = FIELD(uint32_t, self, 0x74) - v;
            FIELD(uint32_t, self, 0x84) = FIELD(uint32_t, rect, 0xc);
        }

        if ((int32_t)FIELD(uint32_t, self, 0x68) >= (int32_t)FIELD(uint32_t, self, 0x70))
            return 1;
        if ((int32_t)FIELD(uint32_t, self, 0x6c) >= (int32_t)FIELD(uint32_t, self, 0x74))
            return 1;
        return 0;
    } else {
        uint32_t bottom = arg3 + FIELD(uint32_t, arg5, 0x4);
        uint32_t right = arg2 + FIELD(uint32_t, arg5, 0x0);

        FIELD(uint8_t, self, 0x89) = 0;
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                 (uint32_t)(self + 0x78), arg2, arg3, right, bottom);

        uint32_t rectLeft0 = FIELD(uint32_t, self, 0x78);
        uint32_t rectRight0 = FIELD(uint32_t, self, 0x80);
        uint32_t rectTop = FIELD(uint32_t, self, 0x7c);
        uint32_t sourceWidth = FIELD(uint32_t, self, 0x70);
        uint32_t savedRectLeft = rectLeft0;
        uint32_t sourceTop = FIELD(uint32_t, self, 0x6c);
        uint32_t savedRectRight = rectRight0;
        uint32_t negRectWidth = rectLeft0 - rectRight0;
        uint32_t rectBottom0 = FIELD(uint32_t, self, 0x84);

        FIELD(uint32_t, self, 0x8c) = negRectWidth;
        uint32_t savedRectBottom = rectBottom0;
        uint32_t negRectHeight = rectTop - rectBottom0;
        uint32_t sourceLeft = FIELD(uint32_t, self, 0x68);

        FIELD(uint32_t, self, 0x9c) = negRectHeight;
        uint32_t savedSourceLeft = sourceLeft;
        sourceWidth = sourceWidth - sourceLeft;
        uint32_t sourceBottom = FIELD(uint32_t, self, 0x74);

        FIELD(uint32_t, self, 0x90) = sourceWidth;
        uint32_t sourceHeight = sourceBottom - sourceTop;
        uint32_t savedSourceHeight = sourceHeight;

        FIELD(uint32_t, self, 0xa0) = sourceHeight;
        uint32_t posRectWidth = 0u - negRectWidth;
        uint32_t posRectHeight = 0u - negRectHeight;

        FIELD(uint32_t, self, 0x94) = posRectWidth;
        FIELD(uint32_t, self, 0xa4) = posRectHeight;

        if (posRectWidth == 0) return 1;
        if (posRectHeight == 0) return 1;

        v = FIELD(uint32_t, rect, 0x0) - savedRectLeft;
        if ((int32_t)v > 0) {
            uint32_t val = negRectWidth + sourceWidth * v;
            FIELD(uint32_t, self, 0x8c) = val;
            if ((int32_t)val > 0) {
                int32_t q = (int32_t)val / (int32_t)posRectWidth;
                uint32_t q1 = (uint32_t)q + 1u;
                uint32_t prod = posRectWidth * q1;
                uint32_t newLeft = savedSourceLeft + q1;
                uint32_t rem = FIELD(uint32_t, self, 0x8c) - prod;
                FIELD(uint32_t, self, 0x68) = newLeft;
                FIELD(uint32_t, self, 0x8c) = rem;
            }
            FIELD(uint32_t, self, 0x78) = FIELD(uint32_t, rect, 0x0);
        }

        v = FIELD(uint32_t, rect, 0x4) - FIELD(uint32_t, self, 0x7c);
        if ((int32_t)v > 0) {
            uint32_t val = savedSourceHeight * v + negRectHeight;
            FIELD(uint32_t, self, 0x9c) = val;
            if ((int32_t)val > 0) {
                int32_t q = (int32_t)val / (int32_t)posRectHeight;
                uint32_t q1 = (uint32_t)q + 1u;
                uint32_t prod = posRectHeight * q1;
                uint32_t newTop = FIELD(uint32_t, self, 0x6c) + q1;
                uint32_t rem = FIELD(uint32_t, self, 0x9c) - prod;
                FIELD(uint32_t, self, 0x6c) = newTop;
                FIELD(uint32_t, self, 0x9c) = rem;
            }
            FIELD(uint32_t, self, 0x7c) = FIELD(uint32_t, rect, 0x4);
        }

        {
            uint32_t rr = FIELD(uint32_t, rect, 0x8);
            if ((int32_t)(savedRectRight - rr) > 0)
                FIELD(uint32_t, self, 0x80) = rr;
        }
        {
            uint32_t rb = FIELD(uint32_t, rect, 0xc);
            if ((int32_t)(savedRectBottom - rb) > 0)
                FIELD(uint32_t, self, 0x84) = rb;
        }

        if ((int32_t)FIELD(uint32_t, self, 0x68) >= (int32_t)FIELD(uint32_t, self, 0x70))
            return 1;
        if ((int32_t)FIELD(uint32_t, self, 0x6c) >= (int32_t)FIELD(uint32_t, self, 0x74))
            return 1;
        if ((int32_t)FIELD(uint32_t, self, 0x78) >= (int32_t)FIELD(uint32_t, self, 0x80))
            return 1;
        if ((int32_t)FIELD(uint32_t, self, 0x7c) >= (int32_t)FIELD(uint32_t, self, 0x84))
            return 1;

        {
            uint32_t num = FIELD(uint32_t, self, 0x90);
            uint32_t den = FIELD(uint32_t, self, 0x94);
            int32_t q = (int32_t)num / (int32_t)den;
            FIELD(uint32_t, self, 0x98) = (uint32_t)q;
            uint32_t rem = num - den * (uint32_t)q;

            uint32_t den2 = FIELD(uint32_t, self, 0xa4);
            FIELD(uint32_t, self, 0x90) = rem;

            uint32_t num2 = FIELD(uint32_t, self, 0xa0);
            int32_t q2 = (int32_t)num2 / (int32_t)den2;
            FIELD(uint32_t, self, 0xa8) = (uint32_t)q2;
            rem = num2 - den2 * (uint32_t)q2;

            uint32_t a = FIELD(uint32_t, self, 0x9c);
            FIELD(uint32_t, self, 0xa0) = rem;

            uint32_t c = FIELD(uint32_t, self, 0x8c);
            c -= 1u;
            a -= 1u;
            FIELD(uint32_t, self, 0x8c) = c;
            FIELD(uint32_t, self, 0x9c) = a;
        }

        return 0;
    }
}
