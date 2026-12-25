#include "../decomp.h"

/* draws/tiles a rectangular region from a source surface into this object, skipping pixels equal to a key color */
GAME_FN(0x499de0, THISCALL, uint32_t, Canvas_FlipKeyed,
        (void *self, void *arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    uint8_t *q;
    uint32_t r, w, h, self28, dstStride, q28, srcBase, dstBase, key;

    q = (uint8_t *)FIELD(uint32_t, arg1, 0x08);
    r = CALL(Canvas_ClipFlipBlit, self, arg1, arg2, arg3, arg4, arg5, arg6);
    if (r != 0)
        return 0;

    w = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    h = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    self28 = FIELD(uint32_t, self, 0x28);
    dstStride = self28 - (w << 2);
    q28 = FIELD(uint32_t, q, 0x28);
    srcBase = FIELD(uint32_t, self, 0x6c) * q28
            + FIELD(uint32_t, self, 0x70) * 4
            + FIELD(uint32_t, q, 0x08);
    dstBase = self28 * FIELD(uint32_t, self, 0x7c)
            + FIELD(uint32_t, self, 0x78) * 4
            + FIELD(uint32_t, self, 0x08);
    key = FIELD(uint32_t, q, 0x50);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t u = FIELD(uint32_t, self, 0x68);
        uint32_t srcStep = q28 + (((u << 30) - u + FIELD(uint32_t, self, 0x70)) << 2);
        uint8_t *src = (uint8_t *)srcBase;
        uint8_t *dst = (uint8_t *)dstBase;
        uint32_t rows = h;

        do {
            uint32_t cols = w;
            do {
                uint32_t val;
                src -= 4;
                val = *(uint32_t *)src;
                if (val != key)
                    *(uint32_t *)dst = val;
                dst += 4;
            } while (--cols != 0);
            dst += dstStride;
            src += srcStep;
        } while (--rows != 0);
        return 0;
    }

    {
        uint32_t rowSub = (0u - FIELD(uint32_t, self, 0x98)) << 2;
        uint32_t rowAdv = FIELD(uint32_t, self, 0xa8) * q28;
        uint32_t uInit = FIELD(uint32_t, self, 0x8c);
        uint32_t uInc = FIELD(uint32_t, self, 0x90);
        uint32_t uAdj = FIELD(uint32_t, self, 0x94);
        uint32_t v = FIELD(uint32_t, self, 0x9c);
        uint32_t vInc = FIELD(uint32_t, self, 0xa0);
        uint32_t vAdj = FIELD(uint32_t, self, 0xa4);
        uint8_t *srcRow = (uint8_t *)srcBase;
        uint8_t *dst = (uint8_t *)dstBase;
        uint32_t rows = h;

        do {
            uint32_t cols = w;
            uint32_t u = uInit;
            uint8_t *p = srcRow;

            do {
                uint32_t val = *(uint32_t *)(p - 4);
                uint32_t un;
                p += rowSub;
                if (val != key)
                    *(uint32_t *)dst = val;
                dst += 4;
                un = u + uInc;
                if (un < u) {
                    p -= 4;
                    un -= uAdj;
                }
                u = un;
            } while (--cols != 0);
            dst += dstStride;
            srcRow = srcRow + rowAdv;
            {
                uint32_t vn = v + vInc;
                if (vn < v) {
                    srcRow += q28;
                    vn -= vAdj;
                }
                v = vn;
            }
        } while (--rows != 0);
        return 0;
    }
}
