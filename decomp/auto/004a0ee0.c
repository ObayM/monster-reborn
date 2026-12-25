#include "../decomp.h"

static uint32_t BlendPixel_4a0ee0(uint32_t src, uint32_t dst)
{
    uint32_t t = src & 0xff000000u;
    uint32_t c = t >> 16;
    uint32_t d = t >> 8;
    t = (t >> 24) + c + d;

    uint32_t factor = t & 0x00ff00ffu;
    if (factor == 0x00ff00ffu) {
        factor = 0x01000100u;
    }
    uint32_t factorLow = factor & 0x1ffu;

    uint32_t inv = (~t) & 0x00ff00ffu;
    if (inv == 0x00ff00ffu) {
        inv = 0x01000100u;
    }
    uint32_t combined = (inv & 0x01ff0000u) | factorLow;

    uint32_t rotSrc = ((src >> 8) | (src << 24)) & 0xff0000ffu;
    uint64_t p = (uint64_t)rotSrc * (uint64_t)factor;
    uint32_t lo = (uint32_t)p & 0xff00u;
    uint32_t hi = (uint32_t)(p >> 32) >> 16;
    uint32_t term1 = lo | hi;

    uint32_t x = ((src & 0x00ff0000u) >> 16) | ((dst & 0x00ff0000u) << 8);
    p = (uint64_t)x * (uint64_t)combined;
    uint32_t lo2 = (uint32_t)p & 0xff00u;
    uint32_t hi2 = (uint32_t)(p >> 32) & 0xff0000u;

    uint32_t a = (lo2 << 8) | term1;

    uint32_t rotDst = ((dst >> 8) | (dst << 24)) & 0xff0000ffu;
    p = (uint64_t)rotDst * (uint64_t)inv;
    lo = (uint32_t)p & 0xff00u;
    hi = (uint32_t)(p >> 32) >> 16;
    uint32_t b = lo | hi | hi2;

    uint32_t q = ((a & b) << 1) + ((a ^ b) & 0xfefefeu);
    q &= 0x01010100u;
    q >>= 8;
    uint32_t corr = (q + 0x7f7f7fu) ^ 0x7f7f7fu;
    uint32_t out = (a + b) - corr;
    out |= corr;
    return out;
}

/* blends a possibly scaled source pixel block into the destination surface */
GAME_FN(0x4a0ee0, THISCALL, uint32_t, BlitBlendScaled_4a0ee0,
        (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    uint32_t image = FIELD(uint32_t, (uint8_t *)(uintptr_t)arg1, 8);

    if (CALL(Rect_AdjustSource, self, arg1, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint8_t *imagePtr = (uint8_t *)(uintptr_t)image;
    uint32_t stride = FIELD(uint32_t, imagePtr, 0x28);

    uint32_t width = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    uint32_t height = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);

    uint32_t rowSrcAdj =
        stride - (FIELD(uint32_t, self, 0x70) << 2) +
        (FIELD(uint32_t, self, 0x68) << 2);
    uint32_t destRowAdj = FIELD(uint32_t, self, 0x28) - (width << 2);

    uint32_t srcBase =
        FIELD(uint32_t, self, 0x6c) * stride +
        FIELD(uint32_t, imagePtr, 8) +
        (FIELD(uint32_t, self, 0x68) << 2);
    uint32_t dstBase =
        FIELD(uint32_t, self, 0x28) * FIELD(uint32_t, self, 0x7c) +
        (FIELD(uint32_t, self, 0x78) << 2) +
        FIELD(uint32_t, self, 8);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint8_t *src = (uint8_t *)(uintptr_t)srcBase;
        uint8_t *dst = (uint8_t *)(uintptr_t)dstBase;
        uint32_t rows = height;

        do {
            uint32_t cols = width;
            do {
                uint32_t pix = FIELD(uint32_t, src, 0);
                src += 4;
                FIELD(uint32_t, dst, 0) =
                    BlendPixel_4a0ee0(pix, FIELD(uint32_t, dst, 0));
                dst += 4;
            } while (--cols != 0);

            dst += destRowAdj;
            src += rowSrcAdj;
        } while (--rows != 0);
    } else {
        uint32_t hInit = FIELD(uint32_t, self, 0x8c);
        uint32_t hAdd = FIELD(uint32_t, self, 0x90);
        uint32_t hSub = FIELD(uint32_t, self, 0x94);
        uint32_t hStep = FIELD(uint32_t, self, 0x98) << 2;
        uint32_t vInit = FIELD(uint32_t, self, 0x9c);
        uint32_t vAdd = FIELD(uint32_t, self, 0xa0);
        uint32_t vSub = FIELD(uint32_t, self, 0xa4);
        uint32_t vRowStep = FIELD(uint32_t, self, 0xa8) * stride;

        uint8_t *src = (uint8_t *)(uintptr_t)srcBase;
        uint8_t *dst = (uint8_t *)(uintptr_t)dstBase;
        uint32_t vAcc = vInit;
        uint32_t rows = height;

        do {
            uint8_t *rowSrc = src;
            uint32_t hAcc = hInit;
            uint32_t cols = width;

            do {
                uint32_t pix = FIELD(uint32_t, src, 0);
                src += hStep;
                FIELD(uint32_t, dst, 0) =
                    BlendPixel_4a0ee0(pix, FIELD(uint32_t, dst, 0));
                dst += 4;

                uint32_t oldH = hAcc;
                hAcc += hAdd;
                if (hAcc < oldH) {
                    src += 4;
                    hAcc -= hSub;
                }
            } while (--cols != 0);

            src = rowSrc;
            dst += destRowAdj;
            src += vRowStep;

            uint32_t oldV = vAcc;
            vAcc += vAdd;
            if (vAcc < oldV) {
                src += stride;
                vAcc -= vSub;
            }
        } while (--rows != 0);
    }

    return 0;
}
