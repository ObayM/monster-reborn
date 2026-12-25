#include "../decomp.h"

/* Blits a rectangular tile from an image descriptor into a destination buffer,
   handling transparency and two possible coordinate-stepping modes. */

static uint32_t rd32(uint32_t a) { return *(const uint32_t *)(uintptr_t)a; }
static void wr32(uint32_t a, uint32_t v) { *(uint32_t *)(uintptr_t)a = v; }
static uint8_t rd8(uint32_t a) { return *(const uint8_t *)(uintptr_t)a; }

GAME_FN(0x4a3910, THISCALL, uint32_t, Canvas_DrawKeepAlphaKeyed,
        (uint32_t self, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7)) {
    uint32_t img = rd32(p2 + 8);
    if (CALL(Canvas_ClipBlit, self, p2, p3, p4, p5, p6, p7) != 0)
        return 0;

    uint32_t W = rd32(self + 0x80) - rd32(self + 0x78);
    uint32_t H = rd32(self + 0x84) - rd32(self + 0x7c);
    uint32_t iVar1 = rd32(img + 0x28);
    uint32_t dstRowAdj = rd32(self + 0x28) - (W << 2);
    uint32_t srcRowAdj = (rd32(self + 0x68) << 2) - (rd32(self + 0x70) << 2) + iVar1;
    uint32_t src0 = rd32(self + 0x6c) * iVar1 + rd32(img + 8) + (rd32(self + 0x68) << 2);
    uint32_t dst0 = rd32(self + 0x28) * rd32(self + 0x7c) + (rd32(self + 0x78) << 2) + rd32(self + 8);

    if (rd8(self + 0x89) == 1) {
        uint32_t key = rd32(img + 0x50);
        uint32_t src = src0;
        uint32_t dst = dst0;
        uint32_t outer = H;
        do {
            uint32_t inner = W;
            do {
                uint32_t v = rd32(src);
                src += 4;
                if (v != key) {
                    uint32_t d = rd32(dst);
                    key = d & 0xff000000u;
                    wr32(dst, (v & 0xffffffu) | key);
                }
                dst += 4;
            } while (--inner != 0);
            dst += dstRowAdj;
            src += srcRowAdj;
        } while (--outer != 0);
    } else {
        uint32_t field_a = rd32(self + 0x8c);
        uint32_t field_b = rd32(self + 0x90);
        uint32_t field_94 = rd32(self + 0x94);
        uint32_t srcStep = rd32(self + 0x98) << 2;
        uint32_t acc1 = rd32(self + 0x9c);
        uint32_t field_c = rd32(self + 0xa0);
        uint32_t field_d = rd32(self + 0xa4);
        uint32_t rowMul = rd32(self + 0xa8) * iVar1;
        uint32_t key0 = rd32(img + 0x50);
        uint32_t src = src0;
        uint32_t dst = dst0;
        uint32_t outer = H;
        do {
            uint32_t rowStart = src;
            uint32_t accx = field_a;
            uint32_t inner = W;
            do {
                uint32_t v = rd32(src);
                src += srcStep;
                if (v != key0) {
                    uint32_t d = rd32(dst);
                    wr32(dst, (v & 0xffffffu) | (d & 0xff000000u));
                }
                dst += 4;
                uint32_t t = accx + field_b;
                if (t < accx) {
                    src += 4;
                    accx = t - field_94;
                } else {
                    accx = t;
                }
            } while (--inner != 0);
            src = rowStart;
            dst += dstRowAdj;
            src += rowMul;
            uint32_t t2 = acc1 + field_c;
            if (t2 < acc1) {
                src += iVar1;
                acc1 = t2 - field_d;
            } else {
                acc1 = t2;
            }
        } while (--outer != 0);
    }
    return 0;
}
