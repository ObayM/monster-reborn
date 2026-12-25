#include "../decomp.h"

static uint32_t BlendPixel_499510(uint32_t src, uint32_t dst) {
    uint32_t t = (((src & dst) << 1) + ((src ^ dst) & 0xfefefe)) & 0x1010100;
    t >>= 8;
    t = (t + 0x7f7f7f) ^ 0x7f7f7f;
    return ((src + dst) - t) | t;
}

/* draws a scaled, color-keyed/blended rectangle between two surfaces and returns 0 */
GAME_FN(0x499510, THISCALL, uint32_t, Canvas_DrawAddKeyed,
        (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    uint32_t surf = *(uint32_t *)(arg1 + 8);
    uint32_t width;
    uint32_t height;
    uint32_t srcPitch;
    uint32_t self68x4;
    uint32_t srcRowAdj;
    uint32_t dstRowAdj;
    uint32_t srcPtr;
    uint32_t dstPtr;

    if (CALL(Canvas_ClipBlit, self, arg1, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    width = *(uint32_t *)(self + 0x80) - *(uint32_t *)(self + 0x78);
    height = *(uint32_t *)(self + 0x84) - *(uint32_t *)(self + 0x7c);
    srcPitch = *(uint32_t *)(surf + 0x28);
    self68x4 = *(uint32_t *)(self + 0x68) * 4;

    srcRowAdj = srcPitch - *(uint32_t *)(self + 0x70) * 4 + self68x4;
    dstRowAdj = *(uint32_t *)(self + 0x28) - width * 4;

    srcPtr = *(uint32_t *)(self + 0x6c) * srcPitch + *(uint32_t *)(surf + 8) + self68x4;
    dstPtr = *(uint32_t *)(self + 0x28) * *(uint32_t *)(self + 0x7c)
           + *(uint32_t *)(self + 0x78) * 4
           + *(uint32_t *)(self + 8);

    if (*(uint8_t *)(self + 0x89) == 1) {
        uint32_t key = *(uint32_t *)(surf + 0x50);
        uint32_t src = srcPtr;
        uint32_t dst = dstPtr;
        uint32_t inner = width;
        uint32_t outer = height;

        do {
            do {
                uint32_t s = *(uint32_t *)src;
                src += 4;
                if (s != key) {
                    uint32_t d = *(uint32_t *)dst;
                    *(uint32_t *)dst = BlendPixel_499510(s, d);
                }
                dst += 4;
            } while (--inner != 0);

            dst += dstRowAdj;
            src += srcRowAdj;
            inner = width;
        } while (--outer != 0);

        return 0;
    } else {
        uint32_t key = *(uint32_t *)(surf + 0x50);
        uint32_t srcStep = *(uint32_t *)(self + 0x98) * 4;
        uint32_t rowPreAdj = *(uint32_t *)(self + 0xa8) * srcPitch;
        uint32_t xInit = *(uint32_t *)(self + 0x8c);
        uint32_t xInc = *(uint32_t *)(self + 0x90);
        uint32_t xSub = *(uint32_t *)(self + 0x94);
        uint32_t yAcc = *(uint32_t *)(self + 0x9c);
        uint32_t yInc = *(uint32_t *)(self + 0xa0);
        uint32_t ySub = *(uint32_t *)(self + 0xa4);
        uint32_t src = srcPtr;
        uint32_t dst = dstPtr;
        uint32_t inner = width;
        uint32_t outer = height;
        uint32_t xAcc;

        do {
            uint32_t rowSrc = src;
            xAcc = xInit;

            do {
                uint32_t s = *(uint32_t *)src;
                if (s != key) {
                    uint32_t d = *(uint32_t *)dst;
                    *(uint32_t *)dst = BlendPixel_499510(s, d);
                }

                src += srcStep;
                dst += 4;

                {
                    uint32_t old = xAcc;
                    xAcc = old + xInc;
                    if (xAcc < old) {
                        src += 4;
                        xAcc -= xSub;
                    }
                }
            } while (--inner != 0);

            src = rowSrc;
            dst += dstRowAdj;
            src += rowPreAdj;
            inner = width;

            {
                uint32_t old = yAcc;
                yAcc = old + yInc;
                if (yAcc < old) {
                    src += srcPitch;
                    yAcc -= ySub;
                }
            }
        } while (--outer != 0);

        return 0;
    }
}
