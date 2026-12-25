#include "../decomp.h"

static uint32_t BlendPixel_4a1ad0(uint32_t src, uint32_t dst)
{
    uint32_t ebx = src & 0xff000000u;
    uint32_t ecx = ebx;
    uint32_t edx = ebx;

    ebx >>= 24;
    ecx >>= 16;
    edx >>= 8;
    ebx = ebx + ecx + edx;

    edx = ebx & 0x00ff00ffu;
    if (edx == 0x00ff00ffu)
        edx = 0x01000100u;
    uint32_t f1 = edx;

    ebx = (~ebx) & 0x00ff00ffu;
    if (ebx == 0x00ff00ffu)
        ebx = 0x01000100u;
    uint32_t f2 = ebx;

    uint32_t mix = (f2 & 0x01ff0000u) | (f1 & 0x000001ffu);

    uint32_t srcRor8 = (src >> 8) | (src << 24);
    uint32_t srcPart = ((src & 0x00ff0000u) >> 16) |
                       ((dst & 0x00ff0000u) << 8);

    uint64_t p1 = (uint64_t)(srcRor8 & 0xff0000ffu) * f1;
    uint32_t lo1 = (uint32_t)p1 & 0x0000ff00u;
    uint32_t hi1 = (uint32_t)(p1 >> 32);
    hi1 >>= 16;
    uint32_t a = lo1 | hi1;

    uint64_t p2 = (uint64_t)srcPart * mix;
    uint32_t lo2 = ((uint32_t)p2 & 0x0000ff00u) << 8;
    uint32_t hi2 = (uint32_t)(p2 >> 32) & 0x00ff0000u;
    uint32_t r1 = lo2 | a;

    uint32_t dstRor8 = (dst >> 8) | (dst << 24);
    uint32_t dstPart = dstRor8 & 0xff0000ffu;

    uint64_t p3 = (uint64_t)dstPart * f2;
    uint32_t lo3 = (uint32_t)p3 & 0x0000ff00u;
    uint32_t hi3 = (uint32_t)(p3 >> 32);
    hi3 >>= 16;
    uint32_t r2 = lo3 | hi3 | hi2;

    uint32_t t = (r2 & r1) << 1;
    t += (r2 ^ r1) & 0xfefefeu;
    t &= 0x01010100u;
    t >>= 8;
    t += 0x7f7f7fu;
    t ^= 0x7f7f7fu;

    uint32_t out = (r1 + r2) - t;
    out |= t;
    return out;
}

/* alpha-blends a rectangular portion of one pixel buffer into another */
GAME_FN(0x4a1ad0, THISCALL, uint32_t, Canvas_FlipAlpha,
        (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6))
{
    uint32_t ctx = *(uint32_t *)((uint8_t *)a1 + 8);

    if (CALL(Canvas_ClipFlipBlit, self, a1, a2, a3, a4, a5, a6) != 0)
        return 0;

    uint8_t *sb = (uint8_t *)self;

    uint32_t dx = *(uint32_t *)(sb + 0x84) - *(uint32_t *)(sb + 0x7c);
    uint32_t dy = *(uint32_t *)(sb + 0x80) - *(uint32_t *)(sb + 0x78);
    uint32_t stride = *(uint32_t *)(sb + 0x28);
    uint32_t dstY = *(uint32_t *)(sb + 0x7c);
    uint32_t dstX = *(uint32_t *)(sb + 0x78);
    uint32_t dstRowAdj = stride - (dy << 2);
    uint32_t srcX = *(uint32_t *)(sb + 0x70);
    uint32_t ctxH = *(uint32_t *)((uint8_t *)ctx + 0x28);
    uint32_t srcY = *(uint32_t *)(sb + 0x6c);

    uint32_t srcBase = (srcY * ctxH) + (srcX << 2) +
                       *(uint32_t *)((uint8_t *)ctx + 8);
    uint32_t dstBase = (stride * dstY) + (dstX << 2) +
                       *(uint32_t *)(sb + 8);

    uint8_t mode = *(uint8_t *)(sb + 0x89);
    uint32_t srcAddr;
    uint32_t dstAddr;

    if (mode == 1) {
        uint32_t v = *(uint32_t *)(sb + 0x68);
        uint32_t eax = (v << 30) - v + srcX;
        uint32_t srcRowAdj = ctxH + (eax << 2);

        srcAddr = srcBase;
        dstAddr = dstBase;
        uint32_t outer = dx;
        do {
            uint32_t inner = dy;
            do {
                uint32_t srcVal = *(const uint32_t *)(srcAddr - 4);
                srcAddr -= 4;
                uint32_t dstVal = *(const uint32_t *)dstAddr;
                *(uint32_t *)dstAddr = BlendPixel_4a1ad0(srcVal, dstVal);
                dstAddr += 4;
            } while (--inner != 0);

            dstAddr += dstRowAdj;
            srcAddr += srcRowAdj;
        } while (--outer != 0);
    } else {
        uint32_t srcStep = (0u - *(uint32_t *)(sb + 0x98)) << 2;
        uint32_t srcRowAdj = *(uint32_t *)(sb + 0xa8) * ctxH;
        uint32_t innerAccInit = *(uint32_t *)(sb + 0x8c);
        uint32_t innerAccStep = *(uint32_t *)(sb + 0x90);
        uint32_t innerAccSub = *(uint32_t *)(sb + 0x94);
        uint32_t outerAcc = *(uint32_t *)(sb + 0x9c);
        uint32_t outerAccStep = *(uint32_t *)(sb + 0xa0);
        uint32_t outerAccSub = *(uint32_t *)(sb + 0xa4);

        srcAddr = srcBase;
        dstAddr = dstBase;
        uint32_t outer = dx;
        do {
            uint32_t rowBase = srcAddr;
            uint32_t innerAcc = innerAccInit;
            uint32_t inner = dy;
            do {
                uint32_t srcVal = *(const uint32_t *)(srcAddr - 4);
                srcAddr += srcStep;

                uint32_t dstVal = *(const uint32_t *)dstAddr;
                *(uint32_t *)dstAddr = BlendPixel_4a1ad0(srcVal, dstVal);
                dstAddr += 4;

                uint32_t oldAcc = innerAcc;
                innerAcc += innerAccStep;
                if (innerAcc < oldAcc) {
                    srcAddr -= 4;
                    innerAcc -= innerAccSub;
                }
            } while (--inner != 0);

            srcAddr = rowBase;
            dstAddr += dstRowAdj;
            srcAddr += srcRowAdj;

            uint32_t oldOuterAcc = outerAcc;
            outerAcc += outerAccStep;
            if (outerAcc < oldOuterAcc) {
                srcAddr += ctxH;
                outerAcc -= outerAccSub;
            }
        } while (--outer != 0);
    }

    return 0;
}
