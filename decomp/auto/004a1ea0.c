#include "../decomp.h"

static uint32_t ReadU32_4a1ea0(uint32_t addr) {
    return *(uint32_t *)(uintptr_t)addr;
}

static void WriteU32_4a1ea0(uint32_t addr, uint32_t val) {
    *(uint32_t *)(uintptr_t)addr = val;
}

static uint32_t BlendPixel_4a1ea0(uint32_t px, uint32_t d, uint32_t t4, uint32_t t5, uint32_t t9) {
    uint32_t a1 = ((px >> 8) | (px << 24)) & 0xff0000ffu;
    uint64_t p1 = (uint64_t)a1 * (uint64_t)t4;
    uint32_t v4 = ((uint32_t)p1 & 0xff00u) | ((uint32_t)(p1 >> 32) >> 24);

    uint32_t b2 = ((px & 0xff0000u) >> 16) | ((d & 0xff0000u) << 8);
    uint64_t p2 = (uint64_t)b2 * (uint64_t)t9;
    uint32_t lo2 = (uint32_t)p2;
    uint32_t hi2 = (uint32_t)(p2 >> 32);
    uint32_t r1 = ((lo2 & 0xff00u) << 8) | v4;
    uint32_t c2 = (hi2 & 0xff000000u) >> 8;

    uint32_t d3 = ((d >> 8) | (d << 24)) & 0xff0000ffu;
    uint64_t p3 = (uint64_t)d3 * (uint64_t)t5;
    uint32_t r2 = (((uint32_t)p3 & 0xff00u) | ((uint32_t)(p3 >> 32) >> 24)) | c2;

    uint32_t x = (r1 & r2) << 1;
    uint32_t y = (r1 ^ r2) & 0xfefefeu;
    uint32_t s = (x + y) & 0x1010100u;
    s >>= 8;
    uint32_t e = (s + 0x7f7f7fu) ^ 0x7f7f7fu;
    return ((r1 + r2) - e) | e;
}

/* renders a rectangle of blended pixels using precomputed 256-entry color tables */
GAME_FN(0x4a1ea0, THISCALL, uint32_t, Canvas_FlipAlphaMix,
        (uint8_t *self, uint8_t *arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8))
{
    uint32_t img2 = FIELD(uint32_t, arg1, 0x08);

    if (CALL(Canvas_ClipFlipBlit, self, arg1, arg2, arg3, arg6, arg7, arg8) != 0)
        return 0;

    uint32_t v84 = FIELD(uint32_t, self, 0x84);
    uint32_t v68 = FIELD(uint32_t, self, 0x68);
    uint32_t v7c = FIELD(uint32_t, self, 0x7c);
    uint32_t v78 = FIELD(uint32_t, self, 0x78);
    uint32_t v80 = FIELD(uint32_t, self, 0x80);
    uint32_t v70 = FIELD(uint32_t, self, 0x70);
    uint32_t stride = FIELD(uint32_t, self, 0x28);
    uint32_t v6c = FIELD(uint32_t, self, 0x6c);
    uint32_t v08 = FIELD(uint32_t, self, 0x08);

    uint8_t *img2p = (uint8_t *)(uintptr_t)img2;
    uint32_t s2_pre = FIELD(uint32_t, img2p, 0x28);
    uint32_t img2data = FIELD(uint32_t, img2p, 0x08);

    uint32_t outer = v84 - v7c;
    uint32_t inner = v80 - v78;
    uint32_t baseStep = ((v68 << 30) - v68 + v70) << 2;
    uint32_t rowSkip = stride - (inner << 2);

    uint32_t srcBase = img2data + v6c * s2_pre + v70 * 4;
    uint32_t destBase = v08 + stride * v7c + v78 * 4;

    uint32_t *T5134 = (uint32_t *)0x5f5134u;
    uint32_t *T4d34 = (uint32_t *)0x5f4d34u;
    uint32_t *T4934 = (uint32_t *)0x5f4934u;

    uint32_t inc0 = 0xffu - (arg4 >> 16);
    uint32_t inc1 = 0xffu - ((arg4 >> 8) & 0xffu);
    uint32_t inc2 = 0xffu - (arg4 & 0xffu);
    uint32_t inc3 = arg5 >> 16;
    uint32_t inc4 = (arg5 >> 8) & 0xffu;
    uint32_t inc5 = arg5 & 0xffu;

    uint32_t acc8 = 0, accC = 0, acc10 = 0, acc1C = 0, acc20 = 0, acc24 = 0;
    for (uint32_t i = 0; i < 0x100; i++) {
        if (i == 0xff) {
            acc8 += inc0;
            acc24 += inc1;
            acc20 += inc2;
            acc1C += inc3;
            acc10 += inc4;
            accC += inc5;
        }
        T5134[i] = ((~(acc24 >> 8)) & 0xffu) | ((~(acc20 >> 8)) << 24);
        T4d34[i] = ((accC & 0xffffff00u) << 16) | (acc10 >> 8);
        T4934[i] = ((~(acc8 >> 8)) << 24) | (acc1C >> 8);

        acc8 += inc0;
        acc24 += inc1;
        acc20 += inc2;
        acc1C += inc3;
        acc10 += inc4;
        accC += inc5;
    }

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t s2 = FIELD(uint32_t, (uint8_t *)(uintptr_t)img2, 0x28);
        uint32_t rowStride = baseStep + s2;
        uint32_t src = srcBase;
        uint32_t dst = destBase;
        uint32_t outerCnt = outer;
        do {
            uint32_t innerCnt = inner;
            do {
                uint32_t px = ReadU32_4a1ea0(src - 4);
                uint32_t idx = px >> 24;
                uint32_t t4 = T4d34[idx];
                uint32_t t5 = T5134[idx];
                uint32_t t9 = T4934[idx];
                src -= 4;
                uint32_t d = ReadU32_4a1ea0(dst);
                uint32_t res = BlendPixel_4a1ea0(px, d, t4, t5, t9);
                WriteU32_4a1ea0(dst, res);
                dst += 4;
            } while (--innerCnt != 0);
            dst += rowSkip;
            src += rowStride;
        } while (--outerCnt != 0);
    } else {
        uint32_t vA8 = FIELD(uint32_t, self, 0xa8);
        uint32_t v98 = FIELD(uint32_t, self, 0x98);
        uint32_t s2 = FIELD(uint32_t, (uint8_t *)(uintptr_t)img2, 0x28);
        uint32_t xStep = (0u - v98) << 2;
        uint32_t xAccInit = FIELD(uint32_t, self, 0x8c);
        uint32_t yAccInit = FIELD(uint32_t, self, 0x9c);
        uint32_t xInc = FIELD(uint32_t, self, 0x90);
        uint32_t yInc = FIELD(uint32_t, self, 0xa0);
        uint32_t xSub = FIELD(uint32_t, self, 0x94);
        uint32_t ySub = FIELD(uint32_t, self, 0xa4);
        uint32_t rowStride = vA8 * s2;
        uint32_t src = srcBase;
        uint32_t dst = destBase;
        uint32_t yAcc = yAccInit;
        uint32_t outerCnt = outer;
        do {
            uint32_t rowStart = src;
            uint32_t xAcc = xAccInit;
            uint32_t innerCnt = inner;
            do {
                uint32_t px = ReadU32_4a1ea0(src - 4);
                uint32_t idx = px >> 24;
                uint32_t t4 = T4d34[idx];
                uint32_t t5 = T5134[idx];
                uint32_t t9 = T4934[idx];
                src += xStep;
                uint32_t d = ReadU32_4a1ea0(dst);
                uint32_t res = BlendPixel_4a1ea0(px, d, t4, t5, t9);
                WriteU32_4a1ea0(dst, res);
                dst += 4;
                uint32_t newX = xAcc + xInc;
                if (newX < xAcc) {
                    src -= 4;
                    newX -= xSub;
                }
                xAcc = newX;
            } while (--innerCnt != 0);
            src = rowStart;
            dst += rowSkip;
            src += rowStride;
            uint32_t newY = yAcc + yInc;
            if (newY < yAcc) {
                src += s2;
                newY -= ySub;
            }
            yAcc = newY;
        } while (--outerCnt != 0);
    }
    return 0;
}
