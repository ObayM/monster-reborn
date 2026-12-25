#include "../decomp.h"

/* blends a source scanline buffer onto a destination buffer, skipping a key color,
   either by straight row-major traversal or by fractional-stepped traversal */
GAME_FN(0x498a40, THISCALL, uint32_t, Canvas_DrawHalfKeyed,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6))
{
    void *obj = (void *)(size_t)FIELD(uint32_t, (void *)(size_t)a1, 8);
    uint32_t rc = CALL(Canvas_ClipBlit, self, a1, a2, a3, a4, a5, a6);
    uint32_t iVar8, dx, dy, stride1, stride2, src0, dst0, key;
    uint8_t mode;

    if (rc != 0) {
        return 0;
    }

    iVar8 = FIELD(uint32_t, obj, 0x28);
    dx = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    dy = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    stride1 = FIELD(uint32_t, self, 0x28) - dx * 4;
    stride2 = iVar8 - FIELD(uint32_t, self, 0x70) * 4 + FIELD(uint32_t, self, 0x68) * 4;
    src0 = FIELD(uint32_t, self, 0x6c) * iVar8
         + FIELD(uint32_t, obj, 8)
         + FIELD(uint32_t, self, 0x68) * 4;
    dst0 = FIELD(uint32_t, self, 0x28) * FIELD(uint32_t, self, 0x7c)
         + FIELD(uint32_t, self, 0x78) * 4
         + FIELD(uint32_t, self, 8);
    key = FIELD(uint32_t, obj, 0x50);
    mode = FIELD(uint8_t, self, 0x89);

    if (mode == 1) {
        uint8_t *src = (uint8_t *)(size_t)src0;
        uint8_t *dst = (uint8_t *)(size_t)dst0;
        uint32_t ycnt = dy;
        do {
            uint32_t xcnt = dx;
            do {
                uint32_t v = *(const uint32_t *)src;
                src += 4;
                if (v != key) {
                    uint32_t d = *(uint32_t *)dst;
                    *(uint32_t *)dst = (v & d) + (((v ^ d) >> 1) & 0x7f7f7f);
                }
                dst += 4;
            } while (--xcnt);
            dst += stride1;
            src += stride2;
        } while (--ycnt);
        return 0;
    }

    {
        uint32_t xstep = FIELD(uint32_t, self, 0x98) * 4;
        uint32_t rowstep = FIELD(uint32_t, self, 0xa8) * iVar8;
        uint32_t xfrac_add = FIELD(uint32_t, self, 0x90);
        uint32_t xfrac_sub = FIELD(uint32_t, self, 0x94);
        uint32_t xacc_init = FIELD(uint32_t, self, 0x8c);
        uint32_t yfrac_add = FIELD(uint32_t, self, 0xa0);
        uint32_t yfrac_sub = FIELD(uint32_t, self, 0xa4);
        uint32_t yacc = FIELD(uint32_t, self, 0x9c);
        uint8_t *src = (uint8_t *)(size_t)src0;
        uint8_t *dst = (uint8_t *)(size_t)dst0;
        uint32_t ycnt = dy;
        do {
            uint8_t *row_src = src;
            uint32_t xacc = xacc_init;
            uint32_t xcnt = dx;
            do {
                uint32_t v = *(const uint32_t *)src;
                if (v != key) {
                    uint32_t d = *(uint32_t *)dst;
                    *(uint32_t *)dst = (d & v) + (((v ^ d) >> 1) & 0x7f7f7f);
                }
                src += xstep;
                dst += 4;
                {
                    uint32_t old = xacc;
                    xacc = xacc + xfrac_add;
                    if (xacc < old) {
                        src += 4;
                        xacc -= xfrac_sub;
                    }
                }
            } while (--xcnt);
            src = row_src;
            dst += stride1;
            src += rowstep;
            {
                uint32_t old = yacc;
                yacc = yacc + yfrac_add;
                if (yacc < old) {
                    src += iVar8;
                    yacc -= yfrac_sub;
                }
            }
        } while (--ycnt);
    }

    return 0;
}
