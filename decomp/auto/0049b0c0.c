#include "../decomp.h"

static uint32_t blend_pixel_49b0c0(uint32_t u, uint32_t d)
{
    uint32_t nb = ~d;
    uint32_t a = u & nb;
    uint32_t b = u ^ nb;

    a = (a << 1) + (b & 0xfefefeu);
    a &= 0x01010100u;
    a >>= 8;
    a = (a + 0x007f7f7fu) ^ 0x007f7f7fu;

    return (d | a) - (u | a);
}

/* renders a masked/blended source surface onto this surface */
GAME_FN(0x49b0c0, THISCALL, uint32_t, Canvas_FlipSubKeyed,
        (uint8_t *self, uint8_t *param2, uint32_t param3, uint32_t param4,
         uint32_t param5, uint32_t param6, uint32_t param7))
{
    uint8_t *srcDesc = (uint8_t *)(uint32_t)FIELD(uint32_t, param2, 0x08);
    uint32_t r;

    r = CALL(Canvas_ClipFlipBlit, self, param2, param3, param4, param5, param6, param7);
    if (r != 0) {
        return 0;
    }

    uint32_t width = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    uint32_t height = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    uint32_t thisPitch = FIELD(uint32_t, self, 0x28);
    uint32_t strideCorr = thisPitch - (width << 2);
    uint32_t prod = thisPitch * FIELD(uint32_t, self, 0x7c);
    uint32_t srcPitch = FIELD(uint32_t, srcDesc, 0x28);
    uint32_t v70 = FIELD(uint32_t, self, 0x70);
    uint32_t srcAddr = FIELD(uint32_t, self, 0x6c) * srcPitch
                     + (v70 << 2)
                     + FIELD(uint32_t, srcDesc, 0x08);
    uint32_t dstAddr = prod
                     + (FIELD(uint32_t, self, 0x78) << 2)
                     + FIELD(uint32_t, self, 0x08);
    uint8_t *src = (uint8_t *)srcAddr;
    uint8_t *dst = (uint8_t *)dstAddr;
    uint8_t mode = FIELD(uint8_t, self, 0x89);

    if (mode == 1) {
        uint32_t key = FIELD(uint32_t, srcDesc, 0x50);
        uint32_t v68 = FIELD(uint32_t, self, 0x68);
        uint32_t rowStep = srcPitch + (((v68 << 30) - v68 + v70) << 2);
        uint32_t inner = width;
        uint32_t outer = height;

        do {
            do {
                uint32_t u = *(uint32_t *)(src - 4);
                src = (uint8_t *)((uint32_t)src - 4u);

                if (u != key) {
                    uint32_t d = *(uint32_t *)dst;
                    *(uint32_t *)dst = blend_pixel_49b0c0(u, d);
                }

                dst = (uint8_t *)((uint32_t)dst + 4u);
            } while (--inner != 0);

            dst = (uint8_t *)((uint32_t)dst + strideCorr);
            src = (uint8_t *)((uint32_t)src + rowStep);
            inner = width;
        } while (--outer != 0);

        return 0;
    }

    uint32_t v98 = FIELD(uint32_t, self, 0x98);
    uint32_t srcStep = (0u - v98) << 2;
    uint32_t v8c = FIELD(uint32_t, self, 0x8c);
    uint32_t v90 = FIELD(uint32_t, self, 0x90);
    uint32_t v94 = FIELD(uint32_t, self, 0x94);
    uint32_t v9c = FIELD(uint32_t, self, 0x9c);
    uint32_t va0 = FIELD(uint32_t, self, 0xa0);
    uint32_t va4 = FIELD(uint32_t, self, 0xa4);
    uint32_t rowSrcStep = FIELD(uint32_t, self, 0xa8) * srcPitch;
    uint32_t key = FIELD(uint32_t, srcDesc, 0x50);
    uint32_t yAcc = v9c;
    uint32_t outer = height;

    do {
        uint32_t xAcc = v8c;
        uint8_t *rowSrc = src;
        uint32_t inner = width;

        do {
            uint32_t u = *(uint32_t *)(src - 4);

            if (u != key) {
                uint32_t d = *(uint32_t *)dst;
                *(uint32_t *)dst = blend_pixel_49b0c0(u, d);
            }

            src = (uint8_t *)((uint32_t)src + srcStep);
            dst = (uint8_t *)((uint32_t)dst + 4u);

            uint32_t oldX = xAcc;
            xAcc = xAcc + v90;
            if (xAcc < oldX) {
                src = (uint8_t *)((uint32_t)src - 4u);
                xAcc = xAcc - v94;
            }
        } while (--inner != 0);

        src = rowSrc;
        dst = (uint8_t *)((uint32_t)dst + strideCorr);

        uint32_t oldY = yAcc;
        src = (uint8_t *)((uint32_t)src + rowSrcStep);
        yAcc = yAcc + va0;
        if (yAcc < oldY) {
            src = (uint8_t *)((uint32_t)src + srcPitch);
            yAcc = yAcc - va4;
        }
    } while (--outer != 0);

    return 0;
}
