#include "../decomp.h"

typedef struct BlitSurface_4c0d10 {
    uint32_t field00; /* 0x00 */
    uint8_t *data;    /* 0x04 */
    int32_t pitch;    /* 0x08 */
} BlitSurface_4c0d10;
_Static_assert(offsetof(BlitSurface_4c0d10, data) == 0x04 &&
               offsetof(BlitSurface_4c0d10, pitch) == 0x08, "BlitSurface_4c0d10");

typedef struct BlitSetup_4c0d10 {
    uint8_t flag;    /* 0x00 */
    uint8_t pad[3];  /* 0x01 */
    int32_t f04;     /* 0x04 */
    int32_t f08;     /* 0x08 */
    int32_t f0c;     /* 0x0c */
    int32_t f10;     /* 0x10 */
    int32_t f14;     /* 0x14 */
    int32_t f18;     /* 0x18 */
    int32_t f1c;     /* 0x1c */
    int32_t f20;     /* 0x20 */
    int32_t f24;     /* 0x24 */
    int32_t f28;     /* 0x28 */
    int32_t f2c;     /* 0x2c */
    int32_t f30;     /* 0x30 */
    int32_t f34;     /* 0x34 */
    int32_t f38;     /* 0x38 */
    int32_t f3c;     /* 0x3c */
    int32_t f40;     /* 0x40 */
    int32_t f44;     /* 0x44 */
    int32_t f48;     /* 0x48 */
    int32_t f4c;     /* 0x4c */
    int32_t f50;     /* 0x50 */
} BlitSetup_4c0d10;
_Static_assert(offsetof(BlitSetup_4c0d10, flag) == 0x00 &&
               offsetof(BlitSetup_4c0d10, f04) == 0x04 &&
               offsetof(BlitSetup_4c0d10, f08) == 0x08 &&
               offsetof(BlitSetup_4c0d10, f0c) == 0x0c &&
               offsetof(BlitSetup_4c0d10, f14) == 0x14 &&
               offsetof(BlitSetup_4c0d10, f18) == 0x18 &&
               offsetof(BlitSetup_4c0d10, f1c) == 0x1c &&
               offsetof(BlitSetup_4c0d10, f20) == 0x20 &&
               offsetof(BlitSetup_4c0d10, f34) == 0x34 &&
               offsetof(BlitSetup_4c0d10, f38) == 0x38 &&
               offsetof(BlitSetup_4c0d10, f3c) == 0x3c &&
               offsetof(BlitSetup_4c0d10, f40) == 0x40 &&
               offsetof(BlitSetup_4c0d10, f44) == 0x44 &&
               offsetof(BlitSetup_4c0d10, f48) == 0x48 &&
               offsetof(BlitSetup_4c0d10, f4c) == 0x4c &&
               offsetof(BlitSetup_4c0d10, f50) == 0x50 &&
               sizeof(BlitSetup_4c0d10) == 0x54, "BlitSetup_4c0d10");

static int32_t BlitSar32_4c0d10(int32_t value, unsigned shift)
{
    uint32_t u = (uint32_t)value;
    if (u & 0x80000000u) {
        return (int32_t)(~((~u) >> shift));
    }
    return (int32_t)(u >> shift);
}

static void BlitStorePixel_4c0d10(volatile uint8_t *dst, const volatile uint8_t *src)
{
    uint8_t b0 = src[0];
    uint8_t b1 = src[1];
    uint8_t b2 = src[2];
    uint16_t word = (uint16_t)((((uint16_t)(b2 & 0xf8) << 5) |
                                (uint16_t)(b1 & 0xfc)) << 3 |
                               (uint16_t)(b0 >> 3));
    dst[0] = (uint8_t)word;
    dst[1] = (uint8_t)(word >> 8);
    uint8_t b3 = src[3];
    dst[2] = (uint8_t)(b3 >> 4);
}

/* Converts clipped 32-bit source pixels into 16-bit color plus alpha in 4-byte destination pixels. */
GAME_FN(0x4c0d10, CDECLCALL, uint32_t, Blit_ConvertSurface_4c0d10,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5,
         uint32_t arg6, uint32_t arg7, uint32_t arg8, uint32_t arg9, uint32_t arg10))
{
    BlitSetup_4c0d10 setup;

    if (CALL_CDECL(0x547180, (void *)arg4, (void *)arg2, arg6, arg7,
                   (void *)&setup, (void *)arg8, (void *)arg9, (void *)arg10) != 0) {
        return 1;
    }

    BlitSurface_4c0d10 *srcSurf = (BlitSurface_4c0d10 *)arg2;
    BlitSurface_4c0d10 *dstSurf = (BlitSurface_4c0d10 *)arg4;

    int32_t srcPitch = srcSurf->pitch;
    int32_t dstPitch = dstSurf->pitch;
    int32_t width = (int32_t)((uint32_t)setup.f1c - (uint32_t)setup.f14);
    int32_t height = (int32_t)((uint32_t)setup.f20 - (uint32_t)setup.f18);

    uint8_t *srcPtr = (uint8_t *)((uint32_t)srcSurf->data +
                                  (uint32_t)setup.f08 * (uint32_t)srcPitch +
                                  (uint32_t)setup.f04 * 4u);
    uint8_t *dstPtr = (uint8_t *)((uint32_t)dstSurf->data +
                                  (uint32_t)setup.f18 * (uint32_t)dstPitch +
                                  (uint32_t)setup.f14 * 4u);

    if (setup.flag != 0) {
        int32_t blocks = BlitSar32_4c0d10(width, 3);
        int32_t rem = (int32_t)((uint32_t)width & 7u);
        int32_t srcRowAdvance = (int32_t)((uint32_t)srcPitch +
                                          ((uint32_t)setup.f04 -
                                           (uint32_t)setup.f0c +
                                           (uint32_t)rem) * 4u);
        int32_t dstRowAdvance = (int32_t)((uint32_t)dstPitch +
                                          ((uint32_t)rem - (uint32_t)width) * 4u);

        if (height <= 0) {
            return 0;
        }

        int32_t rows = height;
        do {
            if (blocks > 0) {
                int32_t b = blocks;
                do {
                    int32_t i;
                    for (i = 0; i < 8; i++) {
                        BlitStorePixel_4c0d10(dstPtr + (uint32_t)i * 4u,
                                              srcPtr + (uint32_t)i * 4u);
                    }
                    srcPtr = (uint8_t *)((uint32_t)srcPtr + 32u);
                    dstPtr = (uint8_t *)((uint32_t)dstPtr + 32u);
                    b--;
                } while (b != 0);
            }

            if (rem > 0) {
                uint8_t *sp = srcPtr;
                uint8_t *dp = dstPtr;
                int32_t c = rem;
                do {
                    BlitStorePixel_4c0d10(dp, sp);
                    sp = (uint8_t *)((uint32_t)sp + 4u);
                    dp = (uint8_t *)((uint32_t)dp + 4u);
                    c--;
                } while (c != 0);
            }

            srcPtr = (uint8_t *)((uint32_t)srcPtr + (uint32_t)srcRowAdvance);
            dstPtr = (uint8_t *)((uint32_t)dstPtr + (uint32_t)dstRowAdvance);
            rows--;
        } while (rows != 0);

        return 0;
    } else {
        int32_t sourceStep = (int32_t)((uint32_t)setup.f40 * 4u);
        int32_t srcMultiplier = (int32_t)((uint32_t)srcPitch * (uint32_t)setup.f50);
        int32_t vAcc = setup.f44;
        int32_t hInit = setup.f34;
        int32_t hStep = setup.f38;
        int32_t hMod = setup.f3c;
        int32_t vStep = setup.f48;
        int32_t vMod = setup.f4c;

        if (height <= 0) {
            return 0;
        }

        int32_t rows = height;
        do {
            vAcc = (int32_t)((uint32_t)vAcc + (uint32_t)vStep);
            if (vAcc >= 0) {
                srcPtr = (uint8_t *)((uint32_t)srcPtr + (uint32_t)srcPitch);
                vAcc = (int32_t)((uint32_t)vAcc - (uint32_t)vMod);
            }

            uint8_t *rowBase = srcPtr;

            if (width > 0) {
                int32_t hAcc = hInit;
                uint8_t *sp = rowBase;
                uint8_t *dp = dstPtr;
                int32_t cnt = width;
                do {
                    hAcc = (int32_t)((uint32_t)hAcc + (uint32_t)hStep);
                    if (hAcc >= 0) {
                        sp = (uint8_t *)((uint32_t)sp + 4u);
                        hAcc = (int32_t)((uint32_t)hAcc - (uint32_t)hMod);
                    }

                    BlitStorePixel_4c0d10(dp, sp);
                    dp = (uint8_t *)((uint32_t)dp + 4u);
                    sp = (uint8_t *)((uint32_t)sp + (uint32_t)sourceStep);
                    cnt--;
                } while (cnt != 0);
            }

            dstPtr = (uint8_t *)((uint32_t)dstPtr + (uint32_t)dstPitch);
            srcPtr = (uint8_t *)((uint32_t)rowBase + (uint32_t)srcMultiplier);
            rows--;
        } while (rows != 0);

        return 0;
    }
}
