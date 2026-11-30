#include "../decomp.h"

/* 16-bit surface blit that blends differing pixels through a lookup table (0x62ee04); fast unscaled path or scaled path */
static void Blend16_4d0800(uint8_t *d, uint16_t s, uint32_t p5) {
    uint16_t dv = *(uint16_t *)d;
    if (dv != s) {
        uint32_t v = (p5 & 0xf0) << 12;
        uint16_t *T = (uint16_t *)0x62ee04;
        *(uint16_t *)d = (uint16_t)(T[(v ^ 0xf0000) + dv] + T[s + v]);
    }
}

GAME_FN(0x4d0800, CDECLCALL, uint32_t, Blit_Blend16_4d0800,
        (uint32_t p1, uint8_t *p2, uint32_t p3, uint8_t *p4, uint32_t p5,
         uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10)) {
    uint32_t buf[21];
    #define O(off) (((int32_t *)buf)[(off) / 4])
    int32_t srcPitch, dstPitch, w, h;
    uint8_t *src, *dst;

    if (CALL_CDECL(0x547180, p4, p2, p6, p7, buf, p8, p9, p10) != 0)
        return 1;

    srcPitch = FIELD(int32_t, p2, 8);
    dstPitch = FIELD(int32_t, p4, 8);
    w = O(0x1c) - O(0x14);
    h = O(0x20) - O(0x18);
    src = (uint8_t *)(O(8) * srcPitch + O(4) * 2 + FIELD(int32_t, p2, 4));
    dst = (uint8_t *)(O(0x18) * dstPitch + O(0x14) * 2 + FIELD(int32_t, p4, 4));

    if (*(char *)buf == 0) {
        int32_t accy = O(0x44);
        int32_t rowStep = srcPitch * O(0x50);
        if (h > 0) {
            int32_t rows = h;
            do {
                int32_t accx;
                uint8_t *rowsrc;
                accy += O(0x48);
                if (accy >= 0) {
                    src += srcPitch;
                    accy -= O(0x4c);
                }
                rowsrc = src;
                accx = O(0x34);
                if (w > 0) {
                    uint8_t *sp = src;
                    uint8_t *dp = dst;
                    int32_t n = w;
                    do {
                        accx += O(0x38);
                        if (accx >= 0) {
                            sp += 2;
                            accx -= O(0x3c);
                        }
                        Blend16_4d0800(dp, *(uint16_t *)sp, p5);
                        sp += O(0x40) * 2;
                        dp += 2;
                        n--;
                    } while (n != 0);
                }
                dst += dstPitch;
                src = rowsrc + rowStep;
                rows--;
            } while (rows != 0);
        }
    } else {
        uint32_t rem = (uint32_t)w & 7;
        int32_t blocks = w >> 3;
        int32_t srcAdj = srcPitch + ((O(4) - O(0xc)) + (int32_t)rem) * 2;
        int32_t dstAdj = dstPitch + ((int32_t)rem - w) * 2;
        if (h > 0) {
            int32_t rows = h;
            do {
                int32_t b;
                for (b = 0; b < blocks; b++) {
                    int32_t k;
                    for (k = 0; k < 8; k++)
                        Blend16_4d0800(dst + k * 2, *(uint16_t *)(src + k * 2), p5);
                    dst += 16;
                    src += 16;
                }
                if ((int32_t)rem > 0) {
                    uint8_t *dp = dst;
                    uint32_t k;
                    for (k = 0; k < rem; k++) {
                        Blend16_4d0800(dp, *(uint16_t *)(src + k * 2), p5);
                        dp += 2;
                    }
                }
                dst += dstAdj;
                src += srcAdj;
                rows--;
            } while (rows != 0);
        }
    }
    #undef O
    return 0;
}
