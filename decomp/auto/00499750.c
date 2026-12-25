#include "../decomp.h"

static uint32_t blend_pixels_499750(uint32_t s, uint32_t d)
{
    uint32_t t = (((s & d) << 1) + ((s ^ d) & 0xfefefeU)) & 0x1010100U;
    t >>= 8;
    t = (t + 0x7f7f7fU) ^ 0x7f7f7fU;
    return ((s + d) - t) | t;
}

/* scaled/blended region blit onto the destination surface */
GAME_FN(0x499750, THISCALL, uint32_t, Canvas_DrawAdd, (uint8_t *self, uint8_t *p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6))
{
    uint8_t *srcSurf = (uint8_t *)(uint32_t)FIELD(uint32_t, p1, 0x8);
    uint32_t r = CALL(Canvas_ClipBlit, self, p1, p2, p3, p4, p5, p6);
    if (r != 0)
        return 0;

    uint32_t srcPitch = FIELD(uint32_t, srcSurf, 0x28);
    uint32_t srcData  = FIELD(uint32_t, srcSurf, 0x8);

    uint32_t w78 = FIELD(uint32_t, self, 0x78);
    uint32_t w7c = FIELD(uint32_t, self, 0x7c);
    uint32_t widthdiff  = FIELD(uint32_t, self, 0x80) - w78;
    uint32_t heightdiff = FIELD(uint32_t, self, 0x84) - w7c;

    uint32_t x68 = FIELD(uint32_t, self, 0x68);
    uint32_t x70 = FIELD(uint32_t, self, 0x70);
    uint32_t x6c = FIELD(uint32_t, self, 0x6c);
    uint32_t dstPitch = FIELD(uint32_t, self, 0x28);
    uint32_t dstData  = FIELD(uint32_t, self, 0x8);

    uint32_t srcRowAdj = srcPitch - (x70 << 2) + (x68 << 2);
    uint32_t dstRowAdj = dstPitch - (widthdiff << 2);

    uint32_t srcBase = srcData + x6c * srcPitch + (x68 << 2);
    uint32_t dstBase = dstData + dstPitch * w7c + (w78 << 2);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t *src = (uint32_t *)(uint32_t)srcBase;
        uint32_t *dst = (uint32_t *)(uint32_t)dstBase;
        uint32_t outer = heightdiff;
        do {
            uint32_t inner = widthdiff;
            do {
                uint32_t s = *src;
                uint32_t d = *dst;
                src++;
                *dst = blend_pixels_499750(s, d);
                dst++;
            } while (--inner != 0);
            dst = (uint32_t *)((uint8_t *)dst + dstRowAdj);
            src = (uint32_t *)((uint8_t *)src + srcRowAdj);
        } while (--outer != 0);
        return 0;
    }

    {
        uint32_t x8c = FIELD(uint32_t, self, 0x8c);
        uint32_t x90 = FIELD(uint32_t, self, 0x90);
        uint32_t x94 = FIELD(uint32_t, self, 0x94);
        uint32_t x98 = FIELD(uint32_t, self, 0x98);
        uint32_t x9c = FIELD(uint32_t, self, 0x9c);
        uint32_t xa0 = FIELD(uint32_t, self, 0xa0);
        uint32_t xa4 = FIELD(uint32_t, self, 0xa4);
        uint32_t xa8 = FIELD(uint32_t, self, 0xa8);

        uint32_t innerBytes = x98 << 2;
        uint32_t rowAdvance = xa8 * srcPitch;
        uint32_t outerAcc = x9c;
        uint32_t outer = heightdiff;
        uint32_t *src = (uint32_t *)(uint32_t)srcBase;
        uint32_t *dst = (uint32_t *)(uint32_t)dstBase;

        do {
            uint32_t *rowBase = src;
            uint32_t innerAcc = x8c;
            uint32_t inner = widthdiff;
            do {
                uint32_t s = *src;
                uint32_t d = *dst;
                uint32_t oldAcc;
                *dst = blend_pixels_499750(s, d);
                src = (uint32_t *)((uint8_t *)src + innerBytes);
                dst++;
                oldAcc = innerAcc;
                innerAcc = oldAcc + x90;
                if (innerAcc < oldAcc) {
                    src = (uint32_t *)((uint8_t *)src + 4);
                    innerAcc -= x94;
                }
            } while (--inner != 0);

            dst = (uint32_t *)((uint8_t *)dst + dstRowAdj);
            src = (uint32_t *)((uint8_t *)rowBase + rowAdvance);
            {
                uint32_t oldOuter = outerAcc;
                outerAcc = oldOuter + xa0;
                if (outerAcc < oldOuter) {
                    src = (uint32_t *)((uint8_t *)src + srcPitch);
                    outerAcc -= xa4;
                }
            }
        } while (--outer != 0);
        return 0;
    }
}
