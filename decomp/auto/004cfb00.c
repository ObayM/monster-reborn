#include "../decomp.h"

/* dst = src blended using the game's palette/alpha lookup tables */
typedef struct Surface {
    uint8_t pad0[4];
    uint8_t *base;      /* 0x04 */
    int32_t stride;     /* 0x08 */
} Surface;
_Static_assert(offsetof(Surface, base) == 4 && offsetof(Surface, stride) == 8, "Surface");

typedef struct BlitInfo {
    uint8_t flag;       /* 0x00 */
    uint8_t pad01[3];
    int32_t src_x;      /* 0x04 */
    int32_t src_y;      /* 0x08 */
    int32_t field_0c;   /* 0x0c */
    int32_t pad10;      /* 0x10 */
    int32_t dst_x1;     /* 0x14 */
    int32_t dst_y1;     /* 0x18 */
    int32_t dst_x2;     /* 0x1c */
    int32_t dst_y2;     /* 0x20 */
    uint8_t pad24[0x10];
    int32_t h_acc0;     /* 0x34 */
    int32_t h_add;      /* 0x38 */
    int32_t h_sub;      /* 0x3c */
    int32_t h_ptradd;   /* 0x40 */
    int32_t v_acc0;     /* 0x44 */
    int32_t v_add;      /* 0x48 */
    int32_t v_sub;      /* 0x4c */
    int32_t v_ptradd;   /* 0x50 */
} BlitInfo;
_Static_assert(
    offsetof(BlitInfo, flag) == 0x00 &&
    offsetof(BlitInfo, src_x) == 0x04 &&
    offsetof(BlitInfo, src_y) == 0x08 &&
    offsetof(BlitInfo, field_0c) == 0x0c &&
    offsetof(BlitInfo, dst_x1) == 0x14 &&
    offsetof(BlitInfo, dst_y1) == 0x18 &&
    offsetof(BlitInfo, dst_x2) == 0x1c &&
    offsetof(BlitInfo, dst_y2) == 0x20 &&
    offsetof(BlitInfo, h_acc0) == 0x34 &&
    offsetof(BlitInfo, h_add) == 0x38 &&
    offsetof(BlitInfo, h_sub) == 0x3c &&
    offsetof(BlitInfo, h_ptradd) == 0x40 &&
    offsetof(BlitInfo, v_acc0) == 0x44 &&
    offsetof(BlitInfo, v_add) == 0x48 &&
    offsetof(BlitInfo, v_sub) == 0x4c &&
    offsetof(BlitInfo, v_ptradd) == 0x50,
    "BlitInfo");

static uint8_t ReadBlendTable(uint32_t idx, uint32_t diff)
{
    return *(const uint8_t *)(0x60ef03u + idx + diff);
}

static void BlendPixelZero_4cfb00(uint8_t *dst, const uint8_t *src, uint32_t palette)
{
    uint32_t s3 = src[3];
    uint32_t t1 = *(const uint8_t *)(0xa2ee04u + palette + (s3 << 8));
    uint32_t idx = t1 << 9;

    uint32_t d2 = dst[2];
    uint32_t s2 = src[2];
    uint8_t t2 = ReadBlendTable(idx, s2 - d2);
    uint8_t n2 = (uint8_t)((uint32_t)t2 + d2);

    uint32_t d1 = dst[1];
    dst[2] = n2;

    uint32_t s1 = src[1];
    uint8_t t1b = ReadBlendTable(idx, s1 - d1);
    uint8_t n1 = (uint8_t)((uint32_t)t1b + d1);

    uint32_t d0 = dst[0];
    dst[1] = n1;

    uint32_t s0 = src[0];
    uint8_t t0 = ReadBlendTable(idx, s0 - d0);
    uint8_t n0 = (uint8_t)((uint32_t)t0 + d0);

    dst[3] = 0;
    dst[0] = n0;
}

static void BlendPixelOther_4cfb00(uint8_t *dst, const uint8_t *src, uint32_t palette)
{
    uint32_t s3 = src[3];
    uint32_t s2 = src[2];
    uint32_t t1 = *(const uint8_t *)(0xa2ee04u + palette + (s3 << 8));
    uint32_t idx = t1 << 9;

    uint32_t d2 = dst[2];
    uint8_t t2 = ReadBlendTable(idx, s2 - d2);
    uint32_t d2b = dst[2];
    uint8_t n2 = (uint8_t)((uint32_t)t2 + d2b);
    dst[2] = n2;

    uint32_t d1 = dst[1];
    uint32_t s1 = src[1];
    uint8_t t1b = ReadBlendTable(idx, s1 - d1);
    uint32_t d1b = dst[1];
    uint8_t n1 = (uint8_t)((uint32_t)t1b + d1b);
    dst[1] = n1;

    uint32_t d0 = dst[0];
    uint32_t s0 = src[0];
    uint8_t t0 = ReadBlendTable(idx, s0 - d0);
    uint32_t d0b = dst[0];
    uint8_t n0 = (uint8_t)((uint32_t)t0 + d0b);

    dst[3] = 0;
    dst[0] = n0;
}

GAME_FN(0x4cfb00, CDECLCALL, uint32_t, Blit_BlendSurface_4cfb00, (
    uint32_t unused0, Surface *srcSurf, uint32_t unused2, Surface *dstSurf, uint32_t palette,
    int32_t x, int32_t y, const void *srcRect, const void *size, const void *clipRect))
{
    BlitInfo info;

    if (CALL_CDECL(0x547180, (uint32_t)dstSurf, (uint32_t)srcSurf, (uint32_t)x, (uint32_t)y,
                   (uint32_t)&info, (uint32_t)srcRect, (uint32_t)size, (uint32_t)clipRect) != 0) {
        return 1;
    }

    int32_t srcStride = srcSurf->stride;
    int32_t dstStride = dstSurf->stride;

    uint32_t srcOff = (uint32_t)info.src_y * (uint32_t)srcStride
                    + ((uint32_t)info.src_x << 2);
    uint8_t *srcPtr = (uint8_t *)((uint32_t)srcSurf->base + srcOff);

    uint32_t dstOff = (uint32_t)info.dst_y1 * (uint32_t)dstStride
                    + ((uint32_t)info.dst_x1 << 2);
    uint8_t *dstPtr = (uint8_t *)((uint32_t)dstSurf->base + dstOff);

    int32_t width = (int32_t)((uint32_t)info.dst_x2 - (uint32_t)info.dst_x1);
    int32_t height = (int32_t)((uint32_t)info.dst_y2 - (uint32_t)info.dst_y1);

    if (info.flag == 0) {
        if (height > 0) {
            uint8_t *curSrc = srcPtr;
            uint8_t *curDst = dstPtr;
            uint32_t vAcc = (uint32_t)info.v_acc0;
            uint32_t hPtrStep = (uint32_t)info.h_ptradd << 2;
            uint32_t srcRowStep = (uint32_t)srcStride * (uint32_t)info.v_ptradd;
            int32_t rows = height;

            while (rows > 0) {
                vAcc += (uint32_t)info.v_add;
                if ((vAcc & 0x80000000u) == 0) {
                    curSrc = (uint8_t *)((uint32_t)curSrc + (uint32_t)srcStride);
                    vAcc -= (uint32_t)info.v_sub;
                }

                uint8_t *savedSrc = curSrc;
                if (width > 0) {
                    uint32_t hAcc = (uint32_t)info.h_acc0;
                    uint8_t *srcPix = savedSrc;
                    uint8_t *dstPix = curDst;
                    int32_t cols = width;

                    while (cols > 0) {
                        hAcc += (uint32_t)info.h_add;
                        if ((hAcc & 0x80000000u) == 0) {
                            srcPix = (uint8_t *)((uint32_t)srcPix + 4);
                            hAcc -= (uint32_t)info.h_sub;
                        }

                        BlendPixelZero_4cfb00(dstPix, srcPix, palette);

                        srcPix = (uint8_t *)((uint32_t)srcPix + hPtrStep);
                        dstPix = (uint8_t *)((uint32_t)dstPix + 4);
                        cols--;
                    }
                }

                curSrc = (uint8_t *)((uint32_t)savedSrc + srcRowStep);
                curDst = (uint8_t *)((uint32_t)curDst + (uint32_t)dstStride);
                rows--;
            }
        }
    } else {
        int32_t blockCount = (int32_t)(((uint32_t)width >> 3)
                            | ((width < 0) ? 0xe0000000u : 0u));
        uint32_t remCount = (uint32_t)width & 7u;

        uint32_t srcRowAdj = (uint32_t)srcStride
                           + (((uint32_t)info.src_x - (uint32_t)info.field_0c + remCount) << 2);
        uint32_t dstRowAdj = (uint32_t)dstStride
                           + ((remCount - (uint32_t)width) << 2);

        if (height > 0) {
            uint8_t *curSrc = srcPtr;
            uint8_t *curDst = dstPtr;
            int32_t rows = height;

            while (rows > 0) {
                uint8_t *srcBlock = curSrc;
                uint8_t *dstBlock = curDst;

                if (blockCount > 0) {
                    int32_t blocks = blockCount;
                    while (blocks > 0) {
                        CALL_THIS(0x4ed810, (uint32_t)dstBlock, (uint32_t)srcBlock, palette);
                        CALL_THIS(0x4ed810, (uint32_t)(dstBlock + 4),
                                  (uint32_t)(srcBlock + 4), palette);

                        BlendPixelOther_4cfb00(dstBlock + 8,  srcBlock + 8,  palette);
                        BlendPixelOther_4cfb00(dstBlock + 12, srcBlock + 12, palette);
                        BlendPixelOther_4cfb00(dstBlock + 16, srcBlock + 16, palette);
                        BlendPixelOther_4cfb00(dstBlock + 20, srcBlock + 20, palette);
                        BlendPixelOther_4cfb00(dstBlock + 24, srcBlock + 24, palette);
                        BlendPixelOther_4cfb00(dstBlock + 28, srcBlock + 28, palette);

                        srcBlock = (uint8_t *)((uint32_t)srcBlock + 0x20);
                        dstBlock = (uint8_t *)((uint32_t)dstBlock + 0x20);
                        blocks--;
                    }
                }

                if (remCount != 0) {
                    uint8_t *srcRem = srcBlock;
                    uint8_t *dstRem = dstBlock;
                    uint32_t n = remCount;
                    while (n > 0) {
                        BlendPixelOther_4cfb00(dstRem, srcRem, palette);
                        srcRem = (uint8_t *)((uint32_t)srcRem + 4);
                        dstRem = (uint8_t *)((uint32_t)dstRem + 4);
                        n--;
                    }
                }

                curSrc = (uint8_t *)((uint32_t)srcBlock + srcRowAdj);
                curDst = (uint8_t *)((uint32_t)dstBlock + dstRowAdj);
                rows--;
            }
        }
    }

    return 0;
}
