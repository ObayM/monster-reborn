#include "../decomp.h"

/* blends a source surface into the destination rect with fixed-point sub-pixel stepping */
static uint32_t BlendPix_49a320(uint32_t s, uint32_t d)
{
    return (s & d) + (((s ^ d) >> 1) & 0x7f7f7f);
}

GAME_FN(0x49a320, THISCALL, uint32_t, Canvas_FlipHalf,
        (uint8_t *self, uint8_t *p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6))
{
    uint8_t *blob = *(uint8_t **)(p1 + 8);
    uint32_t width, height, pitch, blobStride;
    uint8_t *src, *dst;
    uint32_t dstRowStep;

    if (CALL(Canvas_ClipFlipBlit, self, p1, p2, p3, p4, p5, p6) != 0)
        return 0;

    width  = *(uint32_t *)(self + 0x80) - *(uint32_t *)(self + 0x78);
    height = *(uint32_t *)(self + 0x84) - *(uint32_t *)(self + 0x7c);
    pitch  = *(uint32_t *)(self + 0x28);
    blobStride = *(uint32_t *)(blob + 0x28);

    dst = (uint8_t *)(pitch * *(uint32_t *)(self + 0x7c)
                      + 4 * *(uint32_t *)(self + 0x78)
                      + *(uint32_t *)(self + 8));
    src = (uint8_t *)(*(uint32_t *)(self + 0x6c) * blobStride
                      + 4 * *(uint32_t *)(self + 0x70)
                      + *(uint32_t *)(blob + 8));
    dstRowStep = pitch - (width << 2);

    if (*(uint8_t *)(self + 0x89) == 1) {
        uint32_t v68 = *(uint32_t *)(self + 0x68);
        uint32_t srcRowStep = blobStride + 4 * ((v68 << 30) - v68 + *(uint32_t *)(self + 0x70));
        uint32_t w = width, h = height;

        do {
            do {
                uint32_t s = *(uint32_t *)(src - 4);
                uint32_t d = *(uint32_t *)dst;
                src -= 4;
                *(uint32_t *)dst = BlendPix_49a320(s, d);
                dst += 4;
                w--;
            } while (w != 0);
            dst += dstRowStep;
            src += srcRowStep;
            w = width;
            h--;
        } while (h != 0);
        return 0;
    }

    {
        uint32_t a98 = *(uint32_t *)(self + 0x98);
        uint32_t srcStepPix = (0u - a98) << 2;
        uint32_t rowSrcAdd = *(uint32_t *)(self + 0xa8) * blobStride;
        uint32_t accXInit = *(uint32_t *)(self + 0x8c);
        uint32_t accXStep = *(uint32_t *)(self + 0x90);
        uint32_t accXWrap = *(uint32_t *)(self + 0x94);
        uint32_t accY = *(uint32_t *)(self + 0x9c);
        uint32_t accYStep = *(uint32_t *)(self + 0xa0);
        uint32_t accYWrap = *(uint32_t *)(self + 0xa4);
        uint32_t w = width, h = height;

        do {
            uint8_t *rowSrc = src;
            uint32_t accX = accXInit;

            do {
                uint32_t s = *(uint32_t *)(src - 4);
                uint32_t d = *(uint32_t *)dst;
                uint32_t t;

                *(uint32_t *)dst = BlendPix_49a320(s, d);
                src += srcStepPix;
                dst += 4;

                t = accX + accXStep;
                if (t < accX) {
                    src -= 4;
                    t -= accXWrap;
                }
                accX = t;
                w--;
            } while (w != 0);

            src = rowSrc + rowSrcAdd;
            dst += dstRowStep;
            w = width;

            {
                uint32_t t2 = accY + accYStep;
                if (t2 < accY) {
                    src += blobStride;
                    t2 -= accYWrap;
                }
                accY = t2;
            }
            h--;
        } while (h != 0);
    }
    return 0;
}
