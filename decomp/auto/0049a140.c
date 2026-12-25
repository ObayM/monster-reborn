#include "../decomp.h"

/* Blends a source bitmap (found through p1) into this surface's pixel buffer,
   with a fast 1:1 path and a general fractional-stepped path. Always returns 0. */
GAME_FN(0x49a140, THISCALL, uint32_t, Canvas_FlipHalfKeyed,
        (uint8_t *self, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6))
{
    uint32_t srcObj = *(uint32_t *)(p1 + 8); /* captured before the call, as edi is */

    if (CALL(Canvas_ClipFlipBlit, self, p1, p2, p3, p4, p5, p6) != 0)
        return 0;

    uint32_t W = *(uint32_t *)(self + 0x80) - *(uint32_t *)(self + 0x78);
    uint32_t H = *(uint32_t *)(self + 0x84) - *(uint32_t *)(self + 0x7c);
    uint32_t A = *(uint32_t *)(self + 0x28);
    uint32_t B = *(uint32_t *)(self + 0x6c);
    uint32_t C = *(uint32_t *)(self + 0x70);
    uint32_t x0 = *(uint32_t *)(self + 0x78);
    uint32_t y0 = *(uint32_t *)(self + 0x7c);
    uint32_t D = *(uint32_t *)(srcObj + 0x28);

    uint32_t rowAdjust = A - W * 4;
    uint32_t dst = A * y0 + x0 * 4 + *(uint32_t *)(self + 8);
    uint32_t src = B * D + C * 4 + *(uint32_t *)(srcObj + 8);

    if (*(uint8_t *)(self + 0x89) == 1) {
        uint32_t key = *(uint32_t *)(srcObj + 0x50);
        uint32_t E = *(uint32_t *)(self + 0x68);
        uint32_t srcRowStep = D + (((E << 30) - E + C) * 4);
        uint32_t inner = W;
        uint32_t outer = H;
        do {
            do {
                uint32_t s = *(uint32_t *)(src - 4);
                if (s != key) {
                    uint32_t d = *(uint32_t *)dst;
                    *(uint32_t *)dst = (s & d) + (((s ^ d) >> 1) & 0x7f7f7f);
                }
                src -= 4;
                dst += 4;
                inner--;
            } while (inner != 0);
            dst += rowAdjust;
            src += srcRowStep;
            inner = W;
            outer--;
        } while (outer != 0);
        return 0;
    }

    uint32_t F = *(uint32_t *)(self + 0xa8);
    uint32_t G = *(uint32_t *)(self + 0x98);
    uint32_t FtimesD = F * D;
    uint32_t neg4G = (0u - G) << 2;
    uint32_t H2 = *(uint32_t *)(self + 0x8c);
    uint32_t I  = *(uint32_t *)(self + 0x9c);
    uint32_t J  = *(uint32_t *)(self + 0x90);
    uint32_t K  = *(uint32_t *)(self + 0xa0);
    uint32_t L  = *(uint32_t *)(self + 0x94);
    uint32_t M  = *(uint32_t *)(self + 0xa4);
    uint32_t key = *(uint32_t *)(srcObj + 0x50);
    uint32_t acc = I;
    uint32_t outer = H;

    do {
        uint32_t rowBase = src;
        uint32_t frac = H2;
        uint32_t inner = W;
        do {
            uint32_t s = *(uint32_t *)(src - 4);
            if (s != key) {
                uint32_t d = *(uint32_t *)dst;
                *(uint32_t *)dst = (s & d) + (((s ^ d) >> 1) & 0x7f7f7f);
            }
            src += neg4G;
            dst += 4;
            uint32_t sum = frac + J;
            uint32_t carry = (sum < frac);
            frac = sum;
            if (carry) {
                src -= 4;
                frac -= L;
            }
            inner--;
        } while (inner != 0);

        src = rowBase + FtimesD;
        dst += rowAdjust;
        uint32_t sum2 = acc + K;
        uint32_t carry2 = (sum2 < acc);
        acc = sum2;
        if (carry2) {
            src += D;
            acc -= M;
        }
        outer--;
    } while (outer != 0);

    return 0;
}
