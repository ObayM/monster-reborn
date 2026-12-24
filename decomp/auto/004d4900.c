#include "../decomp.h"

static uint32_t Load32U(uint32_t addr) {
    const uint8_t *p = (const uint8_t *)(uintptr_t)addr;
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint8_t TableB_Read(uint32_t p6, uint8_t b3) {
    uint32_t addr = 0x00a2ee04u + p6 + ((uint32_t)b3 << 8);
    return *(const uint8_t *)(uintptr_t)addr;
}

static uint8_t TableA_Read(uint32_t ramp, uint32_t diff) {
    uint32_t addr = 0x0060ef03u + ramp + diff;
    return *(const uint8_t *)(uintptr_t)addr;
}

static void BlendPixelInline(uint32_t dstAddr, uint32_t srcAddr, uint32_t p6) {
    const uint8_t *src = (const uint8_t *)(uintptr_t)srcAddr;
    uint8_t *dst = (uint8_t *)(uintptr_t)dstAddr;
    uint8_t b3 = src[3];
    uint32_t ramp = (uint32_t)TableB_Read(p6, b3) << 9;

    uint8_t d0 = dst[0];
    uint8_t s0 = src[0];
    dst[0] = (uint8_t)(d0 + TableA_Read(ramp, (uint32_t)s0 - (uint32_t)d0));

    uint8_t d1 = dst[1];
    uint8_t s1 = src[1];
    dst[1] = (uint8_t)(d1 + TableA_Read(ramp, (uint32_t)s1 - (uint32_t)d1));

    uint8_t d2 = dst[2];
    uint8_t s2 = src[2];
    dst[2] = (uint8_t)(d2 + TableA_Read(ramp, (uint32_t)s2 - (uint32_t)d2));
}

typedef struct GfxSurface {
    uint32_t field0;   /* 0x00 */
    uint8_t *pixels;   /* 0x04 */
    int32_t stride;    /* 0x08 */
} GfxSurface;
_Static_assert(offsetof(GfxSurface, pixels) == 4 && offsetof(GfxSurface, stride) == 8, "GfxSurface");

typedef struct BlitSetup {
    uint8_t flag;          /* 0x00 */
    uint8_t pad0[3];
    int32_t f04;           /* 0x04 */
    int32_t f08;           /* 0x08 */
    int32_t f0c;           /* 0x0c */
    uint8_t pad1[4];
    int32_t f14;           /* 0x14 */
    int32_t f18;           /* 0x18 */
    int32_t f1c;           /* 0x1c */
    int32_t f20;           /* 0x20 */
    uint8_t pad2[0x10];
    int32_t f34;           /* 0x34 */
    int32_t f38;           /* 0x38 */
    int32_t f3c;           /* 0x3c */
    int32_t f40;           /* 0x40 */
    int32_t f44;           /* 0x44 */
    int32_t f48;           /* 0x48 */
    int32_t f4c;           /* 0x4c */
    int32_t f50;           /* 0x50 */
} BlitSetup;
_Static_assert(offsetof(BlitSetup, flag) == 0x00 && offsetof(BlitSetup, f04) == 0x04 &&
               offsetof(BlitSetup, f08) == 0x08 && offsetof(BlitSetup, f0c) == 0x0c &&
               offsetof(BlitSetup, f14) == 0x14 && offsetof(BlitSetup, f18) == 0x18 &&
               offsetof(BlitSetup, f1c) == 0x1c && offsetof(BlitSetup, f20) == 0x20 &&
               offsetof(BlitSetup, f34) == 0x34 && offsetof(BlitSetup, f38) == 0x38 &&
               offsetof(BlitSetup, f3c) == 0x3c && offsetof(BlitSetup, f40) == 0x40 &&
               offsetof(BlitSetup, f44) == 0x44 && offsetof(BlitSetup, f48) == 0x48 &&
               offsetof(BlitSetup, f4c) == 0x4c && offsetof(BlitSetup, f50) == 0x50 &&
               sizeof(BlitSetup) == 0x54, "BlitSetup");

/* blits a clipped source surface into a 24-bit destination using lookup tables */
GAME_FN(0x4d4900, CDECLCALL, int32_t, Blit_ClipRender_4d4900,
        (uint32_t p1, const GfxSurface *p2, uint32_t p3, const GfxSurface *p4,
         uint32_t p5, uint32_t p6, int32_t p7, int32_t p8,
         const void *p9, const void *p10, const void *p11))
{
    BlitSetup setup;

    if (CALL_CDECL(0x547180, p4, p2, p7, p8, &setup, p9, p10, p11) != 0) {
        return 1;
    }

    uint32_t dstStride = (uint32_t)p4->stride;
    uint32_t srcStride = (uint32_t)p2->stride;

    int32_t local_38 = setup.f1c;
    int32_t local_34 = setup.f20;
    int32_t local_40 = setup.f14;
    int32_t local_3c = setup.f18;

    int32_t widthDiff = (int32_t)((uint32_t)local_38 - (uint32_t)local_40);
    int32_t heightDiff = (int32_t)((uint32_t)local_34 - (uint32_t)local_3c);

    int32_t local_50 = setup.f04;
    int32_t local_4c = setup.f08;
    int32_t local_48 = setup.f0c;

    uint32_t dstBase = (uint32_t)(uintptr_t)p4->pixels
                     + (uint32_t)local_3c * dstStride
                     + 3u * (uint32_t)local_40;
    uint32_t srcBase = (uint32_t)(uintptr_t)p2->pixels
                     + (uint32_t)local_4c * srcStride
                     + 4u * (uint32_t)local_50;

    if (setup.flag == 0) {
        int32_t local_20 = setup.f34;
        int32_t local_1c = setup.f38;
        int32_t local_18 = setup.f3c;
        int32_t local_14 = setup.f40;
        int32_t local_10 = setup.f44;
        int32_t local_c = setup.f48;
        int32_t local_8 = setup.f4c;
        int32_t local_4 = setup.f50;

        uint32_t srcStepBytes = (uint32_t)local_14 * 4u;
        uint32_t srcRowAdvance = srcStride * (uint32_t)local_4;
        uint32_t acc = (uint32_t)local_10;
        uint32_t srcRowPtr = srcBase;
        uint32_t dstRowPtr = dstBase;
        int32_t rows = heightDiff;

        if (rows <= 0) {
            return 0;
        }

        do {
            acc = acc + (uint32_t)local_c;
            if ((acc & 0x80000000u) == 0) {
                srcRowPtr += srcStride;
                acc -= (uint32_t)local_8;
            }

            uint32_t rowStartSrc = srcRowPtr;
            uint32_t srcColPtr = rowStartSrc;
            uint32_t dstColPtr = dstRowPtr;
            uint32_t colAcc = (uint32_t)local_20;
            int32_t cols = widthDiff;

            if (cols > 0) {
                do {
                    colAcc += (uint32_t)local_1c;
                    if ((colAcc & 0x80000000u) == 0) {
                        srcColPtr += 4u;
                        colAcc -= (uint32_t)local_18;
                    }

                    if (((Load32U(srcColPtr) ^ p5) & 0xffffffu) != 0) {
                        BlendPixelInline(dstColPtr, srcColPtr, p6);
                    }

                    srcColPtr += srcStepBytes;
                    dstColPtr += 3u;
                    cols--;
                } while (cols != 0);
            }

            dstRowPtr += dstStride;
            srcRowPtr = rowStartSrc + srcRowAdvance;
            rows--;
        } while (rows != 0);

        return 0;
    }

    int32_t blocks = widthDiff / 8;
    int32_t rem = (int32_t)((uint32_t)widthDiff & 7u);
    uint32_t dstRowAdvance = dstStride + 3u * ((uint32_t)rem - (uint32_t)widthDiff);
    uint32_t srcRowAdvance = srcStride
                           + 4u * ((uint32_t)local_50 - (uint32_t)local_48 + (uint32_t)rem);

    uint32_t srcRowPtr = srcBase;
    uint32_t dstRowPtr = dstBase;
    int32_t rows = heightDiff;

    if (rows <= 0) {
        return 0;
    }

    do {
        uint32_t dstBlockBase = dstRowPtr;
        uint32_t srcBlockPtr = srcRowPtr;

        if (blocks > 0) {
            int32_t blockCount = blocks;
            do {
                if (((Load32U(srcBlockPtr) ^ p5) & 0xffffffu) != 0) {
                    CALL_THIS(0x4ed790, dstBlockBase, srcBlockPtr, p6);
                }
                if (((Load32U(srcBlockPtr + 4u) ^ p5) & 0xffffffu) != 0) {
                    CALL_THIS(0x4ed790, dstBlockBase + 3u, srcBlockPtr + 4u, p6);
                }
                if (((Load32U(srcBlockPtr + 8u) ^ p5) & 0xffffffu) != 0) {
                    BlendPixelInline(dstBlockBase + 6u, srcBlockPtr + 8u, p6);
                }
                if (((Load32U(srcBlockPtr + 12u) ^ p5) & 0xffffffu) != 0) {
                    CALL_THIS(0x4ed790, dstBlockBase + 9u, srcBlockPtr + 12u, p6);
                }
                if (((Load32U(srcBlockPtr + 16u) ^ p5) & 0xffffffu) != 0) {
                    BlendPixelInline(dstBlockBase + 12u, srcBlockPtr + 16u, p6);
                }
                if (((Load32U(srcBlockPtr + 20u) ^ p5) & 0xffffffu) != 0) {
                    CALL_THIS(0x4ed790, dstBlockBase + 15u, srcBlockPtr + 20u, p6);
                }
                if (((Load32U(srcBlockPtr + 24u) ^ p5) & 0xffffffu) != 0) {
                    BlendPixelInline(dstBlockBase + 18u, srcBlockPtr + 24u, p6);
                }
                if (((Load32U(srcBlockPtr + 28u) ^ p5) & 0xffffffu) != 0) {
                    BlendPixelInline(dstBlockBase + 21u, srcBlockPtr + 28u, p6);
                }

                dstBlockBase += 24u;
                srcBlockPtr += 32u;
                blockCount--;
            } while (blockCount != 0);
        }

        if (rem > 0) {
            uint32_t dstTail = dstBlockBase;
            uint32_t srcTail = srcBlockPtr;
            int32_t n = rem;
            do {
                if (((Load32U(srcTail) ^ p5) & 0xffffffu) != 0) {
                    CALL_THIS(0x4ed790, dstTail, srcTail, p6);
                }
                srcTail += 4u;
                dstTail += 3u;
                n--;
            } while (n != 0);
        }

        dstRowPtr = dstBlockBase + dstRowAdvance;
        srcRowPtr = srcBlockPtr + srcRowAdvance;
        rows--;
    } while (rows != 0);

    return 0;
}
