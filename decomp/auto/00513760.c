#include "../decomp.h"

/* masked 16bpp blit through a colour lookup table, with colour-key and a blended or per-pixel-call mode */
GAME_FN(0x513760, CDECLCALL, uint32_t, Blit_Remap16_513760, (uint32_t p1, uint8_t *src, uint32_t p3, uint8_t *dst, uint32_t p5, uint32_t p6_, uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10, uint32_t p11)) {
    uint32_t out[24];
    uint16_t key = (uint16_t)p6_;
    const uint16_t *tbl = (const uint16_t *)0x62ee04;
    int32_t srcPitch, dstPitch, width, height;
    uint8_t *srcp, *dstp;

    if (CALL_CDECL(0x547180, dst, src, p7, p8, out, p9, p10, p11) != 0)
        return 1;

    srcPitch = FIELD(int32_t, src, 8);
    dstPitch = FIELD(int32_t, dst, 8);
    width = (int32_t)out[7] - (int32_t)out[5];
    height = (int32_t)out[8] - (int32_t)out[6];
    srcp = (uint8_t *)((int32_t)out[2] * srcPitch + (int32_t)out[1] * 2 + FIELD(int32_t, src, 4));
    dstp = (uint8_t *)((int32_t)out[6] * dstPitch + (int32_t)out[5] * 2 + FIELD(int32_t, dst, 4));

    if ((uint8_t)out[0] == 0) {
        int32_t accy = (int32_t)out[17];
        int32_t ystep = srcPitch * (int32_t)out[20];
        int32_t rows;
        if (height <= 0) return 0;
        rows = height;
        do {
            uint8_t *rowstart;
            int32_t accx;
            uint8_t *d;
            accy += (int32_t)out[18];
            if (accy >= 0) {
                srcp += srcPitch;
                accy -= (int32_t)out[19];
            }
            rowstart = srcp;
            accx = (int32_t)out[13];
            d = dstp;
            if (width > 0) {
                int32_t cnt = width;
                do {
                    uint16_t s;
                    accx += (int32_t)out[14];
                    if (accx >= 0) {
                        srcp += 2;
                        accx -= (int32_t)out[15];
                    }
                    s = *(uint16_t *)srcp;
                    if (s != key) {
                        uint32_t dv = *(uint16_t *)d;
                        uint32_t t = tbl[((p5 & 0xf0) << 12) + s];
                        uint32_t x = (((((t ^ dv) >> 1) & 0x7bef) + (t & dv)) & 0x8410);
                        int16_t s16 = (int16_t)(x + 0x3df0);
                        uint32_t u = ((uint32_t)(int32_t)(s16 >> 5)) & 0xfbff;
                        u = (u + 0x200) ^ 0x3ef;
                        *(uint16_t *)d = (uint16_t)((t - u + dv) | u);
                    }
                    srcp += (int32_t)out[16] * 2;
                    d += 2;
                } while (--cnt != 0);
            }
            srcp = rowstart + ystep;
            dstp += dstPitch;
            accy = accy;
        } while (--rows != 0);
        return 0;
    } else {
        int32_t groups = width >> 3;
        int32_t rem = width & 7;
        int32_t srcAdj = srcPitch + (((int32_t)out[1] - (int32_t)out[3]) + rem) * 2;
        int32_t dstAdj = dstPitch + (rem - width) * 2;
        int32_t rows;
        if (height <= 0) return 0;
        rows = height;
        do {
            int32_t g;
            int32_t r;
            uint8_t *sp;
            for (g = groups; g > 0; g--) {
                int k;
                for (k = 0; k < 8; k++) {
                    uint16_t s = *(uint16_t *)(srcp + k * 2);
                    if (s != key) {
                        uint32_t tmp = tbl[((p5 & 0xf0) << 12) + s];
                        CALL_THIS(0x4ee620, (uint32_t)(dstp + k * 2), (uint32_t)&tmp);
                    }
                }
                srcp += 0x10;
                dstp += 0x10;
            }
            sp = srcp;
            for (r = rem; r > 0; r--) {
                uint16_t s = *(uint16_t *)sp;
                if (s != key) {
                    uint32_t tmp = tbl[((p5 & 0xf0) << 12) + s];
                    CALL_THIS(0x4ee620, (uint32_t)(dstp + (sp - srcp)), (uint32_t)&tmp);
                }
                sp += 2;
            }
            dstp += dstAdj;
            srcp += srcAdj;
        } while (--rows != 0);
        return 0;
    }
}
