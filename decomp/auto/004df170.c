#include "../decomp.h"

/* clipped colour-keyed 16bpp blit that blends source and destination through a lookup table; flag from Blit_ClipSetup picks unscaled (8x unrolled) or stretched path */
GAME_FN(0x4df170, CDECLCALL, uint32_t, Blit_KeyedTableBlend_4df170, (uint32_t a1, uint32_t srcS, uint32_t a3, uint32_t dstS, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9, uint32_t a10, uint32_t a11, uint32_t a12)) {
    int32_t o[21];
    const uint16_t *tbl = (const uint16_t *)0x62ee04;
    uint16_t key = (uint16_t)a5;
    uint32_t c6 = (a6 & 0xf0) << 12;
    uint32_t c7 = (a7 & 0xf0) << 12;
    int32_t srcPitch, dstPitch, width, height;
    uint16_t *d;
    uint16_t *s;

#define BLEND(sp, dp) do { \
        uint16_t p_ = *(sp); \
        if (p_ != key) { \
            uint16_t x_ = tbl[c6 + p_]; \
            uint16_t y_ = tbl[c7 + *(dp)]; \
            *(dp) = (uint16_t)(x_ + y_); \
        } \
    } while (0)

    if (CALL_CDECL(0x547180, dstS, srcS, a8, a9, (uint32_t)o, a10, a11, a12) != 0) {
        return 1;
    }
    srcPitch = FIELD(int32_t, srcS, 8);
    dstPitch = FIELD(int32_t, dstS, 8);
    width = o[7] - o[5];
    height = o[8] - o[6];
    s = (uint16_t *)((char *)0 + (uintptr_t)(o[2] * srcPitch + o[1] * 2 + FIELD(int32_t, srcS, 4)));
    d = (uint16_t *)((char *)0 + (uintptr_t)(o[6] * dstPitch + o[5] * 2 + FIELD(int32_t, dstS, 4)));

    if (((char *)o)[0] != 0) {
        int32_t rem = width & 7;
        int32_t wc = width >> 3;
        int32_t srcAdv = srcPitch + (o[1] - o[3] + rem) * 2;
        int32_t dstAdv = dstPitch + (rem - width) * 2;
        if (height > 0) {
            do {
                int32_t n = wc;
                if (n > 0) {
                    do {
                        BLEND(s + 0, d + 0);
                        BLEND(s + 1, d + 1);
                        BLEND(s + 2, d + 2);
                        BLEND(s + 3, d + 3);
                        BLEND(s + 4, d + 4);
                        BLEND(s + 5, d + 5);
                        BLEND(s + 6, d + 6);
                        BLEND(s + 7, d + 7);
                        d += 8;
                        s += 8;
                        n--;
                    } while (n != 0);
                }
                if (rem > 0) {
                    int32_t i;
                    for (i = 0; i < rem; i++) {
                        BLEND(s + i, d + i);
                    }
                }
                d = (uint16_t *)((char *)d + dstAdv);
                s = (uint16_t *)((char *)s + srcAdv);
                height--;
            } while (height != 0);
        }
        return 0;
    } else {
        int32_t err = o[17];
        int32_t xStepBytes = o[16] * 2;
        int32_t rowAdv = srcPitch * o[20];
        if (height > 0) {
            do {
                uint16_t *rowSrc;
                err += o[18];
                if (err >= 0) {
                    s = (uint16_t *)((char *)s + srcPitch);
                    err -= o[19];
                }
                rowSrc = s;
                if (width > 0) {
                    uint16_t *dp = d;
                    int32_t cnt = width;
                    int32_t e2 = o[13];
                    do {
                        e2 += o[14];
                        if (e2 >= 0) {
                            s = s + 1;
                            e2 -= o[15];
                        }
                        BLEND(s, dp);
                        s = (uint16_t *)((char *)s + xStepBytes);
                        dp++;
                        cnt--;
                    } while (cnt != 0);
                }
                s = (uint16_t *)((char *)rowSrc + rowAdv);
                d = (uint16_t *)((char *)d + dstPitch);
                height--;
            } while (height != 0);
        }
        return 0;
    }
#undef BLEND
}
