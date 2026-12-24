#include "../decomp.h"

/* Blit a 3-byte-per-pixel source into a 4-byte-per-pixel destination after clipping via Blit_ClipSetup */
typedef struct Surface {
    uint32_t vtbl;      /* 0x00 */
    uint32_t data;      /* 0x04 */
    int32_t pitch;      /* 0x08 */
} Surface;
_Static_assert(offsetof(Surface, data) == 4 && offsetof(Surface, pitch) == 8, "Surface");

typedef struct BlitSetup {
    uint8_t flag;       /* 0x00 */
    uint8_t pad01[3];
    int32_t f04;        /* 0x04 */
    int32_t f08;        /* 0x08 */
    int32_t f0c;        /* 0x0c */
    int32_t f10;        /* 0x10 */
    int32_t f14;        /* 0x14 */
    int32_t f18;        /* 0x18 */
    int32_t f1c;        /* 0x1c */
    int32_t f20;        /* 0x20 */
    int32_t pad24[4];   /* 0x24 */
    int32_t f34;        /* 0x34 */
    int32_t f38;        /* 0x38 */
    int32_t f3c;        /* 0x3c */
    int32_t f40;        /* 0x40 */
    int32_t f44;        /* 0x44 */
    int32_t f48;        /* 0x48 */
    int32_t f4c;        /* 0x4c */
    int32_t f50;        /* 0x50 */
} BlitSetup;
_Static_assert(offsetof(BlitSetup, flag) == 0x00 &&
               offsetof(BlitSetup, f04) == 0x04 &&
               offsetof(BlitSetup, f08) == 0x08 &&
               offsetof(BlitSetup, f0c) == 0x0c &&
               offsetof(BlitSetup, f14) == 0x14 &&
               offsetof(BlitSetup, f18) == 0x18 &&
               offsetof(BlitSetup, f1c) == 0x1c &&
               offsetof(BlitSetup, f20) == 0x20 &&
               offsetof(BlitSetup, f34) == 0x34 &&
               offsetof(BlitSetup, f38) == 0x38 &&
               offsetof(BlitSetup, f3c) == 0x3c &&
               offsetof(BlitSetup, f40) == 0x40 &&
               offsetof(BlitSetup, f44) == 0x44 &&
               offsetof(BlitSetup, f48) == 0x48 &&
               offsetof(BlitSetup, f4c) == 0x4c &&
               offsetof(BlitSetup, f50) == 0x50 &&
               sizeof(BlitSetup) == 0x54, "BlitSetup");

static uint8_t *PtrAdd8(uint8_t *p, int32_t off) {
    return (uint8_t *)((uint32_t)p + (uint32_t)off);
}

GAME_FN(0x4b63c0, CDECLCALL, int, Blit_ConvertPixels_4b63c0,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5,
         uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10))
{
    Surface *src = (Surface *)p2;
    Surface *dst = (Surface *)p4;
    BlitSetup *setup = (BlitSetup *)((uint8_t *)guest_frame() + 0x4c);

    if (CALL_CDECL(0x547180, p4, p2, p6, p7, setup, p8, p9, p10) != 0)
        return 1;

    int32_t srcPitch = src->pitch;
    int32_t dstPitch = dst->pitch;
    int32_t width = (int32_t)((uint32_t)setup->f1c - (uint32_t)setup->f14);
    int32_t height = (int32_t)((uint32_t)setup->f20 - (uint32_t)setup->f18);

    uint8_t *sp = (uint8_t *)(src->data
                    + (uint32_t)setup->f08 * (uint32_t)srcPitch
                    + (uint32_t)setup->f04 * 3u);
    uint8_t *dp = (uint8_t *)(dst->data
                    + (uint32_t)setup->f18 * (uint32_t)dstPitch
                    + (uint32_t)setup->f14 * 4u);

    if (setup->flag == 0) {
        int32_t pixelStep = (int32_t)(3u * (uint32_t)setup->f40);
        int32_t srcRowStep = (int32_t)((uint32_t)srcPitch * (uint32_t)setup->f50);
        if (height <= 0)
            return 0;

        uint32_t vAcc = (uint32_t)setup->f44;
        int32_t rows = height;
        do {
            vAcc = vAcc + (uint32_t)setup->f48;
            if ((vAcc & 0x80000000u) == 0) {
                sp = PtrAdd8(sp, srcPitch);
                vAcc = vAcc - (uint32_t)setup->f4c;
            }

            uint8_t *rowStart = sp;
            uint32_t hAcc = (uint32_t)setup->f34;
            if (width > 0) {
                int32_t n = width;
                uint8_t *d2 = PtrAdd8(dp, 2);
                do {
                    hAcc = hAcc + (uint32_t)setup->f38;
                    if ((hAcc & 0x80000000u) == 0) {
                        sp = PtrAdd8(sp, 3);
                        hAcc = hAcc - (uint32_t)setup->f3c;
                    }
                    uint8_t s1 = sp[1];
                    uint8_t s0 = sp[0];
                    uint8_t s2 = sp[2];
                    d2[-2] = s2;
                    d2[0] = s0;
                    d2[-1] = s1;
                    d2[1] = 0;
                    sp = PtrAdd8(sp, pixelStep);
                    d2 = PtrAdd8(d2, 4);
                    n--;
                } while (n != 0);
            }

            sp = PtrAdd8(rowStart, srcRowStep);
            dp = PtrAdd8(dp, dstPitch);
            rows--;
        } while (rows != 0);
        return 0;
    } else {
        int32_t blocks = width >> 3;
        int32_t rem = (int32_t)((uint32_t)width & 7u);
        uint32_t v = (uint32_t)setup->f04 - (uint32_t)setup->f0c;
        v += (uint32_t)rem;
        int32_t srcRowAdv = (int32_t)((uint32_t)srcPitch + v * 3u);
        int32_t dstRowAdv = (int32_t)((uint32_t)dstPitch + ((uint32_t)rem - (uint32_t)width) * 4u);

        if (height <= 0)
            return 0;

        int32_t rows = height;
        do {
            if (blocks > 0) {
                int32_t b = blocks;
                for (int32_t i = 0; i < b; i++) {
                    for (int k = 0; k < 8; k++) {
                        uint8_t s0 = sp[0];
                        uint8_t s1 = sp[1];
                        uint8_t s2 = sp[2];
                        dp[0] = s2;
                        dp[1] = s1;
                        dp[2] = s0;
                        dp[3] = 0;
                        sp = PtrAdd8(sp, 3);
                        dp = PtrAdd8(dp, 4);
                    }
                }
            }
            if (rem > 0) {
                uint8_t *s2p = PtrAdd8(sp, 2);
                uint8_t *d2p = PtrAdd8(dp, 2);
                int32_t r = rem;
                do {
                    uint8_t b1 = s2p[-1];
                    uint8_t b0 = s2p[-2];
                    uint8_t b2 = s2p[0];
                    d2p[-2] = b2;
                    d2p[0] = b0;
                    d2p[-1] = b1;
                    d2p[1] = 0;
                    s2p = PtrAdd8(s2p, 3);
                    d2p = PtrAdd8(d2p, 4);
                    r--;
                } while (r != 0);
            }
            dp = PtrAdd8(dp, dstRowAdv);
            sp = PtrAdd8(sp, srcRowAdv);
            rows--;
        } while (rows != 0);
        return 0;
    }
}
