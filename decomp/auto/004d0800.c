#include "../decomp.h"

static void Blend16_4d0800(uint8_t *d, uint16_t s, uint32_t p5) {
    uint16_t dv = *(uint16_t *)d;
    if (dv != s) {
        uint32_t v = (p5 & 0xf0u) << 12;
        const uint16_t *T = (const uint16_t *)0x62ee04;
        *(uint16_t *)d = (uint16_t)(T[(v ^ 0xf0000u) + (uint32_t)dv] + T[(uint32_t)s + v]);
    }
}

/* 16-bit surface blit with lookup-table pixel blending, using clipped setup data */
GAME_FN(0x4d0800, CDECLCALL, uint32_t, Blit_SurfaceBlend16_4d0800,
        (uint32_t p1, uint8_t *p2, uint32_t p3, uint8_t *p4, uint32_t p5,
         uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *out = frame + 0x44;

    if (CALL_CDECL(0x547180, p4, p2, p6, p7, out, p8, p9, p10) != 0)
        return 1;

    int32_t srcPitch = FIELD(int32_t, p2, 8);
    int32_t dstPitch = FIELD(int32_t, p4, 8);
    int32_t w = FIELD(int32_t, out, 0x1c) - FIELD(int32_t, out, 0x14);
    int32_t h = FIELD(int32_t, out, 0x20) - FIELD(int32_t, out, 0x18);

    uint8_t *src = (uint8_t *)((uint32_t)FIELD(int32_t, out, 0x08) * (uint32_t)srcPitch
                             + (uint32_t)FIELD(int32_t, out, 0x04) * 2u
                             + (uint32_t)FIELD(int32_t, p2, 4));
    uint8_t *dst = (uint8_t *)((uint32_t)FIELD(int32_t, out, 0x18) * (uint32_t)dstPitch
                             + (uint32_t)FIELD(int32_t, out, 0x14) * 2u
                             + (uint32_t)FIELD(int32_t, p4, 4));

    if (FIELD(uint8_t, out, 0) == 0) {
        int32_t imgAdvance = (int32_t)((uint32_t)FIELD(int32_t, out, 0x40) * 2u);
        uint32_t accXStart = (uint32_t)FIELD(int32_t, out, 0x34);
        int32_t accXStep = FIELD(int32_t, out, 0x38);
        int32_t accXReset = FIELD(int32_t, out, 0x3c);
        uint32_t accY = (uint32_t)FIELD(int32_t, out, 0x44);
        int32_t accYStep = FIELD(int32_t, out, 0x48);
        int32_t accYReset = FIELD(int32_t, out, 0x4c);
        int32_t rowStep = (int32_t)((uint32_t)srcPitch * (uint32_t)FIELD(int32_t, out, 0x50));

        if (h > 0) {
            int32_t rows = h;
            do {
                accY += (uint32_t)accYStep;
                if ((int32_t)accY >= 0) {
                    src += srcPitch;
                    accY -= (uint32_t)accYReset;
                }

                uint8_t *rowSrc = src;
                uint32_t accX = accXStart;

                if (w > 0) {
                    uint8_t *sp = src;
                    uint8_t *dp = dst;
                    int32_t n = w;
                    do {
                        accX += (uint32_t)accXStep;
                        if ((int32_t)accX >= 0) {
                            sp += 2;
                            accX -= (uint32_t)accXReset;
                        }

                        Blend16_4d0800(dp, *(uint16_t *)sp, p5);

                        sp += imgAdvance;
                        dp += 2;
                    } while (--n != 0);
                }

                dst += dstPitch;
                src = rowSrc + rowStep;
            } while (--rows != 0);
        }
    } else {
        uint32_t rem = ((uint32_t)w) & 7u;
        int32_t blocks = w >> 3;
        int32_t srcAdj = (int32_t)((uint32_t)srcPitch
                                 + (((uint32_t)FIELD(int32_t, out, 0x04)
                                   - (uint32_t)FIELD(int32_t, out, 0x0c)
                                   + rem) * 2u));
        int32_t dstAdj = (int32_t)((uint32_t)dstPitch + ((rem - (uint32_t)w) * 2u));

        if (h > 0) {
            int32_t rows = h;
            do {
                int32_t b = blocks;
                while (b > 0) {
                    int32_t k;
                    for (k = 0; k < 8; k++) {
                        Blend16_4d0800(dst + k * 2, *(uint16_t *)(src + k * 2), p5);
                    }
                    dst += 16;
                    src += 16;
                    b--;
                }

                if (rem != 0) {
                    uint8_t *dp = dst;
                    uint8_t *sp = src;
                    uint32_t k = rem;
                    do {
                        Blend16_4d0800(dp, *(uint16_t *)sp, p5);
                        dp += 2;
                        sp += 2;
                    } while (--k != 0);
                }

                dst += dstAdj;
                src += srcAdj;
            } while (--rows != 0);
        }
    }

    return 0;
}
