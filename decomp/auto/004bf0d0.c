#include "../decomp.h"

typedef struct BlitSetup {
    uint8_t flag;       /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    int32_t f04;        /* 0x04 */
    int32_t f08;        /* 0x08 */
    int32_t f0c;        /* 0x0c */
    int32_t f10;        /* 0x10 */
    int32_t f14;        /* 0x14 */
    int32_t f18;        /* 0x18 */
    int32_t f1c;        /* 0x1c */
    int32_t f20;        /* 0x20 */
    int32_t f24;        /* 0x24 */
    int32_t f28;        /* 0x28 */
    int32_t f2c;        /* 0x2c */
    int32_t f30;        /* 0x30 */
    int32_t f34;        /* 0x34 */
    int32_t f38;        /* 0x38 */
    int32_t f3c;        /* 0x3c */
    int32_t f40;        /* 0x40 */
    int32_t f44;        /* 0x44 */
    int32_t f48;        /* 0x48 */
    int32_t f4c;        /* 0x4c */
    int32_t f50;        /* 0x50 */
} BlitSetup;

_Static_assert(offsetof(BlitSetup, flag) == 0x00, "BlitSetup.flag");
_Static_assert(offsetof(BlitSetup, f04) == 0x04, "BlitSetup.f04");
_Static_assert(offsetof(BlitSetup, f0c) == 0x0c, "BlitSetup.f0c");
_Static_assert(offsetof(BlitSetup, f14) == 0x14, "BlitSetup.f14");
_Static_assert(offsetof(BlitSetup, f18) == 0x18, "BlitSetup.f18");
_Static_assert(offsetof(BlitSetup, f1c) == 0x1c, "BlitSetup.f1c");
_Static_assert(offsetof(BlitSetup, f20) == 0x20, "BlitSetup.f20");
_Static_assert(offsetof(BlitSetup, f34) == 0x34, "BlitSetup.f34");
_Static_assert(offsetof(BlitSetup, f38) == 0x38, "BlitSetup.f38");
_Static_assert(offsetof(BlitSetup, f3c) == 0x3c, "BlitSetup.f3c");
_Static_assert(offsetof(BlitSetup, f40) == 0x40, "BlitSetup.f40");
_Static_assert(offsetof(BlitSetup, f44) == 0x44, "BlitSetup.f44");
_Static_assert(offsetof(BlitSetup, f48) == 0x48, "BlitSetup.f48");
_Static_assert(offsetof(BlitSetup, f4c) == 0x4c, "BlitSetup.f4c");
_Static_assert(offsetof(BlitSetup, f50) == 0x50, "BlitSetup.f50");
_Static_assert(sizeof(BlitSetup) == 0x54, "BlitSetup.size");

static uint8_t *PtrFromAddr(uint32_t addr) {
    return (uint8_t *)(uintptr_t)addr;
}

static int32_t Sar3(int32_t x) {
    uint32_t r = (uint32_t)x >> 3;
    if (x < 0) r |= 0xE0000000u;
    return (int32_t)r;
}

static void CopyPixel3(uint32_t dst, uint32_t src) {
    volatile uint16_t *d16 = (volatile uint16_t *)(uintptr_t)dst;
    volatile uint16_t *s16 = (volatile uint16_t *)(uintptr_t)src;
    *d16 = *s16;
    *(volatile uint8_t *)(uintptr_t)(dst + 2u) =
        *(volatile uint8_t *)(uintptr_t)(src + 2u);
}

/* clipped/scaled blit of a 3-byte-in-4-byte-pixel surface region */
GAME_FN(0x4bf0d0, CDECLCALL, int32_t, Blit_Surface_4bf0d0,
        (uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9))
{
    BlitSetup setup;
    uint32_t r;

    r = CALL_CDECL(0x547180, p3, p1, p5, p6,
                   (uint32_t)(uintptr_t)&setup, p7, p8, p9);
    if (r != 0) {
        return 1;
    }

    {
        int32_t srcPitch = (int32_t)FIELD(uint32_t, PtrFromAddr(p1), 8);
        int32_t dstPitch = (int32_t)FIELD(uint32_t, PtrFromAddr(p3), 8);
        uint32_t srcBits = FIELD(uint32_t, PtrFromAddr(p1), 4);
        uint32_t dstBits = FIELD(uint32_t, PtrFromAddr(p3), 4);
        int32_t width = (int32_t)((uint32_t)setup.f1c - (uint32_t)setup.f14);
        int32_t height = (int32_t)((uint32_t)setup.f20 - (uint32_t)setup.f18);
        uint32_t srcAddr;
        uint32_t dstAddr;

        srcAddr = srcBits
                + (uint32_t)setup.f08 * (uint32_t)srcPitch
                + (uint32_t)setup.f04 * 4u;
        dstAddr = dstBits
                + (uint32_t)setup.f18 * (uint32_t)dstPitch
                + (uint32_t)setup.f14 * 4u;

        if (setup.flag != 0) {
            int32_t blocks = Sar3(width);
            int32_t rem = (int32_t)((uint32_t)width & 7u);
            int32_t srcRowDelta;
            int32_t dstRowDelta;
            int32_t rows;

            srcRowDelta = (int32_t)((uint32_t)srcPitch
                         + ((uint32_t)setup.f04 - (uint32_t)setup.f0c
                            + (uint32_t)rem) * 4u);
            dstRowDelta = (int32_t)((uint32_t)dstPitch
                         + ((uint32_t)rem - (uint32_t)width) * 4u);

            if (height <= 0) {
                return 0;
            }

            rows = height;
            do {
                int32_t nblocks = blocks;
                if (nblocks > 0) {
                    do {
                        int32_t i;
                        for (i = 0; i < 8; i++) {
                            CopyPixel3(dstAddr + (uint32_t)i * 4u,
                                       srcAddr + (uint32_t)i * 4u);
                        }
                        srcAddr += 0x20u;
                        dstAddr += 0x20u;
                        nblocks--;
                    } while (nblocks != 0);
                }

                if (rem > 0) {
                    uint32_t s = srcAddr;
                    uint32_t d = dstAddr;
                    int32_t n = rem;
                    do {
                        CopyPixel3(d, s);
                        s += 4u;
                        d += 4u;
                        n--;
                    } while (n != 0);
                }

                dstAddr += (uint32_t)dstRowDelta;
                srcAddr += (uint32_t)srcRowDelta;
                rows--;
            } while (rows != 0);
        } else {
            uint32_t srcStep4 = (uint32_t)setup.f40 * 4u;
            uint32_t srcRowStride = (uint32_t)srcPitch * (uint32_t)setup.f50;
            int32_t outerAcc = setup.f44;
            int32_t rows;

            if (height <= 0) {
                return 0;
            }

            rows = height;
            do {
                int32_t acc;
                uint32_t rowSrc;

                acc = (int32_t)((uint32_t)outerAcc + (uint32_t)setup.f48);
                outerAcc = acc;
                if (acc >= 0) {
                    srcAddr += (uint32_t)srcPitch;
                    acc = (int32_t)((uint32_t)acc - (uint32_t)setup.f4c);
                    outerAcc = acc;
                }

                rowSrc = srcAddr;

                if (width > 0) {
                    uint32_t d = dstAddr;
                    uint32_t s = srcAddr;
                    int32_t n = width;
                    int32_t innerAcc = setup.f34;

                    do {
                        innerAcc = (int32_t)((uint32_t)innerAcc
                                   + (uint32_t)setup.f38);
                        if (innerAcc >= 0) {
                            s += 4u;
                            innerAcc = (int32_t)((uint32_t)innerAcc
                                      - (uint32_t)setup.f3c);
                        }
                        CopyPixel3(d, s);
                        s += srcStep4;
                        d += 4u;
                        n--;
                    } while (n != 0);
                }

                dstAddr += (uint32_t)dstPitch;
                srcAddr = rowSrc + srcRowStride;
                rows--;
            } while (rows != 0);
        }
    }

    return 0;
}
