#include "../decomp.h"

/* blits a W x H pixel region: a fast row-copy path for mode 1, else a fixed-point scaled/sampled path */
GAME_FN(0x4988b0, THISCALL, uint32_t, BlitScaled_4988b0,
        (uint8_t *self, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6))
{
    uint32_t obj = *(uint32_t *)(p1 + 8);
    if (CALL(Rect_AdjustSource, self, p1, p2, p3, p4, p5, p6) != 0)
        return 0;

    uint32_t rowBase = *(uint32_t *)(obj + 0x28);
    uint32_t v78 = FIELD(uint32_t, self, 0x78);
    uint32_t v7c = FIELD(uint32_t, self, 0x7c);
    uint32_t W = FIELD(uint32_t, self, 0x80) - v78;
    uint32_t H = FIELD(uint32_t, self, 0x84) - v7c;
    uint32_t v68 = FIELD(uint32_t, self, 0x68);
    uint32_t v6c = FIELD(uint32_t, self, 0x6c);
    uint32_t v70 = FIELD(uint32_t, self, 0x70);
    uint32_t v28 = FIELD(uint32_t, self, 0x28);

    uint32_t srcRowDelta = rowBase - (v70 << 2) + (v68 << 2);
    uint32_t dstRowDelta = v28 - (W << 2);
    uint32_t srcBase = v6c * rowBase + *(uint32_t *)(obj + 8) + (v68 << 2);
    uint32_t dstBase = v28 * v7c + (v78 << 2) + FIELD(uint32_t, self, 8);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t s = srcBase;
        uint32_t d = dstBase;
        uint32_t rows = H;
        do {
            uint32_t i;
            for (i = 0; i < W; i++) {
                *(uint32_t *)d = *(uint32_t *)s;
                s += 4u;
                d += 4u;
            }
            d += dstRowDelta;
            s += srcRowDelta;
            rows--;
        } while (rows != 0);
        return 0;
    }

    uint32_t t18 = FIELD(uint32_t, self, 0xa8) * rowBase;
    uint32_t t28 = FIELD(uint32_t, self, 0x8c);
    uint32_t t20 = FIELD(uint32_t, self, 0x90);
    uint32_t t14 = FIELD(uint32_t, self, 0xa0);
    uint32_t t24 = FIELD(uint32_t, self, 0x98) << 2;
    uint32_t accOut = FIELD(uint32_t, self, 0x9c);
    uint32_t t1c = FIELD(uint32_t, self, 0x94);
    uint32_t tc = FIELD(uint32_t, self, 0xa4);

    uint32_t s = srcBase;
    uint32_t d = dstBase;
    uint32_t rows = H;
    do {
        uint32_t rowS = s;
        uint32_t accIn = t28;
        uint32_t cols = W;
        do {
            uint32_t v = *(uint32_t *)s;
            s += t24;
            *(uint32_t *)d = v;
            d += 4u;
            uint32_t sum = accIn + t20;
            uint32_t carry = sum < accIn;
            accIn = sum;
            if (carry) {
                s += 4u;
                accIn -= t1c;
            }
            cols--;
        } while (cols != 0);
        s = rowS;
        d += dstRowDelta;
        s += t18;
        uint32_t sumO = accOut + t14;
        uint32_t carryO = sumO < accOut;
        accOut = sumO;
        if (carryO) {
            s += rowBase;
            accOut -= tc;
        }
        rows--;
    } while (rows != 0);
    return 0;
}
