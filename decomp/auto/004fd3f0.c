#include "../decomp.h"

typedef struct BlitSurface_4fd3f0 {
    uint32_t field_00; /* 0x00 */
    uint32_t pixels;   /* 0x04 */
    int32_t height;    /* 0x08 */
} BlitSurface_4fd3f0;

_Static_assert(offsetof(BlitSurface_4fd3f0, pixels) == 4 &&
               offsetof(BlitSurface_4fd3f0, height) == 8,
               "BlitSurface_4fd3f0");

static uint16_t BlitLoad16_4fd3f0(uint32_t addr) {
    return *(volatile uint16_t *)addr;
}

static void BlitStore16_4fd3f0(uint32_t addr, uint16_t value) {
    *(volatile uint16_t *)addr = value;
}

static uint16_t Blend565Inline_4fd3f0(uint16_t src, uint16_t dst) {
    uint32_t a = ((uint32_t)src ^ (uint32_t)dst);
    uint32_t b;

    a >>= 1;
    a &= 0x7befu;
    b = (uint32_t)src & (uint32_t)dst;
    a = (a + b) & 0xffff8410u;

    b = (a + 0x3df0u) & 0xffffu;
    if (b & 0x8000u) {
        b |= 0xffff0000u;
    }
    b = (b >> 5) & 0xffffu;
    b &= 0xfbffu;
    b = (b + 0x200u) ^ 0x3efu;

    return (uint16_t)(((uint32_t)src - b + (uint32_t)dst) | b);
}

/* software-blits a clipped 16bpp surface region with colorkey and optional 8-pixel fast path */
GAME_FN(0x4fd3f0, CDECLCALL, uint32_t, BlitSurfaceRegion_4fd3f0,
        (uint32_t p1, BlitSurface_4fd3f0 *src, uint32_t p3,
         BlitSurface_4fd3f0 *dst, uint32_t key,
         uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10))
{
    uint32_t blitw[21];
    uint32_t r;
    int32_t srcHeight;
    int32_t dstHeight;
    uint32_t widthBits;
    int32_t width;
    int32_t height;
    uint32_t srcAddr;
    uint32_t dstAddr;
    uint16_t key16;

    r = CALL_CDECL(0x547180, dst, src, p6, p7, blitw,
                   (void *)p8, (void *)p9, (void *)p10);
    if (r != 0) {
        return 1;
    }

    srcHeight = src->height;
    dstHeight = dst->height;

    widthBits = blitw[7] - blitw[5];
    width = (int32_t)widthBits;
    height = (int32_t)(blitw[8] - blitw[6]);

    srcAddr = blitw[2] * (uint32_t)srcHeight;
    srcAddr += blitw[1] * 2u;
    srcAddr += src->pixels;

    dstAddr = blitw[6] * (uint32_t)dstHeight;
    dstAddr += blitw[5] * 2u;
    dstAddr += dst->pixels;

    key16 = (uint16_t)key;

    if ((uint8_t)blitw[0] == 0) {
        int32_t local_20 = (int32_t)blitw[13];
        int32_t local_1c = (int32_t)blitw[14];
        int32_t local_18 = (int32_t)blitw[15];
        uint32_t srcPixelStep = blitw[16] * 2u;
        int32_t yacc = (int32_t)blitw[17];
        int32_t local_c = (int32_t)blitw[18];
        int32_t local_8 = (int32_t)blitw[19];
        uint32_t rowSrcAdvance = (uint32_t)srcHeight * blitw[20];
        int32_t rows;

        if (height <= 0) {
            return 0;
        }

        rows = height;
        do {
            uint32_t ybits = (uint32_t)yacc + (uint32_t)local_c;
            uint32_t rowBase;

            yacc = (int32_t)ybits;
            if (yacc >= 0) {
                srcAddr += (uint32_t)srcHeight;
                yacc = (int32_t)((uint32_t)yacc - (uint32_t)local_8);
            }

            rowBase = srcAddr;

            if (width > 0) {
                int32_t xacc = local_20;
                uint32_t srcWork = rowBase;
                uint32_t dstWork = dstAddr;
                int32_t count = width;

                do {
                    uint32_t xbits = (uint32_t)xacc + (uint32_t)local_1c;
                    uint16_t sp;

                    xacc = (int32_t)xbits;
                    if (xacc >= 0) {
                        srcWork += 2u;
                        xacc = (int32_t)((uint32_t)xacc - (uint32_t)local_18);
                    }

                    sp = BlitLoad16_4fd3f0(srcWork);
                    if (sp != key16) {
                        uint16_t dp = BlitLoad16_4fd3f0(dstWork);
                        BlitStore16_4fd3f0(dstWork, Blend565Inline_4fd3f0(sp, dp));
                    }

                    srcWork += srcPixelStep;
                    dstWork += 2u;
                    count--;
                } while (count != 0);
            }

            srcAddr = rowBase + rowSrcAdvance;
            dstAddr += (uint32_t)dstHeight;
            rows--;
        } while (rows != 0);

        return 0;
    }
    else {
        uint32_t rem = widthBits & 7u;
        uint32_t shifted8 = widthBits >> 3;
        int32_t count8;
        uint32_t srcRowAdd;
        uint32_t dstRowAdd;
        int32_t rows;

        if (widthBits & 0x80000000u) {
            shifted8 |= 0xe0000000u;
        }
        count8 = (int32_t)shifted8;

        srcRowAdd = (uint32_t)srcHeight +
                    ((blitw[1] - blitw[3] + rem) * 2u);
        dstRowAdd = (uint32_t)dstHeight +
                    ((rem - widthBits) * 2u);

        if (height <= 0) {
            return 0;
        }

        rows = height;
        do {
            if (count8 > 0) {
                uint32_t s = srcAddr;
                uint32_t d = dstAddr;
                int32_t n8 = count8;

                do {
                    uint32_t j;

                    for (j = 0; j < 8u; j++) {
                        uint32_t off = j * 2u;
                        uint16_t sp = BlitLoad16_4fd3f0(s + off);

                        if (sp != key16) {
                            if (j == 6u) {
                                CALL_THIS(0x4ee620,
                                          (uint16_t *)(d + off),
                                          (uint16_t *)(s + off));
                            }
                            else {
                                uint16_t dp = BlitLoad16_4fd3f0(d + off);
                                BlitStore16_4fd3f0(
                                    d + off,
                                    Blend565Inline_4fd3f0(sp, dp));
                            }
                        }
                    }

                    s += 0x10u;
                    d += 0x10u;
                    n8--;
                } while (n8 != 0);

                srcAddr = s;
                dstAddr = d;
            }

            if (rem != 0u) {
                uint32_t srcWork = srcAddr;
                uint32_t delta = dstAddr - srcAddr;
                uint32_t nrem = rem;

                do {
                    if (BlitLoad16_4fd3f0(srcWork) != key16) {
                        CALL_THIS(0x4ee620,
                                  (uint16_t *)(srcWork + delta),
                                  (uint16_t *)srcWork);
                    }
                    srcWork += 2u;
                    nrem--;
                } while (nrem != 0u);
            }

            srcAddr += srcRowAdd;
            dstAddr += dstRowAdd;
            rows--;
        } while (rows != 0);

        return 0;
    }
}
