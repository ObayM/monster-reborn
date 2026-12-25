#include "../decomp.h"

/* Blends a rectangular region of pixels through three 256-entry palette LUTs generated
   from the color parameters; chooses between two pointer-stepping modes via self+0x89. */
static uint32_t pal_blend_4a12a0(uint32_t s, uint32_t d, uint32_t k5d, uint32_t k593, uint32_t k553)
{
    uint32_t X = ((s >> 8) & 0xffu) | (s << 24);
    uint64_t p1 = (uint64_t)X * (uint64_t)k593;
    uint32_t A1 = ((uint32_t)p1 & 0xff00u) | ((uint32_t)(p1 >> 32) >> 24);

    uint32_t Y = ((s >> 16) & 0xffu) | (((d >> 16) & 0xffu) << 24);
    uint64_t p2 = (uint64_t)Y * (uint64_t)k553;
    uint32_t T1 = (((uint32_t)p2 & 0xff00u) << 8) | A1;
    uint32_t B = (((uint32_t)(p2 >> 32)) & 0xff000000u) >> 8;

    uint32_t Z = ((d >> 8) & 0xffu) | (d << 24);
    uint64_t p3 = (uint64_t)Z * (uint64_t)k5d;
    uint32_t T2 = ((uint32_t)p3 & 0xff00u) | ((uint32_t)(p3 >> 32) >> 24) | B;

    uint32_t sum = T1 + T2;
    uint32_t t = (((T2 & T1) << 1) + ((T2 ^ T1) & 0xfefefeu));
    t &= 0x1010100u;
    t >>= 8;
    uint32_t x = (t + 0x7f7f7fu) ^ 0x7f7f7fu;
    return (sum - x) | x;
}

GAME_FN(0x4a12a0, THISCALL, uint32_t, Canvas_DrawAlphaMix,
        (uint8_t *self, uint8_t *p2, uint32_t p3, uint32_t p4, uint32_t p5,
         uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9))
{
    uint32_t iv1_val = FIELD(uint32_t, p2, 0x8);
    uint8_t *iv1 = (uint8_t *)(uintptr_t)iv1_val;

    if (CALL(Canvas_ClipBlit, self, (uint32_t)(uintptr_t)p2, p3, p4, p7, p8, p9) != 0) {
        return 0;
    }

    uint32_t self28 = FIELD(uint32_t, self, 0x28);
    uint32_t iv1_28 = FIELD(uint32_t, iv1, 0x28);
    uint32_t iv1_8  = FIELD(uint32_t, iv1, 0x8);

    uint32_t w = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    uint32_t h = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    uint32_t row_dst_adj = self28 - h * 4u;

    uint32_t dst_base_addr = self28 * FIELD(uint32_t, self, 0x7c)
                           + FIELD(uint32_t, self, 0x78) * 4u
                           + FIELD(uint32_t, self, 0x8);
    uint32_t src_base_addr = FIELD(uint32_t, self, 0x6c) * iv1_28
                           + iv1_8
                           + FIELD(uint32_t, self, 0x68) * 4u;

    uint32_t *tbl_5d34 = (uint32_t *)(uintptr_t)ADDR(Canvas_AlphaMixTable3);
    uint32_t *tbl_5934 = (uint32_t *)(uintptr_t)ADDR(Canvas_AlphaMixTable2);
    uint32_t *tbl_5534 = (uint32_t *)(uintptr_t)0x5f5534u;

    uint32_t iVar14 = 0xffu - (p5 >> 16);
    uint32_t iVar20 = 0xffu - ((p5 >> 8) & 0xffu);
    uint32_t iVar17 = 0xffu - (p5 & 0xffu);
    uint32_t p6mid  = (p6 >> 8) & 0xffu;
    uint32_t p6lo   = p6 & 0xffu;
    uint32_t p6hi   = p6 >> 16;

    uint32_t a_p2 = 0, a_p3 = 0, a_p4 = 0, a_p7 = 0, a_p8 = 0, a_p9 = 0;
    for (uint32_t i = 0; i < 0x100u; i++) {
        if (i == 0xffu) {
            a_p2 += iVar14;
            a_p9 += iVar20;
            a_p8 += iVar17;
            a_p7 += p6hi;
            a_p4 += p6mid;
            a_p3 += p6lo;
        }
        tbl_5d34[i] = ((~(a_p8 >> 8)) << 24) | ((~(a_p9 >> 8)) & 0xffu);
        tbl_5934[i] = ((a_p3 >> 8) << 24) | (a_p4 >> 8);
        tbl_5534[i] = ((~(a_p2 >> 8)) << 24) | (a_p7 >> 8);

        a_p2 += iVar14;
        a_p9 += iVar20;
        a_p8 += iVar17;
        a_p7 += p6hi;
        a_p4 += p6mid;
        a_p3 += p6lo;
    }

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t *src = (uint32_t *)(uintptr_t)src_base_addr;
        uint32_t *dst = (uint32_t *)(uintptr_t)dst_base_addr;
        uint32_t row_src_adj = iv1_28
                             - FIELD(uint32_t, self, 0x70) * 4u
                             + FIELD(uint32_t, self, 0x68) * 4u;

        uint32_t outer_count = w;
        do {
            uint32_t inner_count = h;
            do {
                uint32_t s = *src;
                uint32_t pidx = s >> 24;
                uint32_t k5d = tbl_5d34[pidx];
                uint32_t k593 = tbl_5934[pidx];
                uint32_t k553 = tbl_5534[pidx];
                src++;
                uint32_t d = *dst;
                *dst = pal_blend_4a12a0(s, d, k5d, k593, k553);
                dst++;
                inner_count--;
            } while (inner_count != 0);

            dst = (uint32_t *)(uintptr_t)((uintptr_t)dst + row_dst_adj);
            src = (uint32_t *)(uintptr_t)((uintptr_t)src + row_src_adj);
            outer_count--;
        } while (outer_count != 0);
    } else {
        uint32_t strideA_bytes = FIELD(uint32_t, self, 0x98) * 4u;
        uint32_t inner_frac_init = FIELD(uint32_t, self, 0x8c);
        uint32_t inner_inc = FIELD(uint32_t, self, 0x90);
        uint32_t inner_sub = FIELD(uint32_t, self, 0x94);
        uint32_t outer_frac_init = FIELD(uint32_t, self, 0x9c);
        uint32_t outer_inc = FIELD(uint32_t, self, 0xa0);
        uint32_t outer_sub = FIELD(uint32_t, self, 0xa4);
        uint32_t row_src_add = FIELD(uint32_t, self, 0xa8) * iv1_28;
        uint32_t row_src_extra = iv1_28;

        uint32_t *src = (uint32_t *)(uintptr_t)src_base_addr;
        uint32_t *dst = (uint32_t *)(uintptr_t)dst_base_addr;
        uint32_t inner_frac = inner_frac_init;
        uint32_t outer_frac = outer_frac_init;

        uint32_t outer_count = w;
        do {
            uint32_t *row_src = src;
            inner_frac = inner_frac_init;
            uint32_t inner_count = h;
            do {
                uint32_t s = *src;
                uint32_t pidx = s >> 24;
                uint32_t k5d = tbl_5d34[pidx];
                uint32_t k593 = tbl_5934[pidx];
                uint32_t k553 = tbl_5534[pidx];
                src = (uint32_t *)(uintptr_t)((uintptr_t)src + strideA_bytes);
                uint32_t d = *dst;
                *dst = pal_blend_4a12a0(s, d, k5d, k593, k553);
                dst++;

                uint32_t oldf = inner_frac;
                inner_frac += inner_inc;
                if (inner_frac < oldf) {
                    src = (uint32_t *)(uintptr_t)((uintptr_t)src + 4u);
                    inner_frac -= inner_sub;
                }
                inner_count--;
            } while (inner_count != 0);

            src = row_src;
            dst = (uint32_t *)(uintptr_t)((uintptr_t)dst + row_dst_adj);
            src = (uint32_t *)(uintptr_t)((uintptr_t)src + row_src_add);

            uint32_t oldg = outer_frac;
            outer_frac += outer_inc;
            if (outer_frac < oldg) {
                src = (uint32_t *)(uintptr_t)((uintptr_t)src + row_src_extra);
                outer_frac -= outer_sub;
            }
            outer_count--;
        } while (outer_count != 0);
    }

    return 0;
}
