#include "../types/canvas.h"

/* blits a W x H pixel region: a fast row-copy path for mode 1, else a fixed-point scaled/sampled path */
GAME_FN(0x4988b0, THISCALL, uint32_t, Canvas_Draw,
        (Canvas *self, CanvasRef *srcRef, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6))
{
    Canvas *src = srcRef->canvas;
    if (CALL(Canvas_ClipBlit, self, srcRef, p2, p3, p4, p5, p6) != 0)
        return 0;

    uint32_t srcPitch = src->pitch;
    uint32_t dstLeft = self->dst_left;
    uint32_t dstTop = self->dst_top;
    uint32_t width = self->dst_right - dstLeft;
    uint32_t height = self->dst_bottom - dstTop;
    uint32_t srcLeft = self->src_left;
    uint32_t srcTop = self->src_top;
    uint32_t srcRight = self->src_right;
    uint32_t dstPitch = self->pitch;

    uint32_t srcRowSkip = srcPitch - (srcRight << 2) + (srcLeft << 2);
    uint32_t dstRowSkip = dstPitch - (width << 2);
    uint32_t srcPos = srcTop * srcPitch + (uint32_t)src->pixels + (srcLeft << 2);
    uint32_t dstPos = dstPitch * dstTop + (dstLeft << 2) + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t s = srcPos;
        uint32_t d = dstPos;
        uint32_t rows = height;
        do {
            for (uint32_t i = 0; i < width; i++) {
                *(uint32_t *)d = *(uint32_t *)s;
                s += 4;
                d += 4;
            }
            d += dstRowSkip;
            s += srcRowSkip;
            rows--;
        } while (rows != 0);
        return 0;
    }

    uint32_t yRowStep = self->y_step * srcPitch;
    uint32_t xAccum = self->x_error;
    uint32_t xAdd = self->x_add;
    uint32_t yAdd = self->y_add;
    uint32_t xStepBytes = self->x_step << 2;
    uint32_t yAccum = self->y_error;
    uint32_t xWrap = self->x_wrap;
    uint32_t yWrap = self->y_wrap;

    /* the accumulators step the source fractionally; when one overflows, the source
     * moves one whole pixel (or row) extra and the wrap value is taken off again */
    uint32_t s = srcPos;
    uint32_t d = dstPos;
    uint32_t rows = height;
    do {
        uint32_t rowStart = s;
        uint32_t accIn = xAccum;
        uint32_t cols = width;
        do {
            *(uint32_t *)d = *(uint32_t *)s;
            s += xStepBytes;
            d += 4;
            uint32_t sum = accIn + xAdd;
            uint32_t carry = sum < accIn;
            accIn = sum;
            if (carry) {
                s += 4;
                accIn -= xWrap;
            }
            cols--;
        } while (cols != 0);
        s = rowStart;
        d += dstRowSkip;
        s += yRowStep;
        uint32_t sum = yAccum + yAdd;
        uint32_t carry = sum < yAccum;
        yAccum = sum;
        if (carry) {
            s += srcPitch;
            yAccum -= yWrap;
        }
        rows--;
    } while (rows != 0);
    return 0;
}
