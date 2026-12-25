#include "../types/canvas.h"

/* add-blend of one source pixel into one destination pixel, carrying overflows into neighbouring channels */
static uint32_t blend_pixels(uint32_t s, uint32_t d)
{
    uint32_t t = (((s & d) << 1) + ((s ^ d) & 0xfefefeU)) & 0x1010100U;
    t >>= 8;
    t = (t + 0x7f7f7fU) ^ 0x7f7f7fU;
    return ((s + d) - t) | t;
}

/* scaled add-blit of the clipped source region onto the destination surface */
GAME_FN(0x499750, THISCALL, uint32_t, Canvas_DrawAdd, (Canvas *self, CanvasRef *source, uint32_t dst_x, uint32_t dst_y, uint32_t src_rect, uint32_t dst_size, uint32_t clip_rect))
{
    Canvas *srcSurf = source->canvas;
    uint32_t r = CALL(Canvas_ClipBlit, self, source, dst_x, dst_y, src_rect, dst_size, clip_rect);
    if (r != 0)
        return 0;

    uint32_t srcPitch = srcSurf->pitch;
    uint32_t srcData = (uint32_t)srcSurf->pixels;

    uint32_t dstLeft = self->dst_left;
    uint32_t dstTop = self->dst_top;
    uint32_t width = self->dst_right - dstLeft;
    uint32_t height = self->dst_bottom - dstTop;

    uint32_t srcLeft = self->src_left;
    uint32_t srcRight = self->src_right;
    uint32_t srcTop = self->src_top;
    uint32_t dstPitch = self->pitch;
    uint32_t dstData = (uint32_t)self->pixels;

    uint32_t srcRowAdj = srcPitch - (srcRight << 2) + (srcLeft << 2);
    uint32_t dstRowAdj = dstPitch - (width << 2);

    uint32_t srcBase = srcData + srcTop * srcPitch + (srcLeft << 2);
    uint32_t dstBase = dstData + dstPitch * dstTop + (dstLeft << 2);

    if (self->unscaled == 1) {
        uint32_t *src = (uint32_t *)(uint32_t)srcBase;
        uint32_t *dst = (uint32_t *)(uint32_t)dstBase;
        uint32_t rows = height;
        do {
            uint32_t count = width;
            do {
                uint32_t s = *src;
                uint32_t d = *dst;
                src++;
                *dst = blend_pixels(s, d);
                dst++;
            } while (--count != 0);
            dst = (uint32_t *)((uint8_t *)dst + dstRowAdj);
            src = (uint32_t *)((uint8_t *)src + srcRowAdj);
        } while (--rows != 0);
        return 0;
    }

    {
        uint32_t xError = self->x_error;
        uint32_t xAdd = self->x_add;
        uint32_t xWrap = self->x_wrap;
        uint32_t xStep = self->x_step;
        uint32_t yError = self->y_error;
        uint32_t yAdd = self->y_add;
        uint32_t yWrap = self->y_wrap;
        uint32_t yStep = self->y_step;

        uint32_t innerBytes = xStep << 2;
        uint32_t rowAdvance = yStep * srcPitch;
        uint32_t outerAcc = yError;
        uint32_t rows = height;
        uint32_t *src = (uint32_t *)(uint32_t)srcBase;
        uint32_t *dst = (uint32_t *)(uint32_t)dstBase;

        do {
            uint32_t *rowBase = src;
            uint32_t innerAcc = xError;
            uint32_t count = width;
            do {
                uint32_t s = *src;
                uint32_t d = *dst;
                uint32_t oldAcc;
                *dst = blend_pixels(s, d);
                src = (uint32_t *)((uint8_t *)src + innerBytes);
                dst++;
                oldAcc = innerAcc;
                innerAcc = oldAcc + xAdd;
                if (innerAcc < oldAcc) {
                    src = (uint32_t *)((uint8_t *)src + 4);
                    innerAcc -= xWrap;
                }
            } while (--count != 0);

            dst = (uint32_t *)((uint8_t *)dst + dstRowAdj);
            src = (uint32_t *)((uint8_t *)rowBase + rowAdvance);
            {
                uint32_t oldOuter = outerAcc;
                outerAcc = oldOuter + yAdd;
                if (outerAcc < oldOuter) {
                    src = (uint32_t *)((uint8_t *)src + srcPitch);
                    outerAcc -= yWrap;
                }
            }
        } while (--rows != 0);
        return 0;
    }
}
