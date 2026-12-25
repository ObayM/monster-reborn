#include "../decomp.h"

/* copies an RGB rectangle from a source surface into a destination surface, keeping the destination alpha byte */
typedef struct SrcSurface SrcSurface;
struct SrcSurface {
    uint8_t pad00[8];     /* 0x00 */
    uint32_t pixels;      /* 0x08 */
    uint8_t pad0c[0x1c];  /* 0x0c */
    int32_t stride;       /* 0x28 */
};

typedef struct SrcHolder {
    uint8_t pad00[8];     /* 0x00 */
    SrcSurface *surface;  /* 0x08 */
} SrcHolder;

typedef struct DstSurface {
    uint8_t pad00[8];     /* 0x00 */
    uint32_t base;        /* 0x08 */
    uint8_t pad0c[0x1c];  /* 0x0c */
    int32_t stride;       /* 0x28 */
    uint8_t pad2c[0x3c];  /* 0x2c */
    int32_t srcCol;       /* 0x68 */
    int32_t srcRow;       /* 0x6c */
    int32_t sub70;        /* 0x70 */
    uint8_t pad74[4];     /* 0x74 */
    int32_t x0;           /* 0x78 */
    int32_t y0;           /* 0x7c */
    int32_t x1;           /* 0x80 */
    int32_t y1;           /* 0x84 */
    uint8_t pad88[1];     /* 0x88 */
    uint8_t mode;         /* 0x89 */
    uint8_t pad8a[2];     /* 0x8a */
    int32_t a8c;          /* 0x8c */
    int32_t a90;          /* 0x90 */
    int32_t a94;          /* 0x94 */
    int32_t a98;          /* 0x98 */
    int32_t a9c;          /* 0x9c */
    int32_t aa0;          /* 0xa0 */
    int32_t aa4;          /* 0xa4 */
    int32_t aa8;          /* 0xa8 */
} DstSurface;

_Static_assert(offsetof(SrcSurface, pixels) == 0x08 && offsetof(SrcSurface, stride) == 0x28, "SrcSurface");
_Static_assert(offsetof(SrcHolder, surface) == 0x08, "SrcHolder");
_Static_assert(offsetof(DstSurface, base) == 0x08 && offsetof(DstSurface, stride) == 0x28, "DstSurface");
_Static_assert(offsetof(DstSurface, srcCol) == 0x68 && offsetof(DstSurface, srcRow) == 0x6c &&
               offsetof(DstSurface, sub70) == 0x70, "DstSurface.2");
_Static_assert(offsetof(DstSurface, x0) == 0x78 && offsetof(DstSurface, y0) == 0x7c &&
               offsetof(DstSurface, x1) == 0x80 && offsetof(DstSurface, y1) == 0x84, "DstSurface.3");
_Static_assert(offsetof(DstSurface, mode) == 0x89, "DstSurface.mode");
_Static_assert(offsetof(DstSurface, a8c) == 0x8c && offsetof(DstSurface, a90) == 0x90 &&
               offsetof(DstSurface, a94) == 0x94 && offsetof(DstSurface, a98) == 0x98 &&
               offsetof(DstSurface, a9c) == 0x9c && offsetof(DstSurface, aa0) == 0xa0 &&
               offsetof(DstSurface, aa4) == 0xa4 && offsetof(DstSurface, aa8) == 0xa8, "DstSurface.4");

GAME_FN(0x4a3ae0, THISCALL, uint32_t, Canvas_DrawKeepAlpha,
        (DstSurface *self, SrcHolder *arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5))
{
    SrcSurface *surf = arg0->surface;
    if (CALL(Canvas_ClipBlit, self, arg0, arg1, arg2, arg3, arg4, arg5) != 0)
        return 0;

    uint32_t srcStride = (uint32_t)surf->stride;
    uint32_t width  = (uint32_t)self->x1 - (uint32_t)self->x0;
    uint32_t height = (uint32_t)self->y1 - (uint32_t)self->y0;
    uint32_t srcCol4 = (uint32_t)self->srcCol * 4u;
    uint32_t sub704  = (uint32_t)self->sub70 * 4u;

    uint32_t srcRowAdv = srcStride - sub704 + srcCol4;
    uint32_t dstRowAdv = (uint32_t)self->stride - width * 4u;
    uint32_t sAddr = surf->pixels + (uint32_t)self->srcRow * srcStride + srcCol4;
    uint32_t dAddr = (uint32_t)self->base
                   + (uint32_t)self->stride * (uint32_t)self->y0
                   + (uint32_t)self->x0 * 4u;

    if (self->mode == 1) {
        uint32_t rows = height;
        uint32_t s = sAddr;
        uint32_t d = dAddr;
        do {
            uint32_t cols = width;
            do {
                uint32_t sv = *(uint32_t *)(uintptr_t)s;
                s += 4;
                uint32_t dv = *(uint32_t *)(uintptr_t)d;
                *(uint32_t *)(uintptr_t)d = (sv & 0x00ffffffu) | (dv & 0xff000000u);
                d += 4;
            } while (--cols != 0);
            d += dstRowAdv;
            s += srcRowAdv;
        } while (--rows != 0);
        return 0;
    }

    uint32_t rowSrcAdd    = (uint32_t)self->aa8 * srcStride;
    uint32_t colSrcStep   = (uint32_t)self->a98 * 4u;
    uint32_t innerAccInit = (uint32_t)self->a8c;
    uint32_t innerStep    = (uint32_t)self->a90;
    uint32_t innerMod     = (uint32_t)self->a94;
    uint32_t outerAcc     = (uint32_t)self->a9c;
    uint32_t outerStep    = (uint32_t)self->aa0;
    uint32_t outerMod     = (uint32_t)self->aa4;

    uint32_t s = sAddr;
    uint32_t d = dAddr;
    uint32_t rows = height;
    do {
        uint32_t rowBase = s;
        uint32_t acc1 = innerAccInit;
        uint32_t cols = width;
        do {
            uint32_t sv = *(uint32_t *)(uintptr_t)s;
            s += colSrcStep;
            uint32_t dv = *(uint32_t *)(uintptr_t)d;
            *(uint32_t *)(uintptr_t)d = (sv & 0x00ffffffu) | (dv & 0xff000000u);
            d += 4;
            uint32_t sum = acc1 + innerStep;
            if (sum < acc1) {
                s += 4;
                sum -= innerMod;
            }
            acc1 = sum;
        } while (--cols != 0);
        s = rowBase;
        d += dstRowAdv;
        s += rowSrcAdd;
        uint32_t sum2 = outerAcc + outerStep;
        if (sum2 < outerAcc) {
            s += srcStride;
            sum2 -= outerMod;
        }
        outerAcc = sum2;
    } while (--rows != 0);
    return 0;
}
