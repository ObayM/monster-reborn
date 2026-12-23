#include "../decomp.h"

/* Clipped surface blit: calls Blit_ClipSetup and copies the clipped span, with an 8-dword rotated path. */
typedef struct Surface {
    uint32_t field0; /* 0x00 */
    uint32_t pixels; /* 0x04 */
    int32_t pitch;   /* 0x08 */
} Surface;
_Static_assert(offsetof(Surface, pixels) == 4 && offsetof(Surface, pitch) == 8, "Surface");

typedef struct BlitSetup {
    uint8_t flag;         /* 0x00 */
    uint8_t pad00[3];     /* 0x01 */
    int32_t f04;          /* 0x04 */
    int32_t f08;          /* 0x08 */
    int32_t f0c;          /* 0x0c */
    uint32_t unused10;    /* 0x10 */
    int32_t f14;          /* 0x14 */
    int32_t f18;          /* 0x18 */
    int32_t f1c;          /* 0x1c */
    int32_t f20;          /* 0x20 */
    uint32_t unused24[4]; /* 0x24..0x33 */
    int32_t f34;          /* 0x34 */
    int32_t f38;          /* 0x38 */
    int32_t f3c;          /* 0x3c */
    int32_t f40;          /* 0x40 */
    int32_t f44;          /* 0x44 */
    int32_t f48;          /* 0x48 */
    int32_t f4c;          /* 0x4c */
    int32_t f50;          /* 0x50 */
} BlitSetup;
_Static_assert(offsetof(BlitSetup, f04) == 0x04 &&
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
               offsetof(BlitSetup, f50) == 0x50, "BlitSetup");

static uint32_t Rd32(uint32_t addr) {
    return *(volatile uint32_t *)(void *)addr;
}

static void Wr32(uint32_t addr, uint32_t value) {
    *(volatile uint32_t *)(void *)addr = value;
}

static int32_t Sar3(int32_t x) {
    if (x >= 0) {
        return (int32_t)((uint32_t)x >> 3);
    }
    return (int32_t)(~((~((uint32_t)x)) >> 3));
}

GAME_FN(0x4ba020, CDECLCALL, uint32_t, Blit_Copy_4ba020,
        (uint32_t unused1, uint32_t srcAddr, uint32_t unused3, uint32_t dstAddr,
         uint32_t unused5, int32_t x, int32_t y, uint32_t srcRect,
         uint32_t size, uint32_t clipRect))
{
    BlitSetup setup;

    uint32_t err = CALL_CDECL(0x547180, dstAddr, srcAddr, (uint32_t)x, (uint32_t)y,
                              (uint32_t)&setup, srcRect, size, clipRect);
    if (err != 0) {
        return 1;
    }

    Surface *src = (Surface *)srcAddr;
    Surface *dst = (Surface *)dstAddr;

    uint32_t srcPitch = (uint32_t)src->pitch;
    uint32_t dstPitch = (uint32_t)dst->pitch;

    uint32_t f04 = (uint32_t)setup.f04;
    uint32_t f08 = (uint32_t)setup.f08;
    uint32_t f14 = (uint32_t)setup.f14;
    uint32_t f18 = (uint32_t)setup.f18;
    uint32_t f1c = (uint32_t)setup.f1c;
    uint32_t f20 = (uint32_t)setup.f20;

    int32_t width = (int32_t)(f1c - f14);
    int32_t height = (int32_t)(f20 - f18);

    uint32_t srcPtr = src->pixels + f08 * srcPitch + f04 * 4u;
    uint32_t dstPtr = dst->pixels + f18 * dstPitch + f14 * 4u;

    if (setup.flag == 0) {
        uint32_t local_20 = (uint32_t)setup.f34;
        uint32_t local_1c = (uint32_t)setup.f38;
        uint32_t local_18 = (uint32_t)setup.f3c;
        uint32_t local_14 = (uint32_t)setup.f40;
        uint32_t local_10 = (uint32_t)setup.f44;
        uint32_t local_c  = (uint32_t)setup.f48;
        uint32_t local_8  = (uint32_t)setup.f4c;
        uint32_t local_4  = (uint32_t)setup.f50;

        uint32_t srcStep = local_14 << 2;
        uint32_t rowMul = srcPitch * local_4;
        uint32_t vAcc = local_10;
        int32_t rows = height;

        if (rows > 0) {
            do {
                vAcc = vAcc + local_c;
                if ((int32_t)vAcc >= 0) {
                    srcPtr = srcPtr + srcPitch;
                    vAcc = vAcc - local_8;
                }

                uint32_t rowSrc = srcPtr;

                if (width > 0) {
                    uint32_t pSrc = rowSrc;
                    uint32_t pDst = dstPtr;
                    uint32_t hAcc = local_20;
                    int32_t cnt = width;

                    do {
                        hAcc = hAcc + local_1c;
                        if ((int32_t)hAcc >= 0) {
                            pSrc = pSrc + 4u;
                            hAcc = hAcc - local_18;
                        }

                        uint32_t v = Rd32(pSrc);
                        Wr32(pDst, v);

                        pSrc = pSrc + srcStep;
                        pDst = pDst + 4u;
                        cnt = cnt - 1;
                    } while (cnt != 0);
                }

                dstPtr = dstPtr + dstPitch;
                srcPtr = rowSrc + rowMul;
                rows = rows - 1;
            } while (rows != 0);
        }
    } else {
        uint32_t local_48 = (uint32_t)setup.f0c;
        int32_t q = Sar3(width);
        uint32_t rem = ((uint32_t)width) & 7u;
        uint32_t srcRowAdv = srcPitch + (f04 - local_48 + rem) * 4u;
        uint32_t dstRowAdv = dstPitch + (rem - (uint32_t)width) * 4u;
        int32_t rows = height;

        if (rows > 0) {
            do {
                if (q > 0) {
                    int32_t chunks = q;
                    do {
                        uint32_t i;
                        for (i = 0; i < 8u; i++) {
                            uint32_t v = Rd32(srcPtr + i * 4u);
                            Wr32(dstPtr + i * 4u, v);
                        }
                        srcPtr = srcPtr + 32u;
                        dstPtr = dstPtr + 32u;
                        chunks = chunks - 1;
                    } while (chunks != 0);
                }

                if (rem != 0) {
                    uint32_t delta = srcPtr - dstPtr;
                    uint32_t temp = dstPtr;
                    uint32_t cnt = rem;
                    do {
                        uint32_t v = Rd32(delta + temp);
                        Wr32(temp, v);
                        temp = temp + 4u;
                        cnt = cnt - 1;
                    } while (cnt != 0);
                }

                dstPtr = dstPtr + dstRowAdv;
                srcPtr = srcPtr + srcRowAdv;
                rows = rows - 1;
            } while (rows != 0);
        }
    }

    return 0;
}
