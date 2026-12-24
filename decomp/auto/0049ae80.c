#include "../decomp.h"

static uint32_t ReadU32_49ae80(uint32_t addr) {
    return FIELD(uint32_t, (void *)addr, 0);
}

static void WriteU32_49ae80(uint32_t addr, uint32_t v) {
    FIELD(uint32_t, (void *)addr, 0) = v;
}

static uint32_t BlendPixel_49ae80(uint32_t s, uint32_t d) {
    uint32_t t = ((s & d) << 1) + ((s ^ d) & 0xfefefeu);
    t &= 0x01010100u;
    t >>= 8;
    t += 0x7f7f7fu;
    t ^= 0x7f7f7fu;
    return (s + d - t) | t;
}

/* blended rectangular surface copy with optional fractional stepping */
GAME_FN(0x49ae80, THISCALL, uint32_t, Surface_BlitBlend_49ae80,
        (uint8_t *self, uint8_t *arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    uint32_t srcObj = FIELD(uint32_t, arg1, 8);

    if (CALL_THIS(0x497c60, self, (uint32_t)arg1, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t outer = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    uint32_t inner = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);

    uint32_t dstRowDelta = FIELD(uint32_t, self, 0x28) - (inner << 2);
    uint32_t srcStride = FIELD(uint32_t, (void *)srcObj, 0x28);

    uint32_t dstBase = FIELD(uint32_t, self, 8)
                     + FIELD(uint32_t, self, 0x28) * FIELD(uint32_t, self, 0x7c)
                     + FIELD(uint32_t, self, 0x78) * 4u;

    uint32_t srcBase = FIELD(uint32_t, (void *)srcObj, 8)
                     + FIELD(uint32_t, self, 0x6c) * srcStride
                     + FIELD(uint32_t, self, 0x70) * 4u;

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t f68 = FIELD(uint32_t, self, 0x68);
        uint32_t f70 = FIELD(uint32_t, self, 0x70);
        uint32_t srcRowDelta = srcStride + (((f68 << 30) - f68 + f70) * 4u);

        uint32_t sp = srcBase;
        uint32_t dp = dstBase;
        uint32_t oc = outer;

        do {
            uint32_t ic = inner;
            do {
                sp -= 4u;
                uint32_t s = ReadU32_49ae80(sp);
                uint32_t d = ReadU32_49ae80(dp);
                WriteU32_49ae80(dp, BlendPixel_49ae80(s, d));
                dp += 4u;
            } while (--ic != 0);

            dp += dstRowDelta;
            sp += srcRowDelta;
        } while (--oc != 0);

        return 0;
    }

    uint32_t srcStep = (0u - FIELD(uint32_t, self, 0x98)) << 2;
    uint32_t srcRowAdvance = FIELD(uint32_t, self, 0xa8) * srcStride;

    uint32_t xInit = FIELD(uint32_t, self, 0x8c);
    uint32_t xInc  = FIELD(uint32_t, self, 0x90);
    uint32_t xWrap = FIELD(uint32_t, self, 0x94);
    uint32_t yAcc  = FIELD(uint32_t, self, 0x9c);
    uint32_t yInc  = FIELD(uint32_t, self, 0xa0);
    uint32_t yWrap = FIELD(uint32_t, self, 0xa4);

    uint32_t sp = srcBase;
    uint32_t dp = dstBase;
    uint32_t oc = outer;

    do {
        uint32_t rowSrc = sp;
        uint32_t xAcc = xInit;
        uint32_t ic = inner;

        do {
            uint32_t s = ReadU32_49ae80(sp - 4u);
            uint32_t d = ReadU32_49ae80(dp);
            WriteU32_49ae80(dp, BlendPixel_49ae80(s, d));
            dp += 4u;

            sp += srcStep;

            uint32_t prevX = xAcc;
            xAcc += xInc;
            if (xAcc < prevX) {
                sp -= 4u;
                xAcc -= xWrap;
            }
        } while (--ic != 0);

        dp += dstRowDelta;
        sp = rowSrc + srcRowAdvance;

        uint32_t prevY = yAcc;
        yAcc += yInc;
        if (yAcc < prevY) {
            sp += srcStride;
            yAcc -= yWrap;
        }
    } while (--oc != 0);

    return 0;
}
