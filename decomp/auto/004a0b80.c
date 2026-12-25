#include "../decomp.h"

/* Blits a source image into the render context's destination buffer; when ctx->mode == 1 it is a
   straight keyed copy, otherwise a fixed-point scaled copy driven by x/y accumulators. */
typedef struct SrcImage SrcImage;
typedef struct RenderObj RenderObj;
typedef struct RenderCtx RenderCtx;

struct SrcImage {
    uint8_t pad00[8];
    uint32_t pixels;     /* 0x08 pixel data base address */
    uint8_t pad0c[0x1c];
    int32_t stride;      /* 0x28 source row stride */
    uint8_t pad2c[0x24];
    uint32_t keyColor;   /* 0x50 transparent/key color */
};
_Static_assert(offsetof(SrcImage, pixels) == 8 && offsetof(SrcImage, stride) == 0x28 &&
               offsetof(SrcImage, keyColor) == 0x50, "SrcImage");

struct RenderObj {
    uint8_t pad00[8];
    SrcImage *img;       /* 0x08 */
};
_Static_assert(offsetof(RenderObj, img) == 8, "RenderObj");

struct RenderCtx {
    uint8_t pad00[8];
    uint32_t base;       /* 0x08 destination buffer base address */
    uint8_t pad0c[0x1c];
    int32_t pitch;       /* 0x28 destination row stride */
    uint8_t pad2c[0x3c];
    int32_t srcCol;      /* 0x68 */
    int32_t srcRow;      /* 0x6c */
    int32_t srcOffX;     /* 0x70 */
    uint8_t pad74[4];
    int32_t left;        /* 0x78 */
    int32_t top;         /* 0x7c */
    int32_t right;       /* 0x80 */
    int32_t bottom;      /* 0x84 */
    uint8_t pad88;
    uint8_t mode;        /* 0x89 */
    uint8_t pad8a[2];
    uint32_t accX0;      /* 0x8c */
    uint32_t accXStep;   /* 0x90 */
    uint32_t accXWrap;   /* 0x94 */
    int32_t srcStepX;    /* 0x98 */
    uint32_t accY0;      /* 0x9c */
    uint32_t accYStep;   /* 0xa0 */
    uint32_t accYWrap;   /* 0xa4 */
    int32_t srcStepY;    /* 0xa8 */
};
_Static_assert(offsetof(RenderCtx, base) == 0x08 && offsetof(RenderCtx, pitch) == 0x28 &&
               offsetof(RenderCtx, srcCol) == 0x68 && offsetof(RenderCtx, srcRow) == 0x6c &&
               offsetof(RenderCtx, srcOffX) == 0x70 && offsetof(RenderCtx, left) == 0x78 &&
               offsetof(RenderCtx, top) == 0x7c && offsetof(RenderCtx, right) == 0x80 &&
               offsetof(RenderCtx, bottom) == 0x84 && offsetof(RenderCtx, mode) == 0x89 &&
               offsetof(RenderCtx, accX0) == 0x8c && offsetof(RenderCtx, accXStep) == 0x90 &&
               offsetof(RenderCtx, accXWrap) == 0x94 && offsetof(RenderCtx, srcStepX) == 0x98 &&
               offsetof(RenderCtx, accY0) == 0x9c && offsetof(RenderCtx, accYStep) == 0xa0 &&
               offsetof(RenderCtx, accYWrap) == 0xa4 && offsetof(RenderCtx, srcStepY) == 0xa8, "RenderCtx");

GAME_FN(0x4a0b80, THISCALL, uint32_t, Canvas_DrawRgbKeyed,
        (RenderCtx *self, RenderObj *obj, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6))
{
    SrcImage *img;
    uint32_t cols, rows;
    int32_t stride;
    uint32_t srcRowStepA, dstRowStep;
    uint32_t srcBase, dstBase;

    img = obj->img;
    if (CALL(Canvas_ClipBlit, self, obj, a2, a3, a4, a5, a6) != 0)
        return 0;

    cols = (uint32_t)self->right - (uint32_t)self->left;
    rows = (uint32_t)self->bottom - (uint32_t)self->top;
    stride = img->stride;

    srcRowStepA = (uint32_t)stride + (uint32_t)self->srcCol * 4u - (uint32_t)self->srcOffX * 4u;
    dstRowStep = (uint32_t)self->pitch - cols * 4u;
    srcBase = img->pixels + (uint32_t)self->srcRow * (uint32_t)stride + (uint32_t)self->srcCol * 4u;
    dstBase = self->base + (uint32_t)self->pitch * (uint32_t)self->top + (uint32_t)self->left * 4u;

    if (self->mode == 1) {
        uint32_t key = img->keyColor;
        uint32_t src = srcBase;
        uint32_t dst = dstBase;
        uint32_t h = rows;
        do {
            uint32_t w = cols;
            do {
                uint32_t v = *(uint32_t *)src;
                src += 4;
                v &= 0xffffffu;
                if (v != key)
                    *(uint32_t *)dst = v;
                dst += 4;
                w--;
            } while (w != 0);
            dst += dstRowStep;
            src += srcRowStepA;
            h--;
        } while (h != 0);
        return 0;
    }

    {
        uint32_t key = img->keyColor;
        uint32_t accXBase = self->accX0;
        uint32_t incX = self->accXStep;
        uint32_t wrapX = self->accXWrap;
        uint32_t incY = self->accYStep;
        uint32_t wrapY = self->accYWrap;
        uint32_t xStepBytes = (uint32_t)self->srcStepX * 4u;
        uint32_t yRowAdd = (uint32_t)self->srcStepY * (uint32_t)stride;
        uint32_t yacc = self->accY0;
        uint32_t src = srcBase;
        uint32_t dst = dstBase;
        uint32_t h = rows;
        do {
            uint32_t rowStart = src;
            uint32_t xacc = accXBase;
            uint32_t w = cols;
            do {
                uint32_t v = *(uint32_t *)src;
                src += xStepBytes;
                v &= 0xffffffu;
                if (v != key)
                    *(uint32_t *)dst = v;
                dst += 4;
                {
                    uint32_t t = xacc + incX;
                    uint32_t carry = (t < xacc);
                    xacc = t;
                    if (carry) {
                        src += 4;
                        xacc -= wrapX;
                    }
                }
                w--;
            } while (w != 0);
            dst += dstRowStep;
            src = rowStart + yRowAdd;
            {
                uint32_t ty = yacc + incY;
                uint32_t carryY = (ty < yacc);
                yacc = ty;
                if (carryY) {
                    src += (uint32_t)stride;
                    yacc -= wrapY;
                }
            }
            h--;
        } while (h != 0);
    }
    return 0;
}
