#include "../decomp.h"

/* blends a color-keyed 2D pixel block from a source surface into the destination surface */
static uint32_t BlendPixel_49a500(uint32_t src, uint32_t dst, uint32_t t6, uint32_t t5, uint32_t t45)
{
    uint32_t src_lo = ((src >> 8) | (src << 24)) & 0xff0000ffu;
    uint32_t mid = ((src & 0xff0000u) >> 16) | ((dst & 0xff0000u) << 8);

    uint64_t prod1 = (uint64_t)src_lo * (uint64_t)t6;
    uint32_t P = ((uint32_t)prod1 & 0xff00u) | ((uint32_t)(prod1 >> 32) >> 24);

    uint64_t prod2 = (uint64_t)mid * (uint64_t)t45;
    uint32_t low2 = (uint32_t)prod2;
    uint32_t high2 = (uint32_t)(prod2 >> 32);
    P = ((low2 & 0xff00u) << 8) | P;
    uint32_t ecx = (high2 & 0xff000000u) >> 8;

    uint32_t dst_lo = ((dst >> 8) | (dst << 24)) & 0xff0000ffu;
    uint64_t prod3 = (uint64_t)dst_lo * (uint64_t)t5;
    uint32_t Q = (((uint32_t)prod3 & 0xff00u) | ((uint32_t)(prod3 >> 32) >> 24)) | ecx;

    uint32_t r = ((P & Q) << 1) + ((P ^ Q) & 0xfefefeu);
    r &= 0x01010100u;
    r >>= 8;
    r += 0x7f7f7fu;
    r ^= 0x7f7f7fu;

    return ((P + Q) - r) | r;
}

GAME_FN(0x49a500, THISCALL, uint32_t, Canvas_FlipMixKeyed,
        (uint8_t *self, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5,
         uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9))
{
    uint32_t srcObj = *(uint32_t *)((uint8_t *)p2 + 8);

    if (CALL(Canvas_ClipFlipBlit, self, p2, p3, p4, p7, p8, p9) != 0)
        return 0;

    uint32_t this78 = *(uint32_t *)(self + 0x78);
    uint32_t this80 = *(uint32_t *)(self + 0x80);
    uint32_t this84 = *(uint32_t *)(self + 0x84);
    uint32_t width = this80 - this78;
    uint32_t this7c = *(uint32_t *)(self + 0x7c);
    uint32_t height = this84 - this7c;
    uint32_t this28 = *(uint32_t *)(self + 0x28);
    uint32_t this28_7c = this28 * this7c;
    uint32_t width4 = width << 2;
    uint32_t destStrideDelta = this28 - width4;

    uint32_t srcStride = *(uint32_t *)(srcObj + 0x28);
    uint32_t this6c = *(uint32_t *)(self + 0x6c);
    uint32_t this6c_src = this6c * srcStride;
    uint32_t this70 = *(uint32_t *)(self + 0x70);
    uint32_t sourceBase = this6c_src + (this70 << 2) + *(uint32_t *)(srcObj + 8);

    uint32_t this78_reload = *(uint32_t *)(self + 0x78);
    uint32_t destBase = this28_7c + (this78_reload << 2) + *(uint32_t *)(self + 8);

    uint8_t mode = *(uint8_t *)(self + 0x89);

    if (mode == 1) {
        uint32_t key = *(uint32_t *)(srcObj + 0x50);
        uint32_t this68 = *(uint32_t *)(self + 0x68);

        uint32_t tmp = (this68 << 30) - this68;
        tmp += this70;
        uint32_t srcRowAdj = srcStride + (tmp << 2);

        uint32_t t6 = ((p6 >> 8) | (p6 << 24)) & 0xff0000ffu;
        uint32_t t5 = ((p5 >> 8) | (p5 << 24)) & 0xff0000ffu;
        uint32_t t45 = ((p6 & 0xff0000u) >> 16) | ((p5 & 0xff0000u) << 8);

        uint32_t srcPtr = sourceBase;
        uint32_t dstPtr = destBase;
        uint32_t inner = width;
        uint32_t outer = height;

        do {
            do {
                uint32_t src = *(uint32_t *)(srcPtr - 4);
                srcPtr -= 4;

                if (src != key) {
                    uint32_t dst = *(uint32_t *)(dstPtr);
                    *(uint32_t *)(dstPtr) = BlendPixel_49a500(src, dst, t6, t5, t45);
                }

                dstPtr += 4;
            } while (--inner != 0);

            dstPtr += destStrideDelta;
            srcPtr += srcRowAdj;
            inner = width;
        } while (--outer != 0);

        return 0;
    }

    {
        uint32_t thisA8 = *(uint32_t *)(self + 0xa8);
        uint32_t this98 = *(uint32_t *)(self + 0x98);
        uint32_t local_4c = (0u - this98) << 2;
        uint32_t local_30 = thisA8 * srcStride;

        uint32_t this8c = *(uint32_t *)(self + 0x8c);
        uint32_t this9c = *(uint32_t *)(self + 0x9c);
        uint32_t this90 = *(uint32_t *)(self + 0x90);
        uint32_t thisA0 = *(uint32_t *)(self + 0xa0);
        uint32_t this94 = *(uint32_t *)(self + 0x94);
        uint32_t thisA4 = *(uint32_t *)(self + 0xa4);
        uint32_t key = *(uint32_t *)(srcObj + 0x50);

        uint32_t t6 = ((p6 >> 8) | (p6 << 24)) & 0xff0000ffu;
        uint32_t t5 = ((p5 >> 8) | (p5 << 24)) & 0xff0000ffu;
        uint32_t t45 = ((p6 & 0xff0000u) >> 16) | ((p5 & 0xff0000u) << 8);

        uint32_t srcPtr = sourceBase;
        uint32_t dstPtr = destBase;
        uint32_t outerAcc = this9c;
        uint32_t inner = width;
        uint32_t outer = height;

        do {
            uint32_t rowStart = srcPtr;
            uint32_t innerAcc = this8c;

            do {
                uint32_t src = *(uint32_t *)(srcPtr - 4);
                srcPtr += local_4c;

                if (src != key) {
                    uint32_t dst = *(uint32_t *)(dstPtr);
                    *(uint32_t *)(dstPtr) = BlendPixel_49a500(src, dst, t6, t5, t45);
                }

                dstPtr += 4;

                uint32_t oldInner = innerAcc;
                innerAcc += this90;
                if (innerAcc < oldInner) {
                    srcPtr -= 4;
                    innerAcc -= this94;
                }
            } while (--inner != 0);

            srcPtr = rowStart;
            dstPtr += destStrideDelta;
            srcPtr += local_30;
            inner = width;

            uint32_t oldOuter = outerAcc;
            outerAcc += thisA0;
            if (outerAcc < oldOuter) {
                srcPtr += srcStride;
                outerAcc -= thisA4;
            }
        } while (--outer != 0);

        return 0;
    }
}
